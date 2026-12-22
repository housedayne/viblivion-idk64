// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/VideoDisplayMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/Menus/VideoDisplayMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/Renderer.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x005DDA20 XB1.2.1 0x8234F998 PC1.2 0x005DD810 PC1.1 0x005CF660 PC1.0 0x005CF7E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005DD960 XB1.2.1 ? PC1.2 0x005DD750 PC1.1 0x005CF480 PC1.0 0x005CF600 XB1.0 ?.
VideoDisplayMenu::VideoDisplayMenu()
{
    pNameText = 0;
    pBackground = 0;
    pFirstDisplayText = 0;
    pSecondDisplayText = 0;
    pThirdDisplayText = 0;
    pFourthDisplayText = 0;
    pFifthDisplayText = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DD990 XB1.2.1 ? PC1.2 0x005DD780 PC1.1 0x005CF510 PC1.0 0x005CF690 XB1.0 ?.
void VideoDisplayMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pBackground = apTile;
    else if (aiID == 2)
        pNameText = apTile;
    else if (aiID == 3)
        pReturnButton = apTile;
    else if (aiID == 4)
        pFirstDisplayText = apTile;
    else if (aiID == 5)
        pSecondDisplayText = apTile;
    else if (aiID == 6)
        pThirdDisplayText = apTile;
    else if (aiID == 7)
        pFourthDisplayText = apTile;
    else if (aiID == 8)
        pFifthDisplayText = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DDB20 XB1.2.1 ? PC1.2 0x005DD910 PC1.1 0x005CF600 PC1.0 0x005CF780 XB1.0 ?.
void VideoDisplayMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 3)
        pReturnButton->Set(Tile::eAlpha, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DDB40 XB1.2.1 ? PC1.2 0x005DD930 PC1.1 0x005CF630 PC1.0 0x005CF7B0 XB1.0 ?.
void VideoDisplayMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 3)
        pReturnButton->Set(Tile::eAlpha, 255.0f);
}

// GLOBAL PC1.2.1 0x00B38CE0 XB1.2.1 ? PC1.2 0x00B38CE0 PC1.1 0x00AF7AEC PC1.0 0x00ADE900 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sVideoChange;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DDA50 XB1.2.1 ? PC1.2 0x005DD840 PC1.1 0x005CF4D0 PC1.0 0x005CF650 XB1.0 ?.
void VideoDisplayMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eVideoDisplayMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005DDB70 XB1.2.1 ? PC1.2 0x005DD960 PC1.1 0x005CF680 PC1.0 0x005CF800 XB1.0 ?.
void VideoDisplayMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    Tile* menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eVideoDisplayMenu);
    if (!menu_tile)
        return;
    Menu* pmenu = menu_tile->GetMenu();
    if (pmenu && dynamic_cast<VideoDisplayMenu*>(pmenu))
    {
        if (aiID == 3)
        {
            Close();
            VideoMenu::Show();
        }
        switch (aiID)
        {
        case 4:
            SetResolutionForRestart(800, 600);
            break;
        case 5:
            SetResolutionForRestart(1080, 607);
            break;
        case 6:
            SetResolutionForRestart(1024, 768);
            break;
        case 7:
            SetResolutionForRestart(1280, 607);
            break;
        case 8:
            SetResolutionForRestart(1280, 720);
            break;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DDAA0 XB1.2.1 - PC1.2 0x005DD890 PC1.1 0x005CF590 PC1.0 0x005CF710 XB1.0 ?.
void VideoDisplayMenu::SetResolutionForRestart(SInt32 aiNewW, SInt32 aiNewH)
{
    Renderer::SetNewResolution(aiNewW, aiNewH);
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eVideoDisplayMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
        }
    }
    Interface::CreateMessageMenu(sVideoChange.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
    VideoMenu::Show();
}
