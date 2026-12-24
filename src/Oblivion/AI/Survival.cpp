#include "Oblivion/AI/Survival.h"

#include "Oblivion/AI/AlchemyBench.h"
#include "Oblivion/AI/Camping.h"
#include "Oblivion/AI/Cooking.h"

#include "OBSE/HUDFramework/WidgetManager.h"
#include "OBSE/PluginAPI.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "OBSE/HUDFramework/Game.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TES.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/FileIO/BSFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFormDef.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESSaveLoadGame.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>

SettingT<INISettingCollection> bSurvival("bSurvival:Survival", false);
SettingT<INISettingCollection> bSurvivalHunger("bHunger:Survival", true);
SettingT<INISettingCollection> bSurvivalThirst("bThirst:Survival", true);
SettingT<INISettingCollection> bSurvivalSleep("bSleep:Survival", true);
SettingT<INISettingCollection> fSurvivalHungerHours("fHungerHours:Survival", 72.0f);
SettingT<INISettingCollection> fSurvivalThirstHours("fThirstHours:Survival", 36.0f);
SettingT<INISettingCollection> fSurvivalSleepHours("fSleepHours:Survival", 40.0f);
SettingT<INISettingCollection> fSurvivalSleepRestHours("fSleepRestHours:Survival", 8.0f);
SettingT<INISettingCollection> fSurvivalPenalty("fPenalty:Survival", 1.0f);
SettingT<INISettingCollection> fSurvivalFood("fFood:Survival", 1.0f);
SettingT<INISettingCollection> iSurvivalBars("iBars:Survival", 0);   // 0 always, 1 when below half, 2 never
SettingT<INISettingCollection> iSurvivalBarStyle("iBarStyle:Survival", 0); // 0 with the game's own bars, 1 movable (F10)
SettingT<INISettingCollection> fSurvivalBarX("fBarX:Survival", 0.0f);      // nudge for the game-style bars, for HUD mods
SettingT<INISettingCollection> fSurvivalBarY("fBarY:Survival", 0.0f);
// bar colours as 0xRRGGBB
SettingT<INISettingCollection> iSurvivalHungerColor("iHungerColor:Survival", 0xFFCD8C);
SettingT<INISettingCollection> iSurvivalThirstColor("iThirstColor:Survival", 0x96E6FF);
SettingT<INISettingCollection> iSurvivalSleepColor("iSleepColor:Survival", 0xD7A5FF);
SettingT<INISettingCollection> bSurvivalMessages("bMessages:Survival", true);
SettingT<INISettingCollection> bSurvivalWater("bWater:Survival", true);
SettingT<INISettingCollection> iSurvivalDrinkKey("iDrinkKey:Survival", 18);   // E
SettingT<INISettingCollection> bSurvivalBottles("bBottles:Survival", true);

