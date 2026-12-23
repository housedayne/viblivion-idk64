#include "Oblivion/AI/VisibleWeapons.h"

#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowSceneNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "TESShared/BipedAnim.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Renderer.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unordered_map>

SettingT<INISettingCollection> bVisibleWeapons("bVisibleWeapons:Combat", true);
SettingT<INISettingCollection> bVisibleWeaponsNPC("bVisibleWeaponsNPC:Combat", true);

// Per spot: on or off, and a shift (game units) and turn (degrees) from where the game would put it.
#define VW_SPOT_SETTINGS(N)                                                                                            \
    SettingT<INISettingCollection> bShow##N("bShow" #N ":VisibleWeapons", true);                                       \
    SettingT<INISettingCollection> fX##N("fX" #N ":VisibleWeapons", 0.0f);                                             \
    SettingT<INISettingCollection> fY##N("fY" #N ":VisibleWeapons", 0.0f);                                             \
    SettingT<INISettingCollection> fZ##N("fZ" #N ":VisibleWeapons", 0.0f);                                             \
    SettingT<INISettingCollection> fTurnX##N("fTurnX" #N ":VisibleWeapons", 0.0f);                                     \
    SettingT<INISettingCollection> fTurnY##N("fTurnY" #N ":VisibleWeapons", 0.0f);                                     \
    SettingT<INISettingCollection> fTurnZ##N("fTurnZ" #N ":VisibleWeapons", 0.0f);
VW_SPOT_SETTINGS(LeftHip)
VW_SPOT_SETTINGS(RightHip)
VW_SPOT_SETTINGS(Back)
VW_SPOT_SETTINGS(Back2)
VW_SPOT_SETTINGS(Shield)

