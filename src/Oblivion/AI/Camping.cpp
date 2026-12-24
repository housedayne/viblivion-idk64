#include "Oblivion/AI/Camping.h"
#include "Oblivion/AI/AlchemyBench.h"
#include "Oblivion/AI/Cooking.h"

#include "OBSE/HUDFramework/Game.h"
#include "OBSE/PluginAPI.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/calendar.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFormDef.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TES.h"
#include "TESShared/TESSaveLoadGame.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <chrono>
#include <unordered_map>
#include <vector>

extern SettingT<INISettingCollection> bSurvival;
const char* GetEditorID(TESForm* form);   // OBSE/ScriptUtils: a form's editor ID, never null
SettingT<INISettingCollection> bCamping("bCamping:Survival", true);
SettingT<INISettingCollection> iCampKey("iCampKey:Survival", 37);   // K
SettingT<INISettingCollection> fOutdoorRest("fOutdoorRest:Survival", 0.6f);
SettingT<INISettingCollection> fTentRest("fTentRest:Survival", 0.9f);
SettingT<INISettingCollection> fAmbushChance("fAmbushChance:Survival", 3.0f);   // percent per hour, no tent or fire
SettingT<INISettingCollection> bMerchantGear("bMerchantGear:Survival", true);

namespace
{
enum Item
{
    FIREWOOD,
    TENT_KIT,
    BEDROLL_KIT,
    ITEM_COUNT
};

enum Placed
{
    PLACED_TENT,
    PLACED_BEDROLL,
    PLACED_FIRE
};

struct PlacedRef
{
    UInt32 uiID;
    UInt32 uiKind;
};

struct State
{
    UInt32 auiItem[ITEM_COUNT] = {};   // the items made for camping, kept in the save as created forms
    std::vector<PlacedRef> kPlaced;    // what the player put up
    double dLastGather = -100.0;       // game hour of the last firewood gathered
};
State s_kState;
int s_iChoice = -1;   // the camp menu's button, handled next frame

const char* const kaItemName[ITEM_COUNT] = {"Firewood", "Tent Kit", "Bedroll"};
const int kaItemValue[ITEM_COUNT] = {2, 60, 25};
const int kWoodForFire = 3, kWoodForTent = 6, kPeltsForTent = 2, kPeltsForBedroll = 2;

std::string Lower(const char* apText)
{
    std::string k = apText ? apText : "";
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    return k;
}

std::string ModelOf(TESForm* apForm)
{
    TESModel* pModel = dynamic_cast<TESModel*>(apForm);
    return Lower(pModel ? pModel->GetModel() : "");
}

double GameHours()
{
    return (double)appCalendar.GetDaysPassed() * 24.0 + (double)appCalendar.GetHour();
}

bool IsGameForm(TESObject* apObject)
{
    return !apObject->GetDelete() && (apObject->GetFormID() >> 24) != 0xFF;
}

// The file name of a model path, as "camptent01.nif".
std::string FileOf(const std::string& akModel)
{
    const size_t i = akModel.find_last_of("\\/");
    return i == std::string::npos ? akModel : akModel.substr(i + 1);
}

// A tent's model: one in the game's tents folder ("architecture\\tents\\") with "tent" in its file name, or elsewhere a
// file name that starts with "tent" or "camptent". Words like "rotten" and "cryptentrance" hide "tent" too.
bool InTentsFolder(const std::string& akModel)
{
    return akModel.find("\\tents\\") != std::string::npos;
}

bool IsTentModel(const std::string& akModel)
{
    const std::string kFile = FileOf(akModel);
    if (InTentsFolder(akModel))
        return kFile.find("tent") != std::string::npos;
    return (kFile.compare(0, 4, "tent") == 0 && kFile.compare(0, 8, "tentacle") != 0) ||
           kFile.compare(0, 8, "camptent") == 0;
}

bool IsBedrollModel(const std::string& akModel)
{
    const std::string kFile = FileOf(akModel);
    return kFile.find("bedroll") != std::string::npos || kFile.find("sleepingbag") != std::string::npos ||
           kFile.find("bed_roll") != std::string::npos;
}

// A pile of logs for a campfire, without flames of its own; the flames are a light set on it.
bool IsFireLogsModel(const std::string& akModel)
{
    const std::string kFile = FileOf(akModel);
    return (kFile.find("firelogs") != std::string::npos || kFile.find("campfire") != std::string::npos ||
            kFile.find("logpile") != std::string::npos) &&
           kFile.find("frame") == std::string::npos;
}

bool IsCampfireModel(const std::string& akModel)
{
    const std::string kFile = FileOf(akModel);
    return IsFireLogsModel(akModel) || kFile.find("fireopensmall") != std::string::npos ||
           kFile.find("firepit") != std::string::npos;
}

// A fire to cook at: any campfire the game or a mod puts in the world (the flames and logs in its "fire" folder, or a
// model named like one), or a fireplace or hearth indoors; but no torch, candle, lamp or brazier.
bool IsCookingFireModel(const std::string& akModel)
{
    const std::string kFile = FileOf(akModel);
    static const char* const kaNot[] = {"torch", "candle", "sconce", "lamp", "lantern", "chandelier", "brazier",
                                        "firefly", "fireflies", "trap", "spell", "magic", 0};
    for (const char* const* p = kaNot; *p; ++p)
        if (akModel.find(*p) != std::string::npos)
            return false;
    static const char* const kaFire[] = {"campfire", "firepit", "fireplace", "hearth", "firelogs", "logpile",
                                         "fireopen", "cookfire", "cookingfire", "embers", "bonfire", "firecamp", 0};
    for (const char* const* p = kaFire; *p; ++p)
        if (kFile.find(*p) != std::string::npos)
            return true;
    return akModel.compare(0, 5, "fire\\") == 0 || akModel.compare(0, 5, "fire/") == 0 ||
           akModel.find("\\fire\\") != std::string::npos;
}

// What is near the player, in the game's output: a fire that doesn't count can be added from it.
void LogNearby(float afRange)
{
    printf("Cooking: no fire found within %.0f units; nearby:\n", afRange);
    int iShown = 0;
    pDataHandler->EnumReferencesCloseToRef(pPlayer, afRange, pPlayer->GetLocationOnReference(), afRange,
                                           [](TESObjectREFR* apRef, intptr_t aiShown) -> bool {
                                               TESForm* pBase = apRef->GetObjectReference();
                                               const std::string kModel = ModelOf(pBase);
                                               if (!kModel.empty())
                                                   printf("Cooking:   %s (%s)\n", kModel.c_str(), GetEditorID(pBase));
                                               return ++*(int*)aiShown < 60;
                                           },
                                           (intptr_t)&iShown);
}

// Kept for the firewood and sack looks: the file name starts with the word.
bool FileStartsWith(const std::string& akModel, const char* apWord)
{
    return FileOf(akModel).compare(0, strlen(apWord), apWord) == 0;
}

// The game's own objects to put up: a tent, a bedroll to sleep on, and a campfire (a light, so it glows).
TESBoundObject* s_apWorld[3];
TESBoundObject* s_pFireLogs = 0;   // under the campfire's flames
bool s_bWorldFound = false;

bool HasWord(const char* apText, const char* apWord)
{
    return Lower(apText).find(apWord) != std::string::npos;
}

void FindWorldObjects()
{
    if (s_bWorldFound)
        return;
    s_bWorldFound = true;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (!IsGameForm(p))
            continue;
        const UInt8 eType = p->GetFormType();
        if (eType != STAT_ID && eType != FURN_ID && eType != LIGH_ID)
            continue;
        const std::string kModel = ModelOf(p);
        if (kModel.empty())
            continue;
        const char* pcID = GetEditorID(p);
        if (!s_apWorld[PLACED_TENT] && eType == STAT_ID && IsTentModel(kModel))
            s_apWorld[PLACED_TENT] = (TESBoundObject*)p;
        else if (!s_apWorld[PLACED_BEDROLL] && eType == FURN_ID && (IsBedrollModel(kModel) || HasWord(pcID, "bedroll")))
            s_apWorld[PLACED_BEDROLL] = (TESBoundObject*)p;
        else if (!s_pFireLogs && eType == STAT_ID && IsFireLogsModel(kModel))
            s_pFireLogs = (TESBoundObject*)p;
        // flames that light up: the smallest open fire light the game has
        else if (eType == LIGH_ID && FileOf(kModel) == "fireopensmall.nif" &&
                 (!s_apWorld[PLACED_FIRE] || Lower(pcID).compare(0, 13, "fireopensmall") == 0))
            s_apWorld[PLACED_FIRE] = (TESBoundObject*)p;
    }
    // in the game's output, to find the right ones when a game or mod names them otherwise
    printf("Camping: tent: %s\n", s_apWorld[PLACED_TENT] ? ModelOf(s_apWorld[PLACED_TENT]).c_str() : "none found");
    printf("Camping: bedroll: %s\n", s_apWorld[PLACED_BEDROLL] ? ModelOf(s_apWorld[PLACED_BEDROLL]).c_str() : "none found");
    printf("Camping: campfire: %s on %s\n", s_apWorld[PLACED_FIRE] ? GetEditorID(s_apWorld[PLACED_FIRE]) : "no flames",
           s_pFireLogs ? ModelOf(s_pFireLogs).c_str() : "no logs");
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
        if (IsGameForm(p) && InTentsFolder(ModelOf(p)))
            printf("Camping:   in the tents folder: %s (%s)\n", ModelOf(p).c_str(), GetEditorID(p));
    if (!s_apWorld[PLACED_TENT] || !s_apWorld[PLACED_BEDROLL])
    {
        int iShown = 0;
        static const char* const kaWords[] = {"tent", "bed", "roll", "sleep", "camp", "cot", "hammock", 0};
        for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p && iShown < 200; p = p->GetNext())
        {
            const UInt8 eType = p->GetFormType();
            if (!IsGameForm(p) || (eType != STAT_ID && eType != FURN_ID && eType != ACTI_ID))
                continue;
            const std::string kModel = ModelOf(p), kID = Lower(GetEditorID(p));
            if (kModel.compare(0, 5, "fire\\") == 0 || kModel.find("firefly") != std::string::npos)
                continue;
            bool bMatch = false;
            for (const char* const* w = kaWords; *w && !bMatch; ++w)
                bMatch = FileOf(kModel).find(*w) != std::string::npos || kID.find(*w) != std::string::npos;
            if (!bMatch)
                continue;
            printf("Camping:   candidate %s %s (%s)\n",
                   eType == STAT_ID ? "static" : eType == FURN_ID ? "furniture" : "activator", kModel.c_str(),
                   GetEditorID(p));
            ++iShown;
        }
    }
    fflush(stdout);
}