namespace
{
enum Need
{
    HUNGER,
    THIRST,
    SLEEP,
    NEED_COUNT
};

// How full each need is, 100 satisfied to 0 empty; the attribute points taken now; the game hour last counted from.
struct State
{
    float afNeed[NEED_COUNT] = {100.0f, 100.0f, 100.0f};
    SInt32 aiTaken[8] = {};
    double dLastHours = -1.0;
    int aiStage[NEED_COUNT] = {};
    UInt32 uiEmptyBottle = 0, uiWaterBottle = 0;   // the items made for bottles, kept in the save as created forms
    int iBottlesToGive = 0;
};
State s_kState;

const char* const kaName[NEED_COUNT] = {"Hunger", "Thirst", "Sleep"};

// The attributes a need lowers: hunger the body's strength and endurance (fatigue regeneration), thirst the mind's
// intelligence and willpower (magicka regeneration), tiredness agility and speed.
const ActorValue::Index kaaAttributes[NEED_COUNT][2] = {
    {ActorValue::STRENGTH, ActorValue::ENDURANCE},
    {ActorValue::INTELLIGENCE, ActorValue::WILLPOWER},
    {ActorValue::AGILITY, ActorValue::SPEED},
};

// Stage 0 fine (half or more), 1 at a quarter, 2 at a tenth, 3 empty.
int StageOf(float afNeed)
{
    return afNeed >= 50.0f ? 0 : afNeed >= 25.0f ? 1 : afNeed >= 10.0f ? 2 : 3;
}

const char* StageMessage(int aiNeed, int aiStage, bool abWorse)
{
    static const char* const kaaWorse[NEED_COUNT][4] = {
        {"", "You are hungry.", "You are very hungry.", "You are starving."},
        {"", "You are thirsty.", "You are very thirsty.", "You are parched."},
        {"", "You are tired.", "You are very tired.", "You are exhausted."},
    };
    static const char* const kaBetter[NEED_COUNT] = {"You are no longer hungry.", "Your thirst is quenched.",
                                                     "You feel rested."};
    return abWorse ? kaaWorse[aiNeed][aiStage] : (aiStage == 0 ? kaBetter[aiNeed] : "");
}

bool NeedOn(int aiNeed)
{
    switch (aiNeed)
    {
    case HUNGER: return bSurvivalHunger.uValue.b;
    case THIRST: return bSurvivalThirst.uValue.b;
    default: return bSurvivalSleep.uValue.b;
    }
}

float HoursToEmpty(int aiNeed)
{
    const float f = aiNeed == HUNGER ? fSurvivalHungerHours.uValue.f
                    : aiNeed == THIRST ? fSurvivalThirstHours.uValue.f
                                       : fSurvivalSleepHours.uValue.f;
    return f < 1.0f ? 1.0f : f;
}

double GameHours()
{
    return (double)appCalendar.GetDaysPassed() * 24.0 + (double)appCalendar.GetHour();
}

// Moves the player's attributes to what the needs ask for, through the script modifier (as ModAV), so that a save
// keeps them and the co-save knows how much was taken.
void ApplyPenalties()
{
    SInt32 aiWant[8] = {};
    if (bSurvival.uValue.b)
    {
        static const int kaPoints[4] = {0, 5, 10, 20};
        for (int n = 0; n < NEED_COUNT; ++n)
            if (NeedOn(n))
                for (ActorValue::Index eAttribute : kaaAttributes[n])
                    aiWant[eAttribute] += (SInt32)(kaPoints[s_kState.aiStage[n]] * fSurvivalPenalty.uValue.f + 0.5f);
    }
    for (int a = 0; a < 8; ++a)
        if (aiWant[a] != s_kState.aiTaken[a])
        {
            pPlayer->ScriptModActorValue((ActorValue::Index)a, (SInt32)(s_kState.aiTaken[a] - aiWant[a]), 0);
            s_kState.aiTaken[a] = aiWant[a];
        }
}

void UpdateStages(bool abAnnounce)
{
    for (int n = 0; n < NEED_COUNT; ++n)
    {
        const int iStage = NeedOn(n) ? StageOf(s_kState.afNeed[n]) : 0;
        if (iStage == s_kState.aiStage[n])
            continue;
        const bool bWorse = iStage > s_kState.aiStage[n];
        s_kState.aiStage[n] = iStage;
        const char* pcText = StageMessage(n, iStage, bWorse);
        if (abAnnounce && bSurvivalMessages.uValue.b && *pcText)
            Interface::ShowText(pcText, 0, 1, -1.0f);
    }
}

UInt32 BarColor(int aiNeed)
{
    const SettingT<INISettingCollection>* kapColor[NEED_COUNT] = {&iSurvivalHungerColor, &iSurvivalThirstColor,
                                                                  &iSurvivalSleepColor};
    return (UInt32)kapColor[aiNeed]->uValue.i & 0xFFFFFF;
}

// The game's ribbons are red, green and blue, and a tint can't turn one into another colour. So the fill is the
// game's own stamina ribbon made grey (its brightness kept, its colour dropped, the ends' glow and fade included), and
// the tint gives it the colour. If that file can't be read, a plain grey ribbon made here stands in.
UInt32 Color565(UInt16 auc, int aiChannel)
{
    if (aiChannel == 0)
        return ((auc >> 11) & 31) * 255 / 31;
    if (aiChannel == 1)
        return ((auc >> 5) & 63) * 255 / 63;
    return (auc & 31) * 255 / 31;
}

// The top level of a DDS (DXT1, DXT3, DXT5 or 32-bit) as RGBA, or false.
bool DecodeDDS(const std::string& akData, int& aiWidth, int& aiHeight, std::string& akRGBA)
{
    const UInt8* p = (const UInt8*)akData.data();
    if (akData.size() < 128 || memcmp(p, "DDS ", 4))
        return false;
    UInt32 auiHeader[31];
    memcpy(auiHeader, p + 4, sizeof(auiHeader));
    aiHeight = (int)auiHeader[2];
    aiWidth = (int)auiHeader[3];
    const UInt32 kuiFlags = auiHeader[19], kuiFourCC = auiHeader[20], kuiBits = auiHeader[21];
    if (aiWidth <= 0 || aiHeight <= 0 || aiWidth > 4096 || aiHeight > 4096)
        return false;
    akRGBA.assign((size_t)aiWidth * aiHeight * 4, '\0');
    UInt8* pOut = (UInt8*)&akRGBA[0];
    const UInt8* pIn = p + 128;
    const UInt8* pEnd = p + akData.size();
    if (!(kuiFlags & 4) && (kuiBits == 16 || kuiBits == 24 || kuiBits == 32))
    {
        const UInt32 kuiR = auiHeader[22], kuiG = auiHeader[23], kuiB = auiHeader[24];
        const UInt32 kuiA = (kuiFlags & 1) ? auiHeader[25] : 0;
        const int kiBytes = (int)kuiBits / 8;
        if (pIn + (size_t)aiWidth * aiHeight * kiBytes > pEnd)
            return false;
        auto Channel = [](UInt32 v, UInt32 m) -> UInt8 {
            if (!m)
                return 255;
            int iShift = 0;
            while (!((m >> iShift) & 1))
                ++iShift;
            return (UInt8)(((v & m) >> iShift) * 255 / (m >> iShift));
        };
        for (int i = 0; i < aiWidth * aiHeight; ++i, pIn += kiBytes, pOut += 4)
        {
            UInt32 v = 0;
            memcpy(&v, pIn, kiBytes);
            pOut[0] = Channel(v, kuiR);
            pOut[1] = Channel(v, kuiG);
            pOut[2] = Channel(v, kuiB);
            pOut[3] = kuiA ? Channel(v, kuiA) : 255;
        }
        return true;
    }
    bool kbDXT1 = kuiFourCC == 0x31545844, kbDXT3 = kuiFourCC == 0x33545844, kbDXT5 = kuiFourCC == 0x35545844;
    if ((kuiFlags & 4) && kuiFourCC == 0x30315844 && pIn + 20 <= pEnd)   // "DX10": a further header names the format
    {
        UInt32 uiFormat;
        memcpy(&uiFormat, pIn, 4);
        pIn += 20;
        kbDXT1 = uiFormat == 71 || uiFormat == 72;
        kbDXT3 = uiFormat == 74 || uiFormat == 75;
        kbDXT5 = uiFormat == 77 || uiFormat == 78;
    }
    if (!(kuiFlags & 4) || !(kbDXT1 || kbDXT3 || kbDXT5))
        return false;
    const int kiBlock = kbDXT1 ? 8 : 16;
    for (int by = 0; by < (aiHeight + 3) / 4; ++by)
        for (int bx = 0; bx < (aiWidth + 3) / 4; ++bx, pIn += kiBlock)
        {
            if (pIn + kiBlock > pEnd)
                return false;
            UInt8 aucAlpha[16];
            for (int i = 0; i < 16; ++i)
                aucAlpha[i] = 255;
            const UInt8* pColor = pIn + (kbDXT1 ? 0 : 8);
            if (kbDXT3)
                for (int i = 0; i < 16; ++i)
                    aucAlpha[i] = (UInt8)(((pIn[i / 2] >> ((i & 1) * 4)) & 15) * 17);
            else if (kbDXT5)
            {
                UInt32 auiA[8] = {pIn[0], pIn[1]};
                for (int i = 2; i < 8; ++i)
                    auiA[i] = auiA[0] > auiA[1] ? ((8 - i) * auiA[0] + (i - 1) * auiA[1]) / 7
                              : i < 6           ? ((6 - i) * auiA[0] + (i - 1) * auiA[1]) / 5
                              : i == 6          ? 0
                                                : 255;
                UInt64 ullBits = 0;
                for (int i = 0; i < 6; ++i)
                    ullBits |= (UInt64)pIn[2 + i] << (8 * i);
                for (int i = 0; i < 16; ++i)
                    aucAlpha[i] = (UInt8)auiA[(ullBits >> (3 * i)) & 7];
            }
            const UInt16 kuc0 = (UInt16)(pColor[0] | (pColor[1] << 8)), kuc1 = (UInt16)(pColor[2] | (pColor[3] << 8));
            UInt8 aac[4][4];
            for (int c = 0; c < 3; ++c)
            {
                const UInt32 a = Color565(kuc0, c), b = Color565(kuc1, c);
                aac[0][c] = (UInt8)a;
                aac[1][c] = (UInt8)b;
                if (kuc0 > kuc1 || !kbDXT1)
                {
                    aac[2][c] = (UInt8)((2 * a + b) / 3);
                    aac[3][c] = (UInt8)((a + 2 * b) / 3);
                }
                else
                {
                    aac[2][c] = (UInt8)((a + b) / 2);
                    aac[3][c] = 0;
                }
            }
            for (int k = 0; k < 4; ++k)
                aac[k][3] = 255;
            if (kbDXT1 && kuc0 <= kuc1)
                aac[3][3] = 0;
            const UInt32 kuiIdx = pColor[4] | (pColor[5] << 8) | (pColor[6] << 16) | ((UInt32)pColor[7] << 24);
            for (int i = 0; i < 16; ++i)
            {
                const int x = bx * 4 + (i & 3), y = by * 4 + (i >> 2);
                if (x >= aiWidth || y >= aiHeight)
                    continue;
                UInt8* q = pOut + ((size_t)y * aiWidth + x) * 4;
                const UInt8* c = aac[(kuiIdx >> (2 * i)) & 3];
                q[0] = c[0];
                q[1] = c[1];
                q[2] = c[2];
                q[3] = (UInt8)(c[3] * aucAlpha[i] / 255);
            }
        }
    return true;
}

NiPointer<NiTexture> s_spRibbonGlow;   // the ribbon's whitish part, laid untinted over the fill

// apSource: the game's own texture of a ribbon, as the tile loaded it; its file is read again here.
NiTexture* GreyRibbon(NiTexture* apSource)
{
    static NiPointer<NiTexture> s_sp;
    static bool s_bTried = false;
    if (s_sp || s_bTried)
        return s_sp;
    NiSourceTexture* pSource = apSource && NiRTTI::IsKindOf(&NiSourceTexture::ms_RTTI, apSource)
                                   ? (NiSourceTexture*)apSource : 0;
    const char* pcPath = pSource ? pSource->GetPlatformSpecificFilename() : 0;
    if (!pcPath || !*pcPath)
        pcPath = pSource ? pSource->GetFilename() : 0;
    if (!pcPath || !*pcPath)
        return 0;   // not loaded yet: next frame
    s_bTried = true;
    int iWidth = 0, iHeight = 0;
    std::string kFile, kRGBA;
    // the way the texture loader reads it (NiDX9SourceTextureData::LoadTextureFile)
    char acPath[260];
    strncpy(acPath, pcPath, sizeof(acPath) - 1);
    acPath[sizeof(acPath) - 1] = 0;
    NiStandardizeFilePath(acPath);
    NiFile* pFile = NiFile::GetFile(acPath, NiFile::READ_ONLY, 0x8000);
    if (pFile && pFile->operator bool() && pFile->GetFileSize())
    {
        kFile.resize(pFile->GetFileSize());
        pFile->NiBinaryStream::Read(&kFile[0], (UInt32)kFile.size());
    }
    delete pFile;
    NiPixelData* pData = 0;
    if (DecodeDDS(kFile, iWidth, iHeight, kRGBA))
    {
        // brightness as the brightest channel, stretched so the brightest pixel is white
        int iTop = 1;
        for (size_t i = 0; i < kRGBA.size(); i += 4)
            for (int c = 0; c < 3; ++c)
                iTop = (UInt8)kRGBA[i + c] > iTop ? (UInt8)kRGBA[i + c] : iTop;
        pData = new NiPixelData(iWidth, iHeight, NiPixelFormat::RGBA32);
        UInt8* pPixel = pData->GetPixels();
        for (size_t i = 0; i < kRGBA.size(); i += 4, pPixel += 4)
        {
            int iL = 0;
            for (int c = 0; c < 3; ++c)
                iL = (UInt8)kRGBA[i + c] > iL ? (UInt8)kRGBA[i + c] : iL;
            pPixel[0] = pPixel[1] = pPixel[2] = (UInt8)(iL * 255 / iTop);
            pPixel[3] = (UInt8)kRGBA[i + 3];
        }
        // the glow at the ends is the ribbon going white, which a tint can't give: keep it as white with the
        // ribbon's whiteness (its dimmest channel) as alpha
        NiPixelData* pGlow = new NiPixelData(iWidth, iHeight, NiPixelFormat::RGBA32);
        UInt8* pG = pGlow->GetPixels();
        for (size_t i = 0; i < kRGBA.size(); i += 4, pG += 4)
        {
            int iMin = 255;
            for (int c = 0; c < 3; ++c)
                iMin = (UInt8)kRGBA[i + c] < iMin ? (UInt8)kRGBA[i + c] : iMin;
            pG[0] = pG[1] = pG[2] = 255;
            pG[3] = (UInt8)(iMin * (UInt8)kRGBA[i + 3] / 255);
        }
        pGlow->MarkAsChanged();
        NiTexture::FormatPrefs kGlowPrefs;
        kGlowPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
        kGlowPrefs.m_eAlphaFmt = NiTexture::FormatPrefs::SMOOTH;
        kGlowPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
        s_spRibbonGlow = NiSourceTexture::Create(pGlow, kGlowPrefs);
        printf("Survival: bar fill from %s, %dx%d\n", pcPath, iWidth, iHeight);
    }
    else
    {
        UInt32 auiHead[32] = {};
        memcpy(auiHead, kFile.data(), kFile.size() < sizeof(auiHead) ? kFile.size() : sizeof(auiHead));
        printf("Survival: can't read the ribbon %s (%u bytes, flags %08x, fourcc %08x, bits %u); the bar fill is "
               "plain grey\n",
               pcPath, (unsigned)kFile.size(), auiHead[20], auiHead[21], auiHead[22]);
        const int kiWidth = 8, kiHeight = 16;
        pData = new NiPixelData(kiWidth, kiHeight, NiPixelFormat::RGBA32);
        UInt8* pPixel = pData->GetPixels();
        for (int y = 0; y < kiHeight; ++y)
        {
            const float t = (y + 0.5f) / kiHeight;
            float f = 0.92f - 0.42f * t + 0.22f * expf(-((t - 0.22f) / 0.12f) * ((t - 0.22f) / 0.12f));
            if (t < 0.1f || t > 0.9f)
                f *= 0.6f;
            const UInt8 kuc = (UInt8)(255.0f * (f < 0.0f ? 0.0f : (f > 1.0f ? 1.0f : f)));
            for (int x = 0; x < kiWidth; ++x, pPixel += 4)
            {
                pPixel[0] = pPixel[1] = pPixel[2] = kuc;
                pPixel[3] = 255;
            }
        }
    }
    fflush(stdout);
    pData->MarkAsChanged();
    NiTexture::FormatPrefs kPrefs;
    kPrefs.m_ePixelLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    kPrefs.m_eMipMapped = NiTexture::FormatPrefs::NO;
    s_sp = NiSourceTexture::Create(pData, kPrefs);
    return s_sp;
}

void ApplyBarColor(Tile* apFull, UInt32 auiColor)
{
    apFull->Set(Tile::eRed, (float)((auiColor >> 16) & 0xFF));
    apFull->Set(Tile::eGreen, (float)((auiColor >> 8) & 0xFF));
    apFull->Set(Tile::eBlue, (float)(auiColor & 0xFF));
}

// Every frame: the tile puts its own texture back when it reloads it.
void UseTexture(Tile* apTile, NiTexture* apTexture)
{
    NiNode* pNode = apTile ? apTile->GetModel() : 0;
    NiAVObject* pShape = pNode && pNode->GetChildCount() ? pNode->GetAt(0) : 0;
    NiTexturingProperty* pTex = pShape ? (NiTexturingProperty*)pShape->GetProperty(NiProperty::TEXTURING) : 0;
    if (pTex && apTexture && pTex->GetBaseTexture() && pTex->GetBaseTexture() != apTexture)
        pTex->SetBaseTexture(apTexture);
}

void UseGreyRibbon(Tile* apFull, Tile* apGlow)
{
    NiNode* pNode = apFull->GetModel();
    NiAVObject* pShape = pNode && pNode->GetChildCount() ? pNode->GetAt(0) : 0;
    NiTexturingProperty* pTex = pShape ? (NiTexturingProperty*)pShape->GetProperty(NiProperty::TEXTURING) : 0;
    UseTexture(apFull, GreyRibbon(pTex ? pTex->GetBaseTexture() : 0));
    if (apGlow)
    {
        apGlow->Set(Tile::eVisible, s_spRibbonGlow ? 2.0f : 1.0f);
        UseTexture(apGlow, s_spRibbonGlow);
    }
}

// A tile's tint goes into its material's emissive colour, but the HUD's lighting adds the ambient and diffuse ones on
// top, so a dark tint only dims the ribbon. With those black the tint is the colour, times the ribbon.
void TintOnly(Tile* apTile)
{
    NiNode* pNode = apTile->GetModel();
    for (UInt32 i = 0; pNode && i < pNode->GetChildCount(); ++i)
        if (NiAVObject* pChild = pNode->GetAt(i))
            if (NiMaterialProperty* pMat = (NiMaterialProperty*)pChild->GetProperty(NiProperty::MATERIAL))
                if (pMat->GetAmbientColor() != NiColor::BLACK || pMat->GetDiffuseColor() != NiColor::BLACK)
                {
                    pMat->SetAmbientColor(NiColor::BLACK);
                    pMat->SetDiffuseColor(NiColor::BLACK);
                }
}

bool ShowBar(int aiNeed)
{
    return bSurvival.uValue.b && NeedOn(aiNeed) && iSurvivalBars.uValue.i != 2 &&
           (iSurvivalBars.uValue.i == 0 || s_kState.afNeed[aiNeed] < 50.0f);
}

// The game-style bars: the HUD's own ribbon art, built from menu XML into the HUD next to health, magicka and fatigue,
// so they scale, fade and hide with it. Each sits one row above the last.
const char* GameBarXML()
{
    static std::string s_k;
    if (!s_k.empty())
        return s_k.c_str();
    struct Look { const char* pcRibbon; int iRed, iGreen, iBlue; };
    static const Look kaLook[NEED_COUNT] = {{"fatigue", 255, 205, 140}, {"fatigue", 150, 230, 255}, {"fatigue", 215, 165, 255}};
    char acBuf[2048];
    s_k = "<rect name=\"idk64_survival\"><locus>2</locus><x>0</x><y>0</y>";
    for (int n = 0; n < NEED_COUNT; ++n)
    {
        const Look& k = kaLook[n];
        snprintf(acBuf, sizeof(acBuf),
                 "<image name=\"idk64_need%d\"><filename>Menus\\HUD\\hud_ribbon_%s_empty.dds</filename><depth>1</depth>"
                 "<width>189</width><height>16</height><locus>2</locus><x>0</x><y>0</y><visible>1</visible>"
                 "<image name=\"idk64_need%d_full\"><filename>Menus\\HUD\\hud_ribbon_%s_full.dds</filename>"
                 "<visible><copy src=\"me()\" trait=\"user0\"/><gt>0</gt></visible><depth>1</depth>"
                 "<width><copy src=\"me()\" trait=\"user0\"/><max>0</max><min>1</min><mul>163</mul></width>"
                 "<height>11</height><locus>2</locus><x>11</x><y>2</y><user0>1.0</user0>"
                 "<red>%d</red><green>%d</green><blue>%d</blue>"
                 "<image name=\"idk64_need%d_glow\"><filename>Menus\\HUD\\hud_ribbon_%s_full.dds</filename>"
                 "<visible>1</visible><depth>1</depth><locus>2</locus><x>0</x><y>0</y>"
                 "<width><copy src=\"parent()\" trait=\"width\"/></width>"
                 "<height><copy src=\"parent()\" trait=\"height\"/></height></image></image>"
                 "<image name=\"idk64_need%d_edge\"><filename>Menus\\Shared\\ribbon_slider.dds</filename><visible>2</visible>"
                 "<depth>2</depth><width>12</width><height>14</height>"
                 "<x><copy src=\"idk64_need%d_full\" trait=\"x\"/><add src=\"idk64_need%d_full\" trait=\"width\"/></x>"
                 "<y>0</y></image></image>",
                 n, k.pcRibbon, n, k.pcRibbon, k.iRed, k.iGreen, k.iBlue, n, k.pcRibbon, n, n, n);
        s_k += acBuf;
    }
    s_k += "</rect>";
    return s_k.c_str();
}

// False if the bars can't go into this HUD, so the movable ones stand in.
bool UpdateGameBars(bool abUse)
{
    // the lookup gives the menu's tile; the menu hangs off it
    Tile* pHudTile = Tile::GetMenuByClass(Interface::eHUDMainMenu);
    HUDMainMenu* pHud = pHudTile && !pHudTile->IsMenuDeleting() ? dynamic_cast<HUDMainMenu*>(pHudTile->GetMenu()) : 0;
    Tile* pHealth = pHud ? pHud->GetHealthBar() : 0;
    Tile* pBar = pHealth ? pHealth->GetParent() : 0;
    Tile* pBars = pBar ? pBar->GetParent() : 0;
    static Tile* s_pLogged = 0;
    if (pBars != s_pLogged)
    {
        s_pLogged = pBars;
        printf("SurvivalHUD: hud %p health %s bar %s holder %s\n", (void*)pHud,
               pHealth && pHealth->GetName() ? pHealth->GetName() : "-", pBar && pBar->GetName() ? pBar->GetName() : "-",
               pBars && pBars->GetName() ? pBars->GetName() : "-");
        fflush(stdout);
    }
    if (!pBars)
        return false;
    Tile* pRoot = pBars->GetChildByName("idk64_survival");
    bool bAny = false;
    for (int n = 0; n < NEED_COUNT && !bAny; ++n)
        bAny = abUse && ShowBar(n);
    if (!bAny)
    {
        if (pRoot)
            pRoot->Set(Tile::eVisible, 1.0f);
        return true;
    }
    if (!pRoot)
    {
        static bool s_bFailed = false;
        if (s_bFailed)
            return false;
        pRoot = pBars->ReadXMLText("idk64_survival.xml", GameBarXML());
        if (!pRoot)
        {
            s_bFailed = true;
            printf("SurvivalHUD: can't read the bar XML\n");
            return false;
        }
        int iCount = 0;
        for (int n = 0; n < NEED_COUNT; ++n)
        {
            char acName[32];
            snprintf(acName, sizeof(acName), "idk64_need%d", n);
            iCount += pRoot->GetChildByName(acName) ? 1 : 0;
        }
        printf("SurvivalHUD: made bars under %s (%d of %d found), parent %s\n", pBars->GetName() ? pBars->GetName() : "-",
               iCount, NEED_COUNT, pRoot->GetParent() && pRoot->GetParent()->GetName() ? pRoot->GetParent()->GetName() : "-");
        fflush(stdout);
    }
    pRoot->Set(Tile::eVisible, 2.0f);
    pRoot->Set(Tile::eX, fSurvivalBarX.uValue.f);
    pRoot->Set(Tile::eY, fSurvivalBarY.uValue.f);
    char acName[32];
    int iRow = 0;
    for (int n = 0; n < NEED_COUNT; ++n)
    {
        snprintf(acName, sizeof(acName), "idk64_need%d", n);
        Tile* pNeed = pRoot->GetChildByName(acName);
        snprintf(acName, sizeof(acName), "idk64_need%d_full", n);
        Tile* pFull = pRoot->GetChildByName(acName);
        if (!pNeed || !pFull)
            continue;
        const bool bShow = ShowBar(n);
        pNeed->Set(Tile::eVisible, bShow ? 2.0f : 1.0f);
        if (!bShow)
            continue;
        pNeed->Set(Tile::eY, -18.0f * (float)++iRow);
        static UInt32 s_auiColor[NEED_COUNT] = {};
        static Tile* s_apColored[NEED_COUNT] = {};
        if (s_apColored[n] != pFull || s_auiColor[n] != BarColor(n))
        {
            s_apColored[n] = pFull;
            s_auiColor[n] = BarColor(n);
            ApplyBarColor(pFull, s_auiColor[n]);
        }
        TintOnly(pFull);   // every frame: a new texture can bring a new shape
        snprintf(acName, sizeof(acName), "idk64_need%d_glow", n);
        UseGreyRibbon(pFull, pRoot->GetChildByName(acName));
        pFull->Set(Tile::eUser0, s_kState.afNeed[n] / 100.0f);
    }
    return true;
}

// Three thin bars above the game's own, which the HUD editor (F10) can move; or, by default, bars in the game's style.
void UpdateBars()
{
    const bool bGameStyle = iSurvivalBarStyle.uValue.i == 0 && UpdateGameBars(true);
    if (!bGameStyle)
        UpdateGameBars(false);
    hfw::WidgetManager& rWidgets = hfw::WidgetManager::Get();
    for (int n = 0; n < NEED_COUNT; ++n)
    {
        const std::string kId = std::string("Survival.") + kaName[n];
        const bool bShow = !bGameStyle && ShowBar(n);
        if (!bShow)
        {
            rWidgets.Remove(kId);
            continue;
        }
        if (!rWidgets.Exists(kId) && rWidgets.Create(kId, hfw::WidgetType::Bar, 26.0f, -108.0f + 12.0f * n, 150.0f, 7.0f))
            rWidgets.Modify(kId, [&](hfw::Widget& w) {
                w.anchor = hfw::Anchor::BottomLeft;
                w.bgColor = {0, 0, 0, 150};
                w.borderColor = {0, 0, 0, 200};
                w.borderThickness = 1.0f;
                w.smoothTime = 0.4f;
                w.hideInMenus = true;
            });
        const float fValue = s_kState.afNeed[n] / 100.0f;
        const UInt32 kuiColor = BarColor(n);
        rWidgets.Modify(kId, [&](hfw::Widget& w) {
            w.color = {(uint8_t)(kuiColor >> 16), (uint8_t)(kuiColor >> 8), (uint8_t)kuiColor, 230};
            w.value = fValue;
            w.current = s_kState.afNeed[n];
            w.maximum = 100.0f;
        });
    }
}

std::string Lower(const char* apText)
{
    std::string k = apText ? apText : "";
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    return k;
}

void Restore(int aiNeed, float afAmount)
{
    float& r = s_kState.afNeed[aiNeed];
    r = r + afAmount * fSurvivalFood.uValue.f;
    if (r > 100.0f)
        r = 100.0f;
}

// ---- Water and bottles

std::string LowerName(TESForm* apForm)
{
    TESFullName* pName = dynamic_cast<TESFullName*>(apForm);
    return Lower(pName ? pName->GetFullName() : "");
}

bool IsDrinkName(const std::string& akName)
{
    static const char* const kaDrinks[] = {"water", "wine", "ale", "mead", "beer", "milk", "brandy", "tea",
                                           "juice", "flin", "shein", "sujamma", "surilie", "tamika", "cider",
                                           "rum", "grog", "drink", 0};
    for (const char* const* p = kaDrinks; *p; ++p)
        if (akName.find(*p) != std::string::npos)
            return true;
    return false;
}

// A drink of the game's own to take the bottle from: one named water first, else wine, ale or mead.
AlchemyItem* SourceDrink()
{
    AlchemyItem* apFound[2] = {0, 0};
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p; p = p->GetNext())
    {
        if (p->GetFormType() != ALCH_ID || p->GetDelete() || (p->GetFormID() >> 24) == 0xFF)
            continue;
        AlchemyItem* pPotion = (AlchemyItem*)p;
        if (!pPotion->IsFood() || !*pPotion->GetModel())
            continue;
        const std::string kName = Lower(pPotion->GetFullName());
        if (!apFound[0] && kName.find("water") != std::string::npos)
            apFound[0] = pPotion;
        else if (!apFound[1] && IsDrinkName(kName))
            apFound[1] = pPotion;
    }
    return apFound[0] ? apFound[0] : apFound[1];
}

