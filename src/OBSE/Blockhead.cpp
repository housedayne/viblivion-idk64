#include "OBSE/obse_prefix.h"
// Blockhead for the engine, after shadeMe's plugin (11.1): the same folders, file names, commands and Blockhead.ini, so mods
// made for it work. Written anew against the game's classes. A replacement comes from, in this order: a script, a file for
// the NPC, a file for the race and sex.
#include "OBSE/Hooks_Blockhead.h"

#include "OBSE/Access.h"
#include "OBSE/ArrayVar.h"
#include "OBSE/FunctionScripts.h"
#include "OBSE/GameAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/Hooks_Gameplay.h"
#include "OBSE/ParamInfos.h"
#include "OBSE/PluginAPI.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/StringVar.h"
#include "TESShared/Animation.h"
#include "TESShared/BipedAnim.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESRace.h"

#include <algorithm>
#include <map>
#include <mutex>
#include <set>
#include <unordered_map>
#include <vector>

static SettingT<INISettingCollection> bBlockhead("bBlockhead:Characters", true);

// The heads of characters nearby are built on another thread. Never held while a script runs.
static std::recursive_mutex s_lock;
typedef std::lock_guard<std::recursive_mutex> Lock;

enum AssetType { kTexture = 1, kModel = 2, kBodyTint = 3 };
enum { kHead, kBody };

static const char* const kFolder[] = { "Characters\\HeadAssetOverrides", "Characters\\BodyAssetOverrides" };
static const char* const kHeadParts[] = { "Head", "EarsMale", "EarsFemale", "Mouth", "TeethLower", "TeethUpper", "Tongue", "EyesLeft",
	"EyesRight" };

static const char* PartName(int where, SInt32 part, int type)
{
	if (where == kHead)	// the eyes' texture is in their own record
		return part < 0 || part > 8 || type == kBodyTint || (part >= 7 && type == kTexture) ? NULL : kHeadParts[part];
	switch (part)
	{
	case 2: return "UpperBody";
	case 3: return "LowerBody";
	case 4: return "Hand";
	case 5: return "Foot";
	case 15: return "Tail";
	default: return NULL;
	}
}

static const char* Extension(int type) { return type == kTexture ? "dds" : type == kModel ? "nif" : "egt"; }
static const char* Root(int type) { return type == kTexture ? "Textures\\" : "Meshes\\"; }

static std::string Lower(std::string text)
{
	for (char& c : text)
		c = (char)tolower((unsigned char)c);
	return text;
}

static std::string Format(const char* format, ...)
{
	char buffer[1024];
	va_list args;
	va_start(args, format);
	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	return buffer;
}

// Every head asks for some twenty files that mostly aren't there. Loose and in archives; forgotten when a save loads.
static std::unordered_map<std::string, bool> s_exists;

static bool Exists(const std::string& path)
{
	if (path.size() >= MAX_PATH || !FileFinder::pFinder)
		return false;
	auto found = s_exists.find(path);
	if (found == s_exists.end())
		found = s_exists.emplace(path, FileFinder::pFinder->Exist(path.c_str(), 0, 0, 0xFFFFFFFF) != 0).first;
	return found->second;
}

// Blockhead.ini, as the plugin writes it; without one everything is on except the inventory's idles
struct Options
{
	bool npc[2][2], race[2][2];	// [kHead/kBody][texture/model]
	bool hairModel, hairTexture, npcAnims, raceAnims, equipment, sameItemType, inventoryIdles;

