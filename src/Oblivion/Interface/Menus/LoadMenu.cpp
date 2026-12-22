// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/LoadMenu.cpp).
#include <intrin.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x005AE4F0 XB1.2.1 ? PC1.2 0x005AE440 PC1.1 0x005A05A0 PC1.0 0x005A0780 XB1.0 ?.
LoadgameMenu::~LoadgameMenu()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AE140 XB1.2.1 0x8231ED70 PC1.2 0x005AE090 PC1.1 0x0059FFE0 PC1.0 0x0059FFA0 XB1.0 ?.
void LoadgameMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 offset = pim->GetCursorY();
    fScrollOffset = pScrollMarker->GetRealY() - offset;
}

// Finishes the load after the loading screen.
// Message shown when no save is selected.
// GLOBAL PC1.2.1 0x00B38748 XB1.2.1 ? PC1.2 0x00B38748 PC1.1 0x00AF811C PC1.0 0x00ADF190 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveGameNoLongerAvailable;
// Clears the load menu's background image and shows the pause menu.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AE080 XB1.2.1 0x8231EC70 PC1.2 0x005ADFD0 PC1.1 0x005A0100 PC1.0 0x005A02E0 XB1.0 ?.
void LoadgameMenu::Close()
{
    Tile* pLoadTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadMenu);
    if (!pLoadTile)
        return;
    LoadgameMenu* pMenu = (LoadgameMenu*)pLoadTile->GetMenu();
    if (!pMenu)
        return;
    TileImage* pImage = dynamic_cast<TileImage*>(pMenu->pLoadPicture);
    if (pImage)
        pImage->SetSourceTexture(0);
    pLoadTile->Set(0x1772, 2.0f);
    pMenu->StartFadeOut();
    Tile* pPauseTile = (Tile*)Tile::GetMenuByClass(Interface::ePauseMenu);
    if (pPauseTile && dynamic_cast<PauseMenu*>(pPauseTile->GetMenu()))
        PauseMenu::Show();
}

// Loads the save selected in the load menu.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AE190 XB1.2.1 0x8231F070 PC1.2 0x005AE0E0 PC1.1 0x005A0030 PC1.0 0x0059FFF0 XB1.0 ?.
void LoadgameMenu::ConfirmLoadGame()
{
    char cbutton = Interface::GetMessageMenuResult();
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eLoadMenu);
    LoadgameMenu* pme = (LoadgameMenu*)ptile->GetMenu();
    if (!pme)
        return;
    BSFile* entry = pme->pSavedFile;
    if (!entry)
    {
        pme->bBusy = 0;
        Interface::CreateMessageMenu(sSaveGameNoLongerAvailable.uValue.str, 0, 0, "", (const char*)0);
        return;
    }
    if (cbutton != 2 && pSaveLoadGame->LoadGame(entry, 0, 0))
    {
        pSaveLoadGame->DeleteSaveGameList();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        // 1.2 change: pending messages and notices are cleared after a load.
        Interface::ClearAllTextAndNotices();
#endif
    }
    if (Tile::GetMenuByClass(Interface::eLoadMenu))
        pme->bBusy = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AE220 XB1.2.1 0x8231F6A8 PC1.2 0x005AE170 PC1.1 0x005A00C0 PC1.0 0x005A0080 XB1.0 ?.
void LoadgameMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    pFocus->Set(Tile::eVisible, 1.0f);
}

// GLOBAL PC1.2.1 0x00B38750 XB1.2.1 ? PC1.2 0x00B38750 PC1.1 0x00AF7780 PC1.0 0x00ADED58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;