TESForm* MadeForm(UInt32 auiID, UInt8 aeType)
{
    TESForm* pForm = auiID ? TESForm::GetFormByNumericID(auiID) : 0;
    return pForm && pForm->GetFormType() == aeType ? pForm : 0;
}

TESForm* CloneOf(TESForm* apSource)
{
    TESForm* pClone = TESDataHandler::CreateFormOfType(apSource->GetFormType());
    if (!pClone)
        return 0;
    pClone->Copy(apSource);
    pDataHandler->AddFormToDataHandler(pClone);
    pSaveLoadGame->AddCreatedBaseObject(pClone);
    return pClone;
}

// "Empty Bottle": a misc item without a script, made to look like the source drink's bottle.
TESObjectMISC* EmptyBottle()
{
    if (TESForm* pMade = MadeForm(s_kState.uiEmptyBottle, MISC_ID))
        return (TESObjectMISC*)pMade;
    AlchemyItem* pDrink = SourceDrink();
    TESObjectMISC* pBase = 0;
    for (TESObject* p = pDataHandler->GetObjectList()->GetFirst(); p && pDrink && !pBase; p = p->GetNext())
        if (p->GetFormType() == MISC_ID && !p->GetDelete() && (p->GetFormID() >> 24) != 0xFF &&
            !((TESObjectMISC*)p)->GetFormScript() && !(p->GetFormFlags() & TESForm::kFormFlags_QuestItem))
            pBase = (TESObjectMISC*)p;
    TESObjectMISC* pBottle = pBase ? (TESObjectMISC*)CloneOf(pBase) : 0;
    if (!pBottle)
        return 0;
    pBottle->SetFullName("Empty Bottle");
    pBottle->SetModel(pDrink->GetModel());
    pBottle->SetTextureName(pDrink->GetTextureName());
    pBottle->SetFormWeight(pDrink->GetFormWeight());
    pBottle->SetFormValue(1);
    pBottle->SetFormFlags(pBottle->GetFormFlags() & ~TESForm::kFormFlags_QuestItem);
    s_kState.uiEmptyBottle = pBottle->GetFormID();
    return pBottle;
}