	static bool Read(const char* section, const char* key, int fallback = 1)
	{
		return GetPrivateProfileIntA(section, key, fallback, "Data\\OBSE\\Plugins\\Blockhead.ini") != 0;
	}
	Options()
	{
		static const char* const sections[] = { "HeadOverride", "BodyOverride" };
		for (int i = 0; i < 2; i++)
		{
			npc[i][0] = Read(sections[i], "OverrideTexturePerNPC");
			npc[i][1] = Read(sections[i], "OverrideModelPerNPC");
			race[i][0] = Read(sections[i], "OverrideTexturePerRace");
			race[i][1] = Read(sections[i], "OverrideModelPerRace");
		}
		hairModel = Read("HeadOverride", "GenderVariantHairModels");
		hairTexture = Read("HeadOverride", "GenderVariantHairTextures");
		npcAnims = Read("AnimationOverride", "OverridePerNPC");
		raceAnims = Read("AnimationOverride", "OverridePerRace");
		equipment = Read("EquipmentOverride", "Enabled");
		sameItemType = Read("EquipmentOverride", "CheckOverrideSourceType");
		inventoryIdles = Read("InventoryIdleOverride", "Enabled", 0);
	}
};
static const Options& Opt()
{
	static const Options options;
	return options;
}

// ---- what scripts asked for; gone when a save loads

struct AssetKey
{
	UInt32 npc;
	int where, type;
	SInt32 part;
	bool operator<(const AssetKey& k) const { return std::tie(npc, where, type, part) < std::tie(k.npc, k.where, k.type, k.part); }
};
static std::map<AssetKey, std::string> s_scriptAssets;
static std::map<UInt32, std::string> s_scriptAges;
static std::set<UInt32> s_noAnims;

struct Handler
{
	UInt32 id, script, ref, npc, race, item;	// form ids, 0 for any
};
static std::vector<Handler> s_handlers;
static UInt32 s_nextHandler = 1;
static bool s_asking;	// a handler runs

static void ForgetScripts()
{
	Lock lock(s_lock);
	s_scriptAssets.clear();
	s_scriptAges.clear();
	s_noAnims.clear();
	s_handlers.clear();
	s_exists.clear();
}

// ---- finding the file

// "Oblivion.esm\00000007"; empty for an NPC made during the game
static std::string NpcFile(TESNPC* npc)
{
	TESFile* file = npc->GetFile(0);
	return file ? Format("%s\\%08X", file->GetFilename(), npc->GetFormID() & 0xFFFFFF) : std::string();
}

static const char* Sex(TESNPC* npc) { return npc->GetSex() == SEX_FEMALE ? "F" : "M"; }

static std::string WithoutExtension(const std::string& path)
{
	size_t dot = path.rfind('.');
	return dot == std::string::npos || path.find('\\', dot) != std::string::npos ? path : path.substr(0, dot);
}

// Relative to Textures or Meshes; empty if own (which may be empty itself) stays.
static std::string Replacement(TESNPC* npc, int where, SInt32 part, int type, const char* own)
{
	const char* name = PartName(where, part, type);
	if (!name || !npc || !bBlockhead.uValue.b)
		return std::string();
	Lock lock(s_lock);
	auto script = s_scriptAssets.find(AssetKey{ npc->GetFormID(), where, type, part });
	if (script != s_scriptAssets.end())
		return script->second;

	auto Try = [&](const std::string& path) { return Exists(Root(type) + path) ? path : std::string(); };
	std::string found, file;
	if (Opt().npc[where][type == kModel] && !(file = NpcFile(npc)).empty())
		found = Try(Format("%s\\PerNPC\\%s_%s.%s", kFolder[where], file.c_str(), name, Extension(type)));
	if (!found.empty() || !Opt().race[where][type != kTexture])
		return found;
	if (where == kHead && own && *own)	// beside the race's own; the ears already differ by sex
		return part == 1 || part == 2 ? std::string() : Try(WithoutExtension(own) + "_" + Sex(npc) + "." + Extension(type));
	TESRace* race = npc->GetFormRace();
	if (race && race->GetFullName() && *race->GetFullName())
		found = Try(Format("%s\\PerRace\\%s\\%s_%s.%s", kFolder[where], Sex(npc), race->GetFullName(), name, Extension(type)));
	return found;
}

