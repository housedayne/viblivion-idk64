// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptRunManager.cpp).
#include "BSShared/BSAssert.h"
#include "Oblivion/Interface/Interface.h"
#include "TESShared/TESScriptCompiler.h"
#include "OblivionVersion.h"
#include "Repro.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include <time.h>
#include "Types.h"
#include "TESShared/TESConditionItem.h"
#include "TESShared/Expression.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#endif

// Line of the script command being run.
// GLOBAL PC1.2.1 0x00B36204 XB1.2.1 ? PC1.2 0x00B36204 PC1.1 0x00AF4094 PC1.0 0x00ADBA04 XB1.0 ?. Name src: OR PDB
UInt32 iWarnCurrentLine;

typedef bool (*ScriptExecuteFunction)(SCRIPT_FUNCTION_ARGS);

// GLOBAL PC1.2.1 0x00B0AF48 XB1.2.1 ? PC1.2 0x00B0AF48 PC1.1 0x00ACC008 PC1.0 0x00AB6A08 XB1.0 ?. Name src: inferred
extern SCRIPT_FUNCTION g_akBlockTypeFunctions[];

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0050BB80 PC1.0 0x0050C000 XB1.0 ?.
inline ScriptRunner::ScriptRunner()
{
    m_ifNested = 0;
    m_error = ERROR_SCRIPT_NOERROR;
    m_expError = ERROR_EXPRESSION_NOERROR;
    memset(m_ifFlags, 0, sizeof(m_ifFlags));
    m_currentContainer = 0;
    m_currentObject = 0;
    m_currentVars = 0;
    m_global = 0;
    m_scriptRunning = 0;
    m_bScriptErrorFound = false;
#ifdef VIBLIVION_OBSE
    m_iDataDelta = 0;
#endif
}

