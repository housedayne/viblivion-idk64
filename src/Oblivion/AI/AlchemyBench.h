#ifndef OBLIVION_AI_ALCHEMYBENCH_H
#define OBLIVION_AI_ALCHEMYBENCH_H

#include "Types.h"

class TESObjectREFR;
struct OBSESerializationInterface;

// An alchemy bench, as Fallout 4's workbenches: built where the player likes, it stores ingredients and apparatus,
// and potions are made there from what it stores rather than from what the player carries.
namespace alchemybench
{
bool On();
// The bench's cost, for the camp menu.
const char* CostText();
// Builds one in front of the player, if they have what it takes; says why not otherwise.
void Build();
// The player activates a container: true when it is a bench, whose menu then opens instead.
bool OnActivate(TESObjectREFR* apRef);
// Once a frame on the main thread.
void Update();
void Save(OBSESerializationInterface* apIntfc);
void Load(OBSESerializationInterface* apIntfc, UInt32 auiLength);
void Reset();
}

#endif // OBLIVION_AI_ALCHEMYBENCH_H
