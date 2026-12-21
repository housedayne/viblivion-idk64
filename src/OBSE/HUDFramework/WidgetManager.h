#pragma once
// HUD Framework - widget model.
// Pure C++: no OBSE or Direct3D dependencies, so it can be unit-tested anywhere.

#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace hfw {

enum class WidgetType : uint8_t { Bar = 0, Text = 1, Rect = 2 };

// Screen anchor. The same point is used as the widget's own pivot, so a widget
// anchored BottomRight at (-20, -20) has its bottom-right corner 20 units from
// the bottom-right corner of the screen.
enum class Anchor : uint8_t {
    TopLeft = 0, Top = 1, TopRight = 2,
    Left = 3, Center = 4, Right = 5,
    BottomLeft = 6, Bottom = 7, BottomRight = 8,
};

enum class BarDir : uint8_t { LeftToRight = 0, RightToLeft = 1, BottomToTop = 2, TopToBottom = 3 };

struct Color {
    uint8_t r = 255, g = 255, b = 255, a = 255;
};

struct Widget {
    std::string id;
    WidgetType type = WidgetType::Rect;
    uint64_t order = 0;          // creation order, tie-break for equal z

    // Layout, in virtual units (1 unit = 1 pixel at the reference height, default 1080p).
    float x = 0, y = 0, w = 0, h = 0;
    Anchor anchor = Anchor::TopLeft;
    int z = 0;

    // Visibility
    bool visible = true;
    bool hideInMenus = true;
    std::string group;

    // Opacity multiplier with optional linear fade
    float alpha = 1.0f;
    float alphaTarget = 1.0f;
    float alphaSpeed = 0.0f;     // alpha units per second; 0 = no fade in progress

    // Colours: 'color' = bar fill / text / rect fill. 'bgColor' = bar background.
    Color color;
    Color bgColor{0, 0, 0, 160};
    Color borderColor{0, 0, 0, 255};
    float borderThickness = 0.0f;

    // Bar
    float value = 1.0f;          // target fraction 0..1
    float displayValue = 1.0f;   // animated fraction actually drawn
    float current = 0.0f, maximum = 0.0f; // raw numbers, for showNumbers
    float smoothTime = 0.0f;     // seconds; 0 = snap instantly
    BarDir direction = BarDir::LeftToRight;
    bool showNumbers = false;

    // Text
    std::string text;
    float fontSize = 20.0f;
    bool outline = true;
};

class WidgetManager {
public:
    static constexpr size_t kMaxWidgets = 2048;
    static constexpr size_t kMaxIdLength = 128;
    static constexpr size_t kMaxTextLength = 1024;

    static WidgetManager& Get();

    // Creates a widget, or re-initialises geometry/type if the id already exists.
    // Returns: 1 = created, 2 = already existed (updated), 0 = rejected (bad id / limit).
    int Create(const std::string& id, WidgetType type, float x, float y, float w, float h);

    bool Remove(const std::string& id);
    int RemoveByPrefix(const std::string& prefix);   // prefix must be non-empty
    void Clear();                                     // all widgets + group state
    bool Exists(const std::string& id) const;
    size_t Count() const;

    // Runs f(Widget&) under the lock if the widget exists. Returns false if not found.
    template <class F>
    bool Modify(const std::string& id, F&& f) {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_widgets.find(id);
        if (it == m_widgets.end()) return false;
        f(it->second);
        return true;
    }

    void SetGroupVisible(const std::string& group, bool visible);
    bool IsGroupVisible(const std::string& group) const;

    void SetGlobalVisible(bool v);
    bool IsGlobalVisible() const;

    // Advances fades and bar smoothing.
    void Update(float dt);

    // Calls f(const Widget&) for every widget that should be drawn this frame,
    // sorted by z then creation order. Runs under the lock: keep f cheap.
    template <class F>
    void ForEachDrawable(bool inMenuMode, F&& f) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_globalVisible) return;
        m_drawList.clear();
        for (auto& kv : m_widgets) {
            const Widget& w = kv.second;
            if (!IsDrawableLocked(w, inMenuMode)) continue;
            m_drawList.push_back(&w);
        }
        SortDrawList();
        for (const Widget* w : m_drawList) f(*w);
    }

private:
    WidgetManager() = default;
    bool IsDrawableLocked(const Widget& w, bool inMenuMode) const;
    void SortDrawList();

    mutable std::mutex m_mutex;
    std::unordered_map<std::string, Widget> m_widgets;
    std::unordered_map<std::string, bool> m_groupVisible;
    std::vector<const Widget*> m_drawList;
    uint64_t m_nextOrder = 0;
    bool m_globalVisible = true;
};

// Helpers shared by the renderer and tests.
void AnchorFactors(Anchor a, float& fx, float& fy);
float Clamp01(float v);

} // namespace hfw