// The game holds on to the model and texture objects it is given, so there is one for each file and it stays.
template <class T, class Set>
static T* Shared(std::unordered_map<std::string, T*>& all, const std::string& key, Set set)
{
	Lock lock(s_lock);
	T*& object = all[Lower(key)];
	if (!object)
	{
		object = new T;
		set(object);
	}
	return object;
}
static TESModel* ModelFor(const std::string& path)
{
	static std::unordered_map<std::string, TESModel*> all;
	return Shared(all, path, [&](TESModel* model) { model->SetModel(path.c_str()); });
}
static TESTexture* TextureFor(const std::string& path)
{
	static std::unordered_map<std::string, TESTexture*> all;
	return Shared(all, path, [&](TESTexture* texture) { PRIV(texture, TESTexture_TextureName).Set(path.c_str(), 0); });
}
static TESHair* HairFor(const std::string& model, const std::string& texture)
{
	static std::unordered_map<std::string, TESHair*> all;
	return Shared(all, model + "|" + texture, [&](TESHair* hair) {
		hair->SetModel(model.c_str());
		PRIV(hair, TESTexture_TextureName).Set(texture.c_str(), 0);
	});
}

// ---- calls from the game

void OBSEHooks::HeadFiles(TESNPC* npc, FaceGenNpcData& data)
{
	data.pNPC = npc;
	data.pOwnHeadTexture = data.pTexture.GetSize() ? data.pTexture.GetAt(0) : 0;
	if (!npc || !bBlockhead.uValue.b)
		return;
	for (UInt32 part = 0; part < 9 && part < data.pModel.GetSize() && part < data.pTexture.GetSize(); part++)
	{
		TESModel* model = data.pModel.GetAt(part);
		std::string path = Replacement(npc, kHead, part, kModel, model ? model->GetModel() : "");
		if (!path.empty())
		{
			model = ModelFor(path);
			data.pModel.SetAt(part, model);
			if (part == 7)
				data.pLeftEye = model;
			else if (part == 8)
				data.pRightEye = model;
		}
		TESTexture* texture = data.pTexture.GetAt(part);
		path = Replacement(npc, kHead, part, kTexture, texture ? texture->GetTextureName() : "");
		if (!path.empty())
			data.pTexture.SetAt(part, TextureFor(path));
	}
	if (data.pHair && (Opt().hairModel || Opt().hairTexture))
	{
		const char* ownModel = data.pHair->GetModel();
		const char* ownTexture = data.pHair->GetTextureName();
		std::string model = ownModel ? ownModel : "", texture = ownTexture ? ownTexture : "";
		auto Sexed = [&](std::string& path, int type) {
			std::string sexed = WithoutExtension(path) + "-" + Sex(npc) + "." + Extension(type);
			Lock lock(s_lock);
			if (path.empty() || !Exists(Root(type) + sexed))
				return false;
			path = sexed;
			return true;
		};
		bool changed = Opt().hairModel && Sexed(model, kModel);
		changed |= Opt().hairTexture && Sexed(texture, kTexture);
		if (changed)
			data.pHair = HairFor(model, texture);
	}
}

const char* OBSEHooks::AgeTexture(BSStringT<char>& arFile, const FaceGenNpcData& data, SInt32 age)
{
	if (data.pNPC && bBlockhead.uValue.b && age <= 100)
	{
		Lock lock(s_lock);
		auto Nearest = [&](const std::string& base) {
			std::string path = Format("Textures\\%s%d.dds", base.c_str(), age);
			for (SInt32 a = age / 10 * 10; !Exists(path); a -= 10)
			{
				if (a <= 0)
					return false;
				path = Format("Textures\\%s%d.dds", base.c_str(), a);
			}
			arFile.Set(path.c_str(), 0);
			return true;
		};
		auto script = s_scriptAges.find(data.pNPC->GetFormID());
		if (script != s_scriptAges.end() && Nearest(script->second))
			return arFile.c_str();
		std::string file = NpcFile(data.pNPC);
		if (!file.empty() && Nearest("Characters\\AgeTextureOverrides\\" + file + "_"))
			return arFile.c_str();
	}
	// A replaced head keeps the wrinkles of the race's own.
	TESTexture* head = data.pOwnHeadTexture ? data.pOwnHeadTexture : data.pTexture.GetAt(0);
	const char* name = head ? head->GetTextureName() : "";
	return BSFaceGenManager::GetAsNearestDetailDDSFile(arFile, data.eSex, (UInt8)age, name ? name : "");
}

