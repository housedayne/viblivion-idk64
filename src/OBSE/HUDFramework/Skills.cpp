#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Skills.h"

#include "OBSE/HUDFramework/Editor.h"
#include "OBSE/HUDFramework/Game.h"
#include "OBSE/HUDFramework/Overlay.h"
#include "OBSE/HUDFramework/Settings.h"

#include <algorithm>
#include <cfloat>
#include <chrono>
#include <cmath>
#include <deque>
#include <string>

namespace hfw { namespace skills {

enum { kFirst = 12, kLast = 32, kCount = kLast - kFirst + 1 };   // the actor values of the 21 skills

struct Known {
    int level = -1;
    float progress = 0;
};
static Known s_known[kCount];
static bool s_ready;

// A risen skill waiting for or being shown its notice.
struct Rise {
    int skill, level;
    double start = -1;   // not shown yet
};
static std::deque<Rise> s_rises;

// A used skill's bar: what it shows eases toward what the skill has.
struct Used {
    int skill, level;
    float shown, target;
    double last;
};
static std::deque<Used> s_used;   // newest first

static double Now() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

static float Ease(float t) {   // smooth start and end
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return t * t * (3 - 2 * t);
}

// The notice's timing: in, the bar sweeping full, a flash, held, out.
static const double kIn = 0.35, kSweep = 0.9, kFlash = 0.35, kHold = 1.6, kOut = 0.6;
static const double kNotice = kIn + kSweep + kFlash + kHold + kOut;
static const double kUsedFor = 3.0, kUsedFade = 0.6;   // a used skill's bar stays, then fades

void OnGameReset() {
    s_ready = false;
    s_rises.clear();
    s_used.clear();
}

void Tick(bool inMenuMode) {
    if (!game::HasPlayer()) {
        s_ready = false;
        return;
    }
    Known now[kCount];
    int risen = 0;
    for (int i = 0; i < kCount; ++i) {
        game::Skill(kFirst + i, now[i].level, now[i].progress);
        if (s_ready && now[i].level > s_known[i].level) ++risen;
    }
    // Making the character sets every skill at once: that is no rise.
    if (!s_ready || risen > 3) {
        for (int i = 0; i < kCount; ++i) s_known[i] = now[i];
        s_ready = true;
        return;
    }
    const double t = Now();
    for (int i = 0; i < kCount; ++i) {
        const Known& was = s_known[i];
        const Known& is = now[i];
        if (is.level > was.level && ini::bSkillLevelUp.uValue.b)
            for (int l = was.level + 1; l <= is.level; ++l) s_rises.push_back({kFirst + i, l});
        const bool gained = is.level > was.level || (is.level == was.level && is.progress > was.progress + 1e-5f);
        if (gained && !inMenuMode && ini::bSkillProgress.uValue.b) {
            auto it = std::find_if(s_used.begin(), s_used.end(), [&](const Used& u) { return u.skill == kFirst + i; });
            Used u = {kFirst + i, is.level, is.level > was.level ? 0.0f : was.progress, is.progress, t};
            if (it != s_used.end()) {
                if (it->level == is.level) u.shown = it->shown;
                s_used.erase(it);
            }
            s_used.push_front(u);
            if (s_used.size() > 3) s_used.pop_back();
        }
        s_known[i] = is;
    }
    // Shown one after another; those that rose in a menu (a trainer, a book) once it closes.
    if (!inMenuMode && !s_rises.empty()) {
        if (s_rises.front().start < 0) s_rises.front().start = t;
        else if (t - s_rises.front().start >= kNotice) {
            s_rises.pop_front();
            if (!s_rises.empty()) s_rises.front().start = t;
        }
    }
    while (!s_used.empty() && t - s_used.back().last > kUsedFor + kUsedFade) s_used.pop_back();
}

bool WantsLevelUp(bool inMenuMode) {
    if (editor::Editing()) return ini::bSkillLevelUp.uValue.b;
    return !inMenuMode && !s_rises.empty() && s_rises.front().start >= 0;
}

bool WantsProgress(bool inMenuMode) {
    if (editor::Editing()) return ini::bSkillProgress.uValue.b;
    return !inMenuMode && !s_used.empty();
}

// ------------------------------------------------------------------ drawing

static ImU32 Rgba(int r, int g, int b, float a) {
    int ia = (int)(a * 255 + 0.5f);
    return IM_COL32(r, g, b, ia < 0 ? 0 : ia > 255 ? 255 : ia);
}

static void Text(ImDrawList* dl, float size, ImVec2 pos, ImU32 color, float alpha, const char* text) {
    ImFont* font = overlay::FontAt(size);
    const float o = size >= 14 ? 1.5f : 1.0f;
    const ImU32 shadow = Rgba(0, 0, 0, alpha * 0.85f);
    static const float d[8][2] = {{-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}};
    for (const auto& v : d) dl->AddText(font, size, ImVec2(pos.x + v[0] * o, pos.y + v[1] * o), shadow, text);
    dl->AddText(font, size, pos, color, text);
}

static ImVec2 TextSize(float size, const char* text) {
    return overlay::FontAt(size)->CalcTextSizeA(size, FLT_MAX, 0.0f, text);
}

static std::string Upper(std::string s) {
    for (char& c : s)
        if (c >= 'a' && c <= 'z') c = (char)(c - 32);
    return s;
}

// A thin bar in the game's colours: a dark groove, the gold fill with a lighter top, and a glow at its end.
static void Bar(ImDrawList* dl, ImVec2 mn, ImVec2 mx, float fill, float alpha, float glow) {
    const float h = mx.y - mn.y, r = h * 0.5f;
    dl->AddRectFilled(ImVec2(mn.x - 1, mn.y - 1), ImVec2(mx.x + 1, mx.y + 1), Rgba(0, 0, 0, alpha * 0.7f), r + 1);
    dl->AddRectFilled(mn, mx, Rgba(40, 34, 24, alpha * 0.85f), r);
    fill = fill < 0 ? 0 : fill > 1 ? 1 : fill;
    if (fill > 0) {
        const float x = mn.x + (mx.x - mn.x) * fill;
        dl->AddRectFilledMultiColor(mn, ImVec2(x, mn.y + h * 0.5f), Rgba(250, 226, 150, alpha), Rgba(250, 226, 150, alpha),
                                    Rgba(214, 172, 82, alpha), Rgba(214, 172, 82, alpha));
        dl->AddRectFilledMultiColor(ImVec2(mn.x, mn.y + h * 0.5f), ImVec2(x, mx.y), Rgba(214, 172, 82, alpha),
                                    Rgba(214, 172, 82, alpha), Rgba(150, 110, 44, alpha), Rgba(150, 110, 44, alpha));
        const float g = alpha * (0.35f + 0.65f * glow);
        for (int i = 3; i >= 1; --i)
            dl->AddCircleFilled(ImVec2(x, (mn.y + mx.y) * 0.5f), h * (0.6f + i * 0.9f), Rgba(255, 236, 170, g * 0.12f));
    }
    if (glow > 0)
        dl->AddRectFilled(ImVec2(mn.x - 3, mn.y - 3), ImVec2(mx.x + 3, mx.y + 3), Rgba(255, 240, 190, glow * alpha * 0.35f),
                          r + 3);
}

// A soft dark band behind the words, fading out at its ends.
static void Backing(ImDrawList* dl, ImVec2 mn, ImVec2 mx, float alpha) {
    // On whole pixels, or the three parts leave a seam between them.
    mn = ImVec2(std::floor(mn.x), std::floor(mn.y));
    mx = ImVec2(std::floor(mx.x), std::floor(mx.y));
    const float w = mx.x - mn.x, edge = std::floor(w * 0.25f);
    const ImU32 c = Rgba(0, 0, 0, alpha * 0.45f), z = Rgba(0, 0, 0, 0);
    dl->AddRectFilledMultiColor(mn, ImVec2(mn.x + edge, mx.y), z, c, c, z);
    dl->AddRectFilled(ImVec2(mn.x + edge, mn.y), ImVec2(mx.x - edge, mx.y), c);
    dl->AddRectFilledMultiColor(ImVec2(mx.x - edge, mn.y), mx, c, z, z, c);
}

void DrawLevelUp(ImDrawList* dl, float sw, float sh, float scale) {
    Rise r = {kFirst + 1, 26, Now() - kIn - kSweep * 0.7};   // what the editor shows
    if (!editor::Editing()) {
        if (s_rises.empty() || s_rises.front().start < 0) return;
        r = s_rises.front();
    }
    const double age = Now() - r.start;
    float alpha = 1, fill = 1, glow = 0, rise = 0;
    if (age < kIn) {
        alpha = Ease((float)(age / kIn));
        rise = (1 - alpha) * 12;
        fill = 0;
    } else if (age < kIn + kSweep)
        fill = Ease((float)((age - kIn) / kSweep));
    else if (age < kIn + kSweep + kFlash)
        glow = 1 - (float)((age - kIn - kSweep) / kFlash);
    else if (age > kNotice - kOut)
        alpha = 1 - Ease((float)((age - (kNotice - kOut)) / kOut));
    if (editor::Editing()) alpha = 1, fill = 0.7f, glow = 0;

    const std::string name = game::SkillName(r.skill);
    char line[128];
    snprintf(line, sizeof(line), "%s INCREASED TO %d", Upper(name).c_str(), r.level);
    const float size = std::floor(30 * scale), smallSize = std::floor(18 * scale);
    const ImVec2 ts = TextSize(size, line);
    const float cx = std::floor(sw * 0.5f), top = std::floor(sh * 0.14f + rise * scale);
    const float barW = std::floor((std::max)(ts.x, 300 * scale)), barH = (std::max)(5.0f, std::floor(8 * scale));
    const ImVec2 barMin(cx - barW * 0.5f, top + ts.y + 10 * scale), barMax(cx + barW * 0.5f, barMin.y + barH);
    Backing(dl, ImVec2(barMin.x - 80 * scale, top - 10 * scale), ImVec2(barMax.x + 80 * scale, barMax.y + 12 * scale), alpha);
    Text(dl, size, ImVec2(std::floor(cx - ts.x * 0.5f), top), Rgba(240, 226, 186, alpha), alpha, line);
    Bar(dl, barMin, barMax, fill, alpha, glow);
    // The level in smallSize figures at the bar's right end, like Skyrim's.
    char lv[16];
    snprintf(lv, sizeof(lv), "%d", r.level);
    const ImVec2 ls = TextSize(smallSize, lv);
    Text(dl, smallSize, ImVec2(barMax.x + 8 * scale, std::floor((barMin.y + barMax.y - ls.y) * 0.5f)),
         Rgba(240, 226, 186, alpha * (0.4f + 0.6f * fill)), alpha, lv);
}

void DrawProgress(ImDrawList* dl, float sw, float sh, float scale) {
    std::deque<Used> list = s_used;
    const double t = Now();
    if (editor::Editing() && list.empty()) {
        list.push_back({kFirst + 1, 26, 0.45f, 0.45f, t});
        list.push_back({kFirst + 9, 12, 0.8f, 0.8f, t});
    }
    const float size = std::floor(21 * scale), barH = (std::max)(4.0f, std::floor(7 * scale));
    const float w = std::floor(280 * scale), gap = std::floor(8 * scale);
    // Bottom left, above the game's own bars; the newest at the bottom.
    const float x = std::floor(sw * 0.02f);
    float y = std::floor(sh * 0.80f);
    const float dt = ImGui::GetIO().DeltaTime;
    for (Used& u : list) {
        const double idle = t - u.last;
        float alpha = idle < kUsedFor ? 1.0f : 1.0f - (float)((idle - kUsedFor) / kUsedFade);
        if (editor::Editing()) alpha = 1;
        if (alpha <= 0) continue;
        // Ease the shown fill toward the skill's, on the real list so it carries to the next frame.
        for (Used& real : s_used)
            if (real.skill == u.skill) {
                real.shown += (real.target - real.shown) * (1 - std::exp(-dt * 6));
                u.shown = real.shown;
            }
        char label[96];
        snprintf(label, sizeof(label), "%s %d", game::SkillName(u.skill).c_str(), u.level);
        char pct[16];
        snprintf(pct, sizeof(pct), "%d%%", (int)(u.target * 100));
        const ImVec2 ls = TextSize(size, label), ps = TextSize(size * 0.85f, pct);
        const float top = y - ls.y - gap - barH;
        Backing(dl, ImVec2(x - 30 * scale, top - 6 * scale), ImVec2(x + w + 30 * scale, y + 6 * scale), alpha * 0.8f);
        Text(dl, size, ImVec2(x, top), Rgba(240, 226, 186, alpha), alpha, label);
        Text(dl, size * 0.85f, ImVec2(x + w - ps.x, top + ls.y - ps.y), Rgba(200, 186, 150, alpha), alpha, pct);
        Bar(dl, ImVec2(x, y - barH), ImVec2(x + w, y), u.shown, alpha, 0);
        y = top - gap * 1.6f;
    }
}

}} // namespace hfw::skills
