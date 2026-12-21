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
    // Controls::Poll, after OBSE's input hook: the HUD editor takes the keys and the mouse while it is open.
    void HUDFilterInput();
    // Controls::GetBufferedKeyStateChange: typed keys go nowhere then.
    bool HUDTakesKeys();
}

#endif
