#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Placement.h"
#include "OBSE/HUDFramework/Util.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>

namespace hfw { namespace placement {

static std::map<std::string, Placement> s_all;
static bool s_loaded;

static std::string FileName() { return std::string(kPluginDir) + "HUDFramework\\Placement.ini"; }

static void Load() {
    if (s_loaded) return;
    s_loaded = true;
    std::string text;
    if (!ReadFile(FileName(), text)) return;
    size_t pos = 0;
    while (pos < text.size()) {
        size_t end = (std::min)(text.find('\n', pos), text.size());
        std::string line = text.substr(pos, end - pos);
        pos = end + 1;
        size_t eq = line.rfind('=');
        if (eq == std::string::npos || eq == 0 || line[0] == ';') continue;
        Placement p;
        int hidden = 0;
        if (sscanf(line.c_str() + eq + 1, "%f,%f,%f,%f,%f,%d", &p.anchorX, &p.anchorY, &p.dx, &p.dy, &p.scale, &hidden) != 6 ||
            !(p.scale >= 0.1f && p.scale <= 10.0f))
            continue;
        p.hidden = hidden != 0;
        s_all[line.substr(0, eq)] = p;
    }
}

const Placement* Find(const std::string& id) {
    Load();
    auto it = s_all.find(id);
    return it == s_all.end() ? nullptr : &it->second;
}

Placement& Get(const std::string& id) {
    Load();
    return s_all[id];
}

void Reset(const std::string& id) {
    Load();
    s_all.erase(id);
}

void ResetAll() {
    s_loaded = true;
    s_all.clear();
}

bool Any(const char* prefix) {
    Load();
    size_t n = strlen(prefix);
    for (auto& kv : s_all)
        if (kv.first.compare(0, n, prefix) == 0) return true;
    return false;
}

Transform ToPixels(const Placement& p, float screenW, float screenH) {
    const float unit = screenH / 1080.0f;
    Transform t;
    t.scale = p.scale;
    t.x = p.anchorX * screenW * (1 - p.scale) + p.dx * unit;
    t.y = p.anchorY * screenH * (1 - p.scale) + p.dy * unit;
    if (p.scale == 1) {   // whole pixels keep text and lines sharp
        t.x = std::floor(t.x + 0.5f);
        t.y = std::floor(t.y + 0.5f);
    }
    return t;
}

void Save() {
    std::string out = "; Where the HUD's pieces were put in the HUD editor.\r\n"
                      "; piece=anchor x, anchor y, right, down, size, hidden\r\n";
    for (auto& kv : s_all) {
        const Placement& p = kv.second;
        if (p.Same()) continue;
        char buf[160];
        snprintf(buf, sizeof(buf), "=%g,%g,%.1f,%.1f,%.3f,%d\r\n", p.anchorX, p.anchorY, p.dx, p.dy, p.scale, (int)p.hidden);
        out += kv.first + buf;
    }
    std::string dir = std::string(kPluginDir) + "HUDFramework";
    CreateDirectoryA(dir.c_str(), nullptr);
    if (!WriteFile(FileName(), out)) Log("Can't write %s", FileName().c_str());
}

}} // namespace hfw::placement
