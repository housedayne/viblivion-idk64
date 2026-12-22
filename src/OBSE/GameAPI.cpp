#include "OBSE/obse_prefix.h"
#include "OBSE/GameAPI.h"
#include "OBSE/Script.h"
#include "OBSE/GameForms.h"
#include "OBSE/GameObjects.h"
#include "OBSE/GameData.h"
#include "OBSE/StringVar.h"
#include "OBSE/Hooks_Script.h"
#include "OBSE/ScriptUtils.h"
#include "OBSE/Hooks.h"
#include "OBSE/ThreadLocal.h"
#include "Oblivion/Interface/Interface.h"
#include "TESShared/TESScriptRunManager.h"
#include "TESShared/ActorValue.h"
#include "TESShared/TESScriptShared.h"
#include "OBSE/GameActorValues.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESNPC.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include <cstdarg>
#include <cfloat>
#include <climits>
#include <cctype>
#include <set>

static OBSEStringVarInterface* s_StringVarInterface = NULL;

void Console_Print(const char* fmt, ...)
{
	char buf[0x400];
	va_list args;
	va_start(args, fmt);
	vsnprintf(buf, sizeof(buf) - 1, fmt, args);
	buf[sizeof(buf) - 1] = 0;
	va_end(args);
	Interface::PrintLine("%s", buf);
}

// the console is running the current script (OBSE read the game's console-mode flag)
bool IsConsoleMode()
{
	return Script::IsSystemOutput();
}

bool IsConsoleOpen()
{
	return Interface::IsConsoleVisible();
}

TESForm* LookupFormByID(UInt32 id)
{
	return TESForm::GetFormByNumericID(id);
}

TESForm* TryGetREFRParent(TESForm* form)
{
	TESObjectREFR* refr = OBLIVION_CAST(form, TESForm, TESObjectREFR);
	return refr ? (TESForm*)refr->GetObjectReference() : form;
}

bool IsReferenceForm(TESForm* form)
{
	return form && TESObjectREFR::IsReferenceFormType(form->GetFormType());
}

bool QueueUIMessage(const char* string, UInt32 unk1, UInt32 unk2, float duration)
{
	return Interface::ShowText(string, 0, unk2, duration);
}

ScriptEventList* EventListFromForm(TESForm* form)
{
	ScriptEventList* eventList = NULL;
	TESObjectREFR* refr = OBLIVION_CAST(form, TESForm, TESObjectREFR);
	if (refr)
		eventList = refr->GetScriptVariables();
	else
	{
		TESQuest* quest = OBLIVION_CAST(form, TESForm, TESQuest);
		if (quest)
			eventList = quest->GetScriptLocals();
	}

	return eventList;
}

static ScriptExecutionState s_state;

ScriptExecutionState* ScriptExecutionState::Get()
{
	s_state.runner = ScriptRunner::GetActive();
	return s_state.runner ? &s_state : NULL;
}

void ScriptExecutionState::Save(SavedIPInfo* info)
{
	info->stackDepth = *runner->GetIfDepth();
	if (info->stackDepth + 1 > kMaxSavedIPStack || info->stackDepth >= 10)
		info->stackDepth = 9;
	for (UInt32 i = 0; i <= info->stackDepth; i++)
		info->stack[i] = runner->GetIfStack()[i];
}

void ScriptExecutionState::Restore(const SavedIPInfo* info)
{
	*runner->GetIfDepth() = info->stackDepth;
	for (UInt32 i = 0; i <= info->stackDepth && i < 10; i++)
		runner->GetIfStack()[i] = info->stack[i];
}

void ScriptExecutionState::AddDataDelta(SInt32 delta)
{
	runner->AddDataDelta(delta);
}

// the 'set' statement being evaluated (see OBSEHooks::SetTarget)
static OBSEHooks::SetTarget* s_setTarget;

OBSEHooks::SetTarget::SetTarget(TESForm* apGlobal, ScriptLocals* apLocals, UInt32 auiVarID, Script* apScript)
	: pGlobal(apGlobal), pLocals(apLocals), uiVarID(auiVarID), pScript(apScript), pPrev(s_setTarget)
{
	ThreadLocalData* tls = ThreadLocalData::TryGet();
	pRunner = ScriptRunner::GetActive();
	pEvaluator = tls ? tls->expressionEvaluator : NULL;
	s_setTarget = this;
}

OBSEHooks::SetTarget::~SetTarget()
{
	s_setTarget = pPrev;
}

OBSEHooks::SetTarget* OBSEHooks::SetTarget::Current()
{
	return s_setTarget;
}

