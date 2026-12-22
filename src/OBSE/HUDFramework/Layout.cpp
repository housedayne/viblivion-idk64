#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Layout.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace hfw { namespace layout {

// ------------------------------------------------------------------ helpers

static std::string Trim(const std::string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == std::string::npos) return std::string();
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

// lowercase, no spaces/underscores/dashes: "Hand To Hand" -> "handtohand"
static std::string Key(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == ' ' || c == '_' || c == '-' || c == '\t') continue;
        out += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

static bool ParseFloat(const std::string& s, float& out) {
    std::string t = Trim(s);
    if (t.empty()) return false;
    char* end = nullptr;
    double v = std::strtod(t.c_str(), &end);
    if (end == t.c_str() || Trim(end).size() > 0) return false;
    out = static_cast<float>(v);
    return true;
}

static bool ParseBool(const std::string& s, bool& out) {
    std::string k = Key(s);
    if (k == "1" || k == "true" || k == "yes" || k == "on")  { out = true;  return true; }
    if (k == "0" || k == "false" || k == "no" || k == "off") { out = false; return true; }
    return false;
}

static bool ParseColor(const std::string& s, Color& out) {
    int v[4] = {255, 255, 255, 255};
    int n = 0;
    std::string cur;
    std::string str = s + ",";
    for (char c : str) {
        if (c == ',') {
            if (n >= 4) return false;
            float f;
            if (!ParseFloat(cur, f)) return false;
            v[n++] = (std::max)(0, (std::min)(255, static_cast<int>(f)));
            cur.clear();
        } else {
            cur += c;
        }
    }
    if (n < 3) return false;
    out = Color{static_cast<uint8_t>(v[0]), static_cast<uint8_t>(v[1]),
                static_cast<uint8_t>(v[2]), static_cast<uint8_t>(v[3])};
    return true;
}

static bool ParseAnchor(const std::string& s, Anchor& out) {
    static const char* names[9] = {"topleft", "top", "topright", "left", "center",
                                   "right", "bottomleft", "bottom", "bottomright"};
    std::string k = Key(s);
    if (k == "centre" || k == "middle") k = "center";
    for (int i = 0; i < 9; ++i)
        if (k == names[i]) { out = static_cast<Anchor>(i); return true; }
    float f;
    if (ParseFloat(s, f) && f >= 0 && f <= 8) { out = static_cast<Anchor>(static_cast<int>(f)); return true; }
    return false;
}

static bool ParseDirection(const std::string& s, BarDir& out) {
    static const char* names[4] = {"lefttoright", "righttoleft", "bottomtotop", "toptobottom"};
    std::string k = Key(s);
    for (int i = 0; i < 4; ++i)
        if (k == names[i]) { out = static_cast<BarDir>(i); return true; }
    float f;
    if (ParseFloat(s, f) && f >= 0 && f <= 3) { out = static_cast<BarDir>(static_cast<int>(f)); return true; }
    return false;
}

// ------------------------------------------------------------------ stats

int StatFromName(const std::string& name) {
    static const char* avNames[] = {
        "strength", "intelligence", "willpower", "agility", "speed", "endurance", "personality", "luck",
        "health", "magicka", "fatigue", "encumbrance",
        "armorer", "athletics", "blade", "block", "blunt", "handtohand", "heavyarmor",
        "alchemy", "alteration", "conjuration", "destruction", "illusion", "mysticism", "restoration",
        "acrobatics", "lightarmor", "marksman", "mercantile", "security", "sneak", "speechcraft",
    };
    std::string k = Key(name);
    if (k == "level") return kStat_Level;
    for (int i = 0; i < static_cast<int>(sizeof(avNames) / sizeof(avNames[0])); ++i)
        if (k == avNames[i]) return i;
    return kStat_None;
}

// ------------------------------------------------------------------ templates

std::vector<TextSegment> ParseTemplate(const std::string& tmpl, std::vector<std::string>& warnings) {
    std::vector<TextSegment> segs;
    std::string lit;
    auto flushLit = [&]() {
        if (!lit.empty()) { TextSegment s; s.literal = lit; segs.push_back(s); lit.clear(); }
    };
    for (size_t i = 0; i < tmpl.size(); ++i) {
        char c = tmpl[i];
        if (c == '{') {
            if (i + 1 < tmpl.size() && tmpl[i + 1] == '{') { lit += '{'; ++i; continue; }  // "{{" = literal brace
            size_t close = tmpl.find('}', i + 1);
            if (close == std::string::npos) { lit += tmpl.substr(i); break; }
            std::string name = tmpl.substr(i + 1, close - i - 1);
            std::string k = Key(name);
            TextSegment s;
            s.kind = TextSegment::Current;
            if (k.size() > 3 && k.compare(k.size() - 3, 3, "max") == 0) { s.kind = TextSegment::Max; k.resize(k.size() - 3); }
            else if (k.size() > 3 && k.compare(k.size() - 3, 3, "pct") == 0) { s.kind = TextSegment::Percent; k.resize(k.size() - 3); }
            s.stat = StatFromName(k);
            if (s.stat == kStat_None || (s.stat == kStat_Level && s.kind != TextSegment::Current)) {
                warnings.push_back("unknown placeholder {" + name + "}");
                lit += "{" + name + "}";
            } else {
                flushLit();
                segs.push_back(s);
            }
            i = close;
        } else if (c == '}' && i + 1 < tmpl.size() && tmpl[i + 1] == '}') {
            lit += '}'; ++i;
        } else {
            lit += c;
        }
    }
    flushLit();
    return segs;
}

