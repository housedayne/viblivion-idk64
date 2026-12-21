// Momentum for the player on foot, in the manner of Quake: friction, acceleration toward the wanted velocity, and
// air acceleration measured along the wanted direction only, which is what lets a turn in the air gain speed.
// The idea and the list of settings come from the Player Physics plugins for Fallout: New Vegas (AltimorTASDK,
// victorkozhokin); the code is written for this engine and shares nothing with theirs.
#include "Oblivion/AI/PlayerPhysics.h"

#ifdef VIBLIVION
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkConvert.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include <math.h>

SettingT<INISettingCollection> bPlayerPhysics("bPlayerPhysics:Physics", false);
SettingT<INISettingCollection> iPhysicsPreset("iPhysicsPreset:Physics", 1);   // 0 custom, 1 responsive, 2 grounded, 3 heavy
// The custom tuning. Speeds are in game units per second.
SettingT<INISettingCollection> fPhysicsFriction("fPhysicsFriction:Physics", 10.0f);
SettingT<INISettingCollection> fPhysicsStopSpeed("fPhysicsStopSpeed:Physics", 100.0f);
SettingT<INISettingCollection> fPhysicsAcceleration("fPhysicsAcceleration:Physics", 14.0f);
SettingT<INISettingCollection> fPhysicsAirControl("fPhysicsAirControl:Physics", 3.0f);
SettingT<INISettingCollection> fPhysicsGravity("fPhysicsGravity:Physics", 1.4f);
SettingT<INISettingCollection> fPhysicsLandingSpeed("fPhysicsLandingSpeed:Physics", 1400.0f);   // costs half, 0 nothing
// For every preset.
SettingT<INISettingCollection> bPhysicsHopSpeed("bPhysicsHopSpeed:Physics", true);
SettingT<INISettingCollection> fPhysicsMaxHopSpeed("fPhysicsMaxHopSpeed:Physics", 2.0f);   // times walking or running speed
SettingT<INISettingCollection> fPhysicsKnockback("fPhysicsKnockback:Physics", 1.0f);

// PURE MATHS BEGIN
struct PhysicsTuning
{
    float fFriction;       // share of the speed lost per second
    float fStopSpeed;      // below this speed friction is as strong as at it, so a slide ends
    float fAcceleration;   // wanted speeds gained per second
    float fAirControl;     // the same in the air
    float fGravity;
    float fLandingSpeed;
};

static const PhysicsTuning kaPresets[] = {
    { 10.0f, 100.0f, 14.0f, 3.0f, 1.4f, 1400.0f },   // responsive
    { 7.0f, 80.0f, 9.0f, 1.5f, 1.3f, 900.0f },       // grounded
    { 4.0f, 60.0f, 5.0f, 0.6f, 1.2f, 500.0f },       // heavy
};

static const float fMaxStep = 1.0f / 120.0f;   // longer frames go in parts, so every frame rate feels alike
static const float fHopGrace = 0.08f;          // after a landing, before friction takes speed won in the air

// Friction, then acceleration toward the wanted velocity. With abFriction false only the acceleration.
static void GroundStep(float& arX, float& arY, float afWantX, float afWantY, float afTime, const PhysicsTuning& arTuning,
    bool abFriction)
{
    int iSteps = (int)ceilf(afTime / fMaxStep);
    float fStep = iSteps > 0 ? afTime / iSteps : 0.0f;
    float fWant = sqrtf(afWantX * afWantX + afWantY * afWantY);
    // Weaker acceleration than friction would never reach the wanted speed.
    float fAcceleration = arTuning.fAcceleration > arTuning.fFriction * 1.1f ? arTuning.fAcceleration : arTuning.fFriction * 1.1f;
    for (int i = 0; i < iSteps; ++i)
    {
        float fSpeed = sqrtf(arX * arX + arY * arY);
        if (abFriction && fSpeed > 0.0f)
        {
            float fDrop = (fSpeed > arTuning.fStopSpeed ? fSpeed : arTuning.fStopSpeed) * arTuning.fFriction * fStep;
            float fKeep = fSpeed > fDrop ? (fSpeed - fDrop) / fSpeed : 0.0f;
            arX *= fKeep;
            arY *= fKeep;
        }
        if (fWant > 0.0f)
        {
            float fX = afWantX / fWant, fY = afWantY / fWant;
            float fAdd = fWant - (arX * fX + arY * fY);
            float fMost = fAcceleration * fWant * fStep;
            if (fAdd > fMost)
                fAdd = fMost;
            if (fAdd > 0.0f)
            {
                arX += fAdd * fX;
                arY += fAdd * fY;
            }
        }
    }
}