const char * GetFullName(TESForm * baseForm)
{
	if (baseForm)
	{
		TESObjectREFR* refr = OBLIVION_CAST(baseForm, TESForm, TESObjectREFR);
		if (refr && refr->GetObjectReference())
			baseForm = (TESForm*)refr->GetObjectReference();
		const char* name = TESFullName::GetFullName(baseForm);
		if (name && name[0])
			return name;
	}

	return "<no name>";
}

// form ID held in a ref variable (low dword of the double)
static UInt32 RefIDFromVar(const SCRIPT_LOCAL* var)
{
	UInt32 refID = 0;
	Script::GetNumericIDFromDouble(refID, var->fValue);
	return refID;
}

ScriptEventList* ResolveExternalVar(ScriptEventList* in_EventList, Script* in_Script, UInt8* &scriptData)
{
	ScriptEventList* refEventList = NULL;
	UInt16 varIdx = *((UInt16*)++scriptData);
	scriptData += 2;

	Script::RefVariable* refVar = in_Script->GetReferencedObject(varIdx, in_EventList);
	if (refVar && refVar->pForm)
		refEventList = EventListFromForm(refVar->pForm);

	return refEventList;
}

TESGlobal* ResolveGlobalVar(ScriptEventList* in_EventList, Script* in_Script, UInt8* &scriptData)
{
	TESGlobal* global = NULL;
	UInt16 varIdx = *((UInt16*)++scriptData);
	scriptData += 2;

	Script::RefVariable* globalRef = in_Script->GetVariable(varIdx);
	if (globalRef)
		global = OBLIVION_CAST(globalRef->pForm, TESForm, TESGlobal);

	return global;
}

static bool ExtractFloat(double& out, UInt8* &scriptData, Script* scriptObj, ScriptEventList* eventList)
{
	//extracts one float arg

	bool ret = false;
	if (*scriptData == 'r')		//reference to var in another script
	{
		eventList = ResolveExternalVar(eventList, scriptObj, scriptData);
		if (!eventList)			//couldn't resolve script ref
			return false;
	}

	switch (*scriptData)
	{
	case 'G':		//global var
	{
		TESGlobal* global = ResolveGlobalVar(eventList, scriptObj, scriptData);
		if (global)
		{
			out = global->GetValue();
			ret = true;
		}
		break;
	}
	case 'z':		//literal double
	{
		memcpy(&out, ++scriptData, sizeof(double));
		scriptData += sizeof(double);
		ret = true;
		break;
	}
	case 'f':
	case 's':		//local var
	{
		UInt16 varIdx = *((UInt16*)++scriptData);
		scriptData += 2;
		SCRIPT_LOCAL* var = eventList->GetVariable(varIdx);
		if (var)
		{
			out = var->fValue;
			ret = true;
		}
		break;
	}
	}
	return ret;
}

TESForm* ExtractFormFromFloat(UInt8* &scriptData, Script* scriptObj, ScriptEventList* eventList)
{
	TESForm* outForm = NULL;
	if (*scriptData == 'r')		//doesn't work as intended yet so refs must be local vars
	{
		eventList = ResolveExternalVar(eventList, scriptObj, scriptData);
		if (!eventList)
			return NULL;
	}

	UInt16 varIdx = *(UInt16*)++scriptData;
	scriptData += 2;

	SCRIPT_LOCAL* var = eventList->GetVariable(varIdx);
	if (var)
		outForm = LookupFormByID(RefIDFromVar(var));

	return outForm;
}

TESForm* ResolveForm(UInt8* &scriptData, Script* scriptObj, ScriptEventList* eventList)
{
	TESForm* outForm = NULL;
	char argType = *scriptData;
	UInt16	varIdx = *((UInt16 *)(scriptData+1));

	switch (argType)
	{
	case 'r':
		{
			Script::RefVariable* var = scriptObj->GetReferencedObject(varIdx, eventList);
			if (var)
			{
				outForm = var->pForm;
				scriptData += 3;
			}
		}
		break;
	case 'f':
			outForm = ExtractFormFromFloat(scriptData, scriptObj, eventList);
			break;
	}
	return outForm;
}

static const char* StringFromStringVar(UInt32 strID)
{
	StringVar* strVar = g_StringMap.Get(strID);
	return strVar ? std::get<0>(strVar->GetCString()) : "";
}

static const char* ResolveStringArgument(ScriptEventList* eventList, const char* stringArg)
{
	const char* result = stringArg;

	if (stringArg && stringArg[0] == '$' && eventList && eventList->m_pMasterScript)
	{
		Script::VariableInfo* varInfo = eventList->m_pMasterScript->GetVariableByName(stringArg + 1);
		if (varInfo)
		{
			SCRIPT_LOCAL* var = eventList->GetVariable(varInfo->data.uiID);
			if (var)
				result = StringFromStringVar(var->fValue);
		}
	}

	return result;
}