#ifdef VIBLIVION_OBSE
ScriptRunner* ScriptRunner::s_pActive;
#endif

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00517330 XB1.2.1 0x82263E78 PC1.2 0x00517590 PC1.1 0x0050C770 PC1.0 0x0050CC10 XB1.0 ?.
bool ScriptRunner::Run(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars, TESObjectREFR* apOwnerContainer,
    bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed)
{
    // GLOBAL PC1.2.1 0x00B36210 XB1.2.1 ? PC1.2 0x00B36210 PC1.1 0x00AF40F8 PC1.0 0x00ADBA68 XB1.0 ?. Name src: inferred
    static LARGE_INTEGER g_kScriptTimerFrequency;
    bool bdebugTextShow = Interface::IsDebugTextVisible();
    LARGE_INTEGER istart;
    LARGE_INTEGER iend;
    istart.QuadPart = 0;
    if (bdebugTextShow)
    {
        if (!(g_kScriptTimerFrequency.HighPart | g_kScriptTimerFrequency.LowPart))
            QueryPerformanceFrequency(&g_kScriptTimerFrequency);
        QueryPerformanceCounter(&istart);
    }
    m_bStopObjectScriptExecution = false;
    if (!apScript || !(bool)((apScript->GetFormFlags() >> 3) & 1))
        return false;
    if (IsRunning())
    {
        Warning("Nested call to ScriptRunner::Run.  Script '%s' attempting to execute script '%s'.",
            m_scriptRunning->GetFormEditorID(), apScript->GetFormEditorID());
        return this->m_bStopObjectScriptExecution;
    }
    this->m_scriptRunning = apScript;
#ifdef VIBLIVION_OBSE
    ScriptRunner* pPrevActive = s_pActive;
    s_pActive = this;
    m_iDataDelta = 0;
#endif
    CExpression ce;
    ScriptLocals* tempVars = 0;
    m_ifFlags[0] = 0;
    m_ifNested = 0;
    SCRIPT_OUTPUT eNextExp = SCRIPT_DONE;
    UInt32 uiDataOffset = 0;
    m_currentContainer = apOwnerContainer;
    if (apOwnerObject)
        m_currentObject = (TESObject*)apOwnerObject->GetObjectReference();
    else
        this->m_currentObject = 0;
    if (!apOwnerVars)
    {
        tempVars = apScript->CloneLocals();
        m_currentVars = tempVars;
    }
    else
        this->m_currentVars = apOwnerVars;
    if (apScript->GetHeader()->bIsMagicEffectScript)
    {
        if (!m_currentVars->m_pScriptEffectData)
            m_currentVars->m_pScriptEffectData = new SCRIPT_EFFECT_DATA;
        m_currentVars->m_pScriptEffectData->m_bScriptEffectStart = abScriptEffectStart;
        m_currentVars->m_pScriptEffectData->m_bScriptEffectFinish = abScriptEffectFinish;
        m_currentVars->m_pScriptEffectData->m_fSecondsElapsed = afSecondsElapsed;
    }
    TESObjectREFR* pRefObject = 0;
    UInt32 iSkipLines = 0;
    bool bbadscript = false;
    UInt32 iCurrentLine = 0;
    while (uiDataOffset < apScript->GetHeader()->dataSize)
    {
        iCurrentLine++;
        m_global = 0;
        SInt32 iLineSize = 0;
        if (!GetNextLine(apScript, eNextExp, uiDataOffset, iLineSize, &pRefObject, iSkipLines != 0))
        {
            if (abIsPartialScript)
                Repro::OnCommandFailure(apScript);
            apScript->GetHeader()->dataSize = 0;
            break;
        }
        if (iSkipLines)
            iSkipLines--;
        else
        {
            if (eNextExp == FLOW_RETURN)
                break;
            if (!pRefObject)
                pRefObject = apOwnerObject;
            if (!EvaluateLine(apScript, eNextExp, pRefObject, iLineSize, uiDataOffset, iSkipLines, iCurrentLine, 0, 0))
            {
                if (abIsPartialScript)
                    Repro::OnCommandFailure(apScript);
                bbadscript = true;
                break;
            }
        }
        uiDataOffset += iLineSize;
#ifdef VIBLIVION_OBSE
        uiDataOffset += m_iDataDelta;
        m_iDataDelta = 0;
#endif
    }
#ifdef VIBLIVION_OBSE
    s_pActive = pPrevActive;
#endif
    if (!abIsPartialScript && !bbadscript)
        m_currentVars->ClearActionFlags();
    if (tempVars)
        delete tempVars;
    m_scriptRunning = 0;
    if (bdebugTextShow)
    {
        QueryPerformanceCounter(&iend);
        LARGE_INTEGER ifrequency;
        ifrequency.QuadPart = iend.QuadPart - istart.QuadPart;
        float fprofilerTime = (float)((double)ifrequency.QuadPart / (double)g_kScriptTimerFrequency.QuadPart);
        apScript->AddProfilerTime(fprofilerTime);
    }
    return this->m_bStopObjectScriptExecution;
}

// Runs a script body for a reference's base form without locals; a failed line read empties the script data.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00517640 XB1.2.1 0x822641A0 PC1.2 0x005178A0 PC1.1 0x0050CA70 PC1.0 0x0050CF10 XB1.0 ?.
bool ScriptRunner::InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars)
{
    if (!apScript || !((UInt8)(apScript->GetFormFlags() >> 3) & 1))
        return false;
    if (IsRunning())
    {
        Warning("Nested call to ScriptRunner::Run.  Script '%s' attempting to execute script '%s'.",
            m_scriptRunning->GetFormEditorID(), apScript->GetFormEditorID());
        return false;
    }
    this->m_scriptRunning = apScript;
    CExpression ce;
    SCRIPT_OUTPUT eNextExp = SCRIPT_DONE;
    UInt32 uiDataOffset = 0;
    if (apOwnerObject)
        m_currentObject = (TESObject*)apOwnerObject->GetObjectReference();
    else
        this->m_currentObject = 0;
    m_currentVars = apOwnerVars;
    TESObjectREFR* pRefObject = 0;
    UInt32 iSkipLines = 0;
    UInt32 iCurrentLine = 0;
    while (uiDataOffset < apScript->GetHeader()->dataSize)
    {
        iCurrentLine++;
        m_global = 0;
        SInt32 iLineSize = 0;
        if (!GetNextLine(apScript, eNextExp, uiDataOffset, iLineSize, &pRefObject, iSkipLines != 0))
        {
            apScript->GetHeader()->dataSize = 0;
            break;
        }
        if (iSkipLines)
            iSkipLines--;
        else
        {
            if (!pRefObject)
                pRefObject = apOwnerObject;
            if (!EvaluateLine(apScript, eNextExp, pRefObject, iLineSize, uiDataOffset, iSkipLines, iCurrentLine, 0, 1))
                break;
        }
        uiDataOffset += iLineSize;
    }
    m_scriptRunning = 0;
    return true;
}