// Acceleration along the wanted direction, up to the wanted speed in that direction. The speed may grow past the wanted
// one as far as afMost; speed that is already there is kept.
static void AirStep(float& arX, float& arY, float afWantX, float afWantY, float afTime, float afAirControl, float afMost)
{
    float fWant = sqrtf(afWantX * afWantX + afWantY * afWantY);
    if (fWant <= 0.0f)
        return;
    float fX = afWantX / fWant, fY = afWantY / fWant;
    float fBefore = sqrtf(arX * arX + arY * arY);
    float fAdd = fWant - (arX * fX + arY * fY);
    float fStep = afAirControl * fWant * afTime;
    if (fAdd > fStep)
        fAdd = fStep;
    if (fAdd <= 0.0f)
        return;
    arX += fAdd * fX;
    arY += fAdd * fY;
    float fAfter = sqrtf(arX * arX + arY * arY);
    float fLimit = fBefore > afMost ? fBefore : afMost;
    if (fAfter > fLimit)
    {
        arX *= fLimit / fAfter;
        arY *= fLimit / fAfter;
    }
}

// The share of the speed a landing leaves.
static float LandingKeeps(float afImpact, float afLandingSpeed)
{
    if (afLandingSpeed <= 0.0f || afImpact <= 0.0f)
        return 1.0f;
    float f = afImpact / afLandingSpeed;
    return 1.0f / (1.0f + f * f);
}
// PURE MATHS END

static bool s_bWasInAir;
static float s_fImpact;                  // downward speed of the last step in the air, game units
static float s_fSinceLanding = 1.0f;

static float Clamp(float af, float afLow, float afHigh) { return af < afLow ? afLow : af > afHigh ? afHigh : af; }

static PhysicsTuning Tuning()
{
    SInt32 iPreset = iPhysicsPreset.uValue.i;
    if (iPreset >= 1 && iPreset <= 3)
        return kaPresets[iPreset - 1];
    PhysicsTuning k;
    k.fFriction = NiMax(fPhysicsFriction.uValue.f, 0.0f);
    k.fStopSpeed = NiMax(fPhysicsStopSpeed.uValue.f, 0.0f);
    k.fAcceleration = NiMax(fPhysicsAcceleration.uValue.f, 0.0f);
    k.fAirControl = NiMax(fPhysicsAirControl.uValue.f, 0.0f);
    k.fGravity = Clamp(fPhysicsGravity.uValue.f, 0.25f, 4.0f);
    k.fLandingSpeed = fPhysicsLandingSpeed.uValue.f;
    return k;
}

// The player walking, running or jumping under the engine's normal control.
static bool Applies(bhkCharacterController& arController)
{
    if (!bPlayerPhysics.uValue.b || !pPlayer || pPlayer->GetCharController() != &arController)
        return false;
    SInt32 iState = arController.GetState();
    if (iState != HK_CHARACTER_ON_GROUND && iState != HK_CHARACTER_JUMPING && iState != HK_CHARACTER_IN_AIR)
        return false;
    return !arController.GetFlag(bhkCharacterController::CHASEBIP | bhkCharacterController::FOLLOWRAGDOLL)
        && !pPlayer->GetHorse() && !pPlayer->GetSitSleepState() && !pPlayer->IsDead(false) && !pPlayer->IsKnockedOut()
        && pPlayer->GetAnimAction() != ANIM_ACTION_DODGE;
}

// The horizontal velocity the movement keys ask for, in game units: in the air the animations no longer give one.
static void WantedInAir(float& arX, float& arY, float& arSpeed)
{
    arX = arY = 0.0f;
    UInt16 usMode = pPlayer->GetCurrentAIProcess()->GetMoveMode();
    arSpeed = (usMode & 0x200) && !(usMode & 0x400) ? pPlayer->GetRunSpeed() : pPlayer->GetWalkSpeed();
    float fForward = (float)((usMode & 1) != 0) - (float)((usMode & 2) != 0);
    float fRight = (float)((usMode & 8) != 0) - (float)((usMode & 4) != 0);
    float fLength = sqrtf(fForward * fForward + fRight * fRight);
    if (fLength == 0.0f)
        return;
    float fSin = sinf(pPlayer->GetHeading()), fCos = cosf(pPlayer->GetHeading());
    arX = (fForward * fSin + fRight * fCos) * arSpeed / fLength;
    arY = (fForward * fCos - fRight * fSin) * arSpeed / fLength;
}

