// What the launcher does differently on Linux and Windows: processes, commands, its own path and file pickers.
// On Windows the program runs with UTF-8 as its code page (Launcher.manifest), so std::string paths are UTF-8 there
// too.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>

namespace plat
{
// Windows: the launcher's DLLs come from the viblivion folder beside it, as the game's do. Call first in main.
void UseDllFolder();
std::filesystem::path SelfPath();
std::filesystem::path HomeFolder();
bool IsProgram(const std::filesystem::path& akPath);
bool IsWritable(const std::filesystem::path& akPath);
int CompareNoCase(const char* apA, const char* apB);

// A started game: a process id on Linux, a process handle on Windows. 0 is none.
using Process = intptr_t;
// Starts akProgram in akFolder with VIBLIVION_MODS set to akModList (unset when empty), its output going to akLog.
// Returns 0 and sets arError when it couldn't start.
Process StartGame(const std::filesystem::path& akFolder, const std::filesystem::path& akProgram,
                  const std::filesystem::path& akModList, const std::filesystem::path& akLog, std::string& arError);
// Whether it has ended; then aiCode is its exit code (nonzero also for a crash) and the process is forgotten.
bool HasEnded(Process aiProcess, int& arCode);
// Whether a program at this path runs now (started from anywhere).
bool IsRunning(const std::filesystem::path& akProgram);

// Runs a shell command (sh on Linux, cmd on Windows, without a window) with its output and errors together, passing
// the output on as it comes. Returns its exit code, or -1 if it couldn't start.
int RunCommand(const std::string& akCommand, const std::function<void(const char*, size_t)>& akOutput);
std::string RunCommandText(const std::string& akCommand);  // its whole output
std::string Quote(const std::string& akArgument);          // one argument for that shell
std::string Echo(const std::string& akText);               // a command that prints the text
std::string Null();                                        // "/dev/null" or "NUL"

// Starts the launcher again and ends this one.
[[noreturn]] void Restart();
// Moves the running launcher's own files aside (Windows can't replace them while they run) before an update writes
// new ones; the old copies are deleted at the next start. Nothing on Linux.
void MoveAsideRunningFiles();
void DeleteMovedAside();

// A folder or picture chosen in the system's dialog; empty if none. Blocks, so call it from a thread.
std::string PickFolder();
std::string PickPicture();
std::string FileUrl(const std::filesystem::path& akPath);
}  // namespace plat