TESForm* MadeForm(UInt32 auiID, UInt8 aeType)
{
    TESForm* pForm = auiID ? TESForm::GetFormByNumericID(auiID) : 0;
    return pForm && pForm->GetFormType() == aeType ? pForm : 0;
}

// A camping item: a misc item without a script, given a name, a look and a price.
TESObjectMISC* MadeItem(int aiItem)
{
    if (TESForm* pMade = MadeForm(s_kState.auiItem[aiItem], MISC_ID))
        return (TESObjectMISC*)pMade;
    FindWorldObjects();
    TESObjectMISC* pBase = 0;
    std::string kLook;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (!IsGameForm(p))
            continue;
        const std::string kModel = ModelOf(p);
        if (p->GetFormType() == MISC_ID && !pBase && !((TESObjectMISC*)p)->GetFormScript() &&
            !(p->GetFormFlags() & TESForm::kFormFlags_QuestItem))
            pBase = (TESObjectMISC*)p;
        if (kLook.empty() && aiItem == FIREWOOD && FileStartsWith(kModel, "firewood"))
            kLook = ((TESModel*)dynamic_cast<TESModel*>(p))->GetModel();
        if (kLook.empty() && aiItem == TENT_KIT && FileStartsWith(kModel, "sack"))
            kLook = ((TESModel*)dynamic_cast<TESModel*>(p))->GetModel();
    }
    if (kLook.empty() && aiItem != FIREWOOD && s_apWorld[PLACED_BEDROLL])
        kLook = dynamic_cast<TESModel*>(s_apWorld[PLACED_BEDROLL])->GetModel();
    if (!pBase)
        return 0;
    TESObjectMISC* pItem = (TESObjectMISC*)TESDataHandler::CreateFormOfType(MISC_ID);
    if (!pItem)
        return 0;
    pItem->Copy(pBase);
    pDataHandler->AddFormToDataHandler(pItem);
    pSaveLoadGame->AddCreatedBaseObject(pItem);
    pItem->SetFullName(kaItemName[aiItem]);
    if (!kLook.empty())
        pItem->SetModel(kLook.c_str());
    pItem->SetFormValue(kaItemValue[aiItem]);
    pItem->SetFormWeight(aiItem == FIREWOOD ? 2.0f : (aiItem == TENT_KIT ? 12.0f : 5.0f));
    pItem->SetFormFlags(pItem->GetFormFlags() & ~TESForm::kFormFlags_QuestItem);
    s_kState.auiItem[aiItem] = pItem->GetFormID();
    return pItem;
}

