#ifndef OBLIVION_AI_COOKING_H
#define OBLIVION_AI_COOKING_H

#include "Types.h"

class TESForm;
struct OBSESerializationInterface;

// Cooking, part of survival mode, as at Fallout: New Vegas's campfires: by a fire, recipes turn the game's own food
// into meals that fill more of hunger, and soups some thirst, than eating the food raw.
namespace cooking
{
bool On();
// The recipe menu, opened from the camp menu or by the camp key next to a fire indoors.
void OpenMenu();
// Arrows and torches made from firewood and old weapons, from the camp menu.
void OpenCraftMenu();
// Once a frame on the main thread, while survival mode is on.
void Update();
// A cooked meal was eaten: arHunger and arThirst get what it fills. False for anything else.
bool Eaten(TESForm* apItem, float& arHunger, float& arThirst);
void Save(OBSESerializationInterface* apIntfc);
void Load(OBSESerializationInterface* apIntfc, UInt32 auiLength);
void Reset();
}

#endif // OBLIVION_AI_COOKING_H