namespace
{
enum Spot
{
    LEFT_HIP,
    RIGHT_HIP,
    BACK,
    BACK2,
    SHIELD,
    SPOT_COUNT
};

struct SpotInfo
{
    const char* pcHolder;
    BIPED_BONE eBone;   // the game's sheath node it is placed from
    bool bMirrored;     // on the other side of the body from that node
    SettingT<INISettingCollection>* apSettings[7];
};

// Our nodes hang under the game's sheath nodes, so they follow everything an animation does with them (animation mods
// move the sheaths as the body moves). The game empties those nodes whenever the weapon in use is taken off; ours are
// then made again the next frame.
SpotInfo kaSpots[SPOT_COUNT] = {
    {"VisibleWeapons LeftHip", BIPED_BONE_SIDE_WEAPON, false,
     {&bShowLeftHip, &fXLeftHip, &fYLeftHip, &fZLeftHip, &fTurnXLeftHip, &fTurnYLeftHip, &fTurnZLeftHip}},
    {"VisibleWeapons RightHip", BIPED_BONE_SIDE_WEAPON, true,
     {&bShowRightHip, &fXRightHip, &fYRightHip, &fZRightHip, &fTurnXRightHip, &fTurnYRightHip, &fTurnZRightHip}},
    {"VisibleWeapons Back", BIPED_BONE_BACK_WEAPON, false,
     {&bShowBack, &fXBack, &fYBack, &fZBack, &fTurnXBack, &fTurnYBack, &fTurnZBack}},
    {"VisibleWeapons Back2", BIPED_BONE_BACK_WEAPON, true,
     {&bShowBack2, &fXBack2, &fYBack2, &fZBack2, &fTurnXBack2, &fTurnYBack2, &fTurnZBack2}},
    {"VisibleWeapons Shield", BIPED_BONE_BACK_WEAPON, false,
     {&bShowShield, &fXShield, &fYShield, &fZShield, &fTurnXShield, &fTurnYShield, &fTurnZShield}},
};

bool SpotOn(int aiSpot)
{
    return kaSpots[aiSpot].apSettings[0]->uValue.b;
}

float SpotValue(int aiSpot, int aiIndex)
{
    return kaSpots[aiSpot].apSettings[aiIndex]->uValue.f;
}

struct Wanted
{
    TESForm* ap[SPOT_COUNT] = {};
};

struct Candidates
{
    TESForm* apOne[2] = {};    // one-handed, in order of preference
    TESForm* apBack[2] = {};   // two-handed, staves and bows
    TESForm* pShield = 0;
    UInt32 uiFrame = 0;
};

UInt32 s_uiFrame = 0;
std::unordered_map<UInt32, Candidates> s_kNPCs;

TESObjectWEAP* AsWeapon(TESForm* apForm)
{
    return apForm && apForm->GetFormType() == WEAP_ID ? (TESObjectWEAP*)apForm : 0;
}

TESObjectARMO* AsShield(TESForm* apForm)
{
    if (!apForm || apForm->GetFormType() != ARMO_ID)
        return 0;
    TESObjectARMO* pArmor = (TESObjectARMO*)apForm;
    return static_cast<TESBipedModelForm*>(pArmor)->FillsBipedSlot(BO_SHIELD, false) ? pArmor : 0;
}

const char* ModelOf(Actor* apActor, TESForm* apForm)
{
    if (TESObjectWEAP* pWeapon = AsWeapon(apForm))
        return pWeapon->GetModel();
    if (TESObjectARMO* pShield = AsShield(apForm))
    {
        TESActorBase* pBase = (TESActorBase*)apActor->GetObjectReference();
        TESModel* pModel = static_cast<TESBipedModelForm*>(pShield)->GetBipedTESModel(pBase ? pBase->GetSex() : SEX_MALE);
        return pModel ? pModel->GetModel() : 0;
    }
    return 0;
}

void AddCandidate(Candidates& arCandidates, TESForm* apForm)
{
    if (TESObjectWEAP* pWeapon = AsWeapon(apForm))
    {
        TESForm** ap = pWeapon->IsTwoHandedWeapon() ? arCandidates.apBack : arCandidates.apOne;
        for (int i = 0; i < 2; ++i)
        {
            if (ap[i] == apForm)
                return;
            if (!ap[i])
            {
                ap[i] = apForm;
                return;
            }
        }
    }
    else if (AsShield(apForm) && !arCandidates.pShield)
        arCandidates.pShield = apForm;
}

NiNode* FindChildNode(NiNode* apParent, const char* apcName)
{
    for (UInt32 i = 0; i < apParent->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = apParent->GetAt(i);
        if (pChild && pChild->IsNode() && pChild->GetName() && !strcmp(pChild->GetName(), apcName))
            return (NiNode*)pChild;
    }
    return 0;
}

UInt32 ShownForm(NiNode* apHolder)
{
    for (UInt32 i = 0; i < apHolder->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = apHolder->GetAt(i);
        unsigned uiID = 0;
        if (pChild && pChild->GetName() && sscanf(pChild->GetName(), "VisibleWeapon %08X", &uiID) == 1)
            return uiID;
    }
    return 0;
}

void RemoveShown(Actor* apActor, NiNode* apHolder)
{
    for (UInt32 i = 0; i < apHolder->GetArrayCount(); ++i)
    {
        NiPointer<NiAVObject> spChild = apHolder->GetAt(i);
        if (!spChild)
            continue;
        unsigned uiID = 0;
        const bool bOurs = spChild->GetName() && sscanf(spChild->GetName(), "VisibleWeapon %08X", &uiID) == 1;
        BSShaderManager::GetShadowSceneNode(0)->RemoveObject(spChild);
        SetDeviceThreadMode(3);
        apHolder->DetachChild(spChild);
        SetDeviceThreadMode(2);
        const char* pcModel = bOurs ? ModelOf(apActor, TESForm::GetFormByNumericID(uiID)) : 0;
        if (pcModel && *pcModel)
            pModelLoader->ReleaseFile(pcModel);
    }
}

// Renames everything in a shown model: the character's animations find their targets by name, and would otherwise
// take a bow's own bones ("Bow ...") for those of the bow in use and move them.
void HideNames(NiAVObject* apObject)
{
    if (const char* pcName = apObject->GetName())
    {
        if (*pcName && strncmp(pcName, "VW:", 3))
        {
            char szName[256];
            snprintf(szName, sizeof(szName), "VW:%s", pcName);
            apObject->SetName(szName);
        }
    }
    if (apObject->IsNode())
    {
        NiNode* pNode = (NiNode*)apObject;
        for (UInt32 i = 0; i < pNode->GetArrayCount(); ++i)
            if (NiAVObject* pChild = pNode->GetAt(i))
                HideNames(pChild);
    }
}

void Show(Actor* apActor, NiNode* apHolder, TESForm* apForm)
{
    const char* pcModel = ModelOf(apActor, apForm);
    if (!pcModel || !*pcModel)
        return;
    NiAVObject* pClone = BipedAnim::LoadAndAttachAddOn(pcModel, BO_NONE, apActor, apHolder);
    if (!pClone)
        return;
    NiPointer<NiAVObject> spKeep = pClone;
    if (pClone->GetParent() != apHolder)   // a model that names a parent node of its own
    {
        SetDeviceThreadMode(3);
        if (pClone->GetParent())
            pClone->GetParent()->DetachChild(pClone);
        SetDeviceThreadMode(2);
        apHolder->AttachChild(pClone, true);
    }
    HideNames(pClone);
    char szName[64];
    snprintf(szName, sizeof(szName), "VisibleWeapon %08X", (unsigned)apForm->GetFormID());
    pClone->SetName(szName);
    // as the game places a sheathed weapon of the kind
    NiMatrix3 kRot = NiMatrix3::IDENTITY;
    NiPoint3 kPos = NiPoint3::ZERO;
    if (TESObjectWEAP* pWeapon = AsWeapon(apForm))
    {
        if ((UInt8)pWeapon->GetWeaponType() == WEAPON_STAFF)
            kRot.MakeXRotation(3.1415927f);
        else if ((UInt8)pWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        {
            kRot.MakeXRotation(0.1164658219f);
            kPos.y = 26.726f;
        }
    }
    pClone->SetRotate(kRot);
    pClone->SetTranslate(kPos);
}

NiNode* FindAncestor(NiNode* apNode, const char* apcName)
{
    for (; apNode; apNode = apNode->GetParent())
        if (apNode->GetName() && !strcmp(apNode->GetName(), apcName))
            return apNode;
    return 0;
}

// The body's left-to-right and front-to-back directions in a node's own frame, from where the shoulders are (the
// thighs if there are none), worked out once for each node: they are the node's own axes and never change, while
// the body twists when it walks, runs or moves diagonally.
struct Axes
{
    NiPoint3 kSide, kFront;
    bool bOk;
};
std::unordered_map<NiNode*, Axes> s_kAxes;

bool MeasureAxes(NiNode* apParent, NiPoint3& arSide, NiPoint3& arFront);

bool BodyAxes(NiNode* apParent, NiPoint3& arSide, NiPoint3& arFront)
{
    auto it = s_kAxes.find(apParent);
    if (it == s_kAxes.end())
    {
        if (s_kAxes.size() > 1024)
            s_kAxes.clear();
        Axes k;
        k.bOk = MeasureAxes(apParent, k.kSide, k.kFront);
        it = s_kAxes.emplace(apParent, k).first;
    }
    arSide = it->second.kSide;
    arFront = it->second.kFront;
    return it->second.bOk;
}

bool MeasureAxes(NiNode* apParent, NiPoint3& arSide, NiPoint3& arFront)
{
    NiNode* pRoot = FindAncestor(apParent, "Bip01");
    NiAVObject* pLeft = pRoot ? BSUtilities::GetObjectByName(pRoot, "Bip01 L Clavicle") : 0;
    NiAVObject* pRight = pRoot ? BSUtilities::GetObjectByName(pRoot, "Bip01 R Clavicle") : 0;
    if (!pLeft || !pRight)
    {
        pLeft = pRoot ? BSUtilities::GetObjectByName(pRoot, "Bip01 L Thigh") : 0;
        pRight = pRoot ? BSUtilities::GetObjectByName(pRoot, "Bip01 R Thigh") : 0;
    }
    if (!pLeft || !pRight)
        return false;
    NiPoint3 kSide = pRight->GetWorldTranslate() - pLeft->GetWorldTranslate();
    NiPoint3 kFront(kSide.y, -kSide.x, 0.0f);   // across the side direction, level
    const NiMatrix3 kToLocal = apParent->GetWorldRotate().Transpose();
    arSide = kToLocal * kSide;
    arFront = kToLocal * kFront;
    // The bones' own axes lie along the body in its rest pose: each direction is taken as the node's axis nearest it.
    // The thighs swing and the hips twist as the body walks and runs, which would turn the mirror with every step.
    int aiAxis[2];
    for (int i = 0; i < 2; ++i)
    {
        NiPoint3* p = i ? &arFront : &arSide;
        const float af[3] = {fabsf(p->x), fabsf(p->y), fabsf(p->z)};
        if (af[0] + af[1] + af[2] < 0.001f)
            return false;
        aiAxis[i] = af[0] >= af[1] && af[0] >= af[2] ? 0 : (af[1] >= af[2] ? 1 : 2);
        const float fSign = (aiAxis[i] == 0 ? p->x : aiAxis[i] == 1 ? p->y : p->z) < 0.0f ? -1.0f : 1.0f;
        *p = NiPoint3(aiAxis[i] == 0 ? fSign : 0.0f, aiAxis[i] == 1 ? fSign : 0.0f, aiAxis[i] == 2 ? fSign : 0.0f);
    }
    return aiAxis[0] != aiAxis[1];
}

void PlaceHolder(NiNode* apHolder, NiNode* apBone, int aiSpot)
{
    NiPoint3 kPos = apBone->GetTranslate();
    NiMatrix3 kRot = apBone->GetRotate();
    NiPoint3 n, kFront;
    if (kaSpots[aiSpot].bMirrored && BodyAxes(apBone->GetParent(), n, kFront))
    {
        // The mirror image across the body's middle, H = I - 2nn', is a reflection; a model can't be shown
        // reflected, so it is reflected once more through its own front-to-back axis (the axis of the node most
        // along the body's front), which for a weapon lying against the body is its own plane of symmetry.
        NiMatrix3 kH;
        const float a[3] = {n.x, n.y, n.z};
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                kH.SetEntry(r, c, (r == c ? 1.0f : 0.0f) - 2.0f * a[r] * a[c]);
        const NiPoint3 kOwnFront = kRot.Transpose() * kFront;
        const float af[3] = {fabsf(kOwnFront.x), fabsf(kOwnFront.y), fabsf(kOwnFront.z)};
        const int k = af[0] >= af[1] && af[0] >= af[2] ? 0 : (af[1] >= af[2] ? 1 : 2);
        NiMatrix3 kFlip = NiMatrix3::IDENTITY;
        kFlip.SetEntry(k, k, -1.0f);
        kPos = kH * kPos;
        kRot = kH * kRot * kFlip;
    }
    const float fDeg = 3.1415927f / 180.0f;
    NiMatrix3 kTurn;
    kTurn.FromEulerAnglesXYZ(SpotValue(aiSpot, 4) * fDeg, SpotValue(aiSpot, 5) * fDeg, SpotValue(aiSpot, 6) * fDeg);
    const NiPoint3 kWantPos = kPos + kRot * NiPoint3(SpotValue(aiSpot, 1), SpotValue(aiSpot, 2), SpotValue(aiSpot, 3));
    const NiMatrix3 kWantRot = kRot * kTurn;
    // The holder is the bone's child: what is wanted in the bone's parent's frame, taken into the bone's own.
    const NiMatrix3 kBoneInv = apBone->GetRotate().Transpose();
    const float fScale = apBone->GetScale() > 1e-4f ? apBone->GetScale() : 1.0f;
    apHolder->SetTranslate(kBoneInv * (kWantPos - apBone->GetTranslate()) * (1.0f / fScale));
    apHolder->SetRotate(kBoneInv * kWantRot);
    apHolder->SetScale(1.0f);
}

// Fills the spots that are on: the weapon in use keeps its own sheath spot, the others take the rest in order.
Wanted Assign(const Candidates& arCandidates, TESForm* apWeaponInUse, TESForm* apShieldInUse)
{
    Wanted kWanted;
    TESObjectWEAP* pInUse = AsWeapon(apWeaponInUse);
    const int aaSpots[2][2] = {{LEFT_HIP, RIGHT_HIP}, {BACK, BACK2}};
    for (int k = 0; k < 2; ++k)
    {
        TESForm* const* ap = k ? arCandidates.apBack : arCandidates.apOne;
        const bool bHomeTaken = pInUse && (pInUse->IsTwoHandedWeapon() ? 1 : 0) == k;
        int iNext = 0;
        for (int s = 0; s < 2; ++s)
        {
            const int iSpot = aaSpots[k][s];
            if (!SpotOn(iSpot) || (s == 0 && bHomeTaken))
                continue;
            while (iNext < 2 && (!ap[iNext] || ap[iNext] == apWeaponInUse))
                ++iNext;
            if (iNext < 2)
                kWanted.ap[iSpot] = ap[iNext++];
        }
    }
    if (SpotOn(SHIELD) && arCandidates.pShield != apShieldInUse)
        kWanted.ap[SHIELD] = arCandidates.pShield;
    return kWanted;
}

void UpdateActor(Actor* apActor, BipedAnim* apBiped, const Candidates& arCandidates)
{
    const Wanted kWanted = Assign(arCandidates, apBiped->GetParent(BO_WEAPON), apBiped->GetParent(BO_SHIELD));
    for (int i = 0; i < SPOT_COUNT; ++i)
    {
        NiNode* pBone = apBiped->GetParentBone(kaSpots[i].eBone);
        NiNode* pParent = pBone;
        if (!pParent || !pBone->GetParent())
            continue;
        // made by an older build next to the bone, where an animated sheath leaves it behind
        if (NiNode* pOld = FindChildNode(pBone->GetParent(), kaSpots[i].pcHolder))
        {
            NiPointer<NiNode> spOld = pOld;
            RemoveShown(apActor, pOld);
            SetDeviceThreadMode(3);
            pBone->GetParent()->DetachChild(pOld);
            SetDeviceThreadMode(2);
        }
        NiNode* pHolder = FindChildNode(pParent, kaSpots[i].pcHolder);
        TESForm* pWant = kWanted.ap[i];
        if (!pWant)
        {
            if (pHolder)
                RemoveShown(apActor, pHolder);
            continue;
        }
        if (!pHolder)
        {
            pHolder = new NiNode;
            pHolder->SetName(kaSpots[i].pcHolder);
            pParent->AttachChild(pHolder, true);
        }
        PlaceHolder(pHolder, pBone, i);
        if (ShownForm(pHolder) != pWant->GetFormID())
        {
            RemoveShown(apActor, pHolder);
            Show(apActor, pHolder, pWant);
        }
    }
}

Candidates PlayerCandidates()
{
    Candidates kCandidates;
    for (int k = 0; k < 8; ++k)
    {
        NiTPointerList<TESForm*>& rList = QuickKeyList[k];
        for (NiTListIterator pPos = rList.GetHeadPos(); pPos;)
            AddCandidate(kCandidates, rList.GetNext(pPos));
    }
    return kCandidates;
}

// An NPC's best weapon of each kind, the better ones first.
Candidates NPCCandidates(Actor* apActor, TESForm* apInUse)
{
    Candidates kCandidates;
    InventoryChanges* pInventory = apActor->GetExtra()->GetContainerChanges();
    if (!pInventory)
        return kCandidates;
    struct Found
    {
        TESForm* pForm;
        float fValue;
    } aFound[6];
    int iFound = 0;
    for (int t = WEAPON_BLADE_ONE_HAND; t <= WEAPON_MARKSMAN_BOW; ++t)
    {
        float fValue = 0.0f;
        ItemChange* pItem = pInventory->GetBestWeapon(apActor->GetActorBase(false), fValue, (WEAPON_TYPE)t, false);
        TESObjectWEAP* pWeapon = pItem ? AsWeapon(pItem->GetContainerObject()) : 0;
        if (pWeapon && pWeapon != apInUse)
        {
            aFound[iFound].pForm = pWeapon;
            aFound[iFound].fValue = fValue;
            ++iFound;
        }
    }
    for (int i = 1; i < iFound; ++i)
        for (int j = i; j > 0 && aFound[j].fValue > aFound[j - 1].fValue; --j)
        {
            Found k = aFound[j];
            aFound[j] = aFound[j - 1];
            aFound[j - 1] = k;
        }
    for (int i = 0; i < iFound; ++i)
        AddCandidate(kCandidates, aFound[i].pForm);
    return kCandidates;
}
}   // namespace

void visibleweapons::Update()
{
    ++s_uiFrame;
    if (!pPlayer || !bVisibleWeapons.uValue.b)
        return;
    if (BipedAnim* pBiped = pPlayer->GetBiped(false))
        UpdateActor(pPlayer, pBiped, PlayerCandidates());
    if (!bVisibleWeaponsNPC.uValue.b)
        return;
    for (BSSimpleList<MobileObject*>* pNode = g_processManager.HighReferenceProcessList.GetMobList(); pNode;
         pNode = pNode->m_pkNext)
    {
        MobileObject* pMobile = pNode->m_item;
        if (!pMobile || pMobile == pPlayer || !pMobile->IsActor())
            continue;
        Actor* pActor = (Actor*)pMobile;
        if (pActor->IsCreature())
            continue;
        BipedAnim* pBiped = pActor->GetBiped();
        if (!pBiped)
            continue;
        // what an NPC carries changes rarely: looked at about twice a second
        Candidates& rCandidates = s_kNPCs[pActor->GetFormID()];
        if (!rCandidates.uiFrame || s_uiFrame - rCandidates.uiFrame > 30)
        {
            rCandidates = NPCCandidates(pActor, pBiped->GetParent(BO_WEAPON));
            rCandidates.uiFrame = s_uiFrame;
        }
        UpdateActor(pActor, pBiped, rCandidates);
    }
    if (s_kNPCs.size() > 512)
        s_kNPCs.clear();
}
