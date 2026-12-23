// Mod Organizer 2's mods on Windows, as on Linux: when the launcher names a mod list in VIBLIVION_MODS, Data is the
// game's folder with each mod's folder laid over it (Port/Posix/ModFolders.cpp). The game's file calls reach it here:
// at startup the program's own imports of kernel32's file functions are pointed at these, which map Data paths to
// the mod that has each file, send new and changed files to MO2's overwrite folder, and send Oblivion.ini,
// Plugins.txt and saves to the profile's. The program's statically linked C runtime (fopen, _access, _stat) imports
// the same functions, so it follows too. System DLLs keep their own imports and see the real folders.
#if defined(_WIN32) && defined(VIBLIVION)

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "Port/Posix/ModFolders.h"
#include <mutex>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <wctype.h>
#include <unordered_set>
#include <vector>

namespace mods = port::mods;

namespace
{
// ---------------------------------------------------------------------------------------------------------------------
// Text: the game's narrow paths are in the system code page; ModFolders works in UTF-8.

std::string Utf8(const wchar_t* ap)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, ap, -1, 0, 0, 0, 0);
    std::string k(n > 0 ? n - 1 : 0, '\0');
    if (n > 1)
        WideCharToMultiByte(CP_UTF8, 0, ap, -1, &k[0], n, 0, 0);
    return k;
}

std::wstring FromCodePage(const char* ap, UINT auiPage)
{
    int n = MultiByteToWideChar(auiPage, 0, ap, -1, 0, 0);
    std::wstring k(n > 0 ? n - 1 : 0, L'\0');
    if (n > 1)
        MultiByteToWideChar(auiPage, 0, ap, -1, &k[0], n);
    return k;
}

std::string Utf8(const char* ap) { return Utf8(FromCodePage(ap, CP_ACP).c_str()); }

// A real path for the W functions: backslashes, as some of them want.
std::wstring Real(const std::string& ak)
{
    std::wstring k = FromCodePage(ak.c_str(), CP_UTF8);
    for (wchar_t& c : k)
        if (c == L'/')
            c = L'\\';
    return k;
}

std::string RealNarrow(const std::string& ak)
{
    std::wstring k = Real(ak);
    int n = WideCharToMultiByte(CP_ACP, 0, k.c_str(), -1, 0, 0, 0, 0);
    std::string kOut(n > 0 ? n - 1 : 0, '\0');
    if (n > 1)
        WideCharToMultiByte(CP_ACP, 0, k.c_str(), -1, &kOut[0], n, 0, 0);
    return kOut;
}

// ---------------------------------------------------------------------------------------------------------------------
// kernel32's own functions, taken by name so that calls from here never come back to the hooks.

struct
{
    decltype(&CreateFileA) pCreateFileA;
    decltype(&CreateFileW) pCreateFileW;
    decltype(&GetFileAttributesA) pGetFileAttributesA;
    decltype(&GetFileAttributesW) pGetFileAttributesW;
    decltype(&GetFileAttributesExA) pGetFileAttributesExA;
    decltype(&GetFileAttributesExW) pGetFileAttributesExW;
    decltype(&FindFirstFileExA) pFindFirstFileExA;
    decltype(&FindFirstFileExW) pFindFirstFileExW;
    decltype(&FindNextFileA) pFindNextFileA;
    decltype(&FindNextFileW) pFindNextFileW;
    decltype(&FindClose) pFindClose;
    decltype(&DeleteFileA) pDeleteFileA;
    decltype(&DeleteFileW) pDeleteFileW;
    decltype(&CreateDirectoryA) pCreateDirectoryA;
    decltype(&CreateDirectoryW) pCreateDirectoryW;
    decltype(&RemoveDirectoryA) pRemoveDirectoryA;
    decltype(&RemoveDirectoryW) pRemoveDirectoryW;
    decltype(&MoveFileExA) pMoveFileExA;
    decltype(&MoveFileExW) pMoveFileExW;
    decltype(&CopyFileA) pCopyFileA;
    decltype(&CopyFileW) pCopyFileW;
    decltype(&GetPrivateProfileStringA) pGetPrivateProfileStringA;
    decltype(&GetPrivateProfileIntA) pGetPrivateProfileIntA;
    decltype(&GetPrivateProfileSectionA) pGetPrivateProfileSectionA;
    decltype(&GetPrivateProfileSectionNamesA) pGetPrivateProfileSectionNamesA;
    decltype(&WritePrivateProfileStringA) pWritePrivateProfileStringA;
    decltype(&WritePrivateProfileSectionA) pWritePrivateProfileSectionA;
} g_kReal;

