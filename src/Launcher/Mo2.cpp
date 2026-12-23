// Reads a Mod Organizer 2 setup.
#include "Mo2.h"
#include "Game.h"
#include "IniFile.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>

namespace fs = std::filesystem;

namespace mo2
{
static bool IsDirectory(const fs::path& akPath)
{
    std::error_code ec;
    return fs::is_directory(akPath, ec);
}

static bool Exists(const fs::path& akPath)
{
    std::error_code ec;
    return !akPath.empty() && fs::exists(akPath, ec);
}

static std::vector<fs::path> Children(const fs::path& akFolder)
{
    std::vector<fs::path> k;
    std::error_code ec;
    for (fs::directory_iterator it(akFolder, ec), kEnd; !ec && it != kEnd; it.increment(ec))
        k.push_back(it->path());
    std::sort(k.begin(), k.end());
    return k;
}

static bool Same(const std::string& akA, const std::string& akB)
{
    return !plat::CompareNoCase(akA.c_str(), akB.c_str());
}

static void AddUtf8(std::string& arText, unsigned int auiCode)
{
    if (auiCode < 0x80)
        arText += (char)auiCode;
    else if (auiCode < 0x800)
    {
        arText += (char)(0xC0 | auiCode >> 6);
        arText += (char)(0x80 | (auiCode & 0x3F));
    }
    else
    {
        arText += (char)(0xE0 | auiCode >> 12);
        arText += (char)(0x80 | (auiCode >> 6 & 0x3F));
        arText += (char)(0x80 | (auiCode & 0x3F));
    }
}

    // A value as Qt writes it: @ByteArray(...), quotes and backslash escapes.
static std::string QtValue(const IniFile& akIni, const char* apSection, const char* apKey)
{
    std::string kRaw, kOut;
    if (!akIni.Get(apSection, apKey, kRaw))
        return kOut;
    if (kRaw.size() > 1 && kRaw.front() == '"' && kRaw.back() == '"')
        kRaw = kRaw.substr(1, kRaw.size() - 2);
    if (!kRaw.compare(0, 11, "@ByteArray(") && kRaw.back() == ')')
        kRaw = kRaw.substr(11, kRaw.size() - 12);
    bool bBytes = false; // \x of a byte array is one UTF-8 byte, of a string one character
    akIni.Get(apSection, apKey, kOut);
    bBytes = kOut.find("@ByteArray(") != std::string::npos;
    kOut.clear();
    for (size_t i = 0; i < kRaw.size(); ++i)
    {
        if (kRaw[i] != '\\' || i + 1 == kRaw.size())
        {
            kOut += kRaw[i];
            continue;
        }
        char c = kRaw[++i];
        if (c == 'x')
        {
            unsigned int uiCode = 0;
            size_t n = 0;
            for (; n < 4 && i + 1 < kRaw.size() && isxdigit((unsigned char)kRaw[i + 1]); ++n)
                uiCode = uiCode * 16 + (unsigned int)strtoul(std::string(1, kRaw[++i]).c_str(), nullptr, 16);
            if (bBytes)
                kOut += (char)uiCode;
            else
                AddUtf8(kOut, uiCode);
        }
        else
            kOut += c == 'n' ? '\n' : c == 't' ? '\t' : c;
    }
    return kOut;
}

    // The Wine or Proton prefix that holds akPath: the folder with drive_c.
static fs::path PrefixOf(const fs::path& akPath)
{
    for (fs::path k = akPath; k.has_relative_path(); k = k.parent_path())
        if (k.filename() == "drive_c")
            return k.parent_path();
    return fs::path();
}

static fs::path IgnoreCase(const fs::path& akPath)
{
    fs::path kOut;
    for (const fs::path& kPart : akPath)
    {
        fs::path kNext = kOut / kPart;
        if (!Exists(kNext) && !kOut.empty())
        {
            fs::path kFound = game::FindFile(kOut, kPart.string().c_str());
            if (!kFound.empty())
                kNext = kFound;
        }
        kOut = kNext;
    }
    return kOut;
}

