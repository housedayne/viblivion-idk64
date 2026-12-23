// What the launcher does differently on Linux and Windows.
#include "Platform.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <shlobj.h>
#include <shobjidl.h>
#include <tlhelp32.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <signal.h>
#include <strings.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;

namespace plat
{
#ifdef _WIN32

static std::wstring Wide(const std::string& ak)
{
    if (ak.empty())
        return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, ak.data(), (int)ak.size(), nullptr, 0);
    std::wstring k(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, ak.data(), (int)ak.size(), &k[0], n);
    return k;
}

static std::string Narrow(const wchar_t* ap)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, ap, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 1)
        return std::string();
    std::string k(n - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ap, -1, &k[0], n, nullptr, nullptr);
    return k;
}

static std::string ErrorText(DWORD auiError)
{
    wchar_t* p = nullptr;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr,
                   auiError, 0, (wchar_t*)&p, 0, nullptr);
    std::string k = p ? Narrow(p) : "error " + std::to_string(auiError);
    if (p)
        LocalFree(p);
    while (!k.empty() && (k.back() == '\n' || k.back() == '\r' || k.back() == '.'))
        k.pop_back();
    return k;
}

void UseDllFolder()
{
    std::wstring kDir = SelfPath().parent_path().wstring() + L"\\viblivion";
    // Looked up: Windows 7 has them only with KB2533623.
    typedef BOOL(WINAPI * SetDefaultFn)(DWORD);
    typedef void*(WINAPI * AddFn)(const wchar_t*);
    HMODULE hKernel = GetModuleHandleW(L"kernel32.dll");
    SetDefaultFn pSetDefault = (SetDefaultFn)(void*)GetProcAddress(hKernel, "SetDefaultDllDirectories");
    AddFn pAdd = (AddFn)(void*)GetProcAddress(hKernel, "AddDllDirectory");
    if (pSetDefault && pAdd && pAdd(kDir.c_str()))
        pSetDefault(LOAD_LIBRARY_SEARCH_APPLICATION_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32 | LOAD_LIBRARY_SEARCH_USER_DIRS);
    else
        SetDllDirectoryW(kDir.c_str());
}

fs::path SelfPath()
{
    std::vector<wchar_t> ac(MAX_PATH);
    for (;;)
    {
        DWORD n = GetModuleFileNameW(nullptr, ac.data(), (DWORD)ac.size());
        if (n < ac.size())
            return fs::path(std::wstring(ac.data(), n));
        ac.resize(ac.size() * 2);
    }
}

fs::path HomeFolder()
{
    const wchar_t* p = _wgetenv(L"USERPROFILE");
    return p ? fs::path(p) : fs::path();
}

bool IsProgram(const fs::path& akPath)
{
    std::error_code ec;
    return fs::is_regular_file(akPath, ec) && !_wcsicmp(akPath.extension().c_str(), L".exe");
}

bool IsWritable(const fs::path& akPath)
{
    DWORD uiAttributes = GetFileAttributesW(akPath.c_str());
    return uiAttributes == INVALID_FILE_ATTRIBUTES || !(uiAttributes & FILE_ATTRIBUTE_READONLY);
}

int CompareNoCase(const char* apA, const char* apB) { return _stricmp(apA, apB); }

