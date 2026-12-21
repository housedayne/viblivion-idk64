// Diagonal body turn, free third person camera and head tracking for the player.
// Port of DiaMoveOBSE 10 (public domain), itself from DiaMoveNVSE by cOJzZ: its patches of the 32-bit exe are calls here.
#include "Oblivion/AI/DiaMove.h"

#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectWEAP.h"
#include <math.h>
#include <string.h>
#include <vector>

// Degrees and degrees per second.
SettingT<INISettingCollection> bDiagonalBody("bDiagonalBody:Movement", true);
SettingT<INISettingCollection> fDiagonalBodyAngle("fDiagonalBodyAngle:Movement", 45.0f);
SettingT<INISettingCollection> fDiagonalBodySpeed("fDiagonalBodySpeed:Movement", 540.0f);
SettingT<INISettingCollection> fDiagonalSpineCounter("fDiagonalSpineCounter:Movement", 0.5f);
SettingT<INISettingCollection> bDiagonalBowFacesAhead("bDiagonalBowFacesAhead:Movement", true);
SettingT<INISettingCollection> bFreeCamera("bFreeCamera:Movement", true);
SettingT<INISettingCollection> iFreeCameraStyle("iFreeCameraStyle:Movement", 1);   // 1 diagonal, 2 360 degrees
SettingT<INISettingCollection> bFreeCameraMouseSteers("bFreeCameraMouseSteers:Movement", true);
SettingT<INISettingCollection> fFreeCameraTurnSpeed("fFreeCameraTurnSpeed:Movement", 720.0f);
SettingT<INISettingCollection> bFreeCameraCombatFaces("bFreeCameraCombatFaces:Movement", true);
SettingT<INISettingCollection> bFreeCameraInstant("bFreeCameraInstant:Movement", true);
SettingT<INISettingCollection> bHeadTracking("bHeadTracking:Movement", true);
SettingT<INISettingCollection> fHeadTrackingMaxTurn("fHeadTrackingMaxTurn:Movement", 70.0f);
SettingT<INISettingCollection> fHeadTrackingMaxTilt("fHeadTrackingMaxTilt:Movement", 40.0f);
SettingT<INISettingCollection> fHeadTrackingSpeed("fHeadTrackingSpeed:Movement", 360.0f);
SettingT<INISettingCollection> fHeadTrackingNeckShare("fHeadTrackingNeckShare:Movement", 0.4f);

static const float kfPi = 3.14159265f;
static const float kfTwoPi = 6.28318531f;
static const float kfRad = 0.0174532925f;

// Bits of the movement flags.
static const UInt32 kFORWARD = 0x1;
static const UInt32 kBACK = 0x2;
static const UInt32 kLEFT = 0x4;
static const UInt32 kRIGHT = 0x8;
static const UInt32 kDIRECTIONS = 0xF;
static const UInt32 kTURNING = 0x30;
static const UInt32 kSWIM = 0x800;

static float s_fBodyAngle;   // degrees, positive to the left
static float s_fHeadTurn;    // degrees, positive to the left
static float s_fHeadTilt;    // degrees, positive up
static float s_fCameraHeading;   // radians
static bool s_bCameraActive;
static bool s_bWasThirdPerson;
static UInt32 s_uiLockedKeys;
static float s_fLockedHeading;

static float Clamp(float afValue, float afMin, float afMax)
{
    return afValue < afMin ? afMin : (afValue > afMax ? afMax : afValue);
}

static float Step(float afFrom, float afTo, float afStep)
{
    return afFrom + Clamp(afTo - afFrom, -afStep, afStep);
}

static float WrapTwoPi(float afAngle)
{
    afAngle = fmodf(afAngle, kfTwoPi);
    return afAngle < 0.0f ? afAngle + kfTwoPi : afAngle;
}

static float WrapPi(float afAngle) { return WrapTwoPi(afAngle + kfPi) - kfPi; }

static float FrameTime()
{
    float fTime = appTimer.GetSeconds();
    return fTime > 0.0f ? (fTime > 0.1f ? 0.1f : fTime) : 0.0f;   // also for a NaN
}

// The bones turned last frame. One still as it was left had no animation written to it since: it is put back first,
// or the turns would add up.
struct TurnedBone
{
    NiPointer<NiAVObject> spBone;
    NiMatrix3 kBefore;
    NiMatrix3 kAfter;
};
static std::vector<TurnedBone> s_kTurned;

static void UndoTurns()
{
    for (size_t i = 0; i < s_kTurned.size(); i++)
    {
        TurnedBone& rTurned = s_kTurned[i];
        if (!memcmp(&rTurned.spBone->GetRotate(), &rTurned.kAfter, sizeof(NiMatrix3)))
            rTurned.spBone->SetRotate(rTurned.kBefore);
    }
    s_kTurned.clear();
}