#ifdef XENON
// FUNCTION PC1.2.1 - XB1.2.1 0x82265120 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void ScriptRunner::Endian(Script* apScript)
{
    if (!apScript || (apScript->GetFormFlags() >> 3) & 1)
        return;
    if (IsRunning())
        return;
    this->m_scriptRunning = apScript;
    m_ifFlags[0] = 0;
    m_ifNested = 0;
    SCRIPT_OUTPUT eNextExp = SCRIPT_DONE;
    UInt32 uiDataOffset = 0;
    m_currentContainer = 0;
    m_currentObject = 0;
    ScriptLocals* tempVars = apScript->CloneLocals();
    TESObjectREFR* pRefObject = 0;
    UInt32 uiNest = 0;
    m_currentVars = tempVars;
    iWarnCurrentLine = 0;
    while (uiDataOffset < apScript->GetHeader()->dataSize)
    {
        iWarnCurrentLine++;
        m_global = 0;
        SInt32 iLineSize = 0;
        if (!EndianGetNextLine(apScript, eNextExp, uiDataOffset, iLineSize, &pRefObject)
            || !EvaluateLine(apScript, eNextExp, pRefObject, iLineSize, uiDataOffset, uiNest, iWarnCurrentLine, 1, 0))
        {
            apScript->GetHeader()->dataSize = 0;
            break;
        }
        uiDataOffset += iLineSize;
    }
    if (tempVars)
        delete tempVars;
    m_scriptRunning = 0;
}

