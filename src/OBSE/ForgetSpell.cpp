#include "OBSE/obse_prefix.h"
// The console commands of the Forget Spell plugin, for clearing out many spells: FSList [filter] and FSDelete n [n ...].
// The key in the magic menu is in MagicMenu.cpp.
#include "OBSE/GameAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/PluginAPI.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESNPC.h"

#include <algorithm>
#include <vector>

static std::vector<UInt32> s_listing;	// form IDs by number, from the last FSList

static bool ContainsNoCase(const char* text, const char* part)
{
	size_t len = strlen(part);
	for (; strlen(text) >= len; text++)
		if (!_strnicmp(text, part, len))
			return true;
	return false;
}

static bool Cmd_FSList_Execute(COMMAND_ARGS)
{
	result = 0;
	char filter[512] = { 0 };
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, filter) || !pPlayer)
		return true;
	std::vector<SpellItem*> spells;
	for (BSSimpleList<SpellItem*>* list = pPlayer->GetActorBase(false)->GetSpellList(); list; list = list->m_pkNext)
		if (CanForgetSpell(list->m_item) && ContainsNoCase(list->m_item->GetFullName(), filter))
			spells.push_back(list->m_item);
	std::sort(spells.begin(), spells.end(), [](SpellItem* a, SpellItem* b) { return _stricmp(a->GetFullName(), b->GetFullName()) < 0; });

	s_listing.clear();
	for (SpellItem* spell : spells)
	{
		UInt32 id = spell->GetFormID();
		s_listing.push_back(id);
		const char* type = spell->GetSpellType() == MagicSystem::POWER ? "power" :
			spell->GetSpellType() == MagicSystem::LESSER_POWER ? "lesser power" : "spell";
		Console_Print("%3u. %s  [%08X] %s%s", (UInt32)s_listing.size(), spell->GetFullName(), id, type, id >> 24 == 0xFF ? ", custom" : "");
	}
	if (s_listing.empty())
		Console_Print("FSList: no matching spells.");
	else
		Console_Print("FSList: %u shown. Remove with: FSDelete <number> [number ...]", (UInt32)s_listing.size());
	result = (double)s_listing.size();
	return true;
}

static bool Cmd_FSDelete_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 n[10] = { 0 };
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &n[0], &n[1], &n[2], &n[3], &n[4], &n[5], &n[6], &n[7],
			&n[8], &n[9]))
		return true;
	if (s_listing.empty())
	{
		Console_Print("FSDelete: run FSList first to see the numbers.");
		return true;
	}
	UInt32 removed = 0;
	for (size_t i = 0; i < 10; i++)
	{
		if (!n[i] || std::find(n, n + i, n[i]) != n + i)
			continue;
		if (n[i] > s_listing.size())
		{
			Console_Print("FSDelete: %u is not in the last list (1-%u).", n[i], (UInt32)s_listing.size());
			continue;
		}
		UInt32 id = s_listing[n[i] - 1];
		SpellItem* spell = dynamic_cast<SpellItem*>(LookupFormByID(id));
		if (!ForgetSpell(spell))
		{
			Console_Print("FSDelete: you no longer know %s [%08X], skipped.", spell ? spell->GetFullName() : "that spell", id);
			continue;
		}
		removed++;
		Console_Print("Removed %s  (undo: player.addspell %08X)", spell->GetFullName(), id);
	}
	if (removed)
		s_listing.clear();	// the numbers are stale now
	result = removed;
	return true;
}

static ParamInfo kParams_FSList[1] = { { "filter", kParamType_String, 1 } };
static ParamInfo kParams_FSDelete[10] = {
	{ "number", kParamType_Integer, 0 }, { "number", kParamType_Integer, 1 }, { "number", kParamType_Integer, 1 },
	{ "number", kParamType_Integer, 1 }, { "number", kParamType_Integer, 1 }, { "number", kParamType_Integer, 1 },
	{ "number", kParamType_Integer, 1 }, { "number", kParamType_Integer, 1 }, { "number", kParamType_Integer, 1 },
	{ "number", kParamType_Integer, 1 },
};

static bool ForgetSpell_Query(const OBSEInterface* obse, PluginInfo* info)
{
	info->infoVersion = PluginInfo::kInfoVersion;
	info->name = "ForgetSpell";
	info->version = 8;
	return true;
}

static bool ForgetSpell_Load(const OBSEInterface* obse)
{
	static CommandInfo commands[] = {
		{ "FSList", "", 0, "lists the player's spells and powers, numbered; optional name filter", 0, 1, kParams_FSList, Cmd_FSList_Execute,
			Cmd_Default_Parse, NULL, 0 },
		{ "FSDelete", "", 0, "removes spells from the player by their numbers in FSList", 0, 10, kParams_FSDelete, Cmd_FSDelete_Execute,
			Cmd_Default_Parse, NULL, 0 },
	};
	// The plugin sat on OBSE's test range, 0x2000, which the HUD Framework has here; these are for the console, by name.
	obse->SetOpcodeBase(0x2040);
	for (CommandInfo& command : commands)
		obse->RegisterCommand(&command);
	return true;
}

OBSE_REGISTER_EXTENSION(ForgetSpell_Query, ForgetSpell_Load);