// Turns a node about its own origin by a rotation given in the root's space. Reads local rotations only: the world
// ones are still the last frame's here.
static void RotateInRoot(NiNode* apRoot, NiAVObject* apNode, const NiMatrix3& arRotate)
{
    if (!apNode || apNode == apRoot)
        return;
    NiMatrix3 kParent = NiMatrix3::IDENTITY;
    NiNode* pParent = apNode->GetParent();
    for (; pParent && pParent != apRoot; pParent = pParent->GetParent())
        kParent = pParent->GetRotate() * kParent;
    if (!pParent)
        return;
    TurnedBone kTurned;
    kTurned.spBone = apNode;
    kTurned.kBefore = apNode->GetRotate();
    apNode->SetRotate(kParent.Transpose() * (arRotate * (kParent * apNode->GetRotate())));
    kTurned.kAfter = apNode->GetRotate();
    s_kTurned.push_back(kTurned);
}

// Positive to the left; the engine's angles are clockwise.
static NiMatrix3 TurnLeft(float afDegrees)
{
    NiMatrix3 kRotate;
    kRotate.MakeZRotation(-afDegrees * kfRad);
    return kRotate;
}

static NiMatrix3 TiltUp(float afDegrees)
{
    NiMatrix3 kRotate;
    kRotate.MakeXRotation(-afDegrees * kfRad);
    return kRotate;
}

static bool OnFoot()
{
    BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
    return pProcess && pProcess->GetProcessLevel() == PROCESS_TYPE_HIGH && !pPlayer->GetHorse()
        && !pProcess->GetKnockState() && !pProcess->GetSitSleepState() && !pPlayer->IsDead(false);
}

static bool CameraAllowed(bool abVanityMode)
{
    return bFreeCamera.uValue.b && pPlayer->Is3rdPerson() && !abVanityMode && OnFoot();
}

// The player faces where the camera looks.
static bool InCombatStance()
{
    if (!bFreeCameraCombatFaces.uValue.b)
        return false;
    if (pPlayer->IsWeaponDrawn())
        return true;
    BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
    ANIMATION_ACTION eAction = pProcess->GetAnimAction();
    return (eAction >= ANIM_ACTION_ATTACK && eAction <= ANIM_ACTION_BLOCK) || pProcess->GetShouldCheckMagicNode();   // casting
}

static void StartCamera()
{
    if (!s_bCameraActive)
        s_fCameraHeading = WrapTwoPi(pPlayer->GetHeading());
    s_bCameraActive = true;
}

// Degrees the legs turn for the pressed keys; opposite keys cancel out.
static float DiagonalAngle(UInt32 auiFlags)
{
    SInt32 iAhead = ((auiFlags & kFORWARD) ? 1 : 0) - ((auiFlags & kBACK) ? 1 : 0);
    SInt32 iLeft = ((auiFlags & kLEFT) ? 1 : 0) - ((auiFlags & kRIGHT) ? 1 : 0);
    return iAhead * iLeft * Clamp(fDiagonalBodyAngle.uValue.f, 0.0f, 90.0f);
}

static bool BowReady()
{
    BaseProcess* pProcess = pPlayer->GetCurrentAIProcess();
    ANIMATION_ACTION eAction = pProcess->GetAnimAction();
    if (eAction == ANIM_ACTION_ATTACK_BOW || eAction == ANIM_ACTION_ATTACK_BOW_ARROW_ATTACHED)
        return true;
    ItemChange* pItem = pPlayer->IsWeaponDrawn() ? pProcess->GetCurrentWeapon(true) : 0;
    TESForm* pForm = pItem ? (TESForm*)pItem->GetContainerObject() : 0;
    return pForm && pForm->GetFormType() == WEAP_ID && ((TESObjectWEAP*)pForm)->GetWeaponType() == WEAPON_MARKSMAN_BOW;
}

static void TurnBody(NiNode* apRoot, float afTime)
{
    UInt32 uiFlags = pPlayer->GetCurrentAIProcess()->GetMoveMode();
    float fTarget = bDiagonalBody.uValue.b ? DiagonalAngle(uiFlags) : 0.0f;
    s_fBodyAngle = Step(s_fBodyAngle, fTarget, fDiagonalBodySpeed.uValue.f * afTime);
    if (s_fBodyAngle == 0.0f)
        return;
    NiAVObject* pPelvis = apRoot->GetObjectByName("Bip01 Pelvis");
    if (!pPelvis)
        return;
    RotateInRoot(apRoot, pPelvis, TurnLeft(s_fBodyAngle));
    if (uiFlags & kSWIM)   // the whole body turns
        return;
    float fCounter = Clamp(fDiagonalSpineCounter.uValue.f, 0.0f, 1.0f);
    RotateInRoot(apRoot, apRoot->GetObjectByName("Bip01 Spine1"), TurnLeft(-fCounter * s_fBodyAngle));
    if (bDiagonalBowFacesAhead.uValue.b && BowReady())
        RotateInRoot(apRoot, apRoot->GetObjectByName("Bip01 Spine2"), TurnLeft(-(1.0f - fCounter) * s_fBodyAngle));
}