std::string RenderTemplate(const std::vector<TextSegment>& segs, StatSource& stats) {
    std::string out;
    char buf[32];
    for (const TextSegment& s : segs) {
        if (s.kind == TextSegment::Literal) { out += s.literal; continue; }
        if (s.stat == kStat_Level) {
            int lvl = 0;
            if (stats.GetLevel(lvl)) { snprintf(buf, sizeof(buf), "%d", lvl); out += buf; }
            else out += "?";
            continue;
        }
        float cur = 0, mx = 0;
        if (!stats.GetStat(s.stat, cur, mx)) { out += "?"; continue; }
        float v = cur;
        if (s.kind == TextSegment::Max) v = mx;
        else if (s.kind == TextSegment::Percent) v = mx > 0 ? (cur / mx) * 100.0f : 0.0f;
        snprintf(buf, sizeof(buf), "%.0f", std::floor(v + 0.5f));
        out += buf;
    }
    return out;
}

// ------------------------------------------------------------------ INI parsing

static void ApplyKey(Item& it, const std::string& key, const std::string& val, std::vector<std::string>& warnings) {
    Widget& w = it.proto;
    std::string k = Key(key);
    auto bad = [&]() { warnings.push_back("[" + it.section + "] bad value for " + key + ": '" + val + "'"); };
    float f;
    bool b;

    if (k == "type") {
        std::string t = Key(val);
        if (t == "bar") it.type = WidgetType::Bar;
        else if (t == "text") it.type = WidgetType::Text;
        else if (t == "rect" || t == "panel" || t == "box") it.type = WidgetType::Rect;
        else bad();
    }
    else if (k == "anchor")      { if (!ParseAnchor(val, w.anchor)) bad(); }
    else if (k == "x")           { if (ParseFloat(val, f)) w.x = f; else bad(); }
    else if (k == "y")           { if (ParseFloat(val, f)) w.y = f; else bad(); }
    else if (k == "width" || k == "w")  { if (ParseFloat(val, f)) w.w = f; else bad(); }
    else if (k == "height" || k == "h") { if (ParseFloat(val, f)) w.h = f; else bad(); }
    else if (k == "z" || k == "layer")  { if (ParseFloat(val, f)) w.z = static_cast<int>(f); else bad(); }
    else if (k == "color" || k == "colour")         { if (!ParseColor(val, w.color)) bad(); }
    else if (k == "bgcolor" || k == "backgroundcolor" || k == "bgcolour") { if (!ParseColor(val, w.bgColor)) bad(); }
    else if (k == "bordercolor" || k == "outlinecolor" || k == "bordercolour" || k == "outlinecolour")
                                 { if (!ParseColor(val, w.borderColor)) bad(); }
    else if (k == "border" || k == "borderthickness") { if (ParseFloat(val, f) && f >= 0) w.borderThickness = f; else bad(); }
    else if (k == "alpha" || k == "opacity") {
        if (ParseFloat(val, f)) { w.alpha = w.alphaTarget = Clamp01(f); } else bad();
    }
    else if (k == "group")       { w.group = val; }
    else if (k == "visible")     { if (ParseBool(val, b)) w.visible = b; else bad(); }
    else if (k == "hideinmenus") { if (ParseBool(val, b)) w.hideInMenus = b; else bad(); }
    // bars
    else if (k == "value" || k == "stat") {
        it.valueStat = StatFromName(val);
        if (it.valueStat == kStat_None || it.valueStat == kStat_Level) {
            it.valueStat = kStat_None;
            warnings.push_back("[" + it.section + "] Value must be a stat like Health, Magicka, Fatigue or a skill: '" + val + "'");
        }
    }
    else if (k == "max")         { if (ParseFloat(val, f) && f > 0) it.fixedMax = f; else bad(); }
    else if (k == "direction")   { if (!ParseDirection(val, w.direction)) bad(); }
    else if (k == "smoothing" || k == "smooth") { if (ParseFloat(val, f) && f >= 0) w.smoothTime = f; else bad(); }
    else if (k == "shownumbers" || k == "numbers") { if (ParseBool(val, b)) w.showNumbers = b; else bad(); }
    else if (k == "hidewhenfull") { if (ParseBool(val, b)) it.hideWhenFull = b; else bad(); }
    // text
    else if (k == "text")        { it.text = ParseTemplate(val, warnings); }
    else if (k == "size" || k == "fontsize") { if (ParseFloat(val, f) && f >= 4) w.fontSize = f; else bad(); }
    else if (k == "outline")     { if (ParseBool(val, b)) w.outline = b; else bad(); }
    else warnings.push_back("[" + it.section + "] unknown key '" + key + "'");
}