// ---------------------------------------------------------------------------------------------------------------------
// Paths

enum class Use
{
    READ,
    WRITE,  // made or replaced
    CHANGE  // written with the old contents kept
};

// The real path for a game path when it isn't the path as given. arRelative: what follows Data, for a path in Data.
bool Map(const std::string& akPath, Use aeUse, std::string& arReal, std::string* apRelative = 0)
{
    if (akPath.empty())
        return false;
    if (mods::Redirect(akPath, arReal))
        return true;
    std::string kRelative;
    if (!mods::Relative(akPath, kRelative))
        return false;
    if (apRelative)
        *apRelative = kRelative;
    if (aeUse != Use::READ && !kRelative.empty())
    {
        arReal = mods::ForWriting(kRelative, aeUse == Use::CHANGE);
        return true;
    }
    mods::Entry kEntry;
    if (mods::Find(kRelative, kEntry))
        arReal = kEntry.kReal;
    else
    {
        mods::Find(std::string(), kEntry);  // missing: where the game's own Data would have it
        arReal = kEntry.kReal + "/" + kRelative;
    }
    return true;
}

void SetTime(const std::string& akRelative, FILETIME& arTime)
{
    mods::Entry kEntry;
    time_t iSeconds;
    if (!mods::Find(akRelative, kEntry) || !mods::ReportTime(akRelative, kEntry, iSeconds))
        return;
    unsigned long long u = ((unsigned long long)iSeconds + 11644473600ULL) * 10000000ULL;
    arTime.dwLowDateTime = (DWORD)u;
    arTime.dwHighDateTime = (DWORD)(u >> 32);
}

// ---------------------------------------------------------------------------------------------------------------------
// Opening, attributes, changes

bool Writes(DWORD auiAccess, DWORD auiDisposition)
{
    return (auiAccess & (GENERIC_WRITE | GENERIC_ALL | FILE_WRITE_DATA | FILE_APPEND_DATA)) ||
           auiDisposition == CREATE_ALWAYS || auiDisposition == CREATE_NEW || auiDisposition == TRUNCATE_EXISTING;
}

HANDLE Open(const std::string& akPath, DWORD auiAccess, DWORD auiShare, LPSECURITY_ATTRIBUTES apSecurity,
            DWORD auiDisposition, DWORD auiFlags, HANDLE ahTemplate, bool& arHandled)
{
    const bool bWrites = Writes(auiAccess, auiDisposition);
    const bool bKeep = auiDisposition == OPEN_EXISTING || auiDisposition == OPEN_ALWAYS;
    std::string kReal, kRelative;
    arHandled = Map(akPath, bWrites ? (bKeep ? Use::CHANGE : Use::WRITE) : Use::READ, kReal, &kRelative);
    if (!arHandled)
        return INVALID_HANDLE_VALUE;
    HANDLE h = g_kReal.pCreateFileW(Real(kReal).c_str(), auiAccess, auiShare, apSecurity, auiDisposition, auiFlags,
                                    ahTemplate);
    if (h != INVALID_HANDLE_VALUE && bWrites && !kRelative.empty())
        mods::Changed(kRelative);
    return h;
}

HANDLE WINAPI HookCreateFileA(LPCSTR apPath, DWORD a, DWORD b, LPSECURITY_ATTRIBUTES c, DWORD d, DWORD e, HANDLE f)
{
    bool bHandled = false;
    HANDLE h = apPath ? Open(Utf8(apPath), a, b, c, d, e, f, bHandled) : INVALID_HANDLE_VALUE;
    return bHandled ? h : g_kReal.pCreateFileA(apPath, a, b, c, d, e, f);
}

