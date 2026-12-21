#include "OBSE/obse_prefix.h"
// The commands of the EditorIDMapper plugin (and of RuntimeEditorIDs before it), under the name and opcodes scripts
// know. The names themselves are kept by TESForm::SetFormEditorID.
#include "OBSE/GameAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/StringVar.h"

// a reference with no name of its own answers with its base object's
static std::string NameOf(TESForm* form)
{
	std::string name = GetEditorID(form);
	if (name.empty() && form)
	{
		TESObjectREFR* ref = OBLIVION_CAST(form, TESForm, TESObjectREFR);
		if (ref && ref->GetObjectReference())
			name = GetEditorID(ref->GetObjectReference());
	}
	return name;
}

static TESForm* FormOf(const char* text)
{
	TESForm* form = TESForm::GetFormByEditorID(text);
	if (form)
		return form;
	char* end = NULL;
	UInt32 id = strtoul(text, &end, 16);
	return end != text && !*end && id ? LookupFormByID(id) : NULL;
}

static bool Cmd_GetRuntimeEditorID_Execute(COMMAND_ARGS)
{
	TESForm* form = NULL;
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &form);
	std::string name = NameOf(thisObj ? thisObj : form);
	AssignToStringVar(PASS_COMMAND_ARGS, name.c_str());
	if (IsConsoleMode())
		Console_Print("EditorID: %s", name.c_str());
	return true;
}

static bool Cmd_GetRuntimeEditorIDFromString_Execute(COMMAND_ARGS)
{
	char text[512] = { 0 };
	ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, text);
	std::string name = NameOf(text[0] ? FormOf(text) : thisObj);
	AssignToStringVar(PASS_COMMAND_ARGS, name.c_str());
	if (IsConsoleMode())
		Console_Print("EditorID: %s", name.c_str());
	return true;
}

static bool Cmd_GetRuntimeForm_Execute(COMMAND_ARGS)
{
	UInt32* refResult = (UInt32*)&result;
	*refResult = 0;
	char text[512] = { 0 };
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, text) || !text[0])
		return true;
	TESForm* form = FormOf(text);
	if (form)
		*refResult = form->GetFormID();
	if (IsConsoleMode())
		Console_Print("GetRuntimeForm >> %08X", *refResult);
	return true;
}

static ParamInfo kParams_OptionalForm[1] = { { "form", kParamType_InventoryObject, 1 } };
static ParamInfo kParams_OptionalString[1] = { { "name or form id", kParamType_String, 1 } };

static bool EditorIDMapper_Query(const OBSEInterface* obse, PluginInfo* info)
{
	info->infoVersion = PluginInfo::kInfoVersion;
	info->name = "REID";	// the plugin's own name for itself
	info->version = 1;
	return true;
}

static bool EditorIDMapper_Load(const OBSEInterface* obse)
{
	CommandInfo commands[] = {
		{ "GetRuntimeEditorID", "", 0, "returns the editorID of a form", 0, 1, kParams_OptionalForm, Cmd_GetRuntimeEditorID_Execute,
			Cmd_Default_Parse, NULL, 0 },
		{ "GetRuntimeEditorIDFromString", "", 0, "returns the editorID of a form given by name or form id", 0, 1, kParams_OptionalString,
			Cmd_GetRuntimeEditorIDFromString_Execute, Cmd_Default_Parse, NULL, 0 },
		{ "GetRuntimeForm", "", 0, "returns the form with an editorID", 0, 1, kParams_OptionalString, Cmd_GetRuntimeForm_Execute,
			Cmd_Default_Parse, NULL, 0 },
	};
	obse->SetOpcodeBase(0x2740);
	obse->RegisterTypedCommand(&commands[0], kRetnType_String);
	obse->RegisterTypedCommand(&commands[1], kRetnType_String);
	obse->RegisterTypedCommand(&commands[2], kRetnType_Form);
	return true;
}

OBSE_REGISTER_EXTENSION(EditorIDMapper_Query, EditorIDMapper_Load);