std::vector<Item> Parse(const std::string& contents, std::vector<std::string>& warnings) {
    std::vector<Item> items;
    Item* cur = nullptr;
    std::vector<std::pair<std::string, std::string>> pending;   // keys of current section

    auto finish = [&]() {
        if (!cur) return;
        // Type first so defaults that depend on it are right, then the rest in file order.
        for (auto& kv : pending) if (Key(kv.first) == "type") ApplyKey(*cur, kv.first, kv.second, warnings);
        if (cur->type == WidgetType::Rect) cur->proto.color = Color{0, 0, 0, 128};
        for (auto& kv : pending) if (Key(kv.first) != "type") ApplyKey(*cur, kv.first, kv.second, warnings);
        cur->proto.type = cur->type;
        pending.clear();
    };

    size_t pos = 0;
    int lineNo = 0;
    while (pos <= contents.size()) {
        size_t nl = contents.find('\n', pos);
        std::string line = contents.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
        pos = (nl == std::string::npos) ? contents.size() + 1 : nl + 1;
        ++lineNo;

        if (lineNo == 1 && line.size() >= 3 && static_cast<unsigned char>(line[0]) == 0xEF)
            line = line.substr(3);   // UTF-8 BOM
        std::string t = Trim(line);
        if (t.empty() || t[0] == ';' || t[0] == '#') continue;

        if (t[0] == '[') {
            size_t close = t.find(']');
            if (close == std::string::npos) { warnings.push_back("line " + std::to_string(lineNo) + ": missing ']'"); continue; }
            finish();
            std::string name = Trim(t.substr(1, close - 1));
            if (name.empty()) { cur = nullptr; continue; }
            items.push_back(Item());
            cur = &items.back();
            cur->section = name;
            cur->id = "Layout." + name;
            continue;
        }

        size_t eq = t.find('=');
        if (eq == std::string::npos) { warnings.push_back("line " + std::to_string(lineNo) + ": expected key=value"); continue; }
        if (!cur) { warnings.push_back("line " + std::to_string(lineNo) + ": key outside of a [section]"); continue; }
        std::string key = Trim(t.substr(0, eq));
        std::string val = t.substr(eq + 1);
        // Inline comments start at ";". Text= keeps everything, so a ";" can appear in text.
        if (Key(key) != "text") {
            size_t sc = val.find(';');
            if (sc != std::string::npos) val = val.substr(0, sc);
        }
        val = Trim(val);
        if (val.size() >= 2 && val.front() == '"' && val.back() == '"') val = val.substr(1, val.size() - 2);
        pending.emplace_back(key, val);
    }
    finish();

    // Drop sections with problems that make them useless.
    std::vector<Item> out;
    for (Item& it : items) {
        if ((it.type == WidgetType::Bar || it.type == WidgetType::Rect) && (it.proto.w <= 0 || it.proto.h <= 0)) {
            warnings.push_back("[" + it.section + "] skipped: Width and Height must be > 0");
            continue;
        }
        if (it.type == WidgetType::Text && it.text.empty()) {
            warnings.push_back("[" + it.section + "] skipped: Text is empty");
            continue;
        }
        out.push_back(std::move(it));
    }
    return out;
}

// ------------------------------------------------------------------ runtime

void Apply(const std::vector<Item>& items) {
    WidgetManager& wm = WidgetManager::Get();
    for (const Item& it : items) {
        const Widget& p = it.proto;
        if (!wm.Create(it.id, it.type, p.x, p.y, p.w, p.h)) continue;
        wm.Modify(it.id, [&](Widget& w) {
            uint64_t order = w.order;
            w = p;
            w.id = it.id;
            w.order = order;
            w.type = it.type;
            w.value = w.displayValue = 1.0f;
        });
    }
}

void Update(const std::vector<Item>& items, StatSource& stats) {
    WidgetManager& wm = WidgetManager::Get();
    for (const Item& it : items) {
        if (it.type == WidgetType::Bar && it.valueStat != kStat_None) {
            float cur = 0, mx = 0;
            if (!stats.GetStat(it.valueStat, cur, mx)) continue;
            if (it.fixedMax > 0) mx = it.fixedMax;
            float frac = mx > 0 ? Clamp01(cur / mx) : 0.0f;
            wm.Modify(it.id, [&](Widget& w) {
                w.current = cur;
                w.maximum = mx;
                w.value = frac;
                if (it.hideWhenFull) w.visible = it.proto.visible && frac < 0.999f;
            });
        } else if (it.type == WidgetType::Text && !it.text.empty()) {
            std::string s = RenderTemplate(it.text, stats);
            wm.Modify(it.id, [&](Widget& w) { if (w.text != s) w.text = s; });
        }
    }
}

}} // namespace hfw::layout
