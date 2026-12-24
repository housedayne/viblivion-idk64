#include "Oblivion/AI/AlchemyBench.h"

#include "OBSE/PluginAPI.h"
#include "Oblivion/AI/Camping.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TES.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFormDef.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCONT.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <unordered_map>
#include <vector>

SettingT<INISettingCollection> bAlchemyBench("bAlchemyBench:Survival", true);

namespace
{
const int kWood = 4;   // and a mortar and pestle, which goes into the bench

std::vector<UInt32> s_kBenches;   // the benches built, by reference
TESObjectREFR* s_pMenuBench = 0;  // the bench whose menu is open
int s_iChoice = -1;

// Making potions: what was lent to the player for the alchemy menu, and what of theirs was set aside meanwhile.
struct Lent
{
    TESObjectREFR* pBench = 0;
    std::vector<std::pair<TESBoundObject*, int>> kTheirs;   // the player's own ingredients, set aside
    std::vector<std::pair<TESBoundObject*, int>> kTools;    // the bench's apparatus, lent
    bool bOpen = false;     // the alchemy menu has been seen open
    int iFrames = 0;
} s_kLent;
bool s_bLending = false;

std::string Lower(const char* ap)
{
    std::string k = ap ? ap : "";
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    return k;
}

std::string ModelOf(TESForm* apForm)
{
    TESModel* p = dynamic_cast<TESModel*>(apForm);
    return p && p->GetModel() ? Lower(p->GetModel()) : std::string();
}

void Say(const char* apText)
{
    Interface::ShowText(apText, 0, 1, -1.0f);
}

TESObjectREFR* RefOf(UInt32 auiID)
{
    TESForm* p = auiID ? TESForm::GetFormByNumericID(auiID) : 0;
    TESObjectREFR* pRef = p ? dynamic_cast<TESObjectREFR*>(p) : 0;
    return pRef && !pRef->GetDelete() ? pRef : 0;
}

bool IsBench(TESObjectREFR* apRef)
{
    for (UInt32 ui : s_kBenches)
        if (ui == apRef->GetFormID())
            return true;
    return false;
}

// The bench's look: a container of the game's with nothing in it of its own that doesn't fill itself again, a table
// or desk if there is one, else a chest.
TESObjectCONT* BenchBase()
{
    static TESObjectCONT* s_pBase = 0;
    if (s_pBase)
        return s_pBase;
    TESObjectCONT* pChest = 0;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (p->GetFormType() != CONT_ID || p->GetDelete() || (p->GetFormID() >> 24) == 0xFF)
            continue;
        TESObjectCONT* pCont = (TESObjectCONT*)p;
        TESContainer* pList = dynamic_cast<TESContainer*>(pCont);
        if (pCont->GetRespawn() || !pList || !pList->GetObjectList()->IsEmpty() || pCont->GetFormScript())
            continue;
        const std::string kModel = ModelOf(pCont);
        if (kModel.empty())
            continue;
        if (kModel.find("table") != std::string::npos || kModel.find("desk") != std::string::npos ||
            kModel.find("workbench") != std::string::npos)
        {
            s_pBase = pCont;
            break;
        }
        if (!pChest && kModel.find("chest") != std::string::npos)
            pChest = pCont;
    }
    if (!s_pBase)
        s_pBase = pChest;
    printf("AlchemyBench: built as %s\n", s_pBase ? ModelOf(s_pBase).c_str() : "nothing (no empty container found)");
    return s_pBase;
}

InventoryChanges* Inventory(TESObjectREFR* apRef)
{
    return apRef && apRef->GetExtra() ? apRef->GetExtra()->GetContainerChanges() : 0;
}

// The items of a kind a reference holds: ingredients (INGR_ID) or apparatus (APPA_ID).
std::vector<std::pair<TESBoundObject*, int>> Holding(TESObjectREFR* apRef, UInt8 aeType)
{
    std::vector<std::pair<TESBoundObject*, int>> k;
    InventoryChanges* pInventory = Inventory(apRef);
    if (!pInventory)
        return k;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (p->GetFormType() != aeType || p->GetDelete())
            continue;
        const int n = pInventory->GetObjectCount((TESBoundObject*)p);
        if (n > 0)
            k.push_back({(TESBoundObject*)p, n});
    }
    return k;
}

int Total(const std::vector<std::pair<TESBoundObject*, int>>& akItems)
{
    int n = 0;
    for (auto& r : akItems)
        n += r.second;
    return n;
}

void Move(TESObjectREFR* apFrom, TESObjectREFR* apTo, TESBoundObject* apItem, int aiCount)
{
    if (aiCount > 0)
        apFrom->RemoveItem(apItem, 0, aiCount, false, false, apTo, 0, 0, true, false);
}

// ---- Making potions from what the bench stores