    // A path from MO2's settings, which are Windows paths: Z: is the Linux root, C: the prefix's own drive.
static fs::path FromWindows(std::string akPath, const fs::path& akPrefix)
{
#ifdef _WIN32
    (void)akPrefix;
    return fs::path(akPath);  // already this system's
#else
    std::replace(akPath.begin(), akPath.end(), '\\', '/');
    if (akPath.size() < 2 || akPath[1] != ':')
        return akPath;
    char cDrive = (char)tolower((unsigned char)akPath[0]);
    std::string kRest = akPath.substr(
        akPath.find_first_not_of('/', 2) == std::string::npos ? akPath.size() : akPath.find_first_not_of('/', 2));
    fs::path kDrive;
    if (!akPrefix.empty())
        kDrive = akPrefix / "dosdevices" / (std::string(1, cDrive) + ":");
    if (kDrive.empty() || !IsDirectory(kDrive))
        kDrive = cDrive == 'z' ? fs::path("/") : cDrive == 'c' && !akPrefix.empty() ? akPrefix / "drive_c" : fs::path();
    if (kDrive.empty())
        return fs::path();
    std::error_code ec;
    fs::path kReal = fs::canonical(kDrive, ec);
    return IgnoreCase((ec ? kDrive : kReal) / kRest);
#endif
}

bool Open(const fs::path& akPicked, Setup& arSetup, std::string& arError)
{
    std::error_code ec;
    fs::path kStart = fs::canonical(akPicked, ec);
    if (ec)
    {
        arError = "That folder doesn't exist";
        return false;
    }
    if (!IsDirectory(kStart))
        kStart = kStart.parent_path();
    fs::path kIniFile;
    Setup k;
    for (const fs::path& kTry : {kStart, kStart.parent_path(), kStart.parent_path().parent_path()})
    {
        kIniFile = game::FindFile(kTry, "ModOrganizer.ini");
        if (!kIniFile.empty() || (IsDirectory(kTry / "mods") && IsDirectory(kTry / "profiles")))
        {
            k.kFolder = kTry;
            break;
        }
    }
    if (k.kFolder.empty())
    {
        arError = Exists(game::FindFile(kStart, "ModOrganizer.exe"))
                      ? "MO2's program is there, but not its data. Choose the folder with mods and profiles."
                      : "That isn't an MO2 folder. Choose the one with mods and profiles.";
        return false;
    }

    fs::path kPrefix = PrefixOf(k.kFolder), kBase = k.kFolder;
    IniFile kIni;
    if (!kIniFile.empty() && kIni.Load(kIniFile))
    {
        std::string kGame = QtValue(kIni, "General", "gameName");
        if (!kGame.empty() && !Same(kGame, "Oblivion"))
        {
            arError = "That MO2 folder is for " + kGame + ", not Oblivion";
            return false;
        }
        k.kSelected = QtValue(kIni, "General", "selected_profile");
        std::string kValue = QtValue(kIni, "Settings", "base_directory");
        if (!kValue.empty())
        {
            fs::path kMapped = FromWindows(kValue, kPrefix);
            if (IsDirectory(kMapped))
                kBase = kMapped;
        }
    }
    auto Folder = [&](const char* apKey, const char* apName) {
        std::string kValue = QtValue(kIni, "Settings", apKey);
        fs::path kDefault = IgnoreCase(kBase / apName);
        if (kValue.empty())
            return kDefault;
        size_t i = kValue.find("%BASE_DIR%");
        if (i != std::string::npos)
        {
            kValue = kValue.substr(i + 10);
            std::replace(kValue.begin(), kValue.end(), '\\', '/');
            return IgnoreCase(kBase / kValue.substr(std::min(kValue.size(), kValue.find_first_not_of('/'))));
        }
        fs::path kMapped = FromWindows(kValue, kPrefix);
        return IsDirectory(kMapped) ? kMapped : kDefault;
    };
    k.kMods = Folder("mod_directory", "mods");
    k.kProfiles = Folder("profiles_directory", "profiles");
    k.kOverwrite = Folder("overwrite_directory", "overwrite");
    for (const fs::path& kProfile : Children(k.kProfiles))
        if (!game::FindFile(kProfile, "modlist.txt").empty())
            k.kProfileNames.push_back(kProfile.filename().string());
    if (k.kProfileNames.empty())
    {
        arError = "No profiles found in " + k.kProfiles.string();
        return false;
    }
    if (std::find(k.kProfileNames.begin(), k.kProfileNames.end(), k.kSelected) == k.kProfileNames.end())
        k.kSelected = k.kProfileNames[0];
    if (!kPrefix.empty())
        for (const fs::path& kUser : Children(kPrefix / "drive_c/users"))
            if (!game::FindFile(kUser / "Documents/My Games/Oblivion", "Oblivion.ini").empty())
                k.kUserFolder = kUser / "Documents/My Games/Oblivion";
    arSetup = k;
    return true;
}

std::vector<fs::path> FindSetups()
{
    std::vector<fs::path> kFound;
    auto Try = [&](const fs::path& akFolder) {
        std::string kError;
        Setup k;
        if (Exists(akFolder / "ModOrganizer.ini") && Open(akFolder, k, kError) &&
            std::find(kFound.begin(), kFound.end(), k.kFolder) == kFound.end())
            kFound.push_back(k.kFolder);
    };
    auto Nested = [&](const fs::path& akFolder, int aiDepth, auto&& akSelf) -> void {
        Try(akFolder);
        if (aiDepth)
            for (const fs::path& k : Children(akFolder))
                if (IsDirectory(k) && k.filename() != "windows" && k.filename() != "steamapps")
                    akSelf(k, aiDepth - 1, akSelf);
    };
    fs::path kHome = plat::HomeFolder();
#ifdef _WIN32
    // Instances in AppData\Local\ModOrganizer, and portable ones near the user's and games' folders.
    for (const fs::path& k : Children(kHome / "AppData/Local/ModOrganizer"))
        Try(k);
    for (const fs::path& kGame : game::FindGameFolders())
        Nested(kGame.parent_path(), 2, Nested);
    for (const char* p : {"Games", "Modding", "Documents", "Desktop"})
        Nested(kHome / p, 2, Nested);
    for (char c = 'C'; c <= 'H'; ++c)
        Nested(fs::path(std::string(1, c) + ":/"), 1, Nested);
#else
    std::vector<fs::path> kPrefixes = {kHome / ".wine"};
    for (const fs::path& kLibrary : game::SteamLibraries())
        for (const fs::path& k : Children(kLibrary / "steamapps/compatdata"))
            kPrefixes.push_back(k / "pfx");
    for (const fs::path& kPrefix : kPrefixes)
    {
        for (const fs::path& kUser : Children(kPrefix / "drive_c/users"))
            for (const fs::path& k : Children(kUser / "AppData/Local/ModOrganizer"))
                Try(k);
        Nested(kPrefix / "drive_c", 2, Nested);
    }
    Nested(kHome / "Games", 2, Nested);
#endif
    return kFound;
}