// Script::ParseParameters, string args: "$var" is replaced by the string_var's text (OBSE's ExtractStringHook)
void OBSEHooks::ResolveStringArg(char* dest, UInt32 dataLen, ScriptLocals* eventList)
{
	if (dataLen && dest[0] == '$' && eventList && eventList->m_pMasterScript)
	{
		// local var or quest var?
		std::string varname(dest + 1);
		std::string::size_type dotPos = varname.find('.');
		if (dotPos != std::string::npos)
		{
			// quest var: look up the quest and its event list
			TESForm* form = TESForm::GetFormByEditorID(varname.substr(0, dotPos).c_str());
			TESQuest* quest = OBLIVION_CAST(form, TESForm, TESQuest);
			if (quest && quest->GetScriptLocals())
			{
				eventList = quest->GetScriptLocals();
				varname.erase(0, dotPos + 1);
			}
		}

		Script::VariableInfo* varInfo = eventList->m_pMasterScript ? eventList->m_pMasterScript->GetVariableByName(varname.c_str()) : NULL;
		if (varInfo)
		{
			SCRIPT_LOCAL* var = eventList->GetVariable(varInfo->data.uiID);
			if (var)
			{
				StringVar* strVar = g_StringMap.Get(var->fValue);
				if (strVar)
				{
					auto [string, len] = strVar->GetCString();
					if (len < 0x100)	// the game's string buffers are 0x200 bytes
						strcpy_s(dest, len + 1, string);
				}
			}
		}
	}
	else if (dataLen == 2 && dest[0] == '%' && toupper(dest[1]) == 'E')	// "%e" becomes an empty string
		dest[0] = 0;
}

bool g_allowNullForms = false;

static bool v_ExtractArgsEx(SInt16 numArgs, const ParamInfo * paramInfo, UInt8* &scriptData, Script * scriptObj, ScriptEventList * eventList, va_list args)
{
#if OBSE_CORE
	if (numArgs < 0) {
		UInt32 opcodeOffset = 0;
		if (ExtractArgsOverride::ExtractArgs(paramInfo, scriptData, scriptObj, eventList, opcodeOffset, args, false, numArgs)) {
			scriptData += opcodeOffset;
			return true;
		}
		else {
			DEBUG_PRINT("v_ExtractArgsEx returns false");
			return false;
		}
	}
#endif

	for(UInt32 i = 0; i < numArgs; i++)
	{
		const ParamInfo	* info = &paramInfo[i];

		//DEBUG_PRINT("ParamType: %d Type: %d Param: %s scriptData: %08x", info->eParamType, *scriptData, info->pParamName, scriptData);

		switch(info->eParamType)
		{
			case kParamType_String:
			{
				char	* out = va_arg(args, char *);

				UInt16	len = *((UInt16 *)scriptData);
				scriptData += 2;

				memcpy(out, scriptData, len);
				scriptData += len;

				out[len] = 0;

				const char* resolved = ResolveStringArgument(eventList, out);
				if (resolved != out)
				{
					UInt32 resolvedLen = strlen(resolved);
					memcpy(out, resolved, resolvedLen);
					out[resolvedLen] = 0;
				}
			}
			break;

			case kParamType_Integer:
			{
				UInt32	* out = va_arg(args, UInt32 *);
				UInt8   type = *scriptData;
				switch(type)
				{
					case 0x6E: // "n"
						*out = *((UInt32 *)++scriptData);
						scriptData += sizeof(UInt32);
						break;
					case 0x7A: // "z"
						*out = *((double *)++scriptData);
						scriptData += sizeof(double);
						break;
					case 0x66: // "f"
					case 0x72: // "r"
					case 0x73: // "s"
					case 0x47: // "G"
					{
						double data = 0;
						if (ExtractFloat(data, scriptData, scriptObj, eventList))
							*out = data;
						else
							return false;

						break;
					}

					default:
						return false;
				}
			}
			break;

			case kParamType_Float:
			{
				float	* out = va_arg(args, float *);
				UInt8	type = *scriptData;
				switch(type)
				{
					case 0x7A: // "z"
						*out = *((double *)++scriptData);
						scriptData += sizeof(double);
						break;

					case 0x72: // "r"
					case 0x66: // "f"
					case 0x73: // "s"
					case 0x47: // "G"
					{
						double data = 0;
						if (ExtractFloat(data, scriptData, scriptObj, eventList))
							*out = data;
						else
							return false;

						break;
					}

					default:
						return false;
				}
			}
			break;

			case kParamType_InventoryObject:
			case kParamType_ObjectRef:
			case kParamType_Actor:
			case kParamType_SpellItem:
			case kParamType_Cell:
			case kParamType_MagicItem:
			case kParamType_Sound:
			case kParamType_Topic:
			case kParamType_Quest:
			case kParamType_Race:
			case kParamType_Class:
			case kParamType_Faction:
			case kParamType_Global:
			case kParamType_Furniture:
			case kParamType_TESObject:
			case kParamType_MapMarker:
			case kParamType_ActorBase:
			case kParamType_Container:
			case kParamType_WorldSpace:
			case kParamType_AIPackage:
			case kParamType_CombatStyle:
			case kParamType_MagicEffect:
			case kParamType_Birthsign:
			case kParamType_WeatherID:
			case kParamType_NPC:
			case kParamType_Owner:
			case kParamType_EffectShader:
			case kParamType_Climate:
			{
				TESForm	** out = va_arg(args, TESForm **);
				TESForm* form = ResolveForm(scriptData, scriptObj, eventList);
				if (!form && !g_allowNullForms)
					return false;

				*out = form;
			}
			break;

			case kParamType_ActorValue:
			case kParamType_AnimationGroup:
			case kParamType_Sex:
			case kParamType_CrimeType:
			{
				UInt32	* out = va_arg(args, UInt32 *);

				*out = *((UInt16 *)scriptData);
				scriptData += 2;
			}
			break;

			default:
				_MESSAGE("Unhandled type encountered. Arg #%d numArgs = %d paramType = %d paramStr = %s",
					i, numArgs, info->eParamType, info->pParamName);
				HALT("unhandled type");
				break;
		}
	}

	return true;
}

