#pragma once
// HUD Framework - where the player moved each piece of the HUD, its size and whether it is hidden.

#include <string>

namespace hfw {

// A point p of the screen lands on P + (p - P) * scale + d, with P the anchor: a corner, edge or the centre of the screen,
// so a piece stays where it was put when the resolution changes.
struct Placement {
    float anchorX = 0, anchorY = 0;   // 0, 0.5 or 1 of the screen
    float dx = 0, dy = 0;             // in units (1 unit = 1 pixel at 1080p)
    float scale = 1;
    bool hidden = false;
    bool Same() const { return dx == 0 && dy == 0 && scale == 1 && !hidden; }   // as without one
};

// In pixels: p * scale + offset.
struct Transform {
    float scale = 1, x = 0, y = 0;
};

namespace placement {

const Placement* Find(const std::string& id);   // nullptr when the piece is where it was made
Placement& Get(const std::string& id);          // makes one
void Reset(const std::string& id);
void ResetAll();
bool Any(const char* prefix);                   // is any piece with such an id placed?
Transform ToPixels(const Placement& p, float screenW, float screenH);
void Save();                                    // HUDFramework\Placement.ini; loaded on first use

}} // namespace hfw::placement
