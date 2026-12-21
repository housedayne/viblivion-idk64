// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptCompiler.h).
#ifndef TESSHARED_TESSCRIPTCOMPILER_H
#define TESSHARED_TESSCRIPTCOMPILER_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "Types.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESConditionItem.h"

class TESForm;
class Script;
struct ScriptVariable;
struct SCRIPT_LINE;

// One token of the script being compiled.
// Type location src: FNV PDB.
// CLASS SCRIPT_WORD. Name src: OR PDB
struct SCRIPT_WORD
{
    // FUNCTION PC1.2.1 0x004FCC00 XB1.2.1 ? PC1.2 0x004FCD50 PC1.1 0x004F2550 PC1.0 0x004F2A20 XB1.0 ?.
    SCRIPT_WORD()
    {
        uiRefObjectIndex = 0;
        uiVariableID = 0;
        cVariableType = 0;
        eFunctionCode = (SCRIPT_OUTPUT)0;
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }

    char pText[0x200];              // 000. Name src: OR PDB
    UInt32 uiRefObjectIndex;        // 200. Name src: OR PDB
    char cVariableType;             // 204. Name src: OR PDB
    UInt8 pad205[3];                // 205. Name src: inferred
    SCRIPT_OUTPUT eFunctionCode;           // 208. Name src: OR PDB
    UInt32 uiVariableID;            // 20C. Name src: OR PDB
    TESForm* pForm;                 // 210. Name src: OR PDB
};

// Script compiler state. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS ScriptCompileData. Name src: OR PDB
class ScriptCompileData
{
public:
    // FUNCTION PC1.2.1 0x004FCD60 XB1.2.1 0x82243A60 PC1.2 0x004FCEB0 PC1.1 0x004F2860 PC1.0 0x004F2D30 XB1.0 ?.
    ScriptCompileData();
    // FUNCTION PC1.2.1 0x004FF440 XB1.2.1 0x82243B38 PC1.2 0x004FF590 PC1.1 0x004F5400 PC1.0 0x004F58D0 XB1.0 ?.
    ~ScriptCompileData();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD0A0 XB1.2.1 0x82244C28 PC1.2 0x004FD1F0 PC1.1 0x004F2DE0 PC1.0 0x004F32B0 XB1.0 ?.
    bool GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef);
    // Referenced object by its 1-based index, or null. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCD20 XB1.2.1 ? PC1.2 0x004FCE70 PC1.1 0x004F2820 PC1.0 0x004F2CF0 XB1.0 ?.
    struct SCRIPT_REFERENCED_OBJECT* GetReferencedObject(UInt32 auiIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD5F0 XB1.2.1 0x82243CD8 PC1.2 0x004FD740 PC1.1 0x004F30A0 PC1.0 0x004F3570 XB1.0 ?.
    bool GetVariable(SCRIPT_WORD* apCurrentWord);
    // Reports the first referenced object that was not found.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD060 XB1.2.1 ? PC1.2 0x004FD1B0 PC1.1 0x004F2B40 PC1.0 0x004F3010 XB1.0 ?.
    bool VerifyReferencedObjectList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD520 XB1.2.1 ? PC1.2 0x004FD670 PC1.1 0x004F2FE0 PC1.0 0x004F34B0 XB1.0 ?.
    void ClearAllReferenceObjects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD580 XB1.2.1 ? PC1.2 0x004FD6D0 PC1.1 0x004F3040 PC1.0 0x004F3510 XB1.0 ?.
    void ClearAllVariables();
    // Frees the items of listLines.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCC90 XB1.2.1 ? PC1.2 0x004FCDE0 PC1.1 0x004F27D0 PC1.0 0x004F2CA0 XB1.0 ?.
    void ClearAllScriptLines();

    const char* input;                              // 00. Name src: OR PDB
    UInt32 uiInputOffset;                           // 04. Name src: OR PDB
    COMPILER_NAME eCompilerIndex;                          // 08. Name src: OR PDB
    BSStringT<char> cScriptName;                          // 0C. Name src: OR PDB
    SCRIPT_ERROR eLastError;                              // 14. Name src: OR PDB
    bool bIsPartialScript;                          // 18. Name src: OR PDB
    UInt8 pad19;                                    // 19. Name src: inferred
    UInt16 pad1A;                                   // 1A. Name src: inferred
    UInt32 uiLastLineNumber;                        // 1C. Name src: OR PDB
    char* pOutput;                                  // 20. Name src: OR PDB
    UInt32 uiOutputOffset;                          // 24. Name src: OR PDB
    SCRIPT_HEADER header;                           // 28 SCRIPT_HEADER. Name src: OR PDB
    BSSimpleList<ScriptVariable*> listVariables;    // 3C. Name src: OR PDB
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;             // 44. Name src: OR PDB
    Script* pCurrentScript;                         // 4C. Name src: OR PDB
private:
    BSSimpleList<SCRIPT_LINE*> listLines;                 // 50 owned items. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<SCRIPT_LINE*>* GetScriptLineList() { return &listLines; }
#ifdef VIBLIVION_OBSE
    // OBSE's ScriptBuffer helpers (src/OBSE/Script.cpp).
    SCRIPT_REFERENCED_OBJECT* ResolveRef(const char* apName);
    UInt32 GetRefIdx(SCRIPT_REFERENCED_OBJECT* apRef);
    UInt32 GetVariableType(ScriptVariable* apVar, SCRIPT_REFERENCED_OBJECT* apRef);
    ScriptVariable* GetVariableByName(const char* apName);
#endif
};