Process StartGame(const fs::path& akFolder, const fs::path& akProgram, const fs::path& akModList, const fs::path& akLog,
                  std::string& arError)
{
    // The game takes these from the launcher, which needs none of them itself.
    SetEnvironmentVariableW(L"VIBLIVION_MODS", akModList.empty() ? nullptr : akModList.c_str());
    SECURITY_ATTRIBUTES kInherit = {sizeof(kInherit), nullptr, TRUE};
    HANDLE hLog = CreateFileW(akLog.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &kInherit,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    HANDLE hNull =
        CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &kInherit, OPEN_EXISTING, 0, nullptr);
    STARTUPINFOW kStart = {sizeof(kStart)};
    kStart.dwFlags = STARTF_USESTDHANDLES;
    kStart.hStdInput = hNull;
    kStart.hStdOutput = kStart.hStdError = hLog;
    std::wstring kLine = L"\"" + akProgram.wstring() + L"\"";
    PROCESS_INFORMATION kInfo = {};
    BOOL bStarted =
        CreateProcessW(akProgram.c_str(), &kLine[0], nullptr, nullptr, TRUE,
                       CREATE_NEW_PROCESS_GROUP | DETACHED_PROCESS, nullptr, akFolder.c_str(), &kStart, &kInfo);
    DWORD uiError = GetLastError();
    if (hLog != INVALID_HANDLE_VALUE)
        CloseHandle(hLog);
    if (hNull != INVALID_HANDLE_VALUE)
        CloseHandle(hNull);
    SetEnvironmentVariableW(L"VIBLIVION_MODS", nullptr);
    if (!bStarted)
    {
        arError = ErrorText(uiError);
        return 0;
    }
    CloseHandle(kInfo.hThread);
    return (Process)kInfo.hProcess;
}

bool HasEnded(Process aiProcess, int& arCode)
{
    HANDLE h = (HANDLE)aiProcess;
    if (WaitForSingleObject(h, 0) != WAIT_OBJECT_0)
        return false;
    DWORD uiCode = 1;
    GetExitCodeProcess(h, &uiCode);
    CloseHandle(h);
    arCode = (int)uiCode;
    return true;
}

bool IsRunning(const fs::path& akProgram)
{
    std::error_code ec;
    fs::path kReal = fs::weakly_canonical(akProgram, ec);
    const std::wstring kName = akProgram.filename().wstring();
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE)
        return false;
    bool bFound = false;
    PROCESSENTRY32W kEntry = {sizeof(kEntry)};
    for (BOOL b = Process32FirstW(hSnap, &kEntry); b && !bFound; b = Process32NextW(hSnap, &kEntry))
    {
        if (_wcsicmp(kEntry.szExeFile, kName.c_str()))
            continue;
        HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, kEntry.th32ProcessID);
        if (!h)
            continue;
        wchar_t ac[MAX_PATH * 2];
        DWORD n = MAX_PATH * 2;
        if (QueryFullProcessImageNameW(h, 0, ac, &n))
            bFound = !_wcsicmp(fs::weakly_canonical(fs::path(ac), ec).c_str(), kReal.c_str());
        CloseHandle(h);
    }
    CloseHandle(hSnap);
    return bFound;
}

