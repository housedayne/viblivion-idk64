// Archery closer to Skyrim's. See Archery.h.
#include "Oblivion/AI/Archery.h"

#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include <math.h>

SettingT<INISettingCollection> bSkyrimArchery("bSkyrimArchery:Archery", true);  // off: all of this as the game has it
SettingT<INISettingCollection> fArrowSpeed("fArrowSpeed:Archery", 2.0f);  // times the game's arrow speed
SettingT<INISettingCollection> fArrowDrop("fArrowDrop:Archery", 1.0f);    // times the game's arrow drop
SettingT<INISettingCollection> bArcheryZoom("bArcheryZoom:Archery", true);
SettingT<INISettingCollection> fArcheryZoom("fArcheryZoom:Archery", 2.0f);  // magnification
SettingT<INISettingCollection> bHeadshots("bHeadshots:Archery", true);
SettingT<INISettingCollection> fHeadshotDamage("fHeadshotDamage:Archery", 2.0f);
SettingT<INISettingCollection> fSneakShotDamage("fSneakShotDamage:Archery", 3.0f);  // at least; 0 keeps the game's
SettingT<INISettingCollection> fDrawnMoveSpeed("fDrawnMoveSpeed:Archery", 0.6f);   // 1 is the normal speed

namespace archery
{
static float Clamp(float f, float afMin, float afMax) { return f < afMin ? afMin : f > afMax ? afMax : f; }

static bool On() { return bSkyrimArchery.uValue.b; }

float SpeedMult() { return On() ? Clamp(fArrowSpeed.uValue.f, 0.25f, 5.0f) : 1.0f; }
float GravityMult() { return On() ? Clamp(fArrowDrop.uValue.f, 0.0f, 3.0f) : 1.0f; }

float SneakMult(float afGameMult)
{
    // Only where the game gives the shot a sneak bonus at all.
    return On() && afGameMult > 1.0f && fSneakShotDamage.uValue.f > afGameMult ? fSneakShotDamage.uValue.f : afGameMult;
}

float HitMult(Actor* apShooter, Actor* apTarget, const NiPoint3& akContact, const NiPoint3& akDirection)
{
    if (!On() || !bHeadshots.uValue.b || !apShooter || !apTarget || fHeadshotDamage.uValue.f <= 1.0f)
        return 1.0f;
    NiAVObject* p3D = apTarget->Get3D();
    NiAVObject* pHead = p3D ? p3D->GetObjectByName("Bip01 Head") : 0;
    if (!pHead)
        return 1.0f;
    // The bone sits at the top of the neck; the head's middle is a little above it. Creatures' heads are bigger.
    const float fScale = pHead->GetWorldScale() > 0.0f ? pHead->GetWorldScale() : 1.0f;
    const float fRadius = (apTarget->IsCreature() ? 18.0f : 12.0f) * fScale;
    NiPoint3 kCentre = pHead->GetWorldTranslate();
    kCentre.z += 7.0f * fScale;
    // The contact is on the target's capsule: the arrow's path runs on from there into the body.
    NiPoint3 kDir = akDirection;
    if (kDir.Unitize() <= 0.0f)
        return 1.0f;
    NiPoint3 kFrom = akContact - kDir * 30.0f;
    NiPoint3 kToCentre = kCentre - kFrom;
    float fAlong = Clamp(kToCentre.Dot(kDir), 0.0f, 90.0f);
    NiPoint3 kNearest = kFrom + kDir * fAlong;
    NiPoint3 kOff = kCentre - kNearest;
    if (kOff.Length() > fRadius)
        return 1.0f;
    return Clamp(fHeadshotDamage.uValue.f, 1.0f, 10.0f);
}

float MoveMult(Actor* apActor)
{
    if (!On() || apActor != pPlayer || !pPlayer->IsBowDrawing(false))
        return 1.0f;
    return Clamp(fDrawnMoveSpeed.uValue.f, 0.1f, 1.0f);
}

bool ZoomOn() { return On() && bArcheryZoom.uValue.b; }

float ZoomFOV(float afDefault)
{
    // The same picture enlarged: the tangent of half the angle shrinks by the magnification.
    const float fHalf = afDefault * 0.5f * 0.017453292f;
    const float fZoom = Clamp(fArcheryZoom.uValue.f, 1.0f, 8.0f);
    return 2.0f * atanf(tanf(fHalf) / fZoom) * 57.29578f;
}

float EaseFOV(float afCurrent, float afTarget, float afDelta)
{
    // Most of the way in a fifth of a second, whatever the frame rate.
    float f = afCurrent + (afTarget - afCurrent) * (1.0f - expf(-afDelta * 12.0f));
    return fabsf(f - afTarget) < 0.05f ? afTarget : f;
}
}  // namespace archery
#endif
