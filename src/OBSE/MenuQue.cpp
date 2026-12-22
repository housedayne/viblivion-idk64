#include "OBSE/obse_prefix.h"
// The commands of the MenuQue plugin by kyoma, written anew from its documentation (menuque_command_doc.html, v16).
// The plugin has no public source; opcodes are the ones it registers, as compiled scripts hold only those.
#include "OBSE/Hooks_MenuQue.h"
#include "OBSE/Access.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/CommandTable_Decls.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameActorValues.h"
#include "OBSE/GameMenus.h"
#include "OBSE/GameObjects.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/Script.h"
#include "OBSE/StringVar.h"
#include "OBSE/Utilities.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
#include "TESShared/ActorValue.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESWorldSpace.h"

// ---- Paths: "child\name#2\trait"; #n counts from 1, or from the end when negative, among the tiles of that name.
// The count follows the game's own list, which has the tile made last at its head.

enum
{
	kRoot_Strings = 1,	// Data\Menus\strings.xml and Data\Menus\Strings
	kRoot_Active = 2,	// the tile under the cursor
};

static std::vector<std::string> SplitPath(const std::string& path)
{
	std::vector<std::string> parts;
	std::string part;
	for (char c : path)
	{
		if (c == '\\' || c == '/')
		{
			if (!part.empty())
				parts.push_back(part);
			part.clear();
		}
		else
			part += c;
	}
	if (!part.empty())
		parts.push_back(part);
	return parts;
}

static Tile* NthChild(Tile* parent, const std::string& name, SInt32 nth)
{
	std::vector<Tile*> found;
	for (NiTListItem<Tile*>* node = parent->xChildren.m_pkHead; node; node = node->m_pkNext)
	{
		Tile* child = node->m_element;
		if (child && (name.empty() || (child->GetName() && !_stricmp(child->GetName(), name.c_str()))))
			found.push_back(child);
	}
	SInt32 count = (SInt32)found.size();
	SInt32 index = nth < 0 ? count + nth : nth - 1;
	return nth && index >= 0 && index < count ? found[index] : NULL;
}

// legacyIndex (from 0) picks the child for "#name" and "##", the notation of the mqXXXMenuChild commands
static Tile* StepTo(Tile* parent, const std::string& part, SInt32 legacyIndex, bool reverse)
{
	size_t hash = part.find('#');
	if (hash == std::string::npos)
		return Tile_GetChildByName(parent, part.c_str());

	const char* number = part.c_str() + hash + 1;
	char* end = NULL;
	SInt32 nth = (SInt32)strtol(number, &end, 10);
	if (end != number && !*end)
		return NthChild(parent, part.substr(0, hash), nth);

	std::string name = part.substr(0, hash) + number;
	if (name == "#")
		name.clear();
	return NthChild(parent, name, reverse ? -(legacyIndex + 1) : legacyIndex + 1);
}

static Tile* GetRoot(UInt32 menuType)
{
	InterfaceManager* intfc = InterfaceManager::Instance(false, true);
	if (!intfc)
		return NULL;
	if (menuType == kRoot_Strings)
		return intfc->GetStringRoot();
	if (menuType == kRoot_Active)
		return GetActiveTile();
	Menu* menu = GetMenuByType(menuType);
	return menu ? menu->GetMenuTile() : NULL;
}

static Tile* FindTile(const std::vector<std::string>& parts, size_t count, UInt32 menuType, SInt32 legacyIndex = 0, bool reverse = false)
{
	Tile* tile = GetRoot(menuType);
	for (size_t i = 0; tile && i < count; i++)
		tile = StepTo(tile, parts[i], legacyIndex, reverse);
	return tile;
}

static Tile* FindTile(const std::string& path, UInt32 menuType, SInt32 legacyIndex = 0, bool reverse = false)
{
	std::vector<std::string> parts = SplitPath(path);
	return FindTile(parts, parts.size(), menuType, legacyIndex, reverse);
}

struct Trait
{
	Tile* tile;
	SInt32 id;
	Tile::Value* value;
};

static bool FindTrait(const std::string& path, UInt32 menuType, bool create, Trait& out, SInt32 legacyIndex = 0)
{
	std::vector<std::string> parts = SplitPath(path);
	if (parts.empty())
		return false;
	out.tile = FindTile(parts, parts.size() - 1, menuType, legacyIndex);
	if (!out.tile)
		return false;
	const std::string& name = parts.back();
	out.id = Tile::TextToTrait(name.c_str());
	if (!out.id && create && name[0] == '_')
		out.id = Tile::AddNewTrait(name.c_str(), -1);
	if (!out.id)
		return false;
	out.value = Tile_GetValueByType(out.tile, out.id);
	if (!out.value && create)
		out.value = out.tile->GetOrCreateValue(out.id);
	return out.value != NULL;
}

static bool SetFloatAt(const std::string& path, UInt32 menuType, float newValue, bool create, SInt32 legacyIndex = 0)
{
	Trait trait;
	if (!FindTrait(path, menuType, create, trait, legacyIndex))
		return false;
	TileValue_SetIsNum(trait.value, true);
	Tile_UpdateFloat(trait.tile, trait.id, newValue);
	return true;
}

static bool SetStringAt(const std::string& path, UInt32 menuType, const char* newValue, bool create, SInt32 legacyIndex = 0)
{
	Trait trait;
	if (!FindTrait(path, menuType, create, trait, legacyIndex))
		return false;
	TileValue_SetIsNum(trait.value, false);
	Tile_UpdateString(trait.tile, trait.id, newValue);
	Tile_SetStringValue(trait.tile, trait.id, newValue);
	trait.tile->PostParse(trait.id, 0, newValue);
	return true;
}

static float GetFloatAt(const std::string& path, UInt32 menuType, SInt32 legacyIndex = 0)
{
	Trait trait;
	return FindTrait(path, menuType, false, trait, legacyIndex) && TileValue_IsNum(trait.value) ? trait.value->fValue : 0.0f;
}

static const char* GetStringAt(const std::string& path, UInt32 menuType, SInt32 legacyIndex = 0)
{
	Trait trait;
	// not IsString: a text copied from another tile is marked as a number
	if (!FindTrait(path, menuType, false, trait, legacyIndex) || !trait.value->xString.m_data)
		return "";
	return trait.value->xString.m_data;
}

// ---- Arguments

#define EXTRACT_FORMAT(buf, numParams, ...) \
	ExtractFormatStringArgs(0, buf, paramInfo, arg1, opcodeOffset, scriptObj, eventList, numParams, ##__VA_ARGS__)

static ParamInfo kParams_Tile[SIZEOF_FMT_STRING_PARAMS + 4] =
{
	FORMAT_STRING_PARAMS,
	{	"menuType",	kParamType_Integer,	0	},
	{	"value",	kParamType_Float,	1	},
	{	"value",	kParamType_Float,	1	},
	{	"value",	kParamType_Float,	1	},
};

static ParamInfo kParams_FormatInts[SIZEOF_FMT_STRING_PARAMS + 3] =
{
	FORMAT_STRING_PARAMS,
	{	"integer",	kParamType_Integer,	1	},
	{	"integer",	kParamType_Integer,	1	},
	{	"integer",	kParamType_Integer,	1	},
};

static ParamInfo kParams_Ints[3] =
{
	{	"integer",	kParamType_Integer,	1	},
	{	"integer",	kParamType_Integer,	1	},
	{	"integer",	kParamType_Integer,	1	},
};

static const UInt32 kFmt = SIZEOF_FMT_STRING_PARAMS;

// "path|value"; the value may be empty, which clears a text
static bool SplitAtSeparator(const char* text, Script* script, std::string& first, std::string& rest)
{
	const char* bar = strchr(text, GetSeparatorChar(script));
	if (!bar)
		bar = strchr(text, '|');
	if (!bar)
	{
		first = text;
		rest.clear();
		return false;
	}
	first.assign(text, bar - text);
	rest = bar + 1;
	return true;
}

// ---- tile_XXX

static bool Cmd_tile_GetFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	result = 0;
	if (EXTRACT_FORMAT(path, kFmt + 1, &menuType))
		result = GetFloatAt(path, menuType);
	if (IsConsoleMode())
		Console_Print("tile_GetFloat >> %.4f", result);
	return true;
}

