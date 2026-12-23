#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Util.h"

#include "OBSE/HUDFramework/Settings.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <vector>

static SettingT<INISettingCollection> bHUDFramework("bHUDFramework:HUD", true);
static SettingT<INISettingCollection> bSpellBar("bSpellBar:HUD", true);
static SettingT<INISettingCollection> fHUDScale("fHUDScale:HUD", 1.0f);

namespace hfw { namespace ini {

IniSetting iHUDEditKey("iHUDEditKey:HUD", 68);   // F10
IniSetting bSpellBarTapCasts("bSpellBarTapCasts:HUD", true);
IniSetting iSpellBarShow("iSpellBarShow:HUD", kAlways);
IniSetting iSpellBarSlots("iSpellBarSlots:HUD", 10);
IniSetting bSpellBarVertical("bSpellBarVertical:HUD", false);
IniSetting fSpellBarOpacity("fSpellBarOpacity:HUD", 1.0f);
IniSetting bSpellBarCosts("bSpellBarCosts:HUD", true);
IniSetting bSpellBarKeys("bSpellBarKeys:HUD", true);
IniSetting bSpellBarRowNames("bSpellBarRowNames:HUD", true);
IniSetting bSkillLevelUp("bSkillLevelUp:HUD", true);
IniSetting bSkillProgress("bSkillProgress:HUD", true);
IniSetting aRowKeys[3] = {{"iSpellBarRow1Key:HUD", 42}, {"iSpellBarRow2Key:HUD", 29}, {"iSpellBarRow3Key:HUD", 56}};
IniSetting aSlotKeys[10] = {{"iSpellBarKey1:HUD", 2}, {"iSpellBarKey2:HUD", 3}, {"iSpellBarKey3:HUD", 4},
                            {"iSpellBarKey4:HUD", 5}, {"iSpellBarKey5:HUD", 6}, {"iSpellBarKey6:HUD", 7},
                            {"iSpellBarKey7:HUD", 8}, {"iSpellBarKey8:HUD", 9}, {"iSpellBarKey9:HUD", 10},
                            {"iSpellBarKey10:HUD", 11}};

void Save(Setting& setting) {
    IniSetting::stCollection.WriteSetting(setting);
    LoadConfig();
}

}} // namespace hfw::ini

namespace hfw {

const char kPluginDir[] = "Data\\OBSE\\Plugins\\";
static const char kIni[] = "Data\\OBSE\\Plugins\\HUDFramework.ini";
static Config g_config;

std::string FullPath(const std::string& name) {
    bool absolute = !name.empty() && (name[0] == '/' || (name.size() > 1 && name[1] == ':'));
    return absolute ? name : kPluginDir + name;
}

Config& GetConfig() { return g_config; }

static float ReadFloat(const char* section, const char* key, float def, const std::string& ini) {
    char buf[64];
    char defBuf[64];
    snprintf(defBuf, sizeof(defBuf), "%g", def);
    GetPrivateProfileStringA(section, key, defBuf, buf, sizeof(buf), ini.c_str());
    return static_cast<float>(atof(buf));
}

static RGBA ReadColor(const char* section, const char* key, RGBA def, const std::string& ini) {
    char buf[64];
    GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), ini.c_str());
    int v[4] = {def.r, def.g, def.b, 255};
    int n = 0;
    const char* p = buf;
    while (*p && n < 4) {
        while (*p == ' ' || *p == '\t') ++p;
        if (!*p) break;
        char* end = nullptr;
        long x = strtol(p, &end, 10);
        if (end == p) return def;          // not a number: keep default
        v[n++] = x < 0 ? 0 : (x > 255 ? 255 : int(x));
        p = end;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == ',') ++p;
        else if (*p && *p != ';') return def;
        else break;
    }
    if (n < 3) return def;                 // empty or incomplete: default
    if (n == 3) v[3] = 255;
    return RGBA{uint8_t(v[0]), uint8_t(v[1]), uint8_t(v[2]), uint8_t(v[3])};
}