// display names come from ActorValue (game settings); script names from the compiler's table
const char* GetActorValueString(UInt32 actorValue)
{
	const char* name = 0;
	if (actorValue < kActorVal_OblivionMax)
		name = ActorValue::GetActorValueName((ActorValue::Index)actorValue);

	if (!name)
		name = "unknown";

	return name;
}

UInt32 GetActorValueForScript(const char* avStr)
{
	for (UInt32 i = 0; i < kActorVal_OblivionMax; i++) {
		if (actorValueNames[i] && !_stricmp(avStr, actorValueNames[i])) {
			return i;
		}
	}

	return kActorVal_NoActorValue;
}

UInt32 GetActorValueForString(const char* strActorVal, bool bForScript)
{
	if (bForScript)
		return GetActorValueForScript(strActorVal);

	for (UInt32 n = 0; n < kActorVal_OblivionMax; n++) {
		const char* name = ActorValue::GetActorValueName((ActorValue::Index)n);
		if (name && _stricmp(strActorVal, name) == 0)
			return n;
	}
	return kActorVal_NoActorValue;
}

bool IsValidActorValue(UInt32 actorValue)
{
	return actorValue < kActorVal_OblivionMax;
}

UInt32 SafeModUInt32(UInt32 originalVal, float modBy) {
	double val = originalVal;
	val += modBy;
	if (val > ULONG_MAX)	{return ULONG_MAX;}
	else if (val < 0)		{return 0;}
	else					{return (UInt32) val;}
}

float SafeChangeFloat(float originalVal, float changeVal, bool bMod, bool bNegativeAllowed) {
	double val = (bMod) ? originalVal : changeVal;
	if (bMod) { val+= changeVal; }
	if (val > FLT_MAX)			{return FLT_MAX;}
	else if (val >= 0)			{return (float) val;}
	else if (!bNegativeAllowed) { return 0;}
	else if (val > FLT_MIN)		{return (float) val;}
	else						{ return FLT_MIN; }
}


static void ConvertLiteralPercents(std::string* str)
{
	UInt32 idx = 0;
	while ((idx = str->find('%', idx)) != -1)
	{
		str->insert(idx, "%");
		idx += 2;
	}
}

static void SkipArgs(UInt8* &scriptData)
{
	switch (*scriptData)
	{
	case 'z':
		scriptData += sizeof(double) + 1;
		break;
	case 'r':
		scriptData += 6;
		break;
	default:
		scriptData += 3;
		break;
	}
}

static void OmitFormatStringArgs(std::string str, FormatStringArgs& args)
{
	//skip any args omitted by the %{ specifier
	UInt32 strIdx = 0;
	while ((strIdx = str.find('%', strIdx)) != -1 && args.HasMoreArgs())
	{
		switch(str[++strIdx])
		{
		case '%':
		case 'q':
		case 'Q':
		case 'r':
		case 'R':
			break;
		case 'c':
		case 'C':
			args.SkipArgs(2);
			break;
		default:
			args.SkipArgs(1);
		}
		strIdx++;
	}
}