static bool Cmd_tile_GetString_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	std::string text;
	if (EXTRACT_FORMAT(path, kFmt + 1, &menuType))
		text = GetStringAt(path, menuType);
	AssignToStringVar(PASS_COMMAND_ARGS, text.c_str());
	return true;
}

static bool Cmd_tile_HasTrait_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	Trait trait;
	result = EXTRACT_FORMAT(path, kFmt + 1, &menuType) && FindTrait(path, menuType, false, trait) ? 1 : 0;
	return true;
}

static bool Cmd_tile_SetFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float newValue = 0;
	float create = 0;
	result = EXTRACT_FORMAT(path, kFmt + 3, &menuType, &newValue, &create) && SetFloatAt(path, menuType, newValue, create != 0) ? 1 : 0;
	return true;
}

static bool SetString_Execute(COMMAND_ARGS, UInt32 fixedRoot, bool alwaysCreate)
{
	char buf[kMaxMessageLength] = { 0 };
	UInt32 menuType = fixedRoot;
	UInt32 create = 0;
	std::string path, text;
	result = 0;
	bool extracted = fixedRoot ? EXTRACT_FORMAT(buf, kFmt) : EXTRACT_FORMAT(buf, kFmt + 2, &menuType, &create);
	if (extracted && SplitAtSeparator(buf, scriptObj, path, text))
		result = SetStringAt(path, menuType, text.c_str(), create || alwaysCreate) ? 1 : 0;
	return true;
}

static bool Cmd_tile_SetString_Execute(COMMAND_ARGS)
{
	return SetString_Execute(PASS_COMMAND_ARGS, 0, false);
}

static bool Cmd_tile_FadeFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float start = 0, end = 0, seconds = 0;
	Trait trait;
	result = 0;
	if (EXTRACT_FORMAT(path, kFmt + 4, &menuType, &start, &end, &seconds) && FindTrait(path, menuType, true, trait))
	{
		if (seconds > 0)
			trait.tile->AddFadeControl(trait.id, start, end, seconds);
		else
			trait.tile->Set(trait.id, end);
		result = 1;
	}
	return true;
}

static bool Cmd_tile_GetInfo_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	SInt32 which = 0;
	result = 0;
	Tile* tile = EXTRACT_FORMAT(path, kFmt + 2, &menuType, &which) ? FindTile(path, menuType) : NULL;
	if (!tile)
		return true;
	if (which == 0)
	{
		result = tile->xChildren.GetSize();
		return true;
	}
	Tile* parent = tile->GetParent();
	if (!parent || which < -2 || which > 2)
		return true;
	SInt32 index = 0, count = 0;
	for (NiTListItem<Tile*>* node = parent->xChildren.m_pkHead; node; node = node->m_pkNext)
	{
		Tile* child = node->m_element;
		if (!child || (abs(which) == 2 && _stricmp(child->GetName() ? child->GetName() : "", tile->GetName() ? tile->GetName() : "")))
			continue;
		count++;
		if (child == tile)
			index = count;
	}
	result = which > 0 ? index : count - index + 1;
	return true;
}

static bool Cmd_tile_GetName_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	UInt32 fullName = 0;
	std::string name;
	Tile* tile = EXTRACT_FORMAT(path, kFmt + 2, &menuType, &fullName) ? FindTile(path, menuType) : NULL;
	if (tile && fullName)
		name = Tile_GetQualifiedName(tile);
	else if (tile && tile->GetName())
		name = tile->GetName();
	AssignToStringVar(PASS_COMMAND_ARGS, name.c_str());
	return true;
}

// ---- The older forms of the same commands

static bool Cmd_MenuChildFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float index = 0;
	result = 0;
	if (EXTRACT_FORMAT(path, kFmt + 2, &menuType, &index))
		result = GetFloatAt(path, menuType, (SInt32)index);
	return true;
}

static bool Cmd_MenuChildString_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float index = 0;
	std::string text;
	if (EXTRACT_FORMAT(path, kFmt + 2, &menuType, &index))
		text = GetStringAt(path, menuType, (SInt32)index);
	AssignToStringVar(PASS_COMMAND_ARGS, text.c_str());
	return true;
}

static bool Cmd_SetMenuChildFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float index = 0, newValue = 0;
	result = 0;
	if (EXTRACT_FORMAT(path, kFmt + 3, &menuType, &index, &newValue))
		result = SetFloatAt(path, menuType, newValue, false, (SInt32)index) ? 1 : 0;
	return true;
}

static bool Cmd_SetMenuChildString_Execute(COMMAND_ARGS)
{
	char buf[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float index = 0;
	std::string path, text;
	result = 0;
	if (EXTRACT_FORMAT(buf, kFmt + 2, &menuType, &index) && SplitAtSeparator(buf, scriptObj, path, text))
		result = SetStringAt(path, menuType, text.c_str(), false, (SInt32)index) ? 1 : 0;
	return true;
}

static bool Cmd_MenuChildHasTrait_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float index = 0;
	Trait trait;
	result = EXTRACT_FORMAT(path, kFmt + 2, &menuType, &index) && FindTrait(path, menuType, false, trait, (SInt32)index) ? 1 : 0;
	return true;
}

static bool Cmd_MenuChildName_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float index = 0;
	std::string name;
	Tile* tile = EXTRACT_FORMAT(path, kFmt + 2, &menuType, &index) ? FindTile(path, menuType, (SInt32)index) : NULL;
	if (tile && tile->GetName())
		name = tile->GetName();
	AssignToStringVar(PASS_COMMAND_ARGS, name.c_str());
	return true;
}

// "parent\##" counts every child, "parent\#name" the ones of that name
static bool Cmd_MenuChildCount_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	result = 0;
	if (!EXTRACT_FORMAT(path, kFmt + 1, &menuType))
		return true;
	std::vector<std::string> parts = SplitPath(path);
	std::string name;
	size_t depth = parts.size();
	if (depth && parts.back()[0] == '#')
	{
		name = parts.back().substr(1);
		if (name == "#")
			name.clear();
		depth--;
	}
	Tile* tile = FindTile(parts, depth, menuType);
	if (tile)
		for (NiTListItem<Tile*>* node = tile->xChildren.m_pkHead; node; node = node->m_pkNext)
			if (node->m_element && (name.empty() || !_stricmp(node->m_element->GetName() ? node->m_element->GetName() : "", name.c_str())))
				result += 1;
	return true;
}

static bool Cmd_CreateMenuFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float newValue = 0;
	result = EXTRACT_FORMAT(path, kFmt + 2, &menuType, &newValue) && SetFloatAt(path, menuType, newValue, true) ? 1 : 0;
	return true;
}

static bool Cmd_CreateMenuString_Execute(COMMAND_ARGS)
{
	return SetString_Execute(PASS_COMMAND_ARGS, 0, true);
}

// the active tile, when it is in that menu
static UInt32 ActiveRootIn(UInt32 menuType)
{
	Tile* tile = GetActiveTile();
	Menu* menu = tile ? tile->GetMenu() : NULL;
	return menu && (!menuType || (UInt32)menu->GetClass() == menuType) ? kRoot_Active : 0;
}

static bool Cmd_MenuActiveFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	result = 0;
	if (EXTRACT_FORMAT(path, kFmt + 1, &menuType))
		result = GetFloatAt(path, ActiveRootIn(menuType));
	return true;
}

static bool Cmd_MenuActiveString_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	std::string text;
	if (EXTRACT_FORMAT(path, kFmt + 1, &menuType))
		text = GetStringAt(path, ActiveRootIn(menuType));
	AssignToStringVar(PASS_COMMAND_ARGS, text.c_str());
	return true;
}

