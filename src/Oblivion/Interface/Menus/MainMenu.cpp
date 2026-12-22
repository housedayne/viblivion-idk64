// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MainMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#include "TESShared/BSTimer.h"
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWorldSpace.h"
#include "Oblivion/Misc/XFileCache.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/FileIO/Archive.h"
#include "TESShared/TESDataHandler.h"
#include <string.h>
#include "Types.h"
#include <windows.h>
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FC4E0 XB1.2.1 ? PC1.2 0x009FC200 PC1.1 0x009CCD40 PC1.0 0x009BCF90 XB1.0 ?.
// DEST PC1.2.1 0x00A24D50 XB1.2.1 ? PC1.2 0x00A24A70 PC1.1 0x009F9A10 PC1.0 0x009E8390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1436C XB1.2.1 ? PC1.2 0x00B1436C PC1.1 0x00AFC5CC PC1.0 0x00AE2FCC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sCharGenQuest("sCharGenQuest:General", "0002466E");
// INIT PC1.2.1 0x009FC540 XB1.2.1 ? PC1.2 0x009FC260 PC1.1 0x009CCD60 PC1.0 0x009BCFB0 XB1.0 ?.
// DEST PC1.2.1 0x00A24D80 XB1.2.1 ? PC1.2 0x00A24AA0 PC1.1 0x009F9A20 PC1.0 0x009E83A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14374 XB1.2.1 ? PC1.2 0x00B14374 PC1.1 0x00AFC5D4 PC1.0 0x00AE2FD4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "Special\\TES4Title.mp3");

// GLOBAL PC1.2.1 0x00B38770 XB1.2.1 ? PC1.2 0x00B38770 PC1.1 0x00AF893C PC1.0 0x00ADF9C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sContinueLastSave;
// GLOBAL PC1.2.1 0x00B38778 XB1.2.1 ? PC1.2 0x00B38778 PC1.1 0x00AF81E8 PC1.0 0x00ADEEA0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sStartNewGame;
// GLOBAL PC1.2.1 0x00B38D08 XB1.2.1 ? PC1.2 0x00B38D08 PC1.1 0x00AF7A4C PC1.0 0x00ADEA70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCancel;
// GLOBAL PC1.2.1 0x00B38C58 XB1.2.1 ? PC1.2 0x00B38C58 PC1.1 0x00AF810C PC1.0 0x00ADF518 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sExitGameAffirm;
// GLOBAL PC1.2.1 0x00B38C50 XB1.2.1 ? PC1.2 0x00B38C50 PC1.1 0x00AF8480 PC1.0 0x00ADF360 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sExitGameQuestion;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;

// Opens the load menu.
// Opens the options menu.
// Opens the credits menu.

// FUNCTION PC1.2.1 0x005B6020 XB1.2.1 ? PC1.2 0x005B5E30 PC1.1 0x005A7840 PC1.0 0x005A7B40 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B5800 XB1.2.1 0x82329EC0 PC1.2 0x005B5610 PC1.1 0x005A7220 PC1.0 0x005A7540 XB1.0 ?.
void MainMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 2)
        pContinueButton = apTile;
    else if (aiID == 3)
        pNewButton = apTile;
    else if (aiID == 4)
        pLoadButton = apTile;
    else if (aiID == 5)
        pOptionsButton = apTile;
    else if (aiID == 6)
        pCreditsButton = apTile;
    else if (aiID == 7)
        pQuitButton = apTile;
    else if (aiID == 8)
        pBackdrop = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B64C0 XB1.2.1 0x8232A008 PC1.2 0x005B62D0 PC1.1 0x005A7D50 PC1.0 0x005A8050 XB1.0 ?.
void MainMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (bBusy)
        return;
    switch (aiID)
    {
    case 2:
        bBusy = true;
        Interface::CreateMessageMenu(sContinueLastSave.uValue.str, MainMenu::ConfirmLoadGame, 1, sYes.uValue.str, sNo.uValue.str, (const char*)0);
        break;
    case 3:
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        Interface::CreateMessageMenu(sStartNewGame.uValue.str, ConfirmNewGame, 1, sYes.uValue.str, sNo.uValue.str, (const char*)0);
        break;
    case 4:
        DoLeave(aiID, apTarget);
        LoadgameMenu::Create(0);
        break;
    case 5:
        DoLeave(aiID, apTarget);
        OptionsMenu::Create();
        break;
    case 6:
        DoLeave(aiID, apTarget);
        CreditsMenu::Create();
        break;
    case 7:
        DoLeave(aiID, apTarget);
        bBusy = true;
        Interface::CreateMessageMenu(sExitGameQuestion.uValue.str, ClickButtonCancel, 1, sExitGameAffirm.uValue.str, sCancel.uValue.str, (const char*)0);
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005BD9E0 XB1.2.1 ? PC1.2 F0x005BD8B0 PC1.1 0x005A7310 PC1.0 F0x005AF330 XB1.0 ?.
void MainMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
}

// Sets three button values to 1. Probably HideButtons or ShowButtons.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B5A80 XB1.2.1 ? PC1.2 0x005B5890 PC1.1 0x005A7370 PC1.0 0x005A7670 XB1.0 ?.
void MainMenu::HideButtons()
{
    this->pMenu->Set(Tile::eUser0, 1.0f);
    this->pMenu->Set(Tile::eUser1, 1.0f);
    this->pMenu->Set(Tile::eUser2, 1.0f);
}

// The open main menu.

// GLOBAL PC1.2.1 0x00B14374 XB1.2.1 ? PC1.2 0x00B14374 PC1.1 0x00AFC5D4 PC1.0 0x00AE2FD4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sMainMenuMusic;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B5AC0 XB1.2.1 0x8232A230 PC1.2 0x005B58D0 PC1.1 0x005A73B0 PC1.0 0x005A76B0 XB1.0 ?.
void MainMenu::PlayMainMenuMusic()
{
    char pfileName[0x104];
    strcpy(pfileName, "Data\\Music\\");
    strcat(pfileName, sMainMenuMusic.uValue.str);
    AudioManager::SetMainMenuMusic(1);
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager && paudioManager->MediaOpen(8, (char*)pfileName, 0))
        paudioManager->MediaPlay();
}

// GLOBAL PC1.2.1 0x00B3B40C XB1.2.1 0x82AF15A0 PC1.2 0x00B3B40C PC1.1 0x00AFC590 PC1.0 0x00AE2F90 XB1.0 ?. Name src: OR PDB
MainMenu* MainMenu::pIntance;