int RunCommand(const std::string& akCommand, const std::function<void(const char*, size_t)>& akOutput)
{
    SECURITY_ATTRIBUTES kInherit = {sizeof(kInherit), nullptr, TRUE};
    HANDLE hRead, hWrite;
    if (!CreatePipe(&hRead, &hWrite, &kInherit, 0))
        return -1;
    SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW kStart = {sizeof(kStart)};
    kStart.dwFlags = STARTF_USESTDHANDLES;
    kStart.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    kStart.hStdOutput = hWrite;
    kStart.hStdError = hWrite;
    // /s: the outer quotes go and the command stays as written.
    std::wstring kLine = L"cmd.exe /d /s /c \"" + Wide(akCommand) + L"\"";
    PROCESS_INFORMATION kInfo = {};
    BOOL bStarted =
        CreateProcessW(nullptr, &kLine[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &kStart, &kInfo);
    CloseHandle(hWrite);
    if (!bStarted)
    {
        CloseHandle(hRead);
        return -1;
    }
    char ac[4096];
    DWORD n;
    while (ReadFile(hRead, ac, sizeof(ac), &n, nullptr) && n)
        akOutput(ac, n);
    CloseHandle(hRead);
    WaitForSingleObject(kInfo.hProcess, INFINITE);
    DWORD uiCode = 1;
    GetExitCodeProcess(kInfo.hProcess, &uiCode);
    CloseHandle(kInfo.hProcess);
    CloseHandle(kInfo.hThread);
    return (int)uiCode;
}

std::string Quote(const std::string& ak) { return "\"" + ak + "\""; }
std::string Echo(const std::string& akText) { return "echo " + akText; }
std::string Null() { return "NUL"; }

void Restart()
{
    std::wstring kSelf = SelfPath().wstring(), kLine = L"\"" + kSelf + L"\"";
    STARTUPINFOW kStart = {sizeof(kStart)};
    PROCESS_INFORMATION kInfo = {};
    if (CreateProcessW(kSelf.c_str(), &kLine[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &kStart, &kInfo))
    {
        CloseHandle(kInfo.hThread);
        CloseHandle(kInfo.hProcess);
    }
    std::_Exit(0);
}

static std::vector<fs::path> RunningFiles()
{
    fs::path kSelf = SelfPath();
    return {kSelf, kSelf.parent_path() / "viblivion" / "SDL2.dll"};
}

void MoveAsideRunningFiles()
{
    std::error_code ec;
    for (const fs::path& k : RunningFiles())
    {
        fs::path kOld = k;
        kOld += ".old";
        fs::remove(kOld, ec);
        if (fs::exists(k, ec))
            fs::rename(k, kOld, ec);  // a running file can be renamed, not replaced
    }
}

void DeleteMovedAside()
{
    std::error_code ec;
    for (const fs::path& k : RunningFiles())
    {
        fs::path kOld = k;
        kOld += ".old";
        fs::remove(kOld, ec);
        if (!fs::exists(k, ec) && fs::exists(kOld, ec))  // an update that failed: the old file back
            fs::rename(kOld, k, ec);
    }
}

static std::string Pick(bool abFolder)
{
    HRESULT hInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    std::string kResult;
    IFileOpenDialog* pDialog = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_IFileOpenDialog,
                                   (void**)&pDialog)))
    {
        DWORD uiOptions = 0;
        pDialog->GetOptions(&uiOptions);
        pDialog->SetOptions(uiOptions | FOS_FORCEFILESYSTEM | (abFolder ? (DWORD)FOS_PICKFOLDERS : 0u));
        if (abFolder)
            pDialog->SetTitle(L"Choose a folder");
        else
        {
            COMDLG_FILTERSPEC kFilter = {L"Pictures", L"*.png;*.jpg;*.jpeg;*.bmp"};
            pDialog->SetFileTypes(1, &kFilter);
            pDialog->SetTitle(L"Choose a picture");
        }
        IShellItem* pItem = nullptr;
        if (SUCCEEDED(pDialog->Show(nullptr)) && SUCCEEDED(pDialog->GetResult(&pItem)))
        {
            wchar_t* pPath = nullptr;
            if (SUCCEEDED(pItem->GetDisplayName(SIGDN_FILESYSPATH, &pPath)))
            {
                kResult = Narrow(pPath);
                CoTaskMemFree(pPath);
            }
            pItem->Release();
        }
        pDialog->Release();
    }
    if (SUCCEEDED(hInit))
        CoUninitialize();
    return kResult;
}

std::string PickFolder() { return Pick(true); }
std::string PickPicture() { return Pick(false); }

std::string FileUrl(const fs::path& akPath) { return "file:///" + akPath.generic_string(); }

#else  // Linux

void UseDllFolder() {}

fs::path SelfPath()
{
    std::error_code ec;
    return fs::read_symlink("/proc/self/exe", ec);
}

fs::path HomeFolder()
{
    const char* p = getenv("HOME");
    return p ? fs::path(p) : fs::path();
}

bool IsProgram(const fs::path& akPath)
{
    std::error_code ec;
    return fs::is_regular_file(akPath, ec) && !access(akPath.c_str(), X_OK);
}

bool IsWritable(const fs::path& akPath) { return !access(akPath.c_str(), W_OK); }

int CompareNoCase(const char* apA, const char* apB) { return strcasecmp(apA, apB); }