TESModel* OBSEHooks::BodyModel(TESNPC* npc, SInt32 part, TESModel* own)
{
	std::string path = Replacement(npc, kBody, part, kModel, own ? own->GetModel() : "");
	return path.empty() ? own : ModelFor(path);
}

bool OBSEHooks::BodyTexture(TESNPC* npc, SInt32 part, const char* own, BSStringT<char>& file)
{
	std::string path = Replacement(npc, kBody, part, kTexture, own);
	if (path.empty() && own)
		path = own;
	if (path.empty())
		return false;
	file.Set(("Textures\\" + path).c_str(), 0);
	return true;
}

TESModel* OBSEHooks::BodyTint(TESNPC* npc, SInt32 part, TESModel* own)
{
	std::string path = own ? Replacement(npc, kBody, part, kBodyTint, own->GetModel()) : std::string();
	return path.empty() ? own : ModelFor(path);
}

bool OBSEHooks::IsPartName(const char* path, const char* underscore)
{
	std::string folder = Lower(path);
	auto Starts = [&](const char* name) { return !_strnicmp(underscore + 1, name, strlen(name)); };
	if (folder.find("\\headassetoverrides\\") != std::string::npos)
		return std::any_of(std::begin(kHeadParts), std::end(kHeadParts), Starts);
	if (folder.find("\\bodyassetoverrides\\") != std::string::npos)
		for (SInt32 part = 0; part < 16; part++)
			if (const char* name = PartName(kBody, part, kTexture))
				if (Starts(name))
					return true;
	return false;
}

void OBSEHooks::AddAnimations(TESNPC* npc, Animation* animation, const char* folder)
{
	if (!npc || !animation || !bBlockhead.uValue.b)
		return;
	std::vector<std::string> files;
	{
		Lock lock(s_lock);
		if (s_noAnims.count(npc->GetFormID()))
			return;
		// the special animations with a tag, by skeleton folder; read once
		static std::unordered_map<std::string, std::vector<std::string>> s_tagged;
		auto found = s_tagged.find(Lower(folder));
		if (found == s_tagged.end())
		{
			found = s_tagged.emplace(Lower(folder), std::vector<std::string>()).first;
			WIN32_FIND_DATAA data;
			HANDLE search = FindFirstFileA(Format("Data\\Meshes\\%s\\SpecialAnims\\*.kf", folder).c_str(), &data);
			if (search != INVALID_HANDLE_VALUE)
			{
				do
					if (Lower(data.cFileName).find("_blkd_per") != std::string::npos)
						found->second.push_back(data.cFileName);
				while (FindNextFileA(search, &data));
				FindClose(search);
			}
			std::sort(found->second.begin(), found->second.end());	// the same every time, whatever the file system says
		}
		if (found->second.empty())
			return;
		auto Collect = [&](const std::string& tag) {
			std::string end = Lower("_BLKD_" + tag + ".kf");
			for (const std::string& file : found->second)
				if (file.size() > end.size() && Lower(file.substr(file.size() - end.size())) == end)
					files.push_back(file);
		};
		TESRace* race = npc->GetFormRace();
		if (Opt().raceAnims && race && race->GetFullName() && *race->GetFullName())
			Collect(Format("PERRACE_%s_%s", race->GetFullName(), Sex(npc)));
		TESFile* plugin = npc->GetFile(0);
		if (Opt().npcAnims && plugin)
			Collect(Format("PERNPC_%s_%08X", plugin->GetFilename(), npc->GetFormID() & 0xFFFFFF));
	}
	for (const std::string& file : files)
	{
		BSSimpleList<const char*> one;
		one.AddHead(file.c_str());
		animation->AddSpecialAnimations(&one, folder);
	}
}