// FUNCTION PC1.2.1 0x005B5870 XB1.2.1 INLINEE PC1.2 0x005B5680 PC1.1 0x005A70F0 PC1.0 0x005A7410 XB1.0 ?.
MainMenu::~MainMenu()
{
    MainMenu::pIntance = 0;
    AudioManager::SetMainMenuMusic(0);
#ifndef XENON // the Xbox does not resume the media stream here
    AudioManager* sound = appMain->GetAudioManager();
    if (sound)
    {
        sound->MediaUnPause();
        if (sound->MediaOpen(0xFFFF, 0, 0))
            sound->MediaPlay();
        if (MoviePlayer::pCurrentMovie)
        {
            UInt32 type = MoviePlayer::pCurrentMovie->ePlayingState;
            bool has = type != 0;
            if (has && type != 2)
            {
                sound->Mute();
                sound->MediaPause();
            }
        }
    }
#endif
    pSaveLoadGame->DeleteSaveGameList();
    InterfaceManager::Instance(false, true)->bFirstChanceLoad = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B5960 XB1.2.1 0x82329E30 PC1.2 0x005B5770 PC1.1 0x005A71E0 PC1.0 0x005A7500 XB1.0 ?.
void MainMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Whether the title movie is playing.
// GLOBAL PC1.2.1 0x00B3B408 XB1.2.1 0x82AF1599 PC1.2 0x00B3B408 PC1.1 0x00AFC58C PC1.0 0x00AE2F8C XB1.0 ?. Name src: OR PDB
bool bPlayingMainMenuMovie;
// Path of the main menu movie.
// Plays a Bink movie.

// Set once the main menu has been opened.
// GLOBAL PC1.2.1 0x00B3B409 XB1.2.1 0x82AF159A PC1.2 0x00B3B409 PC1.1 0x00AFC58D PC1.0 0x00AE2F8D XB1.0 ?. Name src: OR PDB
bool bMainMenuWasHere;

// FUNCTION PC1.2.1 0x005B5F20 XB1.2.1 0x82329778 PC1.2 0x005B5D30 PC1.1 0x005A7750 PC1.0 0x005A7A50 XB1.0 ?.
MainMenu::MainMenu()
{
    MainMenu::pIntance = this;
    pContinueButton = 0;
    pNewButton = 0;
    pLoadButton = 0;
    pOptionsButton = 0;
    pCreditsButton = 0;
    pQuitButton = 0;
    pBackdrop = 0;
    bBusy = false;
    bWarnedAboutSaving = false;
    bPlayingMainMenuMovie = MoviePlayer::GetPlaying();
    if (!bPlayingMainMenuMovie)
        bPlayingMainMenuMovie = MoviePlayer::PlayBackground(MoviePlayer::sMainMenuMovie.uValue.str, true);
    AudioManager::SetMainMenuMusic(1);
    AudioManager* paudioManager = appMain->GetAudioManager();
    paudioManager->KillAllOfType(3);
#ifndef XENON // the Xbox main menu does not start the menu music here
    if (paudioManager)
    {
        bool bState = MoviePlayer::GetPlaying();
        if (!bState || MoviePlayer::pCurrentMovie->ePlayingState == MOVIE_PLAYING_BACKGROUND)
        {
            paudioManager->MediaUnPause();
            PlayMainMenuMusic();
        }
    }
#endif
    bMainMenuWasHere = true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B5C90 XB1.2.1 0x8232AAF0 PC1.2 0x005B5AA0 PC1.1 0x005A7580 PC1.0 0x005A7880 XB1.0 ?.
void MainMenu::StartTitleFade()
{
    MainMenu::pIntance->pMenu->Set(Tile::eUser3, 255.0f);
    Tile* pTile = MainMenu::pIntance->GetMenuTile();
    pTile->AddFadeControl(Tile::eUser3, 255.0f, 0.0f, pTile->GetFloat(Tile::eUser4));
    bPlayingMainMenuMovie = MoviePlayer::GetPlaying();
    if (!bPlayingMainMenuMovie)
        bPlayingMainMenuMovie = MoviePlayer::PlayBackground(MoviePlayer::sMainMenuMovie.uValue.str, true);
    if (bPlayingMainMenuMovie)
        MainMenu::pIntance->pBackdrop->Set(Tile::eVisible, 1.0f);
    else
        MainMenu::pIntance->pBackdrop->Set(Tile::eVisible, 2.0f);
}

// Returns the pressed message box button.

// GLOBAL PC1.2.1 0x00B386D8 XB1.2.1 ? PC1.2 0x00B386D8 PC1.1 0x00AF86E8 PC1.0 0x00ADF7C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveNotAvailable;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;

// Exit game question callback.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B59B0 XB1.2.1 0x82329F30 PC1.2 0x005B57C0 PC1.1 0x005A7290 PC1.0 0x005A75B0 XB1.0 ?.
void MainMenu::ClickButtonCancel()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
    char cButton = Interface::GetMessageMenuResult();
    if (pTile)
        ((MainMenu*)pTile->GetMenu())->bBusy = true;
    if (cButton == 1)
    {
        if (pTile)
        {
            InterfaceManager* pManager = InterfaceManager::Instance(false, true);
            pManager->GetMenusRoot()->GetModel()->SetAppCulled(true);
            pManager->GetCursor()->GetModel()->SetAppCulled(true);
            pManager->Click(0);
        }
        appMain->bQuitGame = 1;
    }
    else if (pTile)
        ((MainMenu*)pTile->GetMenu())->bBusy = false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B5B70 XB1.2.1 0x8232A900 PC1.2 0x005B5980 PC1.1 0x005A7450 PC1.0 0x005A7750 XB1.0 ?.
void MainMenu::SetContinueVisible(bool abVisible)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
    if (!ptile)
        return;
    MainMenu* pme = (MainMenu*)ptile->GetMenu();
    if (abVisible)
    {
        if (pme->pContinueButton->GetFloat(Tile::eVisible) != 2.0f)
        {
            pme->pContinueButton->Set(Tile::eVisible, 2.0f);
            InterfaceManager::Instance(false, true);
            UInt32& riID = InterfaceManager::Instance(false, true)->iLastXDefault;
            ++riID;
            pme->pContinueButton->Set(Tile::eXDefault, (float)riID);
            pme->pNewButton->Set(Tile::eXDefault, 1.0f);
        }
    }
    else if (pme->pContinueButton->GetFloat(Tile::eVisible) != 1.0f)
    {
        pme->pContinueButton->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(false, true);
        UInt32& riID = InterfaceManager::Instance(false, true)->iLastXDefault;
        ++riID;
        pme->pNewButton->Set(Tile::eXDefault, (float)riID);
    }
}

// Continue last save question callback.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B5D60 XB1.2.1 0x8232AC48 PC1.2 0x005B5B70 PC1.1 0x005A7CC0 PC1.0 0x005A7FC0 XB1.0 ?.
void MainMenu::ConfirmLoadGame()
{
    char cButton = Interface::GetMessageMenuResult();
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
    if (pTile)
    {
        MainMenu* pMenu = (MainMenu*)pTile->GetMenu();
        if (pMenu)
        {
            pMenu->bBusy = true;
            if (cButton == 1)
            {
                BSSimpleList<SaveGameFile*>* pFiles = pSaveLoadGame->GetSaveGameList();
                if (pFiles && pFiles->GetItem())
                {
                    if (pSaveLoadGame->LoadGame(pFiles->m_item, 0, false))
                    {
                        pSaveLoadGame->DeleteSaveGameList();
                        Close();
                        return;
                    }
                }
                else
                {
                    Interface::CreateMessageMenu(sSaveNotAvailable.uValue.str, 0, 0, sOk.uValue.str, (const char*)0);
                }
            }
            pMenu->bBusy = false;
        }
    }
}

// Form ID of the character generation quest, as hex text.
// GLOBAL PC1.2.1 0x00B1436C XB1.2.1 ? PC1.2 0x00B1436C PC1.1 0x00AFC5CC PC1.0 0x00AE2FCC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> sCharGenQuest;
// Set when a new game starts.
void DoNothing();

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B5A30 XB1.2.1 0x8232A1A0 PC1.2 0x005B5840 PC1.1 0x005A7330 PC1.0 0x005A7630 XB1.0 ?.
void MainMenu::ShowButtons()
{
    pMenu->Set(Tile::eUser0, 2.0f);
    this->pMenu->Set(Tile::eUser1, 2.0f);
    pMenu->Set(Tile::eUser1, 2.0f);
}

// New game question callback.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B5DF0 XB1.2.1 0x8232AD38 PC1.2 0x005B5C00 PC1.1 0x005A7640 PC1.0 0x005A7940 XB1.0 ?.
void MainMenu::ConfirmNewGame()
{
    char cbutton = Interface::GetMessageMenuResult();
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMainMenu);
    if (!ptile || !ptile->GetMenu() || cbutton != 1)
        return;
    char* pstopString;
    TESForm* pform = TESForm::GetFormByNumericID(strtol(sCharGenQuest.uValue.str, &pstopString, 16));
    TESQuest* pcharGenQuest;
    if (pform && pform->GetFormType() == QUST_ID && (pcharGenQuest = dynamic_cast<TESQuest*>(pform)) != 0)
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        // 1.2 change: new game starts with Tamriel set as the world space.
        TESWorldSpace* ptamriel = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C));
        tes->SetWorldSpace(ptamriel);
