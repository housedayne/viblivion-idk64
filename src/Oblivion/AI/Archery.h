// Archery closer to Skyrim's: zoom while aiming, faster and flatter arrows, headshots, stronger sneak shots and
// slower walking while a bow is drawn. Each part has its own setting under [Archery].
#pragma once

#ifdef VIBLIVION
class Actor;
class NiPoint3;

namespace archery
{
float SpeedMult();    // arrow speed, for the player's and NPCs' arrows and NPCs' aiming alike
float GravityMult();  // arrow drop
// The sneak attack multiplier for an arrow, given the game's own.
float SneakMult(float afGameMult);
// The damage multiplier for an arrow that hit apTarget at akContact flying along akDirection.
float HitMult(Actor* apShooter, Actor* apTarget, const NiPoint3& akContact, const NiPoint3& akDirection);
// Walking and running speed while the player draws a bow.
float MoveMult(Actor* apActor);
// Zoom while aiming: whether it is on, and the field of view to ease to.
bool ZoomOn();
float ZoomFOV(float afDefault);
float EaseFOV(float afCurrent, float afTarget, float afDelta);
}  // namespace archery
#endif
