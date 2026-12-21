// Decapitation: a killing blow with a weapon can take an NPC's head off.
#include "Oblivion/AI/Dismember.h"

#ifdef VIBLIVION
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/BodyPose.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/GlobalFunc.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESRace.h"
#include <math.h>

SettingT<INISettingCollection> bDecapitation("bDecapitation:Combat", true);
SettingT<INISettingCollection> iDecapitationChance("iDecapitationChance:Combat", 25);   // percent
SettingT<INISettingCollection> fDecapitationMinDamage("fDecapitationMinDamage:Combat", 5.0f);
// 0 blades, 1 every melee weapon, 2 bows too.
SettingT<INISettingCollection> iDecapitationWeapons("iDecapitationWeapons:Combat", 2);
SettingT<INISettingCollection> fSeveredHeadLifetime("fSeveredHeadLifetime:Combat", 120.0f);   // seconds

extern ProcessLists g_processManager;
float RandomFloat(float afMax);
float RandomFloat(float afMin, float afMax);

static const float kfHeadRadius = 7.0f;
static const float kfGravity = 686.0f;   // 9.8 m/s2 at 70 units a metre

// The cut head: falls, bounces and rolls on ray casts, without a Havok body. Not saved.
class SeveredHead : public BSTempEffect
{
public:
    SeveredHead(TESObjectCELL* apCell, NiNode* apHead, const NiPoint3& arVelocity)
        : BSTempEffect(apCell, fSeveredHeadLifetime.uValue.f), spHead(apHead), kVelocity(arVelocity), bResting(false)
    {
        CFilter kFilter(L_CAMERA);
        kFilter.SetGroup(bhkCollisionFilter::GetNewSystemGroup());
        uiFilter = kFilter.iFilter;
    }
    virtual ~SeveredHead()
    {
        if (spHead && spHead->GetParent())
            spHead->GetParent()->DetachChild(spHead);
    }
    virtual bool Update(float afTime);

private:
    NiPointer<NiNode> spHead;
    NiPoint3 kVelocity;
    UInt32 uiFilter;
    bool bResting;
};

bool SeveredHead::Update(float afTime)
{
    if (!BSTempEffect::Update(afTime) || !spHead->GetParent())   // timed out, or its cell was unloaded
        return false;
    if (bResting || afTime <= 0.0f)
        return true;
    if (afTime > 0.05f)
        afTime = 0.05f;
    kVelocity.z -= kfGravity * afTime;
    NiPoint3 kPos = spHead->GetTranslate();
    NiPoint3 kStep = kVelocity * afTime;
    float fStep = kStep.Length();
    bhkWorld* pWorld = pCell->GetBHKWorld();
    if (pWorld && fStep > 0.0001f)
    {
        bhkPickData kPick;
        kPick.m_filterInfo = uiFilter;
        kPick.SetFrom(kPos);
        kPick.SetTo(kPos + kStep * ((fStep + kfHeadRadius) / fStep));
        if (pWorld->PickObject(kPick))
        {
            NiPoint3 kNormal(kPick.m_normal(0), kPick.m_normal(1), kPick.m_normal(2));
            float fInto = kVelocity * kNormal;
            if (fInto < 0.0f)
            {
                kVelocity -= kNormal * (fInto * 1.35f);   // keeps 35% of the bounce
                kVelocity *= 0.8f;
            }
            if (kNormal.z > 0.6f && kVelocity.Length() < 25.0f)
                bResting = true;
            kStep = kVelocity * afTime;
            if (kStep * kNormal < 0.0f)
                kStep = NiPoint3::ZERO;
        }
    }
    spHead->SetTranslate(kPos + kStep);
    // Rolls about the horizontal axis across its path.
    float fFlat = sqrtf(kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y);
    if (!bResting && fFlat > 1.0f)
    {
        NiMatrix3 kRoll;
        kRoll.MakeRotation(-fFlat * afTime / kfHeadRadius, NiPoint3(-kVelocity.y / fFlat, kVelocity.x / fFlat, 0.0f));
        spHead->SetRotate(kRoll * spHead->GetRotate());
    }
    if (kPos.z < -100000.0f)   // fell out of the world
        return false;
    spHead->Update(0.0f, false);
    return true;
}

