// OBSE's game API on the decomp: the retail function pointers and globals become direct calls.
#pragma once

#include "OBSE/obse_prefix.h"
#include "OBSE/CommandTable.h"
#include "OBSE/Utilities.h"
#include "OBSE/GameForms.h"

class TESForm;
class TESObjectREFR;
class Script;
class TESGlobal;
class FormatStringArgs;
class ScriptRunner;

#define EDITOR_SPECIFIC(X)
#define RUNTIME_SPECIFIC(X) X

const UInt32 kMaxSavedIPStack = 20;	// twice the supposed limit

struct SavedIPInfo
{
	UInt32	ip;
	UInt32	stackDepth;
	UInt32	stack[kMaxSavedIPStack];
};

// The if stack of the runner executing the current line, and the delta added to its next line offset. OBSE
// reached these through the runner's registers and stack.
class ScriptExecutionState
{
public:
	static ScriptExecutionState* Get();	// null when no script line is executing

	void	Save(SavedIPInfo* info);
	void	Restore(const SavedIPInfo* info);
	void	AddDataDelta(SInt32 delta);

	ScriptRunner* runner;
};

// OBSE's ScriptEventList event masks (the game's script event flags, see Script::SetActionFlag)
namespace ScriptEventMask
{
	enum
	{
		kEvent_OnAdd			= 0x00000001,
		kEvent_OnEquip			= 0x00000002,
		kEvent_OnActorEquip		= kEvent_OnEquip,	// presumably the game checks the type of the object
		kEvent_OnDrop			= 0x00000004,
		kEvent_OnUnequip		= 0x00000008,
		kEvent_OnActorUnequip	= kEvent_OnUnequip,
		kEvent_OnDeath			= 0x00000010,
		kEvent_OnMurder			= 0x00000020,
		kEvent_OnKnockout		= 0x00000040,
		kEvent_OnHit			= 0x00000080,
		kEvent_OnHitWith		= 0x00000100,		// TESObjectWEAP*
		kEvent_OnPackageStart	= 0x00000200,
		kEvent_OnPackageDone	= 0x00000400,
		kEvent_OnPackageChange	= 0x00000800,
		kEvent_OnLoad			= 0x00001000,
		kEvent_OnMagicEffectHit = 0x00002000,		// EffectSetting*
		kEvent_OnSell			= 0x00004000,
		kEvent_OnStartCombat	= 0x00008000,

		kEvent_OnAlarm_Steal	= 0x00010000,		// crime type 0
		kEvent_OnAlarm_Pickpocket=0x00020000,		// crime type 1
		kEvent_OnAlarm_Trespass = 0x00040000,		// crime type 2
		kEvent_OnAlarm_Attack	= 0x00080000,		// crime type 3
		kEvent_OnAlarm_Murder	= 0x00100000,		// crime type 4

		kEvent_OnTrigger		= 0x10000000,
		kEvent_OnTriggerActor	= 0x20000000,
		kEvent_OnTriggerMob		= 0x40000000,
		kEvent_OnReset			= 0x80000000
	};
}

ScriptEventList* EventListFromForm(TESForm* form);

void Console_Print(const char* fmt, ...);

// the game's ExtractArgs; arguments compiled by OBSE's parser are handled inside it
template <typename... T>
inline bool ExtractArgs(const ParamInfo* paramInfo, const char* scriptData, UInt32& offset, TESObjectREFR* thisObj,
	TESObjectREFR* contObj, Script* scriptObj, ScriptEventList* eventList, T... args)
{
	return Script::ParseParameters(paramInfo, scriptData, offset, thisObj, contObj, scriptObj, eventList, args...);
}

// OBSE's own extractor: forms stay forms, strings resolve $vars, OBSE param types are accepted
bool ExtractArgsEx(const ParamInfo* paramInfo, const char* scriptData, UInt32& scriptDataOffset, Script* scriptObj, ScriptEventList* eventList, ...);
extern bool g_allowNullForms;	// set around ExtractArgsEx: an empty reference is an argument like others, not the end
bool ExtractFormatStringArgs(UInt32 fmtStringPos, char* buffer, const ParamInfo* paramInfo, const char* scriptDataIn, UInt32& scriptDataOffset,
	Script* scriptObj, ScriptEventList* eventList, UInt32 maxParams, ...);

bool ExtractSetStatementVar(Script* script, ScriptEventList* eventList, const char* scriptDataIn, double* outVarData, UInt8* outModIndex = NULL);
bool ExtractFormattedString(FormatStringArgs& args, char* buffer);

struct OBSEStringVarInterface;
void RegisterStringVarInterface(OBSEStringVarInterface* intfc);

TESForm* LookupFormByID(UInt32 id);
// OBSE's TESForm::TryGetREFRParent and IsReference; null-safe
TESForm* TryGetREFRParent(TESForm* form);	// a reference's base object, else the form itself
bool IsReferenceForm(TESForm* form);
#include "SDK/BSMemory/MemoryHeap.h"	// FormHeap_Allocate, FormHeap_Free

bool QueueUIMessage(const char* string, UInt32 unk1, UInt32 unk2, float duration);
const UInt32 kMaxMessageLength = 0x4000;

bool IsConsoleMode();
bool IsConsoleOpen();

const char* GetFullName(TESForm* baseForm);

const char* GetActorValueString(UInt32 actorValue);
UInt32 GetActorValueForString(const char* strActorVal, bool bForScript = false);
bool IsValidActorValue(UInt32 actorValue);

UInt32 SafeModUInt32(UInt32 originalVal, float modBy);
float SafeChangeFloat(float originalVal, float changeVal, bool bMod, bool bNegativeAllowed);

bool SCRIPT_ASSERT(bool expr, Script* script, const char* errorMsg, ...);

// OBSE format strings can take their args from sources other than script data.
class FormatStringArgs
{
public:
	enum argType {
		kArgType_Float,
		kArgType_Form		// TESForm*
	};

	virtual ~FormatStringArgs() {}
	virtual bool Arg(argType asType, void* outResult) = 0;	// retrieve next arg
	virtual bool SkipArgs(UInt32 numToSkip) = 0;			// skip specified # of args
	virtual bool HasMoreArgs() = 0;
	virtual std::string GetFormatString() = 0;				// return format string
};

// concrete class used for extracting script args
class ScriptFormatStringArgs : public FormatStringArgs
{
public:
	virtual bool Arg(argType asType, void* outResult);
	virtual bool SkipArgs(UInt32 numToSkip);
	virtual bool HasMoreArgs();
	virtual std::string GetFormatString();

	ScriptFormatStringArgs(UInt32 _numArgs, UInt8* _scriptData, Script* _scriptObj, ScriptEventList* _eventList);
	UInt32 GetNumArgs();
	UInt8* GetScriptData();

private:
	UInt32			numArgs;
	UInt8			* scriptData;
	Script			* scriptObj;
	ScriptEventList	* eventList;
	std::string fmtString;
};

void ShowCompilerError(ScriptLineBuffer* lineBuf, const char* fmt, ...);

// OBSE's DataHandler mod queries: load-order index <-> file name
UInt32 GetActiveModCount();
const char* GetNthModName(UInt32 modIndex);	// "" if no file has that index
UInt8 GetModIndexByName(const char* name);	// 0xFF if not loaded
const char* GetModName(UInt8 modIndex);		// "Unknown" if no file has that index

Script* GetCurrentExecutingScript(void);
ScriptEventList* GetCurrentExecutingScriptEventList(void);
