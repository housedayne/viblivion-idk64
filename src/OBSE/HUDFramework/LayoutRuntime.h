#pragma once

namespace hfw { namespace layoutrt {

// Per-frame: hot-reloads the layout file and pushes live player stats into its widgets.
void Tick(bool inMenuMode);

// Call after WidgetManager::Clear() so the layout widgets are rebuilt.
void MarkDirty();

}} // namespace hfw::layoutrt
