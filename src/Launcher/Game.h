// Finds the game, its settings file and its programs, checks that it can start, and starts it.
#pragma once

#include "Platform.h"

#include <filesystem>
#include <string>
#include <vector>

struct SDL_Window;

namespace game
{
struct Check
{
    enum State
    {
        OK,
        WARNING, // the game may still start
        FAILED
    };
    State eState;
    std::string kText;
    std::string kFix; // what to do about it; empty when OK
};

std::filesystem::path ExeFolder();
std::filesystem::path StateFolder(); // the launcher's own settings and logs; created when missing

    // The folder that holds Data. Accepts Data itself or a file inside either.
bool IsGameFolder(const std::filesystem::path& akFolder);
std::filesystem::path NormalizeFolder(const std::filesystem::path& akPicked);
std::vector<std::filesystem::path> SteamLibraries();
std::vector<std::filesystem::path> FindGameFolders(); // likeliest first

    // 64-bit game programs: the launcher's own neighbour first, then those in the game folder.
std::vector<std::filesystem::path> FindPrograms(const std::filesystem::path& akGameFolder);

    // Where the game keeps Oblivion.ini and saves; the same rules as SHGetFolderPathA in FilesPosix.cpp.
std::filesystem::path SettingsFolder(const std::filesystem::path& akGameFolder, const std::filesystem::path& akProgram);
std::filesystem::path FindFile(const std::filesystem::path& akFolder, const char* apName); // ignores case

std::vector<Check> CheckFiles(const std::filesystem::path& akGameFolder, const std::filesystem::path& akProgram,
                              const std::filesystem::path& akSettingsFolder);
Check CheckVulkan();

bool IsRunning(const std::filesystem::path& akProgram);
std::filesystem::path OutputLog(); // what the last game started from here printed
// Whether this build can load mods from their own folders.
bool KnowsMods(const std::filesystem::path& akProgram);
// akModList: from mo2::WriteList, or empty.
plat::Process Start(const std::filesystem::path& akGameFolder, const std::filesystem::path& akProgram,
                    const std::filesystem::path& akModList, std::string& arError);

    // Copies the logs and Oblivion.ini into one archive and returns its path.
std::filesystem::path CollectLogs(const std::filesystem::path& akGameFolder, const std::filesystem::path& akProgram,
                                  const std::filesystem::path& akSettingsFolder, const std::string& akReport,
                                  std::string& arError);
}  // namespace game
