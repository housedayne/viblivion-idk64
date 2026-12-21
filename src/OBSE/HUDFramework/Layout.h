#pragma once
// HUD Framework - INI-driven layouts (HUDFramework_Layout.ini).
// Pure C++ apart from the StatSource implementation, so it is unit-testable.

#include "OBSE/HUDFramework/WidgetManager.h"

#include <string>
#include <vector>

namespace hfw { namespace layout {

// Pseudo actor-value code for the player's level.
static constexpr int kStat_Level = 1000;
static constexpr int kStat_None = -1;

// Supplies live player numbers. Implemented against the game in LayoutRuntime.cpp
// and by a fake in the tests.
struct StatSource {
    virtual ~StatSource() = default;
    // cur = current value (incl. damage), max = base + fortify/drain.
    virtual bool GetStat(int av, float& cur, float& max) = 0;
    virtual bool GetLevel(int& level) = 0;
};

// Name -> actor value code ("Health" -> 8). Case-insensitive. Returns kStat_None if unknown.
int StatFromName(const std::string& name);

struct TextSegment {
    enum Kind { Literal, Current, Max, Percent } kind = Literal;
    std::string literal;
    int stat = kStat_None;
};

struct Item {
    std::string section;            // [Section] name
    std::string id;                 // "Layout.<Section>"
    WidgetType type = WidgetType::Rect;
    Widget proto;                   // all static appearance/layout settings
    int valueStat = kStat_None;     // bars: bound stat
    float fixedMax = 0.0f;          // bars: Max= override (0 = use stat max)
    bool hideWhenFull = false;      // bars: hide while value is at 100%
    std::vector<TextSegment> text;  // text: template
};

// Parses an INI file's contents. Unknown keys / bad values are reported in
// 'warnings' and skipped; parsing never fails hard.
std::vector<Item> Parse(const std::string& contents, std::vector<std::string>& warnings);

// Splits "Level {Level}  HP {Health}/{HealthMax} ({HealthPct}%)" into segments.
std::vector<TextSegment> ParseTemplate(const std::string& tmpl, std::vector<std::string>& warnings);
std::string RenderTemplate(const std::vector<TextSegment>& segs, StatSource& stats);

// Creates/replaces the widgets for 'items' (ids "Layout.*").
void Apply(const std::vector<Item>& items);
// Pushes live values into the widgets. Call once per frame in game mode.
void Update(const std::vector<Item>& items, StatSource& stats);

}} // namespace hfw::layout
