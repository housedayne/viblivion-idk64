// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SaveMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#include "TESShared/TESFile.h"
#include "Oblivion/Misc/XGamerProfile.h"
#include "Oblivion/Misc/XNotifyListener.h"
#include "TESShared/FileIO/Archive.h"
#include "TESShared/TESDataHandler.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Interface/Interface.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Oblivion/Misc/MoviePlayer.h"
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D2C60 XB1.2.1 0x82354C08 PC1.2 0x005ADF40 PC1.1 0x0059FF50 PC1.0 0x005C39F0 XB1.0 ?.
void SaveMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 5:
        pSaveList = apTile;
        break;
    case 4:
        pScrollMarker = apTile;
        break;
    case 3:
        pScrollBar = apTile;
        break;
    case 1:
        pExitButton = apTile;
        break;
    case 2:
        pFocus = apTile;
        break;
    case 6:
        pSavePicture = apTile;
        break;
    case 7:
        pSaveText = apTile;
        break;
    case 9:
        pSaveListPane = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D2F90 XB1.2.1 0x823558A8 PC1.2 0x005D2D60 PC1.1 0x005C3830 PC1.0 0x005C3A80 XB1.0 ?.
void SaveMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetscroll = pSaveListPane;
    Tile* scrollBar = pScrollMarker;
    if (ptargetscroll)
    {
        SInt32 iold_y = (SInt32)ptargetscroll->GetFloat(Tile::eUser7);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        scrollBar->Set(Tile::eUser9, (float)-scroll);
        scrollBar->Set(Tile::eUser9, 0.0f);
        if (iold_y != ptargetscroll->GetFloat(Tile::eUser7))
        {
            Tile* ptargetmarker = (Tile*)apTarget;
            DoLeave(aiID, ptargetmarker);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
}

// GLOBAL PC1.2.1 0x00B38758 XB1.2.1 ? PC1.2 0x00B38758 PC1.1 0x00AF8634 PC1.0 0x00ADF8A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveOverSaveGame;
// GLOBAL PC1.2.1 0x00B38760 XB1.2.1 ? PC1.2 0x00B38760 PC1.1 0x00AF7E4C PC1.0 0x00ADEC40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDeleteSaveGame;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;

#ifdef XENON
// Set from the Xbox TESSaveLoadGame::Quicksave result and cleared by the save menu.
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF10D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
UInt32 g_uiRequiredSaveBytes;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF1164 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
XFileCache* pXFileCache;

// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FDA4 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FDAC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");
// Seconds a loading screen lets the cache copy essential files.
// GLOBAL PC1.2.1 - XB1.2.1 0x82A6FDBC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> iFileCacheLoadScreenEssentialTime("iFileCacheLoadScreenEssentialTime:General", 2);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82120A50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XFileCache::XFileCache(bool abMounted)
{
    uiEntryCount = 0;
    pEntries = 0;
    eState = eRunning;
    hThread = 0;
    pCurrentEntry = 0;
    uiCurrentWritten = 0;
    uiCurrentFileSize = 0;
    uiTotalWritten = 0;
    uiTotalBytes = 0;
    uiFreeBytes = 0;
    uiCachedBytes = 0;
    uiNeededBytes = 0;
    iPriority = -1;
    uiThreadTime = 1;
    iCurrentPriority = 0;
    iUseAltSource = 0;
    bSorted = false;
    bMounted = abMounted;
    bInPauseLoop = false;
    pOpenFiles = 0;
    HANDLE hTemp = CreateFile("D:\\temp", GENERIC_WRITE, 7, 0, OPEN_ALWAYS, 0x28000080, 0);
    bReadOnlyDisc = hTemp == INVALID_HANDLE_VALUE;
    if (!bReadOnlyDisc)
    {
        CloseHandle(hTemp);
        DeleteFile("D:\\temp");
    }
    if (!abMounted)
    {
        eState = eStopped;
        return;
    }
    uiEssentialCount = ParseCachedFileList(sEssentialFileCacheList.uValue.str, 0);
    uiUnessentialCount = ParseCachedFileList(sUnessentialFileCacheList.uValue.str, uiEssentialCount);
    for (UInt32 i = 0; uiEntryCount && i < uiEntryCount - 1; i++)
    {
        UInt32 uiMin = i;
        for (UInt32 j = i + 1; j < uiEntryCount; j++)
        {
            if (_stricmp(pEntries->m_pBase[j]->pName, pEntries->m_pBase[uiMin]->pName) < 0)
                uiMin = j;
        }
        if (i != uiMin)
        {
            XFileCacheEntry* pFirst = pEntries->m_pBase[i];
            XFileCacheEntry* pSecond = pEntries->m_pBase[uiMin];
            pEntries->SetAt(i, pSecond);
            pEntries->SetAt(uiMin, pFirst);
        }
    }
    bSorted = true;
    ULARGE_INTEGER kFree;
    ULARGE_INTEGER kTotal;
    GetDiskFreeSpaceEx("cache:\\", &kFree, &kTotal, 0);
    bool bAllCached = true;
    for (UInt32 i = 0; i < uiEntryCount; i++)
    {
        XFileCacheEntry* pEntry = pEntries->m_pBase[i];
        char acPath[MAX_PATH];
        WIN32_FIND_DATA kData;
        strcpy(acPath, "cache:\\");
        strcat(acPath, pEntry->pName + 3);
        HANDLE hFind = FindFirstFile(acPath, &kData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            FindClose(hFind);
            FILETIME kEntryLocal;
            FILETIME kCacheLocal;
            SYSTEMTIME kEntryTime;
            SYSTEMTIME kCacheTime;
            FileTimeToLocalFileTime(&pEntry->kTime, &kEntryLocal);
            FileTimeToLocalFileTime(&kData.ftCreationTime, &kCacheLocal);
            FileTimeToSystemTime(&kEntryLocal, &kEntryTime);
            FileTimeToSystemTime(&kCacheLocal, &kCacheTime);
            if (kEntryTime.wYear == kCacheTime.wYear && kEntryTime.wMonth == kCacheTime.wMonth
                && kEntryTime.wDay == kCacheTime.wDay && kEntryTime.wHour == kCacheTime.wHour
                && kEntryTime.wMinute == kCacheTime.wMinute && pEntry->uiSize <= kData.nFileSizeLow)
            {
                pEntry->eState = 2;
                uiCachedBytes += kData.nFileSizeLow;
                continue;
            }
            if (!DeleteFile(acPath))
                GetLastError();
        }
        bAllCached = false;
    }
    XFlushUtilityDrive();
    GetDiskFreeSpaceEx("cache:\\", &kFree, &kTotal, 0);
    uiTotalBytes = kTotal.LowPart;
    uiFreeBytes = kFree.LowPart;
    if (bAllCached || kFree.LowPart < uiNeededBytes - uiCachedBytes)
    {
        eState = eStopped;
        iCurrentPriority = 0x7FFFFFFF;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82122328 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XFileCacheEntry::XFileCacheEntry(const char* apName, const char* apAltName, UInt32 auiSize, FILETIME akTime,
    UInt32 auiPriority)
{
    pName = 0;
    pAltName = 0;
    if (apName && strlen(apName))
    {
        pName = new char[strlen(apName) + 1];
        strcpy(pName, apName);
    }
    if (apAltName && strlen(apAltName))
    {
        pAltName = new char[strlen(apAltName) + 1];
        strcpy(pAltName, apAltName);
    }
    uiSize = auiSize;
    kTime = akTime;
    eState = 0;
    usPriority = auiPriority;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82121118 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 XFileCache::ParseCachedFileList(const char* apList, UInt32 auiCount)
{
    char* pList = new char[strlen(apList) + 1];
    strcpy(pList, apList);
    for (char* pToken = strtok(pList, ","); pToken; pToken = strtok(0, ","))
    {
        while (*pToken == ' ' || *pToken == '\t' || *pToken == '\n')
            pToken++;
        char* pAlt = strstr(pToken, "|");
        if (pAlt)
            *pAlt++ = 0;
        char acPath[0x110];
        char acAltPath[0x110];
        sprintf(acPath, "D:\\%s", pToken);
        sprintf(acAltPath, "D:\\%s", pAlt);
        WIN32_FIND_DATA kData;
        HANDLE hFind = FindFirstFile(acPath, &kData);
        bool bWildcard = strstr(acPath, "*") != 0;
        char acDir[0x110];
        _splitpath(acPath, 0, acDir, 0, 0);
        if (hFind == INVALID_HANDLE_VALUE)
            continue;
        do
        {
            char acName[0x110];
            char acAltName[0x110];
            sprintf(acName, "D:\\%s", acDir + 1);
            strcat(acName, kData.cFileName);
            acAltName[0] = 0;
            WIN32_FIND_DATA kAltData;
            if (pAlt && FindFirstFile(acAltPath, &kAltData) != INVALID_HANDLE_VALUE)
            {
                char acAltDir[0x110];
                _splitpath(acAltPath, 0, acAltDir, 0, 0);
                if (kAltData.nFileSizeLow == kData.nFileSizeLow)
                {
                    sprintf(acAltName, "D:\\%s", acAltDir + 1);
                    strcat(acAltName, kAltData.cFileName);
                }
            }
            if (bWildcard && pEntries && HasEntry(acName))
                continue;
            XFileCacheEntry* pEntry = new XFileCacheEntry(acName, acAltName, kData.nFileSizeLow, kData.ftCreationTime,
                auiCount++);
            uiNeededBytes += kData.nFileSizeLow;
            if (!pEntries)
                pEntries = new NiTArray<XFileCacheEntry*>(1, 1);
            pEntries->SetAtGrow(uiEntryCount, pEntry);
            uiEntryCount++;
        }
        while (FindNextFile(hFind, &kData));
        FindClose(hFind);
    }
    if (pList)
        delete[] pList;
    return auiCount;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82120E18 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XFileCache::~XFileCache()
{
    if (!IsStopped() && hThread)
    {
        if (eState != eStopped)
            eState = 0;
        if (iPriority != 2)
        {
            iPriority = 2;
            SetThreadPriority(hThread, 2);
        }
        for (UInt32 i = 0; hThread && i < 100; i++)
            Sleep(10);
    }
    if (pOpenFiles)
    {
        NiTMapIterator kPos = pOpenFiles->GetFirstPos();
        while (kPos)
        {
            const char* pKey;
            TESFile* pFile;
            pOpenFiles->GetNext(kPos, pKey, pFile);
            if (pFile)
            {
                pFile->CloseTES();
                delete pFile;
            }
        }
        pOpenFiles->RemoveAll();
    }
    if (pEntries)
    {
        for (UInt32 i = 0; i < uiEntryCount; i++)
        {
            XFileCacheEntry* pEntry = pEntries->m_pBase[i];
            if (pEntry)
            {
                if (pEntry->pName)
                    delete[] pEntry->pName;
                if (pEntry->pAltName)
                    delete[] pEntry->pAltName;
                delete pEntry;
            }
        }
        pEntries->RemoveAll();
        delete pEntries;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821216B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 XFileCache::FindEntry(const char* apName)
{
    UInt32 uiLow = 0;
    if (bSorted)
    {
        UInt32 uiHigh = uiEntryCount;
        if (uiHigh)
        {
            UInt32 uiHalf;
            do
            {
                uiHalf = (uiHigh - uiLow) >> 1;
                UInt32 uiMid = uiHalf + uiLow;
                SInt32 iCmp = _stricmp(apName, pEntries->m_pBase[uiMid]->pName);
                if (iCmp > 0)
                    uiLow = uiMid;
                else if (iCmp < 0)
                    uiHigh = uiMid;
                else
                    return uiMid;
            }
            while (uiHalf);
        }
    }
    else
    {
        for (UInt32 i = 0; i < uiEntryCount; i++)
        {
            if (!_stricmp(apName, pEntries->m_pBase[i]->pName))
                return i;
        }
    }
    return -1;
}

void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821209D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 XFileCache::GetWriteSize()
{
    switch (iPriority)
    {
    case THREAD_PRIORITY_IDLE:
    case THREAD_PRIORITY_BELOW_NORMAL:
    case THREAD_PRIORITY_NORMAL:
    case THREAD_PRIORITY_ABOVE_NORMAL:
        return 0x2000;
    default:
        return 0x200;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821220D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XFileCache::WaitWhilePaused()
{
    XFileCache* pCache = pXFileCache;
    if (appMain && appMain->GetAudioManager())
    {
        AudioManager* pAudio = appMain->GetAudioManager();
        while (pAudio->GetAudioReading())
        {
            pCache->bInPauseLoop = true;
            Sleep(10);
        }
    }
    while (pCache->IsPaused())
    {
        pCache->bInPauseLoop = true;
        Sleep(50);
    }
    pCache->bInPauseLoop = false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821217A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool XFileCache::CacheEntry(XFileCacheEntry* apEntry)
{
    XFileCache* pCache = pXFileCache;
    char acCachePath[0x110] = "cache:\\";
    strcat(acCachePath, apEntry->pName + 3);
    HANDLE hSource = CreateFile(apEntry->pName, GENERIC_READ, 7, 0, OPEN_EXISTING, 0x68000080, 0);
    if (hSource == INVALID_HANDLE_VALUE)
    {
        GetLastError();
        return false;
    }
    HANDLE hAltSource = 0;
    if (apEntry->pAltName)
    {
        hAltSource = CreateFile(apEntry->pAltName, GENERIC_READ, 7, 0, OPEN_EXISTING, 0x68000080, 0);
        if (hAltSource == INVALID_HANDLE_VALUE)
        {
            GetLastError();
            return false;
        }
    }
    HANDLE hRead = hSource;
    for (char* pSlash = strstr(acCachePath, "\\"); pSlash; pSlash = strstr(pSlash + 1, "\\"))
    {
        char acDir[0x110];
        UInt32 uiLength = pSlash - acCachePath;
        strncpy(acDir, acCachePath, uiLength);
        acDir[uiLength] = 0;
        if (!CreateDirectory(acDir, 0))
            GetLastError();
    }
    HANDLE hDest = CreateFile(acCachePath, GENERIC_WRITE, 7, 0, OPEN_ALWAYS, 0x28000080, 0);
    if (hDest == INVALID_HANDLE_VALUE)
    {
        GetLastError();
        CloseHandle(hSource);
        if (hAltSource)
            CloseHandle(hAltSource);
        return false;
    }
    char acExt[0x110];
    bool bPlugin = false;
    bool bArchive = false;
    _splitpath(apEntry->pName, 0, 0, 0, acExt);
    if (!_stricmp(acExt, ".bsa"))
        bArchive = true;
    else if (!_stricmp(acExt, ".esm") || !_stricmp(acExt, ".esp"))
        bPlugin = true;
    Archive* pArchive = 0;
    Archive* pCached = 0;
    if (bArchive)
        pArchive = ArchiveManager::Unk_821419B8(apEntry->pName);
    pCache->uiCurrentWritten = 0;
    pCache->uiCurrentFileSize = apEntry->uiSize;
    if (apEntry->eState == 1)
    {
        // resume a partial copy at the last whole 128 KB block
        UInt32 uiDone = GetFileSize(hDest, 0);
        if (uiDone)
        {
            UInt32 uiWhole = uiDone >> 17;
            if (uiWhole && (uiWhole << 17) == uiDone)
                uiWhole--;
            uiDone = uiWhole << 17;
            SetFilePointer(hSource, uiDone, 0, FILE_BEGIN);
            SetFilePointer(hDest, uiDone, 0, FILE_BEGIN);
            pCache->uiCurrentWritten = uiDone;
        }
    }
    else
    {
        if (!SetFileTime(hDest, &apEntry->kTime, 0, 0))
            GetLastError();
        apEntry->eState = 1;
    }
    pCache->pCurrentEntry = apEntry;
    char* pReadBuffer = (char*)g_formHeap.Allocate(0x20000, true);
    char* pWriteBuffer = (char*)g_formHeap.Allocate(0x20000, true);
    DWORD uiRead = 0;
    UInt32 uiDirectory = 0;
    UInt32 uiFile = 0;
    UInt32 uiBlocks = 0x50;
    HANDLE hEvent = CreateEvent(0, FALSE, FALSE, "File Caching Read Finished Event");
    bool bReadDone = false;
    OVERLAPPED kOverlapped;
    memset(&kOverlapped, 0, sizeof(kOverlapped));
    kOverlapped.hEvent = hEvent;
    UInt32 uiReadOffset = pCache->uiCurrentWritten;
    while (pCache->uiCurrentWritten < apEntry->uiSize)
    {
        pCache->iUseAltSource = Interface::InDialog() ? 1 : 0;
        if (hAltSource)
        {
            if (pCache->iUseAltSource == 1)
            {
                if (hRead != hAltSource)
                    hRead = hAltSource;
            }
            else if (pCache->iUseAltSource == 0 && hRead != hSource)
                hRead = hSource;
        }
        if (pCache->uiCurrentWritten + uiRead < apEntry->uiSize)
        {
            kOverlapped.Offset = uiReadOffset;
            if (!ReadFile(hRead, pReadBuffer, 0x20000, 0, &kOverlapped) && GetLastError() != ERROR_IO_PENDING)
                continue;
        }
        else
            bReadDone = true;
        if (pCache->eState == 0)
            break;
        UInt32 uiWritten = 0;
        while (uiRead)
        {
            pXFileCache->WaitWhilePaused();
            if (pCache->eState == 0)
                break;
            UInt32 uiChunk = pCache->GetWriteSize();
            if (uiChunk > 0x20000 - uiWritten)
                uiChunk = 0x20000 - uiWritten;
            DWORD uiOut;
            if (!WriteFile(hDest, pWriteBuffer + uiWritten, uiChunk, &uiOut, 0) && GetLastError() == ERROR_DISK_FULL)
            {
                if (pCache->eState != eStopped)
                    pCache->eState = 0;
                break;
            }
            uiWritten += uiOut;
            pCache->uiCurrentWritten += uiOut;
            pCache->uiTotalWritten += uiOut;
            if (pCache->uiCurrentWritten >= apEntry->uiSize || uiRead <= uiWritten)
                break;
        }
        if (!bReadDone)
        {
            if (!GetOverlappedResult(hRead, &kOverlapped, &uiRead, TRUE))
                GetLastError();
            if (uiRead < 0x20000)
                memset(pReadBuffer + uiRead, 0, 0x20000 - uiRead);
            uiReadOffset += uiRead;
        }
        char* pSwap = pReadBuffer;
        pReadBuffer = pWriteBuffer;
        pWriteBuffer = pSwap;
        uiBlocks++;
        if (bArchive && uiBlocks > 0x50)
        {
            if (!pArchive)
                pArchive = ArchiveManager::Unk_821419B8(apEntry->pName);
            if (pArchive)
            {
                pCached = pArchive->Unk_82144E28(pCached, acCachePath, pCache->uiCurrentWritten, uiDirectory, uiFile);
                uiBlocks = 0;
            }
        }
    }
    XFlushUtilityDrive();
    CloseHandle(hSource);
    if (hAltSource)
        CloseHandle(hAltSource);
    CloseHandle(hDest);
    if (pCache->uiCurrentWritten >= apEntry->uiSize)
    {
        if (pArchive)
            pArchive->Unk_82144E28(pCached, acCachePath, pCache->uiCurrentWritten, uiDirectory, uiFile);
        else if (bPlugin)
        {
            char* pFileName = strrchr(acCachePath, '\\');
            if (pDataHandler)
            {
                TESFile* pFile = pDataHandler->GetListFile(pFileName + 1);
                if (pFile)
                {
                    pFile->bCached = true;
                    pFile->bInFileCache = true;
                }
            }
        }
        apEntry->eState = 2;
    }
    pCache->pCurrentEntry = 0;
    pCache->uiCurrentWritten = 0;
    if (pReadBuffer)
        g_formHeap.Free(pReadBuffer);
    if (pWriteBuffer)
        g_formHeap.Free(pWriteBuffer);
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82121E38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
DWORD WINAPI FileCacheThreadProc(LPVOID apParam)
{
    XFileCache* pCache = pXFileCache;
    UInt32 uiCount = pCache->uiEntryCount;
    SInt32 iPriority = pCache->iCurrentPriority;
    for (UInt32 i = 0; i < uiCount; i++)
    {
        for (UInt32 j = 0; j < uiCount; j++)
        {
            pXFileCache->WaitWhilePaused();
            if (pXFileCache->eState == 0)
                break;
            XFileCacheEntry* pEntry = pXFileCache->pEntries->m_pBase[j];
            if (pEntry->usPriority == (UInt16)iPriority)
            {
                if (pEntry->eState != 2)
                    pXFileCache->CacheEntry(pEntry);
                break;
            }
        }
        pXFileCache->iCurrentPriority = ++iPriority;
        if (pXFileCache->eState == 0)
            break;
    }
    pCache->eState = XFileCache::eStopped;
    pCache->uiThreadTime = GetTickCount() - pCache->uiThreadTime;
    pXFileCache->hThread = 0;
    pXFileCache->iCurrentPriority = 0x7FFFFFFF;
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82121548 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XFileCache::StartThread()
{
    XFileCache* pCache = pXFileCache;
    if (pCache->IsStopped())
        return;
    DWORD uiThreadID;
    pCache->hThread = CreateThread(0, 0, FileCacheThreadProc, 0, CREATE_SUSPENDED, &uiThreadID);
    XSetThreadProcessor(pCache->hThread, 3);
    SetThreadName(uiThreadID, "FileCaching");
    uiThreadID = 0;
    pCache->uiThreadTime = GetTickCount();
    if (pCache->hThread && pCache->iPriority)
    {
        pCache->iPriority = 0;
        SetThreadPriority(pCache->hThread, 0);
    }
    if (pCache->eState == eRunning)
        pCache->eState = ePaused;
    ResumeThread(pCache->hThread);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82121628 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool XFileCache::IsEntryCached(const char* apName)
{
    XFileCache* pCache = pXFileCache;
    SInt32 iIndex = pCache->FindEntry(apName);
    if (iIndex >= 0 && iIndex < (SInt32)pCache->uiEntryCount)
        return pCache->pEntries->m_pBase[iIndex]->eState == 2;
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82121F38 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XFileCache::RunInForeground(UInt32 auiTime, SInt32 aiSection, bool abUpdateBar, bool abAllFiles)
{
    if (!hThread)
        return;
    if (eState == ePaused || eState == 3)
        eState = eRunning;
    if (iPriority != THREAD_PRIORITY_ABOVE_NORMAL)
    {
        iPriority = THREAD_PRIORITY_ABOVE_NORMAL;
        SetThreadPriority(hThread, THREAD_PRIORITY_ABOVE_NORMAL);
    }
    UInt32 uiStart = GetTickCount();
    UInt32 uiEnd = (UInt32)-1;
    if (auiTime)
        uiEnd = uiStart + auiTime;
    float fStartWritten = (float)uiTotalWritten;
    while (hThread && GetTickCount() < uiEnd)
    {
        float fPercent;
        if (auiTime)
            fPercent = (float)(GetTickCount() - uiStart) * 100.0f / (float)auiTime;
        else
            fPercent = ((float)uiTotalWritten - fStartWritten) * 100.0f
                / ((float)(uiNeededBytes - uiCachedBytes) - fStartWritten);
        if (fPercent > 100.0f)
            fPercent = 100.0f;
        if (!MoviePlayer::GetPlaying() && Interface::GetLoadingMenuVisible())
            Interface::LoadingPercent(Interface::eLoadingTESDataHandler, fPercent);
        Sleep(1000);
    }
}

// Pauses the caching thread and waits until it parks.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82122168 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XFileCache::PauseAndWait()
{
    if (eState == eRunning)
        eState = ePaused;
    if (IsPaused())
    {
        while (!bInPauseLoop)
            Sleep(10);
    }
}

// FUNCTION PC1.2.1 - XB1.2.1 0x82122298 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template class NiTArray<XFileCacheEntry*>;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D3D20 XB1.2.1 0x82354C90 PC1.2 0x005D3AF0 PC1.1 0x005C4620 PC1.0 0x005C4870 XB1.0 ?.
void SaveMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (bBusy)
        return;
    if (aiID == 1)
    {
        Close();
        PauseMenu::Show();
        if (pSavePicture)
            this->pSavePicture->Set(Tile::eVisible, 1.0f);
    }
    else if ((SInt32)aiID >= 0x65)
    {
        if ((bool)(((UInt32)InterfaceManager::Instance(false, true)->iModifierKeys >> 2) & 1))
        {
            if (aiID != 0x65)
            {
                pClickedTile = apTarget;
                Interface::CreateMessageMenu(sDeleteSaveGame.String(), SaveMenu::ConfirmDelete, 1, sNo.String(), sYes.String(), (const char*)0);
                this->bBusy = 1;
            }
        }
        else if (aiID == 0x65)
        {
#ifdef XENON // the Xbox saves once the storage device is picked
            XNotifyListener::Instance()->QueueStorageRequest(g_uiRequiredSaveBytes, SaveNewGame, 0);
#else
            SaveNewGame();
#endif
        }
        else
        {
            this->pClickedTile = apTarget;
            Interface::CreateMessageMenu(sSaveOverSaveGame.String(), SaveMenu::ConfirmSaveOver, 1, sNo.String(), sYes.String(), (const char*)0);
            bBusy = 1;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D3E10 XB1.2.1 0x82355198 PC1.2 0x005D3BE0 PC1.1 0x005C4710 PC1.0 0x005C4960 XB1.0 ?.
bool SaveMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::GetTopMenuID() == GetClass() && aiButton == Interface::eButtonX)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        Tile* tile = pim ? pim->GetCurrentFocusTarget() : 0;
        pClickedTile = tile;
        if (tile && tile->GetFloat(Tile::eID) > 101.0f)
        {
            Interface::CreateMessageMenu(sDeleteSaveGame.String(), SaveMenu::ConfirmDelete, 1, sNo.String(), sYes.String(), (const char*)0);
            bBusy = 1;
            return true;
        }
        this->pClickedTile = 0;
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B38750 XB1.2.1 ? PC1.2 0x00B38750 PC1.1 0x00AF7780 PC1.0 0x00ADED58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D3060 XB1.2.1 0x82355A50 PC1.2 0x005D2E30 PC1.1 0x005C3990 PC1.0 0x005C3BE0 XB1.0 ?.
void SaveMenu::UpdatePictureText(SInt32 iNumb)
{
    char TempString[0x12C];
    char pPlayername[0x12C];
    char pLocationname[0x12C];
    char pLevel[0x12C];
    char pDay[0x12C];
    char pFileDate[0x12C];
    SInt32 iscreenShotHeight;
    BSSimpleList<SaveGameFile*>* plist = (BSSimpleList<SaveGameFile*>*)pSaveFileList;
    SInt32 iint = 1;
    for (; plist; plist = plist->m_pkNext, ++iint)
    {
        if (!plist->GetItem())
            return;
        if (iNumb == iint)
            break;
    }
    if (!plist)
        return;
    TileImage* pimagetile = dynamic_cast<TileImage*>(pSavePicture);
    if (pimagetile)
    {
        pimagetile->SetSourceTexture(NiPointer<NiTexture>(0));
        pimagetile->Set(Tile::eVisible, 2.0f);
    }
    BSFile* pFile = plist->m_item;
    NiTexture* ptexture = pSaveLoadGame->GetSaveGameData(pFile, 0, pPlayername, pLocationname, pLevel, pDay, pFileDate, 0, &iscreenShotHeight, false);
    sprintf(TempString, "%s\n%s\n%s\n%s\n%s", pPlayername, pLocationname, pLevel, pDay, pFileDate);
    pSaveText->Set(Tile::eString, TempString);
    this->pSavePicture->Set(Tile::eUser0, (float)iscreenShotHeight);
    if (pimagetile)
    {
        pimagetile->SetSourceTexture(NiPointer<NiTexture>(ptexture));
        if (!ptexture)
        {
            pimagetile->Set(Tile::eVisible, 1.0f);
            this->pSaveText->Set(Tile::eString, sSaveGameCorruptMenuMessage.uValue.str);
            return;
        }
    }
    else if (!ptexture)
        return;
    if (!InterlockedDecrement((LONG*)&ptexture->m_uiRefCount))
        delete ptexture;
}

// GLOBAL PC1.2.1 0x00B387C8 XB1.2.1 ? PC1.2 0x00B387C8 PC1.1 0x00AF7BB8 PC1.0 0x00ADEEC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNewGame;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D3470 XB1.2.1 0x82354DC0 PC1.2 0x005D3240 PC1.1 0x005C3CA0 PC1.0 0x005C3EF0 XB1.0 ?.
void SaveMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (!apTarget)
        return;
    if ((SInt32)aiID >= 0x65)
    {
        pLastFocus = 0;
        if (!pFocus)
            return;
#ifndef XENON
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
        SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
        this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - this->pFocus->GetFloat(Tile::eUser15)));
        float fOffset = (float)iinset;
        this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - fOffset);
        this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - fOffset);
        this->pFocus->Set(Tile::eX, apTarget->GetRealX());
        this->pFocus->Set(Tile::eY, apTarget->GetRealY());
        this->pFocus->Set(Tile::eVisible, 2.0f);
        this->pLastFocus = apTarget;
        if (aiID == 0x65)
        {
            pSaveText->Set(Tile::eString, sNewGame.uValue.str);
            TileImage* pimagetile = dynamic_cast<TileImage*>(pSavePicture);
            if (pimagetile)
            {
                pimagetile->SetSourceTexture(NiPointer<NiTexture>(0));
                pimagetile->Set(Tile::eVisible, 1.0f);
            }
        }
        else
        {
            SInt32 inum = (SInt32)apTarget->GetFloat(Tile::eUser0);
            SaveMenu::UpdatePictureText(inum);
        }
    }
    else if (pFocus)
        this->pFocus->Set(Tile::eVisible, 1.0f);
}

// Drags the scroll bar thumb with the cursor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D2D80 XB1.2.1 0x82355298 PC1.2 0x005D2B50 PC1.1 0x005C3610 PC1.0 F0x005A00A0 XB1.0 ?.
void SaveMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID != 4)
        return;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    float imax = pScrollBar->GetFloat(Tile::eUser2);
    float imin = this->pScrollBar->GetFloat(Tile::eUser1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, this->pScrollBar), 0.0), 1.0);
    this->pScrollBar->Set(Tile::eUser5, -1000000000.0f);
    this->pScrollBar->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5));
#else
    float fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, this->pScrollBar), 0.0f), 1.0f);
    this->pScrollBar->Set(Tile::eUser5, -1000000000.0f);
    this->pScrollBar->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5f));