Process StartGame(const fs::path& akFolder, const fs::path& akProgram, const fs::path& akModList, const fs::path& akLog,
                  std::string& arError)
{
    // The child reports a failed chdir or exec through the pipe; a started game closes it.
    int aiPipe[2];
    if (pipe2(aiPipe, O_CLOEXEC))
    {
        arError = strerror(errno);
        return 0;
    }
    std::string kLog = akLog.string(), kProgram = akProgram.string(), kFolder = akFolder.string();
    pid_t iPid = fork();
    if (!iPid)
    {
        setsid();  // the game outlives the launcher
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
    {
        arError = strerror(iError);
        return 0;
    }
    return (Process)iPid;
}

bool HasEnded(Process aiProcess, int& arCode)
{
    int iStatus = 0;
    if (waitpid((pid_t)aiProcess, &iStatus, WNOHANG) != (pid_t)aiProcess)
        return false;
    arCode = WIFSIGNALED(iStatus) ? 128 + WTERMSIG(iStatus) : WEXITSTATUS(iStatus);
    return true;
}

bool IsRunning(const fs::path& akProgram)
{
    std::error_code ec, ecLink;
    fs::path kReal = fs::canonical(akProgram, ec);
    for (fs::directory_iterator it("/proc", ec), kEnd; !ec && it != kEnd; it.increment(ec))
    {
        char c = it->path().filename().string()[0];
        if (c < '0' || c > '9')
            continue;
        std::string kExe = fs::read_symlink(it->path() / "exe", ecLink).string();
        size_t uiDeleted = kExe.rfind(" (deleted)");  // rebuilt while it runs
        if (!ecLink && kExe.substr(0, uiDeleted) == kReal.string())
            return true;
    }
    return false;
}

int RunCommand(const std::string& akCommand, const std::function<void(const char*, size_t)>& akOutput)
{
    FILE* p = popen(akCommand.c_str(), "r");
    if (!p)
        return -1;
    char ac[4096];
    size_t n;
    while ((n = fread(ac, 1, sizeof(ac), p)) > 0)
        akOutput(ac, n);
    int iStatus = pclose(p);
    return iStatus == -1 ? -1 : WIFEXITED(iStatus) ? WEXITSTATUS(iStatus) : -1;
}

std::string Quote(const std::string& ak)
{
    std::string k = "'";
    for (char c : ak)
        k += c == '\'' ? std::string("'\\''") : std::string(1, c);
    return k + "'";
}

std::string Echo(const std::string& akText) { return "echo " + Quote(akText); }
std::string Null() { return "/dev/null"; }

void Restart()
{
    const std::string kSelf = SelfPath().string();
    execl(kSelf.c_str(), kSelf.c_str(), (char*)nullptr);
    std::_Exit(1);
}

void MoveAsideRunningFiles() {}
void DeleteMovedAside() {}

static std::string Dialog(const std::string& akKde, const std::string& akGnome)
{
    std::string kResult = RunCommandText("if command -v kdialog >/dev/null; then kdialog " + akKde +
                                         "; else zenity --file-selection " + akGnome + "; fi 2>/dev/null");
    while (!kResult.empty() && kResult.back() == '\n')
        kResult.pop_back();
    return kResult;
}

std::string PickFolder()
{
    return Dialog("--title 'Choose a folder' --getexistingdirectory \"$HOME\"",
                  "--directory --title='Choose a folder'");
}

std::string PickPicture()
{
    return Dialog("--title 'Choose a picture' --getopenfilename \"$HOME\" 'image/png image/jpeg image/bmp'",
                  "--title='Choose a picture' --file-filter='*.png *.jpg *.jpeg *.bmp *.PNG *.JPG *.JPEG *.BMP'");
}

std::string FileUrl(const fs::path& akPath) { return "file://" + akPath.string(); }

#endif

std::string RunCommandText(const std::string& akCommand)
{
    std::string k;
    RunCommand(akCommand, [&](const char* ap, size_t n) { k.append(ap, n); });
    return k;
}
}  // namespace plat
