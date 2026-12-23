// HUD Framework 1.2.2, built in: the HFW* script commands and the framework's place among the OBSE extensions.
// Its own plugin (.dll) hooked Direct3D 9 and read the game's memory; here Overlay.cpp draws with the game's render
// device and Game.cpp asks the game. Commands, opcodes, ini files and saved spell bars are the plugin's.

#include "OBSE/obse_prefix.h"
#include "OBSE/CommandTable.h"
#include "OBSE/GameAPI.h"
#include "OBSE/HUDFramework/LayoutRuntime.h"
#include "OBSE/HUDFramework/Skills.h"
#include "OBSE/HUDFramework/SpellBar.h"
#include "OBSE/HUDFramework/Util.h"
#include "OBSE/HUDFramework/WidgetManager.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/ScriptUtils.h"

using namespace hfw;

static const UInt32 kVersion = 122;          // 1.2.2 (returned by HFWGetVersion)
static const UInt32 kOpcodeBase = 0x2000;    // the plugin's, as compiled scripts hold only opcodes

static const size_t kStrBuf = 0x200;

#define EXTRACT(...) ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, __VA_ARGS__)

static Color MakeColor(UInt32 r, UInt32 g, UInt32 b, UInt32 a) {
    auto c8 = [](UInt32 v) { return static_cast<uint8_t>(v > 255 ? 255 : v); };
    return Color{c8(r), c8(g), c8(b), c8(a)};
}

// ---------------------------------------------------------------------------
// Parameter lists
// ---------------------------------------------------------------------------

static ParamInfo kParams_HFW_Id[1] = {
    {"id", kParamType_String, 0},
};
static ParamInfo kParams_HFW_String[1] = {
    {"string", kParamType_String, 0},
};
static ParamInfo kParams_HFW_Int[1] = {
    {"int", kParamType_Integer, 0},
};
static ParamInfo kParams_HFW_IdXYWH[5] = {
    {"id", kParamType_String, 0},
    {"x", kParamType_Float, 0},
    {"y", kParamType_Float, 0},
    {"width", kParamType_Float, 0},
    {"height", kParamType_Float, 0},
};
static ParamInfo kParams_HFW_IdXYOptSize[4] = {
    {"id", kParamType_String, 0},
    {"x", kParamType_Float, 0},
    {"y", kParamType_Float, 0},
    {"fontSize", kParamType_Float, 1},
};
static ParamInfo kParams_HFW_IdFloat[2] = {
    {"id", kParamType_String, 0},
    {"float", kParamType_Float, 0},
};
static ParamInfo kParams_HFW_IdTwoFloats[3] = {
    {"id", kParamType_String, 0},
    {"float", kParamType_Float, 0},
    {"float", kParamType_Float, 0},
};
static ParamInfo kParams_HFW_IdFloatOptFloat[3] = {
    {"id", kParamType_String, 0},
    {"current", kParamType_Float, 0},
    {"max", kParamType_Float, 1},
};
static ParamInfo kParams_HFW_IdInt[2] = {
    {"id", kParamType_String, 0},
    {"int", kParamType_Integer, 0},
};
static ParamInfo kParams_HFW_IdString[2] = {
    {"id", kParamType_String, 0},
    {"string", kParamType_String, 0},
};
static ParamInfo kParams_HFW_StringInt[2] = {
    {"string", kParamType_String, 0},
    {"int", kParamType_Integer, 0},
};
static ParamInfo kParams_HFW_IdColor[5] = {
    {"id", kParamType_String, 0},
    {"red", kParamType_Integer, 0},
    {"green", kParamType_Integer, 0},
    {"blue", kParamType_Integer, 0},
    {"alpha", kParamType_Integer, 1},
};
static ParamInfo kParams_HFW_IdBorder[6] = {
    {"id", kParamType_String, 0},
    {"thickness", kParamType_Float, 0},
    {"red", kParamType_Integer, 0},
    {"green", kParamType_Integer, 0},
    {"blue", kParamType_Integer, 0},
    {"alpha", kParamType_Integer, 1},
};
static ParamInfo kParams_HFW_IdBarStyle[4] = {
    {"id", kParamType_String, 0},
    {"direction", kParamType_Integer, 0},
    {"smoothSeconds", kParamType_Float, 1},
    {"showNumbers", kParamType_Integer, 1},
};
static ParamInfo kParams_HFW_IdFormat[SIZEOF_FMT_STRING_PARAMS + 1] = {
    {"id", kParamType_String, 0},
    FORMAT_STRING_PARAMS
};

// ---------------------------------------------------------------------------
// Commands
// ---------------------------------------------------------------------------

static bool Cmd_HFWGetVersion_Execute(COMMAND_ARGS) {
    result = kVersion;
    return true;
}