// "Bottle of Water": the source drink with one small effect, restoring 5 points of fatigue.
AlchemyItem* WaterBottle()
{
    if (TESForm* pMade = MadeForm(s_kState.uiWaterBottle, ALCH_ID))
        return (AlchemyItem*)pMade;
    AlchemyItem* pDrink = SourceDrink();
    AlchemyItem* pWater = pDrink ? (AlchemyItem*)CloneOf(pDrink) : 0;
    if (!pWater)
        return 0;
    pWater->SetFullName("Bottle of Water");
    pWater->SetFormScript(0);
    if (EffectSetting* pRestore = EffectSettingCollection::GetEffectSetting(MagicSystem::RESTORE_FATIGUE))
    {
        ((EffectItemList*)pWater)->RemoveAll();
        EffectItem* pEffect = new EffectItem(pRestore);
        pEffect->SetMagnitude(5);
        pEffect->SetDuration(0);
        pEffect->SetRange(MagicSystem::SELF);
        ((EffectItemList*)pWater)->AddTail(pEffect);
    }
    s_kState.uiWaterBottle = pWater->GetFormID();
    return pWater;
}

// Whether the player stands in water or looks at it close by: the cell's water surface, where the land is below it.
bool AtWater()
{
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    if (!pCell || !pCell->HasWater())
        return false;
    const float fWater = pCell->GetWaterHeight();
    const NiPoint3& rFeet = pPlayer->GetLocationOnReference();
    if (rFeet.z < fWater && rFeet.z > fWater - 200.0f)
        return true;
    const NiPoint3& rAngle = pPlayer->GetAngleOnReference();   // x: pitch, down is positive; z: heading
    const NiPoint3 kEye(rFeet.x, rFeet.y, rFeet.z + 110.0f);
    const float fDown = sinf(rAngle.x);
    if (fDown <= 0.05f || kEye.z <= fWater)
        return false;
    const float fAlong = (kEye.z - fWater) / fDown;   // distance along the look to the surface
    if (fAlong > 260.0f)
        return false;
    const float fFlat = fAlong * cosf(rAngle.x);
    NiPoint3 kHit(kEye.x + sinf(rAngle.z) * fFlat, kEye.y + cosf(rAngle.z) * fFlat, fWater);
    float fLand = 0.0f;
    return !pCell->GetInterior() && tes && tes->GetLandHeight(kHit, fLand) ? fLand < fWater - 5.0f : true;
}