#endif
    this->pScrollBar->Set(Tile::eUser5, 0.0f);
}

// FUNCTION PC1.2.1 0x005D3320 XB1.2.1 ? PC1.2 0x005D30F0 PC1.1 0x005C3EE0 PC1.0 0x005C4130 XB1.0 ?.
SaveMenu::~SaveMenu()
{
#ifdef XENON
    g_uiRequiredSaveBytes = 0;
#endif
}

// GLOBAL PC1.2.1 0x00B3B71C XB1.2.1 ? PC1.2 0x00B3B71C PC1.1 0x00AFCE48 PC1.0 0x00AE3848 XB1.0 ?. Name src: inferred
UInt32 g_uiSaveNamedSaveCount;
// GLOBAL PC1.2.1 0x00B386F0 XB1.2.1 ? PC1.2 0x00B386F0 PC1.1 0x00AF8360 PC1.0 0x00ADF3A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplaySave;
// GLOBAL PC1.2.1 0x00B386F8 XB1.2.1 ? PC1.2 0x00B386F8 PC1.1 0x00AF7BA8 PC1.0 0x00ADEBF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayPlayTime;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D3650 XB1.2.1 0x82355600 PC1.2 0x005D3420 PC1.1 0x005C3F40 PC1.0 0x005C4190 XB1.0 ?.
void SaveMenu::AddSaveGame(char* apName, SInt32 aiIndex, BSFile* apFile, SInt32 saves)
{
    char sLevel[0x100];
    char sTotalTimePlayed[0x100];
    char sFileName[0x100];
    if (aiIndex == 1)
        g_uiSaveNamedSaveCount = 0;
    Tile* pparent = pSaveListPane;
    BSStringT<char> xtemplate_name("save_game_template");
    Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
    if (apFile)
    {
        UInt32 isavegameNumber;
#ifdef XENON
        sFileName[0] = 0;
        pSaveLoadGame->GetSaveGameDisplayData(apFile, &isavegameNumber, sLevel, sTotalTimePlayed, 0, sFileName);
#else
        pSaveLoadGame->GetSaveGameDisplayData(apFile, &isavegameNumber, sFileName, sLevel, sTotalTimePlayed);
#endif
        if (!strlen(sFileName))
            sprintf((char*)apName, "%s %i - %s\n%s: %s", sMenuDisplaySave.uValue.str, isavegameNumber, sLevel, sMenuDisplayPlayTime.uValue.str, sTotalTimePlayed);
        else
        {
            sprintf((char*)apName, "%s\n%s: %s", sFileName, sMenuDisplayPlayTime.uValue.str, sTotalTimePlayed);
            g_uiSaveNamedSaveCount++;
        }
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
            UInt32& ptext = InterfaceManager::Instance(false, true)->iLastXDefault;
            pnew->Set(Tile::eXDefault, (float)(ptext += 1));
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D38C0 XB1.2.1 0x82355CE8 PC1.2 0x005D3690 PC1.1 0x005C41B0 PC1.0 0x005C4400 XB1.0 ?.
void SaveMenu::UpdateList(bool abRescan)
{
#ifdef XENON // the save scan reads the storage device, so the background file cache waits
    XFileCachePause kPause;
#endif
    char acName[0x12C];
    NiTListItem<Tile*>* node = pSaveListPane->xChildren.m_pkHead;
    while (node)
    {
        Tile*& element = node->m_element;
        node = node->m_pkNext;
        Tile* child = element;
        if (child)
            delete child;
    }
    this->pSaveListPane->xChildren.RemoveAll();
    AddSaveGame("New Save", 0, 0, 0);
    if (abRescan)
    {
        pSaveLoadGame->DeleteSaveGameList();
        pSaveLoadGame->BuildSaveGameList();
    }
    BSSimpleList<SaveGameFile*>* list = pSaveLoadGame->GetSaveGameList();
    pSaveFileList = list;
    UInt32 index = 1;
    UInt32 count = list->ItemsInList();
    if (list)
    {
        do
        {
            if (!list->GetItem())
                break;
            AddSaveGame(acName, index++, list->m_item, count);
            list = list->m_pkNext;
        } while (list);
    }
}

// GLOBAL PC1.2.1 0x00B38708 XB1.2.1 ? PC1.2 0x00B38708 PC1.1 0x00AF8350 PC1.0 0x00ADF388 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMenuDisplayNewSave;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D39A0 XB1.2.1 0x82354188 PC1.2 0x005D3770 PC1.1 0x005C42B0 PC1.0 0x005C4500 XB1.0 ?.
Tile* SaveMenu::Create()
{
    char TempString[0x12C];
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eSaveMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\Options\\save_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x40F)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        SaveMenu* pme = dynamic_cast<SaveMenu*>(pmenu);
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
#ifdef XENON // the Xbox asks for a storage device (or a sign-in) before listing the saves
        UInt32 uiSize = pSaveLoadGame->GetXenonSaveFileSize();
        if (uiSize)
            XNotifyListener::Instance()->QueueStorageRequest(uiSize, SaveMenu::OnDeviceSelected, 0);
        else if (!XGamerProfile::Instance()->IsActivePlayerSignedIn())
            XNotifyListener::Instance()->RequestSignIn(SaveMenu::OnSignedIn, 0);
        XNotifyListener::Instance()->bSaveDeviceChanged = false;
#else
        pSaveLoadGame->ConvertPCSaveGames();
#endif
        pme->AddSaveGame((char*)sMenuDisplayNewSave.uValue.str, 0, 0, 0);
        pSaveLoadGame->BuildSaveGameList();
        BSSimpleList<SaveGameFile*>* plist = pSaveLoadGame->GetSaveGameList();
        pme->pSaveFileList = plist;
        UInt32 uiIndex = 1;
        UInt32 uiCount = plist->ItemsInList();
        if (plist)
        {
            do
            {
                if (!plist->GetItem())
                    break;
                pme->AddSaveGame(TempString, uiIndex++, plist->m_item, uiCount);
                plist = plist->m_pkNext;
            } while (plist);
        }
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Message shown after a save from the menu.
// GLOBAL PC1.2.1 0x00B387D0 XB1.2.1 0x82A73798 PC1.2 0x00B387D0 PC1.1 0x00AF85D4 PC1.0 0x00ADF080 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveSuccessful;
#ifdef XENON
// GLOBAL PC1.2.1 0x00B387D8 XB1.2.1 0x82A737A0 PC1.2 0x00B387D8 PC1.1 0x00AF8268 PC1.0 0x00ADF2A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSaveFailed;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A73694 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> sSaveGameDeviceError;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A7369C PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> sSaveGameOutOfDiskSpace;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A736AC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
extern SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage;
extern SettingT<GameSettingCollection> sOk;
#endif

// Saves the game and returns to the pause menu.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D3230 XB1.2.1 0x82353E10 PC1.2 0x005D3000 PC1.1 0x005C3B70 PC1.0 0x005C3DC0 XB1.0 ?.
void SaveNewGame()
{
    InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
#ifdef XENON
    // The saving notice stays up until the file cache is idle and for three seconds after the save.
    DWORD dwStart = GetTickCount();
    Interface::CreateMessageMenu(sMenuDisplayXBoxSaveMessage.String(), 0, 0, 0, (const char*)0);
    while (!Interface::AllowFileCaching())
    {
        Interface::PreIdleStuff();
        Interface::PostIdleStuff();
        appMain->Swap();
    }
    pSaveLoadGame->SaveGame(0, 0, false);
    DWORD dwEnd = dwStart + 3000;
    while (GetTickCount() < dwEnd)
    {
        Interface::PreIdleStuff();
        Interface::PostIdleStuff();
        appMain->Swap();
    }
    Tile* pMessage = Tile::GetMenuByClass(Interface::eMessageMenu);
    if (pMessage)
        delete pMessage;
    if (Tile::GetMenuByClass(Interface::eSaveMenu))
    {
        Interface::ShowText(GetLastError() ? sSaveFailed.uValue.str : sSaveSuccessful.uValue.str, 0, 1, -1.0f);
#else
    pSaveLoadGame->SaveGame(0, 0, false);
    if (Tile::GetMenuByClass(Interface::eSaveMenu))
    {
        Interface::ShowText(sSaveSuccessful.uValue.str, 0, 1, -1.0f);
#endif
        SaveMenu::Close();
        PauseMenu::Show();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D2CF0 XB1.2.1 0x82354B38 PC1.2 0x005D2AC0 PC1.1 0x005C3900 PC1.0 0x005C3B50 XB1.0 ?.
void SaveMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eSaveMenu);
    if (tile)
    {
        SaveMenu* menu = (SaveMenu*)tile->GetMenu();
        if (menu)
        {
            TileImage* image = dynamic_cast<TileImage*>(menu->pSavePicture);
            if (image)
                image->SetSourceTexture(0);
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
            pSaveLoadGame->DeleteSaveGameList();
        }
    }
}

// Message shown after a save is deleted.
// GLOBAL PC1.2.1 0x00B387E0 XB1.2.1 ? PC1.2 0x00B387E0 PC1.1 0x00AF81D0 PC1.0 0x00ADE9F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDeleteSuccessful;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D3390 XB1.2.1 0x823544A8 PC1.2 0x005D3160 PC1.1 0x005C3BC0 PC1.0 0x005C3E10 XB1.0 ?.
void SaveMenu::ConfirmSaveOver()
{
    char ucButton = Interface::GetMessageMenuResult();
    Menu* pBase = ((Tile*)Tile::GetMenuByClass(Interface::eSaveMenu))->GetMenu();
    SaveMenu* pMenu = dynamic_cast<SaveMenu*>(pBase);
    if (ucButton == 2)
    {
        BSSimpleList<SaveGameFile*>* pNode = pMenu->pSaveFileList;
        float fIndex = pMenu->pClickedTile ? pMenu->pClickedTile->GetFloat(Tile::eUser0) : -1.0f;
        SInt32 iIndex = (SInt32)fIndex;
        for (SInt32 i = 1; pNode && pNode->m_item; pNode = pNode->m_pkNext, i++)
        {
            if (iIndex == i)
            {
#ifdef XENON // the Xbox checks the storage device and holds a saving notice around the save
                DWORD dwDeviceID = pNode->m_item->GetDevice()->DeviceID;
                XNotifyListener::Instance()->uiDeviceID = dwDeviceID;
                XDEVICE_DATA kDeviceData;
                if (XContentGetDeviceData(XNotifyListener::Instance()->uiDeviceID, &kDeviceData))
                {
                    Interface::CreateMessageMenu(sSaveGameDeviceError.String(), 0, 1, sOk.String(), (const char*)0);
                    XNotifyListener::Instance()->uiDeviceID = (UInt32)-1;
                    pMenu->bBusy = false;
                    return;
                }
                if (kDeviceData.ulDeviceFreeBytes <= g_uiRequiredSaveBytes)
                {
                    char acMessage[0x108];
                    char acDeviceName[MAX_PATH];
                    WideCharToMultiByte(CP_ACP, 0, kDeviceData.wszFriendlyName, -1, acDeviceName, XCONTENTDEVICE_MAX_NAME_LENGTH, 0, 0);
                    sprintf(acMessage, sSaveGameOutOfDiskSpace.String(), acDeviceName);
                    XNotifyListener::Instance()->uiDeviceID = (UInt32)-1;
                    Interface::CreateMessageMenu(acMessage, 0, 1, sOk.String(), (const char*)0);
                    pMenu->bBusy = false;
                    return;
                }
                // Keep the saving notice up for at least half a second before and three seconds after the save.
                DWORD dwStart = GetTickCount();
                Interface::CreateMessageMenu(sMenuDisplayXBoxSaveMessage.String(), 0, 0, 0, (const char*)0);
                DWORD dwEnd = dwStart + 500;
                while (GetTickCount() < dwEnd)
                {
                    Interface::PreIdleStuff();
                    Interface::PostIdleStuff();
                    appMain->Swap();
                }
                pMenu->pSavePicture->Set(Tile::eVisible, 1.0f);
                pSaveLoadGame->SaveGame(pNode->m_item, 0, false);
                dwEnd = dwStart + 3000;
                while (GetTickCount() < dwEnd)
                {
                    Interface::PreIdleStuff();
                    Interface::PostIdleStuff();
                    appMain->Swap();
                }
                Tile* pMessage = Tile::GetMenuByClass(Interface::eMessageMenu);
                if (pMessage)
                    delete pMessage;
#else
                pMenu->pSavePicture->Set(Tile::eVisible, 1.0f);
                pSaveLoadGame->SaveGame(pNode->m_item, 0, false);
#endif
                break;
            }
        }
        Interface::ShowText(sSaveSuccessful.uValue.str, 0, 1, -1.0f);
        Close();
        PauseMenu::Show();
    }
    pMenu->bBusy = false;
}

#ifdef XENON
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82355148 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SaveMenu::DoIdle()
{
    XNotifyListener* pListener = XNotifyListener::Instance();
    bool bChanged = pListener->bSaveDeviceChanged;
    pListener->bSaveDeviceChanged = false;
    if (bChanged)
        UpdateList(true);
}

// Rebuilds the list once the player has signed in.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82354058 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SaveMenu::OnSignedIn()
{
    Tile* pTile = Tile::GetMenuByClass(Interface::eSaveMenu);
    if (pTile)
        ((SaveMenu*)pTile->GetMenu())->UpdateList(true);
}

// Rescans the storage device the player picked and rebuilds the list.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x823540A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SaveMenu::OnDeviceSelected()
{
    pSaveLoadGame->MigrateLocalSaves();
    Tile* pTile = Tile::GetMenuByClass(Interface::eSaveMenu);
    if (pTile)
        ((SaveMenu*)pTile->GetMenu())->UpdateList(true);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D3B70 XB1.2.1 0x823547D0 PC1.2 0x005D3940 PC1.1 0x005C4480 PC1.0 0x005C46D0 XB1.0 ?.
void SaveMenu::ConfirmDelete()
{
    Menu* base = ((Tile*)Tile::GetMenuByClass(Interface::eSaveMenu))->GetMenu();
    SaveMenu* menu = dynamic_cast<SaveMenu*>(base);
    if (Interface::GetMessageMenuResult() == 2)
    {
        NiTListItem<Tile*>* pos = menu->pSaveListPane->xChildren.m_pkTail;
        Tile* cur = 0;
        Tile* next = 0;
        while (pos)
        {
            if (cur == menu->pClickedTile)
                break;
            if (cur && cur->GetFloat(Tile::eVisible) != 1.0f && cur->GetFloat(Tile::eXDefault) > 0.0f)
                next = cur;
            cur = menu->pSaveListPane->xChildren.GetPrev(pos);
        }
        if (cur)
        {
            if (pos)
            {
                do
                {
                    next = menu->pSaveListPane->xChildren.GetPrev(pos);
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
        BSSimpleList<SaveGameFile*>* pNode = (BSSimpleList<SaveGameFile*>*)menu->pSaveFileList;
        float fIndex = menu->pClickedTile ? menu->pClickedTile->GetFloat(Tile::eUser0) : -1.0f;
        SInt32 iIndex = (SInt32)fIndex;
        for (SInt32 i = 1; pNode && pNode->GetItem(); pNode = pNode->m_pkNext, i++)
        {
            if (iIndex == i)
            {
                pSaveLoadGame->DeleteSavegame(pNode->m_item, 0);
                break;
            }
        }
        Interface::ShowText(sDeleteSuccessful.uValue.str, 0, 1, -1.0f);
        menu->UpdateList(false);
    }
    menu->bBusy = false;
}

// Keep constructor string cleanup nonthrowing.

// FUNCTION PC1.2.1 0x005D3630 XB1.2.1 0x82354100 PC1.2 0x005D3400 PC1.1 0x005C4290 PC1.0 0x005C44E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D3290 XB1.2.1 ? PC1.2 0x005D3060 PC1.1 0x005C3E50 PC1.0 0x005C40A0 XB1.0 ?.
SaveMenu::SaveMenu()
{
    pExitButton = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pLastFocus = 0;
    pFocus = 0;
    pSaveFileList = 0;
    pClickedTile = 0;
    pSaveFocusName.Free(0);
    bBusy = false;
}
