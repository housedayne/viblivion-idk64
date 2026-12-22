#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Editor.h"

#include "OBSE/HUDFramework/Game.h"
#include "OBSE/HUDFramework/Overlay.h"
#include "OBSE/HUDFramework/Placement.h"
#include "OBSE/HUDFramework/Settings.h"
#include "OBSE/HUDFramework/Util.h"
#include "OBSE/Hooks_HUDFramework.h"
#include "OBSE/Hooks_Input.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <vector>

namespace hfw { namespace editor {

enum { kEsc = 1, kLeft = 256, kRight = 257, kKeys = 264 };

struct Piece {
    std::string id, label;
    ImVec2 mn, mx;
};

static bool s_open;
static bool s_draining;               // closed, but the game doesn't get keys that are still down
static bool s_unsaved;
static bool s_editKeyWas;
static std::vector<Piece> s_pieces;
static std::string s_selected;
static bool s_dragging;
static ImVec2 s_grab;                 // from the mouse to the piece's corner
static ImVec2 s_mouse(-1, -1);
static float s_moveX, s_moveY, s_wheel;   // since the last frame
static bool s_was[kKeys];             // keys down on the last frame
static Setting* s_capture;            // the key setting that waits for a key

bool Editing() { return s_open; }

static bool Down(int key) { return game::IsKeyDown((uint16_t)key); }

static void Remember() {
    for (int k = 0; k < kKeys; ++k) s_was[k] = Down(k);
}

void Close() {
    if (!s_open) return;
    s_open = false;
    s_draining = true;
    s_dragging = false;
    s_capture = nullptr;
    s_pieces.clear();
    if (s_unsaved) placement::Save();
    s_unsaved = false;
}

void Tick(bool allowed) {
    s_pieces.clear();
    const int key = ini::iHUDEditKey.uValue.i;
    const bool down = key > 0 && key < kKeys && Down(key);
    const bool pressed = down && !s_editKeyWas;
    s_editKeyWas = down;
    if (!allowed) {
        Close();
        return;
    }
    if (s_open) {
        if (!s_capture && (pressed || (Down(kEsc) && !s_was[kEsc]))) Close();
    } else if (pressed) {
        s_open = true;
        s_draining = false;
        s_selected.clear();
        s_mouse = ImVec2(-1, -1);
        s_moveX = s_moveY = s_wheel = 0;
        Remember();
    }
}

void AddPiece(const std::string& id, const std::string& label, float x0, float y0, float x1, float y1) {
    if (!s_open || x1 <= x0 || y1 <= y0) return;
    for (Piece& p : s_pieces)
        if (p.id == id) {
            p.mn = ImVec2((std::min)(p.mn.x, x0), (std::min)(p.mn.y, y0));
            p.mx = ImVec2((std::max)(p.mx.x, x1), (std::max)(p.mx.y, y1));
            return;
        }
    s_pieces.push_back(Piece{id, label, ImVec2(x0, y0), ImVec2(x1, y1)});
}

void FeedMouse(float screenW, float screenH) {
    ImGuiIO& io = ImGui::GetIO();
    io.MouseDrawCursor = s_open;
    if (!s_open) {
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
        io.AddMouseButtonEvent(0, false);
        return;
    }
    if (s_mouse.x < 0) s_mouse = ImVec2(screenW * 0.5f, screenH * 0.75f);
    const float speed = (std::max)(1.0f, screenH / 1080.0f);
    s_mouse.x = (std::max)(0.0f, (std::min)(screenW - 1, s_mouse.x + s_moveX * speed));
    s_mouse.y = (std::max)(0.0f, (std::min)(screenH - 1, s_mouse.y + s_moveY * speed));
    io.AddMousePosEvent(s_mouse.x, s_mouse.y);
    io.AddMouseButtonEvent(0, Down(kLeft));
    io.AddMouseWheelEvent(0, s_wheel);
    s_moveX = s_moveY = 0;
}

// ------------------------------------------------------------------ moving

// The placement of a piece, made to follow the nearest corner, edge or centre of the screen if it had none.
static Placement& Edit(const Piece& piece, float sw, float sh) {
    s_unsaved = true;
    if (!placement::Find(piece.id)) {
        Placement& p = placement::Get(piece.id);
        const float cx = (piece.mn.x + piece.mx.x) / 2 / sw, cy = (piece.mn.y + piece.mx.y) / 2 / sh;
        p.anchorX = cx < 1 / 3.0f ? 0 : cx > 2 / 3.0f ? 1 : 0.5f;
        p.anchorY = cy < 1 / 3.0f ? 0 : cy > 2 / 3.0f ? 1 : 0.5f;
    }
    return placement::Get(piece.id);
}

static void Move(Piece& piece, float x, float y, float sw, float sh) {
    Placement& p = Edit(piece, sw, sh);
    const float unit = sh / 1080.0f, w = piece.mx.x - piece.mn.x, h = piece.mx.y - piece.mn.y, keep = 24 * unit;
    x = (std::max)(keep - w, (std::min)(sw - keep, x));   // some of it stays on the screen
    y = (std::max)(keep - h, (std::min)(sh - keep, y));
    p.dx += (x - piece.mn.x) / unit;
    p.dy += (y - piece.mn.y) / unit;
    piece.mn = ImVec2(x, y);
    piece.mx = ImVec2(x + w, y + h);
}

// Grows away from the nearest edges of the screen.
static void Resize(Piece& piece, float scale, float sw, float sh) {
    Placement& p = Edit(piece, sw, sh);
    scale = (std::max)(0.3f, (std::min)(4.0f, scale));
    if (std::fabs(scale - 1) < 0.02f) scale = 1;
    const float unit = sh / 1080.0f, k = scale / p.scale;
    if (k == 1) return;
    const float cx = (piece.mn.x + piece.mx.x) / 2 / sw, cy = (piece.mn.y + piece.mx.y) / 2 / sh;
    const float px = cx < 1 / 3.0f ? piece.mn.x : cx > 2 / 3.0f ? piece.mx.x : (piece.mn.x + piece.mx.x) / 2;
    const float py = cy < 1 / 3.0f ? piece.mn.y : cy > 2 / 3.0f ? piece.mx.y : (piece.mn.y + piece.mx.y) / 2;
    const float offX = p.anchorX * sw * (1 - p.scale) + p.dx * unit, offY = p.anchorY * sh * (1 - p.scale) + p.dy * unit;
    p.dx = (px + (offX - px) * k - p.anchorX * sw * (1 - scale)) / unit;
    p.dy = (py + (offY - py) * k - p.anchorY * sh * (1 - scale)) / unit;
    p.scale = scale;
    piece.mn = ImVec2(px + (piece.mn.x - px) * k, py + (piece.mn.y - py) * k);
    piece.mx = ImVec2(px + (piece.mx.x - px) * k, py + (piece.mx.y - py) * k);
}

// Moves a start or the middle or the end of a span onto the nearest line within reach. Returns the line, or -1.
static float Snap(float& start, float length, const std::vector<float>& lines, float reach) {
    float best = reach, line = -1, result = start;
    for (float to : lines)
        for (int i = 0; i < 3; ++i) {
            float at = start + length * i * 0.5f;
            if (std::fabs(to - at) < best) {
                best = std::fabs(to - at);
                line = to;
                result = to - length * i * 0.5f;
            }
        }
    start = result;
    return line;
}

static void Drag(Piece& piece, ImDrawList* dl, float sw, float sh) {
    const float unit = sh / 1080.0f, margin = 20 * unit;
    std::vector<float> xs = {0, margin, sw / 2, sw - margin, sw}, ys = {0, margin, sh / 2, sh - margin, sh};
    for (const Piece& o : s_pieces)
        if (o.id != piece.id) {
            xs.insert(xs.end(), {o.mn.x, (o.mn.x + o.mx.x) / 2, o.mx.x});
            ys.insert(ys.end(), {o.mn.y, (o.mn.y + o.mx.y) / 2, o.mx.y});
        }
    float x = s_mouse.x + s_grab.x, y = s_mouse.y + s_grab.y;
    const float lineX = Snap(x, piece.mx.x - piece.mn.x, xs, 7 * unit), lineY = Snap(y, piece.mx.y - piece.mn.y, ys, 7 * unit);
    const ImU32 color = IM_COL32(120, 200, 255, 170);
    if (lineX >= 0) dl->AddLine(ImVec2(lineX, 0), ImVec2(lineX, sh), color, unit);
    if (lineY >= 0) dl->AddLine(ImVec2(0, lineY), ImVec2(sw, lineY), color, unit);
    if (x != piece.mn.x || y != piece.mn.y) Move(piece, x, y, sw, sh);
}

static Piece* Under(ImVec2 at) {
    Piece* best = nullptr;   // the smallest: one may lie in another
    float area = FLT_MAX;
    for (Piece& p : s_pieces) {
        float a = (p.mx.x - p.mn.x) * (p.mx.y - p.mn.y);
        if (at.x >= p.mn.x && at.x < p.mx.x && at.y >= p.mn.y && at.y < p.mx.y && a < area) {
            area = a;
            best = &p;
        }
    }
    return best;
}

// ------------------------------------------------------------------ the panel

static void KeyButton(const char* label, Setting& setting, float width) {
    ImGui::PushID(&setting);
    if (label) {
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(label);
        ImGui::SameLine(ImGui::GetFontSize() * 8);
    }
    const bool waiting = s_capture == &setting;
    std::string text = waiting ? "Press a key" : game::KeyName(setting.uValue.i);
    if (waiting) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    if (ImGui::Button((text + "##key").c_str(), ImVec2(width, 0))) s_capture = waiting ? nullptr : &setting;
    if (waiting) ImGui::PopStyleColor();
    ImGui::PopID();
}

static bool IsRowKey(Setting* setting) {
    return setting == &ini::aRowKeys[0] || setting == &ini::aRowKeys[1] || setting == &ini::aRowKeys[2];
}

// Two slots, or two rows, never share a key: they trade.
static void Assign(Setting& setting, int key) {
    auto Trade = [&](Setting& other) {
        if (&other == &setting || other.uValue.i != key) return;
        other.uValue.i = setting.uValue.i;
        ini::Save(other);
    };
    for (Setting& s : ini::aRowKeys) Trade(s);
    for (Setting& s : ini::aSlotKeys) Trade(s);
    Trade(ini::iHUDEditKey);
    setting.uValue.i = key;
    ini::Save(setting);
}

static void Capture() {
    if (!s_capture) return;
    for (int k = 1; k < kKeys; ++k) {
        if (k == kLeft || k == kRight || !Down(k) || s_was[k]) continue;
        Setting* setting = s_capture;
        s_capture = nullptr;
        const bool clear = k == 211 || k == 14;   // Delete, Backspace
        if (k == kEsc || (clear && !IsRowKey(setting))) return;
        Assign(*setting, clear ? 0 : k);
        return;
    }
}

static void Toggle(const char* label, Setting& setting) {
    if (ImGui::Checkbox(label, &setting.uValue.b)) ini::Save(setting);
}

static void Choice(const char* label, Setting& setting, const char* choices) {
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 11);
    if (ImGui::Combo(label, (int*)&setting.uValue.i, choices)) ini::Save(setting);
}

static void Panel(float sw, float sh) {
    const float unit = sh / 1080.0f;
    ImGui::SetNextWindowPos(ImVec2(sw * 0.5f, sh * 0.4f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSizeConstraints(ImVec2(400 * unit, 0), ImVec2(sw, sh * 0.95f));
    ImGui::Begin("HUD editor", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize |
                                            ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav);
    ImGui::TextUnformatted("Drag to move, wheel to resize, right-click to hide.");
    ImGui::Separator();

    Piece* piece = nullptr;
    for (Piece& p : s_pieces)
        if (p.id == s_selected) piece = &p;
    if (piece) {
        const Placement* place = placement::Find(piece->id);
        ImGui::TextUnformatted(piece->label.c_str());
        float percent = (place ? place->scale : 1) * 100;
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 11);
        if (ImGui::SliderFloat("Size", &percent, 30, 400, "%.0f%%", ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_Logarithmic))
            Resize(*piece, percent / 100, sw, sh);
        place = placement::Find(piece->id);
        bool shown = !place || !place->hidden;
        if (ImGui::Checkbox("Show it", &shown)) Edit(*piece, sw, sh).hidden = !shown;
        ImGui::SameLine();
        ImGui::BeginDisabled(!placement::Find(piece->id));
        if (ImGui::Button("Put it back")) {
            placement::Reset(piece->id);
            s_unsaved = true;
        }
        ImGui::EndDisabled();
    } else
        ImGui::TextDisabled("Click a piece of the HUD to change it.");

    if (GetConfig().spellBarEnabled && ImGui::CollapsingHeader("Spell bar")) {
        Choice("When to show it", ini::iSpellBarShow, "Always\0In a fight or in use\0While its key is held\0");
        int tap = ini::bSpellBarTapCasts.uValue.b ? 0 : 1;
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 11);
        if (ImGui::Combo("Tapping a key", &tap, "Casts the spell\0Only selects it\0")) {
            ini::bSpellBarTapCasts.uValue.b = tap == 0;
            ini::Save(ini::bSpellBarTapCasts);
        }
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 11);
        int slots = GetConfig().slots;
        if (ImGui::SliderInt("Slots in a row", &slots, 1, 10, "%d", ImGuiSliderFlags_AlwaysClamp) &&
            slots != ini::iSpellBarSlots.uValue.i) {
            ini::iSpellBarSlots.uValue.i = slots;
            ini::Save(ini::iSpellBarSlots);
        }
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 11);
        ImGui::SliderFloat("Opacity", &ini::fSpellBarOpacity.uValue.f, 0.1f, 1.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
        if (ImGui::IsItemDeactivatedAfterEdit()) ini::Save(ini::fSpellBarOpacity);
        else if (ImGui::IsItemActive()) GetConfig().spellBarOpacity = ini::fSpellBarOpacity.uValue.f;
        Toggle("Vertical", ini::bSpellBarVertical);
        ImGui::SameLine(ImGui::GetFontSize() * 11);
        Toggle("Magicka costs", ini::bSpellBarCosts);
        Toggle("Key names", ini::bSpellBarKeys);
        ImGui::SameLine(ImGui::GetFontSize() * 11);
        Toggle("Row names", ini::bSpellBarRowNames);
    }
    if (ImGui::CollapsingHeader("Keys")) {
        const float wide = ImGui::GetFontSize() * 9, slot = ImGui::GetFontSize() * 4.6f;
        KeyButton("HUD editor", ini::iHUDEditKey, wide);
        if (GetConfig().spellBarEnabled) {
            static const char* const kRowLabels[] = {"First row", "Second row", "Third row"};
            for (int r = 0; r < 3; ++r) KeyButton(kRowLabels[r], ini::aRowKeys[r], wide);
            ImGui::TextUnformatted("Slots");
            for (int c = 0; c < 10; ++c) {
                if (c % 5) ImGui::SameLine();
                KeyButton(nullptr, ini::aSlotKeys[c], slot);
            }
            if (ImGui::Button("Default keys")) {
                static const int kRows[] = {42, 29, 56};
                for (int r = 0; r < 3; ++r) ini::aRowKeys[r].uValue.i = kRows[r];
                for (int c = 0; c < 10; ++c) ini::aSlotKeys[c].uValue.i = 2 + c;
                for (Setting& s : ini::aRowKeys) ini::Save(s);
                for (Setting& s : ini::aSlotKeys) ini::Save(s);
            }
        }
        ImGui::TextDisabled("%s", s_capture && IsRowKey(s_capture) ? "Press a key. Delete turns the row off, Esc keeps it."
                                  : s_capture                      ? "Press a key. Esc keeps the old one."
                                                                   : "Click a key to change it.");
    }

