#pragma once
// HUD Framework - spell hotkey bar: keys, casting, storing, saving and drawing.

struct ImDrawList;

namespace hfw { namespace spellbar {

// Per frame on the main thread, before drawing.
void Tick(bool inMenuMode);
bool WantsDraw(bool inMenuMode);
void Draw(ImDrawList* dl, float screenW, float screenH, float scale);
void Stop();          // the framework is turned off: the game gets its keys back

// The game was reset (save loaded / exit to main menu): reload this character's bars.
void OnGameReset();

}} // namespace hfw::spellbar