// Shows the screenshot and description of a save in the list.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AE240 XB1.2.1 0x8231FBA0 PC1.2 0x005AE190 PC1.1 0x005A01C0 PC1.0 0x005A03A0 XB1.0 ?.
void LoadgameMenu::UpdatePictureText(SInt32 iNumb)
{
    char TempString[0x12C];
    char pPlayername[0x12C];
    char pLocationname[0x12C];
    char pLevel[0x12C];
    char pDay[0x12C];
    char pFileDate[0x12C];
    SInt32 iscreenShotHeight;
#ifdef XENON // reading the save header needs the DVD
    XFileCachePause kPause;
#endif
    if (pSaveLoadGame->GetBusy())
        return;
    BSSimpleList<SaveGameFile*>* plist = pSaveFileList;
    if (iNumb == -1)
    {
        pLoadPicture->Set(Tile::eVisible, 1.0f);
        pLoadText->Set(Tile::eString, "");
        return;
    }
    SInt32 iint = 0;
    while (plist)
    {
        if (!plist->m_item)
            return;
        if (iNumb == iint)
            break;
        plist = plist->m_pkNext;
        ++iint;
    }
    if (!plist)
        return;
    TileImage* pimagetile = dynamic_cast<TileImage*>(this->pLoadPicture);
    if (pimagetile)
    {
        pimagetile->SetSourceTexture(NiPointer<NiTexture>(0));
        pimagetile->Set(Tile::eVisible, 2.0f);
    }
    BSFile* pFile = plist->m_item;
    NiTexture* ptexture = pSaveLoadGame->GetSaveGameData(pFile, 0, pPlayername, pLocationname, pLevel, pDay, pFileDate, 0, &iscreenShotHeight, false);
    sprintf(TempString, "%s\n%s\n%s\n%s\n%s", pPlayername, pLocationname, pLevel, pDay, pFileDate);
    this->pLoadText->Set(Tile::eString, TempString);
    this->pLoadPicture->Set(Tile::eUser0, (float)iscreenShotHeight);
    if (pimagetile)
    {
        pimagetile->SetSourceTexture(NiPointer<NiTexture>(ptexture));
        if (!ptexture)
        {
            pimagetile->Set(Tile::eVisible, 1.0f);
            this->pLoadText->Set(Tile::eString, sSaveGameCorruptMenuMessage.uValue.str);
            return;
        }
    }
    else if (!ptexture)
        return;
    ptexture->DecRefCount();
}

