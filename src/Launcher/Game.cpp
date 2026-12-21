// Finds the game, its settings file and its programs, checks that it can start, and starts it.
#include "Game.h"
#include "IniFile.h"

#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <fstream>
#include <strings.h>
#include <sys/wait.h>
#include <unistd.h>

#include <SDL_vulkan.h>
#include <vulkan/vulkan.h>

namespace fs = std::filesystem;

namespace game
{
static std::string Env(const char* apName)
{
    const char* p = getenv(apName);
    return p ? p : "";
}

static bool IsDirectory(const fs::path& akPath)
{
    std::error_code ec;
    return fs::is_directory(akPath, ec);
}

static bool IsProgram(const fs::path& akPath)
{
    std::error_code ec;
    return fs::is_regular_file(akPath, ec) && !access(akPath.c_str(), X_OK);
}

fs::path ExeFolder()
{
    std::error_code ec;
    return fs::read_symlink("/proc/self/exe", ec).parent_path();
}

fs::path StateFolder()
{
        // Not ~/.local/share/viblivion: the game would take that for an old build's save folder.
    fs::path kFolder = Env("XDG_STATE_HOME");
    if (kFolder.empty())
        kFolder = fs::path(Env("HOME")) / ".local/state";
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
        if (!strcasecmp(it->path().filename().c_str(), apName))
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
    fs::path kHome = Env("HOME");
    for (const char* pSteam :
         {".local/share/Steam", ".steam/steam", ".steam/root", ".var/app/com.valvesoftware.Steam/.local/share/Steam",
          "snap/steam/common/.local/share/Steam"})
    {
        fs::path kSteam = kHome / pSteam;
        Add(kSteam);
        // Every library folder: lines of the form  "path"  "/mnt/games/SteamLibrary"
        std::ifstream kFile(kSteam / "steamapps/libraryfolders.vdf");
        for (std::string kLine; std::getline(kFile, kLine);)
        {
            size_t uiKey = kLine.find("\"path\"");
            size_t uiStart = uiKey == std::string::npos ? uiKey : kLine.find('"', uiKey + 6);
            size_t uiEnd = uiStart == std::string::npos ? uiStart : kLine.find('"', uiStart + 1);
            if (uiEnd != std::string::npos)
                Add(kLine.substr(uiStart + 1, uiEnd - uiStart - 1));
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
            for (const char* pName : {"Oblivion", "Oblivion64-custom", "Oblivion64"})
                Add(kFolder / pName);
    return kFound;
}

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

bool IsRunning(const fs::path& akProgram)
{
    if (akProgram.empty())
        return false;
    std::error_code ec, ecLink;
    fs::path kReal = fs::canonical(akProgram, ec);
    for (fs::directory_iterator it("/proc", ec), kEnd; !ec && it != kEnd; it.increment(ec))
    {
        char c = it->path().filename().string()[0];
        if (c < '0' || c > '9')
            continue;
        std::string kExe = fs::read_symlink(it->path() / "exe", ecLink).string();
        size_t uiDeleted = kExe.rfind(" (deleted)"); // rebuilt while it runs
        if (!ecLink && kExe.substr(0, uiDeleted) == kReal.string())
            return true;
    }
    return false;
}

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

pid_t Start(const fs::path& akGameFolder, const fs::path& akProgram, const fs::path& akModList, std::string& arError)
{
        // The child reports a failed chdir or exec through the pipe; a started game closes it.
    int aiPipe[2];
    if (pipe2(aiPipe, O_CLOEXEC))
    {
        arError = strerror(errno);
        return -1;
    }
    std::string kLog = OutputLog().string(), kProgram = akProgram.string(), kFolder = akGameFolder.string();
    pid_t iPid = fork();
    if (!iPid)
    {
        setsid(); // the game outlives the launcher
        if (akModList.empty())
            unsetenv("VIBLIVION_MODS");
        else
            setenv("VIBLIVION_MODS", akModList.c_str(), 1);
        int iLog = open(kLog.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        int iNull = open("/dev/null", O_RDONLY);
        if (iLog >= 0)
        {
            dup2(iLog, 1);
            dup2(iLog, 2);
        }
        if (iNull >= 0)
            dup2(iNull, 0);
        if (!chdir(kFolder.c_str()))
        {
            char* apArgs[] = {&kProgram[0], nullptr};
            execv(kProgram.c_str(), apArgs);
        }
        int iError = errno;
        ssize_t iWritten = write(aiPipe[1], &iError, sizeof(iError));
        (void)iWritten;
        _exit(127);
    }
    close(aiPipe[1]);
    int iError = iPid < 0 ? errno : 0;
    if (iPid > 0 && read(aiPipe[0], &iError, sizeof(iError)) == sizeof(iError))
    {
        waitpid(iPid, nullptr, 0);
        iPid = -1;
    }
    close(aiPipe[0]);
    if (iPid < 0)
        arError = strerror(iError);
    return iPid;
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
    if (kAddresses.empty() || akProgram.string().find('\'') != std::string::npos)
        return kOut;
    if (FILE* p = popen(("addr2line -Cfpie '" + akProgram.string() + "'" + kAddresses + " 2>/dev/null").c_str(), "r"))
    {
        char ac[1024];
        while (fgets(ac, sizeof(ac), p))
            kOut += ac;
        pclose(p);
    }
    return kOut;
}

fs::path CollectLogs(const fs::path& akGameFolder, const fs::path& akProgram, const fs::path& akSettingsFolder,
                     const std::string& akReport, std::string& arError)
{
    char acName[64];
    time_t iNow = time(nullptr);
    strftime(acName, sizeof(acName), "idk64-logs-%Y-%m-%d-%H%M%S", localtime(&iNow));
    fs::path kFolder = StateFolder() / acName, kArchive = kFolder;
    kArchive += ".tar.gz";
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

    pid_t iPid = fork();
    if (!iPid)
    {
        execlp("tar", "tar", "-czf", kArchive.c_str(), "-C", kFolder.parent_path().c_str(), acName, (char*)nullptr);
        _exit(127);
    }
    int iStatus = -1;
    if (iPid > 0)
        waitpid(iPid, &iStatus, 0);
    if (iStatus)
    {
        arError = "Couldn't pack the logs; they are in " + kFolder.string();
        return fs::path();
    }
    fs::remove_all(kFolder, ec);
    return kArchive;
}
}  // namespace game
