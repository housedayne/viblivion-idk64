// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SleepWaitMenu.cpp).
#include "OblivionVersion.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/BSString.h"
#include "TESShared/ModelLoader.h"
#ifdef VIBLIVION
#include "TESShared/Settings/XINISetting.h"
#endif
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x005D6D00 XB1.2.1 0x8235A030 PC1.2 0x005D6AD0 PC1.1 0x005C7600 PC1.0 0x005C7790 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D6870 XB1.2.1 ? PC1.2 0x005D6640 PC1.1 0x005C7160 PC1.0 0x005C72F0 XB1.0 ?.
SleepWaitMenu::SleepWaitMenu()
{
    pRestButton = 0;
    pCancelButton = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pGameInfo1 = 0;
    pGameInfo2 = 0;
    pScrollDisableRect = 0;
    pScrollHighlight = 0;
    bSleep = true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D68D0 XB1.2.1 0x8235A7A8 PC1.2 0x005D66A0 PC1.1 0x005C7250 PC1.0 0x005C73E0 XB1.0 ?.
void SleepWaitMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 3)
        pScrollBar = apTile;
    else if (aiID == 4)
        pScrollMarker = apTile;
    else if (aiID == 5)
        pRestButton = apTile;
    else if (aiID == 6)
        pCancelButton = apTile;
    else if (aiID == 8)
        pGameInfo1 = apTile;
    else if (aiID == 9)
        pGameInfo2 = apTile;
    else if (aiID == 10)
        pScrollDisableRect = apTile;
    else if (aiID == 11)
        pScrollHighlight = apTile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6C90 XB1.2.1 0x8235B098 PC1.2 0x005D6A60 PC1.1 0x005C74D0 PC1.0 0x005C7660 XB1.0 ?.
void SleepWaitMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 6)
        pCancelButton->Set(Tile::eAlpha, 0.0f);
    else if (aiID == 5)
        pRestButton->Set(Tile::eAlpha, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6CD0 XB1.2.1 0x8235B0F0 PC1.2 0x005D6AA0 PC1.1 0x005C7520 PC1.0 0x005C76B0 XB1.0 ?.
void SleepWaitMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 6)
        pCancelButton->Set(Tile::eAlpha, 255.0f);
    else if (aiID == 5)
        pRestButton->Set(Tile::eAlpha, 255.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TrainingMenu::DoClickTrainButton()
{
    DoClick(6, 0);
}

// GLOBAL PC1.2.1 0x00B3B728 XB1.2.1 0x82AF15AB PC1.2 0x00B3B728 PC1.1 0x00AFCF5C PC1.0 0x00AE395C XB1.0 ?. Name src: OR PDB
static bool bSleeping;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6BC0 XB1.2.1 0x8235AF30 PC1.2 0x005D6990 PC1.1 0x005C7410 PC1.0 0x005C75A0 XB1.0 ?.
void SleepWaitMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 4 && !bSleeping)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        int v = pim->GetCursorX();
        float imarker = ((float)v - pScrollBar->GetRealX()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollMarker->Set(Tile::eUser9, (float)(int)imarker);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Whether to autosave before sleeping or waiting.
// GLOBAL PC1.2.1 0x00B13218 XB1.2.1 ? PC1.2 0x00B13218 PC1.1 0x00AFAA08 PC1.0 0x00AE14B8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnRest;
// GLOBAL PC1.2.1 0x00B13220 XB1.2.1 ? PC1.2 0x00B13220 PC1.1 0x00AFA9CC PC1.0 0x00AE147C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnWait;
// GLOBAL PC1.2.1 0x00B3B730 XB1.2.1 ? PC1.2 0x00B3B730 PC1.1 0x00AD51A8 PC1.0 0x00ABFBB8 XB1.0 ?. Name src: OR PDB
UInt32 iSleepAmount;
// GLOBAL PC1.2.1 0x00B14778 XB1.2.1 ? PC1.2 0x00B14778 PC1.1 0x00AFA8A0 PC1.0 0x00AE1350 XB1.0 ?. Name src: OR PDB
UInt32 iPlayersLastValue = 1;
// GLOBAL PC1.2.1 0x00B3B724 XB1.2.1 ? PC1.2 0x00B3B724 PC1.1 0x00AFCF58 PC1.0 0x00AE3958 XB1.0 ?. Name src: OR PDB
float fBarTimer;
// GLOBAL PC1.2.1 0x00B3B72B XB1.2.1 ? PC1.2 0x00B3B72B PC1.1 0x00AFCF5F PC1.0 0x00AE395F XB1.0 ?. Name src: OR PDB
bool bcancel;

#ifdef VIBLIVION
SettingT<INISettingCollection> bFasterSleepWait("bFasterSleepWait:Menus", true);
SettingT<INISettingCollection> fSleepWaitHourSeconds("fSleepWaitHourSeconds:Menus", 0.1f);

// How long an hour takes in the menu. An hour still gets a frame of its own, so everything it brings happens.
static float HourSeconds()
{
    if (!bFasterSleepWait.uValue.b)
        return 1.0f;
    return fSleepWaitHourSeconds.uValue.f > 0.0f ? min(fSleepWaitHourSeconds.uValue.f, 10.0f) : 0.0f;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6A80 XB1.2.1 0x8235A828 PC1.2 0x005D6850 PC1.1 0x005C72D0 PC1.0 0x005C7460 XB1.0 ?.
void SleepWaitMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 5)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        pRestButton->Set(Tile::eVisible, 1.0f);
        if ((bSleep && bSaveOnRest.uValue.b) || (!bSleep && bSaveOnWait.uValue.b))
            pSaveLoadGame->Autosave();
        SInt32 hours = (SInt32)pScrollBar->GetFloat(Tile::eUser7);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        iSleepAmount = hours;
#endif
        pPlayer->SetSleeping(hours, bSleep);
        iPlayersLastValue = hours;
        pFaderManager->CreateFader(FADER_BLACK_UNDER_MENUS, 1.0f);
        bSleeping = true;
#ifdef VIBLIVION
        fBarTimer = HourSeconds();
#else
        fBarTimer = 1.0f;
#endif
        pScrollDisableRect->Set(Tile::eTarget, 2.0f);
        if (!pPlayer->GetInChargen())
            g_processManager.StopAllActorsInDialog();
    }
    else if (aiID == 6)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        apTarget->Set(Tile::eVisible, 1.0f);
        if (pPlayer->IsSleepingorResting())
        {
            pPlayer->SetSleeping(0, false);
            Close();
        }
        else
        {
            bcancel = true;
            Close();
        }
    }
}

// GLOBAL PC1.2.1 0x00B3B72A XB1.2.1 ? PC1.2 0x00B3B72A PC1.1 0x00AFCF5E PC1.0 0x00AE395E XB1.0 ?. Name src: inferred
bool g_bShowLoadingAfterWait;
// GLOBAL PC1.2.1 0x00B3B72C XB1.2.1 ? PC1.2 0x00B3B72C PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
bool bUpdate3d;