// Two text buffers and their cursors, used while compiling a script line. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS SCRIPT_LINE. Name src: OR PDB
struct SCRIPT_LINE
{
    // FUNCTION PC1.2.1 0x004FCC40 XB1.2.1 ? PC1.2 0x004FCD90 PC1.1 0x004F2580 PC1.0 0x004F2A50 XB1.0 ?.
    SCRIPT_LINE();

    UInt32 uiLineNumber;                  // 000. Name src: OR PDB
    char pLine[0x200];              // 004. Name src: OR PDB
    UInt32 uiSize;                  // 204. Name src: OR PDB
    UInt32 uiOffset;                  // 208. Name src: OR PDB
#ifdef VIBLIVION
    char pOutput[0x1000];            // 0x200 in retail, which writes past it for a long line of short names
#else
    char pOutput[0x200];             // 20C. Name src: OR PDB
#endif
    UInt32 uiOutputSize;                  // 40C. Name src: OR PDB
    SCRIPT_OUTPUT sExpression;              // 410. Name src: OR PDB
    UInt32 uiRefObjectIndex;        // 414. Name src: OR PDB
    SCRIPT_ERROR eScriptError;                  // 418. Name src: OR PDB
#ifdef VIBLIVION_OBSE
    // OBSE's ScriptLineBuffer writers: append to pOutput and advance uiOutputSize.
    static const UInt32 kBufferSize = 0x200;
    bool Write(const void* apBuf, UInt32 auiSize)
    {
        if (uiOutputSize + auiSize >= kBufferSize)
            return false;
        memcpy(pOutput + uiOutputSize, apBuf, auiSize);
        uiOutputSize += auiSize;
        return true;
    }
    bool WriteFloat(double afValue) { return Write(&afValue, sizeof(double)); }
    bool Write32(UInt32 auiValue) { return Write(&auiValue, sizeof(UInt32)); }
    bool Write16(UInt16 ausValue) { return Write(&ausValue, sizeof(UInt16)); }
    bool WriteByte(UInt8 acValue) { return Write(&acValue, sizeof(UInt8)); }
    bool WriteString(const char* apString)
    {
        UInt32 uiLen = (UInt32)strlen(apString);
        return uiLen < 0x10000 && Write16((UInt16)uiLen) && Write(apString, uiLen);
    }
#endif
};

struct SCRIPT_PARAMETER;
template <class T> class SettingT;
class INISettingCollection;

