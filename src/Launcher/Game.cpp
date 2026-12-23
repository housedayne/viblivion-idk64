// Finds the game, its settings file and its programs, checks that it can start, and starts it.
#include "Game.h"
#include "IniFile.h"
#include "Platform.h"

#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <shlobj.h>
#endif

#include <SDL_vulkan.h>
#include <vulkan/vulkan.h>

namespace fs = std::filesystem;

namespace game
{
[[maybe_unused]] static std::string Env(const char* apName)
{
    const char* p = getenv(apName);
    return p ? p : "";
}

static bool IsDirectory(const fs::path& akPath)
{
    std::error_code ec;
    return fs::is_directory(akPath, ec);
}

static bool IsProgram(const fs::path& akPath) { return plat::IsProgram(akPath); }

fs::path ExeFolder() { return plat::SelfPath().parent_path(); }

#ifdef _WIN32
// A folder Windows knows by its id (Documents, AppData\Local).
static fs::path KnownFolder(int aiId)
{
    wchar_t ac[MAX_PATH];
    return SUCCEEDED(SHGetFolderPathW(nullptr, aiId | CSIDL_FLAG_CREATE, nullptr, 0, ac)) ? fs::path(ac) : fs::path();
}

// A string value of the registry, from the 32-bit view too (where Steam and the game write theirs).
static std::string RegistryText(HKEY ahRoot, const wchar_t* apKey, const wchar_t* apName)
{
    for (REGSAM uiView : {KEY_WOW64_32KEY, KEY_WOW64_64KEY})
    {
        wchar_t ac[1024];
        DWORD uiSize = sizeof(ac);
        if (RegGetValueW(ahRoot, apKey, apName,
                         RRF_RT_REG_SZ | (uiView == KEY_WOW64_32KEY ? RRF_SUBKEY_WOW6432KEY : RRF_SUBKEY_WOW6464KEY),
                         nullptr, ac, &uiSize) == ERROR_SUCCESS)
            return fs::path(ac).string();
    }
    return std::string();
}
#endif

fs::path StateFolder()
{
#ifdef _WIN32
    fs::path kFolder = KnownFolder(CSIDL_LOCAL_APPDATA);
#else
        // Not ~/.local/share/viblivion: the game would take that for an old build's save folder.
    fs::path kFolder = Env("XDG_STATE_HOME");
    if (kFolder.empty())
        kFolder = fs::path(Env("HOME")) / ".local/state";
#endif
    kFolder /= "idk64-launcher";
    std::error_code ec;
    fs::create_directories(kFolder, ec);
    return kFolder;
}

fs::path FindFile(const fs::path& akFolder, const char* apName)
{
    std::error_code ec;
    fs::path kExact = akFolder / apName;
    if (fs::exists(kExact, ec))
        return kExact;
    for (fs::directory_iterator it(akFolder, ec), kEnd; !ec && it != kEnd; it.increment(ec))
        if (!plat::CompareNoCase(it->path().filename().string().c_str(), apName))
            return it->path();
    return fs::path();
}

bool IsGameFolder(const fs::path& akFolder)
{
    return !akFolder.empty() && IsDirectory(akFolder / "Data") && !FindFile(akFolder / "Data", "Oblivion.esm").empty();
}

fs::path NormalizeFolder(const fs::path& akPicked)
{
    std::error_code ec;
    fs::path kReal = fs::canonical(akPicked, ec); // the game sees its working folder without symbolic links
    for (fs::path k = kReal; !k.empty(); k = k.parent_path())
    {
        if (IsGameFolder(k))
            return k;
        if (k == k.parent_path())
            break;
    }
    return akPicked;
}

std::vector<fs::path> SteamLibraries()
{
    std::vector<fs::path> kFound;
    auto Add = [&](const fs::path& akFolder) {
        std::error_code ec;
        fs::path kReal = fs::canonical(akFolder, ec);
        if (!ec && std::find(kFound.begin(), kFound.end(), kReal) == kFound.end())
            kFound.push_back(kReal);
    };
#ifdef _WIN32
    std::vector<fs::path> kSteams;
    for (const std::string& k : {RegistryText(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath"),
                                 RegistryText(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Valve\\Steam", L"InstallPath")})
        if (!k.empty())
            kSteams.push_back(k);
    kSteams.push_back(KnownFolder(CSIDL_PROGRAM_FILESX86) / "Steam");
#else
    fs::path kHome = Env("HOME");
    std::vector<fs::path> kSteams;
    for (const char* pSteam :
         {".local/share/Steam", ".steam/steam", ".steam/root", ".var/app/com.valvesoftware.Steam/.local/share/Steam",
          "snap/steam/common/.local/share/Steam"})
        kSteams.push_back(kHome / pSteam);
#endif
    for (const fs::path& kSteam : kSteams)
    {
        Add(kSteam);
        // Every library folder: lines of the form  "path"  "/mnt/games/SteamLibrary"
        std::ifstream kFile(kSteam / "steamapps/libraryfolders.vdf");
        for (std::string kLine; std::getline(kFile, kLine);)
        {
            size_t uiKey = kLine.find("\"path\"");
            size_t uiStart = uiKey == std::string::npos ? uiKey : kLine.find('"', uiKey + 6);
            size_t uiEnd = uiStart == std::string::npos ? uiStart : kLine.find('"', uiStart + 1);
            if (uiEnd == std::string::npos)
                continue;
            std::string kPath = kLine.substr(uiStart + 1, uiEnd - uiStart - 1);
            for (size_t i = kPath.find("\\\\"); i != std::string::npos; i = kPath.find("\\\\", i + 1))
                kPath.erase(i, 1);  // Windows paths are written with doubled backslashes
            Add(kPath);
        }
    }
    return kFound;
}

std::vector<fs::path> FindGameFolders()
{
    std::vector<fs::path> kFound;
    auto Add = [&](const fs::path& akFolder) {
        std::error_code ec;
        fs::path kReal = fs::canonical(akFolder, ec);
        if (ec || !IsGameFolder(kReal))
            return;
        for (const fs::path& k : kFound)
            if (k == kReal)
                return;
        kFound.push_back(kReal);
    };
    std::error_code ec;
    Add(ExeFolder());
    Add(fs::current_path(ec));

    for (const fs::path& kLibrary : SteamLibraries())
        Add(kLibrary / "steamapps/common/Oblivion");
#ifdef _WIN32
    // The retail and GOG installers.
    Add(RegistryText(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Bethesda Softworks\\Oblivion", L"Installed Path"));
    Add(RegistryText(HKEY_LOCAL_MACHINE, L"SOFTWARE\\GOG.com\\Games\\1458058109", L"path"));
#endif
    return kFound;
}

std::vector<fs::path> FindPrograms(const fs::path& akGameFolder)
{
    std::vector<fs::path> kFound;
    auto Add = [&](const fs::path& akProgram) {
        if (!IsProgram(akProgram))
            return;
        for (const fs::path& k : kFound)
            if (k == akProgram)
                return;
        kFound.push_back(akProgram);
    };
    for (const fs::path& kFolder : {ExeFolder(), akGameFolder})
        if (!kFolder.empty())
        {
#ifdef _WIN32
            // Oblivion.exe is the original 32-bit game in a game folder, and idk64 only where it was built.
            if (!IsGameFolder(kFolder))
                Add(kFolder / "Oblivion.exe");
            for (const char* pName : {"Oblivion64-custom.exe", "Oblivion64.exe"})
#else
            for (const char* pName : {"Oblivion", "Oblivion64-custom", "Oblivion64"})
#endif
                Add(kFolder / pName);
        }
    return kFound;
}

#ifndef _WIN32
// drive_c/users/steamuser of the prefix Steam made for the game in the library holding akFolder.
static fs::path ProtonUser(const fs::path& akFolder)
{
    std::string kFolder = akFolder.string() + "/";
    size_t i = kFolder.find("/steamapps/common/");
    if (i == std::string::npos)
        return fs::path();
    fs::path kFirst;
    for (const char* pId : {"22330", "900883"})
    {
        fs::path kDrive = fs::path(kFolder.substr(0, i)) / "steamapps/compatdata" / pId / "pfx/drive_c";
        if (!IsDirectory(kDrive))
            continue;
        fs::path kUser = kDrive / "users/steamuser";
        if (IsDirectory(kUser / "Documents/My Games/Oblivion"))
            return kUser;
        if (kFirst.empty())
            kFirst = kUser;
    }
    return kFirst;
}
#endif

fs::path SettingsFolder(const fs::path& akGameFolder, const fs::path& akProgram)
{
    IniFile kLocal;
    std::string kValue;
    if (kLocal.Load(FindFile(akGameFolder, "Oblivion.ini")) && kLocal.Get("General", "bUseMyGamesDirectory", kValue) &&
        !atoi(kValue.c_str()))
        return akGameFolder;

    const char* pUser = getenv("VIBLIVION_USER_DIR");
    if (!pUser)
        pUser = getenv("TES4_USER_DIR");
    if (pUser)
        return fs::path(pUser) / "My Games/Oblivion";
#ifdef _WIN32
    (void)akProgram;
    return KnownFolder(CSIDL_PERSONAL) / "My Games" / "Oblivion";
#else

    fs::path kLegacy = Env("XDG_DATA_HOME");
    if (kLegacy.empty())
        kLegacy = fs::path(Env("HOME")) / ".local/share";
    if (IsDirectory(kLegacy / "viblivion"))
        return kLegacy / "viblivion/My Games/Oblivion";

    fs::path kUser = ProtonUser(akProgram.parent_path());
    if (kUser.empty())
        kUser = ProtonUser(akGameFolder);
    if (!kUser.empty())
        return kUser / "Documents/My Games/Oblivion";
    return akGameFolder / "My Games/Oblivion";
#endif
}

std::vector<Check> CheckFiles(const fs::path& akGameFolder, const fs::path& akProgram, const fs::path& akSettingsFolder)
{
    std::vector<Check> kChecks;
    if (!IsGameFolder(akGameFolder))
    {
        kChecks.push_back(
            {Check::FAILED, "Oblivion's folder isn't set", "Choose the folder that holds Oblivion's Data folder."});
        return kChecks;
    }
    kChecks.push_back({Check::OK, "Game data found", ""});

    std::string kMissing;
    for (const char* pName :
         {"Oblivion - Meshes.bsa", "Oblivion - Misc.bsa", "Oblivion - Sounds.bsa",
          "Oblivion - Textures - Compressed.bsa", "Oblivion - Voices1.bsa", "Oblivion - Voices2.bsa"})
        if (FindFile(akGameFolder / "Data", pName).empty())
            kMissing += (kMissing.empty() ? "" : ", ") + std::string(pName);
    if (!kMissing.empty())
        kChecks.push_back({Check::WARNING, "Some of the game's archives are missing",
                           "Not in Data: " + kMissing + ". Let Steam verify the game's files."});

    if (akProgram.empty())
        kChecks.push_back({Check::FAILED, "The game isn't built yet", "Build it with: cmake --build build/linux-dev"});
    else
    {
        std::error_code ec;
        kChecks.push_back({Check::OK, "Game program found", ""});
        if (!fs::is_directory(akProgram.parent_path() / "Glyphs", ec))
            kChecks.push_back({Check::WARNING, "Controller button pictures are missing",
                               "Only PlayStation, Nintendo and Steam Deck pads need them. A full build makes "
                               "the Glyphs folder beside the game program."});
    }

    if (!FindFile(akSettingsFolder, "Oblivion.ini").empty())
    {
        kChecks.push_back({Check::OK, "Settings file found", ""});
        IniFile kIni;
        std::string kValue;
        if (kIni.Load(FindFile(akSettingsFolder, "Oblivion.ini")) && kIni.Get("Archive", "bUseArchives", kValue) &&
            !atoi(kValue.c_str()))
            kChecks.push_back({Check::FAILED, "The settings file turns the game's archives off",
                               "Set bUseArchives=1 under [Archive] in " + akSettingsFolder.string() + "/Oblivion.ini"});
    }
    else if (!FindFile(akGameFolder, "Oblivion_default.ini").empty())
        kChecks.push_back({Check::OK, "No settings file yet; the original defaults will be used", ""});
    else
        kChecks.push_back(
            {Check::WARNING, "No settings file yet", "Start the game once to create it, then change settings here."});
    return kChecks;
}

Check CheckVulkan()
{
    const char* pFix = "Install or update your graphics driver's Vulkan package.";
    if (SDL_Vulkan_LoadLibrary(nullptr))
        return {Check::FAILED, "Vulkan isn't installed", pFix};
    auto pGet = (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    auto pCreate = pGet ? (PFN_vkCreateInstance)pGet(nullptr, "vkCreateInstance") : nullptr;
    VkApplicationInfo kApp = {VK_STRUCTURE_TYPE_APPLICATION_INFO};
    kApp.apiVersion = VK_API_VERSION_1_2;
    VkInstanceCreateInfo kInfo = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    kInfo.pApplicationInfo = &kApp;
    VkInstance pInstance = nullptr;
    Check kResult = {Check::FAILED, "No graphics card with Vulkan 1.2 was found", pFix};
    if (pCreate && pCreate(&kInfo, nullptr, &pInstance) == VK_SUCCESS)
    {
        auto pEnumerate = (PFN_vkEnumeratePhysicalDevices)pGet(pInstance, "vkEnumeratePhysicalDevices");
        auto pProperties = (PFN_vkGetPhysicalDeviceProperties)pGet(pInstance, "vkGetPhysicalDeviceProperties");
        auto pDestroy = (PFN_vkDestroyInstance)pGet(pInstance, "vkDestroyInstance");
        uint32_t uiCount = 0;
        pEnumerate(pInstance, &uiCount, nullptr);
        std::vector<VkPhysicalDevice> kDevices(uiCount);
        pEnumerate(pInstance, &uiCount, kDevices.data());
        int iBest = -1;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            VkPhysicalDeviceProperties kProps;
            pProperties(kDevices[i], &kProps);
            int iRank = kProps.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU     ? 3
                        : kProps.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2
                        : kProps.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU            ? 0
                                                                                      : 1;
            if (kProps.apiVersion < VK_API_VERSION_1_2 || iRank <= iBest)
                continue;
            iBest = iRank;
            kResult = {Check::OK, std::string("Vulkan works on ") + kProps.deviceName, ""};
            if (!iRank)
                kResult = {Check::WARNING, "Vulkan only runs on the processor, which will be very slow", pFix};
        }
        pDestroy(pInstance, nullptr);
    }
    SDL_Vulkan_UnloadLibrary();
    return kResult;
}

bool IsRunning(const fs::path& akProgram) { return !akProgram.empty() && plat::IsRunning(akProgram); }

fs::path OutputLog() { return StateFolder() / "game-output.log"; }

bool KnowsMods(const fs::path& akProgram)
{
    std::ifstream kFile(akProgram, std::ios::binary);
    const std::string kName = "VIBLIVION_MODS";
    std::string kPart(1 << 20, 0), kTail;
    while (kFile)
    {
        kFile.read(&kPart[0], (std::streamsize)kPart.size());
        std::string kText = kTail + kPart.substr(0, (size_t)kFile.gcount());
        if (kText.find(kName) != std::string::npos)
            return true;
        kTail = kText.substr(kText.size() > kName.size() ? kText.size() - kName.size() : 0);
    }
    return false;
}

plat::Process Start(const fs::path& akGameFolder, const fs::path& akProgram, const fs::path& akModList,
                    std::string& arError)
{
    return plat::StartGame(akGameFolder, akProgram, akModList, OutputLog(), arError);
}

// The functions behind the addresses of the game's crash report, from the build's debug information.
static std::string NameCrash(const fs::path& akProgram)
{
    std::ifstream kFile(OutputLog());
    std::string kOut, kAddresses;
    bool bInside = false;
    for (std::string kLine; std::getline(kFile, kLine);)
    {
        if (kLine == "== CRASH ==")
            bInside = true;
        else if (kLine == "== END OF CRASH ==")
            bInside = false;
        size_t i = kLine.find("(+0x"), j = i == std::string::npos ? i : kLine.find(')', i);
        if (bInside && j != std::string::npos && !kLine.compare(0, i, akProgram.string()))
            kAddresses += " " + kLine.substr(i + 2, j - i - 2);
    }
#ifdef _WIN32
    return kOut;  // the Windows build's crash report names its functions itself
#else
    if (kAddresses.empty())
        return kOut;
    return plat::RunCommandText("addr2line -Cfpie " + plat::Quote(akProgram.string()) + kAddresses + " 2>/dev/null");
#endif
}

fs::path CollectLogs(const fs::path& akGameFolder, const fs::path& akProgram, const fs::path& akSettingsFolder,
                     const std::string& akReport, std::string& arError)
{
    char acName[64];
    time_t iNow = time(nullptr);
    strftime(acName, sizeof(acName), "idk64-logs-%Y-%m-%d-%H%M%S", localtime(&iNow));
    fs::path kFolder = StateFolder() / acName, kArchive = kFolder;
#ifdef _WIN32
    kArchive += ".zip";  // Windows' own tar writes zip files, which Explorer opens
#else
    kArchive += ".tar.gz";
#endif
    std::error_code ec;
    fs::create_directories(kFolder, ec);
    std::ofstream(kFolder / "report.txt") << akReport;
    std::string kCrash = NameCrash(akProgram);
    if (!kCrash.empty())
        std::ofstream(kFolder / "crash.txt") << kCrash;
    for (const fs::path& kSource :
         {OutputLog(), StateFolder() / "mods.txt", StateFolder() / "plugins.txt", FindFile(akGameFolder, "RHI.log"),
          FindFile(akGameFolder, "obse.log"), FindFile(akGameFolder, "exittrace.txt"),
          FindFile(akGameFolder, "VkValidation.log"), FindFile(akSettingsFolder, "Oblivion.ini"),
          FindFile(akSettingsFolder, "RendererInfo.txt")})
        if (!kSource.empty() && fs::exists(kSource, ec))
            fs::copy_file(kSource, kFolder / kSource.filename(), fs::copy_options::overwrite_existing, ec);

#ifdef _WIN32
    const std::string kPack = "tar -a -cf ";
#else
    const std::string kPack = "tar -czf ";
#endif
    std::string kOutput;
    const int iStatus = plat::RunCommand(kPack + plat::Quote(kArchive.string()) + " -C " +
                                             plat::Quote(kFolder.parent_path().string()) + " " + acName + " 2>&1",
                                         [&](const char* ap, size_t n) { kOutput.append(ap, n); });
    if (iStatus)
    {
        arError = "Couldn't pack the logs; they are in " + kFolder.string();
        return fs::path();
    }
    fs::remove_all(kFolder, ec);
    return kArchive;
}
}  // namespace game
