// Keyboard menu navigation: letter keys that move the menu focus, select, go back and switch tabs.
#ifndef OBLIVION_INTERFACE_KEYBOARDNAV_H
#define OBLIVION_INTERFACE_KEYBOARDNAV_H

#ifdef VIBLIVION_SDL
#include "Types.h"

namespace KeyboardNav
{
    enum NAV { NAV_NONE = 0, NAV_LEFT, NAV_RIGHT, NAV_UP, NAV_DOWN, NAV_SELECT, NAV_BACK, NAV_PREV_TAB, NAV_NEXT_TAB };
    // Forgets a back press of the last frame.
    void NewFrame();
    // The action of a pressed key (DirectInput code) the menus and text fields did not take.
    NAV Translate(UInt32 auiRawKey, UInt32 auiCode);
    // A key of direction aeDir is held: keeps the key repeat going.
    bool DirectionHeld(NAV aeDir);
    // Back was pressed over the four main menus: leave menu mode, as the pad's B does.
    void SetLeaveMenus();
    bool LeaveMenus();
}
#endif

#endif
