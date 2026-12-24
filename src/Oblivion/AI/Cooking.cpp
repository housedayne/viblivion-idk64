#include "Oblivion/AI/Cooking.h"

#include "OBSE/PluginAPI.h"
#include "Oblivion/AI/Camping.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/BipedAnim.h"
#include "Oblivion/AI/Character.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESFormDef.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESSaveLoadGame.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

SettingT<INISettingCollection> bCooking("bCooking:Survival", true);

namespace
{
// ---- The recipes

// One kind of ingredient a recipe needs: any food whose name has one of the words.
struct Need
{
    const char* pLabel;
    const char* apWords[8];
    int iCount;
};

struct Recipe
{
    const char* pName;
    Need akNeeds[4];
    float fHunger, fThirst;   // of 100
    int iFatigue, iHealth;    // restored over 10 seconds
};

#define MEAT "venison", "mutton", "beef", "boar meat", "ham", "rat meat", "crab meat"
#define VEGETABLE "potato", "carrot", "leek", "cabbage", "onion", "lettuce", "radish", "pumpkin"
const Recipe kaRecipes[] = {
    {"Roasted Venison", {{"Venison", {"venison"}, 1}}, 35, 0, 20, 0},
    {"Grilled Mutton", {{"Mutton", {"mutton"}, 1}}, 35, 0, 20, 0},
    {"Seared Beef", {{"Beef", {"beef"}, 1}}, 35, 0, 20, 0},
    {"Roast Boar", {{"Boar Meat", {"boar meat"}, 1}}, 35, 0, 20, 0},
    {"Spit-Roasted Rat", {{"Rat Meat", {"rat meat"}, 1}}, 20, 0, 10, 0},
    {"Grilled Crab", {{"Crab Meat", {"crab meat"}, 1}}, 25, 0, 15, 0},
    {"Hunter's Stew",
     {{"Any meat", {MEAT}, 1}, {"Potato", {"potato"}, 1}, {"Carrot", {"carrot"}, 1}, {"Water", {"water"}, 1}},
     70, 25, 50, 15},
    {"Vegetable Soup", {{"Vegetables", {VEGETABLE}, 2}, {"Water", {"water"}, 1}}, 40, 30, 30, 0},
    {"Baked Bread", {{"Flour or wheat", {"flour", "wheat"}, 1}, {"Water", {"water"}, 1}}, 30, 0, 15, 0},
    {"Apple Pie", {{"Flour or wheat", {"flour", "wheat"}, 1}, {"Apples", {"apple"}, 2}}, 45, 0, 40, 0},
    {"Toasted Cheese Bread", {{"Bread", {"bread"}, 1}, {"Cheese", {"cheese"}, 1}}, 40, 0, 25, 0},
    {"Honey Cakes", {{"Flour or wheat", {"flour", "wheat"}, 1}, {"Honeycomb", {"honeycomb"}, 1}}, 35, 0, 50, 0},
};
#undef MEAT
#undef VEGETABLE
const int kRecipeCount = sizeof(kaRecipes) / sizeof(kaRecipes[0]);
const int kPerPage = 8;

struct State
{
    UInt32 auiMeal[kRecipeCount] = {};   // the meals made so far, kept in the save as created forms
};
State s_kState;

enum Screen
{
    SCREEN_NONE,
    SCREEN_LIST,
    SCREEN_RECIPE,
    SCREEN_CRAFTS,
    SCREEN_CRAFT
};
Screen s_eScreen = SCREEN_NONE;   // which menu the next button belongs to
int s_iPage = 0, s_iRecipe = -1, s_iChoice = -1;
std::vector<int> s_kShown;   // the recipes on the list's buttons, in order

std::string Lower(const char* apText)
{
    std::string k = apText ? apText : "";
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    return k;
}

// The word on its own: "ham" in "Ham" but not in "Shambles", "wheat" in "Wheat Grain".
bool HasWord(const std::string& akName, const char* apWord)
{
    const size_t n = strlen(apWord);
    for (size_t i = akName.find(apWord); i != std::string::npos; i = akName.find(apWord, i + 1))
    {
        const bool bStart = i == 0 || !isalpha((unsigned char)akName[i - 1]);
        const bool bEnd = i + n >= akName.size() || !isalpha((unsigned char)akName[i + n]) ||
                          (akName[i + n] == 's' && (i + n + 1 >= akName.size() || !isalpha((unsigned char)akName[i + n + 1])));
        if (bStart && bEnd)
            return true;
    }
    return false;
}

bool IsMeal(TESForm* apForm)
{
    for (UInt32 ui : s_kState.auiMeal)
        if (ui && apForm->GetFormID() == ui)
            return true;
    return false;
}

// Food and drink of the player's that a need takes: raw food, and water in any bottle.
bool Fits(TESForm* apForm, const Need& akNeed)
{
    bool bFood = false;
    if (apForm->GetFormType() == INGR_ID)
        bFood = ((IngredientItem*)apForm)->IsFood();
    else if (apForm->GetFormType() == ALCH_ID)
        bFood = ((AlchemyItem*)apForm)->IsFood() && !IsMeal(apForm);
    if (!bFood)
        return false;
    TESFullName* pName = dynamic_cast<TESFullName*>(apForm);
    const std::string kName = Lower(pName ? pName->GetFullName() : "");
    for (const char* p : akNeed.apWords)
        if (p && HasWord(kName, p))
            return true;
    return false;
}

InventoryChanges* Inventory()
{
    return pPlayer->GetExtra() ? pPlayer->GetExtra()->GetContainerChanges() : 0;
}

// How many of a need the player carries, and which items.
int Have(const Need& akNeed, std::vector<std::pair<TESBoundObject*, int>>* apFound)
{
    InventoryChanges* pInventory = Inventory();
    if (!pInventory)
        return 0;
    int iTotal = 0;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if ((p->GetFormType() != INGR_ID && p->GetFormType() != ALCH_ID) || p->GetDelete() || !Fits(p, akNeed))
            continue;
        const int n = pInventory->GetObjectCount((TESBoundObject*)p);
        if (n <= 0)
            continue;
        iTotal += n;
        if (apFound)
            apFound->push_back({(TESBoundObject*)p, n});
    }
    return iTotal;
}

