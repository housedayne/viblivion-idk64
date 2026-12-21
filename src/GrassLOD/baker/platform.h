// The few things glodbake does differently on Windows and Linux.
#pragma once
#include <string>

namespace plat
{
// Call first thing in main(): UTF-8 console output on Windows.
void InitConsole();
// Renames, replacing an existing file (rename() can't on Windows).
bool MoveReplacing(const std::string& from, const std::string& to);
bool MakeDir(const std::string& path);
// Folder of the running program, with '/' separators.
std::string ExeDir();
// Windows: %LOCALAPPDATA%/Oblivion (where the game keeps Plugins.txt). "" elsewhere.
std::string GameAppDataDir();
// Windows: Oblivion install folders from the registry (Steam/retail, GOG). "" elsewhere.
std::string RegistryGameDir();
// Windows: true when started by double-click (a console of its own).
bool OwnConsole();
void WaitForEnter();
// Backslashes to '/', no trailing separator (except a root like "C:/").
std::string NormDir(std::string p);
}  // namespace plat