static bool Cmd_SetMenuActiveFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	float newValue = 0;
	result = EXTRACT_FORMAT(path, kFmt + 2, &menuType, &newValue) && SetFloatAt(path, ActiveRootIn(menuType), newValue, false) ? 1 : 0;
	return true;
}

static bool Cmd_SetMenuActiveString_Execute(COMMAND_ARGS)
{
	char buf[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	std::string path, text;
	result = 0;
	if (EXTRACT_FORMAT(buf, kFmt + 1, &menuType) && SplitAtSeparator(buf, scriptObj, path, text))
		result = SetStringAt(path, ActiveRootIn(menuType), text.c_str(), false) ? 1 : 0;
	return true;
}

// counted from 0 among the tiles of the same name, as the MenuChild commands take it
static bool Cmd_MenuActiveChildIndex_Execute(COMMAND_ARGS)
{
	result = -1;
	Tile* tile = GetActiveTile();
	Tile* parent = tile ? tile->GetParent() : NULL;
	if (!parent)
		return true;
	SInt32 index = 0;
	for (NiTListItem<Tile*>* node = parent->xChildren.m_pkHead; node; node = node->m_pkNext)
	{
		if (node->m_element == tile)
		{
			result = index;
			break;
		}
		if (node->m_element && !_stricmp(node->m_element->GetName() ? node->m_element->GetName() : "", tile->GetName() ? tile->GetName() : ""))
			index++;
	}
	return true;
}

static bool Cmd_MenuGlobalString_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	std::string text;
	if (EXTRACT_FORMAT(path, kFmt))
		text = GetStringAt(path, kRoot_Strings);
	AssignToStringVar(PASS_COMMAND_ARGS, text.c_str());
	return true;
}

static bool Cmd_SetMenuGlobalString_Execute(COMMAND_ARGS)
{
	return SetString_Execute(PASS_COMMAND_ARGS, kRoot_Strings, false);
}

static bool Cmd_MenuGlobalFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	result = 0;
	if (EXTRACT_FORMAT(path, kFmt))
		result = GetFloatAt(path, kRoot_Strings);
	return true;
}

static ParamInfo kParams_GlobalFloat[SIZEOF_FMT_STRING_PARAMS + 1] =
{
	FORMAT_STRING_PARAMS,
	{	"value",	kParamType_Float,	0	},
};

static bool Cmd_SetMenuGlobalFloat_Execute(COMMAND_ARGS)
{
	char path[kMaxMessageLength] = { 0 };
	float newValue = 0;
	result = EXTRACT_FORMAT(path, kFmt + 1, &newValue) && SetFloatAt(path, kRoot_Strings, newValue, false) ? 1 : 0;
	return true;
}

// ---- Adding to menus

static bool ReadGameText(const std::string& path, std::string& out)
{
	BSFile* file = FileFinder::GetBSFile(path.c_str(), NiFile::READ_ONLY, 0x2800, ARCHIVE_TYPE_ALL);   // 0x80 was fonts only
	bool read = file && (bool)*file;
	if (read)
	{
		out.resize(file->GetSize());
		if (!out.empty())
			file->ReadBytes(&out[0], (UInt32)out.size());
	}
	delete file;
	return read;
}

static bool Cmd_InsertXML_Execute(COMMAND_ARGS)
{
	char buf[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	SInt32 which = 0;
	UInt32 reverse = 0;
	result = 0;
	if (!EXTRACT_FORMAT(buf, kFmt + 3, &menuType, &which, &reverse))
		return true;
	std::string source, component, xml;
	SplitAtSeparator(buf, scriptObj, source, component);
	Tile* target = FindTile(component, menuType, which, reverse != 0);
	if (!target)
		return true;
	if (source.find('<') != std::string::npos)
		xml = source;
	else if (!ReadGameText("Data\\Menus\\Prefabs\\" + source, xml))
	{
		_MESSAGE("InsertXML: no file Data\\Menus\\Prefabs\\%s", source.c_str());
		return true;
	}
	result = target->InsertXMLText(source.c_str(), xml.c_str()) ? 1 : 0;
	return true;
}

// Menu::RenderTemplate takes the last template when there is none of that name.
static bool HasTemplate(Menu* menu, const char* name)
{
	struct Access : Menu
	{
		static BSSimpleList<Tile::TileTemplate*> Menu::* Templates() { return &Access::xTemplates; }
	};
	for (BSSimpleList<Tile::TileTemplate*>* node = &(menu->*Access::Templates()); node; node = node->m_pkNext)
		if (node->m_item && node->m_item->xName.m_data && !_stricmp(node->m_item->xName.m_data, name))
			return true;
	return false;
}

// The documentation puts the template first, the wiki and some mods the component: whichever names a template is it.
static bool Cmd_InsertXMLTemplate_Execute(COMMAND_ARGS)
{
	char buf[kMaxMessageLength] = { 0 };
	UInt32 menuType = 0;
	SInt32 which = 0;
	UInt32 reverse = 0;
	result = 0;
	if (!EXTRACT_FORMAT(buf, kFmt + 3, &menuType, &which, &reverse))
		return true;
	std::string first, rest, second, name;
	SplitAtSeparator(buf, scriptObj, first, rest);
	SplitAtSeparator(rest.c_str(), scriptObj, second, name);

	Tile* root = GetRoot(menuType);
	Menu* menu = root ? root->GetMenu() : NULL;
	if (!menu)
		return true;
	if (!HasTemplate(menu, first.c_str()))
		first.swap(second);
	Tile* parent = HasTemplate(menu, first.c_str()) ? FindTile(second, menuType, which, reverse != 0) : NULL;
	Tile* created = parent ? menu->RenderTemplate(parent, first.c_str(), NULL) : NULL;
	if (created)
	{
		if (!name.empty())
			created->SetName(name.c_str());
		created->UpdateChildren(false);
		result = 1;
	}
	return true;
}

// ---- Text boxes

static EditableTextField* s_editing;	// the box being typed in
static std::string s_editedText;		// what the last one held

struct CustomTextEdit
{
	Tile* tile;
	EditableTextField field;
	bool closing;
};
static CustomTextEdit* s_custom;

static void RunHandlers(const char* event, SInt32 menuType, SInt32 id, UInt8 numArgs, void* arg0, void* arg1, void* arg2);

static UInt32 TextFieldMenu()
{
	InterfaceManager* intfc = InterfaceManager::Instance(false, true);
	return s_custom && s_custom->tile && s_custom->tile->GetMenu() ? s_custom->tile->GetMenu()->GetClass() : intfc->GetEnterStackTop();
}

void OBSEHooks::TextFieldEditing(EditableTextField* apField, bool abEditing)
{
	UInt32 menu = TextFieldMenu();
	bool custom = s_custom && apField == &s_custom->field;
	std::string path = custom && s_custom->tile ? Tile_GetQualifiedName(s_custom->tile) : "";
	const char* text = apField->GetEnteredText();
	std::string content = text ? text : "";
	if (abEditing)
		s_editing = apField;
	else if (s_editing == apField)
	{
		s_editing = NULL;
		s_editedText = content;
	}
	RunHandlers(abEditing ? "OnTextEdit" : "OnTextEditDone", menu, -1, 3, (void*)(uintptr_t)menu, (void*)content.c_str(), (void*)path.c_str());
}

void OBSEHooks::TextFieldFreed(EditableTextField* apField)
{
	if (s_editing == apField)
	{
		const char* text = apField->GetEnteredText();
		s_editedText = text ? text : "";
		s_editing = NULL;
	}
}

static void ShowCustomText()
{
	s_custom->field.BlinkCursor();
	s_custom->tile->Set(Tile::eString, s_custom->field.GetDisplayText());
}

// closing keeps the box alive while its OnTextEditDone handlers run, as they may close the menu it is in
static void EndCustomTextEdit()
{
	CustomTextEdit* edit = s_custom;
	if (!edit || (edit->closing && edit->field.EditingText()))
		return;
	edit->closing = true;
	if (edit->field.EditingText())
		edit->field.SetEditing(false);
	if (edit->tile)
	{
		const char* text = edit->field.GetEnteredText();
		if (!text || !*text)
			text = edit->tile->GetString(Tile::eUser1);
		edit->tile->Set(Tile::eString, text && *text ? text : " ");
	}
	s_custom = NULL;
	delete edit;
}

static void BeginCustomTextEdit(Tile* tile)
{
	const char* text = tile->GetString(Tile::eUser0);
	if (!text || !*text)
		text = tile->GetString(Tile::eString);
	std::string initial = text && strcmp(text, " ") ? text : "";
	s_custom = new CustomTextEdit;
	s_custom->tile = tile;
	s_custom->closing = false;
	s_custom->field.SetFont((SInt32)tile->GetFloat(Tile::eFont));
	float width = tile->GetFloat(Tile::eWrapWidth);
	if (width <= 0 && tile->GetParent())
		width = tile->GetParent()->GetFloat(Tile::eWidth);
	if (width > 0)
		s_custom->field.SetMaxSize((SInt32)width);
	s_custom->field.SetText(initial.c_str());
	s_custom->field.SetEditing(true);
	if (s_custom && s_custom->tile)
		ShowCustomText();
}

bool OBSEHooks::TextEditKey(SInt32 aiKey)
{
	if (!s_custom || !s_custom->tile)
		return false;
	s_custom->closing = aiKey == (SInt32)0x80000008;	// Enter
	s_custom->field.HandleKey(aiKey);
	if (s_custom->field.EditingText())
		ShowCustomText();
	else
		EndCustomTextEdit();
	return true;
}

static bool Cmd_IsTextEditInUse_Execute(COMMAND_ARGS)
{
	UInt32 menuType = 0;
	result = 0;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &menuType) && s_editing)
		result = !menuType || TextFieldMenu() == menuType ? 1 : 0;
	return true;
}