static bool Cmd_HFWCount_Execute(COMMAND_ARGS) {
    result = static_cast<double>(WidgetManager::Get().Count());
    return true;
}

static void CreateCommon(COMMAND_ARGS, WidgetType type) {
    char id[kStrBuf] = {0};
    float x = 0, y = 0, w = 0, h = 0;
    result = 0;
    if (!EXTRACT(id, &x, &y, &w, &h)) return;
    int r = WidgetManager::Get().Create(id, type, x, y, w, h);
    if (r == 1) {
        bool hide = GetConfig().hideInMenusDefault;
        WidgetManager::Get().Modify(id, [hide](Widget& wd) { wd.hideInMenus = hide; });
    }
    result = r;
}

static bool Cmd_HFWCreateBar_Execute(COMMAND_ARGS)  { CreateCommon(PASS_COMMAND_ARGS, WidgetType::Bar);  return true; }
static bool Cmd_HFWCreateRect_Execute(COMMAND_ARGS) { CreateCommon(PASS_COMMAND_ARGS, WidgetType::Rect); return true; }

static bool Cmd_HFWCreateText_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0};
    float x = 0, y = 0, size = 20.0f;
    result = 0;
    if (!EXTRACT(id, &x, &y, &size)) return true;
    int r = WidgetManager::Get().Create(id, WidgetType::Text, x, y, 0, 0);
    if (r != 0) {
        bool hide = GetConfig().hideInMenusDefault;
        bool fresh = (r == 1);
        WidgetManager::Get().Modify(id, [=](Widget& wd) {
            wd.fontSize = size > 1.0f ? size : 20.0f;
            if (fresh) wd.hideInMenus = hide;
        });
    }
    result = r;
    return true;
}

static bool Cmd_HFWRemove_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0};
    result = 0;
    if (EXTRACT(id)) result = WidgetManager::Get().Remove(id) ? 1 : 0;
    return true;
}

static bool Cmd_HFWRemoveByPrefix_Execute(COMMAND_ARGS) {
    char prefix[kStrBuf] = {0};
    result = 0;
    if (EXTRACT(prefix)) result = WidgetManager::Get().RemoveByPrefix(prefix);
    return true;
}

static bool Cmd_HFWExists_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0};
    result = 0;
    if (EXTRACT(id)) result = WidgetManager::Get().Exists(id) ? 1 : 0;
    return true;
}

// Generic "id + values -> modify widget" commands
#define HFW_MODIFY(idbuf, body) \
    (result = WidgetManager::Get().Modify(idbuf, [&](Widget& w) { body; }) ? 1 : 0)

static bool Cmd_HFWSetPos_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float x = 0, y = 0; result = 0;
    if (EXTRACT(id, &x, &y)) HFW_MODIFY(id, w.x = x; w.y = y);
    return true;
}

static bool Cmd_HFWSetSize_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float cx = 0, cy = 0; result = 0;
    if (EXTRACT(id, &cx, &cy)) HFW_MODIFY(id, w.w = cx; w.h = cy);
    return true;
}

static bool Cmd_HFWSetAnchor_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 a = 0; result = 0;
    if (EXTRACT(id, &a)) HFW_MODIFY(id, w.anchor = static_cast<Anchor>(a > 8 ? 0 : a));
    return true;
}

static bool Cmd_HFWSetZ_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 z = 0; result = 0;
    if (EXTRACT(id, &z)) HFW_MODIFY(id, w.z = static_cast<int>(z));
    return true;
}

static bool Cmd_HFWSetVisible_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 v = 1; result = 0;
    if (EXTRACT(id, &v)) HFW_MODIFY(id, w.visible = (v != 0));
    return true;
}

static bool Cmd_HFWSetHideInMenus_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 v = 1; result = 0;
    if (EXTRACT(id, &v)) HFW_MODIFY(id, w.hideInMenus = (v != 0));
    return true;
}

static bool Cmd_HFWSetGroup_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; char group[kStrBuf] = {0}; result = 0;
    if (EXTRACT(id, group)) { std::string g(group); HFW_MODIFY(id, w.group = g); }
    return true;
}

static bool Cmd_HFWSetGroupVisible_Execute(COMMAND_ARGS) {
    char group[kStrBuf] = {0}; UInt32 v = 1; result = 0;
    if (EXTRACT(group, &v) && group[0]) {
        WidgetManager::Get().SetGroupVisible(group, v != 0);
        result = 1;
    }
    return true;
}

static bool Cmd_HFWSetHUDVisible_Execute(COMMAND_ARGS) {
    UInt32 v = 1; result = 0;
    if (EXTRACT(&v)) { WidgetManager::Get().SetGlobalVisible(v != 0); result = 1; }
    return true;
}

