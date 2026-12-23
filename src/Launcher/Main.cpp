// idk64 Launcher: checks that the game can start, edits its main settings and starts it. A program of its own, on SDL2
// and Dear ImGui, that shares no code with the game.
#include "Art.h"
#include "Game.h"
#include "IniFile.h"
#include "Mo2.h"
#include "Platform.h"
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
#include <thread>

namespace fs = std::filesystem;

static const char kTitle[] = "idk64 Launcher";

static const ImU32 kInk = IM_COL32(24, 30, 40, 255);
static const ImU32 kFaded = IM_COL32(86, 95, 110, 255);
static const ImU32 kNavy = IM_COL32(18, 66, 140, 255); // names of groups
static const ImU32 kBlood = IM_COL32(172, 24, 18, 255);
static const ImU32 kAmber = IM_COL32(156, 88, 0, 255);
static const ImU32 kSheet = IM_COL32(226, 230, 236, 255); // what the controls lie on
static const ImU32 kPaper = IM_COL32(255, 255, 255, 255); // boxes and lists
static const ImU32 kPicked = IM_COL32(48, 104, 190, 255); // a chosen line
static const ImU32 kSteelTop = IM_COL32(250, 251, 253, 255), kSteelBottom = IM_COL32(200, 206, 216, 255);
static const ImU32 kLampGreen = IM_COL32(52, 186, 32, 255);
static const ImU32 kLampAmber = IM_COL32(246, 164, 10, 255);
static const ImU32 kLampRed = IM_COL32(222, 38, 24, 255);
static const ImU32 kLcdGreen = IM_COL32(164, 196, 98, 255), kLcdAmber = IM_COL32(240, 158, 62, 255);
static const ImU32 kLcdInk = IM_COL32(28, 38, 20, 255);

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

    plat::Process iGame = 0;
    Uint32 uiStarted = 0;
    bool bRunning = false;
    Uint32 uiNextLook = 0;
    std::string kNote; // on the LCD
    bool bNoteBad = false;
    Uint32 uiNoted = 0; // when

    int iPage = -1; // -1 the start page, -2 mods, else kaPages
    enum Pick
    {
        GAME,
        MO2,
        PICTURE
    } ePick = GAME; // what the file dialog is open for
    SDL_Renderer* pRenderer = nullptr;
    int iSettingsPage = 0; // the one the Settings tab goes back to
    bool abCategoryOpen[4] = {true, true, true, true}; // the headings in the list of settings pages
    const Setting* pBinding = nullptr;
    char acFolder[1024] = "";
    float fZoom = 1.0f;
    bool bFontsDirty = true;
    ImFont* pTitle = nullptr;
    ImFont* pHeading = nullptr;
    ImFont* pLcd = nullptr;
    ImFont* pLcdBig = nullptr;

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
    g.uiNoted = SDL_GetTicks();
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
    snprintf(g.acFolder, sizeof(g.acFolder), "%s", kFolder.string().c_str());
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
// Controls. ImGui handles them; art draws them.

// Thins what is drawn during its life when the controls are disabled.
struct Dimmed
{
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    int iStart = pDraw->VtxBuffer.Size;
    ~Dimmed() { art::Fade(pDraw, iStart, ImGui::GetStyle().Alpha); }
};

// A button that draws nothing.
static bool Press(const char* apId, ImVec2 akSize)
{
    ImGui::PushStyleColor(ImGuiCol_NavCursor, 0);
    bool b = ImGui::InvisibleButton(apId, akSize, ImGuiButtonFlags_EnableNav);
    ImGui::PopStyleColor();
    return b;
}

static ImVec2 Whole(ImVec2 ak) { return {floorf(ak.x), floorf(ak.y)}; }

// The dotted line around the control the keyboard or gamepad is on.
static void DrawFocus(ImVec2 akMin, ImVec2 akMax)
{
    const ImGuiContext& k = *ImGui::GetCurrentContext();
    if (!k.NavCursorVisible || k.NavId != ImGui::GetItemID())
        return;
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    float s = ImMax(1.0f, floorf(g.fZoom));
    for (float x = akMin.x; x < akMax.x; x += 2 * s)
        for (float y : {akMin.y, akMax.y - s})
            pDraw->AddRectFilled({x, y}, {x + s, y + s}, kInk);
    for (float y = akMin.y; y < akMax.y; y += 2 * s)
        for (float x : {akMin.x, akMax.x - s})
            pDraw->AddRectFilled({x, y}, {x + s, y + s}, kInk);
}

// Text in the middle of a box, cut off at its sides.
static void DrawLabel(ImVec2 akMin, ImVec2 akMax, const char* apText, ImU32 auiColor, float afAlign = 0.5f)
{
    const char* pEnd = ImGui::FindRenderedTextEnd(apText);
    ImVec2 kSize = ImGui::CalcTextSize(apText, pEnd);
    ImVec2 k(akMin.x + ImMax(0.0f, akMax.x - akMin.x - kSize.x) * afAlign, akMin.y + (akMax.y - akMin.y - kSize.y) / 2);
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    pDraw->PushClipRect(akMin, akMax, true);
    pDraw->AddText(Whole(k), auiColor, apText, pEnd);
    pDraw->PopClipRect();
}

static bool Button(const char* apText, ImVec2 akSize = {0, 0})
{
    ImVec2 kText = ImGui::CalcTextSize(apText, nullptr, true);
    if (akSize.x <= 0)
        akSize.x = kText.x + Px(28);
    if (akSize.y <= 0)
        akSize.y = ImGui::GetFrameHeight();
    bool bPressed = Press(apText, akSize);
    bool bDown = ImGui::IsItemActive() && ImGui::IsItemHovered(), bOver = ImGui::IsItemHovered();
    Dimmed kDimmed;
    ImVec2 a = Whole(ImGui::GetItemRectMin()), b = Whole(ImGui::GetItemRectMax());
    if (bDown)
        art::Raised(kDimmed.pDraw, a, b, g.fZoom, IM_COL32(178, 186, 198, 255), IM_COL32(214, 219, 227, 255));
    else
        art::Raised(kDimmed.pDraw, a, b, g.fZoom, kSteelTop, bOver ? IM_COL32(214, 226, 246, 255) : kSteelBottom);
    float f = bDown ? Px(1) : 0;
    DrawLabel({a.x + Px(6) + f, a.y + f}, {b.x - Px(6) + f, b.y + f}, apText, kInk);
    DrawFocus({a.x + Px(4), a.y + Px(4)}, {b.x - Px(4), b.y - Px(4)});
    return bPressed;
}

static bool Checkbox(const char* apText, bool* apValue)
{
    float fBox = floorf(Px(17)), fHeight = ImGui::GetFrameHeight();
    bool bPressed = Press(apText, {fBox + Px(12) + ImGui::CalcTextSize(apText, nullptr, true).x, fHeight});
    if (bPressed)
        *apValue = !*apValue;
    Dimmed kDimmed;
    ImVec2 k = ImGui::GetItemRectMin(), kMax = ImGui::GetItemRectMax();
    ImVec2 a = Whole({k.x, k.y + (fHeight - fBox) / 2}), b(a.x + fBox, a.y + fBox);
    art::Sunken(kDimmed.pDraw, a, b, g.fZoom, ImGui::IsItemHovered() ? IM_COL32(226, 236, 252, 255) : kPaper);
    if (*apValue)
    {
        ImVec2 ak[] = {{a.x + fBox * 0.24f, a.y + fBox * 0.50f},
                       {a.x + fBox * 0.43f, a.y + fBox * 0.70f},
                       {a.x + fBox * 0.78f, a.y + fBox * 0.28f}};
        kDimmed.pDraw->AddPolyline(ak, 3, IM_COL32(24, 122, 20, 255), 0, Px(2.6f));
    }
    DrawLabel({b.x + Px(8), k.y}, {kMax.x + Px(4), kMax.y}, apText, kInk, 0);
    DrawFocus({b.x + Px(4), k.y + Px(3)}, {kMax.x, kMax.y - Px(3)});
    return bPressed;
}

// A white box where the next control goes; that control then draws only its text.
static void DrawBox(float afWidth)
{
    Dimmed kDimmed;
    ImVec2 k = ImGui::GetCursorScreenPos();
    art::Sunken(kDimmed.pDraw, Whole(k), Whole({k.x + afWidth, k.y + ImGui::GetFrameHeight()}), g.fZoom, kPaper);
}