static bool Cmd_GetTextEditBox_Execute(COMMAND_ARGS)
{
	std::string path;
	if (s_custom && s_custom->tile)
		path = Tile_GetQualifiedName(s_custom->tile);
	AssignToStringVar(PASS_COMMAND_ARGS, path.c_str());
	return true;
}

static bool Cmd_GetTextEditString_Execute(COMMAND_ARGS)
{
	std::string text = s_editedText;
	if (s_editing)
		text = s_editing->GetEnteredText() ? s_editing->GetEnteredText() : "";
	AssignToStringVar(PASS_COMMAND_ARGS, text.c_str());
	return true;
}

static bool Cmd_SetTextEditString_Execute(COMMAND_ARGS)
{
	char text[kMaxMessageLength] = { 0 };
	SInt32 cursor = -1;
	result = 0;
	if (EXTRACT_FORMAT(text, kFmt + 1, &cursor) && s_editing)
	{
		s_editing->SetText(text);
		s_editing->HandleKey(cursor < 0 ? 0x80000006 : 0x80000005);	// end, start
		for (SInt32 i = 0; i < cursor && i < (SInt32)strlen(text); i++)
			s_editing->HandleKey(0x80000002);	// right
		result = 1;
	}
	return true;
}

static bool Cmd_ShowTextEditMenu_Execute(COMMAND_ARGS)
{
	char prompt[kMaxMessageLength] = { 0 };
	if (EXTRACT_FORMAT(prompt, kFmt))
		TextEditMenu::Create(prompt, "");
	return true;
}

// ---- Tiles that move by themselves

static std::vector<std::pair<Tile*, SInt32> > s_systems;
static Tile* s_dragged;
static float s_dragX, s_dragY;
static bool s_wasHeld;

void OBSEHooks::TileSystemAttach(Tile* apTile, SInt32 aiSystem)
{
	for (auto& system : s_systems)
		if (system.first == apTile)
		{
			system.second = aiSystem;
			return;
		}
	s_systems.push_back(std::make_pair(apTile, aiSystem));
}

void OBSEHooks::TileReleased(Tile* apTile)
{
	for (size_t i = 0; i < s_systems.size(); i++)
		if (s_systems[i].first == apTile)
		{
			s_systems.erase(s_systems.begin() + i);
			break;
		}
	if (s_dragged == apTile)
		s_dragged = NULL;
	if (s_custom && s_custom->tile == apTile)
	{
		s_custom->tile = NULL;
		if (!s_custom->closing)
		{
			OBSEHooks::TextFieldFreed(&s_custom->field);
			delete s_custom;
			s_custom = NULL;
		}
	}
}

static SInt32 GetTileSystem(Tile* tile)
{
	for (auto& system : s_systems)
		if (system.first == tile)
			return system.second;
	return 0;
}

// The trait is set and cleared again, as the game does for its scroll bars: the menu file adds each step up.
static void Pulse(Tile* tile, SInt32 trait, float steps)
{
	tile->Set(trait, steps);
	tile->Set(trait, 0.0f);
}

static float DragSteps(float& from, float to, float step)
{
	SInt32 steps = (SInt32)((to - from) / step);
	from += steps * step;
	return (float)steps;
}

void OBSEHooks::MenuQueIdle(float afWheel, bool abHeld)
{
	InterfaceManager* intfc = InterfaceManager::Instance(false, true);
	if (s_custom && s_custom->tile && !s_custom->closing)
		ShowCustomText();
	if (s_systems.empty())
	{
		s_wasHeld = abHeld;
		return;
	}

	SInt32 notches = (SInt32)afWheel / 120;
	if (notches && intfc->pOverTileMenu)
	{
		std::vector<Tile*> scrolled;
		for (auto& system : s_systems)
			if (system.second == TILE_SYSTEM_SCROLL && system.first->GetMenu() == (Menu*)intfc->pOverTileMenu && system.first->IsVisible())
				scrolled.push_back(system.first);
		for (Tile* tile : scrolled)
			if (GetTileSystem(tile))
				Pulse(tile, Tile::eUser5, (float)-notches);
	}

	float x = (float)intfc->GetCursorX(), y = (float)intfc->GetCursorY();
	if (!abHeld)
		s_dragged = NULL;
	else if (!s_wasHeld)
	{
		Tile* over = intfc->pOverTileTarget;
		SInt32 system = over ? GetTileSystem(over) : 0;
		if (system >= TILE_SYSTEM_DRAG_RECT && system <= TILE_SYSTEM_DRAG_VERTICAL)
		{
			s_dragged = over;
			s_dragX = x;
			s_dragY = y;
		}
	}
	else if (s_dragged)
	{
		SInt32 system = GetTileSystem(s_dragged);
		float step = s_dragged->GetFloat(Tile::eUser8);
		if (step <= 0)
			step = 1.0f;
		// the documentation gives one trait for both kinds; DragRect's second axis goes to the next one
		float across = system != TILE_SYSTEM_DRAG_VERTICAL ? DragSteps(s_dragX, x, step) : 0.0f;
		float down = system != TILE_SYSTEM_DRAG_HORIZONTAL ? DragSteps(s_dragY, y, step) : 0.0f;
		if (across != 0.0f)
			Pulse(s_dragged, Tile::eUser9, across);
		if (down != 0.0f && s_dragged)
			Pulse(s_dragged, system == TILE_SYSTEM_DRAG_VERTICAL ? Tile::eUser9 : Tile::eUser10, down);
	}
	s_wasHeld = abHeld;
}

// ---- Menu event handlers

struct MenuEventHandler
{
	std::string event;
	UInt32 script;	// form id, as a script can't be trusted to outlive a reload
	SInt32 menuType;
	SInt32 id;		// -1 for any
};
static std::vector<MenuEventHandler> s_handlers;
static std::vector<std::string> s_eventStack;

static const char* kEventNames[] = { "OnOpen", "OnClose", "OnClick", "OnMouseover", "OnTextEdit", "OnTextEditDone" };