// How many times the recipe can be cooked with what the player has. One item serves one need only.
int CanCook(const Recipe& akRecipe)
{
    int iTimes = 99;
    for (const Need& r : akRecipe.akNeeds)
        if (r.pLabel)
        {
            const int n = Have(r, 0) / r.iCount;
            iTimes = n < iTimes ? n : iTimes;
        }
    return iTimes;
}

void Take(const Need& akNeed, int aiCount)
{
    std::vector<std::pair<TESBoundObject*, int>> kFound;
    Have(akNeed, &kFound);
    for (auto& r : kFound)
    {
        if (aiCount <= 0)
            break;
        const int n = r.second < aiCount ? r.second : aiCount;
        pPlayer->RemoveItem(r.first, 0, n, false, false, 0, 0, 0, true, false);
        aiCount -= n;
    }
}

// ---- The meals: made once each, from the game's own food, and kept in the save

TESForm* MadeForm(UInt32 auiID, UInt8 aeType)
{
    TESForm* pForm = auiID ? TESForm::GetFormByNumericID(auiID) : 0;
    return pForm && pForm->GetFormType() == aeType ? pForm : 0;
}

// A food potion of the game's to make meals from, one that isn't a drink if there is one.
AlchemyItem* BaseFood()
{
    AlchemyItem* pAny = 0;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (p->GetFormType() != ALCH_ID || p->GetDelete() || (p->GetFormID() >> 24) == 0xFF)
            continue;
        AlchemyItem* pFood = (AlchemyItem*)p;
        if (!pFood->IsFood() || !*pFood->GetModel() || pFood->GetFormScript())
            continue;
        const std::string kName = Lower(pFood->GetFullName());
        if (!HasWord(kName, "wine") && !HasWord(kName, "ale") && !HasWord(kName, "mead") && !HasWord(kName, "water"))
            return pFood;
        if (!pAny)
            pAny = pFood;
    }
    return pAny;
}

// The look of a meal: the recipe's first ingredient as the player has it, else any food of that kind.
TESForm* LookOf(const Recipe& akRecipe)
{
    std::vector<std::pair<TESBoundObject*, int>> kFound;
    Have(akRecipe.akNeeds[0], &kFound);
    if (!kFound.empty())
        return kFound[0].first;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
        if ((p->GetFormType() == INGR_ID || p->GetFormType() == ALCH_ID) && !p->GetDelete() &&
            Fits(p, akRecipe.akNeeds[0]))
            return p;
    return 0;
}