void DrinkOrFill(bool abFill)
{
    InventoryChanges* pInventory = pPlayer->GetExtra()->GetContainerChanges();
    TESObjectMISC* pEmpty = (TESObjectMISC*)MadeForm(s_kState.uiEmptyBottle, MISC_ID);
    const SInt32 iEmpty = pEmpty && pInventory ? pInventory->GetObjectCount(pEmpty) : 0;
    if ((abFill || s_kState.afNeed[THIRST] >= 90.0f) && iEmpty > 0)
    {
        if (AlchemyItem* pWater = WaterBottle())
        {
            pPlayer->RemoveItem(pEmpty, 0, iEmpty, false, false, 0, 0, 0, true, false);
            pPlayer->AddBoundObjectItem(pWater, 0, iEmpty);
            char sz[96];
            snprintf(sz, sizeof(sz), iEmpty == 1 ? "You fill a bottle with water." : "You fill %d bottles with water.",
                     (int)iEmpty);
            Interface::ShowText(sz, 0, 1, -1.0f);
        }
        return;
    }
    if (s_kState.afNeed[THIRST] >= 100.0f)
    {
        Interface::ShowText("You aren't thirsty.", 0, 1, -1.0f);
        return;
    }
    Restore(THIRST, 25.0f);
    Interface::ShowText("You drink some water.", 0, 1, -1.0f);
    if (AlchemyItem* pWater = (AlchemyItem*)MadeForm(s_kState.uiWaterBottle, ALCH_ID))
        pPlayer->PlayPickUpSound(pWater, true, true);
}

