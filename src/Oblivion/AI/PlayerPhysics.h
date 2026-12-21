// Momentum for the player on foot: ground friction, air control, speed carried through jumps, landings that cost speed.
#ifndef OBLIVION_AI_PLAYERPHYSICS_H
#define OBLIVION_AI_PLAYERPHYSICS_H

#ifdef VIBLIVION
#include "Types.h"

class bhkCharacterController;
class hkVector4;

namespace PlayerPhysics
{
    // The player still moves on momentum though no key asks for it, so the controller may not rest.
    bool Sliding(bhkCharacterController& arController);
    // What the player's gravity is multiplied by, 1 for anyone else.
    float GravityMult(bhkCharacterController& arController);
    // Knockback strength for this controller.
    float KnockbackMult(bhkCharacterController& arController);
    // On the ground, after the engine set the velocity it wants: brings the velocity before that toward it instead.
    void Ground(bhkCharacterController& arController, const hkVector4& arBefore);
    // In the air: steers in place of the engine. False leaves it to the engine.
    bool Air(bhkCharacterController& arController);
}
#endif

#endif