const char* OBSEHooks::InventoryIdle(const char* folder, const char* name)
{
	if (!bBlockhead.uValue.b || !Opt().inventoryIdles)
		return NULL;
	static char file[MAX_PATH];
	if (GetPrivateProfileStringA("InventoryIdleOverride", name, "", file, sizeof(file), "Data\\OBSE\\Plugins\\Blockhead.ini") < 4)
		return NULL;
	Lock lock(s_lock);
	return Exists(Format("Meshes\\%s\\%s", folder, file)) ? file : NULL;
}

void OBSEHooks::WornModel(BipedAnim* biped, TESForm* item, SInt32 slot)
{
	// Characters are also dressed on the loading thread, for their files to be read ahead. Scripts can't run there, and
	// needn't: the game dresses them again on its own thread before they show.
	if (s_handlers.empty() || s_asking || GetCurrentThreadId() != g_mainThreadID || !bBlockhead.uValue.b || !Opt().equipment)
		return;
	TESObjectREFR* ref = biped->GetRequester();
	TESNPC* npc = ref ? dynamic_cast<TESNPC*>((TESForm*)ref->GetObjectReference()) : NULL;
	TESBipedModelForm* worn = dynamic_cast<TESBipedModelForm*>(item);
	if (!npc || !worn)
		return;
	// Where SetBipedPart put it: a ring in the slot it was told, all else in the first it covers.
	if (slot == BO_NONE || !(worn->FillsBipedSlot(BO_LEFT_RING, false) || worn->FillsBipedSlot(BO_RIGHT_RING, false)))
		for (slot = 0; slot < 16 && !worn->FillsBipedSlot((BIPED_OBJECT)slot, true);)
			slot++;
	if (slot < 0 || slot >= 16 || biped->GetParent((BIPED_OBJECT)slot) != item)
		return;

	TESRace* race = npc->GetFormRace();
	const bool female = npc->GetSex() == SEX_FEMALE;
	double best = -1;
	TESModel* model = NULL;
	s_asking = true;	// a handler that dresses someone isn't asked about it, and may not add or remove handlers
	for (const Handler& handler : s_handlers)
	{
		auto Other = [](UInt32 wanted, TESForm* form) { return wanted && (!form || form->GetFormID() != wanted); };
		if (Other(handler.ref, ref) || Other(handler.npc, npc) || Other(handler.race, race) || Other(handler.item, item))
			continue;
		Script* script = OBLIVION_CAST(LookupFormByID(handler.script), TESForm, Script);
		UInt8 types[256];
		if (!script || UserFunctionManager::GetFunctionParamTypes(script, types) != 4)
			continue;
		InternalFunctionCaller caller(script, ref, NULL);
		caller.SetArgs(4, (void*)item, (void*)(TESForm*)npc, (void*)(TESForm*)race, (void*)(intptr_t)female);
		ScriptToken* answer = UserFunctionManager::Call(std::move(caller));
		ArrayID array = answer && answer->Type() == kTokenType_Array ? answer->GetArray() : 0;
		double priority = 0;
		TESForm* source = NULL;
		if (array && g_ArrayMap.SizeOf(array) == 2 && g_ArrayMap.GetKeyType(array) == kDataType_Numeric &&
			g_ArrayMap.GetElementNumber(array, ArrayKey(0.0), &priority) && g_ArrayMap.GetElementForm(array, ArrayKey(1.0), &source) &&
			source && (source->GetFormType() == item->GetFormType() || !Opt().sameItemType))
		{
			TESBipedModelForm* look = dynamic_cast<TESBipedModelForm*>(source);
			priority = priority < 0 ? 0 : priority > 100 ? 100 : priority;
			TESModel* models = look ? PRIV(look, TESBipedModelForm_bipedModel) : NULL;
			TESModel* candidate = models ? &models[female && models[SEX_FEMALE].GetModelLength() ? SEX_FEMALE : SEX_MALE] : NULL;
			if (candidate && candidate->GetModelLength() && priority >= best)	// of equals the last
			{
				best = priority;
				model = candidate;
			}
		}
		delete answer;
	}
	s_asking = false;
	if (model && biped->GetParent((BIPED_OBJECT)slot) == item)
		biped->GetBipObject((BIPED_OBJECT)slot)->pPart = model;
}

// ---- commands