static void PushBare()
{
    for (ImGuiCol i : {ImGuiCol_FrameBg, ImGuiCol_FrameBgHovered, ImGuiCol_FrameBgActive, ImGuiCol_NavCursor,
                       ImGuiCol_SliderGrab, ImGuiCol_SliderGrabActive})
        ImGui::PushStyleColor(i, 0);
}

static void PopBare() { ImGui::PopStyleColor(6); }

static bool BeginCombo(const char* apId, const char* apValue)
{
    float fWidth = ImGui::CalcItemWidth(), fButton = floorf(Px(22)), e = floorf(Px(2));
    ImVec2 a = Whole(ImGui::GetCursorScreenPos()), b = Whole({a.x + fWidth, a.y + ImGui::GetFrameHeight()});
    DrawBox(fWidth);
    {
        Dimmed kDimmed;
        ImVec2 c(b.x - fButton, a.y + e), d(b.x - e, b.y - e);
        bool bOver = ImGui::IsWindowHovered() && ImGui::IsMouseHoveringRect(a, b);
        art::Raised(kDimmed.pDraw, c, d, g.fZoom, kSteelTop, bOver ? IM_COL32(214, 226, 246, 255) : kSteelBottom);
        float x = (c.x + d.x) / 2, y = (c.y + d.y) / 2, s = Px(4);
        kDimmed.pDraw->AddTriangleFilled({x - s, y - s * 0.5f}, {x + s, y - s * 0.5f}, {x, y + s * 0.6f}, kInk);
        DrawLabel({a.x + Px(8), a.y}, {c.x - Px(4), b.y}, apValue, kInk, 0);
    }
    PushBare();
    bool bOpen = ImGui::BeginCombo(apId, "", ImGuiComboFlags_NoArrowButton);
    PopBare();
    if (!bOpen)
        DrawFocus({a.x + Px(4), a.y + Px(4)}, {b.x - fButton - Px(3), b.y - Px(4)});
    return bOpen;
}

static bool InputText(const char* apId, const char* apHint, char* apText, size_t auiSize)
{
    DrawBox(ImGui::CalcItemWidth());
    PushBare();
    bool b = ImGui::InputTextWithHint(apId, apHint, apText, auiSize, ImGuiInputTextFlags_EnterReturnsTrue);
    PopBare();
    return b;
}

// A slider in a groove with its value in a box beside it. Ctrl with a click types a value, as in any ImGui slider.
static bool Slider(const Setting& akSetting, float& arValue, float afWidth)
{
    float fBox = Px(100), fTrack = afWidth - fBox - Px(8);
    bool bWhole = akSetting.eType == Setting::WHOLE, bTyping = ImGui::TempInputIsActive(ImGui::GetID("##v")), bChanged;
    int iValue = (int)lroundf(arValue);
    char ac[64];
    ImGui::SetNextItemWidth(fTrack);
    if (bTyping)
        DrawBox(fTrack);
    PushBare();
    if (!bTyping)
        ImGui::PushStyleColor(ImGuiCol_Text, 0);
    if (bWhole)
    {
        bChanged = ImGui::SliderInt("##v", &iValue, (int)akSetting.fMin, (int)akSetting.fMax, akSetting.pFormat,
                                    ImGuiSliderFlags_AlwaysClamp);
        if (bChanged)
            arValue = (float)iValue;
        snprintf(ac, sizeof(ac), akSetting.pFormat, iValue);
    }
    else
    {
        bChanged = ImGui::SliderFloat("##v", &arValue, akSetting.fMin, akSetting.fMax, akSetting.pFormat,
                                      ImGuiSliderFlags_AlwaysClamp);
        snprintf(ac, sizeof(ac), akSetting.pFormat, arValue);
    }
    if (!bTyping)
        ImGui::PopStyleColor();
    PopBare();
    ImVec2 a = Whole(ImGui::GetItemRectMin()), b = Whole(ImGui::GetItemRectMax());
    if (!bTyping)
    {
        Dimmed kDimmed;
        float fThumb = floorf(Px(12)), y = floorf((a.y + b.y) / 2), h = floorf(Px(3));
        float t = ImSaturate((arValue - akSetting.fMin) / (akSetting.fMax - akSetting.fMin));
        for (int i = 0; i <= 10; ++i)
        {
            float x = floorf(a.x + fThumb / 2 + (b.x - a.x - fThumb) * (float)i / 10);
            kDimmed.pDraw->AddRectFilled({x, b.y - Px(4)}, {x + ImMax(1.0f, floorf(g.fZoom)), b.y}, kFaded);
        }
        art::Sunken(kDimmed.pDraw, {a.x, y - h}, {b.x, y + h}, g.fZoom, IM_COL32(176, 184, 196, 255));
        float x = floorf(a.x + (b.x - a.x - fThumb) * t);
        bool bLit = ImGui::IsItemHovered() || ImGui::IsItemActive();
        ImVec2 c(x, a.y + Px(3)), d(x + fThumb, b.y - Px(5));
        art::Raised(kDimmed.pDraw, Whole(c), Whole(d), g.fZoom, kSteelTop,
                    bLit ? IM_COL32(150, 184, 236, 255) : IM_COL32(186, 194, 206, 255));
        DrawFocus({a.x - Px(2), a.y}, {b.x + Px(2), b.y + Px(1)});
    }
    ImGui::SameLine(0, Px(8));
    DrawBox(fBox);
    ImVec2 k = ImGui::GetCursorScreenPos();
    ImGui::Dummy({fBox, ImGui::GetFrameHeight()});
    Dimmed kDimmed;
    DrawLabel({k.x + Px(4), k.y}, {k.x + fBox - Px(4), k.y + ImGui::GetFrameHeight()}, ac, kInk);
    return bChanged;
}

// Bevels over ImGui's flat scrollbar; to be called at the end of the window that has it.
static void DrawScrollbar()
{
    ImGuiWindow* p = ImGui::GetCurrentWindow();
    if (!p->ScrollbarY)
        return;
    ImRect k = ImGui::GetWindowScrollbarRect(p, ImGuiAxis_Y);
    float fHeight = k.GetHeight(), fView = p->InnerRect.GetHeight();
    float fAll = ImMax(p->ContentSize.y + p->WindowPadding.y * 2, fView);
    float fGrab = ImClamp(fHeight * fView / fAll, ImGui::GetStyle().GrabMinSize, fHeight);
    float fTop = k.Min.y + (fHeight - fGrab) * ImSaturate(p->Scroll.y / ImMax(1.0f, p->ScrollMax.y));
    ImDrawList* pDraw = p->DrawList;
    pDraw->PushClipRect(k.Min, k.Max);
    pDraw->AddRectFilled(k.Min, k.Max, IM_COL32(204, 209, 217, 255));
    ImVec2 a = Whole({k.Min.x, fTop}), b = Whole({k.Max.x, fTop + fGrab});
    art::Raised(pDraw, a, b, g.fZoom, kSteelTop, kSteelBottom);
    float s = ImMax(1.0f, floorf(g.fZoom)), y = floorf((a.y + b.y) / 2);
    for (int i = -1; i <= 1; ++i)
    {
        float fLine = y + (float)i * 3 * s;
        pDraw->AddRectFilled({a.x + Px(4), fLine}, {b.x - Px(4), fLine + s}, kFaded);
        pDraw->AddRectFilled({a.x + Px(4), fLine + s}, {b.x - Px(4), fLine + 2 * s}, kPaper);
    }
    pDraw->PopClipRect();
}

// Controls inside a groove with a name on it.
static void BeginGroup(const char* apName, float afWidth = 0)
{
    ImGui::PushFont(g.pHeading);
    ImVec2 k = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddText(Whole({k.x + Px(16), k.y}), kNavy, apName);
    ImGui::Dummy({0, ImGui::GetTextLineHeight() - ImGui::GetStyle().ItemSpacing.y});
    ImGui::PopFont();
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {Px(16), Px(10)});
    ImGui::BeginChild(apName, {afWidth, 0},
                      ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding |
                          ImGuiChildFlags_NavFlattened);
    ImGui::PopStyleVar();
}

