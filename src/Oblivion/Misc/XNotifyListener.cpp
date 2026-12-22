// File src: inferred.
#include "Oblivion/Misc/XNotifyListener.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/XFileCache.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/DownloadsMenu.h"
#include "Oblivion/Audio/TESGameSoundHandle.h"
#include "TESShared/Settings/Setting.h"

#ifdef XENON
XNotifyListener* pXNotifyListener;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F5078 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XNotifyListener::XNotifyListener()
{
    XOnlineStartup();
    XNotifyPositionUI(XNOTIFYUI_POS_TOPCENTER);
    pSuccessCallback = 0;
    pCallbackArg = 0;
    bUIIsUp = false;
    bControllerDisconnected = false;
    bWaitingForResult = false;
    bShowTrailer = false;
    uiDeviceID = 0xFFFFFFFF;
    hNotificationListener = XNotifyCreateListener(0x2F);
    bNeedtoClearNextSaveNumber = false;
    bNeedToLoadSettings = false;
    bHandleSuccess = false;
    bSaveDeviceChanged = false;
    iRestart = -1;
    bShowDeviceRemoved = false;
    bAskProfileRestart = false;
    bForceReload = false;
    bDuringLoad = false;
    iPauseDelay = -1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F5118 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XNotifyListener* XNotifyListener::Instance()
{
    if (!pXNotifyListener)
        pXNotifyListener = new XNotifyListener;
    return pXNotifyListener;
}
#endif

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F5B28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XNotifyListener::QueueStorageRequest(UInt32 auiParam, void (*apCallback)(), void* apArg)
{
    pSuccessCallback = apCallback;
    pCallbackArg = apArg;
    uiFileSize = auiParam;
    kEventStack.Push(2);
    if (!XGamerProfile::Instance()->IsActivePlayerSignedIn())
        kEventStack.Push(1);
}

// Demo builds play this trailer from the main menu.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A74E24 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> sMainMenuDemoTrailer("sMainMenuDemoTrailer:General", "obatr.bik");
extern SettingT<GameSettingCollection> sOk;
extern SettingT<GameSettingCollection> sDeviceRemoved;
extern SettingT<GameSettingCollection> sRestartBecauseContentRemoved;
extern PlayerCharacter* pPlayer;

extern bool g_bDownloadedContentEnumerated;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F51C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool XNotifyListener::ReadNotifications()
{
    bool bResult = false;
    DWORD dwID;
    ULONG_PTR ulParam;
    while (XNotifyGetNext(hNotificationListener, 0, &dwID, &ulParam))
    {
        switch (dwID)
        {
        case XN_SYS_STORAGEDEVICESCHANGED:
        {
            if (uiDeviceID != 0xFFFFFFFF && XContentGetDeviceState(uiDeviceID, 0) != ERROR_SUCCESS)
                bShowDeviceRemoved = true;
            bool bContentPresent = true;
            for (BSSimpleList<FileData*>* pNode = &XGamerProfile::Instance()->m_DownloadedContent; pNode; pNode = pNode->m_pkNext)
            {
                FileData* pData = pNode->m_item;
                if (!pData)
                    break;
                if (!(pData->iFlags & 2) && XContentGetDeviceState(pData->pContentData->DeviceID, 0) != ERROR_SUCCESS)
                {
                    bContentPresent = false;
                    break;
                }
            }
            if (!bContentPresent)
            {
                bShowDeviceRemoved = false;
                bForceReload = true;
            }
            uiDeviceID = 0xFFFFFFFF;
            bSaveDeviceChanged = true;
            break;
        }
        case XN_SYS_SIGNINCHANGED:
        {
            bool bWasSignedIn = XGamerProfile::Instance()->m_bSignedIn[XGamerProfile::Instance()->uiActivePlayer];
            XGamerProfile* pProfile = XGamerProfile::Instance();
            for (UInt32 i = 0; i < 4; i++)
                pProfile->m_bSignedIn[i] = XUserGetSigninState(i) != eXUserSigninState_NotSignedIn;
            bool bSignedIn = XGamerProfile::Instance()->m_bSignedIn[XGamerProfile::Instance()->uiActivePlayer];
            bSaveDeviceChanged = true;
            if (bSignedIn)
            {
                bNeedToLoadSettings = true;
                bNeedtoClearNextSaveNumber = true;
            }
            if (bWasSignedIn)
            {
                if (!bSignedIn && !Tile::GetMenuByClass(Interface::eMainMenu) && appMain->bOnIdle)
                    iRestart = 10;
            }
            else if (bSignedIn && iRestart == -1 && g_bDownloadedContentEnumerated)
            {
                TESSaveLoadGame::Unk_8218D298(4, 0);
                bool bHasContent = TESSaveLoadGame::GetContentCount() > 0;
                delete g_kContentCreateError.pContentList;
                g_kContentCreateError.pContentList = 0;
                if (bHasContent)
                    bAskProfileRestart = true;
            }
            if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
                MainMenu::RefreshContinueButton();
            break;
        }
        case XN_SYS_UI:
        {
            bUIIsUp = ulParam == 1;
            if (bUIIsUp)
            {
                if (!Interface::GetLoadingMenuVisible())
                    SetDeviceThreadMode(0);
                else
                    bDuringLoad = true;
            }
            else
            {
                if (!Interface::GetLoadingMenuVisible() && !bDuringLoad)
                    SetDeviceThreadMode(1);
                bDuringLoad = false;
            }
            bResult = ulParam == 0;
            Tile* pTile = Tile::GetMenuByClass(Interface::eLockPickMenu);
            if (pTile)
            {
                LockPickMenu* pMenu = (LockPickMenu*)pTile->GetMenu();
                if (pMenu)
                {
                    for (SInt32 i = 0; i < 5; i++)
                    {
                        TESGameSoundHandle* pSound = pMenu->Lock.Tumblers[i].psoundHand;
                        if (pSound && pSound->IsPlaying())
                            pMenu->Lock.Tumblers[i].psoundHand->Pause();
                    }
                }
            }
            break;
        }
        case XN_SYS_PROFILESETTINGCHANGED:
            bNeedToLoadSettings = true;
            break;
        case XN_SYS_INPUTDEVICESCHANGED:
        {
            XINPUT_STATE kState;
            if (XInputGetState(XGamerProfile::Instance()->uiActivePlayer, &kState) != ERROR_SUCCESS)
            {
                bResult = false;
                bControllerDisconnected = true;
            }
            else
            {
                bResult = true;
                bControllerDisconnected = false;
            }
            break;
        }
        case XN_LIVE_CONNECTIONCHANGED:
            XGamerProfile::Instance()->bLiveConnected = ulParam == XONLINE_S_LOGON_CONNECTION_ESTABLISHED;
            break;
        case XN_LIVE_CONTENT_INSTALLED:
            DownloadsMenu::bCheckForContent = true;
            DownloadsMenu::bNewContentInstalled = true;
            break;
        }
    }
    if (bWaitingForResult && kEventStack.Top() == 2 && kOverlapped.InternalLow != ERROR_IO_PENDING)
    {
        if (!bUIIsUp)
            bResult = true;
        bWaitingForResult = false;
    }
    return bResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F5610 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XNotifyListener::FinishRequest()
{
    bool bSuccess;
    switch (kEventStack.Top())
    {
    case 1:
        bSuccess = XGamerProfile::Instance()->m_bSignedIn[XGamerProfile::Instance()->uiActivePlayer];
        break;
    case 2:
        bSuccess = XGetOverlappedExtendedError(&kOverlapped) == ERROR_SUCCESS && uiDeviceID != 0xFFFFFFFF;
        break;
    default:
        bSuccess = true;
        break;
    }
    kEventStack.Pop();
    if (!bSuccess)
        CancelRequests();
    else if (!kEventStack.iCount)
        bHandleSuccess = true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F56F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XNotifyListener::StartRequest()
{
    if (bUIIsUp || bControllerDisconnected || bWaitingForResult || !kEventStack.iCount)
        return;
    switch (kEventStack.Top())
    {
    case 3:
        iPauseDelay = -1;
        XShowDirtyDiscErrorUI(0);
    case 2:
    {
        memset(&kOverlapped, 0, sizeof(kOverlapped));
        iPauseDelay = -1;
        ULARGE_INTEGER uliBytes;
        uliBytes.QuadPart = uiFileSize;
        if (XShowDeviceSelectorUI(XGamerProfile::Instance()->uiActivePlayer, XCONTENTTYPE_SAVEDGAME, 0, uliBytes, &uiDeviceID, &kOverlapped) == ERROR_IO_PENDING)
        {
            bWaitingForResult = true;
            return;
        }
        break;
    }
    case 1:
        iPauseDelay = -1;
        if (XShowSigninUI(1, 0) == ERROR_SUCCESS)
        {
            bUIIsUp = true;
            return;
        }
        break;
    default:
        return;
    }
    CancelRequests();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F5830 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XNotifyListener::Update()
{
    if (bHandleSuccess)
    {
        void (*pCallback)() = pSuccessCallback;
        pCallbackArg = 0;
        if (pCallback)
        {
            pSuccessCallback = 0;
            pCallback();
        }
        bHandleSuccess = false;
    }
    if (ReadNotifications())
        FinishRequest();
    StartRequest();
    if (Interface::GetLoadingMenuVisible())
        iPauseDelay = 10;
    else if (iPauseDelay != -1)
        iPauseDelay--;
    if (iRestart != -1 && !bUIIsUp && !bControllerDisconnected && !Interface::GetLoadingMenuVisible() && --iRestart == 0)
    {
        iRestart = -1;
        Restart();
    }
    if (bShowTrailer)
    {
        XFileCachePause kPause;
        if (appMain->GetAudioManager())
            appMain->GetAudioManager()->MediaClose();
        MoviePlayer::Play(sMainMenuDemoTrailer.uValue.str, true, false, false, false, false, false);
        MainMenu::Create();
        bShowTrailer = false;
    }
    if (bNeedToLoadSettings && pPlayer)
    {
        bNeedToLoadSettings = false;
        XGamerProfile::Instance()->ReadProfileSettings();
    }
    if (bNeedtoClearNextSaveNumber && pSaveLoadGame)
    {
        bNeedtoClearNextSaveNumber = false;
        pSaveLoadGame->m_iNextSaveNumber = 0;
    }
    if (bForceReload && !bUIIsUp && !bControllerDisconnected && !Tile::GetMenuByClass(Interface::eMessageMenu))
    {
        Interface::CreateMessageMenu(sRestartBecauseContentRemoved.uValue.str, Restart, 1, sOk.uValue.str, (const char*)0);
        bForceReload = false;
        MessageMenu::bAllowPauseMenu = false;
    }
    if (bShowDeviceRemoved && !bUIIsUp && !bControllerDisconnected && !Tile::GetMenuByClass(Interface::eMessageMenu)
        && !Interface::GetLoadingMenuVisible())
    {
        Interface::CreateMessageMenu(sDeviceRemoved.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
        bShowDeviceRemoved = false;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822F5BC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XNotifyListener::CancelRequests()
{
    void (*pFailure)() = (void (*)())pCallbackArg;
    pSuccessCallback = 0;
    if (pFailure)
    {
        pCallbackArg = 0;
        pFailure();
    }
    kEventStack.iCount = 0;
}
#endif
