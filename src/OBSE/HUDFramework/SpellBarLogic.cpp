#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/SpellBarLogic.h"

#include <cstdio>
#include <cstdlib>
#include <sstream>

namespace hfw { namespace spellbar {

const char* RowName(int row) {
    static const char* names[kRows] = {"Shift", "Ctrl", "Alt"};
    return (row >= 0 && row < kRows) ? names[row] : "?";
}

const char* ColKeyLabel(int col) {
    static const char* labels[kCols] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0"};
    return (col >= 0 && col < kCols) ? labels[col] : "?";
}

int Bars::BoundCount() const {
    int n = 0;
    for (int r = 0; r < kRows; ++r)
        for (int c = 0; c < kCols; ++c)
            if (!slots[r][c].Empty()) ++n;
    return n;
}

bool Bars::RowHasAny(int row) const {
    for (int c = 0; c < kCols; ++c)
        if (!slots[row][c].Empty()) return true;
    return false;
}

// ------------------------------------------------------------------ save format
//   [Shift]
//   1=0001A2B3|Fireball

std::string Serialize(const Bars& bars, const std::string& characterName) {
    std::ostringstream out;
    out << "; HUD Framework spell bars for " << characterName << "\n";
    out << "; Written automatically. Format: key=FormID|Spell name\n";
    for (int r = 0; r < kRows; ++r) {
        out << "\n[" << RowName(r) << "]\n";
        for (int c = 0; c < kCols; ++c) {
            const Slot& s = bars.slots[r][c];
            if (s.Empty()) continue;
            char id[16];
            snprintf(id, sizeof(id), "%08X", s.formID);
            out << ColKeyLabel(c) << "=" << id << "|" << s.name << "\n";
        }
    }
    return out.str();
}

static std::string Trim(const std::string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return std::string();
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

Bars Deserialize(const std::string& text) {
    Bars bars;
    int row = -1;
    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
        std::string t = Trim(line);
        if (t.empty() || t[0] == ';' || t[0] == '#') continue;
        if (t[0] == '[') {
            row = -1;
            size_t close = t.find(']');
            std::string name = close == std::string::npos ? std::string() : Trim(t.substr(1, close - 1));
            for (int r = 0; r < kRows; ++r)
                if (name == RowName(r)) row = r;
            continue;
        }
        if (row < 0) continue;
        size_t eq = t.find('=');
        if (eq == std::string::npos) continue;
        std::string key = Trim(t.substr(0, eq));
        std::string val = Trim(t.substr(eq + 1));
        int col = -1;
        for (int c = 0; c < kCols; ++c)
            if (key == ColKeyLabel(c)) col = c;
        if (col < 0) continue;
        size_t bar = val.find('|');
        std::string idStr = Trim(val.substr(0, bar));
        char* end = nullptr;
        unsigned long id = std::strtoul(idStr.c_str(), &end, 16);
        if (idStr.empty() || (end && *end) || id == 0) continue;
        bars.slots[row][col].formID = static_cast<uint32_t>(id);
        bars.slots[row][col].name = bar == std::string::npos ? std::string() : Trim(val.substr(bar + 1));
    }
    return bars;
}

// ------------------------------------------------------------------ hotkeys

void HotkeyTracker::Reset() {
    m_activeMod = -1;
    m_row = m_col = -1;
    m_fired = false;
    for (bool& d : m_prevDigit) d = false;
}

bool HotkeyTracker::Pressing(int& row, int& col) const {
    if (m_row < 0) return false;
    row = m_row;
    col = m_col;
    return true;
}

float HotkeyTracker::HoldProgress(double now, double holdSeconds) const {
    if (m_row < 0 || m_fired || holdSeconds <= 0) return 0.0f;
    double p = (now - m_start) / holdSeconds;
    return p < 0 ? 0.0f : (p > 1 ? 1.0f : static_cast<float>(p));
}

std::vector<Action> HotkeyTracker::Update(const KeyInput& in, double now, double holdSeconds) {
    std::vector<Action> actions;

    int held = 0, mod = -1;
    for (int r = 0; r < kRows; ++r)
        if (in.modifier[r]) { ++held; mod = r; }
    m_activeMod = (held == 1) ? mod : -1;

    if (m_row >= 0) {
        // A press is in progress: it ends when its digit is released or its modifier
        // stops being the (only) active one.
        bool stillDown = in.digit[m_col] && m_activeMod == m_row;
        if (!stillDown) {
            if (!m_fired) actions.push_back({ActionType::Cast, m_row, m_col});
            m_row = m_col = -1;
            m_fired = false;
        } else if (!m_fired && now - m_start >= holdSeconds) {
            actions.push_back({ActionType::Bind, m_row, m_col});
            m_fired = true;
        }
    }

    if (m_row < 0 && m_activeMod >= 0) {
        for (int c = 0; c < kCols; ++c) {
            if (in.digit[c] && !m_prevDigit[c]) {   // fresh key-down
                m_row = m_activeMod;
                m_col = c;
                m_start = now;
                m_fired = false;
                break;
            }
        }
    }

    for (int c = 0; c < kCols; ++c) m_prevDigit[c] = in.digit[c];
    return actions;
}

}} // namespace hfw::spellbar