AlchemyItem* Meal(int aiRecipe)
{
    if (TESForm* pMade = MadeForm(s_kState.auiMeal[aiRecipe], ALCH_ID))
        return (AlchemyItem*)pMade;
    const Recipe& r = kaRecipes[aiRecipe];
    AlchemyItem* pBase = BaseFood();
    if (!pBase)
        return 0;
    AlchemyItem* pMeal = (AlchemyItem*)TESDataHandler::CreateFormOfType(ALCH_ID);
    if (!pMeal)
        return 0;
    pMeal->Copy(pBase);
    pDataHandler->AddFormToDataHandler(pMeal);
    pSaveLoadGame->AddCreatedBaseObject(pMeal);
    pMeal->SetFullName(r.pName);
    pMeal->SetFormScript(0);
    if (TESForm* pLook = LookOf(r))
    {
        if (TESModel* pModel = dynamic_cast<TESModel*>(pLook))
            pMeal->SetModel(pModel->GetModel());
        if (TESIcon* pIcon = dynamic_cast<TESIcon*>(pLook))
            ((TESIcon*)pMeal)->SetTextureName(pIcon->GetTextureName());
    }
    pMeal->SetFormWeight(0.5f);
    ((EffectItemList*)pMeal)->RemoveAll();
    const struct
    {
        MagicSystem::EffectID eEffect;
        int iAmount;
    } kaEffects[] = {{MagicSystem::RESTORE_FATIGUE, r.iFatigue}, {MagicSystem::RESTORE_HEALTH, r.iHealth}};
    for (const auto& e : kaEffects)
        if (e.iAmount > 0)
            if (EffectSetting* pSetting = EffectSettingCollection::GetEffectSetting(e.eEffect))
            {
                EffectItem* pEffect = new EffectItem(pSetting);
                pEffect->SetMagnitude(e.iAmount / 10 > 0 ? e.iAmount / 10 : 1);
                pEffect->SetDuration(10);
                pEffect->SetRange(MagicSystem::SELF);
                ((EffectItemList*)pMeal)->AddTail(pEffect);
            }
    s_kState.auiMeal[aiRecipe] = pMeal->GetFormID();
    return pMeal;
}

// ---- The menus

void Say(const char* apText)
{
    Interface::ShowText(apText, 0, 1, -1.0f);
}

void OnChoice()
{
    s_iChoice = Interface::GetMessageMenuResult();
}

// Up to ten buttons, the first never empty.
void Show(const std::string& akText, const std::vector<std::string>& akButtons)
{
    const char* ap[10] = {};
    for (size_t i = 0; i < akButtons.size() && i < 10; ++i)
        ap[i] = akButtons[i].c_str();
    s_iChoice = -1;
    Interface::CreateMessageMenu(akText.c_str(), OnChoice, 0, ap[0], ap[1], ap[2], ap[3], ap[4], ap[5], ap[6], ap[7],
                                 ap[8], ap[9], (const char*)0);
}

std::string Fills(const Recipe& r)
{
    char sz[96];
    if (r.fThirst > 0)
        snprintf(sz, sizeof(sz), "Fills %d%% of hunger and %d%% of thirst", (int)r.fHunger, (int)r.fThirst);
    else
        snprintf(sz, sizeof(sz), "Fills %d%% of hunger", (int)r.fHunger);
    return sz;
}

// Recipes that can be cooked now come first, then the rest, as Fallout lists them.
void ShowList()
{
    std::vector<int> kReady, kOther;
    for (int i = 0; i < kRecipeCount; ++i)
        (CanCook(kaRecipes[i]) > 0 ? kReady : kOther).push_back(i);
    std::vector<int> kAll = kReady;
    kAll.insert(kAll.end(), kOther.begin(), kOther.end());
    const int iPages = (kRecipeCount + kPerPage - 1) / kPerPage;
    if (s_iPage >= iPages)
        s_iPage = 0;
    s_kShown.clear();
    std::vector<std::string> kButtons;
    for (int i = s_iPage * kPerPage; i < (int)kAll.size() && i < (s_iPage + 1) * kPerPage; ++i)
    {
        const int iRecipe = kAll[i];
        const int n = CanCook(kaRecipes[iRecipe]);
        char sz[96];
        if (n > 0)
            snprintf(sz, sizeof(sz), "%s  (%d)", kaRecipes[iRecipe].pName, n);
        else
            snprintf(sz, sizeof(sz), "%s  -", kaRecipes[iRecipe].pName);
        kButtons.push_back(sz);
        s_kShown.push_back(iRecipe);
    }
    if (iPages > 1)
        kButtons.push_back("More recipes");
    kButtons.push_back("Done");
    char szText[160];
    snprintf(szText, sizeof(szText), "Cooking\n\nYou can cook %d of %d recipes with what you carry.%s",
             (int)kReady.size(), kRecipeCount, iPages > 1 ? "" : "");
    s_eScreen = SCREEN_LIST;
    Show(szText, kButtons);
}