void Lend(TESObjectREFR* apBench)
{
    if (pPlayer->IsPlayerCharacterInCombat(false))
    {
        Say("You can't make potions in combat.");
        return;
    }
    std::vector<std::pair<TESBoundObject*, int>> kStored = Holding(apBench, INGR_ID);
    if (kStored.empty())
    {
        Say("The bench stores no ingredients.");
        return;
    }
    std::vector<std::pair<TESBoundObject*, int>> kTools = Holding(apBench, APPA_ID);
    // what the player carries stays theirs: set aside while the menu is open, so only the bench's are used
    s_kLent = Lent();
    s_kLent.pBench = apBench;
    s_kLent.kTheirs = Holding(pPlayer, INGR_ID);
    for (auto& r : s_kLent.kTheirs)
        pPlayer->RemoveItem(r.first, 0, r.second, false, false, 0, 0, 0, true, false);
    for (auto& r : kStored)
        Move(apBench, pPlayer, r.first, r.second);
    for (auto& r : kTools)
        Move(apBench, pPlayer, r.first, r.second);
    s_kLent.kTools = kTools;
    s_bLending = true;
    InventoryChanges* pInventory = Inventory(pPlayer);
    ItemChange* pMortar = pInventory ? pInventory->GetBestApparatus(APPARATUS_MORTAR_PESTLE) : 0;
    if (!pMortar)
    {
        Say("You need a mortar and pestle, in the bench or with you.");
        return;   // Update puts everything back
    }
    Interface::HideMenus();
    AlchemyMenu::Create(pMortar, pInventory->GetBestApparatus(APPARATUS_ALEMBIC),
                        pInventory->GetBestApparatus(APPARATUS_CALCINATOR),
                        pInventory->GetBestApparatus(APPARATUS_RETORT));
}

// The alchemy menu has closed: what is left of the ingredients, and the bench's apparatus, go back to the bench; the
// player's own come back to them. The potions made stay with the player.
void GiveBack()
{
    TESObjectREFR* pBench = s_kLent.pBench;
    if (pBench && !pBench->GetDelete())
    {
        for (auto& r : Holding(pPlayer, INGR_ID))
            Move(pPlayer, pBench, r.first, r.second);
        InventoryChanges* pInventory = Inventory(pPlayer);
        for (auto& r : s_kLent.kTools)
        {
            const int iHave = pInventory ? pInventory->GetObjectCount(r.first) : 0;
            Move(pPlayer, pBench, r.first, iHave < r.second ? iHave : r.second);
        }
    }
    for (auto& r : s_kLent.kTheirs)
        pPlayer->AddBoundObjectItem(r.first, 0, r.second);
    s_kLent = Lent();
    s_bLending = false;
}

// ---- The bench's menu

void OnChoice()
{
    s_iChoice = Interface::GetMessageMenuResult();
}

void ShowMenu(TESObjectREFR* apBench)
{
    s_pMenuBench = apBench;
    const int iIngredients = Total(Holding(apBench, INGR_ID)), iTools = Total(Holding(apBench, APPA_ID));
    char sz[192];
    snprintf(sz, sizeof(sz), "Alchemy bench\n\nStored: %d ingredients, %d apparatus.\nPotions are made from what the bench "
             "stores.", iIngredients, iTools);
    s_iChoice = -1;
    Interface::CreateMessageMenu(sz, OnChoice, 0, "Make potions", "Open storage", "Store all my ingredients",
                                 "Pack up the bench", "Cancel", (const char*)0);
}

void OpenStorage(TESObjectREFR* apBench);

void HandleChoice(int aiChoice)
{
    TESObjectREFR* pBench = s_pMenuBench;
    s_pMenuBench = 0;
    if (!pBench || pBench->GetDelete())
        return;
    switch (aiChoice)
    {
    case 0:
        Lend(pBench);
        break;
    case 1:
        OpenStorage(pBench);
        break;
    case 2:
    {
        const std::vector<std::pair<TESBoundObject*, int>> k = Holding(pPlayer, INGR_ID);
        for (auto& r : k)
            Move(pPlayer, pBench, r.first, r.second);
        char sz[96];
        snprintf(sz, sizeof(sz), "You store %d ingredients in the bench.", Total(k));
        Say(sz);
        break;
    }
    case 3:
    {
        InventoryChanges* pInventory = Inventory(pBench);
        // everything in it comes with the player, and some of the wood
        for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p && pInventory; p = p->GetNext())
        {
            if (p->GetDelete())
                continue;
            const int n = pInventory->GetObjectCount((TESBoundObject*)p);
            if (n > 0)
                Move(pBench, pPlayer, (TESBoundObject*)p, n);
        }
        for (auto it = s_kBenches.begin(); it != s_kBenches.end(); ++it)
            if (*it == pBench->GetFormID())
            {
                s_kBenches.erase(it);
                break;
            }
        pBench->Disable();
        pBench->SetDelete(true);
        camping::GiveFirewood(kWood / 2);
        Say("You pack up the bench and take what it held.");
        break;
    }
    default:
        break;
    }
}

