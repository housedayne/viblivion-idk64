#pragma once
// HUD Framework - the player and spells, from the game's own classes.
// Main thread only.

#include <cstdint>
#include <string>
#include <vector>

class SpellItem;

namespace hfw { namespace game {

bool HasPlayer();
std::string PlayerName();                   // base NPC full name ("" if unavailable)

SpellItem* LookupSpell(uint32_t formID);    // nullptr if there is no such spell
uint32_t FormID(SpellItem* spell);
std::string SpellName(SpellItem* spell);
float SpellCost(SpellItem* spell);          // magicka cost for the player (skill-adjusted)
// Icon paths of all the spell's effects, first effect first (e.g. "magic\fire.dds").
std::vector<std::string> SpellIconPaths(SpellItem* spell);

SpellItem* ActiveSpell();                   // the player's selected spell, or nullptr
bool SetActiveSpell(SpellItem* spell);
bool TapCast();                             // presses the Cast control; false if no key has it

// Is the spell in the player's own spell list or their race's (race powers)?
bool PlayerKnowsSpell(SpellItem* spell);
// Finds a known spell by exact name (used when load order changed form IDs).
SpellItem* FindKnownSpellByName(const std::string& name);

// cur = current value (incl. damage), max = base + fortify/drain.
bool ActorValue(int av, float& cur, float& max);
int PlayerLevel();
float CurrentMagicka();
// A skill's (actor values 12 to 32) base level and how far it is toward the next one, 0 to 1.
bool Skill(int av, int& level, float& progress);
std::string SkillName(int av);

bool IsKeyDown(uint16_t dxScanCode);        // the real key, also when hidden from the game
void HideKey(uint16_t dxScanCode, bool hide);
std::string KeyName(int dxScanCode);        // UTF-8; "Shift" for the left one, "None" for 0

bool InCombat();

}} // namespace hfw::game