void ShowRecipe(int aiRecipe)
{
    const Recipe& r = kaRecipes[aiRecipe];
    std::string kText = std::string(r.pName) + "\n\n";
    for (const Need& k : r.akNeeds)
        if (k.pLabel)
        {
            char sz[96];
            snprintf(sz, sizeof(sz), "%s: %d of %d\n", k.pLabel, Have(k, 0), k.iCount);
            kText += sz;
        }
    kText += "\n" + Fills(r);
    if (r.iFatigue > 0 || r.iHealth > 0)
    {
        char sz[96];
        if (r.iHealth > 0)
            snprintf(sz, sizeof(sz), ", restores %d fatigue and %d health", r.iFatigue, r.iHealth);
        else
            snprintf(sz, sizeof(sz), ", restores %d fatigue", r.iFatigue);
        kText += sz;
    }
    kText += ".";
    const int n = CanCook(r);
    std::vector<std::string> kButtons;
    if (n > 0)
    {
        kButtons.push_back("Cook one");
        if (n > 1)
        {
            char sz[32];
            snprintf(sz, sizeof(sz), "Cook all (%d)", n);
            kButtons.push_back(sz);
        }
    }
    kButtons.push_back("Back");
    s_iRecipe = aiRecipe;
    s_eScreen = SCREEN_RECIPE;
    Show(kText, kButtons);
}

void Cook(int aiRecipe, int aiTimes)
{
    const Recipe& r = kaRecipes[aiRecipe];
    const int n = CanCook(r);
    aiTimes = aiTimes < n ? aiTimes : n;
    AlchemyItem* pMeal = aiTimes > 0 ? Meal(aiRecipe) : 0;
    if (!pMeal)
    {
        Say(aiTimes > 0 ? "There is no food in your game data to cook with." : "You don't have what this needs.");
        return;
    }
    for (const Need& k : r.akNeeds)
        if (k.pLabel)
            Take(k, k.iCount * aiTimes);
    pPlayer->AddBoundObjectItem(pMeal, 0, aiTimes);
    char sz[128];
    if (aiTimes > 1)
        snprintf(sz, sizeof(sz), "You cook %d servings of %s.", aiTimes, r.pName);
    else
        snprintf(sz, sizeof(sz), "You cook %s.", r.pName);
    Say(sz);
}

// ---- Crafting: arrows from firewood and an old weapon's metal, torches from firewood

struct Craft
{
    const char* pName;
    const char* pMetal;    // a weapon of this metal is melted down; null: none
    int iWood;
    const char* pResult;   // the game's own item, by name
    UInt8 eType;           // AMMO_ID or LIGH_ID
    int iCount;
};

const Craft kaCrafts[] = {
    {"Torch", 0, 1, "Torch", LIGH_ID, 1},
    {"Iron Arrows", "iron", 1, "Iron Arrow", AMMO_ID, 15},
    {"Steel Arrows", "steel", 1, "Steel Arrow", AMMO_ID, 15},
    {"Silver Arrows", "silver", 1, "Silver Arrow", AMMO_ID, 12},
    {"Elven Arrows", "elven", 1, "Elven Arrow", AMMO_ID, 12},
    {"Dwarven Arrows", "dwarven", 1, "Dwarven Arrow", AMMO_ID, 10},
    {"Glass Arrows", "glass", 1, "Glass Arrow", AMMO_ID, 10},
    {"Ebony Arrows", "ebony", 1, "Ebony Arrow", AMMO_ID, 8},
    {"Daedric Arrows", "daedric", 1, "Daedric Arrow", AMMO_ID, 6},
};
const int kCraftCount = sizeof(kaCrafts) / sizeof(kaCrafts[0]);

bool HasScript(TESForm* apForm)
{
    TESScriptableForm* p = dynamic_cast<TESScriptableForm*>(apForm);
    return p && p->GetFormScript();
}

