// File src: inferred.
#include "Oblivion/Interface/Menus/DownloadsMenu.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Types.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#include "TESShared/TESSaveLoadGame.h"
#include <stdlib.h>
#include <string.h>

extern SettingT<GameSettingCollection> sRestartToUseNewContent;
extern SettingT<GameSettingCollection> sYesRestart;
extern SettingT<GameSettingCollection> sNoRestart;
extern SettingT<GameSettingCollection> sFindingContentMessage;
extern SettingT<GameSettingCollection> sDownloadsAvailable;
extern SettingT<GameSettingCollection> sOldDownloadsAvailable;
extern SettingT<GameSettingCollection> sDownloadsNotAvail;

// GLOBAL PC1.2.1 - XB1.2.1 0x82A66B35 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool DownloadsMenu::bCheckForContent = true;
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF156E PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool DownloadsMenu::bNewContentInstalled;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82308558 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void DownloadsMenu::RestartCallback()
{
    bNewContentInstalled = false;
    if (Interface::GetMessageMenuResult() == 1)
    {
        Close();
        OptionsMenu::Show();
        return;
    }
    XNotifyListener::Restart();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x823085D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool DownloadsMenu::Create()
{
    Tile* old = (Tile*)Tile::GetMenuByClass(Interface::eDownloadsMenu);
    if (old)
        delete old;
    InterfaceManager* mgr = InterfaceManager::Instance(false, true);
    float depth = Tile::GetMaximumDepth();
    Tile* tile = mgr->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\downloads_menu.xml");
    Menu* base = tile->GetMenu();
    if (!base)
        return false;
    if (base->GetClass() == Interface::eDownloadsMenu)
    {
        base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
        DownloadsMenu* menu = dynamic_cast<DownloadsMenu*>(base);
        if (!menu->IsWellFormedMenu())
            return false;
        if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
            tile->Set(Tile::eDepth, depth);
        menu->apTiles[2]->Set(Tile::eUser5, -9999999.0f);
        menu->apTiles[2]->Set(Tile::eUser5, 0.0f);
        menu->bListingContent = false;
        menu->bCountsPending = false;
        menu->iContentIndex = -1;
        base->PrepForVisibility(0);
        return true;
    }
    if (base->GetMenuTile())
        delete base;
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82308858 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void DownloadsMenu::Close()
{
    Tile* pTile = Tile::GetMenuByClass(Interface::eDownloadsMenu);
    if (!pTile)
        return;
    DownloadsMenu* pMenu = dynamic_cast<DownloadsMenu*>(pTile->GetMenu());
    if (!pMenu)
        return;
    if (pMenu->bListingContent)
    {
        Tile* pMessage = Tile::GetMenuByClass(Interface::eMessageMenu);
        if (pMessage)
            delete pMessage;
        delete g_kContentCreateError.pContentList;
        g_kContentCreateError.pContentList = 0;
        if (pXFileCache->eState == XFileCache::ePaused)
            pXFileCache->eState = XFileCache::eRunning;
    }
    pTile->Set(0x1772, 2.0f);
    pMenu->StartFadeOut();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822E7A80 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void DownloadsMenu::AttachTileByID(int aiID, Tile* apTile)
{
    if ((UInt32)(aiID - 1) <= 4)
        apTiles[aiID - 1] = apTile;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82308D10 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void DownloadsMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (bListingContent)
        return;
    switch (aiID)
    {
    case 1:
        if (bNewContentInstalled)
            Interface::CreateMessageMenu(sRestartToUseNewContent.uValue.str, RestartCallback, 1, sNoRestart.uValue.str, sYesRestart.uValue.str, (const char*)0);
        else
        {
            Close();
            OptionsMenu::Show();
        }
        break;
    case 2:
        if (!bCheckForContent)
            XShowMarketplaceUI(XGamerProfile::Instance()->uiActivePlayer, XSHOWMARKETPLACEUI_ENTRYPOINT_CONTENTLIST, 0, (DWORD)-1);
        break;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82308968 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void DownloadsMenu::DoIdle()
{
    if (bCheckForContent)
    {
        bCountsPending = true;
        XGamerProfile* pProfile = XGamerProfile::Instance();
        if (!pProfile->bWritePending)
        {
            memset(&pProfile->kOverlapped, 0, sizeof(XOVERLAPPED));
            pProfile->kContentCounts.dwNewOffers = 0;
            pProfile->kContentCounts.dwTotalOffers = 0;
            if (XContentGetMarketplaceCounts(pProfile->uiActivePlayer, (DWORD)-1, sizeof(XOFFERING_CONTENTAVAILABLE_RESULT), &pProfile->kContentCounts, &pProfile->kOverlapped) == ERROR_IO_PENDING)
            {
                pProfile->bWritePending = true;
                pProfile->uiAchievementCount = 0;
            }
        }
        pXFileCache->PauseAndWait();
        delete g_kContentCreateError.pContentList;
        g_kContentCreateError.pContentList = 0;
        TESSaveLoadGame::Unk_8218D298(4, 0);
        apTiles[4]->DeleteChildren();
        ContentList* pList = g_kContentCreateError.pContentList;
        if (pList && (SInt32)pList->uiCount > 0)
        {
            Interface::CreateMessageMenu(sFindingContentMessage.uValue.str, 0, 0, 0, (const char*)0);
            uiListStartTime = GetTickCount();
            bListingContent = true;
            iContentIndex = 0;
        }
        else
        {
            delete pList;
            g_kContentCreateError.pContentList = 0;
            if (pXFileCache->eState == XFileCache::ePaused)
                pXFileCache->eState = XFileCache::eRunning;
            bListingContent = false;
            iContentIndex = -1;
        }
        bCheckForContent = false;
    }
    if (bCountsPending)
    {
        XGamerProfile* pProfile = XGamerProfile::Instance();
        if (pProfile->bWritePending && pProfile->kOverlapped.InternalLow != ERROR_IO_PENDING)
            pProfile->bWritePending = false;
        if (!pProfile->bWritePending)
        {
            if (XGamerProfile::Instance()->kContentCounts.dwNewOffers)
            {
                apTiles[1]->Set(0xFC9, 2.0f);
                apTiles[1]->Set(0xFDE, sDownloadsAvailable.uValue.str);
                InterfaceManager::Instance(false, false)->SetCurrentFocusTarget(apTiles[1], 0xFDD, 0);
            }
            else if (XGamerProfile::Instance()->kContentCounts.dwTotalOffers)
            {
                apTiles[1]->Set(0xFC9, 2.0f);
                apTiles[1]->Set(0xFDE, sOldDownloadsAvailable.uValue.str);
                InterfaceManager::Instance(false, false)->SetCurrentFocusTarget(apTiles[1], 0xFDD, 0);
            }
            else
            {
                apTiles[1]->Set(0xFC9, 1.0f);
                apTiles[1]->Set(0xFDE, sDownloadsNotAvail.uValue.str);
            }
            apTiles[1]->Set(0xFA1, 2.0f);
            bCountsPending = false;
        }
    }
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bClose = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bClose)
    {
        Close();
        OptionsMenu::Show();
        return;
    }
    if (GetTickCount() >= uiListStartTime + 1000 && bListingContent && AddNextContent())
    {
        Tile* pMessage = Tile::GetMenuByClass(Interface::eMessageMenu);
        if (pMessage)
            delete pMessage;
        delete g_kContentCreateError.pContentList;
        g_kContentCreateError.pContentList = 0;
        if (pXFileCache->eState == XFileCache::ePaused)
            pXFileCache->eState = XFileCache::eRunning;
        bListingContent = false;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82308DE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool DownloadsMenu::AddNextContent()
{
    XCONTENT_DATA* pContent = &g_kContentCreateError.pContentList->pContent[iContentIndex];
    BSStringT<char> kRoot;
    kRoot.Set("temp", 0);
    bool bFailed;
    if (XContentCreate(XGamerProfile::ms_pInstance->uiActivePlayer, kRoot.m_data, pContent, XCONTENTFLAG_OPENEXISTING, 0, 0, 0) == ERROR_SUCCESS)
    {
        XContentClose(kRoot.m_data, 0);
        kRoot.Set(0, 0);
        bFailed = false;
    }
    else
    {
        kRoot.Set(0, 0);
        bFailed = true;
    }
    if (!bFailed)
    {
        float fValue = GetMenuTile()->GetFloat(0xFAE);
        char acName[0x80];
        wcstombs(acName, g_kContentCreateError.pContentList->pContent[iContentIndex].szDisplayName, 0x80);
        bool bDuplicate = false;
        for (SInt32 i = 0; i < iContentIndex; i++)
        {
            char acOther[0x80];
            wcstombs(acOther, g_kContentCreateError.pContentList->pContent[i].szDisplayName, 0x80);
            if (!strcmp(acOther, acName))
            {
                bDuplicate = true;
                break;
            }
        }
        if (!bDuplicate)
        {
            Tile* pItem = RenderTemplate(apTiles[4], "downloads_template", 0);
            if (pItem)
            {
                pItem->Set(0xFAE, (float)iContentIndex);
                pItem->Set(0xFAF, acName);
                pItem->Set(0xFCA, fValue);
            }
        }
    }
    ++iContentIndex;
    return iContentIndex >= (SInt32)(g_kContentCreateError.pContentList ? g_kContentCreateError.pContentList->uiCount : 0);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x822E7AA0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 DownloadsMenu::GetClass()
{
    return Interface::eDownloadsMenu;
}
#endif
