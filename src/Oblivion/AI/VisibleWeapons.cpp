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
#include "TESShared/TESObjectWEAP.h"
#include <stdio.h>
#include <string.h>
#include <unordered_map>

SettingT<INISettingCollection> bVisibleWeapons("bVisibleWeapons:Combat", true);
SettingT<INISettingCollection> bVisibleWeaponsNPC("bVisibleWeaponsNPC:Combat", true);

namespace
{
// Our nodes sit next to the game's sheath nodes, with the same place, so that the game emptying its own nodes
// (it does, whenever the weapon in use is taken off) leaves ours alone.
const char* const kaHolder[2] = {"VisibleWeapons Side", "VisibleWeapons Back"};
const BIPED_BONE kaBone[2] = {BIPED_BONE_SIDE_WEAPON, BIPED_BONE_BACK_WEAPON};

struct Wanted
{
    TESObjectWEAP* ap[2] = {0, 0};
    UInt32 uiFrame = 0;
};

UInt32 s_uiFrame = 0;
std::unordered_map<UInt32, Wanted> s_kNPCs;

TESObjectWEAP* AsWeapon(TESForm* apForm)
{
    return apForm && apForm->GetFormType() == WEAP_ID ? (TESObjectWEAP*)apForm : 0;
}

int SlotOf(TESObjectWEAP* apWeapon)
{
    return apWeapon->IsTwoHandedWeapon() ? 1 : 0;   // two-handed, staves and bows go on the back
}

bool HasChild(NiNode* apNode)
{
    for (UInt32 i = 0; i < apNode->GetArrayCount(); ++i)
        if (apNode->GetAt(i))
            return true;
    return false;
}

NiNode* FindHolder(NiNode* apParent, int aiSlot)
{
    for (UInt32 i = 0; i < apParent->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = apParent->GetAt(i);
        if (pChild && pChild->GetName() && !strcmp(pChild->GetName(), kaHolder[aiSlot]) && pChild->IsNode())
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

void RemoveShown(NiNode* apHolder)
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
        if (TESObjectWEAP* pWeapon = bOurs ? AsWeapon(TESForm::GetFormByNumericID(uiID)) : 0)
            pModelLoader->ReleaseFile(pWeapon->GetModel());
    }
}

void Show(Actor* apActor, NiNode* apHolder, TESObjectWEAP* apWeapon)
{
    const char* pcModel = apWeapon->GetModel();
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
    char szName[64];
    snprintf(szName, sizeof(szName), "VisibleWeapon %08X", (unsigned)apWeapon->GetFormID());
    pClone->SetName(szName);
    // as the game places a sheathed weapon of the kind
    NiMatrix3 kRot = NiMatrix3::IDENTITY;
    NiPoint3 kPos = NiPoint3::ZERO;
    if ((UInt8)apWeapon->GetWeaponType() == WEAPON_STAFF)
        kRot.MakeXRotation(3.1415927f);
    else if ((UInt8)apWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
    {
        kRot.MakeXRotation(0.1164658219f);
        kPos.y = 26.726f;
    }
    pClone->SetRotate(kRot);
    pClone->SetTranslate(kPos);
}

void UpdateActor(Actor* apActor, BipedAnim* apBiped, const Wanted& arWanted)
{
    TESForm* pInUse = apBiped->GetParent(BO_WEAPON);
    for (int i = 0; i < 2; ++i)
    {
        NiNode* pBone = apBiped->GetParentBone(kaBone[i]);
        NiNode* pParent = pBone ? pBone->GetParent() : 0;
        if (!pParent)
            continue;
        NiNode* pHolder = FindHolder(pParent, i);
        TESObjectWEAP* pWant = arWanted.ap[i] != pInUse ? arWanted.ap[i] : 0;
        if (!pWant)
        {
            if (pHolder)
                RemoveShown(pHolder);
            continue;
        }
        if (!pHolder)
        {
            pHolder = new NiNode;
            pHolder->SetName(kaHolder[i]);
            pParent->AttachChild(pHolder, true);
        }
        pHolder->SetTranslate(pBone->GetTranslate());
        pHolder->SetRotate(pBone->GetRotate());
        pHolder->SetScale(pBone->GetScale());
        if (ShownForm(pHolder) != pWant->GetFormID())
        {
            RemoveShown(pHolder);
            Show(apActor, pHolder, pWant);
        }
        // hidden while the weapon in use is sheathed in the same place
        pHolder->SetAppCulled(HasChild(pBone));
    }
}

Wanted PlayerWanted()
{
    Wanted kWanted;
    for (int k = 0; k < 8; ++k)
    {
        NiTPointerList<TESForm*>& rList = QuickKeyList[k];
        for (NiTListIterator pPos = rList.GetHeadPos(); pPos;)
        {
            TESObjectWEAP* pWeapon = AsWeapon(rList.GetNext(pPos));
            if (pWeapon && !kWanted.ap[SlotOf(pWeapon)])
                kWanted.ap[SlotOf(pWeapon)] = pWeapon;
        }
    }
    return kWanted;
}

Wanted NPCWanted(Actor* apActor, TESForm* apInUse)
{
    Wanted kWanted;
    InventoryChanges* pInventory = apActor->GetExtra()->GetContainerChanges();
    if (!pInventory)
        return kWanted;
    float afBest[2] = {0.0f, 0.0f};
    for (int t = WEAPON_BLADE_ONE_HAND; t <= WEAPON_MARKSMAN_BOW; ++t)
    {
        float fValue = 0.0f;
        ItemChange* pItem = pInventory->GetBestWeapon(apActor->GetActorBase(false), fValue, (WEAPON_TYPE)t, false);
        TESObjectWEAP* pWeapon = pItem ? AsWeapon(pItem->GetContainerObject()) : 0;
        if (!pWeapon || pWeapon == apInUse)
            continue;
        const int iSlot = SlotOf(pWeapon);
        if (!kWanted.ap[iSlot] || fValue > afBest[iSlot])
        {
            kWanted.ap[iSlot] = pWeapon;
            afBest[iSlot] = fValue;
        }
    }
    return kWanted;
}
}   // namespace

void visibleweapons::Update()
{
    ++s_uiFrame;
    if (!pPlayer || !bVisibleWeapons.uValue.b)
        return;
    if (BipedAnim* pBiped = pPlayer->GetBiped(false))
        UpdateActor(pPlayer, pBiped, PlayerWanted());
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
        Wanted& rWanted = s_kNPCs[pActor->GetFormID()];
        if (!rWanted.uiFrame || s_uiFrame - rWanted.uiFrame > 30)
        {
            rWanted = NPCWanted(pActor, pBiped->GetParent(BO_WEAPON));
            rWanted.uiFrame = s_uiFrame;
        }
        UpdateActor(pActor, pBiped, rWanted);
    }
    if (s_kNPCs.size() > 512)
        s_kNPCs.clear();
}