void RegisterStringVarInterface(OBSEStringVarInterface* intfc)
{
	s_StringVarInterface = intfc;
}

bool ExtractFormattedString(FormatStringArgs& args, char* buffer)
{
	//extracts args based on format string, prints formatted string to buffer
	static const int maxArgs = 20;
	double f[maxArgs] = {0.0};
	UInt32 argIdx = 0;

	std::string fmtString = args.GetFormatString();
	UInt32 strIdx = 0;

	//extract args
	while ((strIdx = fmtString.find('%', strIdx)) != -1)
	{
		char argType = fmtString.at(strIdx+1);
		switch (argType)
		{
		case '%':										//literal %
			strIdx += 2;
			break;
		case 'z':
		case 'Z':										//string variable
			{
				fmtString.erase(strIdx, 2);
				double strID = 0;
				if (!args.Arg(args.kArgType_Float, &strID))
					return false;

				const char* toInsert = StringFromStringVar(strID);

				if (toInsert && toInsert[0])
					fmtString.insert(strIdx, toInsert);
			}
			break;
		case 'r':										//newline
		case 'R':
			fmtString.erase(strIdx, 2);
			fmtString.insert(strIdx, "\n");
			break;
		case 'e':
		case 'E':										//workaround for CS not accepting empty strings
			fmtString.erase(strIdx, 2);
			break;
		case 'B':										// toggle blue text on, console only
			fmtString.erase(strIdx, 2);
			fmtString.insert(strIdx, "\2");
			break;
		case 'b':										// toggle blue text off, console only
			fmtString.erase(strIdx, 2);
			fmtString.insert(strIdx, "\3");
			break;
		case 'a':
		case 'A':										//character specified by ASCII code
			{
				fmtString.erase(strIdx, 2);
				double fCharCode = 0;
				if (args.Arg(args.kArgType_Float, &fCharCode))
					fmtString.insert(strIdx, 1, (char)fCharCode);
				else
					return false;
			}
			break;
		case 'n':										// name of obj/ref
		case 'N':
			{
				fmtString.erase(strIdx, 2);
				TESForm* form = NULL;
				if (!args.Arg(args.kArgType_Form, &form))
					return false;

				std::string strName(GetFullName(form));
				ConvertLiteralPercents(&strName);
				fmtString.insert(strIdx, strName);
				strIdx += strName.length();
			}
			break;
		case 'i':											//formID
		case 'I':
			{
				fmtString.erase(strIdx, 2);
				TESForm* form = NULL;
				if (!(args.Arg(args.kArgType_Form, &form)))
					return false;
				else if (!form)
					fmtString.insert(strIdx, "00000000");
				else
				{
					char formID[9];
					sprintf_s(formID, 9, "%08X", form->GetFormID());
					fmtString.insert(strIdx, formID);
				}
			}
			break;
		case 'c':											//named component of another object
		case 'C':											//2 args - object and index
			{
				TESForm* form = NULL;
				if (!args.Arg(args.kArgType_Form, &form))
					return false;

				fmtString.erase(strIdx, 2);
				if (!form)
					fmtString.insert(strIdx, "NULL");
				else
				{
					double objIdx = 0;
					if (!args.Arg(args.kArgType_Float, &objIdx))
						return false;
					else
					{
						std::string strName("unknown");
						// effect items of spells, enchantments, ingredients, potions and sigil stones; faction ranks
						EffectItemList* effects = OBLIVION_CAST(form, TESForm, MagicItem);
						if (!effects)
							effects = OBLIVION_CAST(form, TESForm, TESSigilStone);
						TESFaction* fact = OBLIVION_CAST(form, TESForm, TESFaction);
						if (effects)
						{
							EffectItem* effItem = effects->GetEffectItem((SInt32)objIdx);
							if (effItem && effItem->GetEffectSetting())
								strName = GetFullName(effItem->GetEffectSetting());
						}
						else if (fact)
						{
							const char* rankName = fact->GetRankName((SInt32)objIdx, SEX_MALE);
							strName = rankName ? rankName : "";
						}
						ConvertLiteralPercents(&strName);
						fmtString.insert(strIdx, strName);
						strIdx += strName.length();
					}
				}
				}
				break;
		case 'k':
		case 'K':											//DX code
			{
				double keycode = 0;
				fmtString.erase(strIdx, 2);
				if (!args.Arg(args.kArgType_Float, &keycode))
					return false;

				const char* desc = GetDXDescription(keycode);
				fmtString.insert(strIdx, desc);
			}
			break;
		case 'v':
		case 'V':											//actor value
			{
				double actorVal = kActorVal_OblivionMax;
				fmtString.erase(strIdx, 2);
				if (!args.Arg(args.kArgType_Float, &actorVal))
					return false;

				std::string valStr(GetActorValueString(actorVal));
				if (valStr.length())
				{
					for (UInt32 idx = 1; idx < valStr.length(); idx++)
						if (isupper(valStr[idx]))
						{								//insert spaces to make names more presentable
							valStr.insert(idx, " ");
							idx += 2;
						}
				}
				fmtString.insert(strIdx, valStr);
			}
			break;
		case 'p':
		case 'P':											//pronouns
			{
				fmtString.erase(strIdx, 2);
				char pronounType = fmtString[strIdx];
				fmtString.erase(strIdx, 1);
				TESForm* form = NULL;
				if (!args.Arg(args.kArgType_Form, &form))
					return false;

				if (!form)
					fmtString.insert(strIdx, "NULL");
				else
				{
					TESObjectREFR* refr = OBLIVION_CAST(form, TESForm, TESObjectREFR);
					if (refr)
						form = (TESForm*)refr->GetObjectReference();

					short objType = 0;
					TESActorBase* actorBase = form && form->GetFormType() == NPC__ID ? OBLIVION_CAST(form, TESForm, TESActorBase) : NULL;
					if (actorBase)
						objType = (actorBase->GetSex() == SEX_FEMALE) ? 2 : 1;

					switch (pronounType)
					{
					case 'o':
					case 'O':
						if (objType == 1)
							fmtString.insert(strIdx, "him");
						else if (objType == 2)
							fmtString.insert(strIdx, "her");
						else
							fmtString.insert(strIdx, "it");
						break;
					case 's':
					case 'S':
						if (objType == 1)
							fmtString.insert(strIdx, "he");
						else if (objType == 2)
							fmtString.insert(strIdx, "she");
						else
							fmtString.insert(strIdx, "it");
						break;
					case 'p':
					case 'P':
						if (objType == 1)
							fmtString.insert(strIdx, "his");
						else if (objType == 2)
							fmtString.insert(strIdx, "her");
						else
							fmtString.insert(strIdx, "its");
						break;
					default:
						fmtString.insert(strIdx, "NULL");
					}
				}
			}
			break;
		case 'q':
		case 'Q':											//double quote
			fmtString.erase(strIdx, 2);
			fmtString.insert(strIdx, "\"");
			break;
		case '{':											//omit portion of string based on flag param
			{
				fmtString.erase(strIdx, 2);
				double flag = 0;
				if (!args.Arg(args.kArgType_Float, &flag))
					return false;

				UInt32 omitEnd = fmtString.find("%}", strIdx);
				if (omitEnd == -1)
					omitEnd = fmtString.length();

				if (!flag)
				{
					OmitFormatStringArgs(fmtString.substr(strIdx, omitEnd - strIdx), args);
					fmtString.erase(strIdx, omitEnd - strIdx + 2);
				}
				else
					fmtString.erase(omitEnd, 2);
			}
			break;
		case '}':											//in case someone left a stray closing bracket
			fmtString.erase(strIdx, 2);
			break;
		case 'x':											//hex
		case 'X':
			{
				double data = 0;
				if (!args.Arg(args.kArgType_Float, &data))
					return false;

				UInt64* hexArg = (UInt64*)(&f[argIdx++]);
				*hexArg = data;
				fmtString.erase(strIdx, 2);
				char width = 0;
				if (strIdx < fmtString.length())
				{
					if (isdigit(fmtString[strIdx]))	//single-digit width specifier optionally follows %x
					{
						width = fmtString[strIdx];
						fmtString.erase(strIdx, 1);
					}
				}
				fmtString.insert(strIdx, "%0llX");
				if (width)
					fmtString.insert(strIdx + 2, 1, width);
				strIdx++;
			}
			break;
		default:											//float
			{
				double data = 0;
				if (!args.Arg(args.kArgType_Float, &data))
					return false;

				f[argIdx++] = data;
				strIdx++;
			}
		}
	}
#pragma warning(push)	// disable warning about sprintf b/c we don't always know buf size, and debug builds will attempt to
#pragma warning(disable: 4996)	// fill unused portion of buffer with 0xFD
	if (fmtString.length() >= kMaxMessageLength - 2 || fmtString.length() == 0) {
		buffer[0] = '\0';
		return true;
	}
	else if (sprintf(buffer, fmtString.c_str(), f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9], f[10], f[11], f[12], f[13], f[14], f[15], f[16], f[17], f[18], f[19]) > 0)
	{
		return true;
	}
	else
		return false;