static void EndGroup(const char* apName)
{
    ImGui::EndChild();
    ImVec2 a = Whole(ImGui::GetItemRectMin()), b = Whole(ImGui::GetItemRectMax());
    ImGui::PushFont(g.pHeading);
    float fText = ImGui::CalcTextSize(apName).x, fLine = floorf(ImGui::GetTextLineHeight() / 2);
    ImGui::PopFont();
    art::Groove(ImGui::GetWindowDrawList(), {a.x, a.y - fLine}, b, g.fZoom, a.x + Px(11), a.x + Px(21) + fText);
    ImGui::Dummy({0, Px(6)});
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
    float fValue = Value(akSetting), fWidth = ImGui::GetContentRegionAvail().x;
    float fStart = ImGui::GetCursorPosX(), fControl = floorf(ImMin(Px(290), fWidth * 0.55f));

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
            if (Checkbox(b ? "On###v" : "Off###v", &b))
                Store(akSetting, b);
            break;
        }
        case Setting::WHOLE:
        case Setting::NUMBER:
            if (Slider(akSetting, fValue, fControl))
                Store(akSetting, fValue);
            break;
        case Setting::PIXELS:
        {
            int i = (int)fValue;
            DrawBox(fControl);
            PushBare();
            ImGui::InputInt("##v", &i, 0);
            PopBare();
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
            if (BeginCombo("##v", kCurrent.c_str()))
            {
                for (size_t i = 0; i < kNames.size(); ++i)
                    if (ImGui::Selectable(kNames[i].c_str(), akSetting.aiValues[i] == iValue))
                        Store(akSetting, (float)akSetting.aiValues[i]);
                ImGui::EndCombo();
            }
            break;
        }
        case Setting::COLOR:
        {
            const unsigned kui = (unsigned)fValue;
            float af[3] = {((kui >> 16) & 0xFF) / 255.0f, ((kui >> 8) & 0xFF) / 255.0f, (kui & 0xFF) / 255.0f};
            if (ImGui::ColorEdit3("##v", af, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
            {
                const unsigned kuiNew = ((unsigned)lroundf(af[0] * 255.0f) << 16) |
                                        ((unsigned)lroundf(af[1] * 255.0f) << 8) | (unsigned)lroundf(af[2] * 255.0f);
                Store(akSetting, (float)kuiNew);
            }
            break;
        }
        case Setting::KEY:
        {
            bool bBinding = g.pBinding == &akSetting;
            std::string kLabel = bBinding ? "Press a key (Esc for none)" : DirectInputName((int)fValue);
            if (Button((kLabel + "###v").c_str(), ImVec2(fControl, 0)))
                g.pBinding = bBinding ? nullptr : &akSetting;
            break;
        }
    }
    ImGui::EndDisabled();
    ImGui::PopID();
    ImGui::Dummy(ImVec2(0, Px(4)));
}

// ---------------------------------------------------------------------------------------------------------------------
// Distant grass: glodbake, next to the launcher, makes the maps from what the game would load.

// A program run in the background, its last lines kept to show.
struct Job
{
    std::atomic<bool> bRunning{false};
    std::mutex kLock;
    std::string kOutput;  // its last lines
    int iResult = -2;  // -2 never run, -1 could not start
};
static Job s_bake;
static Job s_update;

static std::string Quoted(const std::string& ak) { return plat::Quote(ak); }

static fs::path SelfFolder() { return plat::SelfPath().parent_path(); }

// A command that goes to that folder, on another drive too.
static std::string ChangeTo(const fs::path& akFolder)
{
#ifdef _WIN32
    return "cd /d " + Quoted(akFolder.string());
#else
    return "cd " + Quoted(akFolder.string());
#endif
}

static fs::path BakerPath()
{
    fs::path k = SelfFolder();
    return k.empty() ? fs::path("glodbake") : k / "glodbake";
}

static void RunJob(Job& arJob, const std::string& akCommand)
{
    if (arJob.bRunning.exchange(true))
        return;
    {
        std::lock_guard<std::mutex> kGuard(arJob.kLock);
        arJob.kOutput.clear();
        arJob.iResult = -2;
    }
    Job* pJob = &arJob;
    // The whole chain's errors too.
    std::string kCommand = "(" + akCommand + ") <" + plat::Null() + " 2>&1";
    std::thread([pJob, kCommand] {
        const int iStatus = plat::RunCommand(kCommand, [pJob](const char* ap, size_t n) {
            std::lock_guard<std::mutex> kGuard(pJob->kLock);
            for (size_t i = 0; i < n; ++i)
                if (ap[i] != '\r')
                    pJob->kOutput += ap[i];
            if (pJob->kOutput.size() > 6000)
                pJob->kOutput.erase(0, pJob->kOutput.find('\n', pJob->kOutput.size() - 4000) + 1);
        });
        {
            std::lock_guard<std::mutex> kGuard(pJob->kLock);
            pJob->iResult = iStatus;
        }
        pJob->bRunning = false;
    }).detach();
}

// The job's result line (when it has ended) and its output. Returns its result, -2 while it runs or before.
static int DrawJob(Job& arJob, const char* apId, const char* apDone, const char* apNotStarted)
{
    const bool bRunning = arJob.bRunning;
    std::string kOutput;
    int iResult;
    {
        std::lock_guard<std::mutex> kGuard(arJob.kLock);
        kOutput = arJob.kOutput;
        iResult = arJob.iResult;
    }
    if (!bRunning && iResult != -2)
    {
        ImGui::PushStyleColor(ImGuiCol_Text, iResult == 0 ? ImGui::GetColorU32(ImGuiCol_Text) : kBlood);
        ImGui::TextWrapped("%s", iResult == 0    ? apDone
                                 : iResult == -1 ? apNotStarted
                                                 : "It stopped with an error; see below.");
        ImGui::PopStyleColor();
    }
    if (!kOutput.empty())
    {
        ImGui::BeginChild(apId, ImVec2(0, Px(160)), true, ImGuiWindowFlags_HorizontalScrollbar);
        ImGui::TextUnformatted(kOutput.c_str());
        if (bRunning)
            ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();
    }
    return bRunning ? -2 : iResult;
}

static void StartBake()
{
    std::string kCommand = Quoted(BakerPath().string()) + " --data " + Quoted((g.kGameFolder / "Data").string());
    if (UsesMods())
        kCommand += " --mo2 " + Quoted(g.kSetup.kFolder.string()) + " --profile " + Quoted(g.kProfile);
    RunJob(s_bake, kCommand);
}

static void DrawBake()
{
    BeginGroup("Grass maps");
    ImGui::TextWrapped("Distant grass needs a map of where grass grows. Make it once, and again after you change mods "
                       "that edit the land or grass. %s",
                       UsesMods() ? "It reads your MO2 profile and goes to MO2's overwrite folder."
                                  : "It goes to Data\\GrassLOD.");
    std::error_code e;
    const bool bHave = fs::exists(BakerPath(), e);
    const bool bRunning = s_bake.bRunning;
    ImGui::BeginDisabled(!bHave || bRunning || g.bRunning || g.kGameFolder.empty());
    if (Button(bRunning ? "Making the maps..." : "Make grass maps"))
        StartBake();
    ImGui::EndDisabled();
    if (!bHave)
#ifdef _WIN32
        ImGui::TextWrapped("The grass map maker isn't in the Windows version yet. Maps made on Linux or with the "
                           "GrassLOD mod's own tool work.");
#else
        ImGui::TextWrapped(
            "glodbake is missing next to the launcher. It is built with the game when zlib is installed.");
#endif
    DrawJob(s_bake, "bake", "Done. Start the game to see it.", "glodbake could not be started.");
    EndGroup("Grass maps");
}