static TESNPC* Target(TESNPC* npc, TESObjectREFR* thisObj)
{
	return npc || !thisObj ? npc : dynamic_cast<TESNPC*>((TESForm*)thisObj->GetObjectReference());
}

static bool SetAsset(int where, TESNPC* npc, SInt32 part, int type, const char* path)
{
	if (!npc || type < kTexture || type > kBodyTint || !PartName(where, part, type) || strlen(path) < 3)
		return false;
	Lock lock(s_lock);
	if (!Exists(std::string(Root(type)) + path))
		return false;
	s_scriptAssets[AssetKey{ npc->GetFormID(), where, type, part }] = path;
	if (type == kBodyTint)
		BSFaceGenManager::ClearBodyTexturesFromPalette(npc->GetFormID());
	return true;
}

template <int where>
static bool Cmd_SetAssetOverride_Execute(COMMAND_ARGS)
{
	result = 0;
	char path[kMaxMessageLength] = { 0 };
	UInt32 part = 0, type = 0;
	TESNPC* npc = NULL;
	if (ExtractFormatStringArgs(0, path, paramInfo, arg1, opcodeOffset, scriptObj, eventList, SIZEOF_FMT_STRING_PARAMS + 3, &part, &type,
			&npc))
		result = SetAsset(where, Target(npc, thisObj), part, type, path);
	return true;
}

template <int where>
static bool Cmd_GetAssetOverride_Execute(COMMAND_ARGS)
{
	UInt32 part = 0, type = 0;
	TESNPC* npc = NULL;
	std::string path;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &part, &type, &npc) && (npc = Target(npc, thisObj)))
	{
		Lock lock(s_lock);
		auto found = s_scriptAssets.find(AssetKey{ npc->GetFormID(), where, (int)type, (SInt32)part });
		if (found != s_scriptAssets.end())
			path = found->second;
	}
	AssignToStringVar(PASS_COMMAND_ARGS, path.c_str());
	if (IsConsoleMode())
		Console_Print("Override: %s", path.c_str());
	return true;
}

template <int where>
static bool Cmd_ResetAssetOverride_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 part = 0, type = 0;
	TESNPC* npc = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &part, &type, &npc) && (npc = Target(npc, thisObj)))
	{
		Lock lock(s_lock);
		if (s_scriptAssets.erase(AssetKey{ npc->GetFormID(), where, (int)type, (SInt32)part }) && type == kBodyTint)
			BSFaceGenManager::ClearBodyTexturesFromPalette(npc->GetFormID());
	}
	return true;
}

static bool Cmd_GetFaceGenAge_Execute(COMMAND_ARGS)
{
	result = 0;
	TESNPC* npc = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &npc) && (npc = Target(npc, thisObj)) && npc->GetFormRace())
	{
		FaceGenData face;
		npc->GetFaceCoord(face);
		result = BSFaceGenManager::GetFaceCoordAttribute(&face, FANATT_AGE, FANTYPE_GEO);
		if (IsConsoleMode())
			Console_Print("Age: %f", result);
	}
	return true;
}

static bool Cmd_SetFaceGenAge_Execute(COMMAND_ARGS)
{
	result = 0;
	SInt32 age = 0;
	TESNPC* npc = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &age, &npc) && (npc = Target(npc, thisObj)) && npc->GetFormRace())
		npc->SetAge(age < 15 ? 15 : age > 65 ? 65 : age);
	return true;
}

static bool Cmd_RefreshAnimData_Execute(COMMAND_ARGS)
{
	result = 0;
	if (thisObj)
		thisObj->InitAnimation();
	return true;
}

static bool Cmd_SetAgeTextureOverride_Execute(COMMAND_ARGS)
{
	result = 0;
	char path[kMaxMessageLength] = { 0 };
	TESNPC* npc = NULL;
	if (ExtractFormatStringArgs(0, path, paramInfo, arg1, opcodeOffset, scriptObj, eventList, SIZEOF_FMT_STRING_PARAMS + 1, &npc) &&
		(npc = Target(npc, thisObj)) && path[0])
	{
		Lock lock(s_lock);
		s_scriptAges[npc->GetFormID()] = path;
		result = 1;
	}
	return true;
}