#pragma warning(pop)
}

bool ExtractArgsEx(const ParamInfo * paramInfo, const char * scriptDataIn, UInt32& scriptDataOffset, Script * scriptObj, ScriptEventList * eventList, ...)
{
	va_list	args;
	va_start(args, eventList);

	UInt8	* scriptData = ((UInt8 *)scriptDataIn) + scriptDataOffset;
	UInt32	numArgs = *((UInt16 *)scriptData);
	scriptData += 2;

	bool bExtracted = v_ExtractArgsEx(numArgs, paramInfo, scriptData, scriptObj, eventList, args);
	va_end(args);
	return bExtracted;
}

//fmtStringPos is index of fmtString param in paramInfo, with first param = 0
bool ExtractFormatStringArgs(UInt32 fmtStringPos, char* buffer, const ParamInfo * paramInfo, const char * scriptDataIn, UInt32& scriptDataOffset, Script * scriptObj, ScriptEventList * eventList, UInt32 maxParams, ...)
{
	va_list args;
	va_start(args, maxParams);

	UInt8	* scriptData = ((UInt8 *)scriptDataIn) + scriptDataOffset;
	SInt16	numArgs = *((SInt16 *)scriptData);
	scriptData += 2;

	if (numArgs < 0) {
		UInt32 offsetPtr = 0;
		bool bResult = ExtractArgsOverride::ExtractFormattedString(paramInfo, scriptData, scriptObj, eventList, offsetPtr, args,
			fmtStringPos, buffer, maxParams);
		if (!bResult) {
			DEBUG_PRINT("ExtractFormatStringArgs returns false");
		}
		return bResult;
	}

	numArgs -= fmtStringPos + 1;

	bool bExtracted = false;
	if (fmtStringPos > 0)
	{
		bExtracted = v_ExtractArgsEx(fmtStringPos, paramInfo, scriptData, scriptObj, eventList, args);
		if (!bExtracted)
			return false;
	}

	ScriptFormatStringArgs scriptArgs(numArgs, scriptData, scriptObj, eventList);
	bExtracted = ExtractFormattedString(scriptArgs, buffer);

	numArgs = scriptArgs.GetNumArgs();
	scriptData = scriptArgs.GetScriptData();
	//NOTE: if v_ExtractArgsEx was called above, passing args again in second call below = undefined behavior. Needs fixing.
	if (bExtracted && numArgs > 0)			//some optional normal params following format string params
	{
		if ((numArgs + fmtStringPos + 21) > maxParams)		//scripter included too many optional params - adjust to prevent crash
			numArgs = (maxParams - fmtStringPos - 21);

		bExtracted = v_ExtractArgsEx(numArgs, &(paramInfo[fmtStringPos + 21]), scriptData, scriptObj, eventList, args);
	}

	va_end(args);
	return bExtracted;
}

