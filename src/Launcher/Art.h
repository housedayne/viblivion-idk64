// The launcher's look: a PC utility of the early 2000s. Brushed metal, bevels, gel buttons and a backlit LCD, all made
// here from noise and simple shapes; there are no picture files.
#pragma once

#include <imgui.h>

struct SDL_Renderer;

namespace art
{
void Create(SDL_Renderer* apRenderer);
// A picture to show as the banner instead of the drawn one: PNG, JPG or BMP. False, with nothing changed, if it can't
// be.
bool LoadBanner(SDL_Renderer* apRenderer, const char* apFile);
void DropBanner();  // back to the drawn one
bool HasBanner();

// Recolours what was drawn since vertex aiStart from auiTop at afTop to auiBottom at afBottom; Fade only thins it.
void Shade(ImDrawList* apDraw, int aiStart, float afTop, float afBottom, ImU32 auiTop, ImU32 auiBottom);
void Fade(ImDrawList* apDraw, int aiStart, float afAlpha);

// afScale is the interface's zoom.
void Banner(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale);
void Metal(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax);
void Raised(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiTop, ImU32 auiBottom);
void Sunken(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiFill);
// A thin groove around a group of controls, open between afGapStart and afGapEnd for its name.
void Groove(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, float afGapStart, float afGapEnd);
void Tab(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, bool abOn, bool abHovered);
void Gel(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiColor, bool abDown);
void Lamp(ImDrawList* apDraw, ImVec2 akCenter, float afRadius, ImU32 auiColor);
void Lcd(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiLight);
void LcdLines(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale);  // over the LCD's text
}  // namespace art