// GLOBAL PC1.2.1 0x00B38760 XB1.2.1 ? PC1.2 0x00B38760 PC1.1 0x00AF7E4C PC1.0 0x00ADEC40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDeleteSaveGame;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AE560 XB1.2.1 0x8231F420 PC1.2 0x005AE4B0 PC1.1 0x005A03E0 PC1.0 0x005A05C0 XB1.0 ?.
void LoadgameMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (!apTarget)
        return;
    if ((SInt32)aiID >= 0x65)
    {
#ifndef XENON
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
        pLastFocus = 0;
        if (!pFocus)
            return;
        this->pFocus->Set(Tile::eDepth, apTarget->GetRealDepth() - this->pFocus->GetFloat(Tile::eUser15));
        this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - 2.0f);
        this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - 2.0f);
        this->pFocus->Set(Tile::eX, apTarget->GetRealX());
        this->pFocus->Set(Tile::eY, apTarget->GetRealY());
        this->pFocus->Set(Tile::eVisible, 2.0f);
        this->pLastFocus = apTarget;
        SInt32 inum = (SInt32)apTarget->GetFloat(Tile::eUser0);
        UpdatePictureText(inum);
    }
    else if (this->pFocus)
    {
        this->pFocus->Set(Tile::eVisible, 1.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AEDF0 XB1.2.1 0x8231F730 PC1.2 0x005AED40 PC1.1 0x005A0D60 PC1.0 0x005A0F40 XB1.0 ?.
bool LoadgameMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::GetTopMenuID() == GetClass() && aiButton == Interface::eButtonX)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        Tile* pclicked_tile = pim ? pim->GetMouseOverTarget() : 0;
        if (pclicked_tile && pclicked_tile->GetFloat(Tile::eID) >= 101.0f)
        {
            BSSimpleList<SaveGameFile*>* plist = pSaveFileList;
            SInt32 inum = (SInt32)pclicked_tile->GetFloat(Tile::eUser0);
            SInt32 iint = 0;
            pSavedFile = 0;
            for (; plist && plist->GetItem(); plist = plist->m_pkNext, iint++)
            {
                if (this->pSavedFile)
                    break;
                if (inum == iint)
                    this->pSavedFile = plist->m_item;
            }
            if (this->pSavedFile)
            {
                pDeletingItem = pclicked_tile;
                Interface::CreateMessageMenu(sDeleteSaveGame.String(), LoadgameMenu::ConfirmDeleteGame, 1, sNo.String(), sYes.String(), (const char*)0);
                bBusy = 1;
                return true;
            }
        }
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B38780 XB1.2.1 ? PC1.2 0x00B38780 PC1.1 0x00AF83F0 PC1.0 0x00ADECA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLoadWhilePlaying;
// GLOBAL PC1.2.1 0x00B38768 XB1.2.1 ? PC1.2 0x00B38768 PC1.1 0x00AF7AB0 PC1.0 0x00ADEB78 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLoadFromMainMenu;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AEED0 XB1.2.1 0x8231EDF8 PC1.2 0x005AEE20 PC1.1 0x005A0E40 PC1.0 0x005A1020 XB1.0 ?.
void LoadgameMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (bBusy)
        return;
    if (aiID == 1)
    {
        if (pLoadPicture)
            this->pLoadPicture->Set(Tile::eVisible, 1.0f);
        Close();
        PauseMenu::Show();
        MainMenu::SetContinueVisible(pSaveLoadGame && pSaveLoadGame->GetSaveGameList() && pSaveLoadGame->GetSaveGameList()->GetItem());
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
        if (ptile && ptile->GetMenu())
            return;
        pSaveLoadGame->DeleteSaveGameList();
        return;
    }
    if ((SInt32)aiID < 0x65)
        return;
    BSSimpleList<SaveGameFile*>* plist = pSaveFileList;
    SInt32 inum = (SInt32)apTarget->GetFloat(Tile::eUser0);
    for (SInt32 iint = 0; plist && plist->GetItem(); plist = plist->m_pkNext, iint++)
    {
        if (inum != iint)
            continue;
        BSFile* pfile = plist->m_item;
        if (!pfile)
            return;
        pSavedFile = pfile;
        bool deleteMode = (InterfaceManager::Instance(false, true)->iModifierKeys & (1 << 2)) != 0;
        if (deleteMode)
        {
            pDeletingItem = apTarget;
            Interface::CreateMessageMenu(sDeleteSaveGame.String(), LoadgameMenu::ConfirmDeleteGame, 1, sNo.String(), sYes.String(), (const char*)0);
        }
        else if (pPlayer && pPlayer->Get3D() && !pPlayer->IsDead(false))
            Interface::CreateMessageMenu(sLoadWhilePlaying.String(), LoadgameMenu::ConfirmLoadGame, 2, sNo.String(), sYes.String(), (const char*)0);
        else
            Interface::CreateMessageMenu(sLoadFromMainMenu.String(), LoadgameMenu::ConfirmLoadGame, 1, sYes.String(), sNo.String(), (const char*)0);
        this->bBusy = 1;
        return;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AE430 XB1.2.1 ? PC1.2 0x005AE380 PC1.1 0x005A00E0 PC1.0 0x005A02C0 XB1.0 ?.
void LoadgameMenu::ClearSaveFile()
{
    LoadgameMenu* pMenu = (LoadgameMenu*)((Tile*)Tile::GetMenuByClass(Interface::eLoadMenu))->GetMenu();
    if (pMenu)
        pMenu->pSavedFile = 0;
}

// Message shown after a save is deleted.
// GLOBAL PC1.2.1 0x00B387E0 XB1.2.1 ? PC1.2 0x00B387E0 PC1.1 0x00AF81D0 PC1.0 0x00ADE9F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDeleteSuccessful;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AECA0 XB1.2.1 0x8231F178 PC1.2 0x005AEBF0 PC1.1 0x005A0C10 PC1.0 0x005A0DF0 XB1.0 ?.
void LoadgameMenu::ConfirmDeleteGame()
{
    char mode = Interface::GetMessageMenuResult();
    LoadgameMenu* menu = (LoadgameMenu*)Tile::GetMenuByClass(Interface::eLoadMenu)->GetMenu();
    if (!menu)
        return;
    if (mode == 2)
    {
        NiTListItem<Tile*>* pos = menu->pLoadListPane->xChildren.m_pkTail;
        Tile* cur = 0;
        Tile* next = 0;
        while (pos)
        {
            if (cur == menu->pDeletingItem)
                break;
            if (cur && cur->GetFloat(Tile::eVisible) != 1.0f && cur->GetFloat(Tile::eXDefault) > 0.0f)
                next = cur;
            cur = menu->pLoadListPane->xChildren.GetPrev(pos);
        }
        if (cur)
        {
            if (pos)
            {
                do
                {
                    next = menu->pLoadListPane->xChildren.GetPrev(pos);
                } while (pos && (next->GetFloat(Tile::eVisible) == 1.0f || cur->GetFloat(Tile::eXDefault) <= 0.0f));
                if (!next || next->GetFloat(Tile::eVisible) == 1.0f)
                    next = 0;
            }
            if (next)
            {
                const char* name = next->GetString(Tile::eUser3);
                menu->pSaveFocusName.Set(name, 0);
            }
        }
        pSaveLoadGame->DeleteSavegame(menu->pSavedFile, 0);
        Interface::ShowText(sDeleteSuccessful.uValue.str, 0, 1, -1.0f);
        menu->UpdateList();
    }
    menu->bBusy = 0;
}

// GLOBAL PC1.2.1 0x00B3B3F0 XB1.2.1 ? PC1.2 0x00B3B3F0 PC1.1 0x00AFC400 PC1.0 0x00AE2E00 XB1.0 ?. Name src: inferred
UInt32 g_uiLoadNamedSaveCount;
// GLOBAL PC1.2.1 0x00B386F0 XB1.2.1 ? PC1.2 0x00B386F0 PC1.1 0x00AF8360 PC1.0 0x00ADF3A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplaySave;
// GLOBAL PC1.2.1 0x00B386F8 XB1.2.1 ? PC1.2 0x00B386F8 PC1.1 0x00AF7BA8 PC1.0 0x00ADEBF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayPlayTime;
// GLOBAL PC1.2.1 0x00B38700 XB1.2.1 ? PC1.2 0x00B38700 PC1.1 0x00AF7828 PC1.0 0x00ADEC70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayNoSaves;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AEA60 XB1.2.1 0x8231E8C0 PC1.2 0x005AE9B0 PC1.1 0x005A09D0 PC1.0 0x005A0BB0 XB1.0 ?.
Tile* LoadgameMenu::Create(bool abForceReload)
{
    char TempString[0x12C];
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eLoadMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\Options\\load_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x40E)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        LoadgameMenu* pme = dynamic_cast<LoadgameMenu*>(pmenu);
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        if (abForceReload)
            pme->pExitButton->Set(Tile::eVisible, 1.0f);
#ifdef XENON // the Xbox asks for a storage device (or a sign-in) before listing the saves
        UInt32 uiSize = pSaveLoadGame->GetXenonSaveFileSize();
        if (uiSize)
            XNotifyListener::Instance()->QueueStorageRequest(uiSize, LoadgameMenu::OnDeviceSelected, 0);
        else if (!XGamerProfile::Instance()->IsActivePlayerSignedIn())
            XNotifyListener::Instance()->RequestSignIn(LoadgameMenu::OnSignedIn, 0);
        XNotifyListener::Instance()->bSaveDeviceChanged = false;
        UInt32 uiIndex = 0;
        Tile* pfirst = 0;
        if (!Tile::GetMenuByClass(Interface::eMainMenu))
            pSaveLoadGame->BuildSaveGameList();
#else
        bool bResult = pSaveLoadGame->ConvertPCSaveGames();
        UInt32 uiIndex = 0;
        Tile* pfirst = 0;
        if (!Tile::GetMenuByClass(Interface::eMainMenu) || bResult)
            pSaveLoadGame->BuildSaveGameList();
#endif
        BSSimpleList<SaveGameFile*>* plist = pSaveLoadGame->GetSaveGameList();
        pme->pSaveFileList = plist;
        UInt32 uiCount = plist->ItemsInList();
        if (!uiCount)
            pfirst = pme->AddSaveGame(TempString, 0, 0, 0);
        for (; plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            Tile* pnew = pme->AddSaveGame(TempString, uiIndex, plist->m_item, uiCount);
            if (!pfirst)
                pfirst = pnew;
            uiIndex++;
        }
        ptile->UpdateChildren(false);
        pmenu->PrepForVisibility(0);
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(pfirst, 0xFDD, 0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057D3F0 XB1.2.1 ? PC1.2 0x0057D320 PC1.1 0x00570220 PC1.0 0x00570420 XB1.0 ?.
bool LoadgameMenu::CanExit()
{
    return pExitButton && pExitButton->GetFloat(Tile::eVisible) == 2.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AE6D0 XB1.2.1 0x8231F8D0 PC1.2 0x005AE620 PC1.1 0x005A0600 PC1.0 0x005A07E0 XB1.0 ?.
Tile* LoadgameMenu::AddSaveGame(char* apName, SInt32 aiIndex, BSFile* apFile, SInt32 saves)
{
    char sLevel[0x100];
    char sTotalTimePlayed[0x100];
    char sFileName[0x100];
    UInt32 isaveGameNumber;
    if (!aiIndex)
        g_uiLoadNamedSaveCount = 0;
    Tile* pparent = pLoadListPane;
    BSStringT<char> xtemplate_name("save_game_template");
    Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
    if (apFile)
    {
#ifdef XENON
        sFileName[0] = 0;
        pSaveLoadGame->GetSaveGameDisplayData(apFile, &isaveGameNumber, sLevel, sTotalTimePlayed, 0, sFileName);
#else
        pSaveLoadGame->GetSaveGameDisplayData(apFile, &isaveGameNumber, sFileName, sLevel, sTotalTimePlayed);
#endif
        if (!strlen(sFileName))
            sprintf(apName, "%s %i - %s\n%s: %s", sMenuDisplaySave.uValue.str, isaveGameNumber, sLevel, sMenuDisplayPlayTime.uValue.str, sTotalTimePlayed);
        else
        {
            sprintf(apName, "%s\n%s: %s", sFileName, sMenuDisplayPlayTime.uValue.str, sTotalTimePlayed);
            g_uiLoadNamedSaveCount++;
        }
    }
    else
    {
        sprintf(apName, sMenuDisplayNoSaves.uValue.str);
        UpdatePictureText(-1);
    }
    if (pnew)
    {
        pnew->Set(Tile::eUser0, (float)(SInt32)aiIndex);
        for (SInt32 i = 0; i < 0x100; i++)
        {
            sLevel[i] = apName[i];
            if (sLevel[i] == ' ')
                sLevel[i] = '_';
            if (!sLevel[i])
                break;
        }
        sLevel[0xFF] = 0;
        pnew->SetName(sLevel);
        pnew->Set(Tile::eUser3, apName);
        pnew->Set(Tile::eID, (float)(SInt32)(aiIndex + 0x65));
        if (!pSaveFocusName.CompareI(apName))
        {
            InterfaceManager::Instance(false, true);
            pnew->Set(Tile::eXDefault, (float)InterfaceManager::Instance(false, true)->GetLastXDefault(1));
        }
    }
    return pnew;
}

#ifdef XENON
// Rebuilds the list once the player has signed in.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8231E7A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void LoadgameMenu::OnSignedIn()
{
    Tile* pTile = Tile::GetMenuByClass(Interface::eLoadMenu);
    if (pTile)
        ((LoadgameMenu*)pTile->GetMenu())->UpdateList();
}

// Rescans the storage device the player picked and rebuilds the list.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8231E7F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void LoadgameMenu::OnDeviceSelected()
{
    pSaveLoadGame->MigrateLocalSaves();
    Tile* pTile = Tile::GetMenuByClass(Interface::eLoadMenu);
    if (pTile)
        ((LoadgameMenu*)pTile->GetMenu())->UpdateList();
}

// Rebuilds the list after a storage-device change.
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x8231F6E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void LoadgameMenu::DoIdle()
{
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bChanged = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bChanged)
        UpdateList();
}
#endif

// Rebuilds the save list.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AE980 XB1.2.1 0x8231FE40 PC1.2 0x005AE8D0 PC1.1 0x005A08C0 PC1.0 0x005A0AA0 XB1.0 ?.
void LoadgameMenu::UpdateList()
{
#ifdef XENON // the save scan reads the storage device, so the background file cache waits
    XFileCachePause kPause;
#endif
    char acName[0x12C];
    NiTListItem<Tile*>* pNode = pLoadListPane->xChildren.m_pkHead;
    while (pNode)
    {
        Tile*& pChild = pNode->m_element;
        pNode = pNode->m_pkNext;
        if (pChild)
            delete pChild;
    }
    this->pLoadListPane->xChildren.RemoveAll();
    pSaveLoadGame->DeleteSaveGameList();
    pSaveLoadGame->BuildSaveGameList();
    BSSimpleList<SaveGameFile*>* pList = pSaveLoadGame->GetSaveGameList();
    pSaveFileList = pList;
    UInt32 uiIndex = 0;
    UInt32 uiCount = pList->ItemsInList();
    if (!uiCount)
    {
        AddSaveGame(acName, 0, 0, 0);
        return;
    }
    for (; pList; pList = pList->m_pkNext)
    {
        if (!pList->GetItem())
            break;
        AddSaveGame(acName, uiIndex, pList->m_item, uiCount);
        uiIndex++;
    }
}

// Keep constructor string cleanup nonthrowing.

// FUNCTION PC1.2.1 0x005AE450 XB1.2.1 ? PC1.2 0x005AE3A0 PC1.1 0x005A0510 PC1.0 0x005A06F0 XB1.0 ?.
LoadgameMenu::LoadgameMenu()
{
    pExitButton = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pLastFocus = 0;
    fScrollOffset = 0.0f;
    pFocus = 0;
    pSaveFileList = 0;
    pSavedFile = 0;
    pDeletingItem = 0;
    pSaveFocusName.Free(0);
    bBusy = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005D2C60 XB1.2.1 ? PC1.2 F0x005ADF40 PC1.1 F0x0059FF50 PC1.0 F0x005C39F0 XB1.0 ?.
void LoadgameMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    reinterpret_cast<SaveMenu*>(this)->SaveMenu::AttachTileByID(aiID, apTile);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005D2D80 XB1.2.1 ? PC1.2 F0x005D2B50 PC1.1 F0x005C3610 PC1.0 0x005A00A0 XB1.0 ?.
void LoadgameMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    reinterpret_cast<SaveMenu*>(this)->SaveMenu::DoStillDown(aiID, apTarget);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005D2F90 XB1.2.1 ? PC1.2 F0x005D2D60 PC1.1 F0x005C3830 PC1.0 F0x005C3A80 XB1.0 ?.
void LoadgameMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    reinterpret_cast<SaveMenu*>(this)->SaveMenu::DoWheelMove(aiID, apTarget);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetBusy()
{
    return ((m_iSaveLoadStates >> 16) & 1) ? true : false;
}