void UpdateWater()
{
    if (s_kState.iBottlesToGive > 0)
    {
        if (TESObjectMISC* pEmpty = EmptyBottle())
            pPlayer->AddBoundObjectItem(pEmpty, 0, s_kState.iBottlesToGive);
        s_kState.iBottlesToGive = 0;
    }
    static bool s_bWasDown = false;
    const bool bDown = bSurvivalWater.uValue.b && iSurvivalDrinkKey.uValue.i > 0 &&
                       hfw::game::IsKeyDown((uint16_t)iSurvivalDrinkKey.uValue.i);
    const bool bPressed = bDown && !s_bWasDown;
    s_bWasDown = bDown;
    if (!bPressed || camping::IsPlacing() || Interface::GetMenuMode() || Interface::GetActivateREFR() || !AtWater())
        return;
    const bool bShift = hfw::game::IsKeyDown(0x2A) || hfw::game::IsKeyDown(0x36);
    DrinkOrFill(bShift);
    UpdateStages(true);
    ApplyPenalties();
}
}   // namespace

void survival::Update()
{
    if (!pPlayer || !pPlayer->Get3D(false))
        return;
    const double dNow = GameHours();
    double dPassed = s_kState.dLastHours < 0.0 ? 0.0 : dNow - s_kState.dLastHours;
    // a save from another time, or a clock set back: start counting from here
    if (dPassed < 0.0 || dPassed > 24.0 * 14)
        dPassed = 0.0;
    s_kState.dLastHours = dNow;
    if (bSurvival.uValue.b && dPassed > 0.0)
    {
        // asleep in a bed: tiredness recovers instead
        const bool bAsleep = pPlayer->IsSleepingorResting() && pPlayer->IsSleeping();
        // each whole hour slept outdoors may bring something to the camp
        if (bAsleep)
            for (double h = floor(dNow - dPassed) + 1.0; h <= dNow; h += 1.0)
                if (camping::OnHourSlept())
                    break;
        for (int n = 0; n < NEED_COUNT; ++n)
        {
            if (!NeedOn(n))
                continue;
            float& r = s_kState.afNeed[n];
            if (n == SLEEP && bAsleep)
            {
                // outdoors a night's sleep rests less, unless in a tent
                const float fRestHours = fSurvivalSleepRestHours.uValue.f < 1.0f ? 1.0f : fSurvivalSleepRestHours.uValue.f;
                r += (float)(dPassed * 100.0 / fRestHours) * camping::RestFactor();
            }
            else
                r -= (float)(dPassed * 100.0 / HoursToEmpty(n));
            r = r < 0.0f ? 0.0f : (r > 100.0f ? 100.0f : r);
        }
    }
    UpdateStages(true);
    ApplyPenalties();
    UpdateBars();
    if (bSurvival.uValue.b)
    {
        UpdateWater();
        camping::Update();
    }
}

