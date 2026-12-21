// The launcher's look: a stone wall by torchlight, a parchment page and iron fittings. All of it is made here, from
// noise and simple shapes; there are no picture files.
#pragma once

#include <imgui.h>

struct SDL_Renderer;

namespace art
{
void Create(SDL_Renderer* apRenderer);
    // A picture to show as the banner instead of the drawn one: a BMP. False without such a file.
bool LoadBanner(SDL_Renderer* apRenderer, const char* apFile);

    // afScale is the interface's zoom.
void Wall(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale);
void Banner(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale);
void Beam(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale); // iron, with rivets
void Parchment(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale);
void Torch(ImDrawList* apDraw, ImVec2 akFoot, float afScale);
void Plate(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale); // iron rim over a button
void Rule(ImDrawList* apDraw, ImVec2 akStart, float afWidth, float afScale); // ink line under a heading
}  // namespace art
