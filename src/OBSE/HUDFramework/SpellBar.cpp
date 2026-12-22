// HUD Framework - spell hotkey bar.
//   Shift / Ctrl / Alt + 1..0 (or the keys chosen in the settings)
//                              tap  -> make that spell active and cast it
//                              hold -> store your current active spell in that slot
//                                      (hold on a slot that already has it -> clear)

#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/SpellBar.h"

#include "OBSE/HUDFramework/Editor.h"
#include "OBSE/HUDFramework/Game.h"
#include "OBSE/HUDFramework/Overlay.h"
#include "OBSE/HUDFramework/Settings.h"
#include "OBSE/HUDFramework/SpellBarLogic.h"
#include "OBSE/HUDFramework/Util.h"
#include "RHI/RHI.h"

#include <algorithm>
#include <cfloat>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <vector>

namespace hfw { namespace spellbar {

// DirectInput scan codes. The left Shift, Ctrl and Alt also stand for the right ones, unless another row has those.
static bool RowKeyDown(int row) {
    const int* keys = GetConfig().rowKeys;
    if (!keys[row]) return false;
    if (game::IsKeyDown(static_cast<uint16_t>(keys[row]))) return true;
    const int twin = keys[row] == 0x2A ? 0x36 : keys[row] == 0x1D ? 0x9D : keys[row] == 0x38 ? 0xB8 : 0;
    if (!twin) return false;
    for (int r = 0; r < kRows; ++r)
        if (keys[r] == twin) return false;
    return game::IsKeyDown(static_cast<uint16_t>(twin));
}
static std::string RowLabel(int row) { return game::KeyName(GetConfig().rowKeys[row]); }
static std::string SlotLabel(int col) { return game::KeyName(GetConfig().slotKeys[col]); }

struct SlotRuntime {
    SpellItem* spell = nullptr;
    bool missing = false;         // bound but spell not found
    std::vector<std::string> icons;   // effect icon paths, best first
    double flashTime = -100.0;
    ImU32 flashColor = 0;
    double flashDuration = 0.35;
};

static Bars         g_bars;
static SlotRuntime  g_rt[kRows][kCols];
static HotkeyTracker g_tracker;
static std::string  g_charName;
static bool         g_needLoad = true;
static std::vector<int> g_hiddenKeys;   // the game doesn't get these now
static float        g_shown = 1.0f;    // fades in and out
static std::string  g_message;
static double       g_messageTime = -100.0;

static double Now() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

static void Message(const char* fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    g_message = ToUtf8(buf);
    g_messageTime = Now();
}

static ImU32 StyleCol(const RGBA& c) { return IM_COL32(c.r, c.g, c.b, c.a); }

static void Flash(int r, int c, ImU32 color, double duration) {
    g_rt[r][c].flashTime = Now();
    g_rt[r][c].flashColor = color;
    g_rt[r][c].flashDuration = duration;
}

static std::string SlotName(int r, int c) {
    return RowLabel(r) + "+" + SlotLabel(c);
}

// ------------------------------------------------------------------ persistence

static std::string SanitizeFileName(const std::string& n) {
    std::string out;
    for (char ch : n) out += (strchr("\\/:*?\"<>|", ch) || static_cast<unsigned char>(ch) < 32) ? '_' : ch;
    while (!out.empty() && (out.back() == ' ' || out.back() == '.')) out.pop_back();
    return out.empty() ? std::string("Unnamed") : out;
}

static std::string BarsFile(const std::string& charName) {
    std::string dir = std::string(kPluginDir) + "HUDFramework";
    CreateDirectoryA(dir.c_str(), nullptr);
    dir += "\\SpellBars";
    CreateDirectoryA(dir.c_str(), nullptr);
    return dir + "\\" + SanitizeFileName(charName) + ".ini";
}

static void Save() {
    if (g_charName.empty()) return;
    std::string path = BarsFile(g_charName);
    if (!WriteFile(path, Serialize(g_bars, g_charName))) Log("SpellBar: cannot write %s", path.c_str());
}

// Finds the spell for a slot. If the stored form ID no longer points at the same
// spell (load order changed), looks the spell up by name among known spells.
static bool Resolve(int r, int c) {
    Slot& s = g_bars.slots[r][c];
    SlotRuntime& rt = g_rt[r][c];
    rt.spell = nullptr;
    rt.missing = false;
    rt.icons.clear();
    if (s.Empty()) return false;

    bool changed = false;
    SpellItem* form = game::LookupSpell(s.formID);
    if (form && (s.name.empty() || game::SpellName(form) == s.name)) {
        rt.spell = form;
    } else if (SpellItem* alt = game::FindKnownSpellByName(s.name)) {
        Log("SpellBar: %s '%s' moved %08X -> %08X", SlotName(r, c).c_str(), s.name.c_str(), s.formID, game::FormID(alt));
        s.formID = game::FormID(alt);
        rt.spell = alt;
        changed = true;
    } else {
        rt.missing = true;
    }
    if (rt.spell) {
        if (s.name.empty()) { s.name = game::SpellName(rt.spell); changed = true; }
        rt.icons = game::SpellIconPaths(rt.spell);
    }
    return changed;
}

static void LoadFor(const std::string& name) {
    const bool renamed = !g_needLoad && !g_charName.empty() && name != g_charName;
    std::string path = BarsFile(name);
    std::string text;
    const bool in = ReadFile(path, text);

    if (in) {
        g_bars = Deserialize(text);
        Log("SpellBar: loaded %d slot(s) for '%s'", g_bars.BoundCount(), name.c_str());
    } else if (renamed) {
        // Character got (re)named, e.g. at the end of character creation: keep the bars.
        Log("SpellBar: character renamed '%s' -> '%s', keeping bars", g_charName.c_str(), name.c_str());
    } else {
        g_bars = Bars();
        Log("SpellBar: no saved bars for '%s'", name.c_str());
    }
    g_charName = name;
    g_needLoad = false;

    bool changed = false;
    for (int r = 0; r < kRows; ++r)
        for (int c = 0; c < kCols; ++c)
            changed |= Resolve(r, c);
    if (changed || (renamed && !in)) Save();
}

// ------------------------------------------------------------------ input

static void HideSlotKeys(bool hide) {
    const Config& cfg = GetConfig();
    std::vector<int> want;
    for (int c = 0; hide && c < cfg.slots; ++c)
        if (cfg.slotKeys[c]) want.push_back(cfg.slotKeys[c]);
    if (want == g_hiddenKeys) return;
    for (int k : g_hiddenKeys) game::HideKey(static_cast<uint16_t>(k), false);
    for (int k : want) game::HideKey(static_cast<uint16_t>(k), true);
    g_hiddenKeys = want;
}

static void DoCast(int r, int c) {
    Slot& s = g_bars.slots[r][c];
    SlotRuntime& rt = g_rt[r][c];
    if (s.Empty()) {
        Flash(r, c, StyleCol(GetConfig().style.flashError), 0.4);
        Message("%s is empty - select a spell, then hold %s to store it", SlotName(r, c).c_str(), SlotName(r, c).c_str());
        return;
    }
    if (!rt.spell) Resolve(r, c);
    if (!rt.spell) {
        Flash(r, c, StyleCol(GetConfig().style.flashError), 0.4);
        Message("%s: spell not found", s.name.c_str());
        return;
    }
    if (!game::PlayerKnowsSpell(rt.spell)) {
        Flash(r, c, StyleCol(GetConfig().style.flashError), 0.4);
        Message("You don't know %s", s.name.c_str());
        return;
    }
    if (!game::SetActiveSpell(rt.spell)) {
        Flash(r, c, StyleCol(GetConfig().style.flashError), 0.4);
        Message("Can't select %s right now", s.name.c_str());
        return;
    }
    if (GetConfig().tapCasts && !game::TapCast()) Log("SpellBar: no key casts, so the spell was only selected");
    Flash(r, c, StyleCol(GetConfig().style.flashCast), 0.3);
    Message("%s", s.name.c_str());
}

static void DoBind(int r, int c) {
    Slot& s = g_bars.slots[r][c];
    SlotRuntime& rt = g_rt[r][c];
    SpellItem* active = game::ActiveSpell();

    if (!s.Empty() && active && rt.spell == active) {
        Message("Cleared %s (%s)", SlotName(r, c).c_str(), s.name.c_str());
        s = Slot();
        Resolve(r, c);
        Save();
        Flash(r, c, IM_COL32(160, 160, 160, 200), 0.6);
        return;
    }
    if (!active) {
        Flash(r, c, StyleCol(GetConfig().style.flashError), 0.5);
        Message("Select a spell in your magic menu first, then hold %s", SlotName(r, c).c_str());
        return;
    }
    s.formID = game::FormID(active);
    s.name = game::SpellName(active);
    Resolve(r, c);
    Save();
    Flash(r, c, StyleCol(GetConfig().style.flashBind), 0.6);
    Message("%s  ->  %s", s.name.c_str(), SlotName(r, c).c_str());
    Log("SpellBar: bound %s = %08X '%s'", SlotName(r, c).c_str(), s.formID, s.name.c_str());
}

// ------------------------------------------------------------------ public

void Stop() {
    HideSlotKeys(false);
    g_tracker.Reset();
}

void OnGameReset() {
    g_needLoad = true;
    g_tracker.Reset();
    for (auto& row : g_rt) for (auto& rt : row) rt = SlotRuntime();
}

void Tick(bool inMenuMode) {
    const Config& cfg = GetConfig();
    if (!cfg.spellBarEnabled) { Stop(); return; }

    if (inMenuMode || !game::HasPlayer()) {
        Stop();   // never block typing in menus / console
        return;
    }

    std::string name = game::PlayerName();
    if (g_needLoad || name != g_charName) LoadFor(name);

    if (editor::Editing()) {
        Stop();
        g_shown = 1.0f;
        return;
    }

    KeyInput in;
    bool anyMod = false;
    for (int r = 0; r < kRows; ++r) {
        in.modifier[r] = RowKeyDown(r);
        anyMod |= in.modifier[r];
    }
    for (int c = 0; c < cfg.slots; ++c)
        in.digit[c] = cfg.slotKeys[c] && game::IsKeyDown(static_cast<uint16_t>(cfg.slotKeys[c]));

    HideSlotKeys(anyMod);

    for (const Action& a : g_tracker.Update(in, Now(), cfg.holdToBind)) {
        if (a.type == ActionType::Cast) DoCast(a.row, a.col);
        else                            DoBind(a.row, a.col);
    }

    // Comes at once, goes slowly.
    static double s_last, s_combatCheck;
    static bool s_combat;
    const double now = Now();
    bool show = cfg.showWhen == ini::kAlways || anyMod;
    if (!show && cfg.showWhen == ini::kInCombat) {
        if (now - s_combatCheck > 0.5) {
            s_combat = game::InCombat();
            s_combatCheck = now;
        }
        show = s_combat || now - g_messageTime < 3.0;
    }
    g_shown = show ? 1.0f : (std::max)(0.0f, g_shown - static_cast<float>(now - s_last) * 2.5f);
    s_last = now;
}

bool WantsDraw(bool inMenuMode) {
    const Config& cfg = GetConfig();
    if (!cfg.spellBarEnabled || inMenuMode || !game::HasPlayer() || g_needLoad) return false;
    if (editor::Editing()) return true;
    if (g_shown <= 0.0f && Now() - g_messageTime >= 2.5) return false;
    return g_bars.BoundCount() > 0 || cfg.showWhenEmpty || g_tracker.ActiveModifier() >= 0;
}

// ------------------------------------------------------------------ drawing

static ImU32 C(const RGBA& c, float alpha) {
    int a = static_cast<int>(c.a * alpha + 0.5f);
    return IM_COL32(c.r, c.g, c.b, a < 0 ? 0 : (a > 255 ? 255 : a));
}

static void Text(ImDrawList* dl, float size, ImVec2 pos, ImU32 color, float alpha, const char* text) {
    const SpellBarStyle& st = GetConfig().style;
    ImFont* font = overlay::FontAt(size);
    if (st.textOutlineOn) {
        float o = size >= 14.0f ? 1.5f : 1.0f;
        ImU32 oc = C(st.textOutline, alpha);
        static const float d[8][2] = {{-1,-1},{0,-1},{1,-1},{-1,0},{1,0},{-1,1},{0,1},{1,1}};
        for (const auto& v : d) dl->AddText(font, size, ImVec2(pos.x + v[0] * o, pos.y + v[1] * o), oc, text);
    }
    dl->AddText(font, size, pos, color, text);
}

static ImVec2 TextSize(float size, const char* text) {
    return overlay::FontAt(size)->CalcTextSizeA(size, FLT_MAX, 0.0f, text);
}

static ImTextureID TexID(rhi::Texture* t) {
    return (ImTextureID)(intptr_t)t;
}

// Draws a texture into [mn,mx]. With srcBorder > 0 it is drawn as a 9-slice: the
// corners keep their size (dstBorder px on screen) and only edges/centre stretch.
static void DrawTexture(ImDrawList* dl, rhi::Texture* tex, ImVec2 mn, ImVec2 mx,
                        float srcBorder, float dstBorder, ImU32 tint) {
    if (!tex) return;
    D3DSURFACE_DESC d;
    if (FAILED(tex->GetLevelDesc(0, &d)) || !d.Width || !d.Height) return;
    if (srcBorder <= 0.0f) {
        dl->AddImage(TexID(tex), mn, mx, ImVec2(0, 0), ImVec2(1, 1), tint);
        return;
    }
    float w = mx.x - mn.x, h = mx.y - mn.y;
    float b = dstBorder > 0 ? dstBorder : srcBorder;
    if (b * 2 > w) b = w * 0.5f;
    if (b * 2 > h) b = h * 0.5f;
    const float ux = srcBorder / d.Width, uy = srcBorder / d.Height;
    const float xs[4] = {mn.x, mn.x + b, mx.x - b, mx.x};
    const float ys[4] = {mn.y, mn.y + b, mx.y - b, mx.y};
    const float us[4] = {0.0f, ux, 1.0f - ux, 1.0f};
    const float vs[4] = {0.0f, uy, 1.0f - uy, 1.0f};
    for (int j = 0; j < 3; ++j)
        for (int i = 0; i < 3; ++i)
            if (xs[i + 1] > xs[i] && ys[j + 1] > ys[j])
                dl->AddImage(TexID(tex), ImVec2(xs[i], ys[j]), ImVec2(xs[i + 1], ys[j + 1]),
                             ImVec2(us[i], vs[j]), ImVec2(us[i + 1], vs[j + 1]), tint);
}

static void DrawMessage(ImDrawList* dl, float size, float cx, float bottomY, float op, double now) {
    double age = now - g_messageTime;
    if (g_message.empty() || age < 0 || age >= 2.5 || editor::Editing()) return;
    float a = (age < 2.0 ? 1.0f : 1.0f - static_cast<float>((age - 2.0) / 0.5)) * op;
    ImVec2 ts = TextSize(size, g_message.c_str());
    Text(dl, size, ImVec2(std::floor(cx - ts.x * 0.5f), std::floor(bottomY - ts.y)),
         C(GetConfig().style.message, a), a, g_message.c_str());
}

void Draw(ImDrawList* dl, float sw, float sh, float scale) {
    const Config& cfg = GetConfig();
    const SpellBarStyle& st = cfg.style;
    const float op = cfg.spellBarOpacity * g_shown;
    const double now = Now();
    const float S = std::floor(cfg.slotSize * scale);
    const float sp = std::floor(cfg.slotSpacing * scale);
    const int activeMod = g_tracker.ActiveModifier();
    SpellItem* activeSpell = game::ActiveSpell();
    const float magicka = game::CurrentMagicka();

    rhi::Texture* panelTex = st.panelTexture.empty() ? nullptr : overlay::Texture(st.panelTexture);
    rhi::Texture* frameTex = st.slotFrameTexture.empty() ? nullptr : overlay::Texture(st.slotFrameTexture);
    rhi::Texture* slotBgTex = st.slotBackgroundTexture.empty() ? nullptr : overlay::Texture(st.slotBackgroundTexture);
    const ImU32 texTint = C(st.textureTint, op);

    int rows[kRows], n = 0;
    for (int r = 0; r < kRows; ++r)
        if (cfg.rowKeys[r] && (cfg.showEmptyRows || g_bars.RowHasAny(r) || r == activeMod)) rows[n++] = r;
    for (int r = 0; r < kRows && !n && editor::Editing(); ++r)
        if (cfg.rowKeys[r]) rows[n++] = r;   // something to take hold of

    const float fx = (cfg.spellBarAnchor % 3) * 0.5f, fy = (cfg.spellBarAnchor / 3) * 0.5f;

    if (n == 0) {
        float msgSize = std::floor(st.messageTextSize * scale);
        float ax = fx * sw + cfg.spellBarX * scale, ay = fy * sh + cfg.spellBarY * scale;
        if (cfg.showWhenEmpty) {
            std::string keys;
            for (int r = 0; r < kRows; ++r)
                if (cfg.rowKeys[r]) keys += (keys.empty() ? "" : "/") + RowLabel(r);
            const std::string text = "Spell bar: pick a spell in your magic menu, then hold " + keys + " + " + SlotLabel(0) +
                                     (cfg.slots > 1 ? "-" + SlotLabel(cfg.slots - 1) : "") + " to store it";
            const char* hint = text.c_str();
            ImVec2 ts = TextSize(msgSize, hint);
            Text(dl, msgSize, ImVec2(std::floor(ax - fx * ts.x), std::floor(ay - fy * ts.y)),
                 C(st.message, 0.8f * op), op, hint);
        }
        DrawMessage(dl, msgSize, ax, ay - msgSize * 1.5f, cfg.spellBarOpacity, now);
        return;
    }

    const float labelSize = std::floor(st.labelTextSize * scale);
    float labelW = 0.0f, labelH = 0.0f;   // beside the rows, or above them when they stand
    if (cfg.showRowLabels && cfg.vertical)
        labelH = std::floor(labelSize + sp * 2);
    else if (cfg.showRowLabels) {
        for (int i = 0; i < n; ++i) labelW = (std::max)(labelW, TextSize(labelSize, RowLabel(rows[i]).c_str()).x);
        labelW = std::floor(labelW + sp * 3);
    }
    const float across = cfg.slots * S + (cfg.slots - 1) * sp, along = n * S + (n - 1) * sp;
    const float W = labelW + (cfg.vertical ? along : across);
    const float H = labelH + (cfg.vertical ? across : along);
    const float x0 = std::floor(fx * sw + cfg.spellBarX * scale - fx * W);
    const float y0 = std::floor(fy * sh + cfg.spellBarY * scale - fy * H);
    const float pad = std::floor(st.panelPadding * scale);

    // Panel behind everything
    ImVec2 pmn(x0 - pad, y0 - pad), pmx(x0 + W + pad, y0 + H + pad);
    if (st.panel.a > 0) dl->AddRectFilled(pmn, pmx, C(st.panel, op), st.rounding * scale);
    if (panelTex) DrawTexture(dl, panelTex, pmn, pmx, st.panelTextureBorder, st.panelBorderSize * scale, texTint);

    const float keySize = std::floor(st.keyTextSize * scale);
    const float costSize = std::floor(st.costTextSize * scale);
    const float round = st.rounding * scale;
    const float inset = std::floor(st.iconInset * scale);
    const float over = std::floor(st.frameOverhang * scale);
    int pressRow = -1, pressCol = -1;
    g_tracker.Pressing(pressRow, pressCol);
    const float progress = g_tracker.HoldProgress(now, cfg.holdToBind);

    for (int i = 0; i < n; ++i) {
        const int r = rows[i];
        const float step = i * (S + sp);
        const bool rowActive = (r == activeMod);

        if (cfg.showRowLabels) {
            const std::string label = RowLabel(r);
            float size = labelSize;
            ImVec2 ts = TextSize(size, label.c_str());
            if (cfg.vertical && ts.x > S + sp) {   // as wide as its slots at most
                size = std::floor(size * (S + sp) / ts.x);
                ts = TextSize(size, label.c_str());
            }
            const ImVec2 at = cfg.vertical ? ImVec2(x0 + step + (S - ts.x) * 0.5f, y0 + labelH - ts.y - sp)
                                           : ImVec2(x0 + labelW - ts.x - sp * 2, y0 + step + (S - ts.y) * 0.5f);
            Text(dl, size, ImVec2(std::floor(at.x), std::floor(at.y)), C(rowActive ? st.activeLabel : st.label, op), op,
                 label.c_str());
        }

        for (int c = 0; c < cfg.slots; ++c) {
            const Slot& s = g_bars.slots[r][c];
            const SlotRuntime& rt = g_rt[r][c];
            const float run = c * (S + sp);
            const ImVec2 mn(x0 + labelW + (cfg.vertical ? step : run), y0 + labelH + (cfg.vertical ? run : step));
            const ImVec2 mx(mn.x + S, mn.y + S);
            const bool empty = s.Empty();

            // Background
            dl->AddRectFilled(mn, mx, C(empty ? st.emptySlot : st.slot, op), round);
            if (slotBgTex) DrawTexture(dl, slotBgTex, mn, mx, st.slotTextureBorder, st.slotBorderSize * scale, texTint);

            // Icon
            float cost = 0.0f;
            bool affordable = true;
            if (rt.spell) {
                cost = game::SpellCost(rt.spell);
                affordable = cost <= magicka + 0.5f;
                ImVec2 imn(mn.x + inset, mn.y + inset), imx(mx.x - inset, mx.y - inset);
                rhi::Texture* tex = nullptr;
                for (const std::string& path : rt.icons)
                    if ((tex = overlay::Texture(path))) break;
                ImU32 tint = affordable ? C(RGBA{255, 255, 255, 255}, op) : C(st.unaffordableTint, op);
                if (tex) {
                    if (round > 0) dl->AddImageRounded(TexID(tex), imn, imx, ImVec2(0, 0), ImVec2(1, 1), tint, round);
                    else           dl->AddImage(TexID(tex), imn, imx, ImVec2(0, 0), ImVec2(1, 1), tint);
                } else {
                    std::string abbr = ToUtf8(s.name.substr(0, 4));
                    float size = std::floor(S * 0.30f);
                    ImVec2 ts = TextSize(size, abbr.c_str());
                    Text(dl, size, ImVec2(std::floor(mn.x + (S - ts.x) * 0.5f), std::floor(mn.y + (S - ts.y) * 0.5f)),
                         tint, op, abbr.c_str());
                }
            } else if (rt.missing) {
                float size = std::floor(S * 0.5f);
                ImVec2 ts = TextSize(size, "?");
                Text(dl, size, ImVec2(std::floor(mn.x + (S - ts.x) * 0.5f), std::floor(mn.y + (S - ts.y) * 0.5f)),
                     C(st.costUnaffordable, op), op, "?");
            }

            // Frame: texture if configured, else a coloured border
            const bool isSelected = rt.spell && rt.spell == activeSpell;
            if (frameTex) {
                DrawTexture(dl, frameTex, ImVec2(mn.x - over, mn.y - over), ImVec2(mx.x + over, mx.y + over),
                            st.slotTextureBorder, st.slotBorderSize * scale, texTint);
            } else if (st.borderThickness > 0) {
                const RGBA& bc = rowActive ? st.activeRowBorder : (empty ? st.emptyBorder : st.border);
                dl->AddRect(mn, mx, C(bc, op), round, 0, (std::max)(1.0f, st.borderThickness * scale));
            }
            if (isSelected && st.selectedBorderThickness > 0)
                dl->AddRect(mn, mx, C(st.selectedBorder, op), round, 0, (std::max)(1.0f, st.selectedBorderThickness * scale));
            else if (frameTex && rowActive && st.borderThickness > 0)
                dl->AddRect(mn, mx, C(st.activeRowBorder, op), round, 0, (std::max)(1.0f, st.borderThickness * scale));

            // Key number (top-left) and cost (bottom-right)
            if (st.showKeyNumbers && cfg.slotKeys[c]) {
                const std::string label = SlotLabel(c);
                float size = keySize;
                const float room = S - 2 * inset, width = TextSize(size, label.c_str()).x;
                if (width > room) size = (std::max)(6.0f, std::floor(size * room / width));
                Text(dl, size, ImVec2(mn.x + inset + 1.0f, mn.y + inset * 0.5f),
                     C(empty ? st.emptyKeyText : st.keyText, op), op, label.c_str());
            }
            if (st.showCost && rt.spell && cost > 0.5f) {
                char buf[16];
                snprintf(buf, sizeof(buf), "%.0f", cost);
                ImVec2 ts = TextSize(costSize, buf);
                Text(dl, costSize, ImVec2(mx.x - ts.x - inset - 1.0f, mx.y - ts.y - inset * 0.5f),
                     C(affordable ? st.cost : st.costUnaffordable, op), op, buf);
            }

            // Hold-to-store progress
            if (r == pressRow && c == pressCol && progress > 0.15f) {
                float h = (std::max)(3.0f, std::floor(S * 0.08f));
                dl->AddRectFilled(ImVec2(mn.x, mx.y - h), ImVec2(mn.x + S * progress, mx.y), C(st.holdProgress, op));
            }

            // Flash
            double age = now - rt.flashTime;
            if (age >= 0 && age < rt.flashDuration) {
                float a = (1.0f - static_cast<float>(age / rt.flashDuration)) * op;
                ImU32 fc = rt.flashColor;
                int fa = static_cast<int>(((fc >> IM_COL32_A_SHIFT) & 0xFF) * a);
                dl->AddRectFilled(mn, mx, (fc & ~IM_COL32_A_MASK) | (ImU32(fa) << IM_COL32_A_SHIFT), round);
            }
        }
    }

    DrawMessage(dl, std::floor(st.messageTextSize * scale), x0 + labelW + (W - labelW) * 0.5f, y0 - pad - sp, cfg.spellBarOpacity, now);
}

}} // namespace hfw::spellbar
