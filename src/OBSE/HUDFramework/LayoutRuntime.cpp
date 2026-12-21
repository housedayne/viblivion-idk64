// HUD Framework - runs HUDFramework_Layout.ini in game: hot reload + live player stats.
#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/LayoutRuntime.h"

#include "OBSE/HUDFramework/Game.h"
#include "OBSE/HUDFramework/Layout.h"
#include "OBSE/HUDFramework/Util.h"
#include "OBSE/HUDFramework/WidgetManager.h"

namespace hfw { namespace layoutrt {

struct GameStats : layout::StatSource {
    bool GetStat(int av, float& cur, float& max) override { return game::ActorValue(av, cur, max); }
    bool GetLevel(int& level) override {
        level = game::PlayerLevel();
        return true;
    }
};

static std::vector<layout::Item> g_items;
static bool g_applied = false;

static void Reload(const std::string& path) {
    WidgetManager::Get().RemoveByPrefix("Layout.");
    g_items.clear();
    g_applied = false;
    std::string contents;
    if (!ReadFile(path, contents)) return;
    std::vector<std::string> warnings;
    g_items = layout::Parse(ToUtf8(contents), warnings);
    if (!g_items.empty() || !warnings.empty())
        Log("Layout: loaded %u widget(s) from %s", unsigned(g_items.size()), path.c_str());
    for (const std::string& w : warnings) Log("Layout warning: %s", w.c_str());
}

// Checks the file at most once per second; reloads when it appears, disappears or changes.
static void CheckFile() {
    static bool s_checked;
    static DWORD s_lastCheck;
    static std::string s_path;
    static uint64_t s_stamp;
    DWORD now = GetTickCount();
    if (s_checked && now - s_lastCheck < 1000) return;
    s_lastCheck = now;
    std::string path = GetConfig().layoutFile.empty() ? std::string() : FullPath(GetConfig().layoutFile);
    uint64_t stamp = 0;
    if (!path.empty()) FileStamp(path, stamp);
    if (s_checked && path == s_path && stamp == s_stamp) return;
    s_checked = true;
    s_path = path;
    s_stamp = stamp;
    Reload(path);
}

void MarkDirty() {
    g_applied = false;   // widgets were cleared (save loaded / main menu): rebuild next frame
}

void Tick(bool inMenuMode) {
    CheckFile();
    if (g_items.empty() || inMenuMode) return;   // never read game data during menus/loading
    if (!game::HasPlayer()) return;

    if (!g_applied) {
        layout::Apply(g_items);
        g_applied = true;
    }
    GameStats stats;
    layout::Update(g_items, stats);
}

}} // namespace hfw::layoutrt