static bool HasHandlers(const char* event, SInt32 menuType)
{
	for (const MenuEventHandler& handler : s_handlers)
		if (handler.menuType == menuType && handler.event == event)
			return true;
	return false;
}

static void RunHandlers(const char* event, SInt32 menuType, SInt32 id, UInt8 numArgs, void* arg0, void* arg1, void* arg2)
{
	if (!HasHandlers(event, menuType))
		return;
	std::vector<MenuEventHandler> handlers = s_handlers;	// a handler may add or remove some
	for (const MenuEventHandler& handler : handlers)
	{
		if (handler.menuType != menuType || handler.event != event || (handler.id != -1 && handler.id != id))
			continue;
		Script* script = OBLIVION_CAST(LookupFormByID(handler.script), TESForm, Script);
		if (!script)
			continue;
		InternalFunctionCaller caller(script, NULL, NULL);
		// a handler may take fewer arguments than the event has
		UInt8 types[256];
		UInt32 wanted = UserFunctionManager::GetFunctionParamTypes(script, types);
		caller.SetArgs((UInt8)min(wanted, (UInt32)numArgs), arg0, arg1, arg2);
		s_eventStack.push_back(event);
		delete UserFunctionManager::Call(std::move(caller));
		s_eventStack.pop_back();
	}
}

static Menu* s_openMenus[Tile::eLastMenu - Tile::eFirstMenu + 1];

static Menu** OpenMenuSlot(Menu* menu)
{
	SInt32 slot = menu->GetClass() - Tile::eFirstMenu;
	return slot >= 0 && slot <= Tile::eLastMenu - Tile::eFirstMenu ? &s_openMenus[slot] : NULL;
}

void OBSEHooks::MenuOpened(Menu* apMenu)
{
	Menu** slot = OpenMenuSlot(apMenu);
	if (!slot || *slot == apMenu)
		return;
	*slot = apMenu;
	SInt32 type = apMenu->GetClass();
	RunHandlers("OnOpen", type, -1, 1, (void*)(intptr_t)type, NULL, NULL);
}

void OBSEHooks::MenuClosing(Menu* apMenu)
{
	for (UInt32 i = 0; i < SIZEOF_ARRAY(s_openMenus, Menu*); i++)	// from the destructor, where GetClass is the base's
	{
		if (s_openMenus[i] != apMenu)
			continue;
		s_openMenus[i] = NULL;
		SInt32 type = Tile::eFirstMenu + (SInt32)i;
		if (s_custom && s_custom->tile && s_custom->tile->GetMenu() == apMenu)
			EndCustomTextEdit();
		RunHandlers("OnClose", type, -1, 1, (void*)(intptr_t)type, NULL, NULL);
	}
}

static bool TileStillIn(Menu* menu, SInt32 type, Tile* tile)
{
	Tile* root = Menu::GetMenuByClass(type);
	if (!root || root->GetMenu() != menu)
		return false;
	std::vector<Tile*> open(1, root);
	while (!open.empty())
	{
		Tile* cur = open.back();
		open.pop_back();
		if (cur == tile)
			return true;
		for (NiTListItem<Tile*>* node = cur->xChildren.m_pkHead; node; node = node->m_pkNext)
			if (node->m_element)
				open.push_back(node->m_element);
	}
	return false;
}

static bool RunTileEvent(const char* event, Menu* menu, SInt32 id, Tile* tile)
{
	if (!menu || !tile)
		return true;
	SInt32 type = menu->GetClass();
	if (!HasHandlers(event, type))
		return true;
	std::string path = Tile_GetQualifiedName(tile);
	RunHandlers(event, type, id, 3, (void*)(intptr_t)type, (void*)path.c_str(), (void*)(intptr_t)id);
	return TileStillIn(menu, type, tile);
}

bool OBSEHooks::MenuClicked(Menu* apMenu, SInt32 aiID, Tile* apTile)
{
	if (apMenu && apTile)
	{
		// a text box starts when it, or the tile it is in, is clicked; any other click ends it
		Tile* box = GetTileSystem(apTile) == TILE_SYSTEM_TEXT_EDIT ? apTile : NULL;
		for (NiTListItem<Tile*>* node = apTile->xChildren.m_pkHead; node && !box; node = node->m_pkNext)
			if (node->m_element && GetTileSystem(node->m_element) == TILE_SYSTEM_TEXT_EDIT)
				box = node->m_element;
		SInt32 type = apMenu->GetClass();
		bool changed = false;
		if (s_custom && s_custom->tile != box)
		{
			EndCustomTextEdit();
			changed = true;
		}
		if (box && !s_custom && (!changed || TileStillIn(apMenu, type, box)))
		{
			BeginCustomTextEdit(box);
			changed = true;
		}
		if (changed && !TileStillIn(apMenu, type, apTile))
			return false;
	}
	return RunTileEvent("OnClick", apMenu, aiID, apTile);
}

bool OBSEHooks::MenuEntered(Menu* apMenu, SInt32 aiID, Tile* apTile)
{
	return RunTileEvent("OnMouseover", apMenu, aiID, apTile);
}

static ParamInfo kParams_MenuEventHandler[4] =
{
	{	"event",	kParamType_String,			0	},
	{	"script",	kParamType_InventoryObject,	0	},
	{	"menu",		kParamType_Integer,			0	},
	{	"id",		kParamType_Integer,			1	},
};

static const char* EventNameOf(const char* text)
{
	for (const char* name : kEventNames)
		if (!_stricmp(name, text))
			return name;
	return NULL;
}

static bool Cmd_SetMenuEventHandler_Execute(COMMAND_ARGS)
{
	char event[512] = { 0 };
	TESForm* form = NULL;
	SInt32 menuType = 0, id = -1;
	result = 0;
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, event, &form, &menuType, &id))
		return true;
	const char* name = EventNameOf(event);
	Script* script = OBLIVION_CAST(form, TESForm, Script);
	if (!name || !script || !PluginAPI::IsUserFunction(script))
		return true;
	for (const MenuEventHandler& handler : s_handlers)
		if (handler.event == name && handler.script == script->GetFormID() && handler.menuType == menuType && handler.id == id)
		{
			result = 1;
			return true;
		}
	MenuEventHandler handler = { name, script->GetFormID(), menuType, id };
	s_handlers.push_back(handler);
	result = 1;
	return true;
}

static bool Cmd_RemoveMenuEventHandler_Execute(COMMAND_ARGS)
{
	char event[512] = { 0 };
	TESForm* form = NULL;
	SInt32 menuType = 0, id = -1;
	result = 0;
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, event, &form, &menuType, &id) || !form)
		return true;
	for (size_t i = s_handlers.size(); i-- > 0;)
	{
		const MenuEventHandler& handler = s_handlers[i];
		if (!_stricmp(handler.event.c_str(), event) && handler.script == form->GetFormID() && handler.menuType == menuType &&
			(id == -1 || handler.id == id))
		{
			s_handlers.erase(s_handlers.begin() + i);
			result = 1;
		}
	}
	return true;
}

static bool Cmd_GetMenuEventType_Execute(COMMAND_ARGS)
{
	std::string event = s_eventStack.empty() ? "" : s_eventStack.back();
	AssignToStringVar(PASS_COMMAND_ARGS, event.c_str());
	return true;
}

// ---- Menus

static bool s_scriptGeneric;	// a script opened the generic menu
static SInt32 s_genericClosingID;
static SInt32 s_genericButton = -1;

bool OBSEHooks::GenericMenuClicked(SInt32 aiID)
{
	if (!s_scriptGeneric)
		return true;
	s_genericButton = aiID;
	if (s_genericClosingID > 0 && aiID != s_genericClosingID)
		return false;
	s_scriptGeneric = false;
	return true;
}

static ParamInfo kParams_ShowGenericMenu[2] =
{
	{	"file",			kParamType_String,	0	},
	{	"closing id",	kParamType_Integer,	1	},
};