HANDLE WINAPI HookCreateFileW(LPCWSTR apPath, DWORD a, DWORD b, LPSECURITY_ATTRIBUTES c, DWORD d, DWORD e, HANDLE f)
{
    bool bHandled = false;
    HANDLE h = apPath ? Open(Utf8(apPath), a, b, c, d, e, f, bHandled) : INVALID_HANDLE_VALUE;
    return bHandled ? h : g_kReal.pCreateFileW(apPath, a, b, c, d, e, f);
}

DWORD WINAPI HookGetFileAttributesA(LPCSTR apPath)
{
    std::string kReal;
    return apPath && Map(Utf8(apPath), Use::READ, kReal) ? g_kReal.pGetFileAttributesW(Real(kReal).c_str())
                                                         : g_kReal.pGetFileAttributesA(apPath);
}

DWORD WINAPI HookGetFileAttributesW(LPCWSTR apPath)
{
    std::string kReal;
    return apPath && Map(Utf8(apPath), Use::READ, kReal) ? g_kReal.pGetFileAttributesW(Real(kReal).c_str())
                                                         : g_kReal.pGetFileAttributesW(apPath);
}

BOOL Attributes(const std::string& akPath, GET_FILEEX_INFO_LEVELS aeLevel, LPVOID apInfo, bool& arHandled)
{
    std::string kReal, kRelative;
    arHandled = Map(akPath, Use::READ, kReal, &kRelative);
    if (!arHandled)
        return FALSE;
    BOOL b = g_kReal.pGetFileAttributesExW(Real(kReal).c_str(), aeLevel, apInfo);
    if (b && aeLevel == GetFileExInfoStandard && !kRelative.empty())
        SetTime(kRelative, ((WIN32_FILE_ATTRIBUTE_DATA*)apInfo)->ftLastWriteTime);
    return b;
}

