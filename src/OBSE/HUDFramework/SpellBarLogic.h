#pragma once
// HUD Framework - spell bar model, hotkey state machine and save format.
// No game / Windows / D3D dependencies: unit-tested on any platform.

#include <cstdint>
#include <string>
#include <vector>

namespace hfw { namespace spellbar {

static constexpr int kRows = 3;      // 0 = Shift, 1 = Ctrl, 2 = Alt
static constexpr int kCols = 10;     // keys 1..9, 0

const char* RowName(int row);        // "Shift", "Ctrl", "Alt"
const char* ColKeyLabel(int col);    // "1".."9", "0"

struct Slot {
    uint32_t formID = 0;             // 0 = empty
    std::string name;                // spell name when bound (to survive load-order changes)
    bool Empty() const { return formID == 0; }
};

struct Bars {
    Slot slots[kRows][kCols];
    int BoundCount() const;
    bool RowHasAny(int row) const;
};

std::string Serialize(const Bars& bars, const std::string& characterName);
Bars Deserialize(const std::string& text);   // tolerant: bad lines are ignored

// Raw key state for one frame.
struct KeyInput {
    bool modifier[kRows] = {false, false, false};
    bool digit[kCols] = {false};
};

enum class ActionType { Cast, Bind };
struct Action {
    ActionType type;
    int row, col;
};

// Turns per-frame key state into actions:
//   exactly one modifier held + digit pressed and released quickly -> Cast
//   ... held for 'holdSeconds'                                     -> Bind (fires once, while held)
class HotkeyTracker {
public:
    std::vector<Action> Update(const KeyInput& in, double now, double holdSeconds);
    void Reset();

    int ActiveModifier() const { return m_activeMod; }   // -1 if none / ambiguous
    bool Pressing(int& row, int& col) const;
    float HoldProgress(double now, double holdSeconds) const;   // 0..1, 0 if not pressing

private:
    int m_activeMod = -1;
    int m_row = -1, m_col = -1;
    double m_start = 0.0;
    bool m_fired = false;
    bool m_prevDigit[kCols] = {false};
};

}} // namespace hfw::spellbar