static bool Cmd_ShowGenericMenu_Execute(COMMAND_ARGS)
{
	char file[512] = { 0 };
	SInt32 closingID = 0;
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, file, &closingID))
		return true;
	std::string xml;
	if (!ReadGameText(std::string("Data\\Menus\\Generic\\") + file, xml))	// the game quits on a menu file it can't find
	{
		_MESSAGE("ShowGenericMenu: no file Data\\Menus\\Generic\\%s", file);
		return true;
	}
	delete Menu::GetMenuByClass(Tile::eGenericMenu);	// a new one takes the old one's place
	s_genericButton = -1;
	s_genericClosingID = closingID;
	s_scriptGeneric = GenericMenu::Create(file, NULL, false, NULL, Interface::eDONE);
	return true;
}

static bool Cmd_GetGenericButtonPressed_Execute(COMMAND_ARGS)
{
	result = s_genericButton;
	s_genericButton = -1;
	return true;
}

// The game shows the popup for whatever the mouse is on; scripts can take it away.
static bool Cmd_ShowMagicPopupMenu_Execute(COMMAND_ARGS)
{
	UInt32 show = 0;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &show) && !show)
		MagicPopupMenu::Close();
	return true;
}

static bool Cmd_ShowLevelUpMenu_Execute(COMMAND_ARGS)
{
	LevelUpMenu::Create();
	return true;
}

static bool Cmd_ShowTrainingMenu_Execute(COMMAND_ARGS)
{
	SInt32 skill = -1, level = -1, cost = -1;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &skill, &level, &cost);
	Actor* trainer = thisObj ? OBLIVION_CAST(thisObj, TESObjectREFR, Actor) : NULL;
	if (skill < kActorVal_Armorer || skill > kActorVal_Speechcraft)
		skill = -1;
	if (trainer || skill != -1)
		TrainingMenu::Create(trainer, skill, level, cost);
	return true;
}

static TrainingMenu* GetTrainingMenu()
{
	return (TrainingMenu*)GetMenuByType(kMenuType_Training);
}

static bool Cmd_GetTrainingMenuSkill_Execute(COMMAND_ARGS)
{
	TrainingMenu* menu = GetTrainingMenu();
	result = menu && menu->GetSkill() ? menu->GetSkill()->GetIndex() : -1;
	return true;
}

static bool Cmd_GetTrainingMenuLevel_Execute(COMMAND_ARGS)
{
	TrainingMenu* menu = GetTrainingMenu();
	result = menu ? menu->GetMaxTrain() : -1;
	return true;
}

static bool Cmd_GetTrainingMenuCost_Execute(COMMAND_ARGS)
{
	TrainingMenu* menu = GetTrainingMenu();
	result = menu ? menu->GetCost() : -1;
	return true;
}

// ---- Quests, skills, fonts, the world map, the mouse

static bool Cmd_GetActiveQuestTargets_Execute(COMMAND_ARGS)
{
	UInt8 mod = scriptObj->GetModIndex();
	ArrayID targets = g_ArrayMap.CreateArray(mod);
	result = targets;
	UInt32 index = 0;
	for (BSSimpleList<TESQuestTarget*>* node = pPlayer->GetCurrentTargetList(); node; node = node->m_pkNext)
	{
		if (!node->m_item)
			continue;
		TESObjectREFR* target = node->m_item->GetReference(true);
		TESObjectREFR* door = node->m_item->GetClosestLoadDoor();
		ArrayID entry = g_ArrayMap.CreateStringMap(mod);
		g_ArrayMap.SetElementFormID(entry, "target", target ? target->GetFormID() : 0);
		g_ArrayMap.SetElementFormID(entry, "door", door ? door->GetFormID() : 0);
		g_ArrayMap.SetElementArray(targets, index++, entry);
	}
	return true;
}

static bool Cmd_GetSkillForm_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	SInt32 code = -1;
	*refResult = 0;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &code) && code >= kActorVal_Armorer &&
		code <= kActorVal_Speechcraft)
	{
		TESSkill* skill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)code));
		if (skill)
			*refResult = skill->GetFormID();
	}
	return true;
}

static bool Cmd_GetAllSkills_Execute(COMMAND_ARGS)
{
	ArrayID skills = g_ArrayMap.CreateArray(scriptObj->GetModIndex());
	result = skills;
	for (SInt32 code = kActorVal_Armorer; code <= kActorVal_Speechcraft; code++)
		g_ArrayMap.SetElementNumber(skills, code - kActorVal_Armorer, code);
	return true;
}

static bool Cmd_GetFontLoaded_Execute(COMMAND_ARGS)
{
	char name[kMaxMessageLength] = { 0 };
	result = 0;
	if (EXTRACT_FORMAT(name, kFmt))
		result = FontManager::Instance()->GetFontNumber(name);
	return true;
}

static bool Cmd_GetLoadedFonts_Execute(COMMAND_ARGS)
{
	UInt32 filter = 0;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &filter);
	ArrayID fonts = g_ArrayMap.CreateStringMap(scriptObj->GetModIndex());
	result = fonts;
	for (SInt32 number = 1; number <= FONT_SLOTS; number++)
	{
		std::string name = FontManager::Instance()->GetFontName(number);
		if (!name.empty() && filter != (number <= FONT_COUNT ? 2u : 1u))
			g_ArrayMap.SetElementNumber(fonts, name, number);
	}
	return true;
}

static ParamInfo kParams_WorldMapData[2] =
{
	{	"worldspace",	kParamType_WorldSpace,	1	},
	{	"find map",		kParamType_Integer,		1	},
};

static bool Cmd_GetWorldMapData_Execute(COMMAND_ARGS)
{
	TESWorldSpace* world = NULL;
	UInt32 findMap = 0;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &world, &findMap);
	ArrayID data = g_ArrayMap.CreateStringMap(scriptObj->GetModIndex());
	result = data;
	if (!world)
		world = tes->GetWorldSpace();
	while (world && world->GetParentWorld())
		world = world->GetParentWorld();
	if (!world)
		return true;
	const char* image = world->GetWorldMapTextureName();
	WORLD_MAP_DATA* map = world->GetWorldMapData();
	if (image && *image)
		g_ArrayMap.SetElementString(data, "Image", image);
	g_ArrayMap.SetElementNumber(data, "Width", map->iUsableWidth);
	g_ArrayMap.SetElementNumber(data, "Height", map->iUsableHeight);
	g_ArrayMap.SetElementNumber(data, "NW Cell X", map->sNWCellX);
	g_ArrayMap.SetElementNumber(data, "NW Cell Y", map->sNWCellY);
	g_ArrayMap.SetElementNumber(data, "SE Cell X", map->sSECellX);
	g_ArrayMap.SetElementNumber(data, "SE Cell Y", map->sSECellY);
	g_ArrayMap.SetElementFormID(data, "Worldspace", world->GetFormID());
	return true;
}

static ParamInfo kParams_GetMousePos[2] =
{
	{	"axis",	kParamType_Axis,	0	},
	{	"mode",	kParamType_Integer,	1	},
};

static bool Cmd_GetMousePos_Execute(COMMAND_ARGS)
{
	char axis = 0;
	UInt32 mode = 0;
	result = 0;
	InterfaceManager* intfc = InterfaceManager::Instance(false, true);
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &axis, &mode) || !intfc)
		return true;
	bool x = axis == 'X' || axis == 'x';
	float size = x ? InterfaceManager::GetScreenWidth() : InterfaceManager::GetScreenHeight();
	float pos = (float)(x ? intfc->GetCursorX() : intfc->GetCursorY());
	if (mode == 2)
		result = pos;
	else if (size > 0)
		result = pos / size * (mode == 1 ? (x ? InterfaceManager::GetRealScreenWidth() : InterfaceManager::GetRealScreenHeight()) : 1.0f);
	return true;
}