// The weapons of a metal the player can melt: not enchanted, not the one in hand.
int Metal(const char* apMetal, std::vector<std::pair<TESBoundObject*, int>>* apFound)
{
    InventoryChanges* pInventory = Inventory();
    if (!pInventory || !apMetal)
        return 0;
    BipedAnim* pBiped = pPlayer->GetBiped(false);
    BIPOBJECT* pWorn = pBiped ? pBiped->GetBipObject(BO_WEAPON) : 0;
    TESForm* pInHand = pWorn ? pWorn->pParent : 0;
    int iTotal = 0;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (p->GetFormType() != WEAP_ID || p->GetDelete() || p == pInHand ||
            TESEnchantableForm::GetFormEnchanting(p) || HasScript(p))
            continue;
        TESFullName* pName = dynamic_cast<TESFullName*>(p);
        if (!pName || !HasWord(Lower(pName->GetFullName()), apMetal))
            continue;
        const int n = pInventory->GetObjectCount((TESBoundObject*)p);
        if (n <= 0)
            continue;
        iTotal += n;
        if (apFound)
            apFound->push_back({(TESBoundObject*)p, n});
    }
    return iTotal;
}

// The game's item a craft makes: the plain one of that name (no enchantment, no script), a torch one that is carried.
TESBoundObject* Result(const Craft& akCraft)
{
    const std::string kWant = Lower(akCraft.pResult);
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (p->GetFormType() != akCraft.eType || p->GetDelete() || HasScript(p))
            continue;
        TESFullName* pName = dynamic_cast<TESFullName*>(p);
        if (!pName || Lower(pName->GetFullName()) != kWant)
            continue;
        if (akCraft.eType == AMMO_ID && TESEnchantableForm::GetFormEnchanting(p))
            continue;
        if (akCraft.eType == LIGH_ID && !((TESObjectLIGH*)p)->GetCanCarry())
            continue;
        return (TESBoundObject*)p;
    }
    return 0;
}

int CanCraft(const Craft& akCraft)
{
    int n = akCraft.iWood > 0 ? camping::Firewood() / akCraft.iWood : 99;
    if (akCraft.pMetal)
    {
        const int iMetal = Metal(akCraft.pMetal, 0);
        n = iMetal < n ? iMetal : n;
    }
    return n;
}

void ShowCrafts()
{
    std::vector<std::string> kButtons;
    for (const Craft& k : kaCrafts)
    {
        char sz[96];
        const int n = CanCraft(k);
        if (n > 0)
            snprintf(sz, sizeof(sz), "%s  (%d)", k.pName, n);
        else
            snprintf(sz, sizeof(sz), "%s  -", k.pName);
        kButtons.push_back(sz);
    }
    kButtons.push_back("Done");
    char szText[160];
    snprintf(szText, sizeof(szText), "Crafting\n\nFirewood: %d\nArrows are made from firewood and an old weapon's metal.",
             camping::Firewood());
    s_eScreen = SCREEN_CRAFTS;
    Show(szText, kButtons);
}

void ShowCraft(int aiCraft)
{
    const Craft& k = kaCrafts[aiCraft];
    char sz[256];
    std::string kText = std::string(k.pName) + "\n\n";
    snprintf(sz, sizeof(sz), "Firewood: %d of %d\n", camping::Firewood(), k.iWood);
    kText += sz;
    if (k.pMetal)
    {
        std::string kMetal = k.pMetal;
        kMetal[0] = (char)toupper((unsigned char)kMetal[0]);
        snprintf(sz, sizeof(sz), "%s weapon to melt down: %d of 1\n", kMetal.c_str(), Metal(k.pMetal, 0));
        kText += sz;
    }
    snprintf(sz, sizeof(sz), "\nMakes %d %s%s.", k.iCount, k.pResult, k.iCount > 1 ? "s" : "");
    kText += sz;
    if (!Result(k))
        kText += "\n\nYour game has no such item.";
    const int n = Result(k) ? CanCraft(k) : 0;
    std::vector<std::string> kButtons;
    if (n > 0)
    {
        kButtons.push_back("Make one");
        if (n > 1)
        {
            snprintf(sz, sizeof(sz), "Make all (%d)", n);
            kButtons.push_back(sz);
        }
    }
    kButtons.push_back("Back");
    s_iRecipe = aiCraft;
    s_eScreen = SCREEN_CRAFT;
    Show(kText, kButtons);
}