    // Lines of a text file without comments, blank lines and line ends.
static std::vector<std::string> Lines(const fs::path& akFile)
{
    std::vector<std::string> k;
    if (akFile.empty())
        return k;
    std::ifstream kFile(akFile, std::ios::binary);
    for (std::string kLine; std::getline(kFile, kLine);)
    {
        if (k.empty() && !kLine.compare(0, 3, "\xEF\xBB\xBF"))
            kLine.erase(0, 3);
        while (!kLine.empty() && (kLine.back() == '\r' || kLine.back() == ' '))
            kLine.pop_back();
        if (!kLine.empty() && kLine[0] != '#')
            k.push_back(kLine);
    }
    return k;
}

// The game has these plugins' commands or fixes built in.
static bool IsBuiltIn(const std::string& akDll)
{
    for (const char* pName : {"MenuQue.dll", "OBSE_Kyoma_MenuQue.dll", "EditorIDMapper.dll", "TerrainLODClamp.dll",
                              "HUDFramework.dll", "Blockhead.dll", "ForgetSpell.dll", "FasterSleepWait.dll",
                              "obse_faster_sleep_wait.dll", "GrassLOD.dll", "SkyBSA.dll"})
        if (Same(akDll, pName))
            return true;
    return false;
}

static bool HasDll(const fs::path& akMod)
{
    fs::path kPlugins = game::FindFile(akMod, "OBSE");
    if (!kPlugins.empty())
        kPlugins = game::FindFile(kPlugins, "Plugins");
    if (!kPlugins.empty())
        for (const fs::path& k : Children(kPlugins))
            if (Same(k.extension().string(), ".dll") && !IsBuiltIn(k.filename().string()))
                return true;
    return false;
}

bool LoadProfile(const Setup& akSetup, const std::string& akName, Profile& arProfile, std::string& arError)
{
    Profile k;
    k.kFolder = akSetup.kProfiles / akName;
    fs::path kList = game::FindFile(k.kFolder, "modlist.txt");
    if (akName.empty() || kList.empty())
    {
        arError = "The profile " + akName + " has no mod list";
        return false;
    }
    for (const std::string& kLine : Lines(kList))
    {
        if (kLine[0] != '+') // - is off, * the game's own content
            continue;
        Mod kMod;
        kMod.kName = kLine.substr(1);
        kMod.kFolder = IgnoreCase(akSetup.kMods / kMod.kName);
        kMod.bMissing = !IsDirectory(kMod.kFolder);
        kMod.bDll = !kMod.bMissing && HasDll(kMod.kFolder);
        k.kMods.push_back(kMod);
    }

    auto Has = [](const std::vector<std::string>& akList, const std::string& akPlugin) {
        for (const std::string& kOther : akList)
            if (Same(kOther, akPlugin))
                return true;
        return false;
    };
    std::vector<std::string> kActive = Lines(game::FindFile(k.kFolder, "plugins.txt"));
    k.kOrder = Lines(game::FindFile(k.kFolder, "loadorder.txt"));
    for (const std::string& kPlugin : kActive)
        if (!Has(k.kOrder, kPlugin))
            k.kOrder.push_back(kPlugin);
    if (!Has(k.kOrder, "Oblivion.esm"))
        k.kOrder.insert(k.kOrder.begin(), "Oblivion.esm");
    for (const std::string& kPlugin : k.kOrder)
        if (Same(kPlugin, "Oblivion.esm") || Has(kActive, kPlugin))
            k.kPlugins.push_back(kPlugin);

    IniFile kSettings;
    std::string kValue;
    if (kSettings.Load(game::FindFile(k.kFolder, "settings.ini")))
    {
        if (kSettings.Get("General", "LocalSettings", kValue) && Same(kValue, "true"))
            k.kIni = game::FindFile(k.kFolder, "Oblivion.ini");
        if (kSettings.Get("General", "LocalSaves", kValue) && Same(kValue, "true"))
        {
            k.kSaves = game::FindFile(k.kFolder, "saves");
            if (k.kSaves.empty())
                k.kSaves = k.kFolder / "saves";
        }
    }
    arProfile = k;
    return true;
}

fs::path WriteList(const Setup& akSetup, const Profile& akProfile, const fs::path& akIni, const fs::path& akSaves,
                   const fs::path& akStateFolder, std::string& arError)
{
    fs::path kList = akStateFolder / "mods.txt", kPlugins = akStateFolder / "plugins.txt";
    std::ofstream kOut(kPlugins, std::ios::binary);
    for (const std::string& k : akProfile.kPlugins)
        kOut << k << "\n";
    kOut.close();
    bool bOk = !kOut.fail();
    std::ofstream kText(kList, std::ios::binary);
    for (auto it = akProfile.kMods.rbegin(); it != akProfile.kMods.rend(); ++it)
        if (!it->bMissing)
            kText << "mod " << it->kFolder.string() << "\n";
    kText << "overwrite " << akSetup.kOverwrite.string() << "\n";
    for (const std::string& k : akProfile.kOrder)
        kText << "plugin " << k << "\n";
    kText << "plugins " << kPlugins.string() << "\n";
    if (!akIni.empty())
        kText << "ini " << akIni.string() << "\n";
    if (!akSaves.empty())
    {
        std::error_code ec;
        fs::create_directories(akSaves, ec);
        kText << "saves " << akSaves.string() << "\n";
    }
    kText.close();
    if (bOk && !kText.fail())
        return kList;
    arError = "Couldn't write the mod list to " + akStateFolder.string();
    return fs::path();
}
}  // namespace mo2