InventoryChanges* Inventory(TESObjectREFR* apRef)
{
    return apRef->GetExtra() ? apRef->GetExtra()->GetContainerChanges() : 0;
}

int Count(int aiItem)
{
    TESForm* pForm = MadeForm(s_kState.auiItem[aiItem], MISC_ID);
    InventoryChanges* pInventory = Inventory(pPlayer);
    return pForm && pInventory ? pInventory->GetObjectCount((TESBoundObject*)pForm) : 0;
}

void Take(int aiItem, int aiCount)
{
    if (TESForm* pForm = MadeForm(s_kState.auiItem[aiItem], MISC_ID))
        pPlayer->RemoveItem((TESBoundObject*)pForm, 0, aiCount, false, false, 0, 0, 0, true, false);
}

void Give(int aiItem, int aiCount)
{
    if (TESObjectMISC* pItem = MadeItem(aiItem))
        pPlayer->AddBoundObjectItem(pItem, 0, aiCount);
}

// Pelts and hides: any ingredient or misc item named so.
int CountPelts(std::vector<std::pair<TESBoundObject*, int>>* apFound)
{
    InventoryChanges* pInventory = Inventory(pPlayer);
    if (!pInventory)
        return 0;
    int iTotal = 0;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if ((p->GetFormType() != INGR_ID && p->GetFormType() != MISC_ID) || p->GetDelete())
            continue;
        TESFullName* pName = dynamic_cast<TESFullName*>(p);
        const std::string kName = Lower(pName ? pName->GetFullName() : "");
        if (kName.find("pelt") == std::string::npos && kName.find("hide") == std::string::npos &&
            kName.find("fur") == std::string::npos)
            continue;
        if (kName.find("hidden") != std::string::npos || kName.find("furnish") != std::string::npos)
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

void TakePelts(int aiCount)
{
    std::vector<std::pair<TESBoundObject*, int>> kFound;
    CountPelts(&kFound);
    for (auto& r : kFound)
    {
        if (aiCount <= 0)
            break;
        const int n = r.second < aiCount ? r.second : aiCount;
        pPlayer->RemoveItem(r.first, 0, n, false, false, 0, 0, 0, true, false);
        aiCount -= n;
    }
}

// A spot on the ground in front of the player, facing back at them.
TESObjectREFR* PutUpBase(TESBoundObject* apBase, int aiKind, float afDistance, float afTurn, float afRaise)
{
    if (!apBase)
        return 0;
    const NiPoint3& rFeet = pPlayer->GetLocationOnReference();
    const float fHeading = pPlayer->GetAngleOnReference().z;
    NiPoint3 kPos(rFeet.x + sinf(fHeading) * afDistance, rFeet.y + cosf(fHeading) * afDistance, rFeet.z);
    float fLand = kPos.z;
    if (tes && tes->GetLandHeight(kPos, fLand) && fabsf(fLand - kPos.z) < 150.0f)
        kPos.z = fLand;
    kPos.z += afRaise;
    NiPoint3 kAngle(0.0f, 0.0f, fHeading + afTurn);
    TESObjectREFR* pRef = pDataHandler->CreateReferenceAtLocation(apBase, kPos, kAngle, pPlayer->GetParentCell(),
                                                                  pPlayer->GetWorldSpace(), 0);
    if (pRef)
        s_kState.kPlaced.push_back({pRef->GetFormID(), (UInt32)aiKind});
    return pRef;
}

TESObjectREFR* PutUp(int aiKind, float afDistance, float afTurn)
{
    FindWorldObjects();
    return PutUpBase(s_apWorld[aiKind], aiKind, afDistance, afTurn, 0.0f);
}

TESObjectREFR* RefOf(const PlacedRef& arPlaced)
{
    return dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arPlaced.uiID));
}

float DistanceTo(TESObjectREFR* apRef)
{
    const NiPoint3& a = pPlayer->GetLocationOnReference();
    const NiPoint3& b = apRef->GetLocationOnReference();
    return sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z));
}

// In the player's cell, or outdoors in the same world: a camp by a cell's edge is in the next cell.
bool SameSpace(TESObjectREFR* apRef)
{
    TESObjectCELL* pCell = apRef->GetParentCell();
    TESObjectCELL* pHere = pPlayer->GetParentCell();
    if (pCell == pHere)
        return true;
    return pCell && pHere && !pCell->GetInterior() && !pHere->GetInterior() &&
           apRef->GetWorldSpace() == pPlayer->GetWorldSpace();
}

// The player's own camp things within a distance, of a kind (-1 any).
TESObjectREFR* NearPlaced(int aiKind, float afRange)
{
    for (const PlacedRef& r : s_kState.kPlaced)
    {
        TESObjectREFR* pRef = RefOf(r);
        if (pRef && (aiKind < 0 || (int)r.uiKind == aiKind) && SameSpace(pRef) && DistanceTo(pRef) < afRange)
            return pRef;
    }
    return 0;
}

