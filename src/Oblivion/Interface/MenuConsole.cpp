// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/MenuConsole.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Repro.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <io.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/BSString.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESWater.h"
#include <time.h>
#include <vector>
#include <windows.h>
#include "xmmintrin.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Magic/MagicLight.h"
#include "TESShared/CombatFormulas.h"
#include <xmmintrin.h>
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/controls.h"
#include "Port/Platform.h"

// GLOBAL PC1.2.1 0x00B13980 XB1.2.1 ? PC1.2 0x00B13980 PC1.1 0x00AD4468 PC1.0 0x00ABEE78 XB1.0 ?. Name src: OR PDB
SInt32 iConsoleLineSpacing = 35;

// GLOBAL PC1.2.1 0x00B13994 XB1.2.1 ? PC1.2 0x00B13994 PC1.1 0x00AFAC40 PC1.0 0x00AE16F0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iConsoleFont;
extern SettingT<INISettingCollection> iConsoleVisibleLines;

// FUNCTION PC1.2.1 0x00585940 XB1.2.1 ? PC1.2 0x00585910 PC1.1 0x00578B00 PC1.0 0x00578C90 XB1.0 ?.
MenuConsole::~MenuConsole()
{
    delete pConsoleCompiler;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00585820 XB1.2.1 ? PC1.2 0x005857F0 PC1.1 0x00578DE0 PC1.0 0x00578F70 XB1.0 ?.
void MenuConsole::OnEnterMenuMode()
{
    if (IsVisible())
    {
        DebugText::Instance(1)->Print("|", (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f, iConsoleFont.uValue.u);
        SInt32 iLine = iLastString + xStrings.GetSize();
        SInt32 iCount = xStrings.GetSize();
        if (iLine > iCount)
            iLine = iCount;
        if (iLine - iConsoleVisibleLines.uValue.i <= 0)
            iLine = iConsoleVisibleLines.uValue.i;
        iLastString = iLine > iCount ? iCount : iLine;
        RefreshLines();
        Interface::SetPickREFR(0);
    }
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FBA70 XB1.2.1 ? PC1.2 0x009FB790 PC1.1 0x009C9730 PC1.0 0x009B9C40 XB1.0 ?.
// DEST PC1.2.1 0x00A24950 XB1.2.1 ? PC1.2 0x00A24670 PC1.1 0x009F9800 PC1.0 0x009E8180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13984 XB1.2.1 ? PC1.2 0x00B13984 PC1.1 0x00AFAC24 PC1.0 0x00AE16D4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iConsoleHistorySize("iConsoleHistorySize:Menu", 50);
// INIT PC1.2.1 0x009FBAD0 XB1.2.1 ? PC1.2 0x009FB7F0 PC1.1 0x009C9750 PC1.0 0x009B9C60 XB1.0 ?.
// DEST PC1.2.1 0x00A24980 XB1.2.1 ? PC1.2 0x00A246A0 PC1.1 0x009F9810 PC1.0 0x009E8190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1398C XB1.2.1 ? PC1.2 0x00B1398C PC1.1 0x00AFAC0C PC1.0 0x00AE16BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iConsoleVisibleLines("iConsoleVisibleLines:Menu", 15);
// INIT PC1.2.1 0x009FBB30 XB1.2.1 ? PC1.2 0x009FB850 PC1.1 0x009C9770 PC1.0 0x009B9C80 XB1.0 ?.
// DEST PC1.2.1 0x00A249B0 XB1.2.1 ? PC1.2 0x00A246D0 PC1.1 0x009F9820 PC1.0 0x009E81A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13994 XB1.2.1 ? PC1.2 0x00B13994 PC1.1 0x00AFAC40 PC1.0 0x00AE16F0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iConsoleFont("iConsoleFont:Menu", 3);
// INIT PC1.2.1 0x009FBB90 XB1.2.1 ? PC1.2 0x009FB8B0 PC1.1 0x009C9790 PC1.0 0x009B9CA0 XB1.0 ?.
// DEST PC1.2.1 0x00A249E0 XB1.2.1 ? PC1.2 0x00A24700 PC1.1 0x009F9830 PC1.0 0x009E81B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1399C XB1.2.1 ? PC1.2 0x00B1399C PC1.1 0x00AFAC54 PC1.0 0x00AE1704 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iConsoleTextXPos("iConsoleTextXPos:Menu", 30);
// INIT PC1.2.1 0x009FBBF0 XB1.2.1 ? PC1.2 0x009FB910 PC1.1 0x009C97B0 PC1.0 0x009B9CC0 XB1.0 ?.
// DEST PC1.2.1 0x00A24A10 XB1.2.1 ? PC1.2 0x00A24730 PC1.1 0x009F9840 PC1.0 0x009E81C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B139A4 XB1.2.1 ? PC1.2 0x00B139A4 PC1.1 0x00AFABD8 PC1.0 0x00AE1688 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iConsoleTextYPos("iConsoleTextYPos:Menu", 890);

// Shows an error message.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00585F40 XB1.2.1 0x822E52D0 PC1.2 0x00585F10 PC1.1 0x005793A0 PC1.0 0x00579550 XB1.0 ?.
void MenuConsole::PrintLine(const char* apString, ...)
{
    BSStringT<char> xstring;
    va_list args;
    va_start(args, apString);
    PrintLine(apString, args);
}


// FUNCTION PC1.2.1 0x00585B60 XB1.2.1 0x822E3998 PC1.2 0x00585B30 PC1.1 0x00579020 PC1.0 0x005791D0 XB1.0 ?.
MenuConsole::MenuConsole()
{
    bIsActive = 0;
    pConsoleCompiler = 0;
    iLastString = 0;
    cVisible = 0;
    iInputsPos = 0;
    UInt32 iFontIndex = iConsoleFont.uValue.u - 1;
    float* pHeight = &FontManager::Instance()->pFont[iFontIndex]->pFontData->fBaseLine;
    float fHeight = pHeight ? *pHeight : 0.0f;
    iConsoleLineSpacing = (SInt32)(fHeight + 3.0f);
}

// GLOBAL PC1.2.1 0x00B3A6FC XB1.2.1 ? PC1.2 0x00B3A6FC PC1.1 0x00AFABD4 PC1.0 0x00AE1684 XB1.0 ?. Name src: OR PDB
MenuConsole* MenuConsole::pInstance;

// Creates the object the console owns at +0.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00585540 XB1.2.1 ? PC1.2 0x00585510 PC1.1 0x00578A00 PC1.0 0x00578BB0 XB1.0 ?.
void MenuConsole::Init()
{
    pConsoleCompiler = new ScriptCompiler;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00585C10 XB1.2.1 0x822E3998 PC1.2 0x00585BE0 PC1.1 0x005790C0 PC1.0 0x00579270 XB1.0 ?.
MenuConsole* MenuConsole::Instance(bool abCreate)
{
    if (!pInstance && abCreate)
    {
        pInstance = new MenuConsole;
        pInstance->Init();
    }
    return pInstance;
}


extern SettingT<INISettingCollection> iConsoleVisibleLines;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005855E0 XB1.2.1 ? PC1.2 0x005855B0 PC1.1 0x00578B90 PC1.0 0x00578D20 XB1.0 ?.
void MenuConsole::ScrollBy(SInt32 aiNumLines)
{
    SInt32 iLine = iLastString + aiNumLines;
    SInt32 iCount = xStrings.GetSize();
    if (iLine > iCount)
        iLine = iCount;
    if (iLine - iConsoleVisibleLines.uValue.i <= 0)
        iLine = iConsoleVisibleLines.uValue.i;
    iLastString = iLine > iCount ? iCount : iLine;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00585620 XB1.2.1 ? PC1.2 0x005855F0 PC1.1 0x00578BD0 PC1.0 0x00578D60 XB1.0 ?.
void MenuConsole::RefreshLines()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    SInt32 iy = iConsoleYPos - iConsoleLineSpacing * iConsoleVisibleLines.uValue.i;
#else
    SInt32 iy = iConsoleYPos - iConsoleVisibleLines.uValue.i * iConsoleLineSpacing;
#endif
    NiTListItem<BSStringT<char> >* xelem = xStrings.m_pkHead;
    SInt32 ilast_line = iLastString;
    SInt32 ifirst_line = ilast_line - iConsoleVisibleLines.uValue.i;
    for (; ifirst_line < 0; ifirst_line++)
    {
        DebugText::Instance(1)->Print(0, (float)iConsoleXPos, (float)iy, 1, -1, -1.0f, 0);
        iy += iConsoleLineSpacing;
    }
    for (SInt32 j = 0; j < ifirst_line; j++)
        xelem = xelem ? xelem->m_pkNext : 0;
    for (; ifirst_line < ilast_line; ifirst_line++)
    {
        DebugText::Instance(1)->Print(xelem->m_element.String(), (float)iConsoleXPos, (float)iy, 1, -1, -1.0f, iConsoleFont.uValue.u);
        iy += iConsoleLineSpacing;
        xelem = xelem->m_pkNext;
    }
}

extern SettingT<INISettingCollection> iConsoleHistorySize;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00585C90 XB1.2.1 0x822E5338 PC1.2 0x00585C60 PC1.1 0x00579140 PC1.0 0x005792F0 XB1.0 ?.
void MenuConsole::PrintLine(const char* apString, va_list axList)
{
    BSStringT<char> xstring;
    xstring.VSPrintF(apString, axList);
    SInt32 iwidth = 0x4B0;
    SInt32 iheight = 0;
    UInt32 iFontIndex = iConsoleFont.uValue.u - 1;
    Font* pFont = FontManager::Instance()->pFont[iFontIndex];
    SInt32 inum_lines = pFont->LineBreakText(xstring, iwidth, iheight, 0, 0);
    if (inum_lines)
    {
        char pstring_start[0x800];
#ifdef VIBLIVION
        for (UInt32 b = 0; b <= xstring.Length() && b < sizeof(pstring_start) - 1; b++)
            pstring_start[b] = xstring.m_data[b];
        pstring_start[sizeof(pstring_start) - 1] = 0;
#else
        for (UInt32 b = 0; b <= xstring.Length(); b++)
            pstring_start[b] = xstring.m_data[b];
#endif
        char* pstring = pstring_start;
        for (SInt32 a = 0; a < inum_lines; a++)
        {
            bool bAtEnd = false;
            if (iLastString == xStrings.GetSize())
                bAtEnd = true;
            BSStringT<char> psave_me;
            psave_me.Set(pstring, 0);
            xStrings.AddTail(psave_me);
            if (bAtEnd)
                iLastString = xStrings.GetSize();
            while (true)
            {
                if ((SInt32)xStrings.GetSize() <= iConsoleHistorySize.Int())
                    break;
                xStrings.RemoveHead();
                iLastString--;
            }
            if (a + 1 < inum_lines)
            {
                while (*pstring)
                    pstring++;
                pstring++;
            }
        }
        if (IsVisible() && iLastString == xStrings.GetSize())
            RefreshLines();
    }
}

static char* ReadClipboardText()
{
#ifdef VIBLIVION_SDL
    return port::GetClipboardText();
#elif defined(_WIN32)
    if (!OpenClipboard(0))
        return 0;
    char* pOut = 0;
    HANDLE hData = GetClipboardData(CF_TEXT);
    if (hData)
    {
        const char* pText = (const char*)GlobalLock(hData);
        if (pText)
        {
            SIZE_T uMax = GlobalSize(hData);
            size_t uLen = strnlen(pText, uMax);
            if (uLen > 0)
            {
                pOut = (char*)malloc(uLen + 1);
                if (pOut)
                {
                    memcpy(pOut, pText, uLen);
                    pOut[uLen] = 0;
                }
            }
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return pOut;
#else
    return 0;
#endif
}

static void ReleaseClipboardText(char* apText)
{
    if (!apText)
        return;
#ifdef VIBLIVION_SDL
    port::FreeClipboardText(apText);
#elif defined(_WIN32)
    free(apText);
#endif
}

static void AppendLatin1AsUtf8(std::string& aOut, const char* apSrc)
{
    if (!apSrc)
        return;
    for (const unsigned char* p = (const unsigned char*)apSrc; *p; ++p)
    {
        unsigned char uc = *p;
        if (uc < 0x80)
            aOut.push_back((char)uc);
        else
        {
            aOut.push_back((char)(0xC0 | (uc >> 6)));
            aOut.push_back((char)(0x80 | (uc & 0x3F)));
        }
    }
}

static bool WriteClipboardText(const std::string& aText)
{
    if (aText.empty())
        return false;
#ifdef VIBLIVION_SDL
    return port::SetClipboardText(aText.c_str());
#elif defined(_WIN32)
    std::string kCrlf;
    kCrlf.reserve(aText.size() + 32);
    for (size_t i = 0; i < aText.size(); ++i)
    {
        char c = aText[i];
        if (c == '\r')
            continue;
        if (c == '\n')
            kCrlf.push_back('\r');
        kCrlf.push_back(c);
    }
    if (!OpenClipboard(0))
        return false;
    bool bOk = false;
    if (EmptyClipboard())
    {
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, kCrlf.size() + 1);
        if (hMem)
        {
            void* pDst = GlobalLock(hMem);
            if (pDst)
            {
                memcpy(pDst, kCrlf.c_str(), kCrlf.size() + 1);
                GlobalUnlock(hMem);
                if (SetClipboardData(CF_TEXT, hMem))
                    bOk = true;
                else
                    GlobalFree(hMem);
            }
            else
                GlobalFree(hMem);
        }
    }
    CloseClipboard();
    return bOk;
#else
    return false;
#endif
}

static bool IsClipboardShortcutModifierDown()
{
    InterfaceManager* pim = InterfaceManager::Instance(0, 1);
    Controls* pControls = appMain ? appMain->GetControls() : 0;
    // Exclude Alt / AltGr (Windows synthesizes AltGr as LCtrl + RAlt on European layouts).
    if ((pim && (pim->iModifierKeys & 1) != 0)
        || (pControls && (pControls->GetKeyboardButton(0x38, 0) != 0 || pControls->GetKeyboardButton(0xB8, 0) != 0)))
        return false;
    if (pim && (pim->iModifierKeys & 2) != 0)
        return true;
    if (!pControls)
        return false;
    if (pControls->GetKeyboardButton(0x1D, 0) != 0 || pControls->GetKeyboardButton(0x9D, 0) != 0)
        return true;
#ifdef __APPLE__
    if (pControls->GetKeyboardButton(0xDB, 0) != 0 || pControls->GetKeyboardButton(0xDC, 0) != 0)
        return true;
#endif
    return false;
}

void MenuConsole::CopyToClipboard()
{
    char pbuf[0x800];
    pbuf[0] = 0;
    DebugText::Instance(1)->GetDebugText(pbuf, (float)iConsoleXPos, (float)iConsoleYPos, 1);
    pbuf[0x7FE] = 0;

    std::string kInput;
    const char* pCursor = strchr(pbuf, '|');
    if (pCursor)
    {
        kInput.assign(pbuf, (size_t)(pCursor - pbuf));
        kInput.append(pCursor + 1);
    }
    else
        kInput.assign(pbuf);

    std::string kOut;
    if (!kInput.empty())
    {
#ifdef VIBLIVION_SDL
        AppendLatin1AsUtf8(kOut, kInput.c_str());
#else
        kOut = kInput;
#endif
    }
    else
    {
        for (NiTListItem<BSStringT<char> >* pNode = xStrings.m_pkHead; pNode; pNode = pNode->m_pkNext)
        {
            const char* pLine = pNode->m_element.String();
            if (!pLine)
                continue;
            if (!kOut.empty())
                kOut.push_back('\n');
#ifdef VIBLIVION_SDL
            AppendLatin1AsUtf8(kOut, pLine);
#else
            kOut.append(pLine);
#endif
        }
    }
    if (!kOut.empty())
        WriteClipboardText(kOut);
}

static const size_t kMaxLineLen = 0x7FD;

void MenuConsole::ParseTextLines(const char* apText, std::vector<std::string>& akLines, bool abKeepLayout, bool abDecodeUtf8)
{
    akLines.clear();
    if (!apText)
        return;

    const char* p = apText;
    if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF)
        p += 3;
    while (*p)
    {
        std::string kLine;
        bool bHasNonSpace = false;
        while (*p && *p != '\r' && *p != '\n')
        {
            unsigned char uc = (unsigned char)*p;
            char c = 0;
            if (abDecodeUtf8)
            {
                if ((uc == 0xC2 || uc == 0xC3) && (((unsigned char)p[1] & 0xC0) == 0x80))
                {
                    unsigned char uDecoded = (unsigned char)(((uc & 0x03) << 6) | ((unsigned char)p[1] & 0x3F));
                    c = (uDecoded == 0xA0) ? ' ' : (char)uDecoded;   // UTF-8 Latin-1 (incl. NBSP -> space)
                    p += 2;
                }
                else if (uc == 0xE2 && (unsigned char)p[1] == 0x80 && p[2])
                {
                    unsigned char uc2 = (unsigned char)p[2];
                    if (uc2 == 0x9C || uc2 == 0x9D)
                        c = '"';   // UTF-8 smart double quotes
                    else if (uc2 == 0x98 || uc2 == 0x99)
                        c = '\'';  // UTF-8 smart single quotes
                    else if (uc2 == 0x93 || uc2 == 0x94)
                        c = '-';   // UTF-8 en/em dashes
                    if (c)
                        p += 3;
                }
            }
            if (!c)
            {
                p++;
                c = (uc == '\t') ? ' ' : (char)uc;
            }
            // '|' is the DebugText console cursor sentinel; strip it to avoid dual cursors (a script keeps it).
            if ((unsigned char)c < 0x20 || c == 0x7F || (c == '|' && !abKeepLayout))
                continue;
            if (kLine.size() < kMaxLineLen)
                kLine.push_back(c);
            if (c != ' ')
                bHasNonSpace = true;
        }
        if (*p == '\r')
        {
            p++;
            if (*p == '\n')
                p++;
        }
        else if (*p == '\n')
            p++;
        if (bHasNonSpace || abKeepLayout)
            akLines.push_back(kLine);
    }
}

void MenuConsole::ReadClipboardLines(std::vector<std::string>& akLines, bool abKeepLayout)
{
    akLines.clear();
    char* pClip = ReadClipboardText();
    if (!pClip)
        return;
#ifdef VIBLIVION_SDL
    const bool bDecodeUtf8 = true;
#else
    const bool bDecodeUtf8 = false;
#endif
    ParseTextLines(pClip, akLines, abKeepLayout, bDecodeUtf8);
    ReleaseClipboardText(pClip);
}

void MenuConsole::PasteFromClipboard()
{
    char* pClip = ReadClipboardText();
    if (!pClip)
        return;
#ifdef VIBLIVION_SDL
    const bool bDecodeUtf8 = true;
#else
    const bool bDecodeUtf8 = false;
#endif
    // A repro script (Repro.h) runs as a whole, not line by line here; its blank lines are kept so the line numbers
    // in its messages match the text that was copied.
    std::vector<std::string> kLines;
    ParseTextLines(pClip, kLines, true, bDecodeUtf8);
    std::string kText;
    for (size_t i = 0; i < kLines.size(); ++i)
        kText += kLines[i] + "\n";
    if (Repro::IsScriptText(kText.c_str()))
    {
        ReleaseClipboardText(pClip);
        Repro::Start(kText.c_str(), "clipboard");
        return;
    }
    ParseTextLines(pClip, kLines, false, bDecodeUtf8);
    ReleaseClipboardText(pClip);
    if (kLines.empty())
        return;

    char pbuf[0x800];
    pbuf[0] = 0;
    DebugText::Instance(1)->GetDebugText(pbuf, (float)iConsoleXPos, (float)iConsoleYPos, 1);
    pbuf[0x7FE] = 0;

    std::string kPrefix;
    std::string kSuffix;
    const char* pCursor = strchr(pbuf, '|');
    if (pCursor)
    {
        kPrefix.assign(pbuf, (size_t)(pCursor - pbuf));
        kSuffix.assign(pCursor + 1);
    }
    else
        kPrefix.assign(pbuf);

    if (kLines.size() == 1)
    {
        size_t uAvail = (kPrefix.size() + kSuffix.size() < kMaxLineLen)
            ? (kMaxLineLen - kPrefix.size() - kSuffix.size())
            : 0;
        std::string kResult = kPrefix;
        if (uAvail > 0)
            kResult.append(kLines[0], 0, kLines[0].size() < uAvail ? kLines[0].size() : uAvail);
        kResult.push_back('|');
        kResult.append(kSuffix);

        BSStringT<char> xstr(kResult.c_str());
        if (xInputs.GetSize())
            xInputs.RemoveHead();
        xInputs.AddHead(xstr);
        DebugText::Instance(1)->Print(kResult.c_str(), (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f,
            iConsoleFont.uValue.u);
        return;
    }

    for (size_t i = 0; i < kLines.size(); ++i)
    {
        if (MenuConsole::Instance(false) != this || !IsVisible())
            break;
        std::string kLine;
        const bool bFirst = (i == 0 && !kPrefix.empty());
        const bool bLast = (i + 1 == kLines.size() && !kSuffix.empty());
        if (bFirst)
            kLine = kPrefix;
        size_t uReserved = bLast ? kSuffix.size() : 0;
        size_t uAvail = (kLine.size() + uReserved < kMaxLineLen)
            ? (kMaxLineLen - kLine.size() - uReserved)
            : 0;
        if (uAvail > 0)
            kLine.append(kLines[i], 0, kLines[i].size() < uAvail ? kLines[i].size() : uAvail);
        if (bLast)
        {
            size_t uTailAvail = (kLine.size() < kMaxLineLen) ? (kMaxLineLen - kLine.size()) : 0;
            if (uTailAvail > 0)
                kLine.append(kSuffix, 0, kSuffix.size() < uTailAvail ? kSuffix.size() : uTailAvail);
        }
        kLine.push_back('|');
        DebugText::Instance(1)->Print(kLine.c_str(), (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f,
            iConsoleFont.uValue.u);
        Idle(0x80000008);
    }
}

// Handles a key typed into the open console. The input line keeps a '|' cursor: Enter prints the line, keeps
// it in the history and runs it (a few built-in debug commands, a "bat" file of lines, else a console script);
// the other keys edit the line, move the cursor, page the output or walk the history. Returns whether the key
// was used.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00586000 XB1.2.1 0x822E3AB0 PC1.2 0x00585FD0 PC1.1 0x00579450 PC1.0 0x00579600 XB1.0 ?.
bool MenuConsole::Idle(SInt32 aiKey)
{
    if (!IsVisible() || InterfaceManager::Instance(0, 1)->GetMenuMode() == 1)
        return false;
    if (!aiKey)
        return true;
    if ((aiKey == 'v' || aiKey == 'V') && IsClipboardShortcutModifierDown())
    {
        PasteFromClipboard();
        return true;
    }
    if ((aiKey == 'c' || aiKey == 'C') && IsClipboardShortcutModifierDown())
    {
        CopyToClipboard();
        return true;
    }
    char pbuf[0x800];
    char pubuf[0x800];
    DebugText::Instance(1)->GetDebugText(pbuf, (float)iConsoleXPos, (float)iConsoleYPos, 1);
    _mbsnbcpy((unsigned char*)pubuf, (unsigned char*)pbuf, 0x7FE);
    SInt32 ilen = 0;
    while (pubuf[ilen])
        ilen++;
    if (pubuf[ilen - 1] == '|')
        pubuf[--ilen] = 0;
    SInt32 ipos;
    for (ipos = 0; ipos < ilen; ipos++)
    {
        if (pubuf[ipos] == '|')
            break;
    }
    if (ipos == ilen)
    {
        pubuf[ipos] = '|';
        ilen++;
    }
    if (aiKey == 0x80000008)
    {
        ilen++;
        for (SInt32 i = 0; i < ilen; i++)
        {
            if (pubuf[i] == '|')
            {
                pubuf[i] = pubuf[i + 1];
                pubuf[i + 1] = '|';
            }
        }
        for (SInt32 i = 0, j = -1; i < ilen; i++, j++)
        {
            if (pubuf[i] == '\n')
            {
                if (pubuf[i - 1] == '-')
                {
                    for (SInt32 k = j; k < ilen; k++)
                        pubuf[k] = pubuf[k + 2];
                }
                else
                    pubuf[i] = ' ';
            }
            if (pubuf[i] == '\n')
                pubuf[i] = ' ';
        }
        if (!pubuf[0])
            return true;
        InterfaceManager* pim = InterfaceManager::Instance(0, 1);
        ScrollBy(xStrings.GetSize());
        PrintLine(pubuf);
        BSStringT<char> xstr(pubuf);
        xInputs.AddHead(xstr);
        iInputsPos = 0;
        DebugText::Instance(1)->Print("|", (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f,
            iConsoleFont.uValue.u);
        char pmenu_name[0x400];
        if (Repro::ConsoleCommand(pubuf))
            ;
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"dof", 3))
        {
            float frange = 0.0f;
            sscanf(pubuf, "dof %f", &frange);
            NiCamera* pCamera = ((SceneGraph*)(NiRefObject*)pim->GetSceneGraph())->GetCamera();
            NiFrustum xfrust = pCamera->GetViewFrustum();
            xfrust.m_fFar = frange;
            ((SceneGraph*)(NiRefObject*)pim->GetSceneGraph())->GetCamera()->SetViewFrustum(xfrust);
        }
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"usz", 3))
        {
            SInt32 isizey = 0;
            SInt32 isizex = 0;
            sscanf(pubuf, "usz %i", &isizex, &isizey);
            Interface::UpdateScreenShape(isizex, isizey);
        }
        else if (!_mbsicmp((unsigned char*)pubuf, (unsigned char*)"clr")
            || !_mbscmp((unsigned char*)pubuf, (unsigned char*)"cls"))
        {
            xStrings.RemoveAll();
            iLastString = 0;
            RefreshLines();
        }
        else if (!_mbsicmp((unsigned char*)pubuf, (unsigned char*)"tag"))
        {
            TESObjectREFR* ppickRef = pim->pPickRef;
            if (ppickRef)
            {
                BSStringT<char> xMessage;
                xMessage.SPrintF("\"%s\" (%08x)", ppickRef->GetFullName(), ppickRef->GetFormID());
                NiNode* pnode = NiDynamicCast(NiNode, ppickRef->Get3D());
                if (!pnode)
                    pnode = NiDynamicCast(NiNode, ppickRef->Get3D()->GetParent());
                DebugText::AddFloatingText(pnode, xMessage.m_data, 0, -1.0f);
            }
        }
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"reload strings", 0xE))
        {
            if (pim->GetStringRoot())
                delete pim->GetStringRoot();
            Menu::RemoveFromXMLArchive("Data\\Menus\\strings.xml", 0);
            Tile* pStrings = pim->GetMenusRoot()->ReadFile("Data\\Menus\\strings.xml");
            pStrings->SetParent(0, 0);
            pim->pStringRoot = pStrings;
        }
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"reload HUDReticle", 0x11))
        {
            Menu::FreeXMLArchive();
            Interface::ToggleReticle(3);
        }
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"reload HUDSafeZone", 0x12))
        {
            Menu::FreeXMLArchive();
            Interface::ToggleSafeZone(3);
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"TEH", 3))
        {
            Tile* pHealth = Tile::GetTileByName((Tile*)Tile::GetMenuByClass(Interface::eHUDReticle), "hudreticle_enemy_health");
            if (!pHealth)
                return true;
            SInt32 iVisible = 1;
            if (!(pHealth->GetFloat(Tile::eVisible) == 2.0f))
                iVisible = 2;
            pHealth->Set(Tile::eVisible, (float)iVisible);
        }
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"reload ", 7))
        {
            Menu::FreeXMLArchive();
            sscanf(pubuf, "reload %s", pmenu_name);
            if (pmenu_name[0] != '&')
            {
                SInt32 iArgLen = 0;
                while (pmenu_name[iArgLen])
                    iArgLen++;
                pmenu_name[iArgLen + 2] = 0;
                pmenu_name[iArgLen + 1] = ';';
                for (SInt32 i = iArgLen; i > 0; i--)
                    pmenu_name[i] = pmenu_name[i - 1];
                pmenu_name[0] = '&';
            }
            MenuManager::Instance(1)->ReloadMenu(Tile::TextToTrait(pmenu_name));
        }
        else if (!_mbsnbicmp((unsigned char*)pubuf, (unsigned char*)"delete ", 7))
        {
            sscanf(pubuf, "delete %s", pmenu_name);
            MenuManager::Instance(1)->DeleteMenu(Tile::TextToTrait(pmenu_name));
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"front", 5))
        {
            PrintLine("Frontmost: %s", MenuManager::Instance(1)->GetFrontmostMenu()->GetMenuTile()->xName.m_data);
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"stack", 5))
        {
            SInt32 i = 0;
            while (pim->GetEnterStack(i))
            {
                i++;
                PrintLine("%i: %i", i, pim->GetEnterStack(i));
            }
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"close all menus", 0xF))
        {
            Interface::EmergencyCloseAllMenusAndBreakStuff();
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"visible", 7))
        {
            SInt32 iclass = 0;
            sscanf(pubuf, "visible %i", &iclass);
            PrintLine("Is Visible: %i", MenuManager::Instance(1)->IsMenuOpen(iclass));
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"exit menus", 0xA))
        {
            SInt32 top;
            while (top = pim->GetEnterStackTop())
                pim->PopFromEnterStack(top, false);
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"emergency texture release", 0x19))
        {
            Interface::SetFirstChanceTextureRelease();
            PrintLine("First change release of hidden textures activated.");
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"playerpos", 9))
        {
            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;
            sscanf(pubuf, "playerpos %f %f %f", &x, &y, &z);
            NiPoint3 kPos( x, y, z );
            InterfaceManager::Instance(0, 1)->GetPlayer3D()->m_kLocal.m_Translate = kPos;
            InterfaceManager::Instance(0, 1)->GetPlayer3D()->Update(0.0f, true);
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"repair", 6))
        {
            SInt32 iwhich = 0;
            sscanf(pubuf, "repair %i", &iwhich);
            RepairMenu::Create((CURRENT_MENU)iwhich, 5, 0, 0);
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"set trait", 9))
        {
            float fval = 0.0f;
            char ptarget[0x80];
            char ptrait[0x80];
            sscanf(pubuf, "set trait %s %s %f", ptarget, ptrait, &fval);
            Tile* ptile = Tile::GetTileByName(0, ptarget);
            SInt32 itrait = Tile::TextToTrait(ptrait);
            if (ptile)
            {
                if (itrait > 0)
                {
                    PrintLine("Trait set.");
                    ptile->Set(itrait, fval);
                }
                else
                    PrintLine("Unknown trait '%s'", ptrait);
            }
            else
                PrintLine("Can't find tile '%s'", ptarget);
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"depth", 5))
        {
            PrintLine("Max Depth: %i", (SInt32)Tile::GetMaximumDepth());
            PrintLine("Cursor Depth: %i", (SInt32)InterfaceManager::Instance(0, 1)->GetCursor()->GetFloat(Tile::eDepth));
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"new fonts", 9))
        {
            FontManager::Instance()->bUseNewFonts = 1;
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"old fonts", 9))
        {
            FontManager::Instance()->bUseNewFonts = 0;
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"use workbook", 0xC))
        {
            TileMenu* pTileMenu = dynamic_cast<TileMenu*>((Tile*)Tile::GetMenuByClass(Interface::eBookMenu));
            if (pTileMenu)
            {
                BookMenu* pbook = dynamic_cast<BookMenu*>(pTileMenu->GetMenu());
                if (pbook)
                    pbook->UseWorkbook();
            }
            else
                PrintLine("You must open a book (or scroll) before using the workbook.");
        }
        else if (!_mbsnbcmp((unsigned char*)pubuf, (unsigned char*)"bat", 3))
        {
            char pfilename[0x80] = { 0 };
            sscanf(pubuf, "bat %s", pfilename);
            if (!strlen(pfilename))
                Interface::PrintLine("You must enter a filename.");
            else
            {
                BSFile* pfile = new BSFile(pfilename, NiFile::READ_ONLY, 0x2800, false);
                if (pfile && pfile->Open(false, false))
                {
                    char pstring[0xA28];
                    while (pfile->GetLine(pstring, 0xA28, '\r'))
                    {
                        for (UInt32 i = 0; i < strlen(pstring); i++)
                        {
                            if (pstring[i] == '\n')
                                pstring[i] = ' ';
                        }
                        if (strlen(pstring) > 1)
                        {
                            Interface::PrintLine("> %s", pstring);
                            Script pScript;
                            pScript.SetTemporary();
                            pScript.SetText(pstring);
                            pScript.CompileAndRun(pConsoleCompiler, SYSTEM_WINDOW_COMPILER, 0);
                        }
                    }
                }
                else
                    Interface::PrintLine("The file '%s' could not be opened.", pfilename);
                if (pfile)
                    delete pfile;
            }
        }
        else
        {
            for (UInt32 i = 0; i < strlen(pubuf); i++)
            {
                if (pubuf[i] == '\n')
                    pubuf[i] = ' ';
            }
            Script pScript;
            pScript.SetTemporary();
            pScript.SetText(pubuf);
            pScript.CompileAndRun(pConsoleCompiler, SYSTEM_WINDOW_COMPILER, InterfaceManager::Instance(0, 1)->pPickRef);
        }
        return true;
    }
    if (aiKey == 0x80000000)
    {
        if (ilen && ipos)
        {
            ilen--;
            for (SInt32 i = ipos; i < ilen; i++)
                pubuf[i] = pubuf[i + 1];
            pubuf[ilen] = 0;
            pubuf[ipos - 1] = '|';
        }
    }
    else if (aiKey == 0x80000007)
    {
        if (ipos < ilen)
        {
            ilen--;
            for (SInt32 i = ipos; i < ilen; i++)
                pubuf[i] = pubuf[i + 1];
            pubuf[ilen] = 0;
            pubuf[ipos] = '|';
        }
    }
    else if (aiKey == 0x80000009)
    {
        ScrollBy(1 - iConsoleVisibleLines.uValue.i);
        RefreshLines();
    }
    else if (aiKey == 0x8000000A)
    {
        ScrollBy(iConsoleVisibleLines.uValue.i - 1);
        RefreshLines();
    }
    else if (aiKey == 0x80000003)
    {
        SInt32 iCount = xInputs.GetSize();
        if (iCount)
        {
            iInputsPos++;
            SInt32 iIndex = iInputsPos;
            if (iIndex >= iCount - 1)
                iIndex = iCount - 1;
            NiTListItem<BSStringT<char> >* pnode = xInputs.m_pkHead;
            iInputsPos = iIndex;
            for (; iIndex > 0; iIndex--)
                pnode = pnode ? pnode->m_pkNext : 0;
            sprintf(pubuf, "%s", pnode->m_element.m_data);
        }
    }
    else if (aiKey == 0x80000004)
    {
        if (xInputs.GetSize())
        {
            iInputsPos--;
            SInt32 iIndex = NiMax(0, iInputsPos);
            BSStringT<char> xstr;
            iInputsPos = iIndex;
            NiTListItem<BSStringT<char> >* pnode;
            bool bFound = false;
            if (iIndex)
            {
                pnode = xInputs.m_pkHead;
                for (; iIndex > 0; iIndex--)
                    pnode = pnode ? pnode->m_pkNext : 0;
                if (pnode)
                {
                    xstr.SetFromString(pnode->m_element);
                    bFound = true;
                }
            }
            if (!bFound)
                xstr.Set("", 0);
            sprintf(pubuf, "%s", xstr.GetLength() ? xstr.m_data : "");
        }
    }
    else if (aiKey == 0x80000001)
    {
        if (ilen && ipos)
        {
            pubuf[ipos] = pubuf[ipos - 1];
            pubuf[ipos - 1] = '|';
        }
    }
    else if (aiKey == 0x80000002)
    {
        if (ilen && ipos + 1 < ilen)
        {
            pubuf[ipos] = pubuf[ipos + 1];
            pubuf[ipos + 1] = '|';
        }
    }
    else if (aiKey == 0x80000005)
    {
        if (ilen && ipos)
        {
            for (SInt32 i = ipos; i > 0; i--)
                pubuf[i] = pubuf[i - 1];
            pubuf[0] = '|';
        }
    }
    else if (aiKey == 0x80000006)
    {
        if (ilen && ipos + 1 < ilen)
        {
            for (SInt32 i = ipos; i < ilen - 1; i++)
                pubuf[i] = pubuf[i + 1];
            pubuf[ilen - 1] = '|';
        }
    }
    else
    {
        ilen++;
        pubuf[ipos] = (char)aiKey;
        for (SInt32 i = ilen; i > ipos; i--)
            pubuf[i + 1] = pubuf[i];
        pubuf[ilen + 1] = 0;
        pubuf[ipos + 1] = '|';
    }
    SInt32 i;
    for (i = 0; pubuf[i]; i++)
    {
        if (pubuf[i] == '|')
            break;
    }
    if (!pubuf[i])
    {
        pubuf[i] = '|';
        pubuf[i + 1] = 0;
    }
    BSStringT<char> xstr(pubuf);
    if (xInputs.GetSize())
        xInputs.RemoveHead();
    xInputs.AddHead(xstr);
    DebugText::Instance(1)->Print(pubuf, (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f,
        iConsoleFont.uValue.u);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005859C0 XB1.2.1 0x822E5578 PC1.2 0x00585990 PC1.1 0x00578E70 PC1.0 0x00579020 XB1.0 ?.
bool MenuConsole::ToggleVisible()
{
    if (cVisible == 0)
    {
        SetVisible(1);
        return true;
    }
    else if (cVisible == 1 && ((InterfaceManager::Instance(0, 1)->iModifierKeys & (1 << 2)) ? true : false))
    {
        if (InterfaceManager::Instance(0, 1)->GetEnterStack(0) == 3 && InterfaceManager::Instance(0, 1)->GetEnterStack(1) == 0)
            SetVisible(2);
        else
            SetVisible(0);
    }
    else
        SetVisible(0);
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00585720 XB1.2.1 0x822E5638 PC1.2 0x005856F0 PC1.1 0x00578CE0 PC1.0 0x00578E70 XB1.0 ?.
void MenuConsole::SetVisible(char acState)
{
    char cold_state = cVisible;
    cVisible = acState;
    if ((acState > 0) == (cold_state > 0))
        return;
#ifdef XENON
    // no debug text on the Xbox: the console shows and hides the cursor instead
    if (acState > 0)
    {
        InterfaceManager::Instance(0, 1)->SetCursorTexture("Menus\\Misc\\cursor.dds", false);
        InterfaceManager::Instance(0, 1)->GetCursor()->GetModel()->SetAppCulled(false);
        InterfaceManager::Instance(0, 1)->GetCursor()->Set(Tile::eVisible, 2.0f);
        if (InterfaceManager::Instance(0, 1)->IsInMenuMode())
            ScrollBy(xStrings.GetSize());
    }
    else
    {
        InterfaceManager::Instance(0, 1)->GetCursor()->GetModel()->SetAppCulled(true);
        InterfaceManager::Instance(0, 1)->GetCursor()->Set(Tile::eVisible, 2.0f);
        InterfaceManager::Instance(0, 1)->pPickRef = 0;
    }
#else
    if (acState > 0)
    {
        if (InterfaceManager::Instance(0, 1)->IsInMenuMode())
        {
            DebugText::Instance(1)->Print("|", (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f, iConsoleFont.uValue.u);
            ScrollBy(xStrings.GetSize());
            RefreshLines();
        }
        else
        {
            DebugText::Instance(1)->Print("", (float)iConsoleXPos, (float)iConsoleYPos, 1, -1, -1.0f, 0);
            RefreshLines();
        }
    }
    else
    {
        DebugText::Instance(1)->DeleteAllDebugText();
        InterfaceManager::Instance(0, 1)->pPickRef = 0;
    }
#endif
}

// INIT PC1.2.1 0x009FBC50 XB1.2.1 ? PC1.2 0x009FB970 PC1.1 0x009C97D0 PC1.0 0x009B9CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A700 XB1.2.1 ? PC1.2 0x00B3A700 PC1.1 0x00AFABFC PC1.0 0x00AE16AC XB1.0 ?. Name src: OR PDB
SInt32 iConsoleXPos = (SInt32)(InterfaceManager::GetScreenSafeX() + iConsoleTextXPos.uValue.i);

// INIT PC1.2.1 0x009FBC70 XB1.2.1 ? PC1.2 0x009FB990 PC1.1 0x009C97F0 PC1.0 0x009B9D00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A704 XB1.2.1 ? PC1.2 0x00B3A704 PC1.1 0x00AFAC2C PC1.0 0x00AE16DC XB1.0 ?. Name src: OR PDB
SInt32 iConsoleYPos = (SInt32)(iConsoleTextYPos.uValue.i - InterfaceManager::GetScreenSafeY());
