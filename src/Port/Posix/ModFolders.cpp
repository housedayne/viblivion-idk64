// Data as several folders laid over each other. Each folder of the merged tree is listed when first used.
#ifndef _WIN32

#include "Port/Posix/ModFolders.h"
#include <atomic>
#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>

#undef fopen
#ifdef __APPLE__
static FILE* RealOpen(const char* apPath, const char* apMode) { return fopen(apPath, apMode); }
#else
extern "C" FILE* __real_fopen(const char* apPath, const char* apMode);
static FILE* RealOpen(const char* apPath, const char* apMode) { return __real_fopen(apPath, apMode); }
#endif

namespace port
{
namespace mods
{
struct Folder
{
    std::unordered_map<std::string, Entry> kEntries;   // by lower case name
    std::unordered_map<std::string, std::vector<std::string>> kSubfolders;   // their real folders, lowest first
};
typedef std::shared_ptr<const Folder> FolderPtr;

struct State
{
    std::vector<std::string> kRoots;   // [0] the game's Data, the last one overwrite when there is one
    std::string kOverwrite;
    std::string kDataAbsolute;         // lower case
    std::unordered_map<std::string, size_t> kOrder;
    std::string kPlugins, kIni, kSaves;
    std::string kPersonal, kLocal;     // lower case, normalized
    std::shared_timed_mutex kLock;
    std::unordered_map<std::string, FolderPtr> kFolders;   // by lower case relative path
};
static State* g_pState;   // set once at startup, before other threads

static std::string Lower(const std::string& akText)
{
    std::string k(akText);
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    return k;
}

        // Forward slashes, without empty and "." parts; false with a ".." part.
static bool Normalize(const std::string& akPath, std::string& arOut)
{
    arOut = !akPath.empty() && (akPath[0] == '/' || akPath[0] == '\\') ? "/" : "";
    for (size_t i = 0; i < akPath.size();)
    {
        size_t j = akPath.find_first_of("/\\", i);
        if (j == std::string::npos)
            j = akPath.size();
        size_t n = j - i;
        if (n == 2 && akPath[i] == '.' && akPath[i + 1] == '.')
            return false;
        if (n && !(n == 1 && akPath[i] == '.'))
        {
            if (!arOut.empty() && arOut.back() != '/')
                arOut += '/';
            arOut.append(akPath, i, n);
        }
        i = j + 1;
    }
    return true;
}

static std::string Absolute(const std::string& akPath)
{
    static const std::string* const pHere = [] {
        char ac[PATH_MAX];
        return new std::string(getcwd(ac, sizeof(ac)) ? ac : "");   // the game never changes it
    }();
    std::string k = akPath.empty() || akPath[0] != '/' ? *pHere + "/" + akPath : akPath;
    std::string kOut;
    return Normalize(k, kOut) ? kOut : k;
}

bool Active() { return g_pState != 0; }

bool Load(const char* apFile, const std::string& akDataRoot)
{
    FILE* pFile = apFile && *apFile ? RealOpen(apFile, "rb") : 0;
    if (!pFile)
        return false;
    State* p = new State;
    p->kRoots.push_back(akDataRoot);
    p->kDataAbsolute = Lower(Absolute(akDataRoot));
    std::string kLine;
    for (int c = fgetc(pFile);; c = fgetc(pFile))
    {
        if (c != '\n' && c != EOF)
        {
            kLine += (char)c;
            continue;
        }
        size_t i = kLine.find(' ');
        std::string kWord = kLine.substr(0, i), kValue = i == std::string::npos ? "" : kLine.substr(i + 1);
        if (kValue.empty())
            ;
        else if (kWord == "mod")
            p->kRoots.push_back(kValue);
        else if (kWord == "overwrite")
            p->kOverwrite = kValue;
        else if (kWord == "plugin")
            p->kOrder.emplace(Lower(kValue), p->kOrder.size());
        else if (kWord == "plugins")
            p->kPlugins = kValue;
        else if (kWord == "ini")
            p->kIni = kValue;
        else if (kWord == "saves")
            p->kSaves = kValue;
        kLine.clear();
        if (c == EOF)
            break;
    }
    fclose(pFile);
    if (!p->kOverwrite.empty())
        p->kRoots.push_back(p->kOverwrite);
    g_pState = p;
    return true;
}

void SetUserFolders(const char* apPersonal, const char* apLocal)
{
    if (!g_pState)
        return;
    std::string k;
    if (Normalize(apPersonal, k))
        g_pState->kPersonal = Lower(Absolute(k));
    if (Normalize(apLocal, k))
        g_pState->kLocal = Lower(Absolute(k));
}

// Saves, or the name MO2 puts in the ini for a profile's own, which its file system would redirect.
static bool InSaves(const std::string& akPath, const std::string& akLow, std::string& arReal)
{
    for (const char* pName : {"/saves", "/__mo_saves"})
    {
        std::string kFolder = g_pState->kPersonal + pName;
        if (akLow.compare(0, kFolder.size(), kFolder) ||
            (akLow.size() > kFolder.size() && akLow[kFolder.size()] != '/'))
            continue;
        arReal = g_pState->kSaves + akPath.substr(kFolder.size());
        return true;
    }
    return false;
}

bool Redirect(const std::string& akPath, std::string& arReal)
{
    State* p = g_pState;
    if (!p || p->kPersonal.empty())
        return false;
    std::string kPath = Absolute(akPath), kLow = Lower(kPath);
    if (!p->kIni.empty() && kLow == p->kPersonal + "/oblivion.ini")
        arReal = p->kIni;
    else if (!p->kPlugins.empty() && kLow == p->kLocal + "/plugins.txt")
        arReal = p->kPlugins;
    else if (!p->kSaves.empty() && InSaves(kPath, kLow, arReal))
        ;
    else
        return false;
    return true;
}

bool Relative(const std::string& akPath, std::string& arRelative)
{
    if (!g_pState)
        return false;
    std::string kPath;
    if (!Normalize(akPath, kPath))
        return false;
    size_t n;
    if (kPath[0] == '/')
    {
        n = g_pState->kDataAbsolute.size();
        if (Lower(kPath.substr(0, n)) != g_pState->kDataAbsolute)
            return false;
    }
    else
    {
        n = 4;
        if (strncasecmp(kPath.c_str(), "data", n))
            return false;
    }
    if (kPath.size() == n)
        arRelative.clear();
    else if (kPath[n] == '/')
        arRelative = kPath.substr(n + 1);
    else
        return false;
    return true;
}