static bool Cmd_GetMouseImage_Execute(COMMAND_ARGS)
{
	Tile* cursor = InterfaceManager::Instance(false, true)->GetCursor();
	std::string image = cursor && cursor->GetString(Tile::eFilename) ? cursor->GetString(Tile::eFilename) : "";
	AssignToStringVar(PASS_COMMAND_ARGS, image.c_str());
	return true;
}

static bool Cmd_SetMouseImage_Execute(COMMAND_ARGS)
{
	char image[kMaxMessageLength] = { 0 };
	if (EXTRACT_FORMAT(image, kFmt) && image[0] && InterfaceManager::Instance(false, true)->GetCursor())
		InterfaceManager::Instance(false, true)->SetCursorTexture(image, false);
	return true;
}

// ---- What isn't here: commands with no documentation, for skills AddActorValues adds, or for the local map

static std::set<UInt32> s_reported;

static void ReportMissing(COMMAND_ARGS)
{
	UInt32 opcode = *(const UInt16*)(arg1 + opcodeOffset - 4);
	if (!s_reported.insert(opcode).second)
		return;
	SCRIPT_FUNCTION* cmd = g_scriptCommands.GetByOpcode(opcode);
	_MESSAGE("MenuQue: %s isn't supported; called by script %08X", cmd ? cmd->pFunctionName : "?", scriptObj ? scriptObj->GetFormID() : 0);
}

static bool Cmd_Missing_Execute(COMMAND_ARGS)
{
	ReportMissing(PASS_COMMAND_ARGS);
	result = 0;
	return true;
}

static bool Cmd_MissingArray_Execute(COMMAND_ARGS)
{
	ReportMissing(PASS_COMMAND_ARGS);
	result = g_ArrayMap.CreateArray(scriptObj->GetModIndex());
	return true;
}

// ---- Registration

static ParamInfo kParams_OneOptionalFormInt[2] =
{
	{	"form",		kParamType_InventoryObject,	1	},
	{	"integer",	kParamType_Integer,			1	},
};

static ParamInfo kParams_TrainerSkillC[2] =
{
	{	"skill",	kParamType_Integer,	0	},
	{	"npc",		kParamType_NPC,		1	},
};

static void Register(const OBSEInterface* obse, const char* name, Cmd_Execute execute, UInt16 numParams, ParamInfo* params,
	CommandReturnType type = kRetnType_Default, UInt16 needsParent = 0)
{
	CommandInfo info = { name, "", 0, "MenuQue command", needsParent, numParams, params, execute, Cmd_Default_Parse, NULL, 0 };
	obse->RegisterTypedCommand(&info, type);
}

// OBSE took over some of MenuQue's commands; the old opcode does the same
static void RegisterAlias(const OBSEInterface* obse, const char* name, const CommandInfo& same, CommandReturnType type = kRetnType_Default)
{
	CommandInfo info = same;
	info.longName = name;
	info.shortName = "";
	obse->RegisterTypedCommand(&info, type);
}

static bool MenuQue_Query(const OBSEInterface* obse, PluginInfo* info)
{
	info->infoVersion = PluginInfo::kInfoVersion;
	info->name = "OBSE_Kyoma_MenuQue";
	info->version = 16;
	return true;
}

