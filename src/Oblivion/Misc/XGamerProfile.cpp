// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsdevices/xenon/xgamerprofile.cpp).
#include "Oblivion/Misc/XGamerProfile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/AudioManager.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/Renderer.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/Archive.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/MessageHandler.h"
#include <io.h>
#include <stdio.h>

#ifdef XENON
XGamerProfile* XGamerProfile::ms_pInstance;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82122580 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XGamerProfile* XGamerProfile::Instance()
{
    if (!ms_pInstance)
        ms_pInstance = new XGamerProfile;
    return ms_pInstance;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x82122498 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::Init()
{
    if (!ms_pInstance)
        ms_pInstance = new XGamerProfile;
    ms_pInstance->UpdateSignedInPlayers();
}

extern SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage;
extern SettingT<INISettingCollection> bGeneralSubtitles;
extern SettingT<INISettingCollection> bDialogueSubtitles;
extern SettingT<INISettingCollection> bCrossHair;
extern SettingT<INISettingCollection> bSaveOnRest;
extern SettingT<INISettingCollection> bSaveOnWait;
extern SettingT<INISettingCollection> bSaveOnTravel;
extern SettingT<INISettingCollection> fXenonVertLookSpeed;
extern SettingT<INISettingCollection> fXenonHorizLookSpeed;
extern SettingT<INISettingCollection> bInvertYValues;
extern bool g_bXenonVibration;

// Packed remappable pad controls appended to the profile settings. Name src: inferred
// Type location src: inferred.
struct XProfileControlMap
{
    XProfileControlMap();
    ~XProfileControlMap();

    SInt32 iSize;  // 00. Name src: inferred
    char* pData;   // 04. Name src: inferred
};

// Packs the first pad button of every remappable action.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821204C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XProfileControlMap::XProfileControlMap()
{
    iSize = 0;
    for (SInt32 i = 0; i < 0x28; i++)
    {
        if (Controls::IsMappableAction(i))
            iSize++;
    }
    pData = new char[iSize];
    iSize = 0;
    for (SInt32 i = 0; i < 0x28; i++)
    {
        if (Controls::IsMappableAction(i))
        {
            pData[iSize] = Controls::cPadControlMap[i][0];
            iSize++;
        }
    }
}

// Writes the packed buttons back into the pad control map.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82120650 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XProfileControlMap::~XProfileControlMap()
{
    UInt32 uiIndex = 0;
    for (SInt32 i = 0; i < 0x28; i++)
    {
        if (uiIndex >= (UInt32)iSize)
            break;
        if (Controls::IsMappableAction(i))
            Controls::cPadControlMap[i][0] = pData[uiIndex++];
    }
    if (pData)
        delete[] pData;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821229F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::SaveSettings()
{
    if (!IsActivePlayerSignedIn() || !bSettingsChanged)
        return;
    UInt32 uiStart = GetTickCount();
    Interface::CreateMessageMenu(sMenuDisplayShortXBoxSaveMessage.uValue.str, 0, 0, 0, (const char*)0);
    UInt32 uiEnd = uiStart + 1000;
    while (GetTickCount() < uiEnd)
    {
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
            InterfaceManager::Instance(false, true)->PreIdleStuff();
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
            InterfaceManager::Instance(false, true)->PostIdleStuff();
        appMain->Swap();
    }
    pSettingsBuffer = new char[0x3B];
    char* pBuffer = pSettingsBuffer;
    SInt32 iSize = 0;
    WriteSettingToBuffer(pBuffer, iSize, 5);
    WriteSettingToBuffer(pBuffer, iSize, pPlayer->GetDifficultyLevel());
    WriteSettingToBuffer(pBuffer, iSize, bGeneralSubtitles.uValue.b);
    WriteSettingToBuffer(pBuffer, iSize, bDialogueSubtitles.uValue.b);
    WriteSettingToBuffer(pBuffer, iSize, bCrossHair.uValue.b);
    WriteSettingToBuffer(pBuffer, iSize, bSaveOnRest.uValue.b);
    WriteSettingToBuffer(pBuffer, iSize, bSaveOnWait.uValue.b);
    WriteSettingToBuffer(pBuffer, iSize, bSaveOnTravel.uValue.b);
    AudioManager* pAudio = appMain->GetAudioManager();
    WriteSettingToBuffer(pBuffer, iSize, pAudio ? pAudio->GetMasterVolume() : 0.0f);
    WriteSettingToBuffer(pBuffer, iSize, pAudio ? pAudio->GetVoiceVolume() : 0.0f);
    WriteSettingToBuffer(pBuffer, iSize, pAudio ? pAudio->GetEffectsVolume() : 0.0f);
    WriteSettingToBuffer(pBuffer, iSize, pAudio ? pAudio->GetFootVolume() : 0.0f);
    WriteSettingToBuffer(pBuffer, iSize, pAudio ? pAudio->MediaGetVolume() : 0.0f);
    WriteSettingToBuffer(pBuffer, iSize, Renderer::GetGamma());
    WriteSettingToBuffer(pBuffer, iSize, fXenonVertLookSpeed.uValue.f);
    WriteSettingToBuffer(pBuffer, iSize, fXenonHorizLookSpeed.uValue.f);
    WriteSettingToBuffer(pBuffer, iSize, bInvertYValues.uValue.b);
    WriteSettingToBuffer(pBuffer, iSize, g_bXenonVibration);
    {
        XProfileControlMap kControls;
        WriteSettingToBuffer(pBuffer, iSize, kControls.pData, kControls.iSize);
        if (iSize == 0x3B)
        {
            XUSER_PROFILE_SETTING kSetting;
            memset(&kSetting, 0, sizeof(kSetting));
            kSetting.data.type = XUSER_DATA_TYPE_BINARY;
            kSetting.dwSettingId = XPROFILE_TITLE_SPECIFIC1;
            kSetting.data.binary.cbData = iSize;
            kSetting.data.binary.pbData = (BYTE*)pSettingsBuffer;
            XUserWriteProfileSettings(uiActivePlayer, 1, &kSetting, 0);
        }
        if (pSettingsBuffer)
            delete[] pSettingsBuffer;
        pSettingsBuffer = 0;
        bSettingsChanged = false;
        Tile* pMessage = (Tile*)Tile::GetMenuByClass(Interface::eMessageMenu);
        if (pMessage)
            delete pMessage;
    }
}
extern SettingT<GameSettingCollection> fDifficultyMinValue;
extern SettingT<GameSettingCollection> fDifficultyMaxValue;

// Applies the game options packed by SaveSettings; a bare 0x50 byte block is the old pad control map.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82123CB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::ReadSettingsFromBuffer(const char* apBuffer, UInt32 auiSize)
{
    if (auiSize == 0x50)
    {
        UInt8 acMap[40][2];
        memcpy(acMap, apBuffer, sizeof(acMap));
        XProfileControlMap kControls;
        SInt32 j = 0;
        for (SInt32 i = 0; i < 40 && j < kControls.iSize; i++)
        {
            if (Controls::IsMappableAction(i))
                kControls.pData[j++] = acMap[i][0];
        }
        return;
    }
    if (auiSize < 4)
        return;
    const char* p = apBuffer;
    SInt32 iVersion;
    ReadSettingFromBuffer(p, iVersion);
    if (!(iVersion == 5 && auiSize == 0x3B) && !(iVersion == 2 && auiSize == 0x7A) && !(iVersion == 3 && auiSize == 0x35)
        && !(iVersion == 4 && auiSize == 0x37))
        return;
    float fValue;
    ReadSettingFromBuffer(p, fValue);
    pPlayer->SetDifficultyLevel(fValue);
    ReadSettingFromBuffer(p, bGeneralSubtitles.uValue.b);
    ReadSettingFromBuffer(p, bDialogueSubtitles.uValue.b);
    ReadSettingFromBuffer(p, bCrossHair.uValue.b);
    ReadSettingFromBuffer(p, bSaveOnRest.uValue.b);
    ReadSettingFromBuffer(p, bSaveOnWait.uValue.b);
    ReadSettingFromBuffer(p, bSaveOnTravel.uValue.b);
    AudioManager* pAudio = appMain->GetAudioManager();
    ReadSettingFromBuffer(p, fValue);
    if (pAudio)
        pAudio->SetMasterVolume(fValue);
    ReadSettingFromBuffer(p, fValue);
    if (pAudio)
        pAudio->SetVoiceVolume(fValue);
    ReadSettingFromBuffer(p, fValue);
    if (pAudio)
        pAudio->SetEffectsVolume(fValue);
    ReadSettingFromBuffer(p, fValue);
    if (pAudio)
        pAudio->SetFootVolume(fValue);
    ReadSettingFromBuffer(p, fValue);
    if (pAudio)
        pAudio->MediaSetVolume(fValue, true);
    if (iVersion >= 5)
    {
        ReadSettingFromBuffer(p, fValue);
        Renderer::SetGamma(fValue);
    }
    ReadSettingFromBuffer(p, fXenonVertLookSpeed.uValue.f);
    ReadSettingFromBuffer(p, fXenonHorizLookSpeed.uValue.f);
    if (iVersion >= 4)
    {
        ReadSettingFromBuffer(p, bInvertYValues.uValue.b);
        ReadSettingFromBuffer(p, g_bXenonVibration);
    }
    if (iVersion == 2)
    {
        UInt8 acMap[40][2];
        memcpy(acMap, p, sizeof(acMap));
        XProfileControlMap kControls;
        SInt32 j = 0;
        for (SInt32 i = 0; i < 40 && j < kControls.iSize; i++)
        {
            if (Controls::IsMappableAction(i))
                kControls.pData[j++] = acMap[i][0];
        }
    }
    else
    {
        XProfileControlMap kControls;
        memcpy(kControls.pData, p, kControls.iSize);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82122640 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::ReadProfileSettings()
{
    if (!IsActivePlayerSignedIn())
        return;
    DWORD adwIDs[7] = {XPROFILE_GAMER_YAXIS_INVERSION, XPROFILE_OPTION_CONTROLLER_VIBRATION, XPROFILE_OPTION_VOICE_VOLUME,
        XPROFILE_GAMER_DIFFICULTY, XPROFILE_GAMER_CONTROL_SENSITIVITY, XPROFILE_GAMER_ACTION_MOVEMENT_CONTROL,
        XPROFILE_TITLE_SPECIFIC1};
    DWORD dwSize = 0;
    if (XUserReadProfileSettings(0, uiActivePlayer, 7, adwIDs, &dwSize, 0, 0) != ERROR_INSUFFICIENT_BUFFER)
        return;
    XUSER_READ_PROFILE_SETTING_RESULT* pResult = (XUSER_READ_PROFILE_SETTING_RESULT*)new char[dwSize];
    if (XUserReadProfileSettings(0, uiActivePlayer, 7, adwIDs, &dwSize, pResult, 0) == ERROR_SUCCESS)
    {
        SInt32 iValue = 0;
        for (UInt32 i = 0; i < pResult->dwSettingsLen; i++)
        {
            XUSER_PROFILE_SETTING& kSetting = pResult->pSettings[i];
            UInt32 uiType = kSetting.dwSettingId >> 28;
            if (uiType == XUSER_DATA_TYPE_INT32)
                iValue = kSetting.data.nData;
            else if (uiType != XUSER_DATA_TYPE_BINARY)
                iValue = 0;
            switch (kSetting.dwSettingId)
            {
            case XPROFILE_GAMER_YAXIS_INVERSION:
                bInvertYValues.uValue.b = iValue == XPROFILE_YAXIS_INVERSION_ON;
                break;
            case XPROFILE_OPTION_CONTROLLER_VIBRATION:
                g_bXenonVibration = iValue == XPROFILE_CONTROLLER_VIBRATION_ON;
                break;
            case XPROFILE_GAMER_DIFFICULTY:
                if (iValue == XPROFILE_GAMER_DIFFICULTY_NORMAL)
                    pPlayer->SetDifficultyLevel(fDifficultyMinValue.uValue.f
                        + (fDifficultyMaxValue.uValue.f - fDifficultyMinValue.uValue.f) * 0.5f);
                else if (iValue == XPROFILE_GAMER_DIFFICULTY_EASY)
                    pPlayer->SetDifficultyLevel(fDifficultyMinValue.uValue.f
                        + (fDifficultyMaxValue.uValue.f - fDifficultyMinValue.uValue.f) * 0.15f);
                else if (iValue == XPROFILE_GAMER_DIFFICULTY_HARD)
                    pPlayer->SetDifficultyLevel(fDifficultyMinValue.uValue.f
                        + (fDifficultyMaxValue.uValue.f - fDifficultyMinValue.uValue.f) * 0.85f);
                break;
            case XPROFILE_GAMER_CONTROL_SENSITIVITY:
                if (iValue == XPROFILE_CONTROL_SENSITIVITY_MEDIUM)
                {
                    fXenonVertLookSpeed.uValue.f = 1200.0f;
                    fXenonHorizLookSpeed.uValue.f = 1500.0f;
                }
                else if (iValue == XPROFILE_CONTROL_SENSITIVITY_LOW)
                {
                    fXenonVertLookSpeed.uValue.f = 600.0f;
                    fXenonHorizLookSpeed.uValue.f = 900.0f;
                }
                else if (iValue == XPROFILE_CONTROL_SENSITIVITY_HIGH)
                {
                    fXenonVertLookSpeed.uValue.f = 1500.0f;
                    fXenonHorizLookSpeed.uValue.f = 1800.0f;
                }
                break;
            case XPROFILE_GAMER_ACTION_MOVEMENT_CONTROL:
            {
                Controls* pControls = appMain->GetControls();
                if (iValue == XPROFILE_ACTION_MOVEMENT_CONTROL_L_THUMBSTICK)
                {
                    Controls::cPadControlMap[2][0] = 0x17;
                    Controls::cPadControlMap[3][0] = 0x16;
                    Controls::cPadControlMap[0][0] = 0x13;
                    Controls::cPadControlMap[1][0] = 0x14;
                    Controls::cPadControlMap[0x21][0] = 0x1D;
                    Controls::cPadControlMap[0x22][0] = 0x1C;
                    Controls::cPadControlMap[0x1F][0] = 0x19;
                    Controls::cPadControlMap[0x20][0] = 0x1A;
                    pControls->bLeftStickMovement = true;
                }
                else if (iValue == XPROFILE_ACTION_MOVEMENT_CONTROL_R_THUMBSTICK)
                {
                    Controls::cPadControlMap[2][0] = 0x1D;
                    Controls::cPadControlMap[3][0] = 0x1C;
                    Controls::cPadControlMap[0][0] = 0x19;
                    Controls::cPadControlMap[1][0] = 0x1A;
                    Controls::cPadControlMap[0x21][0] = 0x17;
                    Controls::cPadControlMap[0x22][0] = 0x16;
                    Controls::cPadControlMap[0x1F][0] = 0x13;
                    Controls::cPadControlMap[0x20][0] = 0x14;
                    pControls->bLeftStickMovement = false;
                }
                break;
            }
            case XPROFILE_TITLE_SPECIFIC1:
                if (kSetting.source == XSOURCE_TITLE)
                    ReadSettingsFromBuffer((const char*)kSetting.data.binary.pbData, kSetting.data.binary.cbData);
                break;
            }
        }
    }
    delete[] (char*)pResult;
}

// Finishes the pending achievement write, otherwise refreshes the rich presence and starts writing the queued
// achievements.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82123060 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::Update()
{
    if (bWritePending)
    {
        if (!XHasOverlappedIoCompleted(&kOverlapped))
            return;
        XGetOverlappedExtendedError(&kOverlapped);
        bWritePending = false;
        if (pSettingsBuffer)
        {
            delete[] pSettingsBuffer;
            pSettingsBuffer = 0;
        }
        return;
    }
    UpdateRichPresence();
    if (IsActivePlayerSignedIn() && uiAchievementCount && !bWritePending)
    {
        memset(&kOverlapped, 0, sizeof(kOverlapped));
        if (XUserWriteAchievements(uiAchievementCount, aAchievements, &kOverlapped) == ERROR_IO_PENDING)
        {
            uiAchievementCount = 0;
            bWritePending = true;
        }
    }
}

// GLOBAL PC1.2.1 ? XB1.2.1 0x82A6FDCC PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> bXenonLoadDownloadedContent("bXenonLoadDownloadedContent:Online", true);
// GLOBAL PC1.2.1 ? XB1.2.1 0x82AF115E PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool g_bDownloadedContentEnumerated;
extern SettingT<GameSettingCollection> sLoadingContentMessage;

// Orders the downloaded files by time.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82123CA8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static int CompareFileData(FileData* apA, FileData* apB)
{
    return CompareFileTime(&apA->FileTime, &apB->FileTime);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82123150 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::Unk_82123150(bool abShowMessage)
{
    bool bMessageShown = false;
    m_iNumCorruptContent = 0;
    if (!bXenonLoadDownloadedContent.uValue.b)
        return;
    TESSaveLoadGame::Unk_8218D298(4, 0);
    ContentList*& rpList = g_kContentCreateError.pContentList;
    m_iNumDownloadedContent = rpList ? rpList->uiCount : 0;
    m_pContentArray = new XCONTENT_DATA*[m_iNumDownloadedContent];
    memset(m_pContentArray, 0, m_iNumDownloadedContent * sizeof(XCONTENT_DATA*));
    for (SInt32 i = 0; i < m_iNumDownloadedContent; i++)
    {
        XCONTENT_DATA kContent;
        memcpy(&kContent, &rpList->pContent[i], sizeof(XCONTENT_DATA));
        char acDrive[0x104];
        sprintf(acDrive, "%s%i", "Downloads", i);
        DWORD dwResult = XContentCreate(uiActivePlayer, acDrive, &kContent, XCONTENTFLAG_OPENEXISTING, 0, 0, 0);
        if (!dwResult)
        {
            if (!bMessageShown && abShowMessage)
            {
                Interface::CreateMessageMenu(sLoadingContentMessage.uValue.str, 0, 0, 0, (const char*)0);
                while (!Interface::AllowFileCaching())
                {
                    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
                        InterfaceManager::Instance(false, true)->PreIdleStuff();
                    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
                        InterfaceManager::Instance(false, true)->PostIdleStuff();
                    appMain->Swap();
                }
                bMessageShown = true;
                SetDeviceThreadMode(0);
            }
            bool bDuplicate = false;
            char acName[0x80];
            char acOther[0x80];
            WIN32_FIND_DATA kFind;
            char acSearch[0x104];
            char acLine[0x208];
            for (SInt32 j = 0; j < i; j++)
            {
                if (!m_pContentArray[j])
                    continue;
                wcstombs(acName, kContent.szDisplayName, 0x80);
                wcstombs(acOther, m_pContentArray[j]->szDisplayName, 0x80);
                if (!strcoll(acName, acOther))
                {
                    XContentClose(acDrive, 0);
                    bDuplicate = true;
                    break;
                }
            }
            if (bDuplicate)
                continue;
            m_pContentArray[i] = new XCONTENT_DATA;
            memcpy(m_pContentArray[i], &kContent, sizeof(XCONTENT_DATA));
            char acInfoPath[0x104];
            sprintf(acInfoPath, "%s:\\%s", acDrive, "ContentFileInfo.txt");
            BSFile* pFile = new BSFile(acInfoPath, NiFile::READ_ONLY, 0x2800, false, 0);
            if (_access(acInfoPath, 0) != -1 && pFile && pFile->Open(false, false))
            {
                UInt32 uiLine = 0;
                FileData* pData = 0;
                while (pFile->GetLine(acLine, sizeof(acLine), '\r'))
                {
                    char cNewLine;
                    NiStreamLoadBinary(*pFile, cNewLine);
                    if (uiLine == 0)
                    {
                        pData = new FileData;
                        pData->pFilename = new char[strlen(acDrive) + strlen(acLine) + 3];
                        pData->pContentData = m_pContentArray[i];
                        strcpy(pData->pFilename, acDrive);
                        strcat(pData->pFilename, ":\\");
                        strcat(pData->pFilename, acLine);
                    }
                    else if (uiLine == 1)
                    {
                        SInt32 aiTime[6] = {0};
                        char* pToken = strtok(acLine, " /:");
                        for (UInt32 k = 0; k < 6; k++)
                        {
                            if (pToken)
                            {
                                aiTime[k] = atoi(pToken);
                                pToken = strtok(0, " /:");
                            }
                        }
                        SYSTEMTIME kTime;
                        kTime.wYear = aiTime[2];
                        kTime.wMonth = aiTime[0];
                        kTime.wDayOfWeek = 0;
                        kTime.wDay = aiTime[1];
                        kTime.wHour = aiTime[3];
                        kTime.wMinute = aiTime[4];
                        kTime.wSecond = aiTime[5];
                        kTime.wMilliseconds = 0;
                        SystemTimeToFileTime(&kTime, &pData->FileTime);
                    }
                    else if (uiLine == 2)
                        pData->iFlags = atoi(acLine);
                    if (++uiLine >= 3)
                    {
                        m_DownloadedContent.Insert(pData, CompareFileData);
                        pData = 0;
                        uiLine = 0;
                    }
                }
            }
            else
            {
                strcpy(acSearch, acDrive);
                strcat(acSearch, ":\\*.*");
                HANDLE hFind = FindFirstFile(acSearch, &kFind);
                if (hFind != INVALID_HANDLE_VALUE)
                {
                    do
                    {
                        FileData* pData = new FileData;
                        pData->pFilename = new char[strlen(kFind.cFileName) + strlen(acDrive) + 3];
                        strcpy(pData->pFilename, acDrive);
                        strcat(pData->pFilename, ":\\");
                        strcat(pData->pFilename, kFind.cFileName);
                        pData->FileTime.dwLowDateTime = 0;
                        pData->FileTime.dwHighDateTime = 0;
                        pData->iFlags = 0;
                        pData->pContentData = m_pContentArray[i];
                        m_DownloadedContent.Insert(pData, CompareFileData);
                    } while (FindNextFile(hFind, &kFind));
                    FindClose(hFind);
                }
            }
            if (pFile)
                delete pFile;
        }
        else if (dwResult != ERROR_ACCESS_DENIED)
            m_iNumCorruptContent++;
    }
    for (BSSimpleList<FileData*>* pNode = &m_DownloadedContent; pNode; pNode = pNode->m_pkNext)
    {
        FileData* pData = pNode->m_item;
        if (!pData)
            break;
        if (pData->pFilename && !_stricmp(pData->pFilename + strlen(pData->pFilename) - 3, "bsa"))
        {
            Archive* pArchive = ArchiveManager::OpenArchive(pData->pFilename, 0, pData->iFlags & 1);
            if (pArchive)
                pArchive->SetDevice(*pData->pContentData);
        }
    }
    if (rpList)
        delete rpList;
    rpList = 0;
    g_bDownloadedContentEnumerated = true;
}
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82123A58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamerProfile::Unk_82123A58(bool abArg)
{
    for (BSSimpleList<FileData*>* pNode = &m_DownloadedContent; pNode && !pNode->IsEmpty(); pNode = pNode->m_pkNext)
    {
        FileData* pData = pNode->m_item;
        UInt32 uiLength = strlen(pData->pFilename);
        if (!_stricmp(pData->pFilename + uiLength - 3, "bsa"))
            ArchiveManager::Unk_82141AB8(pData->pFilename);
        else if (!_stricmp(pData->pFilename + uiLength - 3, "esp") || !_stricmp(pData->pFilename + uiLength - 3, "esm"))
        {
            char acName[0x104];
            strcpy(acName, strrchr(pData->pFilename, '\\') + 1);
            pDataHandler->Unk_82168260(pDataHandler->GetListFile(acName));
        }
        if (pData->pFilename)
            delete[] pData->pFilename;
        delete pData;
    }
    m_DownloadedContent.RemoveAll();
    if (m_pContentArray)
    {
        for (SInt32 i = 0; i < m_iNumDownloadedContent; i++)
        {
            if (m_pContentArray[i])
                delete m_pContentArray[i];
            char acDrive[0x104];
            sprintf(acDrive, "%s%i", "Downloads", i);
            XContentClose(acDrive, 0);
        }
        if (m_pContentArray)
            delete[] m_pContentArray;
        m_pContentArray = 0;
    }
    m_iNumDownloadedContent = 0;
}
#endif