static bool Cmd_ResetAgeTextureOverride_Execute(COMMAND_ARGS)
{
	result = 0;
	TESNPC* npc = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &npc) && (npc = Target(npc, thisObj)))
	{
		Lock lock(s_lock);
		s_scriptAges.erase(npc->GetFormID());
	}
	return true;
}

static bool Cmd_ToggleAnimOverride_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 on = 0;
	TESNPC* npc = NULL;
	if (ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &on, &npc) && (npc = Target(npc, thisObj)))
	{
		Lock lock(s_lock);
		if (on)
			s_noAnims.erase(npc->GetFormID());
		else
			s_noAnims.insert(npc->GetFormID());
	}
	return true;
}

static bool Cmd_RegisterEquipmentOverrideHandler_Execute(COMMAND_ARGS)
{
	result = 0;
	TESForm *script = NULL, *item = NULL;
	TESObjectREFR* ref = NULL;
	TESNPC* npc = NULL;
	TESRace* race = NULL;
	g_allowNullForms = true;	// a filter that isn't wanted
	const bool read = ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &script, &ref, &npc, &race, &item);
	g_allowNullForms = false;
	if (!read)
		return true;
	Script* function = OBLIVION_CAST(script, TESForm, Script);
	if (!function || s_asking || !PluginAPI::IsUserFunction(function))
		return true;
	auto ID = [](TESForm* form) { return form ? form->GetFormID() : 0; };
	s_handlers.push_back(Handler{ s_nextHandler, ID(function), ID(ref), ID(npc), ID(race), ID(item) });
	result = s_nextHandler++;
	return true;
}

static bool Cmd_UnregisterEquipmentOverrideHandler_Execute(COMMAND_ARGS)
{
	result = 0;
	UInt32 id = 0;
	if (!ExtractArgsEx(paramInfo, arg1, opcodeOffset, scriptObj, eventList, &id) || s_asking)
		return true;
	auto found = std::find_if(s_handlers.begin(), s_handlers.end(), [&](const Handler& handler) { return handler.id == id; });
	if (found != s_handlers.end())
	{
		s_handlers.erase(found);
		result = 1;
	}
	return true;
}

static ParamInfo kParams_SetAsset[SIZEOF_FMT_STRING_PARAMS + 3] = { FORMAT_STRING_PARAMS, { "part", kParamType_Integer, 0 },
	{ "asset type", kParamType_Integer, 0 }, { "npc", kParamType_NPC, 1 } };
static ParamInfo kParams_Asset[3] = { { "part", kParamType_Integer, 0 }, { "asset type", kParamType_Integer, 0 }, { "npc", kParamType_NPC, 1 } };
static ParamInfo kParams_NPC[1] = { { "npc", kParamType_NPC, 1 } };
static ParamInfo kParams_IntNPC[2] = { { "value", kParamType_Integer, 0 }, { "npc", kParamType_NPC, 1 } };
static ParamInfo kParams_OptionalInt[1] = { { "int", kParamType_Integer, 1 } };
static ParamInfo kParams_SetAge[SIZEOF_FMT_STRING_PARAMS + 1] = { FORMAT_STRING_PARAMS, { "npc", kParamType_NPC, 1 } };
static ParamInfo kParams_RegisterHandler[5] = { { "handler script", kParamType_InventoryObject, 0 }, { "ref", kParamType_Actor, 1 },
	{ "npc", kParamType_NPC, 1 }, { "race", kParamType_Race, 1 }, { "item", kParamType_InventoryObject, 1 } };
static ParamInfo kParams_HandlerID[1] = { { "handler id", kParamType_Integer, 0 } };

static void MessageHandler(OBSEMessagingInterface::Message* message)
{
	if (message->type == OBSEMessagingInterface::kMessage_PreLoadGame || message->type == OBSEMessagingInterface::kMessage_ExitToMainMenu)
		ForgetScripts();
}

