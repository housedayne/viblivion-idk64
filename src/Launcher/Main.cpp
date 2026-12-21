// idk64 Launcher: checks that the game can start, edits its main settings and starts it. A program of its own, on SDL2
// and Dear ImGui, that shares no code with the game.
#include "Art.h"
#include "Game.h"
#include "IniFile.h"
#include "Mo2.h"
#include "Settings.h"

#include "Fonts/Fonts.h"
#include <backends/imgui_impl_sdl2.h>
#include <backends/imgui_impl_sdlrenderer2.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <SDL.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>

namespace fs = std::filesystem;

static const char kTitle[] = "idk64 Launcher";

// On the parchment.
static const ImU32 kInk = IM_COL32(44, 30, 20, 255);
static const ImU32 kFaded = IM_COL32(100, 74, 50, 255);
static const ImU32 kMoss = IM_COL32(58, 92, 40, 255);
static const ImU32 kOchre = IM_COL32(146, 82, 8, 255);
static const ImU32 kBlood = IM_COL32(126, 32, 22, 255);
// On the dark background and the banner.
static const ImU32 kPale = IM_COL32(230, 217, 190, 255);
static const ImU32 kAsh = IM_COL32(170, 156, 136, 255);
static const ImU32 kEmber = IM_COL32(244, 172, 88, 255);
static const ImU32 kSoot = IM_COL32(20, 15, 13, 255); // the background itself

static ImVec4 Vec(ImU32 auiColor, float afAlpha = 1.0f)
{
    ImVec4 k = ImGui::ColorConvertU32ToFloat4(auiColor);
    k.w *= afAlpha;
    return k;
}

struct Change
{
    const char* pSection;
    const char* pKey;
    std::string kValue;
};

struct App
{
    IniFile kConfig; // the launcher's own settings
    fs::path kGameFolder, kProgram, kSettingsFolder;
    std::vector<fs::path> kPrograms;
    std::vector<game::Check> kChecks;
    game::Check kVulkan;
    IniFile kIni;
    bool bIniLoaded = false;
    std::vector<Change> kChanges; // not yet written

    // Mods from Mod Organizer 2.
    bool bMods = false;
    std::string kProfile;
    mo2::Setup kSetup;
    mo2::Profile kMods;
    bool bSetup = false, bProfile = false; // what was read
    std::string kModsError;
    bool bKnowsMods = false;
    fs::path kChecked; // the program bKnowsMods is about, at kCheckedTime
    fs::file_time_type kCheckedTime;
    std::vector<fs::path> kSetups; // found on this computer
    char acMo2[1024] = "";

    pid_t iGame = 0;
    Uint32 uiStarted = 0;
    bool bRunning = false;
    Uint32 uiNextLook = 0;
    std::string kNote; // one line under the title
    bool bNoteBad = false;

    int iPage = -1; // -1 the start page, -2 mods, else kaPages
    bool bPickMo2 = false; // what the folder picker is open for
    bool bSettingsOpen = false, bAdditionsOpen = false; // menu lines
    const Setting* pBinding = nullptr;
    char acFolder[1024] = "";
    float fZoom = 1.0f;
    bool bFontsDirty = true;
    ImFont* pTitle = nullptr;
    ImFont* pHeading = nullptr;

    // The folder picker runs outside the interface's thread.
    std::atomic<bool> bPicking{false};
    std::mutex kPickLock;
    std::string kPicked;
};

static App g;

static float Px(float afSize) { return afSize * g.fZoom; }

static void Note(const std::string& akText, bool abBad = false)
{
    g.kNote = akText;
    g.bNoteBad = abBad;
}

static void SaveConfig()
{
    char acZoom[16];
    snprintf(acZoom, sizeof(acZoom), "%.2f", g.fZoom);
    g.kConfig.Set("Launcher", "GameFolder", g.kGameFolder.string());
    g.kConfig.Set("Launcher", "Program", g.kProgram.string());
    g.kConfig.Set("Launcher", "Zoom", acZoom);
    g.kConfig.Set("Mods", "Use", g.bMods ? "1" : "0");
    g.kConfig.Set("Mods", "MO2", g.kSetup.kFolder.string());
    g.kConfig.Set("Mods", "Profile", g.kProfile);
    std::string kError;
    if (!g.kConfig.Save(game::StateFolder() / "launcher.ini", kError))
        Note(kError, true);
}

// Oblivion.ini, or the original defaults the game would copy on its first start.
static bool LoadIni(IniFile& arIni)
{
    fs::path kIni = game::FindFile(g.kSettingsFolder, "Oblivion.ini");
    if (!kIni.empty())
        return arIni.Load(kIni);
    fs::path kDefault = game::FindFile(g.kGameFolder, "Oblivion_default.ini");
    return !kDefault.empty() && arIni.Load(kDefault);
}

// The mods in use, read afresh: MO2 may have changed them.
static void ReadMods()
{
    g.kModsError.clear();
    if (!g.kSetup.kFolder.empty())
    {
        fs::path kFolder = g.kSetup.kFolder;
        g.bSetup = mo2::Open(kFolder, g.kSetup, g.kModsError);
        auto& rNames = g.kSetup.kProfileNames;
        if (g.bSetup && std::find(rNames.begin(), rNames.end(), g.kProfile) == rNames.end())
            g.kProfile = g.kSetup.kSelected;
    }
    g.bProfile = g.bSetup && mo2::LoadProfile(g.kSetup, g.kProfile, g.kMods, g.kModsError);
    std::error_code ec;
    fs::file_time_type kTime = fs::last_write_time(g.kProgram, ec);
    if (g.bSetup && (g.kChecked != g.kProgram || g.kCheckedTime != kTime))
    {
        g.bKnowsMods = game::KnowsMods(g.kProgram);
        g.kChecked = g.kProgram;
        g.kCheckedTime = kTime;
    }
}

static bool UsesMods() { return g.bMods && g.bProfile; }

