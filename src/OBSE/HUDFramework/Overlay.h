#pragma once
// HUD Framework - lays the widgets and the spell bar out with Dear ImGui's draw lists and draws them through the game's
// own render device.

#include "ThirdParty/imgui/imgui.h"
#include <string>

namespace rhi { class Texture; }

namespace hfw { namespace overlay {

// The font drawn sharp at this size. A new size is there from the next frame; until then the nearest one stands in.
ImFont* FontAt(float size);

// A texture from the game's files, archives included ("icons\magic\fire.dds", "textures\menus\..."). nullptr if there
// is none.
rhi::Texture* Texture(const std::string& path);

}} // namespace hfw::overlay