static bool MenuQue_Load(const OBSEInterface* obse)
{
	const CommandReturnType num = kRetnType_Default, str = kRetnType_String, form = kRetnType_Form, arr = kRetnType_Array;

	obse->SetOpcodeBase(0x25D0);
	Register(obse, "mqSetMessageBoxSource", Cmd_Missing_Execute, 1, kParams_OneOptionalFormInt);
	RegisterAlias(obse, "mqGetSelectedClass", kCommandInfo_GetClassMenuSelectedClass, form);
	RegisterAlias(obse, "mqGetHighlightedClass", kCommandInfo_GetClassMenuHighlightedClass, form);
	Register(obse, "Kyoma_Test", Cmd_Missing_Execute, 0, NULL);
	RegisterAlias(obse, "mqGetEnchMenuBaseItem", kCommandInfo_GetEnchMenuBaseItem, form);
	Register(obse, "mqGetMapMarkers", Cmd_MissingArray_Execute, 3, kParams_Ints, arr);
	Register(obse, "mqGetMenuChildFloatValue", Cmd_MenuChildFloat_Execute, kFmt + 2, kParams_Tile);
	Register(obse, "mqGetMenuChildStringValue", Cmd_MenuChildString_Execute, kFmt + 2, kParams_Tile, str);
	Register(obse, "mqSetMenuChildFloatValue", Cmd_SetMenuChildFloat_Execute, kFmt + 3, kParams_Tile);
	Register(obse, "mqSetMenuChildStringValue", Cmd_SetMenuChildString_Execute, kFmt + 2, kParams_Tile);
	Register(obse, "mqGetMenuChildHasTrait", Cmd_MenuChildHasTrait_Execute, kFmt + 2, kParams_Tile);
	Register(obse, "mqGetMenuChildName", Cmd_MenuChildName_Execute, kFmt + 2, kParams_Tile, str);
	Register(obse, "mqGetMenuChildCount", Cmd_MenuChildCount_Execute, kFmt + 1, kParams_Tile);
	Register(obse, "mqCreateMenuFloatValue", Cmd_CreateMenuFloat_Execute, kFmt + 2, kParams_Tile);
	Register(obse, "mqCreateMenuStringValue", Cmd_CreateMenuString_Execute, kFmt + 2, kParams_FormatInts);
	Register(obse, "mqGetMenuActiveFloatValue", Cmd_MenuActiveFloat_Execute, kFmt + 1, kParams_FormatInts);
	Register(obse, "mqGetMenuActiveStringValue", Cmd_MenuActiveString_Execute, kFmt + 1, kParams_FormatInts, str);
	Register(obse, "mqSetMenuActiveFloatValue", Cmd_SetMenuActiveFloat_Execute, kFmt + 2, kParams_Tile);
	Register(obse, "mqSetMenuActiveStringValue", Cmd_SetMenuActiveString_Execute, kFmt + 1, kParams_FormatInts);
	Register(obse, "mqGetMenuActiveChildIndex", Cmd_MenuActiveChildIndex_Execute, 0, NULL);
	Register(obse, "InsertXML", Cmd_InsertXML_Execute, kFmt + 3, kParams_FormatInts);
	CommandInfo current = kCommandInfo_GetCurrentQuests;	// MenuQue takes the state as an optional argument
	current.numParams = 1;
	current.params = kParams_Ints;
	RegisterAlias(obse, "mqGetCurrentQuests", current, arr);
	RegisterAlias(obse, "mqGetCompletedQuests", kCommandInfo_GetCompletedQuests, arr);
	RegisterAlias(obse, "mqGetActiveQuest", kCommandInfo_GetActiveQuest, form);
	RegisterAlias(obse, "mqSetActiveQuest", kCommandInfo_SetActiveQuest);
	RegisterAlias(obse, "mqGetQuestCompleted", kCommandInfo_IsQuestCompleted);
	RegisterAlias(obse, "mqUncompleteQuest", kCommandInfo_UncompleteQuest);
	Register(obse, "mqGetActiveQuestTargets", Cmd_GetActiveQuestTargets_Execute, 0, NULL, arr);
	Register(obse, "InsertXMLTemplate", Cmd_InsertXMLTemplate_Execute, kFmt + 3, kParams_FormatInts);
	Register(obse, "mqGetMenuGlobalStringValue", Cmd_MenuGlobalString_Execute, kFmt, kParams_FormatInts, str);
	Register(obse, "mqSetMenuGlobalStringValue", Cmd_SetMenuGlobalString_Execute, kFmt, kParams_FormatInts);

	obse->SetOpcodeBase(0x26B0);
	Register(obse, "mqSetMenuGlobalFloatValue", Cmd_SetMenuGlobalFloat_Execute, kFmt + 1, kParams_GlobalFloat);
	Register(obse, "mqGetMenuGlobalFloatValue", Cmd_MenuGlobalFloat_Execute, kFmt, kParams_FormatInts);
	Register(obse, "ShowGenericMenu", Cmd_ShowGenericMenu_Execute, 2, kParams_ShowGenericMenu);
	Register(obse, "ShowMagicPopupMenu", Cmd_ShowMagicPopupMenu_Execute, 2, kParams_Ints);
	Register(obse, "ShowTrainingMenu", Cmd_ShowTrainingMenu_Execute, 3, kParams_Ints);
	Register(obse, "GetGenericButtonPressed", Cmd_GetGenericButtonPressed_Execute, 0, NULL);
	Register(obse, "SetMenuEventHandler", Cmd_SetMenuEventHandler_Execute, 4, kParams_MenuEventHandler);
	Register(obse, "RemoveMenuEventHandler", Cmd_RemoveMenuEventHandler_Execute, 4, kParams_MenuEventHandler);
	Register(obse, "GetMenuEventType", Cmd_GetMenuEventType_Execute, 0, NULL, str);
	Register(obse, "GetFontLoaded", Cmd_GetFontLoaded_Execute, kFmt, kParams_FormatInts);
	Register(obse, "UpdateLocalMap", Cmd_Missing_Execute, kFmt + 1, kParams_FormatInts);
	Register(obse, "GetLocalMapSeen", Cmd_Missing_Execute, 3, kParams_Ints);
	Register(obse, "GetWorldMapData", Cmd_GetWorldMapData_Execute, 2, kParams_WorldMapData, arr);
	Register(obse, "IsTextEditInUse", Cmd_IsTextEditInUse_Execute, 1, kParams_Ints);
	Register(obse, "GetMousePos", Cmd_GetMousePos_Execute, 2, kParams_GetMousePos);
	Register(obse, "SetWorldMapData", Cmd_Missing_Execute, 2, kParams_OneOptionalFormInt);
	Register(obse, "GetWorldMapDoor", Cmd_Missing_Execute, 2, kParams_OneOptionalFormInt, form);
	Register(obse, "GetTextEditString", Cmd_GetTextEditString_Execute, 0, NULL, str);
	Register(obse, "ShowTextEditMenu", Cmd_ShowTextEditMenu_Execute, kFmt, kParams_FormatInts);
	Register(obse, "SetTextEditString", Cmd_SetTextEditString_Execute, kFmt + 1, kParams_FormatInts);
	Register(obse, "tile_GetFloat", Cmd_tile_GetFloat_Execute, kFmt + 1, kParams_Tile);
	Register(obse, "tile_GetString", Cmd_tile_GetString_Execute, kFmt + 1, kParams_Tile, str);
	Register(obse, "tile_HasTrait", Cmd_tile_HasTrait_Execute, kFmt + 1, kParams_Tile);
	Register(obse, "GetLoadedFonts", Cmd_GetLoadedFonts_Execute, 1, kParams_Ints, arr);
	Register(obse, "tile_SetFloat", Cmd_tile_SetFloat_Execute, kFmt + 3, kParams_Tile);
	Register(obse, "tile_SetString", Cmd_tile_SetString_Execute, kFmt + 2, kParams_FormatInts);
	Register(obse, "tile_FadeFloat", Cmd_tile_FadeFloat_Execute, kFmt + 4, kParams_Tile);
	Register(obse, "tile_GetInfo", Cmd_tile_GetInfo_Execute, kFmt + 2, kParams_FormatInts);
	Register(obse, "tile_GetName", Cmd_tile_GetName_Execute, kFmt + 2, kParams_FormatInts, str);
	Register(obse, "GetTextEditBox", Cmd_GetTextEditBox_Execute, 0, NULL, str);
	Register(obse, "GetMouseImage", Cmd_GetMouseImage_Execute, 0, NULL, str);
	Register(obse, "SetMouseImage", Cmd_SetMouseImage_Execute, kFmt, kParams_FormatInts);

	obse->SetOpcodeBase(0x27B0);
	static const char* const kTokenCommands[] = { "GetSkillCode", "IncrementPlayerSkillUseF", "TriggerPlayerSkillUseF",
		"ModPlayerSkillExpF", "GetPlayerSkillUseF", "GetPlayerSkillAdvancesF", "SetPlayerSkillAdvancesF", "GetRequiredSkillExpF",
		"GetSkillUseIncrementF", "SetSkillUseIncrementF", "GetSkillGoverningAttributeF", "SetSkillGoverningAttributeF",
		"GetSkillSpecializationF", "SetSkillSpecializationF" };
	for (const char* name : kTokenCommands)
		Register(obse, name, Cmd_Missing_Execute, 2, kParams_OneOptionalFormInt);
	Register(obse, "GetAllSkills", Cmd_GetAllSkills_Execute, 0, NULL, arr);
	Register(obse, "ShowLevelUpMenu", Cmd_ShowLevelUpMenu_Execute, 0, NULL);
	CommandInfo trainer = kCommandInfo_SetTrainerSkill;
	trainer.params = kParams_TrainerSkillC;
	RegisterAlias(obse, "SetTrainerSkillC", trainer);
	RegisterAlias(obse, "GetRequiredSkillExpC", kCommandInfo_GetRequiredSkillExpC);
	RegisterAlias(obse, "GetSkillSpecializationC", kCommandInfo_GetSkillSpecializationC);
	RegisterAlias(obse, "SetSkillSpecializationC", kCommandInfo_SetSkillSpecializationC);
	Register(obse, "GetTrainingMenuSkill", Cmd_GetTrainingMenuSkill_Execute, 0, NULL);
	Register(obse, "GetTrainingMenuLevel", Cmd_GetTrainingMenuLevel_Execute, 0, NULL);
	Register(obse, "GetTrainingMenuCost", Cmd_GetTrainingMenuCost_Execute, 0, NULL);
	Register(obse, "GetSkillForm", Cmd_GetSkillForm_Execute, 1, kParams_Ints, form);
	RegisterAlias(obse, "GetAVSkillMasteryLevelC", kCommandInfo_GetAVSkillMasteryLevelC);
	Register(obse, "GetAVSkillMasteryLevelF", Cmd_Missing_Execute, 2, kParams_OneOptionalFormInt);
	Register(obse, "tile_GetVar", Cmd_Missing_Execute, kFmt + 1, kParams_Tile, num);
	return true;
}

OBSE_REGISTER_EXTENSION(MenuQue_Query, MenuQue_Load);

// ---- Data\Menus\Strings

void OBSEHooks::LoadExtraStrings(Tile* apStrings)
{
	std::vector<std::string> files;
	WIN32_FIND_DATAA found;
	HANDLE handle = FindFirstFileA("Data\\Menus\\Strings\\*.xml", &found);
	if (handle != INVALID_HANDLE_VALUE)
	{
		do
			files.push_back(found.cFileName);
		while (FindNextFileA(handle, &found));
		FindClose(handle);
	}
	std::sort(files.begin(), files.end());	// the first of two strings with one name counts, so keep to one order
	for (const std::string& name : files)
	{
		std::string xml;
		if (!ReadGameText("Data\\Menus\\Strings\\" + name, xml))
			continue;
		Tile* section = apStrings->ReadXMLText(name.c_str(), xml.c_str());
		if (!section)
		{
			_MESSAGE("MenuQue: can't read Data\\Menus\\Strings\\%s", name.c_str());
			continue;
		}
		if (section->GetName() && _stricmp(section->GetName(), "Strings"))
			continue;	// a section of its own, strings(Name) in menu files
		for (NiTListItem<Tile::Value*>* node = Tile_GetValueList(section).m_pkHead; node; node = node->m_pkNext)
		{
			Tile::Value* value = node->m_element;
			if (!value || value->GetIndex() < 10000 || Tile_GetValueByType(apStrings, value->GetIndex()))
				continue;	// only "_name" traits, and what is there already stays
			if (TileValue_IsNum(value))
				apStrings->Set(value->GetIndex(), value->fValue);
			else
				apStrings->Set(value->GetIndex(), value->xString.m_data ? value->xString.m_data : "");
		}
		delete section;
	}
}