        // One folder of the merged tree from its real folders: later ones replace files and join folders.
static FolderPtr Build(const std::vector<std::string>& akPaths, bool abTop)
{
    std::shared_ptr<Folder> pFolder = std::make_shared<Folder>();
    const std::string& rGame = g_pState->kRoots[0];
    for (const std::string& kPath : akPaths)
    {
        DIR* d = opendir(kPath.c_str());
        if (!d)
            continue;
        bool bGame =
            !kPath.compare(0, rGame.size(), rGame) && (kPath.size() == rGame.size() || kPath[rGame.size()] == '/');
        while (dirent* e = readdir(d))
        {
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
                continue;
            Entry k;
            k.kName = e->d_name;
            k.kReal = kPath + "/" + e->d_name;
            k.ucType = e->d_type;
            k.bGame = bGame;
            if (k.ucType != DT_DIR && k.ucType != DT_REG)
            {
                struct stat s;
                if (stat(k.kReal.c_str(), &s))
                    continue;
                k.ucType = S_ISDIR(s.st_mode) ? DT_DIR : DT_REG;
            }
            std::string kLow = Lower(k.kName);
            if (abTop && !bGame && kLow == "meta.ini")   // MO2's notes on the mod
                continue;
            if (k.ucType == DT_DIR)
                pFolder->kSubfolders[kLow].push_back(k.kReal);
            pFolder->kEntries[kLow] = k;
        }
        closedir(d);
    }
    return pFolder;
}

