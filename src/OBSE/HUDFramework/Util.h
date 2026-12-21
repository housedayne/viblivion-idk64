#pragma once
#include <cstdint>
#include <string>

namespace hfw {

struct RGBA { uint8_t r, g, b, a; };

// [SpellBarStyle] - all sizes in units (1 unit = 1 px at the reference height)
struct SpellBarStyle {
    RGBA  panel{0, 0, 0, 0};                 // background behind the whole bar (alpha 0 = none)
    float panelPadding = 6.0f;
    RGBA  slot{0, 0, 0, 160};
    RGBA  emptySlot{0, 0, 0, 90};
    RGBA  border{140, 120, 80, 170};
    RGBA  emptyBorder{140, 120, 80, 110};
    RGBA  activeRowBorder{230, 200, 120, 230};
    RGBA  selectedBorder{255, 215, 90, 255};
    float borderThickness = 1.0f;
    float selectedBorderThickness = 2.0f;
    float rounding = 0.0f;
    float iconInset = 3.0f;
    RGBA  unaffordableTint{95, 95, 95, 255};
    RGBA  keyText{255, 255, 255, 230};
    RGBA  emptyKeyText{200, 190, 160, 120};
    RGBA  cost{150, 195, 255, 255};
    RGBA  costUnaffordable{255, 90, 90, 255};
    RGBA  label{200, 190, 160, 210};
    RGBA  activeLabel{255, 220, 120, 255};
    RGBA  message{240, 225, 180, 255};
    RGBA  textOutline{0, 0, 0, 230};
    RGBA  holdProgress{255, 210, 90, 230};
    RGBA  flashCast{255, 255, 255, 170};
    RGBA  flashBind{255, 210, 90, 220};
    RGBA  flashError{255, 60, 60, 200};
    float keyTextSize = 13.0f;
    float costTextSize = 12.0f;
    float labelTextSize = 14.0f;
    float messageTextSize = 16.0f;
    bool  showKeyNumbers = true;
    bool  showCost = true;
    bool  textOutlineOn = true;
    // Game textures (paths inside Data, e.g. textures\menus\...). Empty = plain colours.
    std::string slotFrameTexture;        // drawn on top of each slot
    std::string slotBackgroundTexture;   // drawn behind each slot's icon
    std::string panelTexture;            // stretched behind the whole bar
    float frameOverhang = 0.0f;          // frame texture extends this far past the slot
    float panelTextureBorder = 0.0f;     // 9-slice: corner size in texture pixels (0 = plain stretch)
    float panelBorderSize = 0.0f;        // 9-slice: corner size on screen, units (0 = same as texture px)
    float slotTextureBorder = 0.0f;      // 9-slice for slot frame / background textures
    float slotBorderSize = 0.0f;
    RGBA  textureTint{255, 255, 255, 255};
};

struct Config {
    bool  enabled = true;
    float uiScale = 1.0f;          // extra multiplier on top of resolution scaling
    float referenceHeight = 1080.0f;
    std::string fontFile = "HUDFramework\\font.ttf"; // relative to the plugin folder
    bool  hideInMenusDefault = true;
    bool  debugLog = false;
    std::string layoutFile = "HUDFramework_Layout.ini"; // relative to plugin folder; empty = off

    // [SpellBar]
    bool  spellBarEnabled = true;
    bool  tapCasts = true;         // these six from Oblivion.ini, set in the HUD editor and the launcher
    int   showWhen = 0;            // ini::ShowWhen
    int   slots = 10;              // in each row
    bool  vertical = false;        // rows side by side, slots downwards
    int   rowKeys[3] = {42, 29, 56};
    int   slotKeys[10] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    int   spellBarAnchor = 7;      // 0-8, default Bottom (centre)
    float spellBarX = 0.0f;
    float spellBarY = -150.0f;
    float slotSize = 44.0f;
    float slotSpacing = 4.0f;
    float holdToBind = 0.6f;       // seconds
    bool  showEmptyRows = false;   // false = only rows with at least one spell
    bool  showRowLabels = true;
    bool  showWhenEmpty = true;    // show a hint bar when nothing is bound yet
    float spellBarOpacity = 1.0f;
    SpellBarStyle style;
};

// Data\OBSE\Plugins, where HUDFramework.ini and everything it names are; with a backslash at the end.
extern const char kPluginDir[];
std::string FullPath(const std::string& name);   // a name from the ini: absolute, or relative to kPluginDir

Config& GetConfig();
void LoadConfig();                 // HUDFramework.ini, then the switches in Oblivion.ini
// Re-reads HUDFramework.ini if it changed (checked at most once per second).
void ReloadConfigIfChanged();
void OnGameReset();                // a save loads or the main menu is back: widgets go

// Loose files, through the mod folders as every file of the game.
bool ReadFile(const std::string& path, std::string& out);
bool WriteFile(const std::string& path, const std::string& data);
// A stamp that changes with the file; false if there is no such file.
bool FileStamp(const std::string& path, uint64_t& stamp);

// Text from the game or an ANSI file for ImGui; text that already is UTF-8 stays as it is.
std::string ToUtf8(const std::string& s);

void Log(const char* fmt, ...);    // to obse.log
void DebugLog(const char* fmt, ...); // only when DebugLog=1

} // namespace hfw
