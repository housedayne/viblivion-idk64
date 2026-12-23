#pragma once
// HUD Framework - skills: an animated notice when one rises, as in Skyrim, and a bar that shows a skill filling
// toward its next level as it is used. Each is a piece of the HUD the editor moves.

struct ImDrawList;

namespace hfw { namespace skills {

// Per frame on the main thread, before drawing: notices which skills rose or were used.
void Tick(bool inMenuMode);
bool WantsLevelUp(bool inMenuMode);
bool WantsProgress(bool inMenuMode);
void DrawLevelUp(ImDrawList* dl, float screenW, float screenH, float scale);
void DrawProgress(ImDrawList* dl, float screenW, float screenH, float scale);
void OnGameReset();   // another character or save: what it has now is where it starts

}} // namespace hfw::skills