static bool Blockhead_Query(const OBSEInterface* obse, PluginInfo* info)
{
	info->infoVersion = PluginInfo::kInfoVersion;
	info->name = "Blockhead";
	info->version = 0x0B014C55;	// what 11.1 says
	return true;
}

static bool Blockhead_Load(const OBSEInterface* obse)
{
#define COMMAND(name, help, needsRef, params, execute) \
	{ name, "", 0, help, needsRef, sizeof(params) / sizeof(params[0]), params, execute, Cmd_Default_Parse, NULL, 0 }
	static CommandInfo commands[] = {	// in the plugin's order, which gives the opcodes
		COMMAND("SetBodyAssetOverride", "replaces a file of an NPC's body", 0, kParams_SetAsset, Cmd_SetAssetOverride_Execute<kBody>),
		COMMAND("GetBodyAssetOverride", "returns the file set for an NPC's body", 0, kParams_Asset, Cmd_GetAssetOverride_Execute<kBody>),
		COMMAND("ResetBodyAssetOverride", "takes back SetBodyAssetOverride", 0, kParams_Asset, Cmd_ResetAssetOverride_Execute<kBody>),
		COMMAND("GetFaceGenAge", "returns the age of an NPC's face", 0, kParams_NPC, Cmd_GetFaceGenAge_Execute),
		COMMAND("SetFaceGenAge", "sets the age of an NPC's face", 0, kParams_IntNPC, Cmd_SetFaceGenAge_Execute),
		COMMAND("SetHeadAssetOverride", "replaces a file of an NPC's head", 0, kParams_SetAsset, Cmd_SetAssetOverride_Execute<kHead>),
		COMMAND("GetHeadAssetOverride", "returns the file set for an NPC's head", 0, kParams_Asset, Cmd_GetAssetOverride_Execute<kHead>),
		COMMAND("ResetHeadAssetOverride", "takes back SetHeadAssetOverride", 0, kParams_Asset, Cmd_ResetAssetOverride_Execute<kHead>),
		COMMAND("RefreshAnimData", "loads the animations of the calling reference again", 1, kParams_OptionalInt, Cmd_RefreshAnimData_Execute),
		COMMAND("SetAgeTextureOverride", "sets the path of an NPC's age textures", 0, kParams_SetAge, Cmd_SetAgeTextureOverride_Execute),
		COMMAND("ResetAgeTextureOverride", "takes back SetAgeTextureOverride", 0, kParams_NPC, Cmd_ResetAgeTextureOverride_Execute),
		COMMAND("ToggleAnimOverride", "turns an NPC's replaced animations on or off", 0, kParams_IntNPC, Cmd_ToggleAnimOverride_Execute),
		COMMAND("RegisterEquipmentOverrideHandler", "sets a function that chooses the look of worn items", 0, kParams_RegisterHandler,
			Cmd_RegisterEquipmentOverrideHandler_Execute),
		COMMAND("UnregisterEquipmentOverrideHandler", "takes back RegisterEquipmentOverrideHandler", 0, kParams_HandlerID,
			Cmd_UnregisterEquipmentOverrideHandler_Execute),
	};
#undef COMMAND
	obse->SetOpcodeBase(0x27F0);
	for (CommandInfo& command : commands)
	{
		if (command.execute == Cmd_GetAssetOverride_Execute<kBody> || command.execute == Cmd_GetAssetOverride_Execute<kHead>)
			obse->RegisterTypedCommand(&command, kRetnType_String);
		else
			obse->RegisterCommand(&command);
	}
	if (auto* messaging = static_cast<OBSEMessagingInterface*>(obse->QueryInterface(kInterface_Messaging)))
		messaging->RegisterListener(obse->GetPluginHandle(), "OBSE", MessageHandler);
	if (auto* saves = static_cast<OBSESerializationInterface*>(obse->QueryInterface(kInterface_Serialization)))
		saves->SetNewGameCallback(obse->GetPluginHandle(), [](void*) { ForgetScripts(); });
	return true;
}

OBSE_REGISTER_EXTENSION(Blockhead_Query, Blockhead_Load);