void survival::OnConsumed(TESForm* apItem)
{
    if (!bSurvival.uValue.b || !apItem)
        return;
    float fMealHunger = 0.0f, fMealThirst = 0.0f;
    if (apItem->GetFormType() == INGR_ID)
    {
        IngredientItem* pIngredient = (IngredientItem*)apItem;
        if (!pIngredient->IsFood())
            return;
        // heavier food fills more: an apple about a fifth, a leg of mutton about a third
        float fAmount = pIngredient->GetFormWeight() * 40.0f;
        Restore(HUNGER, fAmount < 8.0f ? 8.0f : (fAmount > 35.0f ? 35.0f : fAmount));
    }
    else if (cooking::Eaten(apItem, fMealHunger, fMealThirst))
    {
        Restore(HUNGER, fMealHunger);
        Restore(THIRST, fMealThirst);
    }
    else if (apItem->GetFormType() == ALCH_ID)
    {
        AlchemyItem* pPotion = (AlchemyItem*)apItem;
        if (!pPotion->IsFood())
        {
            Restore(THIRST, 5.0f);   // a potion is a sip
        }
        else
        {
            const bool bDrink = IsDrinkName(Lower(pPotion->GetFullName()));
            if (bDrink)
            {
                Restore(THIRST, 35.0f);
                Restore(HUNGER, 3.0f);
                if (bSurvivalBottles.uValue.b && pPotion->GetFormID() != s_kState.uiEmptyBottle)
                    ++s_kState.iBottlesToGive;   // given next frame, outside the game's own handling of the drink
            }
            else
                Restore(HUNGER, 15.0f);
        }
    }
    UpdateStages(true);
    ApplyPenalties();
}