static void DrawSettingsPage(const Page& akPage)
{
    if (!g.bIniLoaded)
    {
        BeginGroup("Nothing to change yet");
        ImGui::TextWrapped("%s", g.kSettingsFolder.empty() ? "Choose Oblivion's folder on the Start page first."
                                                           : "Start the game once so that it creates Oblivion.ini.");
        EndGroup("Nothing to change yet");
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
                EndGroup(akPage.pSettings[i - 1].pGroup);
            BeginGroup(kSetting.pGroup);
        }
        DrawSetting(akPage, kSetting);
    }
    EndGroup(akPage.pSettings[akPage.iCount - 1].pGroup);
    if (Button("Reset this page"))
        for (int i = 0; i < akPage.iCount; ++i)
            if (akPage.pSettings[i].eType != Setting::PIXELS &&
                Value(akPage.pSettings[i]) != akPage.pSettings[i].fDefault)
                Store(akPage.pSettings[i], akPage.pSettings[i].fDefault);
    ImGui::EndDisabled();
    if (!strcmp(akPage.pName, "Graphics"))
    {
        ImGui::Dummy(ImVec2(0, Px(6)));
        DrawBake();
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Updating: the launcher and game built from a git checkout get the latest changes and are built again.

// The checkout the launcher was built in: the nearest folder above it with .git and CMakeLists.txt.
static fs::path SourceFolder()
{
    std::error_code e;
    for (fs::path k = SelfFolder(); !k.empty() && k != k.root_path(); k = k.parent_path())
        if (fs::exists(k / ".git", e) && fs::exists(k / "CMakeLists.txt", e))
            return k;
    return fs::path();
}

static std::string CurrentVersion(const fs::path& akSource)
{
#ifdef _WIN32
    const char* pFormat = "--format=reference";  // cmd would take %...% for its variables
#else
    const char* pFormat = "--format='%h  %cd  %s' --date=short";
#endif
    std::string k =
        plat::RunCommandText("git -C " + Quoted(akSource.string()) + " log -1 " + pFormat + " 2>" + plat::Null());
    k = k.substr(0, k.find('\n'));
    while (!k.empty() && (k.back() == '\n' || k.back() == '\r'))
        k.pop_back();
    return k;
}

// A release download: the latest release on GitHub, and its archive for this machine.
#ifndef IDK64_VERSION
#define IDK64_VERSION "dev"
#endif
static const char kRepository[] = "housedayne/viblivion-idk64";

static struct
{
    std::atomic<bool> bChecking{false};
    std::mutex kLock;
    bool bChecked = false;
    std::string kTag, kUrl, kError;
} s_latest;

// The text of a "key": "value" pair in GitHub's answer, from aPos on.
static std::string JsonString(const std::string& akText, const char* apKey, size_t& arPos)
{
    const std::string kKey = std::string("\"") + apKey + "\"";
    size_t i = akText.find(kKey, arPos);
    if (i == std::string::npos)
        return std::string();
    i = akText.find('"', akText.find(':', i + kKey.size()) + 1);
    size_t j = akText.find('"', i + 1);
    if (i == std::string::npos || j == std::string::npos)
        return std::string();
    arPos = j + 1;
    return akText.substr(i + 1, j - i - 1);
}

static void CheckLatest()
{
    if (s_latest.bChecking.exchange(true))
        return;
    std::thread([] {
        std::string kAnswer;
        // IDK64_LATEST_URL stands in for GitHub's answer (a file:// one too), for trying the updater out
        const char* pOverride = getenv("IDK64_LATEST_URL");
        const std::string kApi = pOverride && *pOverride
                                     ? std::string(pOverride)
                                     : std::string("https://api.github.com/repos/") + kRepository + "/releases/latest";
        const int iStatus =
            plat::RunCommand("curl -fsSL --max-time 20 -H " + Quoted("Accept: application/vnd.github+json") + " " +
                                 Quoted(kApi) + " 2>&1",
                             [&](const char* ap, size_t n) { kAnswer.append(ap, n); });
#if defined(_WIN32)
        const std::string kSuffix = "-windows-x64.zip";
#elif defined(__aarch64__)
        const std::string kSuffix = "-linux-aarch64.tar.gz";
#else
        const std::string kSuffix = "-linux-x86_64.tar.gz";
#endif
        size_t iPos = 0;
        std::string kTag = JsonString(kAnswer, "tag_name", iPos), kUrl;
        for (size_t i = 0;;)
        {
            std::string k = JsonString(kAnswer, "browser_download_url", i);
            if (k.empty())
                break;
            if (k.size() > kSuffix.size() && !k.compare(k.size() - kSuffix.size(), kSuffix.size(), kSuffix))
                kUrl = k;
        }
        std::lock_guard<std::mutex> kGuard(s_latest.kLock);
        s_latest.kTag = kTag;
        s_latest.kUrl = kUrl;
        s_latest.kError = kAnswer.find("404") != std::string::npos ? "No version has been released yet."
                          : iStatus != 0 || kTag.empty()           ? "Couldn't reach GitHub to check for a new version."
                                                                   : "";
        s_latest.bChecked = true;
        s_latest.bChecking = false;
    }).detach();
}

static void DrawRestart()
{
    if (Button("Restart the launcher"))
        plat::Restart();
}

// Updating a release: the latest release's archive, extracted over the folder the launcher runs from.
static void DrawReleaseUpdate()
{
    static bool s_bAsked = false;
    if (!s_bAsked)
    {
        s_bAsked = true;
        CheckLatest();
    }
    BeginGroup("Updates");
    // A build from a manual Actions run carries no version: the latest release may be older than it.
    const bool bTestBuild = !strncmp(IDK64_VERSION, "dev", 3);
    if (bTestBuild)
        ImGui::TextWrapped("This version: a test build, newer than any release until the next one is out.");
    else
        ImGui::TextWrapped("This version: %s", IDK64_VERSION);
    std::string kTag, kUrl, kError;
    bool bChecked;
    {
        std::lock_guard<std::mutex> kGuard(s_latest.kLock);
        kTag = s_latest.kTag;
        kUrl = s_latest.kUrl;
        kError = s_latest.kError;
        bChecked = s_latest.bChecked;
    }
    const bool bRunning = s_update.bRunning;
    if (s_latest.bChecking)
        ImGui::TextWrapped("Checking for a new version...");
    else if (bChecked && !kError.empty())
        ImGui::TextWrapped("%s", kError.c_str());
    else if (bChecked && kTag == IDK64_VERSION)
        ImGui::TextWrapped("This is the latest version.");
    else if (bChecked && kUrl.empty())
        ImGui::TextWrapped("Version %s is out, but not for this system.", kTag.c_str());
    else if (bChecked)
    {
        if (bTestBuild)
            ImGui::TextWrapped("The latest release is %s. Updating to it may lose what this test build has.",
                               kTag.c_str());
        else
            ImGui::TextWrapped("Version %s is out.", kTag.c_str());
        ImGui::BeginDisabled(bRunning || g.bRunning);
        if (Button(bRunning ? "Updating..." : "Update"))
        {
#ifdef _WIN32
            // Windows' own curl and tar (Windows 10 1803 and later); tar reads zip files too.
            const std::string kFile = ".idk64-update.zip", kUnpack = "tar -xf ", kDelete = "del /q ";
#else
            const std::string kFile = ".idk64-update.tar.gz", kUnpack = "tar -xzf ", kDelete = "rm -f ";
#endif
            plat::MoveAsideRunningFiles();
            RunJob(s_update, ChangeTo(SelfFolder()) + " && " + plat::Echo("== Downloading " + kTag) +
                                 " && curl -fsSL -o " + kFile + " " + Quoted(kUrl) + " && " +
                                 plat::Echo("== Installing") + " && " + kUnpack + kFile + " && " + kDelete + kFile +
                                 " && " + plat::Echo("== Done"));
        }
        ImGui::EndDisabled();
        if (g.bRunning)
            ImGui::TextWrapped("Close the game first.");
    }
    ImGui::BeginDisabled(s_latest.bChecking || bRunning);
    if (Button("Check again"))
        CheckLatest();
    ImGui::EndDisabled();
    if (DrawJob(s_update, "update", "Updated. Restart the launcher to use the new version.",
                "curl could not be started.") == 0)
        DrawRestart();
    EndGroup("Updates");
}

static void DrawUpdate()
{
    static const fs::path s_kSource = SourceFolder();
    static std::string s_kVersion = s_kSource.empty() ? std::string() : CurrentVersion(s_kSource);
    if (s_kSource.empty())
    {
        DrawReleaseUpdate();
        return;
    }
    BeginGroup("Updates");
    ImGui::TextWrapped("This version: %s", s_kVersion.empty() ? "unknown" : s_kVersion.c_str());
    const bool bRunning = s_update.bRunning;
    ImGui::BeginDisabled(bRunning || g.bRunning);
    if (Button(bRunning ? "Updating..." : "Update"))
    {
#ifdef _WIN32
        // build_x64.py builds the game and the launcher into build\x64, where this one runs from.
        plat::MoveAsideRunningFiles();
        const std::string kBuild = "python -I toolchain\\build_x64.py --link";
#else
        const std::string kBuild = "cmake --build " + Quoted(SelfFolder().string());
#endif
        RunJob(s_update, ChangeTo(s_kSource) + " && " + plat::Echo("== Getting the latest changes") +
                             " && git pull --ff-only && " + plat::Echo("== Building") + " && " + kBuild + " && " +
                             plat::Echo("== Done"));
    }
    ImGui::EndDisabled();
    if (g.bRunning)
        ImGui::TextWrapped("Close the game first.");
    if (DrawJob(s_update, "update", "Updated. Restart the launcher to use the new version.",
                "git could not be started.") == 0)
    {
        static int s_iShownFor = -1;
        if (s_iShownFor != (int)s_update.kOutput.size())  // once a finished update
        {
            s_iShownFor = (int)s_update.kOutput.size();
            s_kVersion = CurrentVersion(s_kSource);
        }
        DrawRestart();
    }
    EndGroup("Updates");
}

// ---------------------------------------------------------------------------------------------------------------------
// Start page

static void Pick(App::Pick aePick)
{
    if (g.bPicking.exchange(true))
        return;
    g.ePick = aePick;
    const bool bPicture = aePick == App::PICTURE;
    std::thread([bPicture] {
        std::string kResult = bPicture ? plat::PickPicture() : plat::PickFolder();
        {
            std::lock_guard<std::mutex> kGuard(g.kPickLock);
            g.kPicked = kResult;
        }
        g.bPicking = false;
    }).detach();
}

// The player's picture: the one chosen here, kept with the launcher's settings, or else a banner file next to the
// launcher.
static void LoadPicture()
{
    std::string kValue;
    if (g.kConfig.Get("Launcher", "Banner", kValue) && kValue == "drawn")
        return;
    std::vector<fs::path> kFiles = {game::StateFolder() / "banner"};
    for (const char* p : {"bmp", "png", "jpg", "jpeg"})
        kFiles.push_back(game::FindFile(game::ExeFolder(), (std::string("banner.") + p).c_str()));
    std::error_code ec;
    for (const fs::path& k : kFiles)
        if (!k.empty() && fs::exists(k, ec))
        {
            if (art::LoadBanner(g.pRenderer, k.string().c_str()))
                return;
            Note("Can't read the picture " + k.filename().string() + ". Use a PNG, JPG or BMP.", true);
        }
}

static void SetPicture(const fs::path& akPicked)
{
    if (!art::LoadBanner(g.pRenderer, akPicked.string().c_str()))
    {
        Note("Can't read " + akPicked.filename().string() + ". Use a PNG, JPG or BMP.", true);
        return;
    }
    std::error_code ec;
    fs::copy_file(akPicked, game::StateFolder() / "banner", fs::copy_options::overwrite_existing, ec);
    g.kConfig.Set("Launcher", "Banner", "own");
    Note(ec ? "Couldn't keep a copy of the picture, so it's only for now" : "Picture changed", (bool)ec);
    SaveConfig();
}

static bool IsPicture(const fs::path& akFile)
{
    std::string k = akFile.extension().string();
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    for (const char* p : {".png", ".jpg", ".jpeg", ".bmp", ".webp", ".gif", ".avif"})  // the last ones to say why not
        if (k == p)
            return true;
    return false;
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
    ImU32 uiColor = akCheck.eState == game::Check::OK        ? kLampGreen
                    : akCheck.eState == game::Check::WARNING ? kLampAmber
                                                             : kLampRed;
    ImVec2 k = ImGui::GetCursorScreenPos();
    {
        Dimmed kDimmed;
        art::Lamp(kDimmed.pDraw, {k.x + Px(8), k.y + ImGui::GetTextLineHeight() * 0.5f}, Px(7), uiColor);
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
    BeginGroup("Oblivion's folder");
    float fButton = Px(110);
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - fButton - ImGui::GetStyle().ItemSpacing.x);
    if (InputText("##folder", "The folder that holds Data", g.acFolder, sizeof(g.acFolder)))
        SetGameFolder(g.acFolder);
    ImGui::SameLine();
    ImGui::BeginDisabled(g.bPicking);
    if (Button("Choose...", ImVec2(fButton, 0)))
        Pick(App::GAME);
    ImGui::EndDisabled();
    EndGroup("Oblivion's folder");

    if (g.kPrograms.size() > 1)
    {
        BeginGroup("Which build to play");
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (BeginCombo("##program", g.kProgram.string().c_str()))
        {
            for (const fs::path& k : g.kPrograms)
                if (ImGui::Selectable(k.string().c_str(), k == g.kProgram))
                {
                    g.kProgram = k;
                    Refresh();
                    SaveConfig();
                    break;
                }
            ImGui::EndCombo();
        }
        EndGroup("Which build to play");
    }

    BeginGroup("Ready to play?");
    for (const game::Check& kCheck : g.kChecks)
        DrawCheck(kCheck);
    DrawCheck(g.kVulkan);
    EndGroup("Ready to play?");

    DrawUpdate();

    if (Button("Collect logs"))
    {
        std::string kError;
        fs::path kArchive = game::CollectLogs(g.kGameFolder, g.kProgram, g.kSettingsFolder, Report(), kError);
        if (kArchive.empty())
            Note(kError, true);
        else
        {
            Note("Saved " + kArchive.filename().string());
            SDL_OpenURL(plat::FileUrl(kArchive.parent_path()).c_str());
        }
    }
    if (!g.kSettingsFolder.empty())
    {
        ImGui::SameLine();
        if (Button("Open saves and settings"))
            SDL_OpenURL(plat::FileUrl(g.kSettingsFolder).c_str());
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
    snprintf(g.acMo2, sizeof(g.acMo2), "%s", kSetup.kFolder.string().c_str());
    Refresh();
    SaveConfig();
    Note("Using the MO2 profile " + g.kProfile);
}

static std::string Count(size_t auiCount, const char* apOne, const char* apMany)
{
    return std::to_string(auiCount) + " " + (auiCount == 1 ? apOne : apMany);
}

// A white list with numbers and a bar on top. akName gives a line's text and says whether to mark it.
template <class Name> static void DrawList(const char* apTitle, float afWidth, size_t auiCount, Name akName)
{
    ImGui::BeginGroup();
    float fNumber = Px(44), fBar = Px(24);
    {
        Dimmed kDimmed;
        ImVec2 a = Whole(ImGui::GetCursorScreenPos()), b(a.x + afWidth, a.y + floorf(fBar));
        float x = a.x + floorf(fNumber);
        art::Raised(kDimmed.pDraw, a, {x, b.y}, g.fZoom, kSteelTop, kSteelBottom);
        art::Raised(kDimmed.pDraw, {x, a.y}, b, g.fZoom, kSteelTop, kSteelBottom);
        DrawLabel(a, {x, b.y}, "#", kInk);
        DrawLabel({x + Px(8), a.y}, b, apTitle, kInk, 0);
        a.y = b.y;
        b.y += Px(230);
        art::Sunken(kDimmed.pDraw, a, Whole(b), g.fZoom, kPaper);
    }
    ImGui::SetCursorPos({ImGui::GetCursorPosX() + Px(2), ImGui::GetCursorPosY() + floorf(fBar) + Px(2)});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {0, 0});
    ImGui::BeginChild(apTitle, {afWidth - Px(4), Px(226)}, ImGuiChildFlags_NavFlattened);
    float fLine = floorf(ImGui::GetTextLineHeight() + Px(5));
    ImGuiListClipper kClipper;
    kClipper.Begin((int)auiCount, fLine);
    while (kClipper.Step())
        for (int i = kClipper.DisplayStart; i < kClipper.DisplayEnd; ++i)
        {
            bool bMark = false;
            const char* pName = akName((size_t)i, bMark);
            char ac[16];
            snprintf(ac, sizeof(ac), "%d", i + 1);
            ImVec2 a = ImGui::GetCursorScreenPos(), b(a.x + ImGui::GetContentRegionAvail().x, a.y + fLine);
            Dimmed kDimmed;
            if (i & 1)
                kDimmed.pDraw->AddRectFilled(a, b, IM_COL32(236, 241, 249, 255));
            DrawLabel(a, {a.x + fNumber - Px(10), b.y}, ac, kFaded, 1);
            DrawLabel({a.x + fNumber + Px(6), a.y}, b, pName, bMark ? kAmber : kInk, 0);
            ImGui::Dummy({b.x - a.x, fLine});
            if (ImGui::CalcTextSize(pName).x > b.x - a.x - fNumber - Px(6))
                ImGui::SetItemTooltip("%s", pName);
        }
    DrawScrollbar();
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::EndGroup();
}

static void DrawModsPage()
{
    BeginGroup("Mod Organizer 2");
    ImGui::TextWrapped("Plays with the mods, plugins and load order of an MO2 profile. Install and sort mods in MO2 as "
                       "usual; they are read again each time you press Play.");
    ImGui::Dummy(ImVec2(0, Px(4)));
    float fButton = Px(110);
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - fButton - ImGui::GetStyle().ItemSpacing.x);
    if (InputText("##mo2", "The MO2 folder, with mods and profiles in it", g.acMo2, sizeof(g.acMo2)))
        SetMo2Folder(g.acMo2);
    ImGui::SameLine();
    ImGui::BeginDisabled(g.bPicking);
    if (Button("Choose...##mo2", ImVec2(fButton, 0)))
        Pick(App::MO2);
    ImGui::EndDisabled();

    if (!g.bSetup)
    {
        if (!g.kModsError.empty())
            DrawCheck({game::Check::FAILED, g.kModsError, ""});
        EndGroup("Mod Organizer 2");
        if (!g.kSetups.empty())
        {
            BeginGroup("Found on this computer");
            for (const fs::path& k : g.kSetups)
                if (Button(k.string().c_str()))
                {
                    SetMo2Folder(k);
                    break;
                }
            EndGroup("Found on this computer");
        }
        return;
    }

    ImGui::Dummy(ImVec2(0, Px(6)));
    ImGui::BeginDisabled(g.bRunning);
    if (Checkbox("Play with mods", &g.bMods))
    {
        Refresh();
        SaveConfig();
    }
    ImGui::SameLine(0, Px(30));
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Profile");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (BeginCombo("##profile", g.kProfile.c_str()))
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
        EndGroup("Mod Organizer 2");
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
#ifdef _WIN32
                   "Update idk64 on the Start page, or pick a newer Oblivion64.exe there."});