static int ParseAnchorName(const char* text, int fallback) {
    static const char* names[9] = {"topleft", "top", "topright", "left", "center",
                                   "right", "bottomleft", "bottom", "bottomright"};
    std::string k;
    for (const char* p = text; *p; ++p)
        if (*p != ' ' && *p != '_' && *p != '-') k += static_cast<char>(tolower(static_cast<unsigned char>(*p)));
    if (k == "centre" || k == "middle") k = "center";
    for (int i = 0; i < 9; ++i) if (k == names[i]) return i;
    if (k.size() == 1 && k[0] >= '0' && k[0] <= '8') return k[0] - '0';
    return fallback;
}

void LoadConfig() {
    const std::string ini = kIni;
    Config& c = g_config;
    c.enabled            = bHUDFramework.uValue.b && GetPrivateProfileIntA("General", "Enabled", 1, ini.c_str()) != 0;
    c.debugLog           = GetPrivateProfileIntA("General", "DebugLog", 0, ini.c_str()) != 0;
    c.hideInMenusDefault = GetPrivateProfileIntA("Display", "HideInMenusDefault", 1, ini.c_str()) != 0;
    c.uiScale            = ReadFloat("Display", "UIScale", 1.0f, ini);
    c.referenceHeight    = ReadFloat("Display", "ReferenceHeight", 1080.0f, ini);
    char buf[MAX_PATH];
    GetPrivateProfileStringA("Font", "FontFile", "HUDFramework\\font.ttf", buf, sizeof(buf), ini.c_str());
    c.fontFile = buf;
    GetPrivateProfileStringA("Layout", "LayoutFile", "HUDFramework_Layout.ini", buf, sizeof(buf), ini.c_str());
    c.layoutFile = buf;

    c.spellBarEnabled = bSpellBar.uValue.b && GetPrivateProfileIntA("SpellBar", "Enabled", 1, ini.c_str()) != 0;
    GetPrivateProfileStringA("SpellBar", "Anchor", "Bottom", buf, sizeof(buf), ini.c_str());
    c.spellBarAnchor = ParseAnchorName(buf, 7);
    c.spellBarX       = ReadFloat("SpellBar", "X", 0.0f, ini);
    c.spellBarY       = ReadFloat("SpellBar", "Y", -150.0f, ini);
    c.slotSize        = ReadFloat("SpellBar", "SlotSize", 44.0f, ini);
    c.slotSpacing     = ReadFloat("SpellBar", "Spacing", 4.0f, ini);
    c.holdToBind      = ReadFloat("SpellBar", "HoldToBindSeconds", 0.6f, ini);
    c.showEmptyRows   = GetPrivateProfileIntA("SpellBar", "ShowEmptyRows", 0, ini.c_str()) != 0;
    c.showRowLabels   = GetPrivateProfileIntA("SpellBar", "ShowRowLabels", 1, ini.c_str()) != 0;
    c.showWhenEmpty   = GetPrivateProfileIntA("SpellBar", "ShowHintWhenEmpty", 1, ini.c_str()) != 0;
    c.spellBarOpacity = ReadFloat("SpellBar", "Opacity", 1.0f, ini);
    {
        const char* S = "SpellBarStyle";
        SpellBarStyle& st = c.style;
        const SpellBarStyle d;
        st.panel               = ReadColor(S, "PanelColor", d.panel, ini);
        st.panelPadding        = ReadFloat(S, "PanelPadding", d.panelPadding, ini);
        st.slot                = ReadColor(S, "SlotColor", d.slot, ini);
        st.emptySlot           = ReadColor(S, "EmptySlotColor", d.emptySlot, ini);
        st.border              = ReadColor(S, "BorderColor", d.border, ini);
        st.emptyBorder         = ReadColor(S, "EmptyBorderColor", d.emptyBorder, ini);
        st.activeRowBorder     = ReadColor(S, "ActiveRowBorderColor", d.activeRowBorder, ini);
        st.selectedBorder      = ReadColor(S, "SelectedBorderColor", d.selectedBorder, ini);
        st.borderThickness     = ReadFloat(S, "BorderThickness", d.borderThickness, ini);
        st.selectedBorderThickness = ReadFloat(S, "SelectedBorderThickness", d.selectedBorderThickness, ini);
        st.rounding            = ReadFloat(S, "Rounding", d.rounding, ini);
        st.iconInset           = ReadFloat(S, "IconInset", d.iconInset, ini);
        st.unaffordableTint    = ReadColor(S, "UnaffordableIconTint", d.unaffordableTint, ini);
        st.keyText             = ReadColor(S, "KeyNumberColor", d.keyText, ini);
        st.emptyKeyText        = ReadColor(S, "EmptyKeyNumberColor", d.emptyKeyText, ini);
        st.cost                = ReadColor(S, "CostColor", d.cost, ini);
        st.costUnaffordable    = ReadColor(S, "CostUnaffordableColor", d.costUnaffordable, ini);
        st.label               = ReadColor(S, "RowLabelColor", d.label, ini);
        st.activeLabel         = ReadColor(S, "ActiveRowLabelColor", d.activeLabel, ini);
        st.message             = ReadColor(S, "MessageColor", d.message, ini);
        st.textOutline         = ReadColor(S, "TextOutlineColor", d.textOutline, ini);
        st.holdProgress        = ReadColor(S, "HoldProgressColor", d.holdProgress, ini);
        st.flashCast           = ReadColor(S, "CastFlashColor", d.flashCast, ini);
        st.flashBind           = ReadColor(S, "StoreFlashColor", d.flashBind, ini);
        st.flashError          = ReadColor(S, "ErrorFlashColor", d.flashError, ini);
        st.keyTextSize         = ReadFloat(S, "KeyNumberSize", d.keyTextSize, ini);
        st.costTextSize        = ReadFloat(S, "CostSize", d.costTextSize, ini);
        st.labelTextSize       = ReadFloat(S, "RowLabelSize", d.labelTextSize, ini);
        st.messageTextSize     = ReadFloat(S, "MessageSize", d.messageTextSize, ini);
        st.showKeyNumbers      = GetPrivateProfileIntA(S, "ShowKeyNumbers", 1, ini.c_str()) != 0;
        st.showCost            = GetPrivateProfileIntA(S, "ShowCost", 1, ini.c_str()) != 0;
        st.textOutlineOn       = GetPrivateProfileIntA(S, "TextOutline", 1, ini.c_str()) != 0;
        char tb[MAX_PATH];
        GetPrivateProfileStringA(S, "SlotFrameTexture", "", tb, sizeof(tb), ini.c_str());      st.slotFrameTexture = tb;
        GetPrivateProfileStringA(S, "SlotBackgroundTexture", "", tb, sizeof(tb), ini.c_str()); st.slotBackgroundTexture = tb;
        GetPrivateProfileStringA(S, "PanelTexture", "", tb, sizeof(tb), ini.c_str());          st.panelTexture = tb;
        st.frameOverhang       = ReadFloat(S, "FrameOverhang", d.frameOverhang, ini);
        st.textureTint         = ReadColor(S, "TextureTint", d.textureTint, ini);
        st.panelTextureBorder  = ReadFloat(S, "PanelTextureBorder", 0.0f, ini);
        st.panelBorderSize     = ReadFloat(S, "PanelBorderSize", 0.0f, ini);
        st.slotTextureBorder   = ReadFloat(S, "SlotTextureBorder", 0.0f, ini);
        st.slotBorderSize      = ReadFloat(S, "SlotBorderSize", 0.0f, ini);
        if (st.borderThickness < 0) st.borderThickness = 0;
        if (st.selectedBorderThickness < 0) st.selectedBorderThickness = 0;
        if (st.rounding < 0) st.rounding = 0;
        if (st.iconInset < 0) st.iconInset = 0;
        if (st.panelPadding < 0) st.panelPadding = 0;
        if (st.keyTextSize < 4) st.keyTextSize = d.keyTextSize;
        if (st.costTextSize < 4) st.costTextSize = d.costTextSize;
        if (st.labelTextSize < 4) st.labelTextSize = d.labelTextSize;
        if (st.messageTextSize < 4) st.messageTextSize = d.messageTextSize;
    }

    if (c.slotSize < 16.0f) c.slotSize = 44.0f;
    if (c.slotSpacing < 0.0f) c.slotSpacing = 0.0f;
    if (c.holdToBind < 0.2f) c.holdToBind = 0.2f;
    if (c.spellBarOpacity <= 0.0f || c.spellBarOpacity > 1.0f) c.spellBarOpacity = 1.0f;

    auto Key = [](const Setting& s) { return s.uValue.i > 0 && s.uValue.i < 264 ? s.uValue.i : 0; };
    c.tapCasts = ini::bSpellBarTapCasts.uValue.b;
    c.showWhen = ini::iSpellBarShow.uValue.i;
    c.slots = (std::max)(1, (std::min)(10, (int)ini::iSpellBarSlots.uValue.i));
    c.vertical = ini::bSpellBarVertical.uValue.b;
    c.spellBarOpacity *= (std::max)(0.1f, (std::min)(1.0f, ini::fSpellBarOpacity.uValue.f));
    c.style.showCost &= ini::bSpellBarCosts.uValue.b;
    c.style.showKeyNumbers &= ini::bSpellBarKeys.uValue.b;
    c.showRowLabels &= ini::bSpellBarRowNames.uValue.b;
    for (int r = 0; r < 3; ++r) c.rowKeys[r] = Key(ini::aRowKeys[r]);
    for (int i = 0; i < 10; ++i) c.slotKeys[i] = Key(ini::aSlotKeys[i]);

    if (c.uiScale <= 0.05f) c.uiScale = 1.0f;
    if (c.referenceHeight < 100.0f) c.referenceHeight = 1080.0f;
    c.uiScale *= (std::max)(0.25f, (std::min)(4.0f, fHUDScale.uValue.f));
}

