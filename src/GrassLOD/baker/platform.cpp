#include "platform.h"

#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace plat
{

std::string NormDir(std::string p)
{
    for (auto& c : p)
        if (c == '\\')
            c = '/';
    while (p.size() > 1 && p.back() == '/' && !(p.size() == 3 && p[1] == ':'))
        p.pop_back();
    return p;
}

#ifdef _WIN32

void InitConsole() { SetConsoleOutputCP(CP_UTF8); }

bool MoveReplacing(const std::string& from, const std::string& to)
{
    return MoveFileExA(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

bool MakeDir(const std::string& path) { return _mkdir(path.c_str()) == 0; }

std::string ExeDir()
{
    char buf[MAX_PATH * 4];
    DWORD n = GetModuleFileNameA(nullptr, buf, sizeof buf);
    std::string p = NormDir(std::string(buf, n));
    size_t s = p.rfind('/');
    return s == std::string::npos ? "." : p.substr(0, s);
}

std::string GameAppDataDir()
{
    const char* la = getenv("LOCALAPPDATA");
    return la && *la ? NormDir(la) + "/Oblivion" : "";
}

static std::string RegString(HKEY root, const char* key, const char* value)
{
    char buf[1024];
    DWORD size = sizeof buf;
    for (REGSAM view : {KEY_WOW64_32KEY, KEY_WOW64_64KEY})
    {
        size = sizeof buf;
        if (RegGetValueA(root, key, value, RRF_RT_REG_SZ | view, nullptr, buf, &size) == ERROR_SUCCESS && size > 1)
            return NormDir(std::string(buf));
    }
    return "";
}

std::string RegistryGameDir()
{
    const char* keys[][2] = {
        {"SOFTWARE\\Bethesda Softworks\\Oblivion", "Installed Path"},
        {"SOFTWARE\\GOG.com\\Games\\1458058109", "path"},
        {"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Steam App 22330", "InstallLocation"},
    };
    for (auto& k : keys)
    {
        std::string d = RegString(HKEY_LOCAL_MACHINE, k[0], k[1]);
        if (!d.empty())
            return d;
    }
    return "";
}

bool OwnConsole()
{
    DWORD ids[2];
    return GetConsoleProcessList(ids, 2) == 1;
}

void WaitForEnter()
{
    printf("\nPress Enter to close this window.");
    fflush(stdout);
    getchar();
}

#else

void InitConsole() {}
bool MoveReplacing(const std::string& from, const std::string& to) { return rename(from.c_str(), to.c_str()) == 0; }
bool MakeDir(const std::string& path) { return mkdir(path.c_str(), 0755) == 0; }
std::string ExeDir()
{
    char buf[4096];
    ssize_t n = readlink("/proc/self/exe", buf, sizeof buf - 1);
    if (n <= 0)
        return ".";
    std::string p(buf, size_t(n));
    size_t s = p.rfind('/');
    return s == std::string::npos ? "." : p.substr(0, s);
}
std::string GameAppDataDir() { return ""; }
std::string RegistryGameDir() { return ""; }
bool OwnConsole() { return false; }
void WaitForEnter() {}

#endif
}  // namespace plat