void DoCraft(int aiCraft, int aiTimes)
{
    const Craft& k = kaCrafts[aiCraft];
    TESBoundObject* pResult = Result(k);
    const int n = CanCraft(k);
    aiTimes = aiTimes < n ? aiTimes : n;
    if (!pResult || aiTimes <= 0)
        return;
    camping::TakeFirewood(k.iWood * aiTimes);
    if (k.pMetal)
    {
        std::vector<std::pair<TESBoundObject*, int>> kFound;
        Metal(k.pMetal, &kFound);
        int iLeft = aiTimes;
        for (auto& r : kFound)
        {
            if (iLeft <= 0)
                break;
            const int iTake = r.second < iLeft ? r.second : iLeft;
            pPlayer->RemoveItem(r.first, 0, iTake, false, false, 0, 0, 0, true, false);
            iLeft -= iTake;
        }
    }
    pPlayer->AddBoundObjectItem(pResult, 0, k.iCount * aiTimes);
    char sz[128];
    snprintf(sz, sizeof(sz), "You make %d %s%s.", k.iCount * aiTimes, k.pResult, k.iCount * aiTimes > 1 ? "s" : "");
    Say(sz);
}

void HandleChoice(int aiChoice)
{
    const Screen eScreen = s_eScreen;
    s_eScreen = SCREEN_NONE;
    if (eScreen == SCREEN_CRAFTS)
    {
        if (aiChoice < kCraftCount)
            ShowCraft(aiChoice);
        return;
    }
    if (eScreen == SCREEN_CRAFT)
    {
        const int n = Result(kaCrafts[s_iRecipe]) ? CanCraft(kaCrafts[s_iRecipe]) : 0;
        if (n > 0 && aiChoice == 0)
            DoCraft(s_iRecipe, 1);
        else if (n > 1 && aiChoice == 1)
            DoCraft(s_iRecipe, n);
        if (n > 0 && (aiChoice == 0 || (n > 1 && aiChoice == 1)))
            ShowCraft(s_iRecipe);
        else
            ShowCrafts();
        return;
    }
    if (eScreen == SCREEN_LIST)
    {
        if (aiChoice < (int)s_kShown.size())
            ShowRecipe(s_kShown[aiChoice]);
        else if (aiChoice == (int)s_kShown.size() && kRecipeCount > kPerPage)
        {
            ++s_iPage;
            ShowList();
        }
    }
    else if (eScreen == SCREEN_RECIPE)
    {
        const int n = CanCook(kaRecipes[s_iRecipe]);
        if (n > 0 && aiChoice == 0)
            Cook(s_iRecipe, 1);
        else if (n > 1 && aiChoice == 1)
            Cook(s_iRecipe, n);
        if (n > 0 && (aiChoice == 0 || (n > 1 && aiChoice == 1)))
            ShowRecipe(s_iRecipe);   // back to the recipe, its counts updated
        else
            ShowList();
    }
}
}   // namespace

bool cooking::On()
{
    return bCooking.uValue.b;
}

void cooking::OpenMenu()
{
    s_iPage = 0;
    ShowList();
}

void cooking::OpenCraftMenu()
{
    ShowCrafts();
}

void cooking::Update()
{
    if (s_iChoice >= 0)
    {
        const int iChoice = s_iChoice;
        s_iChoice = -1;
        HandleChoice(iChoice);
    }
}

bool cooking::Eaten(TESForm* apItem, float& arHunger, float& arThirst)
{
    for (int i = 0; i < kRecipeCount; ++i)
        if (s_kState.auiMeal[i] && apItem->GetFormID() == s_kState.auiMeal[i])
        {
            arHunger = kaRecipes[i].fHunger;
            arThirst = kaRecipes[i].fThirst;
            return true;
        }
    return false;
}

void cooking::Save(OBSESerializationInterface* apIntfc)
{
    apIntfc->OpenRecord('IDKK', 1);
    const UInt32 uiCount = kRecipeCount;
    apIntfc->WriteRecordData(&uiCount, sizeof(uiCount));
    apIntfc->WriteRecordData(s_kState.auiMeal, sizeof(s_kState.auiMeal));
}

void cooking::Load(OBSESerializationInterface* apIntfc, UInt32 auiLength)
{
    Reset();
    UInt32 uiCount = 0;
    if (auiLength < sizeof(uiCount))
        return;
    apIntfc->ReadRecordData(&uiCount, sizeof(uiCount));
    // recipes are only ever added at the end, so a meal keeps its place
    for (UInt32 i = 0; i < uiCount && auiLength >= sizeof(uiCount) + (i + 1) * sizeof(UInt32); ++i)
    {
        UInt32 ui = 0;
        apIntfc->ReadRecordData(&ui, sizeof(ui));
        if (i < (UInt32)kRecipeCount && ui && apIntfc->ResolveRefID(ui, &ui))
            s_kState.auiMeal[i] = ui;
    }
}

void cooking::Reset()
{
    s_kState = State();
    s_eScreen = SCREEN_NONE;
    s_iChoice = -1;
}