bool s_bOpening = false;   // the bench's own container menu, opened on purpose

void OpenStorage(TESObjectREFR* apBench)
{
    TESObjectCONT* pBase = dynamic_cast<TESObjectCONT*>(apBench->GetObjectReference());
    if (!pBase)
        return;
    s_bOpening = true;
    pBase->Activate(apBench, pPlayer, false, 0, 1);
    s_bOpening = false;
}
}   // namespace

bool alchemybench::On()
{
    return bAlchemyBench.uValue.b;
}

const char* alchemybench::CostText()
{
    return "Build an alchemy bench (4 firewood, a mortar and pestle)";
}

void alchemybench::Build()
{
    TESObjectCONT* pBase = BenchBase();
    InventoryChanges* pInventory = Inventory(pPlayer);
    ItemChange* pBest = pInventory ? pInventory->GetBestApparatus(APPARATUS_MORTAR_PESTLE) : 0;
    TESBoundObject* pMortar = pBest ? (TESBoundObject*)pBest->GetContainerObject() : 0;
    if (pBest)
        delete pBest;
    if (!pBase)
    {
        Say("Your game has nothing to build a bench from.");
        return;
    }
    if (camping::Firewood() < kWood || !pMortar)
    {
        Say("A bench takes 4 firewood and a mortar and pestle.");
        return;
    }
    const NiPoint3& rFeet = pPlayer->GetLocationOnReference();
    const float fHeading = pPlayer->GetAngleOnReference().z;
    NiPoint3 kPos(rFeet.x + sinf(fHeading) * 110.0f, rFeet.y + cosf(fHeading) * 110.0f, rFeet.z);
    float fLand = kPos.z;
    if (tes && tes->GetLandHeight(kPos, fLand) && fabsf(fLand - kPos.z) < 150.0f)
        kPos.z = fLand;
    NiPoint3 kAngle(0.0f, 0.0f, fHeading + 3.1415927f);   // facing the player
    TESObjectREFR* pBench = pDataHandler->CreateReferenceAtLocation(pBase, kPos, kAngle, pPlayer->GetParentCell(),
                                                                    pPlayer->GetWorldSpace(), 0);
    if (!pBench)
        return;
    camping::TakeFirewood(kWood);
    Move(pPlayer, pBench, pMortar, 1);   // the bench's own mortar
    s_kBenches.push_back(pBench->GetFormID());
    Say("You build an alchemy bench. Activate it to store ingredients and make potions.");
}

bool alchemybench::OnActivate(TESObjectREFR* apRef)
{
    if (s_bOpening || !apRef || !IsBench(apRef))
        return false;
    ShowMenu(apRef);
    return true;
}

void alchemybench::Update()
{
    if (s_iChoice >= 0)
    {
        const int i = s_iChoice;
        s_iChoice = -1;
        HandleChoice(i);
    }
    if (s_bLending)
    {
        // the menu opens a frame or so after it is made; once it has been seen and is gone, all goes back
        const bool bOpen = Tile::GetMenuByClass(Interface::eAlchemyMenu) != 0;
        if (bOpen)
            s_kLent.bOpen = true;
        else if (s_kLent.bOpen || ++s_kLent.iFrames > 30)
            GiveBack();
    }
}

void alchemybench::Save(OBSESerializationInterface* apIntfc)
{
    apIntfc->OpenRecord('IDKB', 1);
    const UInt32 uiCount = (UInt32)s_kBenches.size();
    apIntfc->WriteRecordData(&uiCount, sizeof(uiCount));
    for (UInt32 ui : s_kBenches)
        apIntfc->WriteRecordData(&ui, sizeof(ui));
}

void alchemybench::Load(OBSESerializationInterface* apIntfc, UInt32 auiLength)
{
    Reset();
    UInt32 uiCount = 0;
    if (auiLength < sizeof(uiCount))
        return;
    apIntfc->ReadRecordData(&uiCount, sizeof(uiCount));
    for (UInt32 i = 0; i < uiCount && auiLength >= sizeof(uiCount) + (i + 1) * sizeof(UInt32); ++i)
    {
        UInt32 ui = 0;
        apIntfc->ReadRecordData(&ui, sizeof(ui));
        if (apIntfc->ResolveRefID(ui, &ui))
            s_kBenches.push_back(ui);
    }
}

void alchemybench::Reset()
{
    // another game: what was lent belongs to the one left (saving is never possible with the alchemy menu open)
    s_kLent = Lent();
    s_bLending = false;
    s_kBenches.clear();
    s_pMenuBench = 0;
    s_iChoice = -1;
}
