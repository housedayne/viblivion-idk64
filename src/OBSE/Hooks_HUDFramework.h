// Calls the game makes into the built-in HUD Framework (HUDFramework/). Types.h only.
#pragma once
#ifdef VIBLIVION_OBSE

#include "Types.h"

namespace OBSEHooks
{
    // Main thread, once a frame with the render thread idle: reads keys and stats and lays out what HUDDraw shows.
    void HUDPrepare();
    // InterfaceManager::Click, on the thread that draws, over the menus: draws what the last HUDPrepare laid out, once.
    void HUDDraw();
}

#endif
