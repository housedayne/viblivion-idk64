// Keyboard menu navigation: letter keys that move the menu focus, select, go back and switch tabs.
#include "Oblivion/Interface/KeyboardNav.h"

#ifdef VIBLIVION_SDL
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"

// DirectInput codes; 0 unbinds. The directions follow the movement keys while bMenuKeysFollowMovement is set.
SettingT<INISettingCollection> bMenuKeyboardNav("bMenuKeyboardNav:Controls", true);
SettingT<INISettingCollection> bMenuKeysFollowMovement("bMenuKeysFollowMovement:Controls", true);
SettingT<INISettingCollection> iMenuKeyUp("iMenuKeyUp:Controls", 0x11);            // W
SettingT<INISettingCollection> iMenuKeyLeft("iMenuKeyLeft:Controls", 0x1E);        // A
SettingT<INISettingCollection> iMenuKeyDown("iMenuKeyDown:Controls", 0x1F);        // S
SettingT<INISettingCollection> iMenuKeyRight("iMenuKeyRight:Controls", 0x20);      // D
SettingT<INISettingCollection> iMenuKeySelect("iMenuKeySelect:Controls", 0x12);    // E
SettingT<INISettingCollection> iMenuKeyBack("iMenuKeyBack:Controls", 0x10);        // Q
SettingT<INISettingCollection> iMenuKeyPrevTab("iMenuKeyPrevTab:Controls", 0x2C);  // Z
SettingT<INISettingCollection> iMenuKeyNextTab("iMenuKeyNextTab:Controls", 0x2E);  // C

static bool s_bLeaveMenus;

static UInt8 DirectionKey(KeyboardNav::NAV aeDir)
{
    USERACTIONS eAction;
    SInt32 iKey;
    switch (aeDir)
    {
    case KeyboardNav::NAV_LEFT: eAction = UACTN_SLDLEFT; iKey = iMenuKeyLeft.uValue.i; break;
    case KeyboardNav::NAV_RIGHT: eAction = UACTN_SLDRIGHT; iKey = iMenuKeyRight.uValue.i; break;
    case KeyboardNav::NAV_UP: eAction = UACTN_FORWARD; iKey = iMenuKeyUp.uValue.i; break;
    case KeyboardNav::NAV_DOWN: eAction = UACTN_BACK; iKey = iMenuKeyDown.uValue.i; break;
    default: return 0;
    }
    if (bMenuKeysFollowMovement.uValue.b)
    {
        UInt8 ucBound = appMain->GetControls()->GetControl(eAction, DEVICE_KEYBOARD);
        if (ucBound != 0xFF)
            return ucBound;
    }
    return (UInt8)iKey;
}

void KeyboardNav::NewFrame()
{
    s_bLeaveMenus = false;
}

KeyboardNav::NAV KeyboardNav::Translate(UInt32 auiRawKey, UInt32 auiCode)
{
    // Codes with the high bit are the arrows, Enter and the like, or a repeat: they have their own handling.
    if (!bMenuKeyboardNav.uValue.b || !auiRawKey || !auiCode || (auiCode & 0x80000000))
        return NAV_NONE;
    if (Interface::IsTopMenuID((Interface::enumMenus)0x3FD))   // the Controls menu: the key may be a new binding
        return NAV_NONE;
    // the lockpicking menu reads WASD, E and Space itself (LockPickMenu.cpp): only Back goes through here
    if (Interface::IsTopMenuID(Interface::eLockPickMenu) && auiRawKey != iMenuKeyBack.uValue.u)
        return NAV_NONE;
    for (SInt32 i = NAV_LEFT; i <= NAV_DOWN; i++)
    {
        if (auiRawKey == DirectionKey((NAV)i))
            return (NAV)i;
    }
    if (auiRawKey == iMenuKeySelect.uValue.u)
    {
        // Activate closes a container (ContainerMenu::DoIdle): not both on one press.
        if (Interface::IsTopMenuID(Interface::eContainerMenu)
            && auiRawKey == appMain->GetControls()->GetControl(UACTN_ACTIVATE, DEVICE_KEYBOARD))
            return NAV_NONE;
        return NAV_SELECT;
    }
    if (auiRawKey == iMenuKeyBack.uValue.u)
        return NAV_BACK;
    if (auiRawKey == iMenuKeyPrevTab.uValue.u)
        return NAV_PREV_TAB;
    if (auiRawKey == iMenuKeyNextTab.uValue.u)
        return NAV_NEXT_TAB;
    return NAV_NONE;
}

bool KeyboardNav::DirectionHeld(NAV aeDir)
{
    UInt8 ucKey = bMenuKeyboardNav.uValue.b ? DirectionKey(aeDir) : 0;
    return ucKey && appMain->GetControls()->GetKeyboardButton(ucKey, TF_NORMAL);
}

void KeyboardNav::SetLeaveMenus() { s_bLeaveMenus = true; }
bool KeyboardNav::LeaveMenus() { return s_bLeaveMenus; }
#endif