static void TurnHead(NiNode* apRoot, float afTime)
{
    float fTurn = 0.0f;
    float fTilt = 0.0f;
    if (bHeadTracking.uValue.b && s_bCameraActive && !InCombatStance())
    {
        float fMaxTurn = Clamp(fHeadTrackingMaxTurn.uValue.f, 0.0f, 120.0f);
        float fMaxTilt = Clamp(fHeadTrackingMaxTilt.uValue.f, 0.0f, 80.0f);
        float fLeft = -WrapPi(s_fCameraHeading - pPlayer->GetHeading()) / kfRad;
        // Straight ahead again once the camera is in front of the character.
        if (fabsf(fLeft) <= fMaxTurn + 45.0f)
        {
            fTurn = Clamp(fLeft, -fMaxTurn, fMaxTurn);
            fTilt = Clamp(-pPlayer->GetAngleX() / kfRad, -fMaxTilt, fMaxTilt);
        }
    }
    s_fHeadTurn = Step(s_fHeadTurn, fTurn, fHeadTrackingSpeed.uValue.f * afTime);
    s_fHeadTilt = Step(s_fHeadTilt, fTilt, fHeadTrackingSpeed.uValue.f * afTime);
    if (s_fHeadTurn == 0.0f && s_fHeadTilt == 0.0f)
        return;
    NiAVObject* pNeck = apRoot->GetObjectByName("Bip01 Neck");
    float fNeck = pNeck ? Clamp(fHeadTrackingNeckShare.uValue.f, 0.0f, 1.0f) : 0.0f;
    RotateInRoot(apRoot, pNeck, TurnLeft(s_fHeadTurn * fNeck) * TiltUp(s_fHeadTilt * fNeck));
    fNeck = 1.0f - fNeck;
    RotateInRoot(apRoot, apRoot->GetObjectByName("Bip01 Head"), TurnLeft(s_fHeadTurn * fNeck) * TiltUp(s_fHeadTilt * fNeck));
}

void DiaMove::PoseBody(NiNode* apRoot)
{
    UndoTurns();
    if (!apRoot || !OnFoot())
    {
        s_fBodyAngle = s_fHeadTurn = s_fHeadTilt = 0.0f;
        return;
    }
    float fTime = FrameTime();
    TurnBody(apRoot, fTime);
    TurnHead(apRoot, fTime);
}

bool DiaMove::MouseTurn(float afTurn, bool abVanityMode)
{
    if (!CameraAllowed(abVanityMode))
        return true;
    StartCamera();
    s_fCameraHeading = WrapTwoPi(s_fCameraHeading + afTurn);
    return InCombatStance();
}

void DiaMove::MoveFlags(UInt32& arFlags, bool abVanityMode)
{
    bool bThirdPerson = pPlayer->Is3rdPerson();
    if (!CameraAllowed(abVanityMode))
    {
        // Into first person: look where the camera looked.
        if (s_bCameraActive && s_bWasThirdPerson && !bThirdPerson)
            pPlayer->ModHeading(WrapPi(s_fCameraHeading - pPlayer->GetHeading()));
        s_bCameraActive = false;
        s_bWasThirdPerson = bThirdPerson;
        s_uiLockedKeys = 0;
        return;
    }
    s_bWasThirdPerson = true;
    StartCamera();
    float fHeading = pPlayer->GetHeading();
    if (InCombatStance())
    {
        pPlayer->ModHeading(WrapPi(s_fCameraHeading - fHeading));
        s_uiLockedKeys = 0;
        return;
    }
    arFlags &= ~kTURNING;   // the mouse turns the camera: no turning on the spot
    SInt32 iAhead = ((arFlags & kFORWARD) ? 1 : 0) - ((arFlags & kBACK) ? 1 : 0);
    SInt32 iRight = ((arFlags & kRIGHT) ? 1 : 0) - ((arFlags & kLEFT) ? 1 : 0);
    if (!iAhead && !iRight)
    {
        s_uiLockedKeys = 0;
        return;
    }
    // The heading the keys ask for: the camera's own, or with style 2 the pressed direction seen from the camera.
    bool bAllDirections = iFreeCameraStyle.uValue.i == 2;
    float fTarget = s_fCameraHeading + (bAllDirections ? atan2f((float)iRight, (float)iAhead) : 0.0f);
    UInt32 uiKeys = arFlags & kDIRECTIONS;
    if (!s_uiLockedKeys || (bAllDirections && uiKeys != s_uiLockedKeys))
        s_fLockedHeading = fTarget;
    s_uiLockedKeys = uiKeys;
    if (!bFreeCameraMouseSteers.uValue.b)
        fTarget = s_fLockedHeading;
    float fStep = fFreeCameraTurnSpeed.uValue.f * kfRad * FrameTime();
    pPlayer->ModHeading(Clamp(WrapPi(fTarget - fHeading), -fStep, fStep));
    if (bAllDirections)
        arFlags = (arFlags & ~kDIRECTIONS) | kFORWARD;
}

void DiaMove::Camera(float& arHeading, bool& arSnap, bool abVanityMode)
{
    if (!CameraAllowed(abVanityMode))
        return;   // MoveFlags ends the free camera: it still has to turn the player for first person
    StartCamera();
    arHeading = s_fCameraHeading;
    if (bFreeCameraInstant.uValue.b)
        arSnap = true;
}
#endif
