// Draw-time body changes: the player's own body in first person, and corpses without a head.
#include "Oblivion/AI/BodyPose.h"

#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include <math.h>
#include <vector>

SettingT<INISettingCollection> bFirstPersonBody("bFirstPersonBody:Camera", true);
// Units the body is drawn behind the camera, so the chest stays out of the view.
SettingT<INISettingCollection> fFirstPersonBodyOffset("fFirstPersonBodyOffset:Camera", 14.0f);
// The body's own arms, while the first person arms have nothing to hold.
SettingT<INISettingCollection> bFirstPersonBodyArms("bFirstPersonBodyArms:Camera", false);

static std::vector<UInt32> s_kHeadless;   // form IDs
static NiAVObject* s_pShownBody;
static NiAVObject* s_pHiddenFace;
static NiAVObject* s_pShiftedBody;
static NiPoint3 s_kShiftedPos;

static NiTransform& World(NiAVObject* apObject) { return const_cast<NiTransform&>(apObject->GetWorldTransform()); }

// Draws a branch as a point: skinned vertices on its bones meet there and close the neck or shoulder.
static void Collapse(NiAVObject* apObject, const NiPoint3& arPivot)
{
    World(apObject).m_Translate = arPivot;
    World(apObject).m_fScale = 0.0001f;
    if (NiNode* pNode = apObject->IsNode())
    {
        for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
        {
            if (NiAVObject* pChild = pNode->GetAt(i))
                Collapse(pChild, arPivot);
        }
    }
}

static void CollapseBone(NiAVObject* apRoot, const char* apName)
{
    if (NiAVObject* pBone = apRoot->GetObjectByName(apName))
    {
        NiPoint3 kPivot = pBone->GetWorldTranslate();
        Collapse(pBone, kPivot);
    }
}

static void Shift(NiAVObject* apObject, const NiPoint3& arOffset)
{
    World(apObject).m_Translate += arOffset;
    NiBound kBound = apObject->GetWorldBound();
    kBound.m_kCenter += arOffset;
    apObject->SetWorldBound(kBound);
    if (NiNode* pNode = apObject->IsNode())
    {
        for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
        {
            if (NiAVObject* pChild = pNode->GetAt(i))
                Shift(pChild, arOffset);
        }
    }
}

static void ShowFirstPersonBody()
{
    if (!bFirstPersonBody.uValue.b || !pPlayer || pPlayer->Is3rdPerson() || pPlayer->IsDead(false) || pPlayer->GetHorse())
        return;
    NiAVObject* pArms = pPlayer->Get3D(true);
    NiAVObject* pBody = pPlayer->Get3D(false);
    // Not in vanity mode, a dialogue or the race menu, which show or hide the two themselves.
    if (!pArms || pArms->GetAppCulled() || !pBody || !pBody->GetAppCulled() || !pBody->GetParent())
        return;
    if (pPlayer->IsRefractive() || pPlayer->GetActorValue(ActorValue::INVISIBILITY) > 0)
        return;

    // Already moved, when no scene update ran since the last frame (menus).
    const NiPoint3& rPos = pBody->GetWorldTranslate();
    bool bShifted = s_pShiftedBody == pBody && rPos.x == s_kShiftedPos.x && rPos.y == s_kShiftedPos.y && rPos.z == s_kShiftedPos.z;
    if (!bShifted && fFirstPersonBodyOffset.uValue.f != 0.0f)
    {
        float fHeading = pPlayer->GetHeading();
        float fBack = fFirstPersonBodyOffset.uValue.f * pPlayer->GetScale();
        Shift(pBody, NiPoint3(-sinf(fHeading) * fBack, -cosf(fHeading) * fBack, 0.0f));
        s_pShiftedBody = pBody;
        s_kShiftedPos = pBody->GetWorldTranslate();
    }
    CollapseBone(pBody, "Bip01 Head");
    BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
    bool bArmsFree = pProcess && !pPlayer->IsWeaponDrawn() && !pProcess->GetCurrentTorch(true)
        && pProcess->GetAnimAction() == ANIM_ACTION_NONE;
    if (!bFirstPersonBodyArms.uValue.b || !bArmsFree)
    {
        CollapseBone(pBody, "Bip01 L UpperArm");
        CollapseBone(pBody, "Bip01 R UpperArm");
    }
    // The neck of the face mesh is right under the camera.
    NiAVObject* pFace = pPlayer->GetFaceNodeSkinned(0);
    if (pFace && !pFace->GetAppCulled())
    {
        pFace->SetAppCulled(true);
        s_pHiddenFace = pFace;
    }
    pBody->SetAppCulled(false);
    s_pShownBody = pBody;
}

void BodyPose::BeginDraw()
{
    for (size_t i = 0; i < s_kHeadless.size();)
    {
        TESForm* pForm = TESForm::GetFormByNumericID(s_kHeadless[i]);
        Actor* pActor = pForm ? dynamic_cast<Actor*>(pForm) : 0;
        if (!pActor || !pActor->IsDead(false))   // gone, resurrected, or an older save was loaded
        {
            s_kHeadless.erase(s_kHeadless.begin() + i);
            continue;
        }
        if (NiAVObject* p3D = pActor->Get3D())
            CollapseBone(p3D, "Bip01 Head");
        i++;
    }
    ShowFirstPersonBody();
}

void BodyPose::EndDraw()
{
    if (s_pShownBody)
        s_pShownBody->SetAppCulled(true);
    if (s_pHiddenFace)
        s_pHiddenFace->SetAppCulled(false);
    s_pShownBody = s_pHiddenFace = 0;
}

void BodyPose::SetHeadless(Actor* apActor)
{
    if (apActor && !GetHeadless(apActor))
        s_kHeadless.push_back(apActor->GetFormID());
}

bool BodyPose::GetHeadless(Actor* apActor)
{
    for (size_t i = 0; i < s_kHeadless.size(); i++)
    {
        if (s_kHeadless[i] == apActor->GetFormID())
            return true;
    }
    return false;
}
#endif