// The variable a set statement assigns to, read before the command overwrites it (string_var and array_var IDs
// are reused). OBSE walked back from the expression in the retail stack; the runner records it instead.
bool ExtractSetStatementVar(Script* script, ScriptEventList* eventList, const char* scriptDataIn, double* outVarData, UInt8* outModIndex)
{
	// called from the set's own expression: the token starts with 'X', or 'r' with dot syntax, and no nested script or
	// OBSE expression is running
	OBSEHooks::SetTarget* target = OBSEHooks::SetTarget::Current();
	ThreadLocalData* tls = ThreadLocalData::TryGet();
	if (!target || !scriptDataIn || !(*scriptDataIn == 'X' || *scriptDataIn == 'r') ||
		target->pRunner != ScriptRunner::GetActive() || target->pEvaluator != (tls ? tls->expressionEvaluator : NULL))
		return false;

	if (target->pGlobal)
	{
		TESGlobal* globalVar = OBLIVION_CAST(target->pGlobal, TESForm, TESGlobal);
		if (!globalVar)
			return false;
		*outVarData = globalVar->GetValue();
		if (outModIndex)
			*outModIndex = globalVar->GetModIndex();
		return true;
	}

	if (!target->pLocals)
		return false;
	SCRIPT_LOCAL* var = target->pLocals->GetVariable(target->uiVarID);
	if (!var)
		return false;
	*outVarData = var->fValue;
	if (outModIndex)
	{
		Script* owner = target->pScript ? target->pScript : target->pLocals->m_pMasterScript;
		*outModIndex = owner ? owner->GetModIndex() : 0;
	}
	return true;
}
//Log error if expression evaluates to false
static std::set<UInt32> s_naughtyScripts;	// one error per script to avoid thrashing

UInt32 GetActiveModCount()
{
	return pDataHandler ? pDataHandler->GetCompiledFileCount() : 0;
}