    ImGui::Separator();
    if (ImGui::Button("Put everything back")) ImGui::OpenPopup("sure");
    if (ImGui::BeginPopup("sure")) {
        ImGui::TextUnformatted("Undo every move, size and hidden piece?");
        if (ImGui::Button("Yes")) {
            placement::ResetAll();
            s_unsaved = true;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("No")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    const bool done = ImGui::Button("Done");
    ImGui::End();
    if (done) Close();
}

// ------------------------------------------------------------------ per frame

void Draw(ImDrawList* dl, float sw, float sh) {
    if (!s_open) return;
    const float unit = sh / 1080.0f;
    ImGui::PushFont(overlay::FontAt(17 * unit));
    ImGuiStyle& style = ImGui::GetStyle();
    style = ImGuiStyle();
    ImGui::StyleColorsDark(&style);
    style.WindowRounding = 3;
    style.FrameRounding = 2;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.07f, 0.08f, 0.94f);
    style.ScaleAllSizes(unit);
    style.MouseCursorScale = (std::max)(1.0f, unit);

    Capture();
    const bool overPanel = ImGui::GetIO().WantCaptureMouse && !s_dragging;
    Piece* hovered = overPanel ? nullptr : Under(s_mouse);
    if (!Down(kLeft)) s_dragging = false;
    if (!overPanel && Down(kLeft) && !s_was[kLeft]) {
        s_selected = hovered ? hovered->id : "";
        s_dragging = hovered != nullptr;
        if (hovered) s_grab = ImVec2(hovered->mn.x - s_mouse.x, hovered->mn.y - s_mouse.y);
    }
    Piece* selected = nullptr;
    for (Piece& p : s_pieces)
        if (p.id == s_selected) selected = &p;
    if (s_dragging && selected) Drag(*selected, dl, sw, sh);
    if (hovered && !s_dragging) {
        if (s_wheel != 0) {
            s_selected = hovered->id;
            const Placement* place = placement::Find(hovered->id);
            Resize(*hovered, (place ? place->scale : 1) * std::pow(1.05f, s_wheel), sw, sh);
        }
        if (Down(kRight) && !s_was[kRight]) {
            s_selected = hovered->id;
            Placement& place = Edit(*hovered, sw, sh);
            place.hidden = !place.hidden;
        }
    }
    if (selected && !s_dragging && !s_capture) {   // the arrow keys, for the last pixel
        static const struct { int key, x, y; } kArrows[] = {{203, -1, 0}, {205, 1, 0}, {200, 0, -1}, {208, 0, 1}};
        for (auto& a : kArrows)
            if (Down(a.key) && !s_was[a.key])
                Move(*selected, selected->mn.x + a.x * unit, selected->mn.y + a.y * unit, sw, sh);
    }

    ImFont* font = overlay::FontAt(14 * unit);
    for (const Piece& p : s_pieces) {
        const Placement* place = placement::Find(p.id);
        const bool hidden = place && place->hidden, strong = p.id == s_selected || (hovered && p.id == hovered->id);
        const ImU32 color = hidden ? IM_COL32(255, 110, 90, strong ? 255 : 170) : IM_COL32(120, 200, 255, strong ? 255 : 130);
        const ImVec2 mn(p.mn.x - 2 * unit, p.mn.y - 2 * unit), mx(p.mx.x + 2 * unit, p.mx.y + 2 * unit);
        if (hidden || strong) dl->AddRectFilled(mn, mx, (color & ~IM_COL32_A_MASK) | (ImU32)30 << IM_COL32_A_SHIFT);
        dl->AddRect(mn, mx, color, 0, 0, (p.id == s_selected ? 2 : 1) * unit);
        if (!strong && !hidden) continue;
        const std::string text = hidden ? p.label + " (hidden)" : p.label;
        const ImVec2 size = font->CalcTextSizeA(14 * unit, FLT_MAX, 0, text.c_str());
        ImVec2 at((std::max)(0.0f, (std::min)(sw - size.x - 8 * unit, mn.x)), mn.y - size.y - 4 * unit);
        if (at.y < 0) at.y = mx.y + 2 * unit;
        dl->AddRectFilled(at, ImVec2(at.x + size.x + 8 * unit, at.y + size.y + 2 * unit), IM_COL32(0, 0, 0, 190));
        dl->AddText(font, 14 * unit, ImVec2(at.x + 4 * unit, at.y + unit), color, text.c_str());
    }

    Panel(sw, sh);
    ImGui::PopFont();
    s_wheel = 0;
    Remember();
}

// While it is open the game sees no key and no mouse. Runs right after the devices were read.
static void Filter() {
    if (!g_inputGlobal || (!s_open && !s_draining)) return;
    if (s_draining) {
        bool any = false;
        for (int k = 1; k < kKeys && !any; ++k) any = Down(k);
        if (!any) {
            s_draining = false;
            return;
        }
    }
    DIMOUSESTATE2& mouse = *g_inputGlobal->CurrentMouseState;
    if (s_open) {
        s_moveX += mouse.lX;
        s_moveY += mouse.lY;
        if (mouse.lZ) s_wheel += std::fabs((float)mouse.lZ) < 120 ? (mouse.lZ > 0 ? 1.0f : -1.0f) : mouse.lZ / 120.0f;
        mouse.lX = mouse.lY = mouse.lZ = 0;   // only the held keys matter once it is closed
    }
    memset(mouse.rgbButtons, 0, sizeof(mouse.rgbButtons));
    memset(g_inputGlobal->CurrentKeyState, 0, 256);
}

}} // namespace hfw::editor

void OBSEHooks::HUDFilterInput() { hfw::editor::Filter(); }
bool OBSEHooks::HUDTakesKeys() { return hfw::editor::s_open || hfw::editor::s_draining; }
