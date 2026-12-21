// Decapitation: a killing blow with a weapon can take an NPC's head off.
#ifndef OBLIVION_AI_DISMEMBER_H
#define OBLIVION_AI_DISMEMBER_H

#ifdef VIBLIVION
class Actor;

namespace Dismember
{
    // At the end of Actor::Kill, for an actor that died.
    void OnKill(Actor* apVictim, Actor* apAttacker, float afDamage);
}
#endif

#endif