// Any tent or campfire close by counts, the player's own or one already in the world.
struct NearSearch
{
    int iKind;
    bool bFound;
};

bool NearWorld(int aiKind, float afRange)
{
    // the player's own campfire counts for cooking (kind 3, any fire) too
    if (NearPlaced(aiKind == 3 ? PLACED_FIRE : aiKind, afRange))
        return true;
    FindWorldObjects();
    NearSearch kSearch = {aiKind, false};
    pDataHandler->EnumReferencesCloseToRef(pPlayer, afRange, pPlayer->GetLocationOnReference(), afRange,
                                           [](TESObjectREFR* apRef, intptr_t aiData) -> bool {
                                               NearSearch* pSearch = (NearSearch*)aiData;
                                               const std::string kModel = ModelOf(apRef->GetObjectReference());
                                               if (pSearch->iKind == PLACED_TENT ? IsTentModel(kModel)
                                                   : pSearch->iKind == PLACED_FIRE ? IsCampfireModel(kModel)
                                                                                   : IsCookingFireModel(kModel))
                                                   pSearch->bFound = true;
                                               return !pSearch->bFound;
                                           },
                                           (intptr_t)&kSearch);
    return kSearch.bFound;
}

void Say(const char* apText)
{
    Interface::ShowText(apText, 0, 1, -1.0f);
}

// ---- Placing: what was put up follows the player's view until it is set down

struct Placing
{
    std::vector<std::pair<TESObjectREFR*, float>> kRefs;   // the references and how far each sits above the spot
    std::vector<bool> kOnGround;   // stays on the ground when the rest is raised (a tent's bedroll)
    int iKit = -1;          // the item it costs when set down; -1 none (a campfire's firewood is taken at the start)
    int iWood = 0;          // firewood to take when set down
    float fDistance = 260.0f, fTurn = 3.1415927f, fRaise = 0.0f;
    TESObjectCELL* pCell = 0;
    bool bActive = false;
};
Placing s_kPlacing;

void MoveRef(TESObjectREFR* apRef, const NiPoint3& arPos, float afHeading)
{
    apRef->SetLocationOnReference(arPos);
    apRef->SetAngleOnReferenceZ(afHeading);
    if (NiNode* p3D = (NiNode*)apRef->Get3D())
    {
        p3D->SetTranslate(arPos);
        p3D->SetRotate(apRef->GetOrientation());
        bhkNiCollisionObject::ResetSim(p3D, true);
        p3D->Update(0.0f, false);
    }
}

void PlaceNow()
{
    const NiPoint3& rFeet = pPlayer->GetLocationOnReference();
    const float fHeading = pPlayer->GetAngleOnReference().z;
    NiPoint3 kPos(rFeet.x + sinf(fHeading) * s_kPlacing.fDistance, rFeet.y + cosf(fHeading) * s_kPlacing.fDistance,
                  rFeet.z);
    float fLand = kPos.z;
    if (tes && tes->GetLandHeight(kPos, fLand) && fabsf(fLand - kPos.z) < 300.0f)
        kPos.z = fLand;
    for (size_t i = 0; i < s_kPlacing.kRefs.size(); ++i)
    {
        const bool bOnGround = i < s_kPlacing.kOnGround.size() && s_kPlacing.kOnGround[i];
        const float fZ = kPos.z + s_kPlacing.kRefs[i].second + (bOnGround ? 0.0f : s_kPlacing.fRaise);
        MoveRef(s_kPlacing.kRefs[i].first, NiPoint3(kPos.x, kPos.y, fZ), fHeading + s_kPlacing.fTurn);
    }
}

// Set down: each moved reference is put up anew where it now is, since a static's collision doesn't follow a move.
void Renew()
{
    for (auto& r : s_kPlacing.kRefs)
    {
        TESObjectREFR* pOld = r.first;
        TESBoundObject* pBase = (TESBoundObject*)pOld->GetObjectReference();
        const NiPoint3 kPos = pOld->GetLocationOnReference();
        const NiPoint3 kAngle = pOld->GetAngleOnReference();
        TESObjectREFR* pNew = pBase ? pDataHandler->CreateReferenceAtLocation(pBase, kPos, kAngle, pPlayer->GetParentCell(),
                                                                              pPlayer->GetWorldSpace(), 0)
                                    : 0;
        if (!pNew)
            continue;
        for (PlacedRef& rPlaced : s_kState.kPlaced)
            if (rPlaced.uiID == pOld->GetFormID())
                rPlaced.uiID = pNew->GetFormID();
        pOld->Disable();
        pOld->SetDelete(true);
        r.first = pNew;
    }
}

void StartPlacing(int aiKit, int aiWood, float afDistance)
{
    s_kPlacing.iKit = aiKit;
    s_kPlacing.iWood = aiWood;
    s_kPlacing.fDistance = afDistance;
    s_kPlacing.fTurn = aiWood ? 0.0f : 3.1415927f;
    s_kPlacing.fRaise = 0.0f;
    s_kPlacing.pCell = pPlayer->GetParentCell();
    s_kPlacing.bActive = true;
    PlaceNow();
    Say("Look where it should go. Arrows: turn and raise. Page Up/Down: nearer or farther. E: set down. Backspace: "
        "cancel.");
}

void StopPlacing(bool abKeep)
{
    if (!s_kPlacing.bActive)
        return;
    s_kPlacing.bActive = false;
    if (abKeep)
    {
        Renew();
        if (s_kPlacing.iKit >= 0)
            Take(s_kPlacing.iKit, 1);
        if (s_kPlacing.iWood)
            Take(FIREWOOD, s_kPlacing.iWood);
        Say(s_kPlacing.iWood ? "You build a campfire." : s_kPlacing.iKit == TENT_KIT ? "You pitch your tent."
                                                                                    : "You lay out your bedroll.");
    }
    else
    {
        for (auto& r : s_kPlacing.kRefs)
        {
            for (size_t i = 0; i < s_kState.kPlaced.size(); ++i)
                if (s_kState.kPlaced[i].uiID == r.first->GetFormID())
                {
                    s_kState.kPlaced.erase(s_kState.kPlaced.begin() + i);
                    break;
                }
            r.first->Disable();
            r.first->SetDelete(true);
        }
    }
    s_kPlacing.kRefs.clear();
    s_kPlacing.kOnGround.clear();
}