void ReloadConfigIfChanged() {
    static DWORD s_lastCheck;
    static uint64_t s_stamp;
    static bool s_loaded;
    DWORD now = GetTickCount();
    if (s_loaded && now - s_lastCheck < 1000) return;
    s_lastCheck = now;
    uint64_t stamp = 0;
    FileStamp(kIni, stamp);
    if (s_loaded && stamp == s_stamp) return;
    if (s_loaded) Log("HUDFramework.ini changed - settings reloaded");
    s_loaded = true;
    s_stamp = stamp;
    LoadConfig();
}

bool ReadFile(const std::string& path, std::string& out) {
    out.clear();
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    char buf[4096];
    while (size_t n = fread(buf, 1, sizeof(buf), f)) out.append(buf, n);
    fclose(f);
    return true;
}

bool WriteFile(const std::string& path, const std::string& data) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(data.data(), 1, data.size(), f) == data.size();
    return !fclose(f) && ok;
}

bool FileStamp(const std::string& path, uint64_t& stamp) {
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!GetFileAttributesExA(path.c_str(), GetFileExInfoStandard, &data)) return false;
    stamp = (uint64_t)data.ftLastWriteTime.dwHighDateTime << 32 | data.ftLastWriteTime.dwLowDateTime;
    return true;
}