#endif
        MainMenu::Close();
        AudioManager::SetMainMenuMusic(0);
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (paudioManager)
        {
            paudioManager->MediaOpen(0xFFFF, 0, 0);
            paudioManager->MediaOpen(2, 0, 0);
            paudioManager->MediaPlay();
        }
        Interface::bIsLoadingNewGame = true;
        pPlayer->SetLoadingFromMainMenu(1);
        pcharGenQuest->SetEnabled(true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: player anims are no longer queued when a new game starts.
        pPlayer->QueuePlayerAnims();
#endif
#ifdef VIBLIVION_OBSE
        OBSEHooks::NewGame();  // OBSE replaced this call
#else
        DoNothing();
#endif
    }
    else
        Warning("Unable to find character generation quest '%s'.", sCharGenQuest.uValue.str);
}

UInt32 NextLastXDefault(UInt32 arg);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B6040 XB1.2.1 0x82329948 PC1.2 0x005B5E50 PC1.1 0x005A7860 PC1.0 0x005A7B60 XB1.0 ?.
Tile* MainMenu::Create()
{
    Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eMainMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    Interface::HideMenus();
    Interface::EmergencyCloseAllMenusAndBreakStuff();
    Interface::ToggleReticle(3);
    NiAlphaAccumulator* paccum = new NiAlphaAccumulator;
    NiRenderer::GetRenderer()->SetSorter(paccum);
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\main_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return ptile;
    if (pmenu->GetClass() == 0x414)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        MainMenu* pme = dynamic_cast<MainMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Main Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
#ifndef XENON  // the Xbox shows no version string
        Tile* pversion = Tile::GetTileByName(ptile, "version");
        DWORD handle;
        DWORD infoSize = GetFileVersionInfoSizeA("Oblivion.EXE", &handle);
        if (infoSize && pversion)
        {
            void* pData = FormHeap_Allocate(infoSize);
            GetFileVersionInfoA("Oblivion.EXE", handle, infoSize, pData);
            char* versionString;
            UINT uiLength;
            VerQueryValueA(pData, "\\StringFileInfo\\040904b0\\ProductVersion", (void**)&versionString, &uiLength);
            pversion->Set(Tile::eString, versionString);
            ::operator delete(pData);
        }
#endif
        if (bPlayingMainMenuMovie)
            pme->pBackdrop->Set(Tile::eVisible, 1.0f);
        else
            pme->pBackdrop->Set(Tile::eVisible, 2.0f);
        ptile->UpdateChildren(0);
        if ((float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth() != 0.75f)
        {
            NiAVObject* pModel = pme->pBackdrop->GetModel();
            NiPoint3 pos = pModel->GetTranslate();
            pos.x = pos.x - 214.0f;
            pos.z = pos.z + 160.0f;
            pModel->SetTranslate(pos);
            pModel->SetScale(1.3333333730697632f);
            pModel->Update(0.0f, false);
        }
        pSaveLoadGame->BuildSaveGameList();
        BSSimpleList<SaveGameFile*>* pSaves = pSaveLoadGame->GetSaveGameList();
        if (pSaves && pSaves->m_item)
        {
            pme->pContinueButton->Set(Tile::eVisible, 2.0f);
            InterfaceManager::Instance(false, true);
            pme->pContinueButton->Set(0xFF0, NextLastXDefault(1));
            pme->pNewButton->Set(Tile::eXDefault, 1.0f);
        }
        else
        {
            pme->pContinueButton->Set(Tile::eVisible, 1.0f);
            InterfaceManager::Instance(false, true);
            UInt32& stringSize = InterfaceManager::Instance(false, true)->iLastXDefault;
            ++stringSize;
            pme->pNewButton->Set(Tile::eXDefault, (float)stringSize);
        }
#ifndef XENON
        if (pversion)
        {
            float fscale = pversion->GetFloat(Tile::eZoom) / 100.0f;
            pversion->GetModel()->SetScale(fscale);
            pversion->Set(Tile::eX, pversion->GetFloat(Tile::eX) * (1.0f / fscale));
            pversion->Set(Tile::eY, pversion->GetFloat(Tile::eY) * (1.0f / fscale));
        }
#endif
        ptile->UpdateChildren(0);
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return ptile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetLoadingFromMainMenu(bool aLoadingFromMainMenu)
{
    bLoadingFromMainMenu = aLoadingFromMainMenu;
}

#ifdef XENON
// Name src: inferred.
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF159B PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
extern bool g_bInitialLoadPending;
// Seconds idled at the start prompt. Name src: inferred.
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF159C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static float fStartPromptTime;
// Name src: exe string.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A74E1C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SettingT<INISettingCollection> fDemoTimer("fDemoTimer:General", 60.0f);
extern SettingT<GameSettingCollection> sOk;
extern SettingT<GameSettingCollection> sNoProfileSelected;
extern SettingT<GameSettingCollection> sNoDeviceSelected;
extern SettingT<GameSettingCollection> sRestartToUseProfileContent;
extern SettingT<GameSettingCollection> sYesRestart;
extern SettingT<GameSettingCollection> sNoRestart;

// Restarts the title when the player agrees to reload for the profile's downloaded content.
// Name unknown.
// FUNCTION PC1.2.1 - XB1.2.1 0x82329718 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MainMenu::Unk_82329718()
{
    if (Interface::GetMessageMenuResult() != 1)
        XNotifyListener::Restart();
}

// Refreshes the main menu's continue button after the storage device changes.
// Name unknown.
// FUNCTION PC1.2.1 - XB1.2.1 0x8232AF08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MainMenu::RefreshContinueButton()
{
    Tile* pTile = Tile::GetMenuByClass(Interface::eMainMenu);
    if (!pTile)
        return;
    MainMenu* pme = (MainMenu*)pTile->GetMenu();
    if (!pme || !g_bInitialLoadPending)
        return;
    pSaveLoadGame->BuildSaveGameList();
    if (pSaveLoadGame->GetSaveGameList() && pSaveLoadGame->GetSaveGameList()->GetItem())
    {
        pme->pContinueButton->Set(Tile::eVisible, 2.0f);
        InterfaceManager::Instance(false, true);
        UInt32& riID = InterfaceManager::Instance(false, true)->iLastXDefault;
        ++riID;
        pme->pContinueButton->Set(Tile::eXDefault, riID);
        pme->pNewButton->Set(Tile::eXDefault, 1.0f);
    }
    else
    {
        pme->pContinueButton->Set(Tile::eVisible, 1.0f);
        InterfaceManager::Instance(false, true);
        UInt32& riID = InterfaceManager::Instance(false, true)->iLastXDefault;
        ++riID;
        pme->pNewButton->Set(Tile::eXDefault, riID);
    }
}

extern SettingT<GameSettingCollection> sCorruptContentMessage;

// Storage-device callback: loads the downloaded content once a device is chosen. Name unknown.
// FUNCTION PC1.2.1 - XB1.2.1 0x8232A2E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MainMenu::Unk_8232A2E8()
{
    // GLOBAL PC1.2.1 - XB1.2.1 0x82AF399C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    // Name src: inferred.
    static bool bDone;
    if (bDone)
        return;
    pXFileCache->PauseAndWait();
    XGamerProfile::Instance()->Unk_82123150(true);
    if (pDataHandler->Unk_8216F2C0())
    {
        TLS_BYTE(0x185) = 0;
        pDataHandler->CompileFiles(true, false);
        pDataHandler->FixAllScriptIDs();
        pDataHandler->SetMasterFileLargeBuffer(-1);
        TLS_BYTE(0x185) = 1;
        g_processManager.InitPackageLocations();
        pDataHandler->UpdateAutoCalcNPCs();
    }
    for (BSSimpleList<FileData*>* pNode = &XGamerProfile::Instance()->m_DownloadedContent; pNode; pNode = pNode->m_pkNext)
    {
        FileData* pFile = pNode->m_item;
        if (!pFile)
            continue;
        char acName[0x104];
        strncpy(acName, pFile->pFilename, 0x103);
        acName[0x103] = 0;
        _strlwr(acName);
        if (!strstr(acName, ".xma"))
            continue;
        if (strstr(acName, "explore"))
            appMain->GetAudioManager()->Unk_8246CEF0(0, pFile->pFilename);
        else if (strstr(acName, "public"))
            appMain->GetAudioManager()->Unk_8246CEF0(1, pFile->pFilename);
        else if (strstr(acName, "dungeon"))
            appMain->GetAudioManager()->Unk_8246CEF0(2, pFile->pFilename);
        else if (strstr(acName, "battle"))
            appMain->GetAudioManager()->Unk_8246CEF0(4, pFile->pFilename);
    }
    ArchiveManager::CleanupArchiveStringsAfterStartup();
    SetDeviceThreadMode(1);
    Tile* pMessage = (Tile*)Tile::GetMenuByClass(Interface::eMessageMenu);
    if (pMessage)
        delete pMessage;
    if (pXFileCache->eState == XFileCache::ePaused)
        pXFileCache->eState = XFileCache::eRunning;
    if (XGamerProfile::Instance()->m_iNumCorruptContent)
        Interface::CreateMessageMenu(sCorruptContentMessage.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
    pDataHandler->LoadUpdatePlugin();
    bDone = true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8232A520 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MainMenu::DoIdle()
{
    if (!g_bInitialLoadPending)
    {
        SInt32 iPad;
        if (XInputManager::SomeonePressedStart(&iPad))
        {
            Controls* pControls = appMain->GetControls();
            g_bInitialLoadPending = true;
            pControls->SetCurrentController(iPad);
            XGamerProfile::Instance()->uiActivePlayer = iPad;
            pMenu->Set(Tile::eUser1, 2.0f);
            pMenu->Set(Tile::eUser2, 1.0f);
            pSaveLoadGame->BuildSaveGameList();
            if (pSaveLoadGame->GetSaveGameList() && pSaveLoadGame->GetSaveGameList()->GetItem())
            {
                pContinueButton->Set(Tile::eVisible, 2.0f);
                InterfaceManager::Instance(false, true);
                UInt32& riID = InterfaceManager::Instance(false, true)->iLastXDefault;
                ++riID;
                pContinueButton->Set(Tile::eXDefault, riID);
                pNewButton->Set(Tile::eXDefault, 1.0f);
            }
            else
            {
                pContinueButton->Set(Tile::eVisible, 1.0f);
                InterfaceManager::Instance(false, true);
                UInt32& riID = InterfaceManager::Instance(false, true)->iLastXDefault;
                ++riID;
                pNewButton->Set(Tile::eXDefault, riID);
            }
            if (!XGamerProfile::Instance()->IsActivePlayerSignedIn() || XNotifyListener::Instance()->uiDeviceID == -1)
                XNotifyListener::Instance()->QueueStorageRequest(0, Unk_8232A2E8, (void*)Unk_8232A2E8);
        }
        else
        {
            fStartPromptTime += appTimer.GetSeconds();
            if (fStartPromptTime >= fDemoTimer.uValue.f)
            {
                fStartPromptTime = 0.0f;
                XNotifyListener::Instance()->bShowTrailer = true;
            }
        }
    }
    else if (!bWarnedAboutSaving)
    {
        if (!Tile::GetMenuByClass(Interface::eMessageMenu))
        {
            if (!XGamerProfile::Instance()->IsActivePlayerSignedIn())
                Interface::CreateMessageMenu(sNoProfileSelected.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            else if (XNotifyListener::Instance()->uiDeviceID == -1)
                Interface::CreateMessageMenu(sNoDeviceSelected.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            bWarnedAboutSaving = true;
        }
    }
    else
    {
        XNotifyListener* pListener = XNotifyListener::Instance();
        bool bRestart = pListener->bAskProfileRestart;
        pListener->bAskProfileRestart = false;
        if (bRestart && !Tile::GetMenuByClass(Interface::eMessageMenu))
            Interface::CreateMessageMenu(sRestartToUseProfileContent.uValue.str, Unk_82329718, 1, sYesRestart.uValue.str, sNoRestart.uValue.str, (const char*)0);
    }
    if (appMain->GetAudioManager())
        appMain->GetAudioManager()->UpdateAudio(true, false);
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
        RefreshContinueButton();
}
#endif