void UpdatePlacing()
{
    using Clock = std::chrono::steady_clock;
    static Clock::time_point s_kLast = Clock::now();
    const Clock::time_point kNow = Clock::now();
    float fSeconds = std::chrono::duration<float>(kNow - s_kLast).count();
    s_kLast = kNow;
    if (!s_kPlacing.bActive)
        return;
    if (fSeconds > 0.1f)
        fSeconds = 0.1f;
    if (pPlayer->GetParentCell() != s_kPlacing.pCell)
    {
        StopPlacing(false);
        return;
    }
    if (Interface::GetMenuMode())
        return;
    using hfw::game::IsKeyDown;
    if (IsKeyDown(0xCB))   // left arrow
        s_kPlacing.fTurn -= 1.6f * fSeconds;
    if (IsKeyDown(0xCD))   // right arrow
        s_kPlacing.fTurn += 1.6f * fSeconds;
    if (IsKeyDown(0xC8))   // up arrow
        s_kPlacing.fRaise += 60.0f * fSeconds;
    if (IsKeyDown(0xD0))   // down arrow
        s_kPlacing.fRaise -= 60.0f * fSeconds;
    if (IsKeyDown(0xC9))   // page up
        s_kPlacing.fDistance += 200.0f * fSeconds;
    if (IsKeyDown(0xD1))   // page down
        s_kPlacing.fDistance -= 200.0f * fSeconds;
    s_kPlacing.fRaise = s_kPlacing.fRaise < -200.0f ? -200.0f : (s_kPlacing.fRaise > 200.0f ? 200.0f : s_kPlacing.fRaise);
    s_kPlacing.fDistance = s_kPlacing.fDistance < 80.0f ? 80.0f : (s_kPlacing.fDistance > 800.0f ? 800.0f : s_kPlacing.fDistance);
    PlaceNow();
    static bool s_bSet = false, s_bCancel = false;
    const bool bSet = IsKeyDown(0x12), bCancel = IsKeyDown(0x0E);   // E, Backspace
    if (bSet && !s_bSet)
        StopPlacing(true);
    else if (bCancel && !s_bCancel)
        StopPlacing(false);
    s_bSet = bSet;
    s_bCancel = bCancel;
}

enum Choice
{
    CHOICE_GATHER,
    CHOICE_FIRE,
    CHOICE_TENT,
    CHOICE_BEDROLL,
    CHOICE_COOK,
    CHOICE_CRAFT,
    CHOICE_BENCH,
    CHOICE_PACK,
    CHOICE_CANCEL,
    CHOICE_COUNT
};

bool s_bIndoorMenu = false;   // the camp key's menu indoors: cooking, a bench

void OnMenuChoice()
{
    s_iChoice = Interface::GetMessageMenuResult();
    if (s_bIndoorMenu)
        return;
    // the menu was shown without the buttons whose setting is off
    if (!cooking::On() && s_iChoice >= CHOICE_COOK)
        ++s_iChoice;
    if (!alchemybench::On() && s_iChoice >= CHOICE_BENCH)
        ++s_iChoice;
}

const int kCookingFire = 3;          // NearWorld's kind for any fire to cook at
const float kCookingRange = 400.0f;

bool NearCookingFire()
{
    if (NearWorld(kCookingFire, kCookingRange))
        return true;
    LogNearby(kCookingRange);
    return false;
}

void OpenMenu()
{
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    s_bIndoorMenu = false;
    if (!pCell || pCell->GetInterior())
    {
        // indoors the camp key cooks at a fireplace and builds a bench, at home or wherever the player likes
        const bool bCook = pCell && cooking::On() && NearCookingFire();
        if (!pCell || (!bCook && !alchemybench::On()))
        {
            Say("You can only make camp outdoors.");
            return;
        }
        s_bIndoorMenu = true;
        Interface::CreateMessageMenu("Indoors", OnMenuChoice, 0, bCook ? "Cook at the fire" : "Cook (no fire nearby)",
                                     alchemybench::On() ? alchemybench::CostText() : "Cancel", "Cancel",
                                     (const char*)0);
        return;
    }
    const int iWood = Count(FIREWOOD), iPelts = CountPelts(0), iTents = Count(TENT_KIT), iBedrolls = Count(BEDROLL_KIT);
    char szText[256], szFire[64], szTent[64], szBedroll[64];
    snprintf(szText, sizeof(szText), "Make camp\n\nFirewood: %d    Pelts and hides: %d\nTent kits: %d    Bedrolls: %d",
             iWood, iPelts, iTents, iBedrolls);
    snprintf(szFire, sizeof(szFire), "Build a campfire (%d firewood)", kWoodForFire);
    if (iTents > 0)
        snprintf(szTent, sizeof(szTent), "Pitch a tent");
    else
        snprintf(szTent, sizeof(szTent), "Make a tent kit (%d firewood, %d pelts)", kWoodForTent, kPeltsForTent);
    if (iBedrolls > 0)
        snprintf(szBedroll, sizeof(szBedroll), "Lay out a bedroll");
    else
        snprintf(szBedroll, sizeof(szBedroll), "Make a bedroll (%d pelts)", kPeltsForBedroll);
    s_iChoice = -1;
    // the buttons the settings leave out are skipped, and OnMenuChoice counts past them
    std::vector<const char*> kButtons = {"Gather firewood", szFire, szTent, szBedroll};
    if (cooking::On())
        kButtons.push_back("Cook at the fire");
    kButtons.push_back("Craft arrows and torches");
    if (alchemybench::On())
        kButtons.push_back(alchemybench::CostText());
    kButtons.push_back("Pack up camp");
    kButtons.push_back("Cancel");
    kButtons.resize(10, (const char*)0);
    Interface::CreateMessageMenu(szText, OnMenuChoice, 0, kButtons[0], kButtons[1], kButtons[2], kButtons[3],
                                 kButtons[4], kButtons[5], kButtons[6], kButtons[7], kButtons[8], kButtons[9],
                                 (const char*)0);
}

