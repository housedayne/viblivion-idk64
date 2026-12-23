// Data as several folders laid over each other: the game's own, then each mod's, then one for files the game makes.
// The launcher describes them in a text file named by VIBLIVION_MODS; without it nothing here is active.
//   mod <folder>         lowest priority first
//   overwrite <folder>   the highest; new files go here
//   plugin <name>        .esm and .esp files, first loaded first
//   plugins <file>       read in place of Plugins.txt
//   ini <file>           read and written in place of Oblivion.ini
//   saves <folder>       used in place of Saves
#pragma once

#include <string>
#include <time.h>
#include <vector>

#ifdef _WIN32
#ifndef DT_DIR
#define DT_DIR 4
#endif
#ifndef DT_REG
#define DT_REG 8
#endif
#endif

namespace port
{
namespace mods
{
struct Entry
{
    std::string kName; // as on disk
    std::string kReal; // the file, or a folder's topmost copy
    unsigned char ucType; // DT_DIR, DT_REG...
    bool bGame; // from the game's own Data
};

        // akDataRoot is the game's Data as Resolve returns it.
bool Load(const char* apFile, const std::string& akDataRoot);
bool Active();
        // Where the game keeps its user files, for the three lines that replace some of them.
void SetUserFolders(const char* apPersonal, const char* apLocal);

        // A path with forward slashes. True when a user file is replaced.
bool Redirect(const std::string& akPath, std::string& arReal);
        // True for Data and everything in it; arRelative is what follows Data, without empty or "." parts.
bool Relative(const std::string& akPath, std::string& arRelative);

bool Find(const std::string& akRelative, Entry& arEntry);
bool List(const std::string& akRelative, std::vector<Entry>& arEntries);
// The file to open for a change: the game's own or an overwrite one as it is, a mod's as a copy in overwrite, so
// mods stay as they were installed. abKeep: the old contents matter. Makes the folders needed.
std::string ForWriting(const std::string& akRelative, bool abKeep);
bool MayDelete(const std::string& akRelative);
void Changed(const std::string& akRelative);
// The time the game should see: plugins load by date, and loose files count only when newer than the archives.
// True when the time differs from the file's own; aSeconds since 1970.
bool ReportTime(const std::string& akRelative, const Entry& akEntry, time_t& arSeconds);
#ifndef _WIN32
void ReportTime(const std::string& akRelative, const Entry& akEntry, struct timespec& arTime);
#endif
}  // namespace mods
}  // namespace port