static void Refresh()
{
    g.kPrograms = game::FindPrograms(g.kGameFolder);
    if (std::find(g.kPrograms.begin(), g.kPrograms.end(), g.kProgram) == g.kPrograms.end())
        g.kProgram = g.kPrograms.empty() ? fs::path() : g.kPrograms[0];
    g.kSettingsFolder =
        game::IsGameFolder(g.kGameFolder) ? game::SettingsFolder(g.kGameFolder, g.kProgram) : fs::path();
    ReadMods();
    if (UsesMods() && !g.kSettingsFolder.empty())
    {
        // As in MO2: the profile's own ini when it has one, else the ini of the prefix MO2 runs in.
        if (!g.kMods.kIni.empty())
            g.kSettingsFolder = g.kMods.kIni.parent_path();
        else if (!g.kSetup.kUserFolder.empty())
            g.kSettingsFolder = g.kSetup.kUserFolder;
    }
    g.bIniLoaded = !g.kSettingsFolder.empty() && LoadIni(g.kIni);
    g.kChecks = game::CheckFiles(g.kGameFolder, g.kProgram, g.kSettingsFolder);
    g.bRunning = game::IsRunning(g.kProgram);
}

static void SetGameFolder(const fs::path& akPicked)
{
    fs::path kFolder = game::NormalizeFolder(akPicked);
    if (!game::IsGameFolder(kFolder))
    {
        Note("Oblivion.esm isn't in a Data folder there", true);
        return;
    }
    g.kGameFolder = kFolder;
    snprintf(g.acFolder, sizeof(g.acFolder), "%s", kFolder.c_str());
    Refresh();
    SaveConfig();
    Note("");
}

// Applies the pending changes to the file as it is now, so edits made elsewhere meanwhile survive.
static void WriteChanges()
{
    if (g.kChanges.empty())
        return;
    IniFile kFresh;
    std::string kError;
    std::error_code ec;
    if (!LoadIni(kFresh))
        kError = "Couldn't read Oblivion.ini";
    else
    {
        fs::path kIni = game::FindFile(g.kSettingsFolder, "Oblivion.ini");
        if (kIni.empty())
        {
            fs::create_directories(g.kSettingsFolder, ec);
            kIni = g.kSettingsFolder / "Oblivion.ini";
        }
        else
        {
            // The ini as it was before the launcher ever touched it.
            fs::path kBackup = g.kSettingsFolder / "Oblivion.ini.before-launcher";
            if (!fs::exists(kBackup, ec))
                fs::copy_file(kIni, kBackup, ec);
            if (ec)
                kError = "Couldn't back up Oblivion.ini, so nothing was changed";
        }
        for (const Change& k : g.kChanges)
            kFresh.Set(k.pSection, k.pKey, k.kValue);
        if (kError.empty())
            kFresh.Save(kIni, kError);
    }
    g.kChanges.clear();
    if (kError.empty())
        Note("Settings saved");
    else
        Note(kError, true);
    g.bIniLoaded = LoadIni(g.kIni);
}

// ---------------------------------------------------------------------------------------------------------------------
// Settings

static float Value(const Setting& akSetting)
{
    std::string kValue;
    return g.kIni.Get(akSetting.pSection, akSetting.pKey, kValue) ? (float)atof(kValue.c_str()) : akSetting.fDefault;
}

static void Store(const Setting& akSetting, float afValue)
{
    char ac[32];
    if (akSetting.pKey[0] == 'f')
        snprintf(ac, sizeof(ac), "%.4f", afValue);  // as the game writes them
    else
        snprintf(ac, sizeof(ac), "%d", (int)lroundf(afValue));
    g.kIni.Set(akSetting.pSection, akSetting.pKey, ac);
    for (Change& k : g.kChanges)
        if (k.pKey == akSetting.pKey)
        {
            k.kValue = ac;
            return;
        }
    g.kChanges.push_back({akSetting.pSection, akSetting.pKey, ac});
}

// Whether every setting this one depends on is set so that it matters.
static bool Applies(const Page& akPage, const Setting& akSetting)
{
    if (!akSetting.pNeeds)
        return true;
    for (int i = 0; i < akPage.iCount; ++i)
        if (!strcmp(akPage.pSettings[i].pKey, akSetting.pNeeds))
            return (Value(akPage.pSettings[i]) != 0.0f) == (akSetting.iNeedsValue != 0) &&
                   Applies(akPage, akPage.pSettings[i]);
    return true;
}