#else
                   "Build the newest one: git pull, then cmake --build build/linux-dev"});
#endif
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

    ImGui::EndDisabled();
    EndGroup("Mod Organizer 2");
    ImGui::BeginDisabled(!g.bMods);

    float fGap = Px(14), fWidth = floorf((ImGui::GetContentRegionAvail().x - fGap) / 2);
    size_t uiCount = g.kMods.kMods.size();
    DrawList("Mods (lower ones win)", fWidth, uiCount, [&](size_t i, bool& arMark) {
        const mo2::Mod& k = g.kMods.kMods[uiCount - 1 - i];
        arMark = k.bMissing || k.bDll;
        return k.kName.c_str();
    });
    ImGui::SameLine(0, fGap);
    DrawList("Plugins, in load order", fWidth, g.kMods.kPlugins.size(),
             [](size_t i, bool&) { return g.kMods.kPlugins[i].c_str(); });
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
    if (!g.iGame)
    {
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
    if (!g.bNoteBad && !g.kNote.empty() && SDL_TICKS_PASSED(SDL_GetTicks(), g.uiNoted + 6000))
        g.kNote.clear();
    if (g.iGame > 0)
    {
        int iStatus = 0;
        if (!plat::HasEnded(g.iGame, iStatus))
            return;
        g.iGame = 0;
        Uint32 uiSeconds = (SDL_GetTicks() - g.uiStarted) / 1000;
        Refresh();  // the game may have written its ini
        if (iStatus)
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

static bool Tab(const char* apText, bool abOn, float afX, float afBottom)
{
    float fWidth = Px(112), fHeight = Px(abOn ? 33 : 29);
    ImGui::SetCursorPos({afX, afBottom - fHeight});
    bool bPressed = Press(apText, {fWidth, fHeight});
    ImVec2 a = Whole(ImGui::GetItemRectMin()), b = Whole(ImGui::GetItemRectMax());
    if (abOn)  // grows over its neighbours and the line below
    {
        a.x -= Px(2);
        b = {b.x + Px(2), b.y + Px(2)};
    }
    art::Tab(ImGui::GetWindowDrawList(), a, b, g.fZoom, abOn, ImGui::IsItemHovered());
    ImGui::PushFont(abOn ? g.pHeading : nullptr);
    DrawLabel(a, b, apText, kInk);
    ImGui::PopFont();
    DrawFocus({a.x + Px(6), a.y + Px(6)}, {b.x - Px(6), b.y - Px(5)});
    return bPressed;
}

// One line of the list of settings pages. apOpen, for a line that holds others, gets a box with + or - and is flipped
// by a press.
// abTrunk: the line of the level above goes on past this one, to a later heading.
static bool TreeLine(const char* apText, bool abOn, int aiLevel, bool abLast, bool* apOpen = nullptr,
                     bool abTrunk = false)
{
    float fHeight = floorf(Px(25)), s = ImMax(1.0f, floorf(g.fZoom));
    bool bPressed = Press(apText, {ImGui::GetContentRegionAvail().x, fHeight});
    if (bPressed && apOpen)
        *apOpen = !*apOpen;
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    ImVec2 a = Whole(ImGui::GetItemRectMin()), b = Whole(ImGui::GetItemRectMax());
    float x = floorf(a.x + Px(12) + Px(20) * (float)aiLevel), y = floorf((a.y + b.y) / 2);

    // Dots down to the line and across to its name.
    for (float f = a.y; f < (abLast ? y : b.y); f += 2 * s)
        pDraw->AddRectFilled({x, f}, {x + s, f + s}, kFaded);
    for (float f = x; f < x + Px(14); f += 2 * s)
        pDraw->AddRectFilled({f, y}, {f + s, y + s}, kFaded);
    if (abTrunk && aiLevel > 0)
        for (float f = a.y, xt = floorf(a.x + Px(12) + Px(20) * (float)(aiLevel - 1)); f < b.y; f += 2 * s)
            pDraw->AddRectFilled({xt, f}, {xt + s, f + s}, kFaded);
    if (apOpen)
    {
        float r = floorf(Px(5));
        pDraw->AddRectFilled({x - r, y - r}, {x + r + s, y + r + s}, kFaded);
        pDraw->AddRectFilled({x - r + s, y - r + s}, {x + r, y + r}, kPaper);
        pDraw->AddRectFilled({x - r + 3 * s, y}, {x + r - 2 * s, y + s}, kInk);
        if (!*apOpen)
            pDraw->AddRectFilled({x, y - r + 3 * s}, {x + s, y + r - 2 * s}, kInk);
    }

    ImVec2 c(floorf(x + Px(18)), a.y + Px(2));
    ImVec2 d(ImMin(b.x, c.x + ImGui::CalcTextSize(apText).x + Px(12)), b.y - Px(2));
    if (abOn)
        pDraw->AddRectFilled(c, d, kPicked);
    else if (ImGui::IsItemHovered())
        pDraw->AddRectFilled(c, d, IM_COL32(218, 230, 248, 255));
    DrawLabel(c, d, apText, abOn ? kPaper : kInk);
    DrawFocus(c, d);
    return bPressed;
}

// The settings pages under their headings. A closed heading lights up for the page hidden in it.
static void DrawTree()
{
    const int iPage = g.iPage;
    for (int c = 0; c < kiCategoryCount; ++c)
    {
        const bool bLastCategory = c == kiCategoryCount - 1;
        bool& rOpen = g.abCategoryOpen[c];
        TreeLine(kaCategoryNames[c], iPage >= 0 && kaPages[iPage].iCategory == c && !rOpen, 0, bLastCategory, &rOpen);
        int iLast = -1;
        for (int i = 0; i < kiPageCount; ++i)
            if (kaPages[i].iCategory == c)
                iLast = i;
        for (int i = 0; i < kiPageCount; ++i)
            if (rOpen && kaPages[i].iCategory == c &&
                TreeLine(kaPages[i].pName, iPage == i, 1, i == iLast, nullptr, !bLastCategory))
                g.iPage = i;
    }
}

static void DrawLcd(ImVec2 akMin, ImVec2 akMax)
{
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    bool bBad = g.bNoteBad && !g.kNote.empty(), bReady = CanPlay();
    art::Lcd(pDraw, akMin, akMax, g.fZoom, bBad || (!bReady && !g.bRunning) ? kLcdAmber : kLcdGreen);
    ImVec2 a = Whole({akMin.x + Px(16), akMin.y + Px(12)});
    float fRight = akMax.x - Px(14);
    pDraw->PushClipRect({a.x, akMin.y + Px(6)}, {fRight, akMax.y - Px(6)}, true);
    auto Text = [&](float afX, float afY, ImFont* apFont, const std::string& akText, float afWrap = 0) {
        ImVec2 k = Whole({afX, afY});
        float s = Px(apFont == g.pLcdBig ? 2 : 1);  // the letters' shadow on the glass behind them
        const char* p = akText.c_str();
        pDraw->AddText(apFont, apFont->FontSize, {k.x + s, k.y + s}, IM_COL32(20, 40, 10, 45), p, nullptr, afWrap);
        pDraw->AddText(apFont, apFont->FontSize, k, kLcdInk, p, nullptr, afWrap);
        if (apFont == g.pLcdBig)  // bolder
            pDraw->AddText(apFont, apFont->FontSize, {k.x + ImMax(1.0f, floorf(g.fZoom)), k.y}, kLcdInk, p);
    };

    Text(a.x, a.y, g.pLcdBig, g.bRunning ? "RUNNING" : bBad ? "ERROR" : bReady ? "READY" : "NOT READY");
    float fLine = Px(15), y = a.y + Px(32);
    if (!g.kNote.empty())
        Text(a.x, y, g.pLcd, g.kNote, fRight - a.x);
    else if (g.kGameFolder.empty())
        Text(a.x, y, g.pLcd, "Choose Oblivion's folder on the Start page.", fRight - a.x);
    else if (!bReady && !g.bRunning)
        Text(a.x, y, g.pLcd, "The Start page shows what is missing.", fRight - a.x);
    else
    {
        auto Row = [&](const char* apName, const std::string& akValue) {
            Text(a.x, y, g.pLcd, apName);
            Text(a.x + Px(68), y, g.pLcd, akValue);
            y += fLine;
        };
        bool bMods = UsesMods();
        auto& rMods = g.kMods.kMods;
        auto iMods = std::count_if(rMods.begin(), rMods.end(), [](const mo2::Mod& ak) { return !ak.bMissing; });
        Row("MODS", bMods ? std::to_string(iMods) : "OFF");
        Row("PLUGINS", bMods ? std::to_string(g.kMods.kPlugins.size()) : "-");
        Row("PROFILE", bMods ? g.kProfile : "-");
    }
    pDraw->PopClipRect();
    art::LcdLines(pDraw, akMin, akMax, g.fZoom);
    if (!g.kNote.empty() && ImGui::IsMouseHoveringRect(akMin, akMax) && ImGui::IsWindowHovered())
        ImGui::SetTooltip("%s", g.kNote.c_str());
}

static void DrawPlayButton(ImVec2 akMin, ImVec2 akMax)
{
    bool bReady = CanPlay();
    ImGui::SetCursorPos(akMin);
    ImGui::BeginDisabled(!bReady);
    if (Press("play", {akMax.x - akMin.x, akMax.y - akMin.y}))
        Play();
    ImGui::EndDisabled();
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    bool bOver = ImGui::IsItemHovered(), bDown = bOver && ImGui::IsItemActive();
    ImU32 uiColor = !bReady ? IM_COL32(146, 154, 166, 255)
                    : bOver ? IM_COL32(70, 196, 34, 255)
                            : IM_COL32(46, 164, 22, 255);
    art::Gel(pDraw, akMin, akMax, g.fZoom, uiColor, bDown);

    const char* pText = g.bRunning ? "Running" : "Play";
    ImFont* pFont = g.pHeading;
    float fSize = roundf(Px(24)), fIcon = bReady ? Px(24) : 0;
    ImVec2 kText = pFont->CalcTextSizeA(fSize, FLT_MAX, 0, pText);
    ImVec2 k = Whole({(akMin.x + akMax.x - kText.x - fIcon) / 2, (akMin.y + akMax.y - kText.y) / 2});
    const ImU32 kDark = IM_COL32(8, 40, 4, 150), kWhite = IM_COL32(255, 255, 255, 255);
    for (int i = 1; i >= 0; --i)
    {
        float f = Px((float)i), y = (akMin.y + akMax.y) / 2 + f, s = Px(8);
        ImU32 ui = i ? kDark : kWhite;
        if (bReady)
            pDraw->AddTriangleFilled({k.x + f, y - s}, {k.x + f + s * 1.6f, y}, {k.x + f, y + s}, ui);
        pDraw->AddText(pFont, fSize, {k.x + fIcon + f, k.y + f}, ui, pText);
    }
    DrawFocus({akMin.x + Px(14), akMin.y + Px(6)}, {akMax.x - Px(14), akMax.y - Px(6)});
}

// In the corner of the banner: always while it is the drawn one, else under the mouse.
static void DrawPictureButtons(ImVec2 akMin, ImVec2 akMax)
{
    bool bOwn = art::HasBanner();
    if (bOwn && !(ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) &&
                  ImGui::IsMouseHoveringRect(akMin, akMax)))
        return;
    ImVec2 kChange(Px(150), ImGui::GetFrameHeight()), kRemove(Px(90), kChange.y);
    ImVec2 k(akMax.x - Px(14) - kChange.x, akMax.y - Px(14) - kChange.y);
    ImGui::BeginDisabled(g.bPicking);
    if (bOwn)
    {
        ImGui::SetCursorPos({k.x - Px(8) - kRemove.x, k.y});
        if (Button("Remove", kRemove))
        {
            art::DropBanner();
            g.kConfig.Set("Launcher", "Banner", "drawn");
            SaveConfig();
        }
    }
    ImGui::SetCursorPos(k);
    if (Button("Change picture...", kChange))
        Pick(App::PICTURE);
    ImGui::EndDisabled();
}

// The name in polished steel.
static void DrawTitle(ImVec2 ak)
{
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    float fSize = g.pTitle->FontSize, s = ImMax(1.0f, Px(1.5f));
    for (int x = -1; x <= 2; ++x)
        for (int y = -1; y <= 2; ++y)
            pDraw->AddText(g.pTitle, fSize, {ak.x + (float)x * s, ak.y + (float)y * s}, IM_COL32(8, 12, 22, 110),
                           "idk64");
    int iStart = pDraw->VtxBuffer.Size;
    pDraw->AddText(g.pTitle, fSize, ak, kPaper, "idk64");
    art::Shade(pDraw, iStart, ak.y + fSize * 0.25f, ak.y + fSize * 0.82f, kPaper, IM_COL32(120, 152, 200, 255));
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

    // On top the picture, and beside it the LCD over the Play button.
    float fPad = floorf(Px(12)), fTop = floorf(Px(178)), fSide = floorf(Px(290)), fStatus = floorf(Px(27));
    ImDrawList* pDraw = ImGui::GetWindowDrawList();
    ImVec2 kSize = kIO.DisplaySize;
    art::Metal(pDraw, {0, 0}, kSize);
    float fRight = kSize.x - fPad, fLeft = fRight - fSide;
    art::Banner(pDraw, {fPad, fPad}, {fLeft - fPad, fTop}, g.fZoom);
    DrawTitle(Whole({fPad + Px(22), fPad + Px(10)}));
    DrawPictureButtons({fPad, fPad}, {fLeft - fPad, fTop});
    DrawLcd({fLeft, fPad}, {fRight, fPad + floorf(Px(104))});
    DrawPlayButton({fLeft + Px(4), fTop - floorf(Px(48))}, {fRight - Px(4), fTop - Px(4)});

    // The sheet, with the open tab running into it.
    ImVec2 a(fPad, fTop + floorf(Px(48))), b(fRight, kSize.y - fStatus - fPad + Px(4));
    float fSheet = a.y;
    art::Raised(pDraw, a, Whole(b), g.fZoom, kSheet, kSheet);
    int iPage = g.iPage, iTab = iPage >= 0 ? 2 : -1 - iPage;
    static const char* const kapTabs[] = {"Start", "Mods", "Settings"};
    int iNew = iTab;
    for (int iPass = 0; iPass < 2; ++iPass)  // the open one last, over the others
        for (int i = 0; i < 3; ++i)
            if ((i == iTab) == (iPass == 1) &&
                Tab(kapTabs[i], i == iTab, a.x + Px(8) + (float)i * Px(112), fSheet + (i == iTab ? 0 : 1)))
                iNew = i;
    if (iPage >= 0)
        g.iSettingsPage = iPage;
    if (iNew != iTab)
        g.iPage = iNew == 2 ? g.iSettingsPage : -1 - iNew;

    float fInset = floorf(Px(16)), fPageLeft = a.x + fInset;
    if (iTab == 2)
    {
        float fTree = floorf(Px(186));
        ImVec2 c(a.x + fInset, a.y + fInset), d(a.x + fInset + fTree, floorf(b.y) - fInset);
        art::Sunken(pDraw, c, d, g.fZoom, kPaper);
        ImGui::SetCursorPos({c.x + Px(6), c.y + Px(8)});
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {0, 0});
        ImGui::BeginChild("tree", {d.x - c.x - Px(10), d.y - c.y - Px(14)}, ImGuiChildFlags_NavFlattened);
        DrawTree();
        DrawScrollbar();
        ImGui::EndChild();
        ImGui::PopStyleVar();
        fPageLeft = d.x + fInset;
    }
    if (g.iPage != iPage)
        g.pBinding = nullptr;

    ImGui::SetCursorPos({fPageLeft, a.y + fInset});
    ImGui::PushID(iPage);  // each page keeps its own scroll position
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
    ImGui::BeginChild("page", {b.x - fPageLeft - Px(8), b.y - a.y - 2 * fInset}, ImGuiChildFlags_NavFlattened);
    ImGui::PopStyleVar();
    // Always room for the scrollbar on the settings pages, so that nothing jumps between them.
    float fBar = iTab != 2 || ImGui::GetCurrentWindow()->ScrollbarY ? 0 : ImGui::GetStyle().ScrollbarSize;
    ImGui::BeginChild("inner", {ImGui::GetContentRegionAvail().x - fBar - Px(8), 0},
                      ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_NavFlattened);
    if (iPage == -2)
        DrawModsPage();
    else if (iPage < 0)
        DrawStartPage();
    else
        DrawSettingsPage(kaPages[iPage]);
    ImGui::EndChild();
    DrawScrollbar();
    ImGui::EndChild();
    ImGui::PopID();

    // The status bar.
    float y = kSize.y - fStatus, fZoom = floorf(Px(110));
    art::Sunken(pDraw, {fPad, y}, {fRight - fZoom - Px(4), kSize.y - Px(5)}, g.fZoom, kSheet);
    art::Sunken(pDraw, {fRight - fZoom, y}, {fRight, kSize.y - Px(5)}, g.fZoom, kSheet);
    std::string kStatus = g.kProgram.empty() ? "No build of the game chosen" : g.kProgram.string();
    DrawLabel({fPad + Px(8), y}, {fRight - fZoom - Px(10), kSize.y - Px(5)}, kStatus.c_str(), kFaded, 0);
    char ac[32];
    snprintf(ac, sizeof(ac), "Zoom %d%%", (int)lroundf(g.fZoom * 100));
    DrawLabel({fRight - fZoom, y}, {fRight, kSize.y - Px(5)}, ac, kFaded);
    ImGui::End();
}