void HandleChoice(int aiChoice)
{
    if (s_bIndoorMenu)
    {
        s_bIndoorMenu = false;
        if (aiChoice == 0)
        {
            if (NearCookingFire())
                cooking::OpenMenu();
            else
                Say("You need to be next to a fire to cook.");
        }
        else if (aiChoice == 1 && alchemybench::On())
            alchemybench::Build();
        return;
    }
    FindWorldObjects();
    switch (aiChoice)
    {
    case CHOICE_GATHER:
    {
        const double dNow = GameHours();
        if (dNow - s_kState.dLastGather < 1.0)
        {
            Say("You've gathered the dry wood around here. Try again in an hour.");
            return;
        }
        s_kState.dLastGather = dNow;
        const int n = 2 + rand() % 3;
        Give(FIREWOOD, n);
        char sz[64];
        snprintf(sz, sizeof(sz), "You gather %d pieces of firewood.", n);
        Say(sz);
        return;
    }
    case CHOICE_FIRE:
        if (!s_apWorld[PLACED_FIRE])
            Say("Campfires aren't available in your game data.");
        else if (Count(FIREWOOD) < kWoodForFire)
            Say("You need more firewood.");
        else if (TESObjectREFR* pFlame = PutUp(PLACED_FIRE, 150.0f, 0.0f))
        {
            s_kPlacing.kRefs = {{pFlame, 0.0f}};
            if (TESObjectREFR* pLogs = s_pFireLogs ? PutUpBase(s_pFireLogs, PLACED_FIRE, 150.0f, 0.0f, -4.0f) : 0)
                s_kPlacing.kRefs.push_back({pLogs, -4.0f});
            StartPlacing(-1, kWoodForFire, 150.0f);
        }
        return;
    case CHOICE_TENT:
        if (Count(TENT_KIT) > 0)
        {
            if (!s_apWorld[PLACED_TENT] || !s_apWorld[PLACED_BEDROLL])
                Say("Tents aren't available in your game data.");
            else if (TESObjectREFR* pTent = PutUp(PLACED_TENT, 260.0f, 3.1415927f))
            {
                s_kPlacing.kRefs = {{pTent, 0.0f}};
                s_kPlacing.kOnGround = {false};
                if (TESObjectREFR* pBed = PutUp(PLACED_BEDROLL, 260.0f, 3.1415927f))   // somewhere to sleep in it
                {
                    s_kPlacing.kRefs.push_back({pBed, 0.0f});
                    s_kPlacing.kOnGround.push_back(true);   // on the ground, however high the tent is set
                }
                StartPlacing(TENT_KIT, 0, 260.0f);
            }
        }
        else if (Count(FIREWOOD) < kWoodForTent || CountPelts(0) < kPeltsForTent)
            Say("You need more firewood and pelts to make a tent kit.");
        else
        {
            Take(FIREWOOD, kWoodForTent);
            TakePelts(kPeltsForTent);
            Give(TENT_KIT, 1);
            Say("You make a tent kit.");
        }
        return;
    case CHOICE_BEDROLL:
        if (Count(BEDROLL_KIT) > 0)
        {
            if (!s_apWorld[PLACED_BEDROLL])
                Say("Bedrolls aren't available in your game data.");
            else if (TESObjectREFR* pBed = PutUp(PLACED_BEDROLL, 150.0f, 3.1415927f))
            {
                s_kPlacing.kRefs = {{pBed, 0.0f}};
                StartPlacing(BEDROLL_KIT, 0, 150.0f);
            }
        }
        else if (CountPelts(0) < kPeltsForBedroll)
            Say("You need more pelts to make a bedroll.");
        else
        {
            TakePelts(kPeltsForBedroll);
            Give(BEDROLL_KIT, 1);
            Say("You make a bedroll.");
        }
        return;
    case CHOICE_COOK:
        if (NearCookingFire())
            cooking::OpenMenu();
        else
            Say("You need to be next to a fire to cook.");
        return;
    case CHOICE_CRAFT:
        cooking::OpenCraftMenu();
        return;
    case CHOICE_BENCH:
        alchemybench::Build();
        return;
    case CHOICE_PACK:
    {
        int aiBack[3] = {};
        for (size_t i = 0; i < s_kState.kPlaced.size();)
        {
            TESObjectREFR* pRef = RefOf(s_kState.kPlaced[i]);
            if (pRef && pRef->GetParentCell() == pPlayer->GetParentCell() && DistanceTo(pRef) > 1500.0f)
            {
                ++i;
                continue;
            }
            if (pRef)
            {
                ++aiBack[s_kState.kPlaced[i].uiKind];
                pRef->Disable();
                pRef->SetDelete(true);
            }
            s_kState.kPlaced.erase(s_kState.kPlaced.begin() + i);
        }
        // a tent's bedroll goes back in the tent kit
        const int iBedrolls = aiBack[PLACED_BEDROLL] - aiBack[PLACED_TENT];
        if (aiBack[PLACED_TENT])
            Give(TENT_KIT, aiBack[PLACED_TENT]);
        if (iBedrolls > 0)
            Give(BEDROLL_KIT, iBedrolls);
        Say(aiBack[0] + aiBack[1] + aiBack[2] ? "You pack up your camp." : "There's no camp of yours nearby.");
        return;
    }
    default:
        return;
    }
}
}   // namespace

void camping::Update()
{
    cooking::Update();
    UpdatePlacing();
    if (s_iChoice >= 0)
    {
        const int iChoice = s_iChoice;
        s_iChoice = -1;
        HandleChoice(iChoice);
    }
    static bool s_bWasDown = false;
    const bool bDown = bCamping.uValue.b && iCampKey.uValue.i > 0 && hfw::game::IsKeyDown((uint16_t)iCampKey.uValue.i);
    const bool bPressed = bDown && !s_bWasDown;
    s_bWasDown = bDown;
    if (bPressed && !Interface::GetMenuMode())
    {
        if (s_kPlacing.bActive)
            StopPlacing(false);   // the camp key cancels too
        else
            OpenMenu();
    }
}