static void DrawSetting(const Page& akPage, const Setting& akSetting)
{
    ImGui::PushID(akSetting.pKey);
    ImGui::BeginDisabled(!Applies(akPage, akSetting));
    float fValue = Value(akSetting), fControl = Px(270);
    float fStart = ImGui::GetCursorPosX(), fWidth = ImGui::GetContentRegionAvail().x;

    ImGui::BeginGroup();
    ImGui::AlignTextToFramePadding();
    ImGui::PushTextWrapPos(fStart + fWidth - fControl - Px(16));
    ImGui::TextWrapped("%s", akSetting.pLabel);
    if (*akSetting.pHelp)
    {
        ImGui::PushStyleColor(ImGuiCol_Text, kFaded);
        ImGui::TextWrapped("%s", akSetting.pHelp);
        ImGui::PopStyleColor();
    }
    ImGui::PopTextWrapPos();
    ImGui::EndGroup();
    ImGui::SameLine(fStart + fWidth - fControl);
    ImGui::SetNextItemWidth(fControl);

    switch (akSetting.eType)
    {
        case Setting::TOGGLE:
        {
            bool b = fValue != 0.0f;
            if (ImGui::Checkbox(b ? "On" : "Off", &b))
                Store(akSetting, b);
            break;
        }
        case Setting::WHOLE:
        {
            int i = (int)lroundf(fValue);
            if (ImGui::SliderInt("##v", &i, (int)akSetting.fMin, (int)akSetting.fMax, akSetting.pFormat,
                                 ImGuiSliderFlags_AlwaysClamp))
                Store(akSetting, (float)i);
            break;
        }
        case Setting::NUMBER:
            if (ImGui::SliderFloat("##v", &fValue, akSetting.fMin, akSetting.fMax, akSetting.pFormat,
                                   ImGuiSliderFlags_AlwaysClamp))
                Store(akSetting, fValue);
            break;
        case Setting::PIXELS:
        {
            int i = (int)fValue;
            ImGui::InputInt("##v", &i, 0);
            if (ImGui::IsItemDeactivatedAfterEdit())
                Store(akSetting, ImClamp((float)i, akSetting.fMin, akSetting.fMax));
            break;
        }
        case Setting::CHOICE:
        {
            std::vector<std::string> kNames(1);
            for (const char* p = akSetting.pChoices; *p; ++p)
                if (*p == '|')
                    kNames.emplace_back();
                else
                    kNames.back() += *p;
            int iValue = (int)fValue;
            std::string kCurrent = std::to_string(iValue);  // a value set by hand
            for (size_t i = 0; i < kNames.size(); ++i)
                if (akSetting.aiValues[i] == iValue)
                    kCurrent = kNames[i];
            if (ImGui::BeginCombo("##v", kCurrent.c_str()))
            {
                for (size_t i = 0; i < kNames.size(); ++i)
                    if (ImGui::Selectable(kNames[i].c_str(), akSetting.aiValues[i] == iValue))
                        Store(akSetting, (float)akSetting.aiValues[i]);
                ImGui::EndCombo();
            }
            break;
        }
        case Setting::KEY:
        {
            bool bBinding = g.pBinding == &akSetting;
            std::string kLabel = bBinding ? "Press a key (Esc for none)" : DirectInputName((int)fValue);
            if (ImGui::Button((kLabel + "##v").c_str(), ImVec2(fControl, 0)))
                g.pBinding = bBinding ? nullptr : &akSetting;
            break;
        }
    }
    ImGui::EndDisabled();
    ImGui::PopID();
    ImGui::Dummy(ImVec2(0, Px(4)));
}

static void Heading(const char* apText)
{
    ImGui::PushFont(g.pHeading);
    ImGui::PushStyleColor(ImGuiCol_Text, kBlood);
    ImGui::TextUnformatted(apText);
    ImGui::PopStyleColor();
    ImGui::PopFont();
    art::Rule(ImGui::GetWindowDrawList(), ImGui::GetCursorScreenPos(), ImGui::GetContentRegionAvail().x, g.fZoom);
    ImGui::Dummy(ImVec2(0, Px(5)));
}

static void DrawSettingsPage(const Page& akPage)
{
    if (!g.bIniLoaded)
    {
        Heading("Nothing to change yet");
        ImGui::TextWrapped("%s", g.kSettingsFolder.empty() ? "Choose Oblivion's folder on the Start page first."
                                                           : "Start the game once so that it creates Oblivion.ini.");
        return;
    }
    if (g.bRunning)
    {
        ImGui::PushStyleColor(ImGuiCol_Text, kBlood);
        ImGui::TextWrapped(
            "The game is running. It saves its own settings when it closes, so change these afterwards.");
        ImGui::PopStyleColor();
        ImGui::Dummy(ImVec2(0, Px(6)));
    }
    ImGui::BeginDisabled(g.bRunning);
    for (int i = 0; i < akPage.iCount; ++i)
    {
        const Setting& kSetting = akPage.pSettings[i];
        if (!i || strcmp(akPage.pSettings[i - 1].pGroup, kSetting.pGroup))
        {
            if (i)
                ImGui::Dummy(ImVec2(0, Px(12)));
            Heading(kSetting.pGroup);
        }
        DrawSetting(akPage, kSetting);
    }
    ImGui::Dummy(ImVec2(0, Px(8)));
    if (ImGui::Button("Reset this page"))
        for (int i = 0; i < akPage.iCount; ++i)
            if (akPage.pSettings[i].eType != Setting::PIXELS &&
                Value(akPage.pSettings[i]) != akPage.pSettings[i].fDefault)
                Store(akPage.pSettings[i], akPage.pSettings[i].fDefault);
    ImGui::EndDisabled();
}

// ---------------------------------------------------------------------------------------------------------------------
// Start page

static void PickFolder(bool abMo2)
{
    if (g.bPicking.exchange(true))
        return;
    g.bPickMo2 = abMo2;
    std::thread([] {
        std::string kResult;
        FILE* p = popen("{ command -v kdialog >/dev/null && kdialog --title 'Oblivion folder' "
                        "--getexistingdirectory \"$HOME\"; } 2>/dev/null || { command -v kdialog >/dev/null || "
                        "zenity --file-selection --directory --title='Oblivion folder'; } 2>/dev/null",
                        "r");
        char ac[1024];
        while (p && fgets(ac, sizeof(ac), p))
            kResult += ac;
        if (p)
            pclose(p);
        while (!kResult.empty() && kResult.back() == '\n')
            kResult.pop_back();
        {
            std::lock_guard<std::mutex> kGuard(g.kPickLock);
            g.kPicked = kResult;
        }
        g.bPicking = false;
    }).detach();
}

static std::string Report()
{
    std::string k = std::string(kTitle) + " report\nGame folder: " + g.kGameFolder.string() +
                    "\nProgram: " + g.kProgram.string() + "\nSettings: " + g.kSettingsFolder.string() + "\n";
    auto Add = [&](const game::Check& akCheck) {
        static const char* const kapStates[] = {"ok", "warning", "FAILED"};
        k += std::string(kapStates[akCheck.eState]) + ": " + akCheck.kText + "\n";
    };
    for (const game::Check& kCheck : g.kChecks)
        Add(kCheck);
    Add(g.kVulkan);
    if (UsesMods())
        k += "Mods: MO2 profile " + g.kProfile + " in " + g.kSetup.kFolder.string() + ", " +
             std::to_string(g.kMods.kMods.size()) + " mods, " + std::to_string(g.kMods.kPlugins.size()) + " plugins\n";
    return k + "Last message: " + g.kNote + "\n";
}