// FUNCTION PC1.2.1 0x005D6960 XB1.2.1 0x8235A090 PC1.2 0x005D6730 PC1.1 0x005C7570 PC1.0 0x005C7700 XB1.0 ?.
SleepWaitMenu::~SleepWaitMenu()
{
    if (!pSaveLoadGame->GetLoading())
    {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (bUpdate3d)
#endif
            g_processManager.Update3DAfterResting();
        if (pModelLoader->GetQueuedReferenceCount())
            g_bShowLoadingAfterWait = true;
    }
    pFaderManager->RemoveFader(FADER_BLACK_UNDER_MENUS, false);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    bcancel = false;
    bUpdate3d = false;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D6A10 XB1.2.1 0x8235A6C8 PC1.2 0x005D67E0 PC1.1 0x005C71A0 PC1.0 0x005C7330 XB1.0 ?.
void SleepWaitMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eSleepWaitMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            InterfaceManager::Instance(false, true)->RefreshActivateREFR();
            appMain->GetAudioManager()->KillAllOfType(0x100);
            InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        bcancel = false;
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D68A0 XB1.2.1 ? PC1.2 0x005D6670 PC1.1 0x005C7220 PC1.0 0x005C73B0 XB1.0 ?.
bool SleepWaitMenu::IsWellFormedMenu()
{
    if (pScrollBar && pScrollMarker && pRestButton && pCancelButton && pGameInfo1 && pGameInfo2)
        return true;
    return false;
}

// GLOBAL PC1.2.1 0x00B3B729 XB1.2.1 ? PC1.2 0x00B3B729 PC1.1 0x00AFCF5D PC1.0 0x00AE395D XB1.0 ?. Name src: OR PDB
bool bactionReleased;
// GLOBAL PC1.2.1 0x00B14E88 XB1.2.1 ? PC1.2 0x00B14E88 PC1.1 0x00A41470 PC1.0 0x00A307C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bInstantLevelUp;
#include "TESShared/BSTimer.h"

// GLOBAL PC1.2.1 0x00B38AC8 XB1.2.1 ? PC1.2 0x00B38AC8 PC1.1 0x00AF7830 PC1.0 0x00ADEB58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sWait;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D6D20 XB1.2.1 0x8235A178 PC1.2 0x005D6AF0 PC1.1 0x005C7620 PC1.0 0x005C77B0 XB1.0 ?.
bool SleepWaitMenu::Create(bool absleep)
{
    bSleeping = false;
    if (((Tile*)Tile::GetMenuByClass(Interface::eSleepWaitMenu))->GetMenu())
        return false;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\sleep_wait_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return false;
    if (pmenu->GetClass() == 0x3F4)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        SleepWaitMenu* pme = dynamic_cast<SleepWaitMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Sleep Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        Tile* pMarker = pme->pScrollMarker;
        pMarker->Set(Tile::eUser9, -1000000000.0f);
        Tile* pMarker2 = pme->pScrollMarker;
        pMarker2->Set(Tile::eUser9, 0.0f);
        Tile* pBar = pme->pScrollBar;
        pBar->Set(Tile::eUser5, (float)(SInt32)iPlayersLastValue);
        Tile* pBar2 = pme->pScrollBar;
        pBar2->Set(Tile::eUser5, 0.0f);
        Tile* pBar3 = pme->pScrollBar;
        pBar3->Set(Tile::eUser1, 1.0f);
        Tile* pBar4 = pme->pScrollBar;
        pBar4->Set(Tile::eUser2, 24.0f);
        Tile* pBar5 = pme->pScrollBar;
        pBar5->Set(Tile::eUser4, 6.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
        iSleepAmount = pPlayer->GetSleepingHours();
        bUpdate3d = false;
#endif
        if (!absleep)
        {
            pme->pRestButton->Set(Tile::eUser0, sWait.uValue.str);
            pme->bSleep = false;
            ptile->Set(Tile::eUser0, 1.0f);
        }
        else
            ptile->Set(Tile::eUser0, 2.0f);
        BSStringT<char> gameInfo;
        float fHour = appCalendar.GetHour();
        char cHour = (SInt8)fHour;
        SInt8 cMin = (SInt8)((fHour - cHour) * 60.0f);
        SInt8 chour2 = (SInt8)(cHour < 1.0f ? 12.0f : (cHour > 12.0f ? cHour - 12.0f : cHour));
        gameInfo.SPrintF("%s %d:%02d %s", appCalendar.GetDayOfWeekString(), chour2, cMin, cHour >= 12.0f ? "pm" : "am");
        pme->pGameInfo1->Set(Tile::eString, gameInfo.m_data);
        gameInfo.Set(appCalendar.GetDateString().String(), 0);
        pme->pGameInfo2->Set(Tile::eString, gameInfo.m_data);
        bactionReleased = false;
        InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        pmenu->PrepForVisibility(0);
        return true;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return false;
}

// Per-frame update of the sleep/wait menu: cancels on the menu key and
// advances the clock an hour each second.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D7090 XB1.2.1 0x8235AA48 PC1.2 0x005D6E60 PC1.1 0x005C7980 PC1.0 0x005C7B10 XB1.0 ?.
bool SleepWaitMenu::UpdateSleeping()
{
    Controls* pcontrols = appMain->GetControls();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (iSleepAmount != pPlayer->GetSleepingHours())
        bUpdate3d = true;
#endif
    if (!pcontrols->GetUserAction((USERACTIONS)UACTN_RESTMENU, (TOGGLE_FLAGS)TF_PRESSED) && !pcontrols->GetUserAction(UACTN_RESTMENU, TF_NORMAL))
        bactionReleased = true;
    else if (bactionReleased && pcontrols->GetUserAction(UACTN_RESTMENU, TF_PRESSED))
    {
        if (pPlayer->IsSleepingorResting())
        {
            pPlayer->SetSleeping(0, false);
        }
        else
            bcancel = true;
        Close();
    }
    if (!bSleeping)
        return false;
    Tile* menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eSleepWaitMenu);
    if (!menu_tile)
        return false;
    fBarTimer -= appTimer.GetSeconds();
    if (fBarTimer > 0.0f)
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    fBarTimer += 1.0f;
#else
#ifdef VIBLIVION
    fBarTimer = max(fBarTimer + HourSeconds(), 0.0f);  // slow frames owe no hours
#else
    fBarTimer += 1.0;
#endif
#endif
    if (!pPlayer->IsSleepingorResting())
    {
        Close();
        return false;
    }
    Menu* pmenu = menu_tile->GetMenu();
    if (!pmenu)
        return false;
    SleepWaitMenu* pme = dynamic_cast<SleepWaitMenu*>(pmenu);
    if (!pme)
        return false;
    if (pme->bSleep && pPlayer->bReadyToLevelUp && !bcancel && !bInstantLevelUp.uValue.b)
        Interface::bNeedLevelUpMenu = true;
    tes->RunScripts();
    pPlayer->PlayerSleep();
    Tile* pBar1 = pme->pScrollBar;
    pBar1->Set(Tile::eUser5, -99999.0f);
    SInt32 waitHours = (SInt32)pPlayer->GetSleepingHours();
    Tile* pBar2 = pme->pScrollBar;
    pBar2->Set(Tile::eUser5, (float)waitHours);
    Tile* pBar3 = pme->pScrollBar;
    pBar3->Set(Tile::eUser5, 0.0f);
    Tile* pHighlight = pme->pScrollHighlight;
    pHighlight->Set(Tile::eVisible, 1.0f);
    BSStringT<char> gameInfo;
    float fHour = appCalendar.GetHour();
    char cHour = (char)fHour;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    char cMin = (char)((fHour - cHour) * 60.0f);
    char chour2 = cHour < 1.0f ? 12.0f : (cHour > 12.0f ? cHour - 12.0f : cHour);
    gameInfo.SPrintF("%s %d:%02d %s", appCalendar.GetDayOfWeekString(), chour2, cMin, cHour >= 12.0f ? "pm" : "am");
#else
    char cMin = (char)((fHour - cHour) * 60.0);
    char chour2 = cHour < 1.0f ? 12.0 : (cHour > 12.0 ? cHour - 12.0 : cHour);
    gameInfo.SPrintF("%s %d:%02d %s", appCalendar.GetDayOfWeekString(), chour2, cMin, cHour >= 12.0 ? "pm" : "am");
#endif
    pme->pGameInfo1->Set(Tile::eString, gameInfo.m_data);
    gameInfo.SetFromString(appCalendar.GetDateString());
    Tile* pInfo2 = pme->pGameInfo2;
    pInfo2->Set(Tile::eString, gameInfo.m_data);
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
UInt32 ModelLoader::GetQueuedReferenceCount()
{
    return pQueuedReferencesMap->GetCount();
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 ModelLoader::GetQueuedReferenceCount()
{
    return kQueuedFiles.GetSize() + kCloneTasks.GetSize();
}
#endif