static void ApplyStyle()
{
    ImGuiStyle kStyle;
    ImGui::StyleColorsDark(&kStyle);
    kStyle.WindowBorderSize = 0;
    kStyle.FramePadding = {8, 5};
    kStyle.ItemSpacing = {8, 6};
    kStyle.ScrollbarSize = 17;
    kStyle.GrabMinSize = 12;
    kStyle.DisabledAlpha = 0.45f;
    kStyle.ScaleAllSizes(g.fZoom);
    ImVec4* p = kStyle.Colors;
    p[ImGuiCol_WindowBg] = Vec(kSheet);
    p[ImGuiCol_ChildBg] = Vec(kSheet, 0);
    p[ImGuiCol_PopupBg] = Vec(kPaper);
    p[ImGuiCol_Border] = Vec(IM_COL32(58, 66, 78, 255));
    p[ImGuiCol_Text] = Vec(kInk);
    p[ImGuiCol_TextDisabled] = Vec(kFaded);
    p[ImGuiCol_Header] = Vec(kPicked, 0.30f);
    p[ImGuiCol_HeaderHovered] = Vec(kPicked, 0.22f);
    p[ImGuiCol_HeaderActive] = Vec(kPicked, 0.40f);
    p[ImGuiCol_NavCursor] = Vec(kPicked);
    p[ImGuiCol_ScrollbarBg] = Vec(IM_COL32(204, 209, 217, 255));
    p[ImGuiCol_ScrollbarGrab] = Vec(kFaded, 0.6f);
    p[ImGuiCol_ScrollbarGrabHovered] = p[ImGuiCol_ScrollbarGrabActive] = Vec(kFaded, 0.8f);
    p[ImGuiCol_TextSelectedBg] = Vec(kPicked, 0.35f);
    ImGui::GetStyle() = kStyle;
}