static bool Cmd_HFWSetColor_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 r = 255, g = 255, b = 255, a = 255; result = 0;
    if (EXTRACT(id, &r, &g, &b, &a)) { Color c = MakeColor(r, g, b, a); HFW_MODIFY(id, w.color = c); }
    return true;
}

static bool Cmd_HFWSetBgColor_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 r = 0, g = 0, b = 0, a = 255; result = 0;
    if (EXTRACT(id, &r, &g, &b, &a)) { Color c = MakeColor(r, g, b, a); HFW_MODIFY(id, w.bgColor = c); }
    return true;
}

static bool Cmd_HFWSetBorder_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float t = 0; UInt32 r = 0, g = 0, b = 0, a = 255; result = 0;
    if (EXTRACT(id, &t, &r, &g, &b, &a)) {
        Color c = MakeColor(r, g, b, a);
        if (t < 0) t = 0;
        HFW_MODIFY(id, w.borderThickness = t; w.borderColor = c);
    }
    return true;
}

static bool Cmd_HFWSetAlpha_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float a = 1; result = 0;
    if (EXTRACT(id, &a)) { a = Clamp01(a); HFW_MODIFY(id, w.alpha = a; w.alphaTarget = a; w.alphaSpeed = 0); }
    return true;
}

static bool Cmd_HFWFadeTo_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float target = 1, seconds = 0; result = 0;
    if (EXTRACT(id, &target, &seconds)) {
        target = Clamp01(target);
        HFW_MODIFY(id,
            w.alphaTarget = target;
            if (seconds <= 0.0f) { w.alpha = target; w.alphaSpeed = 0; }
            else {
                float gap = target > w.alpha ? target - w.alpha : w.alpha - target;
                w.alphaSpeed = gap > 0 ? gap / seconds : 0;
            });
    }
    return true;
}

static bool Cmd_HFWSetBarValue_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float cur = 0, mx = 0; result = 0;
    if (EXTRACT(id, &cur, &mx)) {
        HFW_MODIFY(id,
            w.current = cur;
            w.maximum = mx;
            w.value = (mx > 0.0f) ? Clamp01(cur / mx) : Clamp01(cur));
    }
    return true;
}

static bool Cmd_HFWSetBarStyle_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 dir = 0; float smooth = -1.0f; UInt32 nums = 0xFFFFFFFF; result = 0;
    if (EXTRACT(id, &dir, &smooth, &nums)) {
        HFW_MODIFY(id,
            w.direction = static_cast<BarDir>(dir > 3 ? 0 : dir);
            if (smooth >= 0.0f) w.smoothTime = smooth;
            if (nums != 0xFFFFFFFF) w.showNumbers = (nums != 0));
    }
    return true;
}

static bool Cmd_HFWSetText_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0};
    char text[kMaxMessageLength] = {0};
    result = 0;
    // Format string is parameter #1 (after the id); the id is extracted as a preceding argument.
    if (ExtractFormatStringArgs(1, text, paramInfo, arg1, opcodeOffset, scriptObj, eventList, SIZEOF_FMT_STRING_PARAMS + 1, id)) {
        std::string utf8 = ToUtf8(text);
        if (utf8.size() > WidgetManager::kMaxTextLength) utf8.resize(WidgetManager::kMaxTextLength);
        HFW_MODIFY(id, w.text = utf8);
    }
    return true;
}

static bool Cmd_HFWSetFontSize_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; float s = 20; result = 0;
    if (EXTRACT(id, &s)) { if (s < 4.0f) s = 4.0f; HFW_MODIFY(id, w.fontSize = s); }
    return true;
}

static bool Cmd_HFWSetOutline_Execute(COMMAND_ARGS) {
    char id[kStrBuf] = {0}; UInt32 v = 1; result = 0;
    if (EXTRACT(id, &v)) HFW_MODIFY(id, w.outline = (v != 0));
    return true;
}

// ---------------------------------------------------------------------------
// Command table. ORDER MATTERS: opcodes count up from kOpcodeBase, and compiled scripts hold them. Only ever append.
// ---------------------------------------------------------------------------