bool camping::IsPlacing()
{
    return s_kPlacing.bActive;
}

float camping::RestFactor()
{
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    if (!bCamping.uValue.b || !pCell || pCell->GetInterior())
        return 1.0f;
    return NearWorld(PLACED_TENT, 400.0f) ? fTentRest.uValue.f : fOutdoorRest.uValue.f;
}

bool camping::OnHourSlept()
{
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    if (!bCamping.uValue.b || !pCell || pCell->GetInterior() || fAmbushChance.uValue.f <= 0.0f)
        return false;
    float fChance = fAmbushChance.uValue.f;
    if (NearWorld(PLACED_TENT, 400.0f))
        fChance /= 3.0f;
    if (NearWorld(PLACED_FIRE, 600.0f))
        fChance /= 2.0f;
    if (rand() % 10000 >= (int)(fChance * 100.0f))
        return false;
    // something finds the camp: a creature or bandit from the game's own lists, some way off
    static std::vector<TESLevCreature*> s_kLists;
    static bool s_bListed = false;
    if (!s_bListed)
    {
        s_bListed = true;
        for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
        {
            if (p->GetFormType() != LVLC_ID || !IsGameForm(p))
                continue;
            const std::string kID = Lower(GetEditorID(p));
            if (kID.find("wilderness") != std::string::npos || kID.find("bandit") != std::string::npos ||
                kID.find("marauder") != std::string::npos || kID.find("beast") != std::string::npos)
                s_kLists.push_back((TESLevCreature*)p);
        }
    }
    pPlayer->SetSleeping(1, true);   // wakes after this hour
    if (!s_kLists.empty())
    {
        TESLevCreature* pList = s_kLists[rand() % s_kLists.size()];
        TESContainer kFound;
        pList->CalculateCurrentFormList((UInt16)pPlayer->GetLevel(), 1, &kFound);
        const NiPoint3& rFeet = pPlayer->GetLocationOnReference();
        const float fAngle = (float)(rand() % 628) / 100.0f;
        NiPoint3 kPos(rFeet.x + sinf(fAngle) * 900.0f, rFeet.y + cosf(fAngle) * 900.0f, rFeet.z + 50.0f);
        float fLand = kPos.z;
        if (tes && tes->GetLandHeight(kPos, fLand))
            kPos.z = fLand + 20.0f;
        NiPoint3 kTurn(0.0f, 0.0f, fAngle + 3.1415927f);
        for (BSSimpleList<ContainerObject*>* p = kFound.GetObjectList(); p && !p->IsEmpty(); p = p->m_pkNext)
        {
            ContainerObject* pObject = p->m_item;
            if (!pObject || !pObject->pObj)
                continue;
            TESObjectREFR* pRef = pDataHandler->CreateReferenceAtLocation(
                pObject->pObj, kPos, kTurn, pPlayer->GetParentCell(), pPlayer->GetWorldSpace(), 0);
            if (pRef)
            {
                pRef->SetTemplateActorBase(pList->GetTemplateActorBase());
                pRef->SetLeveledCreature(true);
            }
        }
    }
    Say("Something approaches your camp, and you wake!");
    return true;
}

void camping::OnBarter(TESObjectREFR* apMerchant)
{
    if (!bSurvival.uValue.b || !bCamping.uValue.b || !bMerchantGear.uValue.b || !apMerchant ||
        !apMerchant->IsActor())
        return;
    TESActorBase* pBase = dynamic_cast<TESActorBase*>(apMerchant->GetObjectReference());
    TESObjectMISC* apItems[ITEM_COUNT];
    for (int i = 0; i < ITEM_COUNT; ++i)
        apItems[i] = MadeItem(i);
    if (!pBase || !apItems[FIREWOOD] || !pBase->TESAIForm::SellBuysItem(apItems[FIREWOOD]))
        return;
    // the goods go in the merchant's chest, which the game restocks now and then; ours come back the next time
    TESObjectREFR* pChest = apMerchant->GetExtra() ? apMerchant->GetExtra()->GetMerchantContainer() : 0;
    TESObjectREFR* pTo = pChest ? pChest : apMerchant;
    InventoryChanges* pInventory = Inventory(pTo);
    const int kaStock[ITEM_COUNT] = {10, 1, 2};
    for (int i = 0; i < ITEM_COUNT; ++i)
    {
        if (!apItems[i])
            continue;
        const int iHas = pInventory ? pInventory->GetObjectCount(apItems[i]) : 0;
        if (iHas < kaStock[i])
            pTo->AddBoundObjectItem(apItems[i], 0, kaStock[i] - iHas);
    }
}

void camping::Save(OBSESerializationInterface* apIntfc)
{
    apIntfc->OpenRecord('IDKC', 1);
    apIntfc->WriteRecordData(s_kState.auiItem, sizeof(s_kState.auiItem));
    apIntfc->WriteRecordData(&s_kState.dLastGather, sizeof(s_kState.dLastGather));
    const UInt32 uiCount = (UInt32)s_kState.kPlaced.size();
    apIntfc->WriteRecordData(&uiCount, sizeof(uiCount));
    if (uiCount)
        apIntfc->WriteRecordData(s_kState.kPlaced.data(), uiCount * sizeof(PlacedRef));
}