static bool IsValidUtf8(const std::string& s) {
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        size_t n;
        if (c < 0x80)              n = 0;
        else if ((c >> 5) == 0x6)  n = 1;
        else if ((c >> 4) == 0xE)  n = 2;
        else if ((c >> 3) == 0x1E) n = 3;
        else return false;
        if (i + n >= s.size()) return false;
        for (size_t k = 1; k <= n; ++k)
            if ((static_cast<unsigned char>(s[i + k]) >> 6) != 0x2) return false;
        i += n + 1;
    }
    return true;
}

std::string ToUtf8(const std::string& s) {
    if (IsValidUtf8(s)) return s;
    int wlen = MultiByteToWideChar(CP_ACP, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (wlen <= 0) return s;
    std::vector<WCHAR> w(static_cast<size_t>(wlen));
    MultiByteToWideChar(CP_ACP, 0, s.data(), static_cast<int>(s.size()), w.data(), wlen);
    int len = WideCharToMultiByte(CP_UTF8, 0, w.data(), wlen, nullptr, 0, nullptr, nullptr);
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), wlen, &out[0], len, nullptr, nullptr);
    return out;
}

static void VLog(const char* fmt, va_list args) {
    char buf[1024];
    vsnprintf(buf, sizeof(buf), fmt, args);
    _MESSAGE("HUDFramework: %s", buf);
}

void Log(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    VLog(fmt, args);
    va_end(args);
}

void DebugLog(const char* fmt, ...) {
    if (!g_config.debugLog) return;
    va_list args;
    va_start(args, fmt);
    VLog(fmt, args);
    va_end(args);
}

} // namespace hfw