const char* GetNthModName(UInt32 modIndex)
{
	TESFile* file = (pDataHandler && modIndex < GetActiveModCount()) ? pDataHandler->GetCompiledFile((SInt32)modIndex) : NULL;
	return file ? file->GetFilename() : "";
}

UInt8 GetModIndexByName(const char* name)
{
	UInt32 count = GetActiveModCount();
	for (UInt32 i = 0; i < count; i++)
	{
		TESFile* file = pDataHandler->GetCompiledFile((SInt32)i);
		if (file && !_stricmp(file->GetFilename(), name))
			return (UInt8)i;
	}
	return 0xFF;
}

const char* GetModName(UInt8 modIndex)
{
	const char* name = modIndex != 0xFF ? GetNthModName(modIndex) : "";
	return name[0] ? name : "Unknown";
}

bool SCRIPT_ASSERT(bool expr, Script* script, const char * errorMsg, ...)
{
	static bool bAlerted = false;			//only alert user on first error

	if (!expr && s_naughtyScripts.find(script->GetFormID()) == s_naughtyScripts.end())
	{
		const char * modName = GetModName(script->GetModIndex());

		_MESSAGE("** Script Error: Script %08x in file \"%s\" **", script->GetFormID(), modName);

		va_list args;
		va_start(args, errorMsg);

		char errorBuf[512];
		vsprintf_s(errorBuf, sizeof(errorBuf) - 1, errorMsg, args);
		va_end(args);

		gLog.Indent();
		_MESSAGE("%s", errorBuf);
		gLog.Outdent();

		if (!bAlerted)
		{
			Interface::CreateMessageMenu("OBSE has detected a script error. \n\nPlease check obse.log for details.", 0, 0, "Ok", (const char*)0);
			bAlerted = true;
		}

		s_naughtyScripts.insert(script->GetFormID());
	}

	return expr;
}
ScriptFormatStringArgs::ScriptFormatStringArgs(UInt32 _numArgs, UInt8* _scriptData, Script* _scriptObj, ScriptEventList* _eventList)
	: numArgs(_numArgs), scriptData(_scriptData), scriptObj(_scriptObj), eventList(_eventList)
{
	//extract format string
	UInt16 len = *((UInt16*)scriptData);
	char* szFmt = new char[len+1];
	scriptData += 2;
	memcpy(szFmt, scriptData, len);
	szFmt[len] = '\0';

	scriptData += len;
	fmtString = std::string(ResolveStringArgument(eventList, szFmt));
	delete[] szFmt;
}

std::string ScriptFormatStringArgs::GetFormatString()
{
	return fmtString;
}

bool ScriptFormatStringArgs::HasMoreArgs()
{
	return (numArgs > 0);
}

UInt32 ScriptFormatStringArgs::GetNumArgs()
{
	return numArgs;
}

UInt8* ScriptFormatStringArgs::GetScriptData()
{
	return scriptData;
}

bool ScriptFormatStringArgs::SkipArgs(UInt32 numToSkip)
{
	while (numToSkip--)
	{
		switch (*scriptData)
		{
		case 'z':
			scriptData += sizeof(double) + 1;
			break;
		case 'r':
			scriptData += 6;
			break;
		default:
			scriptData += 3;
			break;
		}

		numArgs--;
	}

	return true;
}

bool ScriptFormatStringArgs::Arg(FormatStringArgs::argType asType, void * outResult)
{
	if (numArgs == 0)
	{
#ifdef OBSE_CORE
		ShowRuntimeError(scriptObj, "Too few args for format specifier");
#endif
		return false;
	}

	numArgs--;

	switch (asType)
	{
	case kArgType_Float:
		{
			double data = 0;
			if (ExtractFloat(data, scriptData, scriptObj, eventList))
			{
				*((double*)outResult) = data;
				return true;
			}
		}
		break;
	case kArgType_Form:
		{
			TESForm* form = ExtractFormFromFloat(scriptData, scriptObj, eventList);
			*((TESForm**)outResult) = form;
			return true;
		}
	}

	return false;
}

void ShowCompilerError(ScriptLineBuffer* lineBuf, const char * fmt, ...)
{
	char errorHeader[0x400];
	UInt32 offset = sprintf_s(errorHeader, 0x400, "Error on line %d\n\n", lineBuf->uiLineNumber);

	va_list	args;
	va_start(args, fmt);

	char	errorMsg[0x200];
	vsprintf_s(errorMsg, 0x200, fmt, args);

	strcat_s(errorHeader, 0x400, errorMsg);
	Console_Print(errorHeader);
	_MESSAGE(errorHeader);

	va_end(args);
}