BOOL WINAPI HookGetFileAttributesExA(LPCSTR apPath, GET_FILEEX_INFO_LEVELS aeLevel, LPVOID apInfo)
{
    bool bHandled = false;
    BOOL b = apPath ? Attributes(Utf8(apPath), aeLevel, apInfo, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pGetFileAttributesExA(apPath, aeLevel, apInfo);
}

BOOL WINAPI HookGetFileAttributesExW(LPCWSTR apPath, GET_FILEEX_INFO_LEVELS aeLevel, LPVOID apInfo)
{
    bool bHandled = false;
    BOOL b = apPath ? Attributes(Utf8(apPath), aeLevel, apInfo, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pGetFileAttributesExW(apPath, aeLevel, apInfo);
}

// Deleting: a mod's own files stay as installed.
BOOL Remove(const std::string& akPath, bool abFolder, bool& arHandled)
{
    std::string kReal, kRelative;
    arHandled = Map(akPath, Use::READ, kReal, &kRelative);
    if (!arHandled)
        return FALSE;
    if (!kRelative.empty() && !mods::MayDelete(kRelative))
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return FALSE;
    }
    BOOL b = abFolder ? g_kReal.pRemoveDirectoryW(Real(kReal).c_str()) : g_kReal.pDeleteFileW(Real(kReal).c_str());
    if (b && !kRelative.empty())
        mods::Changed(kRelative);
    return b;
}

BOOL WINAPI HookDeleteFileA(LPCSTR apPath)
{
    bool bHandled = false;
    BOOL b = apPath ? Remove(Utf8(apPath), false, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pDeleteFileA(apPath);
}

BOOL WINAPI HookDeleteFileW(LPCWSTR apPath)
{
    bool bHandled = false;
    BOOL b = apPath ? Remove(Utf8(apPath), false, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pDeleteFileW(apPath);
}

BOOL WINAPI HookRemoveDirectoryA(LPCSTR apPath)
{
    bool bHandled = false;
    BOOL b = apPath ? Remove(Utf8(apPath), true, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pRemoveDirectoryA(apPath);
}

BOOL WINAPI HookRemoveDirectoryW(LPCWSTR apPath)
{
    bool bHandled = false;
    BOOL b = apPath ? Remove(Utf8(apPath), true, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pRemoveDirectoryW(apPath);
}

BOOL MakeFolder(const std::string& akPath, LPSECURITY_ATTRIBUTES apSecurity, bool& arHandled)
{
    std::string kReal, kRelative;
    arHandled = Map(akPath, Use::WRITE, kReal, &kRelative);
    if (!arHandled)
        return FALSE;
    BOOL b = g_kReal.pCreateDirectoryW(Real(kReal).c_str(), apSecurity);
    if (b && !kRelative.empty())
        mods::Changed(kRelative);
    return b;
}

BOOL WINAPI HookCreateDirectoryA(LPCSTR apPath, LPSECURITY_ATTRIBUTES apSecurity)
{
    bool bHandled = false;
    BOOL b = apPath ? MakeFolder(Utf8(apPath), apSecurity, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pCreateDirectoryA(apPath, apSecurity);
}

BOOL WINAPI HookCreateDirectoryW(LPCWSTR apPath, LPSECURITY_ATTRIBUTES apSecurity)
{
    bool bHandled = false;
    BOOL b = apPath ? MakeFolder(Utf8(apPath), apSecurity, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pCreateDirectoryW(apPath, apSecurity);
}

// Moving or copying: the source as read, the destination as written. abMove: the source goes.
BOOL Transfer(const std::string& akFrom, const std::string& akTo, bool abMove, DWORD auiFlags, BOOL abFailIfExists,
              bool& arHandled)
{
    std::string kFrom, kTo, kFromRelative, kToRelative;
    bool bFrom = Map(akFrom, Use::READ, kFrom, &kFromRelative);
    bool bTo = Map(akTo, Use::WRITE, kTo, &kToRelative);
    arHandled = bFrom || bTo;
    if (!arHandled)
        return FALSE;
    if (!bFrom)
        kFrom = akFrom;
    if (!bTo)
        kTo = akTo;
    if (abMove && !kFromRelative.empty() && !mods::MayDelete(kFromRelative))
    {
        SetLastError(ERROR_ACCESS_DENIED);
        return FALSE;
    }
    BOOL b = abMove ? g_kReal.pMoveFileExW(Real(kFrom).c_str(), Real(kTo).c_str(), auiFlags | MOVEFILE_COPY_ALLOWED)
                    : g_kReal.pCopyFileW(Real(kFrom).c_str(), Real(kTo).c_str(), abFailIfExists);
    if (b && abMove && !kFromRelative.empty())
        mods::Changed(kFromRelative);
    if (b && !kToRelative.empty())
        mods::Changed(kToRelative);
    return b;
}

BOOL WINAPI HookMoveFileExA(LPCSTR apFrom, LPCSTR apTo, DWORD auiFlags)
{
    bool bHandled = false;
    BOOL b = apFrom && apTo ? Transfer(Utf8(apFrom), Utf8(apTo), true, auiFlags, FALSE, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pMoveFileExA(apFrom, apTo, auiFlags);
}

BOOL WINAPI HookMoveFileExW(LPCWSTR apFrom, LPCWSTR apTo, DWORD auiFlags)
{
    bool bHandled = false;
    BOOL b = apFrom && apTo ? Transfer(Utf8(apFrom), Utf8(apTo), true, auiFlags, FALSE, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pMoveFileExW(apFrom, apTo, auiFlags);
}

BOOL WINAPI HookMoveFileA(LPCSTR apFrom, LPCSTR apTo) { return HookMoveFileExA(apFrom, apTo, MOVEFILE_COPY_ALLOWED); }
BOOL WINAPI HookMoveFileW(LPCWSTR apFrom, LPCWSTR apTo) { return HookMoveFileExW(apFrom, apTo, MOVEFILE_COPY_ALLOWED); }

BOOL WINAPI HookCopyFileA(LPCSTR apFrom, LPCSTR apTo, BOOL abFailIfExists)
{
    bool bHandled = false;
    BOOL b = apFrom && apTo ? Transfer(Utf8(apFrom), Utf8(apTo), false, 0, abFailIfExists, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pCopyFileA(apFrom, apTo, abFailIfExists);
}

BOOL WINAPI HookCopyFileW(LPCWSTR apFrom, LPCWSTR apTo, BOOL abFailIfExists)
{
    bool bHandled = false;
    BOOL b = apFrom && apTo ? Transfer(Utf8(apFrom), Utf8(apTo), false, 0, abFailIfExists, bHandled) : FALSE;
    return bHandled ? b : g_kReal.pCopyFileW(apFrom, apTo, abFailIfExists);
}

// ---------------------------------------------------------------------------------------------------------------------
// Listing folders in Data: the merged folder, with the times the game should see.

struct Search
{
    std::vector<WIN32_FIND_DATAW> kItems;
    size_t uiNext = 0;
};
std::mutex g_kSearchLock;
std::unordered_set<HANDLE>* g_pSearches;

bool Ours(HANDLE h)
{
    std::lock_guard<std::mutex> kGuard(g_kSearchLock);
    return g_pSearches->count(h) != 0;
}

// Windows' matching of * and ?, without case; "*.*" is everything.
bool Matches(const wchar_t* apPattern, const wchar_t* apName)
{
    if (!wcscmp(apPattern, L"*.*"))
        return true;
    const wchar_t *pStar = 0, *pAfter = 0;
    while (*apName)
    {
        if (*apPattern == L'*')
        {
            pStar = apPattern++;
            pAfter = apName;
        }
        else if (*apPattern == L'?' || towlower(*apPattern) == towlower(*apName))
        {
            ++apPattern;
            ++apName;
        }
        else if (pStar)
        {
            apPattern = pStar + 1;
            apName = ++pAfter;
        }
        else
            return false;
    }
    while (*apPattern == L'*')
        ++apPattern;
    return !*apPattern;
}

void Fill(const mods::Entry& akEntry, const std::string& akRelative, WIN32_FIND_DATAW& arData)
{
    memset(&arData, 0, sizeof(arData));
    WIN32_FILE_ATTRIBUTE_DATA kInfo;
    if (g_kReal.pGetFileAttributesExW(Real(akEntry.kReal).c_str(), GetFileExInfoStandard, &kInfo))
    {
        arData.dwFileAttributes = kInfo.dwFileAttributes;
        arData.ftCreationTime = kInfo.ftCreationTime;
        arData.ftLastAccessTime = kInfo.ftLastAccessTime;
        arData.ftLastWriteTime = kInfo.ftLastWriteTime;
        arData.nFileSizeHigh = kInfo.nFileSizeHigh;
        arData.nFileSizeLow = kInfo.nFileSizeLow;
    }
    else
        arData.dwFileAttributes = akEntry.ucType == DT_DIR ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_ARCHIVE;
    std::wstring kName = FromCodePage(akEntry.kName.c_str(), CP_UTF8);
    memcpy(arData.cFileName, kName.c_str(), sizeof(wchar_t) * (kName.size() < MAX_PATH ? kName.size() : MAX_PATH - 1));
    SetTime(akRelative, arData.ftLastWriteTime);
}

// A search of Data, or null to leave it to Windows; arReal: where to search instead when the path was redirected.
Search* Start(const std::string& akPattern, std::string& arReal, bool& arRedirected)
{
    arRedirected = false;
    if (mods::Redirect(akPattern, arReal))  // saves
    {
        arRedirected = true;
        return 0;
    }
    size_t i = akPattern.find_last_of("/\\");
    std::string kFolder = i == std::string::npos ? std::string() : akPattern.substr(0, i);
    std::string kName = i == std::string::npos ? akPattern : akPattern.substr(i + 1);
    std::string kRelative;
    Search* pSearch = 0;
    if (!kFolder.empty() && mods::Relative(kFolder, kRelative))
    {
        pSearch = new Search;
        std::vector<mods::Entry> kAll;
        if (mods::List(kRelative, kAll))
        {
            std::wstring kWide = FromCodePage(kName.c_str(), CP_UTF8);
            for (const mods::Entry& k : kAll)
                if (Matches(kWide.c_str(), FromCodePage(k.kName.c_str(), CP_UTF8).c_str()))
                {
                    pSearch->kItems.emplace_back();
                    Fill(k, kRelative.empty() ? k.kName : kRelative + "/" + k.kName, pSearch->kItems.back());
                }
        }
    }
    else if (mods::Relative(akPattern, kRelative))  // Data itself
    {
        pSearch = new Search;
        mods::Entry k;
        if (mods::Find(kRelative, k))
        {
            pSearch->kItems.emplace_back();
            Fill(k, kRelative, pSearch->kItems.back());
        }
    }
    return pSearch;
}

HANDLE Begin(Search* apSearch, WIN32_FIND_DATAW& arFirst)
{
    if (apSearch->kItems.empty())
    {
        delete apSearch;
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    arFirst = apSearch->kItems[apSearch->uiNext++];
    std::lock_guard<std::mutex> kGuard(g_kSearchLock);
    g_pSearches->insert((HANDLE)apSearch);
    return (HANDLE)apSearch;
}

void ToNarrow(const WIN32_FIND_DATAW& akWide, WIN32_FIND_DATAA& arNarrow)
{
    memset(&arNarrow, 0, sizeof(arNarrow));
    arNarrow.dwFileAttributes = akWide.dwFileAttributes;
    arNarrow.ftCreationTime = akWide.ftCreationTime;
    arNarrow.ftLastAccessTime = akWide.ftLastAccessTime;
    arNarrow.ftLastWriteTime = akWide.ftLastWriteTime;
    arNarrow.nFileSizeHigh = akWide.nFileSizeHigh;
    arNarrow.nFileSizeLow = akWide.nFileSizeLow;
    WideCharToMultiByte(CP_ACP, 0, akWide.cFileName, -1, arNarrow.cFileName, MAX_PATH, 0, 0);
}

HANDLE WINAPI HookFindFirstFileExW(LPCWSTR apPattern, FINDEX_INFO_LEVELS aeLevel, LPVOID apData,
                                   FINDEX_SEARCH_OPS aeOps, LPVOID apFilter, DWORD auiFlags)
{
    std::string kReal;
    bool bRedirected;
    Search* p = apPattern ? Start(Utf8(apPattern), kReal, bRedirected) : 0;
    if (p)
        return Begin(p, *(WIN32_FIND_DATAW*)apData);
    if (apPattern && bRedirected)
        return g_kReal.pFindFirstFileExW(Real(kReal).c_str(), aeLevel, apData, aeOps, apFilter, auiFlags);
    return g_kReal.pFindFirstFileExW(apPattern, aeLevel, apData, aeOps, apFilter, auiFlags);
}

HANDLE WINAPI HookFindFirstFileExA(LPCSTR apPattern, FINDEX_INFO_LEVELS aeLevel, LPVOID apData, FINDEX_SEARCH_OPS aeOps,
                                   LPVOID apFilter, DWORD auiFlags)
{
    std::string kReal;
    bool bRedirected;
    Search* p = apPattern ? Start(Utf8(apPattern), kReal, bRedirected) : 0;
    if (p)
    {
        WIN32_FIND_DATAW kFirst;
        HANDLE h = Begin(p, kFirst);
        if (h != INVALID_HANDLE_VALUE)
            ToNarrow(kFirst, *(WIN32_FIND_DATAA*)apData);
        return h;
    }
    if (apPattern && bRedirected)
        return g_kReal.pFindFirstFileExA(RealNarrow(kReal).c_str(), aeLevel, apData, aeOps, apFilter, auiFlags);
    return g_kReal.pFindFirstFileExA(apPattern, aeLevel, apData, aeOps, apFilter, auiFlags);
}

HANDLE WINAPI HookFindFirstFileA(LPCSTR apPattern, LPWIN32_FIND_DATAA apData)
{
    return HookFindFirstFileExA(apPattern, FindExInfoStandard, apData, FindExSearchNameMatch, 0, 0);
}

HANDLE WINAPI HookFindFirstFileW(LPCWSTR apPattern, LPWIN32_FIND_DATAW apData)
{
    return HookFindFirstFileExW(apPattern, FindExInfoStandard, apData, FindExSearchNameMatch, 0, 0);
}

bool Next(HANDLE h, WIN32_FIND_DATAW& arData)
{
    Search* p = (Search*)h;
    if (p->uiNext >= p->kItems.size())
    {
        SetLastError(ERROR_NO_MORE_FILES);
        return false;
    }
    arData = p->kItems[p->uiNext++];
    return true;
}

BOOL WINAPI HookFindNextFileA(HANDLE h, LPWIN32_FIND_DATAA apData)
{
    if (!Ours(h))
        return g_kReal.pFindNextFileA(h, apData);
    WIN32_FIND_DATAW k;
    if (!Next(h, k))
        return FALSE;
    ToNarrow(k, *apData);
    return TRUE;
}

BOOL WINAPI HookFindNextFileW(HANDLE h, LPWIN32_FIND_DATAW apData)
{
    return Ours(h) ? (BOOL)Next(h, *apData) : g_kReal.pFindNextFileW(h, apData);
}

BOOL WINAPI HookFindClose(HANDLE h)
{
    {
        std::lock_guard<std::mutex> kGuard(g_kSearchLock);
        if (!g_pSearches->erase(h))
            return g_kReal.pFindClose(h);
    }
    delete (Search*)h;
    return TRUE;
}

// ---------------------------------------------------------------------------------------------------------------------
// Oblivion.ini and other ini files: the profile's own.

std::string ProfilePath(LPCSTR apFile, Use aeUse)
{
    std::string kReal;
    return apFile && Map(Utf8(apFile), aeUse, kReal) ? RealNarrow(kReal) : std::string(apFile ? apFile : "");
}

DWORD WINAPI HookGetPrivateProfileStringA(LPCSTR a, LPCSTR b, LPCSTR c, LPSTR d, DWORD e, LPCSTR apFile)
{
    return g_kReal.pGetPrivateProfileStringA(a, b, c, d, e, apFile ? ProfilePath(apFile, Use::READ).c_str() : 0);
}

UINT WINAPI HookGetPrivateProfileIntA(LPCSTR a, LPCSTR b, INT c, LPCSTR apFile)
{
    return g_kReal.pGetPrivateProfileIntA(a, b, c, apFile ? ProfilePath(apFile, Use::READ).c_str() : 0);
}

DWORD WINAPI HookGetPrivateProfileSectionA(LPCSTR a, LPSTR b, DWORD c, LPCSTR apFile)
{
    return g_kReal.pGetPrivateProfileSectionA(a, b, c, apFile ? ProfilePath(apFile, Use::READ).c_str() : 0);
}

DWORD WINAPI HookGetPrivateProfileSectionNamesA(LPSTR a, DWORD b, LPCSTR apFile)
{
    return g_kReal.pGetPrivateProfileSectionNamesA(a, b, apFile ? ProfilePath(apFile, Use::READ).c_str() : 0);
}

BOOL WINAPI HookWritePrivateProfileStringA(LPCSTR a, LPCSTR b, LPCSTR c, LPCSTR apFile)
{
    return g_kReal.pWritePrivateProfileStringA(a, b, c, apFile ? ProfilePath(apFile, Use::CHANGE).c_str() : 0);
}

BOOL WINAPI HookWritePrivateProfileSectionA(LPCSTR a, LPCSTR b, LPCSTR apFile)
{
    return g_kReal.pWritePrivateProfileSectionA(a, b, apFile ? ProfilePath(apFile, Use::CHANGE).c_str() : 0);
}

// ---------------------------------------------------------------------------------------------------------------------
// Installing: the program's import table entries for these names point here.

struct Hook
{
    const char* pName;
    void* pHook;
    void** ppReal;
};

void Install()
{
    HMODULE hKernel = GetModuleHandleW(L"kernel32.dll");
#define HOOK(name)                                          \
    {                                                       \
        #name, (void*)&Hook##name, (void**)&g_kReal.p##name \
    }
    const Hook akHooks[] = {
        HOOK(CreateFileA),
        HOOK(CreateFileW),
        HOOK(GetFileAttributesA),
        HOOK(GetFileAttributesW),
        HOOK(GetFileAttributesExA),
        HOOK(GetFileAttributesExW),
        {"FindFirstFileA", (void*)&HookFindFirstFileA, 0},
        {"FindFirstFileW", (void*)&HookFindFirstFileW, 0},
        HOOK(FindFirstFileExA),
        HOOK(FindFirstFileExW),
        HOOK(FindNextFileA),
        HOOK(FindNextFileW),
        HOOK(FindClose),
        HOOK(DeleteFileA),
        HOOK(DeleteFileW),
        HOOK(CreateDirectoryA),
        HOOK(CreateDirectoryW),
        HOOK(RemoveDirectoryA),
        HOOK(RemoveDirectoryW),
        {"MoveFileA", (void*)&HookMoveFileA, 0},
        {"MoveFileW", (void*)&HookMoveFileW, 0},
        HOOK(MoveFileExA),
        HOOK(MoveFileExW),
        HOOK(CopyFileA),
        HOOK(CopyFileW),
        HOOK(GetPrivateProfileStringA),
        HOOK(GetPrivateProfileIntA),
        HOOK(GetPrivateProfileSectionA),
        HOOK(GetPrivateProfileSectionNamesA),
        HOOK(WritePrivateProfileStringA),
        HOOK(WritePrivateProfileSectionA),
    };
#undef HOOK
    for (const Hook& k : akHooks)
        if (k.ppReal)
            *k.ppReal = (void*)GetProcAddress(hKernel, k.pName);

    BYTE* pBase = (BYTE*)GetModuleHandleW(0);
    IMAGE_NT_HEADERS* pNt = (IMAGE_NT_HEADERS*)(pBase + ((IMAGE_DOS_HEADER*)pBase)->e_lfanew);
    const IMAGE_DATA_DIRECTORY& kDir = pNt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    int iPatched = 0;
    for (IMAGE_IMPORT_DESCRIPTOR* pImport = (IMAGE_IMPORT_DESCRIPTOR*)(pBase + kDir.VirtualAddress);
         kDir.VirtualAddress && pImport->Name; ++pImport)
    {
        if (!pImport->OriginalFirstThunk)
            continue;
        IMAGE_THUNK_DATA* pNames = (IMAGE_THUNK_DATA*)(pBase + pImport->OriginalFirstThunk);
        IMAGE_THUNK_DATA* pSlots = (IMAGE_THUNK_DATA*)(pBase + pImport->FirstThunk);
        for (; pNames->u1.AddressOfData; ++pNames, ++pSlots)
        {
            if (IMAGE_SNAP_BY_ORDINAL(pNames->u1.Ordinal))
                continue;
            const char* pName = (const char*)((IMAGE_IMPORT_BY_NAME*)(pBase + pNames->u1.AddressOfData))->Name;
            for (const Hook& k : akHooks)
                if (!strcmp(pName, k.pName))
                {
                    DWORD uiOld;
                    if (VirtualProtect(&pSlots->u1.Function, sizeof(void*), PAGE_READWRITE, &uiOld))
                    {
                        pSlots->u1.Function = (ULONG_PTR)k.pHook;
                        VirtualProtect(&pSlots->u1.Function, sizeof(void*), uiOld, &uiOld);
                        ++iPatched;
                    }
                    break;
                }
        }
    }
    char ac[96];
    _snprintf(ac, sizeof(ac), "viblivion: Mod Organizer 2 folders on, %d file calls followed\n", iPatched);
    OutputDebugStringA(ac);
    fputs(ac, stderr);
}

// Before the game's own startup code: the mod list, then the hooks.
void StartModFolders()
{
    const char* pList = getenv("VIBLIVION_MODS");
    if (!pList || !*pList)
        return;
    g_pSearches = new std::unordered_set<HANDLE>();
    if (mods::Load(pList, "Data"))
        Install();
}
}  // namespace

#pragma section(".CRT$XCC", read)
extern "C" __declspec(allocate(".CRT$XCC")) void (*g_pfnModFolders)(void) = StartModFolders;
#pragma comment(linker, "/include:g_pfnModFolders")

#endif