// FUNCTION PC1.2.1 - XB1.2.1 0x82265270 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool ScriptRunner::EndianGetNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, UInt32& auiDataOffset, SInt32& aiLineSize,
                                     TESObjectREFR** appRefObject)
{
    aiLineSize = 0;
    NiEndian::Swap16(apScript->GetCompiledData() + auiDataOffset, 1);
    aeNextExp = (SCRIPT_OUTPUT)*(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
    auiDataOffset += 2;
    if (aeNextExp == 0x1C)
    {
        NiEndian::Swap16(apScript->GetCompiledData() + auiDataOffset, 1);
        SInt32 iRefIndex = *(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
        auiDataOffset += 2;
        SCRIPT_REFERENCED_OBJECT* pVar = apScript->GetReferencedObject(iRefIndex, m_currentVars);
        if (pVar && pVar->pForm)
            *appRefObject = dynamic_cast<TESObjectREFR*>((TESForm*)pVar->pForm);
        NiEndian::Swap16(apScript->GetCompiledData() + auiDataOffset, 1);
        aeNextExp = (SCRIPT_OUTPUT)*(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
        auiDataOffset += 2;
        if (!*appRefObject && (!pVar || !pVar->uiVariableID))
        {
            SCRIPT_FUNCTION* pCommand = ScriptCompiler::GetFunctionDef(aeNextExp);
            if (pCommand)
                ScriptError(apScript, "Unknown reference object for function '%s'.  Execution of script '%s' stopped.", pCommand->pFunctionName, apScript->GetFormEditorID());
            else
                ScriptError(apScript, "Unknown reference object.  Execution of script '%s' stopped.", apScript->GetFormEditorID());
            return false;
        }
    }
    else
    {
        *appRefObject = 0;
    }
    NiEndian::Swap16(apScript->GetCompiledData() + auiDataOffset, 1);
    aiLineSize = *(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
    auiDataOffset += 2;
    return true;
}
#endif

// Executes one compiled script line: a block start, set, if/elseif/else/endif, return or a function call.
// When abEndian is set the line is only parsed; abActionInit skips the lines of a block that is not run.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005169A0 XB1.2.1 0x822644D0 PC1.2 0x00516C00 PC1.1 0x0050BDE0 PC1.0 0x0050C260 XB1.0 ?.
bool ScriptRunner::EvaluateLine(Script* apScript, SCRIPT_OUTPUT aeExp, TESObjectREFR* apFunctionOwner, SInt32& aiLineSize,
    UInt32 auiDataOffset, UInt32& aiSkipLines, UInt32 auiCurrentLine, bool abEndian, bool abActionInit)
{
    char* pCompiledData = (char*)apScript->GetCompiledData();
    UInt32 uiCurrentOffset = auiDataOffset;
    double fVal;
    if (aeExp == FLOW_BEGIN)
    {
        SInt32 cType = *(SInt16*)(pCompiledData + uiCurrentOffset);
        uiCurrentOffset += 2;
        if ((UInt32)cType > 0x1E)
            return false;
        const SCRIPT_PARAMETER* pParameterDef = g_akBlockTypeFunctions[cType].pParameters;
        ScriptExecuteFunction pExecute = g_akBlockTypeFunctions[cType].pExecuteFunction;
        SInt32 iBlockLength = *(SInt32*)(pCompiledData + uiCurrentOffset);
        uiCurrentOffset += 4;
        if ((UInt8)abEndian)
        {
            if (pParameterDef && aiLineSize)
                Script::ParseParameters(pParameterDef, pCompiledData, uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)m_currentContainer, apScript, m_currentVars);
            return true;
        }
        if (g_akBlockTypeFunctions[cType].bReferenceFunction && !apFunctionOwner)
        {
            Warning("Script '%s', line %d: Null for a required ref pointer.", apScript->GetFormEditorID(), auiCurrentLine);
            return false;
        }
        if (pExecute)
        {
            if (pExecute(pParameterDef, pCompiledData, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, this->m_currentVars, fVal, uiCurrentOffset))
            {
                if (fVal == 0.0 || (UInt8)abActionInit)
                    aiLineSize += iBlockLength;
                return true;
            }
        }
        Warning("Script '%s', line %d: Error Executing line (Offset %d).", apScript->GetFormEditorID(), auiCurrentLine,
            uiCurrentOffset);
        return false;
    }
    if ((UInt8)abActionInit)
        return true;
    switch (aeExp)
    {
    case FLOW_BEGIN:
    case FLOW_END:
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    case FLOW_REFERENCE_FUNCTION:
#endif
    case FLOW_SCRIPTNAME:
        return true;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    case FLOW_REFERENCE_FUNCTION:
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESScriptRunManager.cpp", 677);
        return true;
#endif
    case FLOW_SET:
    {
        UInt8 eBlockType = pCompiledData[uiCurrentOffset++];
        ScriptLocals* pScriptLocals = m_currentVars;
        SInt32 sVariableID = 0;
        SCRIPT_REFERENCED_OBJECT* pRefObj = 0;
        if (eBlockType == 'G' || eBlockType == 'r')
        {
            UInt16 usRefIdx = *(UInt16*)(pCompiledData + uiCurrentOffset);
            uiCurrentOffset += 2;
            if (eBlockType == 'r')
                eBlockType = pCompiledData[uiCurrentOffset++];
            pRefObj = apScript->GetReferencedObject((SInt16)usRefIdx, pScriptLocals);
            if (!(UInt8)abEndian)
            {
                if (eBlockType == 'r' || !pRefObj || !pRefObj->pForm)
                    return false;
                TESObjectREFR* pRefForm = dynamic_cast<TESObjectREFR*>((TESForm*)pRefObj->pForm);
                if (pRefForm)
                    pScriptLocals = pRefForm->GetScriptVariables();
                else
                {
                    TESQuest* pQuest = dynamic_cast<TESQuest*>((TESForm*)pRefObj->pForm);
                    if (pQuest)
                        pScriptLocals = pQuest->GetScriptLocals();
                }
                if (!pScriptLocals)
                    return false;
            }
        }
        if (eBlockType != 'G')
        {
            sVariableID = *(UInt16*)(pCompiledData + uiCurrentOffset);
            uiCurrentOffset += 2;
        }
        SInt16 sSize = *(SInt16*)(pCompiledData + uiCurrentOffset);
        uiCurrentOffset += 2;
        CExpression ce;
#ifdef VIBLIVION_OBSE
        // OBSE commands on the right of the set read the target variable (string and array IDs)
        OBSEHooks::SetTarget kObseTarget(eBlockType == 'G' ? (pRefObj ? (TESForm*)pRefObj->pForm : 0) : 0,
            pScriptLocals, (SInt16)sVariableID, pRefObj ? 0 : apScript);
#endif
        fVal = ce.Eval(pCompiledData + uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer,
            apScript, m_currentVars, sSize, (UInt8)abEndian);
        uiCurrentOffset += sSize;
        if (ce.ExpressionError())
        {
            Warning("Script '%s', line %d: Set expression returned an error: %s.\r\n", apScript->GetFormEditorID(),
                auiCurrentLine, expressionErrors[ce.ExpressionError()]);
            apScript->GetHeader()->dataSize = 0;
            return false;
        }
        if ((UInt8)abEndian)
            return true;
        if (eBlockType == 'G')
        {
            if (!pRefObj || !pRefObj->pForm)
                return false;
            float fValue = (float)fVal;
            ((TESGlobal*)pRefObj->pForm)->SetValue(fValue);
            if (Script::m_bSystemOutput)
                Interface::PrintLine("set global >> %0.2f", (double)fValue);
            return true;
        }
        if (!pScriptLocals)
            return false;
        if (!(eBlockType == 'f'))
        {
            if (eBlockType == 'l' || eBlockType == 's')
            {
                SInt32 iValue = (SInt32)fVal;
                pScriptLocals->SetVariable((SInt16)sVariableID, (double)iValue);
                if (Script::m_bSystemOutput)
                    Interface::PrintLine("set %s >> %i", pScriptLocals->m_pMasterScript->GetVariableName((SInt16)sVariableID), iValue);
            }
        }
        else
        {
            pScriptLocals->SetVariable((SInt16)sVariableID, fVal);
            if (Script::m_bSystemOutput)
                Interface::PrintLine("set %s >> %.2f", pScriptLocals->m_pMasterScript->GetVariableName((SInt16)sVariableID), fVal);
        }
        if ((pRefObj && pRefObj->pForm) || apFunctionOwner)
        {
            TESObjectREFR* pref = pRefObj ? dynamic_cast<TESObjectREFR*>((TESForm*)pRefObj->pForm) : apFunctionOwner;
            if (pref && !pref->GetTemporary()
                && (!pref->GetParentCell() || !pref->GetParentCell()->GetAttached()))
                tes->AddRunScriptOnceRef(pref);
        }
        return true;
    }
    case FLOW_IF:
        if (m_ifFlags[m_ifNested])
            m_ifNested++;
        this->m_ifFlags[m_ifNested] = 1;
    case FLOW_ELSEIF:
    {
        SInt16 iBlockLines = *(SInt16*)(pCompiledData + uiCurrentOffset);
        uiCurrentOffset += 2;
        SInt16 sSize = *(SInt16*)(pCompiledData + uiCurrentOffset);
        uiCurrentOffset += 2;
        CExpression ce;
        if ((UInt8)abEndian)
        {
            ce.Eval(pCompiledData + uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars,
                sSize, (UInt8)abEndian);
            this->m_ifFlags[m_ifNested] |= 2;
        }
        else if (!(this->m_ifFlags[m_ifNested] & 2) && ce.Eval(pCompiledData + uiCurrentOffset, apFunctionOwner,
                     (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars, sSize, false) != 0.0)
            this->m_ifFlags[m_ifNested] |= 2;
        else
            aiSkipLines += iBlockLines;
        if (ce.ExpressionError())
        {
            m_error = ERROR_SCRIPT_EXPRESSION;
            Warning("Script '%s', line %d: failed to evaluate expression.", apScript->GetFormEditorID(), auiCurrentLine);
            apScript->GetHeader()->dataSize = 0;
            m_expError = ce.ExpressionError();
            return false;
        }
        return true;
    }
    case FLOW_ELSE:
    {
        SInt16 iBlockLines = *(SInt16*)(pCompiledData + uiCurrentOffset);
        SInt32& ruiState = this->m_ifFlags[m_ifNested];
        if (!(ruiState & 2))
            ruiState |= 2;
        else if (!(UInt8)abEndian)
            aiSkipLines += iBlockLines;
        return true;
    }
    case FLOW_ENDIF:
        this->m_ifFlags[m_ifNested] = 0;
        if (m_ifNested)
            m_ifNested--;
        return true;
    case FLOW_RETURN:
        if ((UInt8)abEndian)
            return true;
    default:
        break;
    }
    SCRIPT_FUNCTION* pFunctionDef = ScriptCompiler::GetFunctionDef(aeExp);
    if (!pFunctionDef)
    {
        BSStringT<char> message;
        message.SPrintF("Unable to find function definition for command %d in script '%s'.", aeExp,
            apScript->GetFormEditorID());
        if (Script::m_bSystemOutput)
            Interface::PrintLine(message.m_data);
        else
            Warning(message.m_data);
        return false;
    }
    const SCRIPT_PARAMETER* pParameterDef = pFunctionDef->pParameters;
    if (pFunctionDef->bReferenceFunction && !apFunctionOwner && !(UInt8)abEndian)
    {
        BSStringT<char> message;
        message.SPrintF("Script '%s', line %d: Function '%s' requires a reference.", apScript->GetFormEditorID(),
            auiCurrentLine, pFunctionDef->pFunctionName);
        if (Script::m_bSystemOutput)
            Interface::PrintLine(message.m_data);
        else
            Warning(message.m_data);
        return false;
    }
    if ((UInt8)abEndian)
    {
        if (!pParameterDef || !aiLineSize)
            return true;
        Script::ParseParameters(pParameterDef, pCompiledData, uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars);
        switch (aeExp)
        {
        case FUNCTION_MESSAGE_BOX:
        {
            SInt16 sVarCount = *(SInt16*)(pCompiledData + uiCurrentOffset);
            uiCurrentOffset += 2;
            double dtmp;
            for (SInt32 i = sVarCount; i > 0; i--)
                Script::GetValue(dtmp, pCompiledData, uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars, true);
            SInt16 sButtonCount = *(SInt16*)(pCompiledData + uiCurrentOffset);
            uiCurrentOffset += 2;
            for (SInt32 i = sButtonCount; i > 0; i--)
                Script::ParseParameters(pParameterDef, pCompiledData, uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars);
            break;
        }
        case FUNCTION_MESSAGE:
        {
            SInt16 sVarCount = *(SInt16*)(pCompiledData + uiCurrentOffset);
            uiCurrentOffset += 2;
            double dtmp;
            for (SInt32 i = sVarCount; i > 0; i--)
                Script::GetValue(dtmp, pCompiledData, uiCurrentOffset, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars, true);
            break;
        }
        }
        return true;
    }
    if (pFunctionDef->bInvalidatesCellList)
        m_bStopObjectScriptExecution = true;
    ScriptExecuteFunction pExecute = pFunctionDef->pExecuteFunction;
    if (!pExecute)
        return false;
    if (!pExecute(pParameterDef, pCompiledData, apFunctionOwner, (TESObjectREFR*)this->m_currentContainer, apScript, m_currentVars, fVal, uiCurrentOffset))
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Script::AddProfilerTime(float afSeconds)
{
    fProfilerTimer = fProfilerTimer + afSeconds;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005167A0 XB1.2.1 0x82265090 PC1.2 0x00516A00 PC1.1 0x0050BBD0 PC1.0 0x0050C050 XB1.0 ?.
void ScriptRunner::ScriptError(Script* apScript, char* text, ...)
{
#ifdef VIBLIVION
    char buffer[0x400];
    va_list kArgs;
    va_start(kArgs, text);
    vsnprintf(buffer, sizeof(buffer), text, kArgs);
    va_end(kArgs);
#else
    char buffer[0x104];
    va_list kArgs;
    va_start(kArgs, text);
    vsprintf(buffer, text, kArgs);
#endif
    if (Script::m_bSystemOutput)
        Interface::PrintLine("%s", buffer);
    else
        Warning("%s", buffer);
    apScript->GetHeader()->dataSize = 0;
    m_bScriptErrorFound = true;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00516830 XB1.2.1 0x82264330 PC1.2 0x00516A90 PC1.1 0x0050BC50 PC1.0 0x0050C0D0 XB1.0 ?.
bool ScriptRunner::GetNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, UInt32& auiDataOffset, SInt32& aiLineSize,
                                     TESObjectREFR** appRefObject, bool abSkip)
{
    aiLineSize = 0;
    aeNextExp = (SCRIPT_OUTPUT)*(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
    auiDataOffset += 2;
    if (aeNextExp == 0x1C)
    {
        SInt32 iRefIndex = *(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
        bool bGlobalRef = false;
        auiDataOffset += 2;
        if (!abSkip)
        {
            SCRIPT_REFERENCED_OBJECT* pVar = apScript->GetReferencedObject(iRefIndex, m_currentVars);

            if (pVar)
            {
                bGlobalRef = pVar->uiVariableID > 0;
                if (pVar->pForm)
                    *appRefObject = dynamic_cast<TESObjectREFR*>((TESForm*)pVar->pForm);
            }
        }
        aeNextExp = (SCRIPT_OUTPUT)*(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
    auiDataOffset += 2;
        if (!abSkip && !*appRefObject && !bGlobalRef)
        {
            SCRIPT_FUNCTION* pCommand = ScriptCompiler::GetFunctionDef(aeNextExp);
            if (pCommand)
                ScriptError(apScript, "Unknown reference object for function '%s'.  Execution of script '%s' stopped.", pCommand->pFunctionName, apScript->GetFormEditorID());
            else
                ScriptError(apScript, "Unknown reference object.  Execution of script '%s' stopped.", apScript->GetFormEditorID());
            return false;
        }
    }
    else
    {
        *appRefObject = 0;
    }
    aiLineSize = *(SInt16*)(apScript->GetCompiledData() + auiDataOffset);
    auiDataOffset += 2;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00516970 XB1.2.1 0x82265430 PC1.2 0x00516BD0 PC1.1 0x0050BDA0 PC1.0 0x0050C220 XB1.0 ?.
ScriptRunManager* ScriptRunManager::Instance()
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00A1C100 XB1.2.1 ? PC1.2 0x00A1BE20 PC1.1 0x009F20F0 PC1.0 0x009E0A70 XB1.0 ?.
    static ScriptRunManager instance;
    return &instance;
}

// Runs a script through the static runner, or through a temporary runner when the static one is busy.
// Runs a script on the cached runner, or on a temporary one when the cached runner is already busy (nested run).
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00517810 XB1.2.1 0x822654B0 PC1.2 0x00517A70 PC1.1 0x0050CC30 PC1.0 0x0050D0D0 XB1.0 ?.
bool ScriptRunManager::Run(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars, TESObjectREFR* apOwnerContainer,
                           bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish, float afSecondsElapsed)
{
    if (!m_pScriptRunner)
        m_pScriptRunner = new ScriptRunner;
    if (m_pScriptRunner->IsRunning())
    {
        ScriptRunner* pTempScriptRunner = new ScriptRunner;
        bool bStopObjectScriptExecution = pTempScriptRunner->Run(apScript, apOwnerObject, apOwnerVars, apOwnerContainer, abIsPartialScript, abScriptEffectStart,
                                  abScriptEffectFinish, afSecondsElapsed);
        delete pTempScriptRunner;
        return bStopObjectScriptExecution;
    }
    return m_pScriptRunner->Run(apScript, apOwnerObject, apOwnerVars, apOwnerContainer, abIsPartialScript, abScriptEffectStart,
                        abScriptEffectFinish, afSecondsElapsed);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00517950 XB1.2.1 0x82265668 PC1.2 0x00517BB0 PC1.1 0x0050CCD0 PC1.0 0x0050D170 XB1.0 ?.
bool ScriptRunManager::InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars)
{
    if (!m_pScriptRunner)
        m_pScriptRunner = new ScriptRunner;
    if (m_pScriptRunner->IsRunning())
    {
        ScriptRunner* pTempScriptRunner = new ScriptRunner;
        pTempScriptRunner->InitActionList(apScript, apOwnerObject, apOwnerVars);
        delete pTempScriptRunner;
        return true;
    }
    m_pScriptRunner->InitActionList(apScript, apOwnerObject, apOwnerVars);
    return true;
}

#ifdef XENON
// FUNCTION PC1.2.1 - XB1.2.1 0x822657D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void ScriptRunManager::Endian(Script* apScript)
{
    if (!m_pScriptRunner)
        m_pScriptRunner = new ScriptRunner;
    if (m_pScriptRunner->IsRunning())
    {
        ScriptRunner* pTempScriptRunner = new ScriptRunner;
        pTempScriptRunner->Endian(apScript);
        delete pTempScriptRunner;
        return;
    }
    m_pScriptRunner->Endian(apScript);
}
#endif
