#ifndef OBLIVION_AI_CAMPING_H
#define OBLIVION_AI_CAMPING_H

#include "Types.h"

class TESObjectREFR;
struct OBSESerializationInterface;

// Camping, part of survival mode: firewood, tents, bedrolls and campfires, made from wood and pelts or bought from
// merchants, put up with the camp key; and what sleeping outdoors costs: less rest, and the chance of being attacked,
// both lower in a tent and by a fire.
namespace camping
{
// Once a frame on the main thread, while survival mode is on.
void Update();
// Whether something is being put up (it follows the view; E sets it down).
bool IsPlacing();
// How much of a bed's rest an hour of sleep gives where the player sleeps now (1 indoors).
float RestFactor();
// A game hour slept: the chance of an attack outdoors. Returns true when the sleep was cut short.
bool OnHourSlept();
// A barter menu opens (ContainerMenu::Create): merchants who trade misc items stock camping gear.
void OnBarter(TESObjectREFR* apMerchant);
// Co-save, beside survival's record.
void Save(OBSESerializationInterface* apIntfc);
void Load(OBSESerializationInterface* apIntfc, UInt32 auiLength);
void Reset();
}

#endif // OBLIVION_AI_CAMPING_H