bool PlayerPhysics::Sliding(bhkCharacterController& arController)
{
    if (!Applies(arController) || arController.GetState() != HK_CHARACTER_ON_GROUND)
        return false;
    hkCharacterProxy* pProxy = (hkCharacterProxy*)arController.GethkObject();
    if (!pProxy)
        return false;
    const hkVector4& rVelocity = pProxy->getLinearVelocity();
    float fX = HK2NI(rVelocity(0) - arController.m_surfaceVelocity(0));
    float fY = HK2NI(rVelocity(1) - arController.m_surfaceVelocity(1));
    return fX * fX + fY * fY > 25.0f;
}

float PlayerPhysics::GravityMult(bhkCharacterController& arController)
{
    return Applies(arController) ? Tuning().fGravity : 1.0f;
}

float PlayerPhysics::KnockbackMult(bhkCharacterController& arController)
{
    return Applies(arController) ? Clamp(fPhysicsKnockback.uValue.f, 0.0f, 5.0f) : 1.0f;
}

void PlayerPhysics::Ground(bhkCharacterController& arController, const hkVector4& arBefore)
{
    if (!Applies(arController))
        return;
    PhysicsTuning kTuning = Tuning();
    float fTime = arController.StepInfo.m_deltaTime;
    hkVector4& rVelocity = arController.OutVelocity;
    float fSurfaceX = arController.m_surfaceVelocity(0), fSurfaceY = arController.m_surfaceVelocity(1);
    float fX = HK2NI(arBefore(0) - fSurfaceX), fY = HK2NI(arBefore(1) - fSurfaceY);
    float fWantX = HK2NI(rVelocity(0) - fSurfaceX), fWantY = HK2NI(rVelocity(1) - fSurfaceY);
    if (s_bWasInAir)
    {
        s_bWasInAir = false;
        s_fSinceLanding = 0.0f;
        float fKeep = LandingKeeps(s_fImpact, kTuning.fLandingSpeed);
        fX *= fKeep;
        fY *= fKeep;
    }
    // While a push lasts the engine adds it to the wanted velocity every step; on top of the last velocity it would pile
    // up, so the engine's own result stands and the speed it leaves runs out here afterwards.
    if (arController.fVelocityTime > 0.0f)
        return;
    bool bHop = arController.QWantState() == HK_CHARACTER_JUMPING && arController.QCanJump();
    // Speed won in the air survives a landing for a moment, so a jump right after it carries on.
    bool bGrace = s_fSinceLanding < fHopGrace && fX * fX + fY * fY > fWantX * fWantX + fWantY * fWantY
        && (fWantX != 0.0f || fWantY != 0.0f);
    s_fSinceLanding += fTime;
    GroundStep(fX, fY, fWantX, fWantY, fTime, kTuning, !bHop && !bGrace);
    rVelocity(0) = NI2HK(fX) + fSurfaceX;
    rVelocity(1) = NI2HK(fY) + fSurfaceY;
}

bool PlayerPhysics::Air(bhkCharacterController& arController)
{
    if (!Applies(arController))
        return false;
    hkVector4& rVelocity = arController.OutVelocity;
    float fX = HK2NI(rVelocity(0)), fY = HK2NI(rVelocity(1)), fWantX, fWantY, fSpeed;
    WantedInAir(fWantX, fWantY, fSpeed);
    float fMost = bPhysicsHopSpeed.uValue.b ? fSpeed * NiMax(fPhysicsMaxHopSpeed.uValue.f, 1.0f) : fSpeed;
    AirStep(fX, fY, fWantX, fWantY, arController.StepInfo.m_deltaTime, Tuning().fAirControl, fMost);
    rVelocity(0) = NI2HK(fX);
    rVelocity(1) = NI2HK(fY);
    s_bWasInAir = true;
    s_fImpact = NiMax(-HK2NI(rVelocity(2)), 0.0f);
    return true;
}
#endif
