// Draw-time body changes: the player's own body in first person, and corpses without a head.
#include "Oblivion/AI/BodyPose.h"

#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/BipedAnim.h"
#include "Oblivion/AI/Character.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include <math.h>
#include <vector>

SettingT<INISettingCollection> bFirstPersonBody("bFirstPersonBody:Camera", true);
// Units the neck is drawn behind the camera, so the chest stays out of the view.
SettingT<INISettingCollection> fFirstPersonBodyOffset("fFirstPersonBodyOffset:Camera", 14.0f);
// The body's own arms, while the first person arms have nothing to hold.
SettingT<INISettingCollection> bFirstPersonBodyArms("bFirstPersonBodyArms:Camera", false);

static std::vector<UInt32> s_kHeadless;   // form IDs
static NiAVObject* s_pShownBody;
static NiAVObject* s_pHiddenFace;
static std::vector<NiAVObject*> s_kHiddenParts;   // hoods, helmets, hair and what is on the back, for the frame
// What the frame's pose changed, put back after the draw: Havok reads the bones' world transforms between frames.
struct SavedPose
{
    NiPointer<NiAVObject> spObject;
    NiTransform kWorld;
    NiBound kBound;
};
static std::vector<SavedPose> s_kSaved;

static NiTransform& World(NiAVObject* apObject) { return const_cast<NiTransform&>(apObject->GetWorldTransform()); }

static void Save(NiAVObject* apObject)
{
    SavedPose kPose;
    kPose.spObject = apObject;
    kPose.kWorld = apObject->GetWorldTransform();
    kPose.kBound = apObject->GetWorldBound();
    s_kSaved.push_back(kPose);
}

// Draws a branch as a point: skinned vertices on its bones meet there and close the neck or shoulder.
static void Collapse(NiAVObject* apObject, const NiPoint3& arPivot)
{
    Save(apObject);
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
    Save(apObject);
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

bool BodyPose::GetFirstPersonBody()
{
    if (!bFirstPersonBody.uValue.b || !pPlayer || pPlayer->IsDead(false) || pPlayer->GetHorse())
        return false;
    // Not in vanity mode, a dialogue or the race menu, which show or hide the two themselves.
    NiAVObject* pArms = pPlayer->Get3D(true);
    NiAVObject* pBody = pPlayer->Get3D(false);
    return pArms && !pArms->GetAppCulled() && pBody && pBody->GetAppCulled() && pBody->GetParent();
}

static void HideBehind(NiAVObject* apObject, const NiPoint3& arEye, float afHeading, float afScale)
{
    if (!apObject || apObject->GetAppCulled())
        return;
    NiNode* pNode = apObject->IsNode();
    if (!pNode)
    {
        const NiBound& rBound = apObject->GetWorldBound();
        const NiPoint3 kTo = rBound.m_kCenter - arEye;
        const float fBehind = -(kTo.x * sinf(afHeading) + kTo.y * cosf(afHeading));
        // the body's own skin and armour are centred at the chest, under the camera; the back's things further back
        if (fBehind > 27.0f * afScale && kTo.z > -70.0f * afScale && rBound.m_fRadius < 60.0f * afScale)
        {
            apObject->SetAppCulled(true);
            s_kHiddenParts.push_back(apObject);
        }
        return;
    }
    for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
        HideBehind(pNode->GetAt(i), arEye, afHeading, afScale);
}

static void ShowFirstPersonBody(NiCamera* apCamera)
{
    if (!BodyPose::GetFirstPersonBody() || pPlayer->IsRefractive() || pPlayer->GetActorValue(ActorValue::INVISIBILITY) > 0)
        return;
    NiAVObject* pBody = pPlayer->Get3D(false);
    NiAVObject* pNeck = pBody->GetObjectByName("Bip01 Head");   // the joint on top of the neck
    if (!pNeck)
        return;
    // The neck stays at one place under the camera, whatever the animation does with the body.
    float fHeading = pPlayer->GetHeading();
    float fScale = pPlayer->GetScale();
    float fBack = fFirstPersonBodyOffset.uValue.f * fScale;
    NiPoint3 kEye = apCamera->GetWorldTranslate();
    NiPoint3 kOffset = kEye - pNeck->GetWorldTranslate();
    kOffset.x -= sinf(fHeading) * fBack;
    kOffset.y -= cosf(fHeading) * fBack;
    kOffset.z -= 8.0f * fScale;
    if (kOffset.z > 0.0f)   // lowered under the eyes, never lifted off the ground
        kOffset.z = 0.0f;
    Shift(pBody, kOffset);
    CollapseBone(pBody, "Bip01 Head");
    BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
    bool bArmsFree = pProcess && !pPlayer->IsWeaponDrawn() && !pProcess->GetCurrentTorch(true)
        && pProcess->GetAnimAction() == ANIM_ACTION_NONE;
    if (!bFirstPersonBodyArms.uValue.b || !bArmsFree)
    {
        CollapseBone(pBody, "Bip01 L UpperArm");
        CollapseBone(pBody, "Bip01 R UpperArm");
    }
    // Hoods and helmets: skinned to the neck and shoulders as well as the head, a collapsed head pulls them into
    // spikes across the view, the more so as an animation moves the shoulders.
    // Weapons on the back too, the game's sheathed one and the visible weapons hung there: right behind the neck,
    // a bow's limbs fill the view.
    if (BipedAnim* pBiped = pPlayer->GetBiped(false))
        if (NiNode* pBack = pBiped->GetParentBone(BIPED_BONE_BACK_WEAPON))
            if (!pBack->GetAppCulled())
            {
                pBack->SetAppCulled(true);
                s_kHiddenParts.push_back(pBack);
            }
    if (BipedAnim* pBiped = pPlayer->GetBiped(false))
        for (BIPED_OBJECT eSlot : {BO_HEAD, BO_HAIR})
        {
            BIPOBJECT* pObject = pBiped->GetBipObject(eSlot);
            NiAVObject* pPart = pObject ? pObject->pPartClone : 0;
            if (pPart && !pPart->GetAppCulled())
            {
                pPart->SetAppCulled(true);
                s_kHiddenParts.push_back(pPart);
            }
        }
    // Whatever else hangs on the back, a backpack or a cape, the slot it was made for whichever it is: anything of the
    // body drawn well behind the neck and above the hips, which a camera at the neck would look straight into.
    HideBehind(pBody, kEye, fHeading, fScale);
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

void BodyPose::BeginDraw(NiCamera* apCamera)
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
    ShowFirstPersonBody(apCamera);
}

void BodyPose::EndDraw()
{
    if (s_pShownBody)
        s_pShownBody->SetAppCulled(true);
    if (s_pHiddenFace)
        s_pHiddenFace->SetAppCulled(false);
    s_pShownBody = s_pHiddenFace = 0;
    for (NiAVObject* p : s_kHiddenParts)
        p->SetAppCulled(false);
    s_kHiddenParts.clear();
    for (size_t i = s_kSaved.size(); i-- > 0;)   // backwards: a node changed twice ends on its first copy
    {
        World(s_kSaved[i].spObject) = s_kSaved[i].kWorld;
        s_kSaved[i].spObject->SetWorldBound(s_kSaved[i].kBound);
    }
    s_kSaved.clear();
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