void camping::Load(OBSESerializationInterface* apIntfc, UInt32 auiLength)
{
    Reset();
    const UInt32 uiHead = sizeof(s_kState.auiItem) + sizeof(s_kState.dLastGather) + sizeof(UInt32);
    if (auiLength < uiHead)
        return;
    UInt32 auiItem[ITEM_COUNT];
    apIntfc->ReadRecordData(auiItem, sizeof(auiItem));
    apIntfc->ReadRecordData(&s_kState.dLastGather, sizeof(s_kState.dLastGather));
    UInt32 uiCount = 0;
    apIntfc->ReadRecordData(&uiCount, sizeof(uiCount));
    // created forms and references keep their ids through a save; ResolveRefID maps them anyway
    for (int i = 0; i < ITEM_COUNT; ++i)
        s_kState.auiItem[i] = auiItem[i] && apIntfc->ResolveRefID(auiItem[i], &auiItem[i]) ? auiItem[i] : 0;
    for (UInt32 i = 0; i < uiCount && auiLength >= uiHead + (i + 1) * sizeof(PlacedRef); ++i)
    {
        PlacedRef kRef;
        apIntfc->ReadRecordData(&kRef, sizeof(kRef));
        if (kRef.uiKind <= PLACED_FIRE && apIntfc->ResolveRefID(kRef.uiID, &kRef.uiID))
            s_kState.kPlaced.push_back(kRef);
    }
}

void camping::Reset()
{
    s_kPlacing = Placing();
    s_kState = State();
    s_iChoice = -1;
}

int camping::Firewood()
{
    return Count(FIREWOOD);
}

void camping::TakeFirewood(int aiCount)
{
    Take(FIREWOOD, aiCount);
}

void camping::GiveFirewood(int aiCount)
{
    Give(FIREWOOD, aiCount);
}

// ---- Woodcutting: an axe swung at a tree

extern SettingT<INISettingCollection> bSurvival;
SettingT<INISettingCollection> bWoodcutting("bWoodcutting:Survival", true);

namespace
{
const int kStrikesPerPiece = 3, kPiecesPerTree = 6;   // a tree gives this much a day

struct Chopped
{
    int iStrikes = 0, iPieces = 0;
    double dDay = 0.0;
};
std::unordered_map<UInt32, Chopped> s_kChopped;

bool HasAxeWord(const char* apText)
{
    std::string k = apText ? apText : "";
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    for (const char* pWord : {"axe", "hatchet", "waraxe", "battleaxe"})
    {
        const size_t n = strlen(pWord);
        for (size_t i = k.find(pWord); i != std::string::npos; i = k.find(pWord, i + 1))
            if ((i == 0 || !isalpha((unsigned char)k[i - 1])) &&
                (i + n >= k.size() || !isalpha((unsigned char)k[i + n]) || k[i + n] == 's'))
                return true;
    }
    return false;
}

// An axe by its name or its model's: "War Axe", "Battle Axe", a mod's "Woodcutter's Axe".
bool IsAxe(TESForm* apWeapon)
{
    if (!apWeapon || apWeapon->GetFormType() != WEAP_ID)
        return false;
    TESFullName* pName = dynamic_cast<TESFullName*>(apWeapon);
    TESModel* pModel = dynamic_cast<TESModel*>(apWeapon);
    if (pName && HasAxeWord(pName->GetFullName()))
        return true;
    const std::string kModel = pModel && pModel->GetModel() ? FileOf(Lower(pModel->GetModel())) : "";
    return kModel.find("axe") != std::string::npos && kModel.find("pickaxe") == std::string::npos;
}

bool IsTree(TESForm* apBase)
{
    if (!apBase)
        return false;
    if (apBase->GetFormType() == TREE_ID)
        return true;
    // a mod's tree made as a static
    if (apBase->GetFormType() != STAT_ID)
        return false;
    const std::string kModel = ModelOf(apBase);
    return kModel.find("trees\\") != std::string::npos || FileStartsWith(kModel, "tree");
}

// The tree the player faces within an axe's reach, its trunk being the reference's place.
TESObjectREFR* TreeInReach()
{
    struct Search
    {
        TESObjectREFR* pBest = 0;
        float fBest = 1e9f;
        NiPoint3 kFrom;
        float fHeading;
    } k;
    k.kFrom = pPlayer->GetLocationOnReference();
    k.fHeading = pPlayer->GetHeading();
    const float fReach = 190.0f * pPlayer->GetScale();
    pDataHandler->EnumReferencesCloseToRef(pPlayer, fReach, k.kFrom, fReach,
                                           [](TESObjectREFR* apRef, intptr_t aiSearch) -> bool {
                                               Search* p = (Search*)aiSearch;
                                               if (apRef->GetDisabled() || !IsTree(apRef->GetObjectReference()))
                                                   return true;
                                               const NiPoint3 kTo = apRef->GetLocationOnReference() - p->kFrom;
                                               const float fFlat = sqrtf(kTo.x * kTo.x + kTo.y * kTo.y);
                                               if (fFlat < 1.0f || fabsf(kTo.z) > 200.0f)
                                                   return true;
                                               // in front: within 55 degrees of where the player faces
                                               const float fFacing =
                                                   (kTo.x * sinf(p->fHeading) + kTo.y * cosf(p->fHeading)) / fFlat;
                                               if (fFacing > 0.57f && fFlat < p->fBest)
                                               {
                                                   p->fBest = fFlat;
                                                   p->pBest = apRef;
                                               }
                                               return true;
                                           },
                                           (intptr_t)&k);
    return k.pBest;
}
}   // namespace

void camping::OnPlayerStrike(TESForm* apWeapon)
{
    if (!bSurvival.uValue.b || !bWoodcutting.uValue.b || !IsAxe(apWeapon))
        return;
    TESObjectREFR* pTree = TreeInReach();
    if (!pTree)
        return;
    Chopped& r = s_kChopped[pTree->GetFormID()];
    const double dDay = floor(GameHours() / 24.0);
    if (r.dDay != dDay)
        r = Chopped(), r.dDay = dDay;
    if (r.iPieces >= kPiecesPerTree)
    {
        if (r.iStrikes++ % kStrikesPerPiece == 0)
            Say("You've taken what wood this tree can give for today.");
        return;
    }
    if (++r.iStrikes % kStrikesPerPiece)
        return;
    ++r.iPieces;
    Give(FIREWOOD, 1);
    Say("You chop a piece of firewood.");
    if (s_kChopped.size() > 512)
        s_kChopped.clear();
}