static void LoadFonts()
{
    static const ImWchar kaRanges[] = {0x20, 0x17F, 0x2013, 0x2026, 0};
    ImFontAtlas* pAtlas = ImGui::GetIO().Fonts;
    pAtlas->Clear();
    pAtlas->AddFontFromMemoryCompressedTTF(BodyFont_compressed_data, BodyFont_compressed_size, roundf(Px(17)), nullptr,
                                           kaRanges);
    g.pHeading = pAtlas->AddFontFromMemoryCompressedTTF(BoldFont_compressed_data, BoldFont_compressed_size,
                                                        roundf(Px(17)), nullptr, kaRanges);
    g.pTitle =
        pAtlas->AddFontFromMemoryCompressedTTF(TitleFont_compressed_data, TitleFont_compressed_size, roundf(Px(66)));
    auto Lcd = [&](float afSize) {
        ImFontConfig kPixels, kRest;
        kPixels.SizePixels = roundf(Px(afSize));
        ImFont* p = pAtlas->AddFontDefault(&kPixels);
        kRest.MergeMode = true;
        pAtlas->AddFontFromMemoryCompressedTTF(LcdFont_compressed_data, LcdFont_compressed_size, kPixels.SizePixels,
                                               &kRest, kaRanges);
        return p;
    };
    g.pLcd = Lcd(13);
    g.pLcdBig = Lcd(26);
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
    float fWas = g.fZoom;
    g.fZoom = ImClamp(g.fZoom + (bUp ? 0.1f : -0.1f), 0.8f, 2.5f);
    SDL_Window* pWindow = SDL_GetWindowFromID(akEvent.key.windowID);
    SDL_Rect kScreen;
    if (pWindow && !(SDL_GetWindowFlags(pWindow) & (SDL_WINDOW_MAXIMIZED | SDL_WINDOW_FULLSCREEN)) &&
        !SDL_GetDisplayUsableBounds(SDL_GetWindowDisplayIndex(pWindow), &kScreen))
    {
        // The window grows along around its middle, inside the screen.
        int iX, iY, iWidth, iHeight;
        SDL_GetWindowPosition(pWindow, &iX, &iY);
        SDL_GetWindowSize(pWindow, &iWidth, &iHeight);
        int iNewWidth = ImMin((int)lroundf((float)iWidth * g.fZoom / fWas), kScreen.w);
        int iNewHeight = ImMin((int)lroundf((float)iHeight * g.fZoom / fWas), kScreen.h);
        SDL_SetWindowSize(pWindow, iNewWidth, iNewHeight);
        SDL_SetWindowPosition(pWindow,
                              ImClamp(iX - (iNewWidth - iWidth) / 2, kScreen.x, kScreen.x + kScreen.w - iNewWidth),
                              ImClamp(iY - (iNewHeight - iHeight) / 2, kScreen.y, kScreen.y + kScreen.h - iNewHeight));
    }
    g.bFontsDirty = true;
    SaveConfig();
    return true;
}

int main(int, char**)
{
    plat::UseDllFolder();
    plat::DeleteMovedAside();
#ifdef SDL_MAIN_HANDLED
    SDL_SetMainReady();  // Windows: main is the program's own, not SDL2main's
#endif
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
    g.pRenderer = pRenderer;
    LoadPicture();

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
    snprintf(g.acFolder, sizeof(g.acFolder), "%s", g.kGameFolder.string().c_str());
    g.bMods = g.kConfig.Get("Mods", "Use", kValue) && kValue == "1";
    g.kConfig.Get("Mods", "Profile", g.kProfile);
    if (g.kConfig.Get("Mods", "MO2", kValue) && !kValue.empty())
        g.kSetup.kFolder = kValue;
    else
        g.kSetups = mo2::FindSetups();
    snprintf(g.acMo2, sizeof(g.acMo2), "%s", g.kSetup.kFolder.string().c_str());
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
                if (IsPicture(kEvent.drop.file))
                    SetPicture(kEvent.drop.file);
                else if (g.iPage == -2)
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
                if (g.ePick == App::PICTURE)
                    SetPicture(g.kPicked);
                else if (g.ePick == App::MO2)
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
    std::_Exit(0);
}