static void DrawCheck(const game::Check& akCheck)
{
    ImU32 uiColor = akCheck.eState == game::Check::OK        ? kMoss
                    : akCheck.eState == game::Check::WARNING ? kOchre
                                                             : kBlood;
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    ImVec2 k = ImGui::GetCursorScreenPos();
    float s = Px(9), fTop = k.y + ImGui::GetTextLineHeight() * 0.5f;
    if (akCheck.eState == game::Check::OK)
    {
        ImVec2 akTick[] = {{k.x, fTop}, {k.x + s * 0.4f, fTop + s * 0.4f}, {k.x + s * 1.2f, fTop - s * 0.5f}};
        pDraw->AddPolyline(akTick, 3, uiColor, 0, Px(2));
    }
    else
    {
        pDraw->AddLine({k.x + s * 0.6f, fTop - s * 0.7f}, {k.x + s * 0.6f, fTop + s * 0.2f}, uiColor, Px(2.5f));
        pDraw->AddCircleFilled({k.x + s * 0.6f, fTop + s * 0.7f}, Px(1.7f), uiColor);
    }
    ImGui::Indent(Px(24));
    ImGui::TextWrapped("%s", akCheck.kText.c_str());
    if (!akCheck.kFix.empty())
    {
        ImGui::PushStyleColor(ImGuiCol_Text, kFaded);
        ImGui::TextWrapped("%s", akCheck.kFix.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::Unindent(Px(24));
    ImGui::Dummy(ImVec2(0, Px(2)));
}

static void DrawStartPage()
{
    Heading("Oblivion's folder");
    float fButton = Px(110);
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - fButton - ImGui::GetStyle().ItemSpacing.x);
    if (ImGui::InputTextWithHint("##folder", "The folder that holds Data", g.acFolder, sizeof(g.acFolder),
                                 ImGuiInputTextFlags_EnterReturnsTrue))
        SetGameFolder(g.acFolder);
    ImGui::SameLine();
    ImGui::BeginDisabled(g.bPicking);
    if (ImGui::Button("Choose...", ImVec2(fButton, 0)))
        PickFolder(false);
    ImGui::EndDisabled();

    if (g.kPrograms.size() > 1)
    {
        ImGui::Dummy(ImVec2(0, Px(10)));
        Heading("Which build to play");
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (ImGui::BeginCombo("##program", g.kProgram.c_str()))
        {
            for (const fs::path& k : g.kPrograms)
                if (ImGui::Selectable(k.c_str(), k == g.kProgram))
                {
                    g.kProgram = k;
                    Refresh();
                    SaveConfig();
                    break;
                }
            ImGui::EndCombo();
        }
    }

    ImGui::Dummy(ImVec2(0, Px(14)));
    Heading("Ready to play?");
    for (const game::Check& kCheck : g.kChecks)
        DrawCheck(kCheck);
    DrawCheck(g.kVulkan);

    ImGui::Dummy(ImVec2(0, Px(14)));
    if (ImGui::Button("Collect logs"))
    {
        std::string kError;
        fs::path kArchive = game::CollectLogs(g.kGameFolder, g.kProgram, g.kSettingsFolder, Report(), kError);
        if (kArchive.empty())
            Note(kError, true);
        else
        {
            Note("Saved " + kArchive.filename().string());
            SDL_OpenURL(("file://" + kArchive.parent_path().string()).c_str());
        }
    }
    if (!g.kSettingsFolder.empty())
    {
        ImGui::SameLine();
        if (ImGui::Button("Open saves and settings"))
            SDL_OpenURL(("file://" + g.kSettingsFolder.string()).c_str());
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Mods page

static void SetMo2Folder(const fs::path& akPicked)
{
    mo2::Setup kSetup;
    std::string kError;
    if (!mo2::Open(akPicked, kSetup, kError))
    {
        Note(kError, true);
        return;
    }
    g.kSetup = kSetup;
    g.kProfile = kSetup.kSelected;
    g.bMods = true;
    snprintf(g.acMo2, sizeof(g.acMo2), "%s", kSetup.kFolder.c_str());
    Refresh();
    SaveConfig();
    Note("Using the MO2 profile " + g.kProfile);
}

static std::string Count(size_t auiCount, const char* apOne, const char* apMany)
{
    return std::to_string(auiCount) + " " + (auiCount == 1 ? apOne : apMany);
}

static void DrawModsPage()
{
    Heading("Mod Organizer 2");
    ImGui::TextWrapped("Plays with the mods, plugins and load order of an MO2 profile. Install and sort mods in MO2 as "
                       "usual; they are read again each time you press Play.");
    ImGui::Dummy(ImVec2(0, Px(4)));
    float fButton = Px(110);
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - fButton - ImGui::GetStyle().ItemSpacing.x);
    if (ImGui::InputTextWithHint("##mo2", "The MO2 folder, with mods and profiles in it", g.acMo2, sizeof(g.acMo2),
                                 ImGuiInputTextFlags_EnterReturnsTrue))
        SetMo2Folder(g.acMo2);
    ImGui::SameLine();
    ImGui::BeginDisabled(g.bPicking);
    if (ImGui::Button("Choose...##mo2", ImVec2(fButton, 0)))
        PickFolder(true);
    ImGui::EndDisabled();

    if (!g.bSetup)
    {
        if (!g.kModsError.empty())
            DrawCheck({game::Check::FAILED, g.kModsError, ""});
        if (!g.kSetups.empty())
        {
            ImGui::Dummy(ImVec2(0, Px(10)));
            Heading("Found on this computer");
            for (const fs::path& k : g.kSetups)
                if (ImGui::Button(k.c_str()))
                {
                    SetMo2Folder(k);
                    break;
                }
        }
        return;
    }

    ImGui::Dummy(ImVec2(0, Px(6)));
    ImGui::BeginDisabled(g.bRunning);
    if (ImGui::Checkbox("Play with mods", &g.bMods))
    {
        Refresh();
        SaveConfig();
    }
    ImGui::SameLine(0, Px(30));
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Profile");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::BeginCombo("##profile", g.kProfile.c_str()))
    {
        for (const std::string& k : g.kSetup.kProfileNames)
            if (ImGui::Selectable(k.c_str(), k == g.kProfile))
            {
                g.kProfile = k;
                Refresh();
                SaveConfig();
                break;
            }
        ImGui::EndCombo();
    }
    ImGui::EndDisabled();
    ImGui::Dummy(ImVec2(0, Px(6)));
    if (!g.bProfile)
    {
        DrawCheck({game::Check::FAILED, g.kModsError, ""});
        return;
    }

    ImGui::BeginDisabled(!g.bMods);
    std::string kMissing, kDll;
    size_t uiMissing = 0, uiDll = 0;
    for (const mo2::Mod& k : g.kMods.kMods)
    {
        if (k.bMissing)
            kMissing += (uiMissing++ ? ", " : "") + k.kName;
        if (k.bDll)
            kDll += (uiDll++ ? ", " : "") + k.kName;
    }
    if (!g.bKnowsMods)
        DrawCheck({game::Check::FAILED, "This build of the game is too old for mods",
                   "Build the newest one: git pull, then cmake --build build/linux-dev"});
    DrawCheck({game::Check::OK,
               Count(g.kMods.kMods.size() - uiMissing, "mod", "mods") + " and " +
                   Count(g.kMods.kPlugins.size(), "plugin", "plugins") + " are on",
               ""});
    if (uiMissing)
        DrawCheck(
            {game::Check::WARNING, Count(uiMissing, "mod isn't", "mods aren't") + " in the mods folder", kMissing});
    if (uiDll)
        DrawCheck({game::Check::WARNING, Count(uiDll, "mod has", "mods have") + " an OBSE plugin (.dll)",
                   "The 64-bit game can't load those, so these may not work or only in part: " + kDll});
    fs::path kSaves = g.kSettingsFolder / "Saves";
    if (!g.kMods.kSaves.empty())
        kSaves = g.kMods.kSaves;
    else if (!g.kSetup.kUserFolder.empty())
        kSaves = g.kSetup.kUserFolder / "Saves";
    else if (!g.kMods.kIni.empty())
        kSaves = game::SettingsFolder(g.kGameFolder, g.kProgram) / "Saves";
    if (g.bMods)
        DrawCheck({game::Check::OK, "Saves and settings in use",
                   "Saves: " + kSaves.string() + "\nSettings: " + g.kSettingsFolder.string()});

    ImGui::Dummy(ImVec2(0, Px(8)));
    Heading("Mods");
    ImGui::PushStyleColor(ImGuiCol_Text, kFaded);
    ImGui::TextWrapped("Lower ones replace the files of those above them, as in MO2.");
    ImGui::PopStyleColor();
    auto Line = [](size_t auiNumber, const std::string& akName, bool abMark) {
        ImGui::PushStyleColor(ImGuiCol_Text, kFaded);
        ImGui::Text("%d", (int)auiNumber);
        ImGui::PopStyleColor();
        ImGui::SameLine(Px(44));
        if (abMark)
            ImGui::PushStyleColor(ImGuiCol_Text, kOchre);
        ImGui::TextWrapped("%s", akName.c_str());
        if (abMark)
            ImGui::PopStyleColor();
    };
    size_t uiCount = g.kMods.kMods.size();
    for (size_t i = 0; i < uiCount; ++i)
    {
        const mo2::Mod& k = g.kMods.kMods[uiCount - 1 - i];
        Line(i + 1, k.kName, k.bMissing || k.bDll);
    }
    ImGui::Dummy(ImVec2(0, Px(12)));
    Heading("Plugins, in load order");
    for (size_t i = 0; i < g.kMods.kPlugins.size(); ++i)
        Line(i + 1, g.kMods.kPlugins[i], false);
    ImGui::EndDisabled();
}

// ---------------------------------------------------------------------------------------------------------------------
// Banner, layout

static bool CanPlay()
{
    if (g.bRunning)  // a failed Vulkan check only warns: the game itself has the last word
        return false;
    for (const game::Check& k : g.kChecks)
        if (k.eState == game::Check::FAILED)
            return false;
    return true;
}

static void Play()
{
    WriteChanges();
    if (g.bNoteBad && !g.kNote.empty())
        Note("");
    std::string kError;
    g.bRunning = game::IsRunning(g.kProgram);
    if (g.bRunning)
        return;
    fs::path kList;
    if (g.bMods)
    {
        Refresh();
        if (!g.bProfile || !g.bKnowsMods)
        {
            Note(g.bProfile ? "This build is too old for mods" : "The mods couldn't be read; see the Mods page", true);
            g.iPage = -2;
            return;
        }
        // The game finds its ini and saves by its own rules, so whatever differs from them is named.
        fs::path kOwn = game::SettingsFolder(g.kGameFolder, g.kProgram);
        fs::path kIni = g.kSettingsFolder == kOwn ? fs::path() : game::FindFile(g.kSettingsFolder, "Oblivion.ini");
        fs::path kSaves = g.kMods.kSaves;
        if (kSaves.empty() && !g.kSetup.kUserFolder.empty() && g.kSetup.kUserFolder != kOwn)
            kSaves = g.kSetup.kUserFolder / "Saves";
        kList = mo2::WriteList(g.kSetup, g.kMods, kIni, kSaves, game::StateFolder(), kError);
        if (kList.empty())
        {
            Note(kError, true);
            return;
        }
    }
    g.iGame = game::Start(g.kGameFolder, g.kProgram, kList, kError);
    if (g.iGame < 0)
    {
        g.iGame = 0;
        Note("The game couldn't start: " + kError, true);
        return;
    }
    g.bRunning = true;
    g.uiStarted = SDL_GetTicks();
    Note("");
}

// Follows a game started here, and looks now and then for one started elsewhere.
static void WatchGame()
{
    if (g.iGame > 0)
    {
        int iStatus = 0;
        if (waitpid(g.iGame, &iStatus, WNOHANG) != g.iGame)
            return;
        g.iGame = 0;
        Uint32 uiSeconds = (SDL_GetTicks() - g.uiStarted) / 1000;
        Refresh();  // the game may have written its ini
        if (WIFSIGNALED(iStatus) || WEXITSTATUS(iStatus))
        {
            char ac[128];
            snprintf(ac, sizeof(ac), "The game stopped with an error after %u seconds. Collect logs has the details.",
                     (unsigned)uiSeconds);
            Note(ac, true);
            g.iPage = -1;
        }
    }
    else if (SDL_TICKS_PASSED(SDL_GetTicks(), g.uiNextLook))
    {
        g.uiNextLook = SDL_GetTicks() + 2000;
        bool bWas = g.bRunning;
        g.bRunning = game::IsRunning(g.kProgram);
        if (bWas && !g.bRunning)
            Refresh();
    }
}

// One line of the menu on the left. apOpen, for a line that holds others, gets an arrow and is flipped by a press.
static bool NavButton(const char* apText, bool abOn, int aiLevel = 0, bool* apOpen = nullptr)
{
    ImVec2 kSize(ImGui::GetContentRegionAvail().x, Px(aiLevel ? 34 : 38));
    ImVec2 k = ImGui::GetCursorScreenPos();
    ImVec2 kPadding(Px(22 + 18.0f * aiLevel), ImGui::GetStyle().FramePadding.y);
    ImGui::PushStyleColor(ImGuiCol_Text, abOn ? kEmber : kPale);
    ImGui::PushStyleColor(ImGuiCol_Button, 0);
    ImGui::PushStyleColor(ImGuiCol_Border, 0);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, Vec(kEmber, 0.13f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, Vec(kEmber, 0.22f));
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0, 0.5f));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, kPadding);
    bool bPressed = ImGui::Button(apText, kSize);
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(5);
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    if (abOn)
    {
        ImVec2 kMark(k.x + kPadding.x - Px(12), k.y + kSize.y * 0.5f);
        float s = Px(5);
        pDraw->AddQuadFilled({kMark.x, kMark.y - s}, {kMark.x + s, kMark.y}, {kMark.x, kMark.y + s},
                             {kMark.x - s, kMark.y}, kEmber);
    }
    if (apOpen)
    {
        float s = Px(4), x = k.x + kSize.x - Px(16), y = k.y + kSize.y * 0.5f;
        ImVec2 akDown[] = {{x - s, y - s * 0.5f}, {x, y + s * 0.5f}, {x + s, y - s * 0.5f}};
        ImVec2 akRight[] = {{x - s * 0.5f, y - s}, {x + s * 0.5f, y}, {x - s * 0.5f, y + s}};
        pDraw->AddPolyline(*apOpen ? akDown : akRight, 3, abOn ? kEmber : kAsh, 0, Px(1.5f));
        if (bPressed)
            *apOpen = !*apOpen;
    }
    return bPressed;
}

