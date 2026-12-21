// Menu calls the game makes into the built-in MenuQue commands (MenuQue.cpp). Types.h only.
#pragma once
#ifdef VIBLIVION_OBSE

#include "Types.h"

class EditableTextField;
class Menu;
class Tile;

namespace OBSEHooks
{
    // The ids of the tiles MenuQue moves by itself: <id> &Scroll; </id> and so on in a menu file.
    enum TILE_SYSTEM
    {
        TILE_SYSTEM_SCROLL = 249,
        TILE_SYSTEM_FOCUS_BOX = 250,
        TILE_SYSTEM_TEXT_EDIT = 251,
        TILE_SYSTEM_DRAG_RECT = 252,
        TILE_SYSTEM_DRAG_HORIZONTAL = 253,
        TILE_SYSTEM_DRAG_VERTICAL = 254,
    };
    void TileSystemAttach(Tile* apTile, SInt32 aiSystem);
    void TileReleased(Tile* apTile);

    // A menu opens before it has its content, or starts to close. Told more than once, a handler still runs once.
    void MenuOpened(Menu* apMenu);
    void MenuClosing(Menu* apMenu);
    // Runs the handlers for a click or a mouse-over; false when they closed the menu or freed the tile.
    bool MenuClicked(Menu* apMenu, SInt32 aiID, Tile* apTile);
    bool MenuEntered(Menu* apMenu, SInt32 aiID, Tile* apTile);
    // Whether a click on this id closes the generic menu.
    bool GenericMenuClicked(SInt32 aiID);

    // EditableTextField::SetEditing, when the state changed, and its destructor.
    void TextFieldEditing(EditableTextField* apField, bool abEditing);
    void TextFieldFreed(EditableTextField* apField);
    // Whether a custom text box took the key.
    bool TextEditKey(SInt32 aiKey);

    // Once a frame while a menu is up.
    void MenuQueIdle(float afWheel, bool abHeld);
    // Data\Menus\Strings\*.xml, once strings.xml is read.
    void LoadExtraStrings(Tile* apStrings);
}

#endif