static CommandInfo kAllCommands[] = {
    {"HFWGetVersion", "", 0, "returns the HUD Framework version (122 = 1.2.2)", 0, 0, NULL, Cmd_HFWGetVersion_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWCreateBar", "", 0, "creates or re-initialises a bar widget", 0, 5, kParams_HFW_IdXYWH, Cmd_HFWCreateBar_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWCreateText", "", 0, "creates or re-initialises a text widget", 0, 4, kParams_HFW_IdXYOptSize, Cmd_HFWCreateText_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWCreateRect", "", 0, "creates or re-initialises a rectangle widget", 0, 5, kParams_HFW_IdXYWH, Cmd_HFWCreateRect_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWRemove", "", 0, "removes a widget", 0, 1, kParams_HFW_Id, Cmd_HFWRemove_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWRemoveByPrefix", "", 0, "removes every widget whose id starts with the prefix", 0, 1, kParams_HFW_String, Cmd_HFWRemoveByPrefix_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWExists", "", 0, "returns 1 if the widget exists", 0, 1, kParams_HFW_Id, Cmd_HFWExists_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetPos", "", 0, "sets widget position (virtual units)", 0, 3, kParams_HFW_IdTwoFloats, Cmd_HFWSetPos_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetSize", "", 0, "sets widget size (virtual units)", 0, 3, kParams_HFW_IdTwoFloats, Cmd_HFWSetSize_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetAnchor", "", 0, "sets widget anchor 0-8", 0, 2, kParams_HFW_IdInt, Cmd_HFWSetAnchor_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetZ", "", 0, "sets widget draw order", 0, 2, kParams_HFW_IdInt, Cmd_HFWSetZ_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetVisible", "", 0, "shows or hides a widget", 0, 2, kParams_HFW_IdInt, Cmd_HFWSetVisible_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetHideInMenus", "", 0, "sets whether the widget hides while a menu is open", 0, 2, kParams_HFW_IdInt, Cmd_HFWSetHideInMenus_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetGroup", "", 0, "assigns a widget to a group", 0, 2, kParams_HFW_IdString, Cmd_HFWSetGroup_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetGroupVisible", "", 0, "shows or hides every widget in a group", 0, 2, kParams_HFW_StringInt, Cmd_HFWSetGroupVisible_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetHUDVisible", "", 0, "shows or hides the whole framework overlay", 0, 1, kParams_HFW_Int, Cmd_HFWSetHUDVisible_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetColor", "", 0, "sets main colour (bar fill, text, rect fill)", 0, 5, kParams_HFW_IdColor, Cmd_HFWSetColor_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetBgColor", "", 0, "sets bar background colour", 0, 5, kParams_HFW_IdColor, Cmd_HFWSetBgColor_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetBorder", "", 0, "sets border thickness and colour (text: outline colour)", 0, 6, kParams_HFW_IdBorder, Cmd_HFWSetBorder_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetAlpha", "", 0, "sets widget opacity 0-1", 0, 2, kParams_HFW_IdFloat, Cmd_HFWSetAlpha_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWFadeTo", "", 0, "fades widget opacity to a target over N seconds", 0, 3, kParams_HFW_IdTwoFloats, Cmd_HFWFadeTo_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetBarValue", "", 0, "sets bar value: current [max]", 0, 3, kParams_HFW_IdFloatOptFloat, Cmd_HFWSetBarValue_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetBarStyle", "", 0, "sets bar direction [smoothing seconds] [show numbers]", 0, 4, kParams_HFW_IdBarStyle, Cmd_HFWSetBarStyle_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetText", "", 0, "sets text widget content (format string)", 0, SIZEOF_FMT_STRING_PARAMS + 1, kParams_HFW_IdFormat, Cmd_HFWSetText_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetFontSize", "", 0, "sets text size (virtual units)", 0, 2, kParams_HFW_IdFloat, Cmd_HFWSetFontSize_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWSetOutline", "", 0, "enables or disables text outline", 0, 2, kParams_HFW_IdInt, Cmd_HFWSetOutline_Execute, Cmd_Default_Parse, NULL, 0},
    {"HFWCount", "", 0, "returns the number of widgets", 0, 0, NULL, Cmd_HFWCount_Execute, Cmd_Default_Parse, NULL, 0},
};

// ---------------------------------------------------------------------------
// Widgets live only for the current play session.
// ---------------------------------------------------------------------------

void hfw::OnGameReset() {
    WidgetManager::Get().Clear();
    layoutrt::MarkDirty();
    spellbar::OnGameReset();
    skills::OnGameReset();
}

static void MessageHandler(OBSEMessagingInterface::Message* msg) {
    if (msg->type == OBSEMessagingInterface::kMessage_PreLoadGame) OnGameReset();
}

static bool HUDFramework_Query(const OBSEInterface* obse, PluginInfo* info) {
    info->infoVersion = PluginInfo::kInfoVersion;
    info->name = "HUDFramework";
    info->version = kVersion;
    return true;
}

static bool HUDFramework_Load(const OBSEInterface* obse) {
    obse->SetOpcodeBase(kOpcodeBase);
    for (CommandInfo& cmd : kAllCommands) obse->RegisterCommand(&cmd);
    if (auto* msg = static_cast<OBSEMessagingInterface*>(obse->QueryInterface(kInterface_Messaging)))
        msg->RegisterListener(obse->GetPluginHandle(), "OBSE", MessageHandler);
    return true;
}

OBSE_REGISTER_EXTENSION(HUDFramework_Query, HUDFramework_Load);
