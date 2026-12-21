#pragma once
// HUD Framework - the HUD editor: a key opens it over the running game, the mouse moves and resizes the pieces.

#include <string>

struct ImDrawList;

namespace hfw { namespace editor {

bool Editing();
// Main thread, before anything is laid out. Opens and closes it; allowed is false in menus.
void Tick(bool allowed);
void Close();

// Where a piece is on the screen this frame, in pixels, as moved. Several calls with one id make one piece.
void AddPiece(const std::string& id, const std::string& label, float x0, float y0, float x1, float y1);

// Inside an ImGui frame: feed the mouse before it starts, then boxes and the panel once every piece is known.
void FeedMouse(float screenW, float screenH);
void Draw(ImDrawList* dl, float screenW, float screenH);

}} // namespace hfw::editor