// The NPC's own head as an unskinned model, placed where the head bone is.
static NiNode* BuildHead(TESNPC* apNPC, NiAVObject* apBone)
{
    if (!apNPC || !apNPC->GetFormRace())
        return 0;
    BSFaceGenNiNode* pBiped = 0;
    BSFaceGenNiNode* pSkinned = 0;
    apNPC->GetFormRace()->CreateHead(pBiped, pSkinned, apNPC, true, true);
    NiPointer<BSFaceGenNiNode> spUnused = pSkinned;
    NiPointer<BSFaceGenNiNode> spFace = pBiped;
    if (!spFace || !spFace->GetChildCount())
        return 0;
    spFace->SetAnimationUpdate(false);
    spFace->SetApplyRotToParent(false);
    spFace->SetIAmPlayerCharacter(true);   // no LOD swap: that one brings skinned meshes back
    NiNode* pHead = new NiNode;
    pHead->SetName("SeveredHead");
    pHead->AttachChild(spFace, true);
    pHead->SetTranslate(apBone->GetWorldTranslate());
    pHead->SetRotate(apBone->GetWorldRotate());
    pHead->SetScale(apBone->GetWorldTransform().m_fScale);
    return pHead;
}

void Dismember::OnKill(Actor* apVictim, Actor* apAttacker, float afDamage)
{
    // Damage comes as the negative health change. Spells and scripts kill with none given.
    afDamage = fabsf(afDamage);
    if (!bDecapitation.uValue.b || !apAttacker || apVictim == pPlayer || !apVictim->IsNPC()
        || afDamage < fDecapitationMinDamage.uValue.f || afDamage <= 0.0f || BodyPose::GetHeadless(apVictim))
        return;
    BaseProcess* pProcess = apAttacker->GetCurrentAIProcess();
    ItemChange* pItem = pProcess && apAttacker->IsWeaponDrawn() ? pProcess->GetCurrentWeapon(true) : 0;
    if (!pItem || !pItem->GetContainerObject())
        return;
    WEAPON_TYPE eType = ((TESObjectWEAP*)pItem->GetContainerObject())->GetWeaponType();
    bool bBlade = eType == WEAPON_BLADE_ONE_HAND || eType == WEAPON_BLADE_TWO_HAND;
    bool bBlunt = eType == WEAPON_BLUNT_ONE_HAND || eType == WEAPON_BLUNT_TWO_HAND;
    SInt32 iAllowed = iDecapitationWeapons.uValue.i;
    if (!bBlade && !(bBlunt && iAllowed >= 1) && !(eType == WEAPON_MARKSMAN_BOW && iAllowed >= 2))
        return;
    if ((SInt32)RandomFloat(100.0f) >= iDecapitationChance.uValue.i)
        return;
    NiAVObject* p3D = apVictim->Get3D();
    NiAVObject* pBone = p3D ? p3D->GetObjectByName("Bip01 Head") : 0;
    TESObjectCELL* pCell = apVictim->GetParentCell();
    if (!pBone || !pCell || !pCell->Get3D())
        return;

    NiPoint3 kPos = pBone->GetWorldTranslate();
    NiPoint3 kAway = kPos - apAttacker->GetLocationOnReference();
    kAway.z = 0.0f;
    kAway.Unitize();
    NiPointer<NiNode> spHead = BuildHead((TESNPC*)apVictim->GetObjectReference(), pBone);
    if (!spHead)
        return;
    NiNode* pParent = pCell->QuadNodeChild(pCell->GetQuadForPoint(&kPos), TESObjectCELL::QNC_ACTIVE);
    if (!pParent)
        return;
    pParent->AttachChild(spHead, true);
    spHead->UpdateProperties();
    spHead->UpdateEffects();
    spHead->Update(0.0f, true);

    NiPoint3 kVelocity = kAway * RandomFloat(60.0f, 140.0f);
    kVelocity.x += RandomFloat(-40.0f, 40.0f);
    kVelocity.y += RandomFloat(-40.0f, 40.0f);
    kVelocity.z = RandomFloat(120.0f, 220.0f);
    g_processManager.AddTempEffect(new SeveredHead(pCell, spHead, kVelocity));
    BodyPose::SetHeadless(apVictim);
    apVictim->CreateBlood(100.0f, kPos - kAway * 20.0f, kPos, NiPoint3::UNIT_Z, apAttacker);
}
#endif