// Type location src: OR PDB.
// CLASS ScriptCompiler. Name src: OR PDB
class ScriptCompiler
{
public:
    // GLOBAL PC1.2.1 0x00B09EF0 XB1.2.1 ? PC1.2 0x00B09EF0 PC1.1 0x00AF400C PC1.0 0x00ADB97C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sBetaCommentFile;
    // Checks that the function and console command tables are fully named.
    // FUNCTION PC1.2.1 0x004FCCE0 XB1.2.1 ? PC1.2 0x004FCE30 PC1.1 0x004F25C0 PC1.0 0x004F2A90 XB1.0 ?.
    ScriptCompiler();
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~ScriptCompiler();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCA70 XB1.2.1 0x82246300 PC1.2 0x004FCBC0 PC1.1 0x004F2650 PC1.0 0x004F2B20 XB1.0 ?.
    static bool GetFunction(struct SCRIPT_WORD* apWord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCB90 XB1.2.1 ? PC1.2 0x004FCCE0 PC1.1 0x004F2760 PC1.0 0x004F2C30 XB1.0 ?.
    static bool CheckParentheses(const char* apExpLine, UInt32 auiLineOffset);
public:
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00500170 XB1.2.1 0x82243FA0 PC1.2 0x005002C0 PC1.1 0x004F60E0 PC1.0 0x004F65D0 XB1.0 ?.
    bool Compile(Script* apScript, ScriptCompileData* apCompileData);
public:
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FF710 XB1.2.1 0x82244FC8 PC1.2 0x004FF860 PC1.1 0x004F56F0 PC1.0 0x004F5BC0 XB1.0 ?.
    bool CompileLine(Script* apScript, ScriptCompileData* apData, SCRIPT_LINE* apLine);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00500280 XB1.2.1 0x822441C8 PC1.2 0x005003D0 PC1.1 0x004F61F0 PC1.0 0x004F66E0 XB1.0 ?.
    bool CompilePartialScript(Script* apScript, class TESObjectREFR* apRef, COMPILER_NAME aeCompilerIndex);
protected:
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCE30 XB1.2.1 0x82243EF8 PC1.2 0x004FCF80 PC1.1 0x004F2920 PC1.0 0x004F2DF0 XB1.0 ?.
    static void ScriptError(ScriptCompileData* apData, const char* apFormat, ...);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool CheckQuotes(const char* apExpLine, UInt32 auiLineOffset);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCA30 XB1.2.1 0x82245B30 PC1.2 0x004FCB80 PC1.1 0x004F2600 PC1.0 0x004F2AD0 XB1.0 ?.
    static struct SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeExpression);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCBD0 XB1.2.1 ? PC1.2 0x004FCD20 PC1.1 0x004F27A0 PC1.0 0x004F2C70 XB1.0 ?.
    static void SkipWhiteSpace(const char* apExpLine, UInt32& auiLineOffset);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD430 XB1.2.1 0x82245E50 PC1.2 0x004FD580 PC1.1 0x004F2D00 PC1.0 0x004F31D0 XB1.0 ?.
    int CountIfLines(ScriptCompileData* apCompileData, SCRIPT_LINE* apStartingLine);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004FD370 XB1.2.1 0x82245D18 PC1.2 0x004FD4C0 PC1.1 0x004F2C50 PC1.0 0x004F3120 XB1.0 ?.
    int CountBlockLines(ScriptCompileData* apCompileData, SCRIPT_LINE* apStartingLine);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FCF10 XB1.2.1 0x82244618 PC1.2 0x004FD060 PC1.1 0x004F29F0 PC1.0 0x004F2EC0 XB1.0 ?.
    static SInt32 GetNextLine(ScriptCompileData* apData, SCRIPT_LINE* apLine);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004FD2A0 XB1.2.1 0x82245B90 PC1.2 0x004FD3F0 PC1.1 0x004F2B80 PC1.0 0x004F3050 XB1.0 ?.
    bool VerifyBlocks(ScriptCompileData* apCompileData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FF4C0 XB1.2.1 0x82244308 PC1.2 0x004FF610 PC1.1 0x004F5470 PC1.0 0x004F5940 XB1.0 ?.
    SCRIPT_OUTPUT GetNextExpression(ScriptCompileData* apData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004FD7C0 XB1.2.1 0x822447C8 PC1.2 0x004FD910 PC1.1 0x004F3270 PC1.0 0x004F3740 XB1.0 ?.
    static int GetNextWord(ScriptCompileData* apData, SCRIPT_WORD* apNextWord, const char* apExpLine, UInt32& auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef);
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FDE30 XB1.2.1 0x82246430 PC1.2 0x004FDF80 PC1.1 0x004F38C0 PC1.0 0x004F3D90 XB1.0 ?.
    static bool StandardCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParams, SCRIPT_LINE* apLine, ScriptCompileData* apData);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FDAF0 XB1.2.1 0x82245FC8 PC1.2 0x004FDC40 PC1.1 0x004F35B0 PC1.0 0x004F3A80 XB1.0 ?.
    UInt32 ReplaceVariablesAndFunctions(ScriptCompileData* apData, const SCRIPT_LINE* apScriptLine, char* apPostfix, char* apExpLine);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004FEF80 XB1.2.1 0x82247780 PC1.2 0x004FF0D0 PC1.1 0x004F4EA0 PC1.0 0x004F5370 XB1.0 ?.
    static bool MessageBoxCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine, ScriptCompileData* apCompileData, bool abIsMessageBox);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00500130 XB1.2.1 0x82247770 PC1.2 0x00500280 PC1.1 0x004F60A0 PC1.0 0x004F6590 XB1.0 ?.
    static bool MessageBoxCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine, ScriptCompileData* apCompileData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00500150 XB1.2.1 0x82247778 PC1.2 0x005002A0 PC1.1 0x004F60C0 PC1.0 0x004F65B0 XB1.0 ?.
    static bool MessageCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine, ScriptCompileData* apCompileData);
#ifdef VIBLIVION
    // Test harness: compiles a whole script text (scn and blocks) as the editor does.
    bool CompileText(Script* apScript)
    {
        ScriptCompileData kData;
        kData.input = apScript->GetText();
        kData.pCurrentScript = apScript;
        kData.eCompilerIndex = SYSTEM_WINDOW_COMPILER;  // errors to the console
        return Compile(apScript, &kData);
    }
#endif
};

// FUNCTION PC1.2.1 0x004FCC40 XB1.2.1 ? PC1.2 0x004FCD90 PC1.1 0x004F2580 PC1.0 0x004F2A50 XB1.0 ?.
inline SCRIPT_LINE::SCRIPT_LINE()
{
    uiLineNumber = 0;
    uiSize = 0;
    uiOffset = 0;
    uiOutputSize = 0;
    eScriptError = ERROR_SCRIPT_NOERROR;
    memset(pLine, 0, sizeof(pLine));
    memset(pOutput, 0, sizeof(pOutput));
}

#endif
