// Reads a Mod Organizer 2 setup: its folders, profiles and lists. Never writes to it.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace mo2
{
struct Setup
{
    std::filesystem::path kFolder; // what the player chose, or was found
    std::filesystem::path kMods, kProfiles, kOverwrite;
    std::filesystem::path kUserFolder; // My Games/Oblivion of the Proton prefix MO2 is in; empty outside one
    std::vector<std::string> kProfileNames;
    std::string kSelected; // the profile last used in MO2
};

struct Mod
{
    std::string kName;
    std::filesystem::path kFolder;
    bool bMissing;
    bool bDll; // has OBSE plugins, which the 64-bit game cannot load
};

struct Profile
{
    std::filesystem::path kFolder;
    std::vector<Mod> kMods;            // switched on, highest priority first as in modlist.txt
    std::vector<std::string> kPlugins; // switched on, first loaded first
    std::vector<std::string> kOrder;   // every plugin of the load order
    std::filesystem::path kIni;        // the profile's own, or empty
    std::filesystem::path kSaves;      // the profile's own, or empty
};

    // akPicked: MO2's folder, its ini or exe, or a folder just inside it.
bool Open(const std::filesystem::path& akPicked, Setup& arSetup, std::string& arError);
std::vector<std::filesystem::path> FindSetups();
bool LoadProfile(const Setup& akSetup, const std::string& akName, Profile& arProfile, std::string& arError);

    // The list the game reads (VIBLIVION_MODS, ModFolders.h) and the Plugins.txt it names, in akStateFolder. akIni and
    // akSaves replace the game's own unless empty.
std::filesystem::path WriteList(const Setup& akSetup, const Profile& akProfile, const std::filesystem::path& akIni,
                                const std::filesystem::path& akSaves, const std::filesystem::path& akStateFolder,
                                std::string& arError);
}  // namespace mo2