        // The merged folder at a lower case relative path, or null.
static FolderPtr Get(const std::string& akLow)
{
    State* p = g_pState;
    {
        std::shared_lock<std::shared_timed_mutex> l(p->kLock);
        auto it = p->kFolders.find(akLow);
        if (it != p->kFolders.end())
            return it->second;
    }
    FolderPtr pFolder;
    if (akLow.empty())
        pFolder = Build(p->kRoots, true);
    else
    {
        size_t i = akLow.rfind('/');
        FolderPtr pParent = Get(i == std::string::npos ? std::string() : akLow.substr(0, i));
        std::string kName = i == std::string::npos ? akLow : akLow.substr(i + 1);
        if (pParent)
        {
            auto it = pParent->kEntries.find(kName);
            if (it != pParent->kEntries.end() && it->second.ucType == DT_DIR)
            {
                pFolder = Build(pParent->kSubfolders.at(kName), false);
            }
        }
    }
    std::unique_lock<std::shared_timed_mutex> l(p->kLock);
    return p->kFolders.emplace(akLow, pFolder).first->second;
}

bool Find(const std::string& akRelative, Entry& arEntry)
{
    std::string kLow = Lower(akRelative);
    if (kLow.empty())
    {
        arEntry.kName = "Data";
        arEntry.kReal = g_pState->kRoots[0];
        arEntry.ucType = DT_DIR;
        arEntry.bGame = true;
        return true;
    }
    size_t i = kLow.rfind('/');
    FolderPtr pFolder = Get(i == std::string::npos ? std::string() : kLow.substr(0, i));
    if (!pFolder)
        return false;
    auto it = pFolder->kEntries.find(i == std::string::npos ? kLow : kLow.substr(i + 1));
    if (it == pFolder->kEntries.end())
        return false;
    arEntry = it->second;
    return true;
}

bool List(const std::string& akRelative, std::vector<Entry>& arEntries)
{
    FolderPtr pFolder = Get(Lower(akRelative));
    if (!pFolder)
        return false;
    arEntries.clear();
    for (const auto& k : pFolder->kEntries)
        arEntries.push_back(k.second);
    return true;
}

static bool InOverwrite(const Entry& akEntry)
{
    const std::string& r = g_pState->kOverwrite;
    return !r.empty() && !akEntry.kReal.compare(0, r.size() + 1, r + "/");
}

bool MayDelete(const std::string& akRelative)
{
    Entry k;
    return !Find(akRelative, k) || k.bGame || InOverwrite(k);
}

void Changed(const std::string& akRelative)
{
            // Its folder and those above: a new file may have brought new folders along.
    std::string kLow = Lower(akRelative);
    std::unique_lock<std::shared_timed_mutex> l(g_pState->kLock);
    g_pState->kFolders.erase(kLow);
    while (!kLow.empty())
    {
        size_t i = kLow.rfind('/');
        kLow.resize(i == std::string::npos ? 0 : i);
        g_pState->kFolders.erase(kLow);
    }
}

std::string ForWriting(const std::string& akRelative, bool abKeep)
{
    Entry k;
    bool bFound = Find(akRelative, k);
    if (bFound && (k.bGame || InOverwrite(k)))
        return k.kReal;
            // Overwrite's own spelling of each folder, or a new folder.
    std::string kPath = g_pState->kOverwrite.empty() ? g_pState->kRoots[0] : g_pState->kOverwrite;
    for (size_t i = 0; i < akRelative.size();)
    {
        size_t j = akRelative.find('/', i);
        bool bLast = j == std::string::npos;
        if (bLast)
            j = akRelative.size();
        std::string kName = akRelative.substr(i, j - i);
        if (DIR* d = opendir(kPath.c_str()))
        {
            while (dirent* e = readdir(d))
                if (!strcasecmp(e->d_name, kName.c_str()))
                {
                    kName = e->d_name;
                    break;
                }
            closedir(d);
        }
        else
            mkdir(kPath.c_str(), 0755);
        kPath += "/" + kName;
        if (!bLast)
            mkdir(kPath.c_str(), 0755);
        i = j + 1;
    }
    if (bFound && abKeep && k.ucType != DT_DIR)
    {
        int iIn = open(k.kReal.c_str(), O_RDONLY | O_CLOEXEC);
        int iOut = iIn < 0 ? -1 : open(kPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
        char ac[65536];
        ssize_t r;
        while (iOut >= 0 && (r = read(iIn, ac, sizeof(ac))) > 0)
            if (write(iOut, ac, (size_t)r) != r)
                break;
        if (iIn >= 0)
            close(iIn);
        if (iOut >= 0)
            close(iOut);
    }
    return kPath;
}

void ReportTime(const std::string& akRelative, const Entry& akEntry, struct timespec& arTime)
{
    const time_t kFirst = 1136073600;   // 2006-01-01, a minute further for each plugin
    const time_t kLoose = 2114380800;   // 2037-01-01: a mod's loose files replace what the archives hold
    std::string kLow = Lower(akRelative);
    std::string kExt = kLow.size() > 4 ? kLow.substr(kLow.size() - 4) : std::string();
    if (kLow.find('/') == std::string::npos && (kExt == ".esp" || kExt == ".esm"))
    {
        auto it = g_pState->kOrder.find(kLow);
        size_t i = it == g_pState->kOrder.end() ? g_pState->kOrder.size() : it->second;
        arTime.tv_sec = kFirst + (time_t)i * 60;
        arTime.tv_nsec = 0;
    }
    else if (!akEntry.bGame && akEntry.ucType != DT_DIR && kExt != ".bsa")
    {
        arTime.tv_sec = kLoose;
        arTime.tv_nsec = 0;
    }
}
}  // namespace mods
}  // namespace port

#endif
