#ifndef OBLIVION_AI_SURVIVAL_H
#define OBLIVION_AI_SURVIVAL_H

#include "Types.h"

class TESForm;
struct OBSESerializationInterface;

// Survival mode: hunger, thirst and tiredness for the player. Each falls with game time (sleep in a bed restores
// tiredness), food and drink restore the first two, and a low need lowers attributes, and with them fatigue and
// magicka regeneration. It never kills. Kept with each save in the co-save.
namespace survival
{
// Once a frame on the main thread.
void Update();
// The player ate an ingredient or drank a potion (Actor::EquipObject).
void OnConsumed(TESForm* apItem);
// Co-save: written with OBSE's own records; read when a save loads; reset for a new game or a save without them.
void Save(OBSESerializationInterface* apIntfc);
void Load(OBSESerializationInterface* apIntfc, UInt32 auiLength);
void Reset();
}

#endif // OBLIVION_AI_SURVIVAL_H