void survival::Save(OBSESerializationInterface* apIntfc)
{
    apIntfc->OpenRecord('IDKS', 2);
    apIntfc->WriteRecordData(s_kState.afNeed, sizeof(s_kState.afNeed));
    apIntfc->WriteRecordData(s_kState.aiTaken, sizeof(s_kState.aiTaken));
    apIntfc->WriteRecordData(&s_kState.dLastHours, sizeof(s_kState.dLastHours));
    apIntfc->WriteRecordData(&s_kState.uiEmptyBottle, sizeof(UInt32));   // version 2
    apIntfc->WriteRecordData(&s_kState.uiWaterBottle, sizeof(UInt32));
    camping::Save(apIntfc);
    cooking::Save(apIntfc);
    alchemybench::Save(apIntfc);
}

void survival::Load(OBSESerializationInterface* apIntfc, UInt32 auiLength)
{
    Reset();
    State kRead;
    if (auiLength < sizeof(kRead.afNeed) + sizeof(kRead.aiTaken) + sizeof(kRead.dLastHours))
        return;
    apIntfc->ReadRecordData(kRead.afNeed, sizeof(kRead.afNeed));
    apIntfc->ReadRecordData(kRead.aiTaken, sizeof(kRead.aiTaken));
    apIntfc->ReadRecordData(&kRead.dLastHours, sizeof(kRead.dLastHours));
    for (int n = 0; n < NEED_COUNT; ++n)
    {
        float f = kRead.afNeed[n];
        s_kState.afNeed[n] = !(f == f) ? 100.0f : (f < 0.0f ? 0.0f : (f > 100.0f ? 100.0f : f));
        s_kState.aiStage[n] = StageOf(s_kState.afNeed[n]);
    }
    memcpy(s_kState.aiTaken, kRead.aiTaken, sizeof(kRead.aiTaken));   // already in the save's attributes
    const UInt32 uiBase = sizeof(kRead.afNeed) + sizeof(kRead.aiTaken) + sizeof(kRead.dLastHours);
    if (auiLength >= uiBase + 2 * sizeof(UInt32))
    {
        // created forms get new ids when a save loads; ResolveRefID maps the saved ones
        UInt32 auiIDs[2] = {};
        apIntfc->ReadRecordData(auiIDs, sizeof(auiIDs));
        for (int i = 0; i < 2; ++i)
            if (auiIDs[i] && !apIntfc->ResolveRefID(auiIDs[i], &auiIDs[i]))
                auiIDs[i] = 0;
        s_kState.uiEmptyBottle = auiIDs[0];
        s_kState.uiWaterBottle = auiIDs[1];
    }
    s_kState.dLastHours = -1.0;   // counted again from the loaded game's time
}

void survival::Reset()
{
    s_kState = State();
    camping::Reset();
    cooking::Reset();
    alchemybench::Reset();
}