// Start, then Settings with its pages and, inside it, idk64-additions with the fork's own. A closed line lights up for
// the page hidden in it.
static void DrawNav()
{
    int iPage = g.iPage;
    auto Pages = [&](bool abAdditions, int aiLevel) {
        for (int i = 0; i < kiPageCount; ++i)
            if (kaPages[i].bAddition == abAdditions && NavButton(kaPages[i].pName, iPage == i, aiLevel))
                g.iPage = i;
    };
    if (NavButton("Start", iPage == -1))
        g.iPage = -1;
    if (NavButton("Mods", iPage == -2))
        g.iPage = -2;
    NavButton("Settings", iPage >= 0 && !g.bSettingsOpen, 0, &g.bSettingsOpen);
    if (g.bSettingsOpen)
    {
        Pages(false, 1);
        NavButton("idk64-additions", iPage >= 0 && kaPages[iPage].bAddition && !g.bAdditionsOpen, 1, &g.bAdditionsOpen);
        if (g.bAdditionsOpen)
            Pages(true, 2);
    }
    if (g.iPage != iPage)
        g.pBinding = nullptr;
}

static void DrawWindow()
{
    ImGuiIO& kIO = ImGui::GetIO();
    ImGui::SetNextWindowPos({0, 0});
    ImGui::SetNextWindowSize(kIO.DisplaySize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("main", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                     ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleVar();

    float fBanner = Px(170), fPad = Px(28);
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    ImVec2 kSize = kIO.DisplaySize;
    art::Banner(pDraw, {0, 0}, {kSize.x, fBanner}, g.fZoom);
    art::Beam(pDraw, {0, fBanner - Px(12)}, {kSize.x, fBanner}, g.fZoom);

    ImGui::SetCursorPos({fPad, Px(18)});
    ImGui::PushFont(g.pTitle);
    ImGui::PushStyleColor(ImGuiCol_Text, kPale);
    pDraw->AddText({fPad + Px(2), Px(21)}, IM_COL32(0, 0, 0, 170), "idk64");
    ImGui::TextUnformatted("idk64");
    ImGui::PopStyleColor();
    ImGui::PopFont();

    ImVec2 kPlay(Px(170), Px(56));
    ImGui::SetCursorPos({kIO.DisplaySize.x - fPad - kPlay.x, Px(36)});
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(112, 28, 18, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(150, 42, 24, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(88, 20, 14, 255));
    ImGui::PushStyleColor(ImGuiCol_Text, kPale);
    ImGui::PushStyleVar(ImGuiStyleVar_DisabledAlpha, 0.8f);
    ImGui::PushFont(g.pHeading);
    ImGui::BeginDisabled(!CanPlay());
    if (ImGui::Button(g.bRunning ? "Running" : "Play", kPlay))
        Play();
    ImGui::EndDisabled();
    art::Plate(pDraw, ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), g.fZoom);
    ImGui::PopFont();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(4);

    float fBottom = Px(38), fNav = Px(200), fTop = fBanner + Px(16);
    ImGui::SetCursorPos({Px(12), fTop});
    ImGui::BeginChild("nav", {fNav, kSize.y - fTop - fBottom});
    DrawNav();
    ImGui::EndChild();

    ImVec2 kPageMin(fNav + Px(26), fTop), kPageMax(kSize.x - Px(16), kSize.y - fBottom);
    ImVec2 kInset(Px(34), Px(26));
    art::Parchment(pDraw, kPageMin, kPageMax, g.fZoom);
    ImGui::SetCursorPos({kPageMin.x + kInset.x, kPageMin.y + kInset.y});
    ImGui::PushID(g.iPage);  // each page keeps its own scroll position
    ImGui::BeginChild("page", {kPageMax.x - kPageMin.x - kInset.x - Px(20), kPageMax.y - kPageMin.y - 2 * kInset.y},
                      ImGuiChildFlags_NavFlattened);
    ImGui::BeginGroup();
    ImGui::PushItemWidth(-Px(18));
    ImGui::BeginChild("inner", {ImGui::GetContentRegionAvail().x - Px(18), 0},
                      ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_NavFlattened);
    if (g.iPage == -2)
        DrawModsPage();
    else if (g.iPage < 0)
        DrawStartPage();
    else
        DrawSettingsPage(kaPages[g.iPage]);
    ImGui::EndChild();
    ImGui::PopItemWidth();
    ImGui::EndGroup();
    ImGui::EndChild();
    ImGui::PopID();

    if (!g.kNote.empty())
    {
        ImGui::SetCursorPos({kPageMin.x + Px(10), kSize.y - fBottom + Px(8)});
        ImGui::PushStyleColor(ImGuiCol_Text, g.bNoteBad ? IM_COL32(248, 138, 104, 255) : IM_COL32(176, 204, 130, 255));
        ImGui::TextUnformatted(g.kNote.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::End();
}

static void ApplyStyle()
{
    ImGuiStyle kStyle;
    ImGui::StyleColorsDark(&kStyle);
    kStyle.WindowBorderSize = 0;
    kStyle.FrameRounding = 3;
    kStyle.PopupRounding = 3;
    kStyle.GrabRounding = 2;
    kStyle.FramePadding = {12, 5};
    kStyle.ItemSpacing = {10, 6};
    kStyle.ScrollbarSize = 12;
    kStyle.GrabMinSize = 14;
    kStyle.DisabledAlpha = 0.5f;
    kStyle.ScaleAllSizes(g.fZoom);
    kStyle.FrameBorderSize = 1;
    ImVec4* p = kStyle.Colors;
    p[ImGuiCol_WindowBg] = Vec(kSoot);
    p[ImGuiCol_ChildBg] = Vec(kSoot, 0);
    p[ImGuiCol_PopupBg] = Vec(IM_COL32(226, 207, 168, 255));
    p[ImGuiCol_Border] = Vec(IM_COL32(110, 78, 48, 190));
    p[ImGuiCol_Text] = Vec(kInk);
    p[ImGuiCol_TextDisabled] = Vec(kFaded);
    p[ImGuiCol_FrameBg] = Vec(IM_COL32(255, 244, 214, 110));
    p[ImGuiCol_FrameBgHovered] = Vec(IM_COL32(255, 244, 214, 180));
    p[ImGuiCol_FrameBgActive] = Vec(IM_COL32(255, 244, 214, 220));
    p[ImGuiCol_Button] = Vec(IM_COL32(150, 108, 66, 110));
    p[ImGuiCol_ButtonHovered] = Vec(IM_COL32(150, 98, 54, 170));
    p[ImGuiCol_ButtonActive] = Vec(IM_COL32(140, 84, 44, 210));
    p[ImGuiCol_Header] = Vec(IM_COL32(150, 98, 54, 110));
    p[ImGuiCol_HeaderHovered] = Vec(IM_COL32(150, 98, 54, 150));
    p[ImGuiCol_HeaderActive] = Vec(IM_COL32(140, 84, 44, 190));
    p[ImGuiCol_SliderGrab] = Vec(IM_COL32(168, 84, 58, 255));
    p[ImGuiCol_SliderGrabActive] = Vec(IM_COL32(190, 96, 62, 255));
    p[ImGuiCol_CheckMark] = Vec(kBlood);
    p[ImGuiCol_NavCursor] = Vec(kOchre);
    p[ImGuiCol_TextSelectedBg] = Vec(IM_COL32(200, 130, 70, 120));
    p[ImGuiCol_ScrollbarBg] = Vec(kInk, 0.08f);
    p[ImGuiCol_ScrollbarGrab] = Vec(kFaded, 0.6f);
    p[ImGuiCol_ScrollbarGrabHovered] = Vec(kFaded, 0.8f);
    p[ImGuiCol_ScrollbarGrabActive] = Vec(kFaded);
    ImGui::GetStyle() = kStyle;
}

static void LoadFonts()
{
    static const ImWchar kaRanges[] = {0x20, 0x17F, 0x2013, 0x2026, 0};
    ImFontAtlas* pAtlas = ImGui::GetIO().Fonts;
    pAtlas->Clear();
    pAtlas->AddFontFromMemoryCompressedTTF(BodyFont_compressed_data, BodyFont_compressed_size, roundf(Px(20)), nullptr,
                                           kaRanges);
    g.pHeading = pAtlas->AddFontFromMemoryCompressedTTF(TitleFont_compressed_data, TitleFont_compressed_size,
                                                        roundf(Px(27)), nullptr, kaRanges);
    g.pTitle = pAtlas->AddFontFromMemoryCompressedTTF(TitleFont_compressed_data, TitleFont_compressed_size,
                                                      roundf(Px(72)), nullptr, kaRanges);
    ImGui_ImplSDLRenderer2_DestroyFontsTexture();
    ImGui_ImplSDLRenderer2_CreateFontsTexture();
    ApplyStyle();
    g.bFontsDirty = false;
}

// Keys the interface must not see: a key being chosen for a setting, and Ctrl with + or - for the text size.
static bool TakeKey(const SDL_Event& akEvent)
{
    if (akEvent.type != SDL_KEYDOWN)
        return false;
    if (g.pBinding)
    {
        SDL_Scancode eKey = akEvent.key.keysym.scancode;
        int iCode = DirectInputCode(eKey);
        if (iCode || eKey == SDL_SCANCODE_ESCAPE)
        {
            Store(*g.pBinding, (float)iCode);
            g.pBinding = nullptr;
        }
        return true;
    }
    SDL_Keycode iKey = akEvent.key.keysym.sym;
    bool bUp = iKey == SDLK_PLUS || iKey == SDLK_EQUALS || iKey == SDLK_KP_PLUS;
    if (!(akEvent.key.keysym.mod & KMOD_CTRL) || (!bUp && iKey != SDLK_MINUS && iKey != SDLK_KP_MINUS))
        return false;
    g.fZoom = ImClamp(g.fZoom + (bUp ? 0.1f : -0.1f), 0.8f, 2.5f);
    g.bFontsDirty = true;
    SaveConfig();
    return true;
}

int main(int, char**)
{
    SDL_SetHint(SDL_HINT_VIDEO_X11_NET_WM_BYPASS_COMPOSITOR, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER))
    {
        fprintf(stderr, "SDL couldn't start: %s\n", SDL_GetError());
        return 1;
    }

    g.kConfig.Load(game::StateFolder() / "launcher.ini");
    std::string kValue;
    float fDpi = 96;
    if (g.kConfig.Get("Launcher", "Zoom", kValue))
        g.fZoom = ImClamp((float)atof(kValue.c_str()), 0.8f, 2.5f);
    else if (!SDL_GetDisplayDPI(0, &fDpi, nullptr, nullptr) && fDpi >= 140)
        g.fZoom = fDpi >= 190 ? 2.0f : 1.5f;

    SDL_Rect kScreen = {0, 0, 1280, 720};
    SDL_GetDisplayUsableBounds(0, &kScreen);
    SDL_Window* pWindow =
        SDL_CreateWindow(kTitle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ImMin((int)Px(960), kScreen.w),
                         ImMin((int)Px(770), kScreen.h), SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_Renderer* pRenderer = pWindow ? SDL_CreateRenderer(pWindow, -1, SDL_RENDERER_PRESENTVSYNC) : nullptr;
    if (!pRenderer)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, kTitle, SDL_GetError(), pWindow);
        SDL_Quit();
        return 1;
    }
    SDL_SetWindowMinimumSize(pWindow, 720, 480);

    ImGui::CreateContext();
    ImGuiIO& kIO = ImGui::GetIO();
    kIO.IniFilename = nullptr;
    kIO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    ImGui_ImplSDL2_InitForSDLRenderer(pWindow, pRenderer);
    ImGui_ImplSDLRenderer2_Init(pRenderer);
    art::Create(pRenderer);
    art::LoadBanner(pRenderer, (game::ExeFolder() / "banner.bmp").c_str());

    g.kVulkan = game::CheckVulkan();
    if (g.kConfig.Get("Launcher", "Program", kValue))
        g.kProgram = kValue;
    if (g.kConfig.Get("Launcher", "GameFolder", kValue) && game::IsGameFolder(kValue))
        g.kGameFolder = kValue;
    else
    {
        std::vector<fs::path> kFolders = game::FindGameFolders();
        if (!kFolders.empty())
            g.kGameFolder = kFolders[0];
    }
    snprintf(g.acFolder, sizeof(g.acFolder), "%s", g.kGameFolder.c_str());
    g.bMods = g.kConfig.Get("Mods", "Use", kValue) && kValue == "1";
    g.kConfig.Get("Mods", "Profile", g.kProfile);
    if (g.kConfig.Get("Mods", "MO2", kValue) && !kValue.empty())
        g.kSetup.kFolder = kValue;
    else
        g.kSetups = mo2::FindSetups();
    snprintf(g.acMo2, sizeof(g.acMo2), "%s", g.kSetup.kFolder.c_str());
    Refresh();

    int iFrames = 3;  // the interface needs a few frames to settle after any input
    for (bool bQuit = false; !bQuit;)
    {
        SDL_Event kEvent;
        bool bAny = iFrames > 0 ? SDL_PollEvent(&kEvent) : SDL_WaitEventTimeout(&kEvent, 250);
        for (; bAny; bAny = SDL_PollEvent(&kEvent))
        {
            iFrames = 4;
            if (kEvent.type == SDL_QUIT)
                bQuit = true;
            if (kEvent.type == SDL_DROPFILE)
            {
                if (g.iPage == -2)
                    SetMo2Folder(kEvent.drop.file);
                else
                    SetGameFolder(kEvent.drop.file);
                SDL_free(kEvent.drop.file);
            }
            if (kEvent.type == SDL_WINDOWEVENT && kEvent.window.event == SDL_WINDOWEVENT_FOCUS_GAINED &&
                g.kChanges.empty())
                Refresh();  // a build may have finished or the ini changed meanwhile
            if (!TakeKey(kEvent))
                ImGui_ImplSDL2_ProcessEvent(&kEvent);
        }
        {
            std::lock_guard<std::mutex> kGuard(g.kPickLock);
            if (!g.kPicked.empty())
            {
                if (g.bPickMo2)
                    SetMo2Folder(g.kPicked);
                else
                    SetGameFolder(g.kPicked);
                g.kPicked.clear();
            }
        }
        WatchGame();
        if (g.bFontsDirty)
            LoadFonts();
        if (iFrames > 0)
            --iFrames;

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        DrawWindow();
        ImGui::Render();
        SDL_RenderSetScale(pRenderer, kIO.DisplayFramebufferScale.x, kIO.DisplayFramebufferScale.y);
        SDL_RenderClear(pRenderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), pRenderer);
        SDL_RenderPresent(pRenderer);

        if (!ImGui::IsAnyItemActive() || bQuit)
            WriteChanges();  // once a slider is let go
    }

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(pRenderer);
    SDL_DestroyWindow(pWindow);
    SDL_Quit();
    // The folder picker's thread may still wait on its dialog.
    fflush(nullptr);
    _exit(0);
}
