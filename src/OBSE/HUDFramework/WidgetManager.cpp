#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/WidgetManager.h"

#include <algorithm>
#include <cmath>

namespace hfw {

WidgetManager& WidgetManager::Get() {
    static WidgetManager instance;
    return instance;
}

float Clamp01(float v) {
    if (!(v == v)) return 0.0f;   // NaN guard
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

void AnchorFactors(Anchor a, float& fx, float& fy) {
    int i = static_cast<int>(a);
    if (i < 0 || i > 8) i = 0;
    fx = (i % 3) * 0.5f;
    fy = (i / 3) * 0.5f;
}

int WidgetManager::Create(const std::string& id, WidgetType type, float x, float y, float w, float h) {
    if (id.empty() || id.size() > kMaxIdLength) return 0;
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_widgets.find(id);
    if (it != m_widgets.end()) {
        Widget& wd = it->second;
        if (wd.type != type) {
            // Type changed: start fresh but keep creation order.
            uint64_t order = wd.order;
            wd = Widget();
            wd.id = id;
            wd.order = order;
            wd.type = type;
        }
        wd.x = x; wd.y = y; wd.w = w; wd.h = h;
        return 2;
    }
    if (m_widgets.size() >= kMaxWidgets) return 0;
    Widget wd;
    wd.id = id;
    wd.type = type;
    wd.order = m_nextOrder++;
    wd.x = x; wd.y = y; wd.w = w; wd.h = h;
    if (type == WidgetType::Rect) wd.color = Color{0, 0, 0, 128};
    m_widgets.emplace(id, std::move(wd));
    return 1;
}

bool WidgetManager::Remove(const std::string& id) {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_widgets.erase(id) > 0;
}

int WidgetManager::RemoveByPrefix(const std::string& prefix) {
    if (prefix.empty()) return 0;
    std::lock_guard<std::mutex> lock(m_mutex);
    int n = 0;
    for (auto it = m_widgets.begin(); it != m_widgets.end();) {
        if (it->first.compare(0, prefix.size(), prefix) == 0) {
            it = m_widgets.erase(it);
            ++n;
        } else {
            ++it;
        }
    }
    return n;
}

void WidgetManager::Clear() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_widgets.clear();
    m_groupVisible.clear();
    m_drawList.clear();
    m_globalVisible = true;
}

bool WidgetManager::Exists(const std::string& id) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_widgets.count(id) > 0;
}

size_t WidgetManager::Count() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_widgets.size();
}

void WidgetManager::SetGroupVisible(const std::string& group, bool visible) {
    if (group.empty()) return;
    std::lock_guard<std::mutex> lock(m_mutex);
    m_groupVisible[group] = visible;
}

bool WidgetManager::IsGroupVisible(const std::string& group) const {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_groupVisible.find(group);
    return it == m_groupVisible.end() ? true : it->second;
}

void WidgetManager::SetGlobalVisible(bool v) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_globalVisible = v;
}

bool WidgetManager::IsGlobalVisible() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_globalVisible;
}

void WidgetManager::Update(float dt) {
    if (dt <= 0.0f) return;
    if (dt > 0.25f) dt = 0.25f;   // avoid huge jumps after loading screens / alt-tab
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto& kv : m_widgets) {
        Widget& w = kv.second;

        // Linear alpha fade
        if (w.alphaSpeed > 0.0f) {
            float step = w.alphaSpeed * dt;
            if (std::fabs(w.alphaTarget - w.alpha) <= step) {
                w.alpha = w.alphaTarget;
                w.alphaSpeed = 0.0f;
            } else {
                w.alpha += (w.alphaTarget > w.alpha) ? step : -step;
            }
        }

        // Exponential bar smoothing: smoothTime ~= time to cover ~98% of the gap.
        if (w.type == WidgetType::Bar) {
            if (w.smoothTime <= 0.0f) {
                w.displayValue = w.value;
            } else {
                float k = 1.0f - std::exp(-dt * 4.0f / w.smoothTime);
                w.displayValue += (w.value - w.displayValue) * k;
                if (std::fabs(w.value - w.displayValue) < 0.0005f) w.displayValue = w.value;
            }
        }
    }
}

bool WidgetManager::IsDrawableLocked(const Widget& w, bool inMenuMode) const {
    if (!w.visible) return false;
    if (w.alpha <= 0.0f) return false;
    if (inMenuMode && w.hideInMenus) return false;
    if (!w.group.empty()) {
        auto it = m_groupVisible.find(w.group);
        if (it != m_groupVisible.end() && !it->second) return false;
    }
    return true;
}

void WidgetManager::SortDrawList() {
    std::sort(m_drawList.begin(), m_drawList.end(), [](const Widget* a, const Widget* b) {
        if (a->z != b->z) return a->z < b->z;
        return a->order < b->order;
    });
}

} // namespace hfw
