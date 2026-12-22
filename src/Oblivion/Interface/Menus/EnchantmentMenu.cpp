// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/EnchantmentMenu.cpp).
#include "BSShared/BSUtilities.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"
#include "TESShared/MenuGameSettings.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FBE60 XB1.2.1 ? PC1.2 0x009FBB80 PC1.1 0x009CB630 PC1.0 0x009BB880 XB1.0 ?.
// DEST PC1.2.1 0x00A24B10 XB1.2.1 ? PC1.2 0x00A24830 PC1.1 0x009F9910 PC1.0 0x009E8290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B2CC XB1.2.1 ? PC1.2 0x00B3B2CC PC1.1 0x00AFBF58 PC1.0 0x00AE2958 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSigilStoneUseFactor("fSigilStoneUseFactor", 1.0f);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A14A0 XB1.2.1 0x8230BC68 PC1.2 0x005A1350 PC1.1 0x00593E90 PC1.0 0x00594090 XB1.0 ?.
void EnchantmentMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 2:
        pEnchantmentName = apTile;
        break;
    case 24:
        pEnchantmentNameBackground = apTile;
        break;
    case 3:
        pUsesIcon = apTile;
        break;
    case 4:
        pEnchantmentIcon = apTile;
        break;
    case 5:
        pEnchantmentGoldCost = apTile;
        break;
    case 13:
        pEnchantmentGoldCost2 = apTile;
        break;
    case 6:
        pKnownEffectList = apTile;
        break;
    case 7:
        pAddedEffectList = apTile;
        break;
    case 8:
        pFocus = apTile;
        break;
    case 9:
        pKnownEffectScroll = apTile;
        break;
    case 10:
        pKnownEffectMarker = apTile;
        break;
    case 12:
        pAddedEffectScroll = apTile;
        break;
    case 11:
        pAddedEffectMarker = apTile;
        break;
    case 14:
        pCreateButton = apTile;
        break;
    case 15:
        pExitButton = apTile;
        break;
    case 16:
        pKnownEffectListText = apTile;
        break;
    case 17:
        pAddedEffectListText = apTile;
        break;
    case 20:
        pItemRect = apTile;
        break;
    case 22:
        pSoulGemRect = apTile;
        break;
    case 25:
        pItemIcon = apTile;
        break;
    case 26:
        pSoulIcon = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A1990 XB1.2.1 0x8230BFD8 PC1.2 0x005A1840 PC1.1 0x00593FF0 PC1.0 0x005941F0 XB1.0 ?.
void EnchantmentMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 0x3E8 || aiID == 0x14 || aiID == 0x16 || aiID == 2 || aiID == 0x18)
    {
        if (!apTarget)
            return;
        pLastFocus = 0;
        if (pFocus)
        {
            SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
            pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - pFocus->GetFloat(Tile::eUser15)));
            float border = (float)(iinset * 2);
            pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
            pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
            float fOffset = (float)iinset;
            pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset);
            pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
            pFocus->Set(Tile::eVisible, 2.0f);
            pFocus->Set(Tile::eClips, 2.0f);
            pLastFocus = apTarget;
        }
    }
#ifndef XENON
    if ((SInt32)aiID >= 0x3E8 || aiID == 0x14 || aiID == 0x16 || aiID == 2 || aiID == 0x18 || aiID == 0xF || aiID == 0xE)
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A20C0 XB1.2.1 0x8230C288 PC1.2 0x005A1F70 PC1.1 0x00594810 PC1.0 0x00594A10 XB1.0 ?.
void EnchantmentMenu::DoIdle()
{
    if (pSoulGem)
        pSoulIcon->Set(Tile::eVisible, 2.0f);
    if (pItemEnchant)
        pItemIcon->Set(Tile::eVisible, 2.0f);
#ifdef XENON
    if (!kKeyboard.IsActive())
    {
        const char* pText = kKeyboard.GetResultText();
        if (pText)
        {
            if (!kKeyboard.WasCancelled())
            {
                pNameTextField->SetText(pText);
                ApplyName();
                bFirstNameEdit = 0;
            }
            kKeyboard.Release();
        }
    }
#else
    if (pNameTextField->EditingText())
    {
        pNameTextField->BlinkCursor();
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pEnchantment->SetFullName(text);
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A1B50 XB1.2.1 0x8230C378 PC1.2 0x005A1A00 PC1.1 0x00594180 PC1.0 0x00594380 XB1.0 ?.
void EnchantmentMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    pFocus->Set(Tile::eVisible, 1.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EnchantmentMenu::UpdateName()
{
    pEnchantmentName->Set(Tile::eString, pNameTextField->GetDisplayText());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A1D10 XB1.2.1 0x8230C600 PC1.2 0x005A1BC0 PC1.1 0x00594350 PC1.0 0x00594550 XB1.0 ?.
void EnchantmentMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetscroll;
    Tile* scrollBar;
    if ((SInt32)aiID >= 1000 && (SInt32)aiID < 3000)
    {
        ptargetscroll = pKnownEffectScroll;
        scrollBar = pKnownEffectMarker;
    }
    else if ((SInt32)aiID >= 3000)
    {
        ptargetscroll = pAddedEffectScroll;
        scrollBar = pAddedEffectMarker;
    }
    else
        return;
    if (ptargetscroll)
    {
        SInt32 iold_y = (SInt32)ptargetscroll->GetFloat(Tile::eUser7);
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        scrollBar->Set(Tile::eUser9, (float)-scroll);
        scrollBar->Set(Tile::eUser9, 0.0f);
        if (iold_y != ptargetscroll->GetFloat(Tile::eUser7))
        {
            Tile* ptargetmarker = (Tile*)apTarget;
            DoLeave(aiID, ptargetmarker);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
}

// GLOBAL PC1.2.1 0x00B389B0 XB1.2.1 ? PC1.2 0x00B389B0 PC1.1 0x00AF7ABC PC1.0 0x00ADF050 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoItem;

// FUNCTION PC1.2.1 0x005A1390 XB1.2.1 0x8230B568 PC1.2 0x005A1240 PC1.1 0x00593B00 PC1.0 0x00593D00 XB1.0 ?.
EnchantmentMenu::EnchantmentMenu()
{
    pEnchantmentName = 0;
    pUsesIcon = 0;
    pEnchantmentIcon = 0;
    pEnchantmentGoldCost = 0;
    pEnchantmentGoldCost2 = 0;
    pKnownEffectList = 0;
    pAddedEffectList = 0;
    pFocus = 0;
    pKnownEffectScroll = 0;
    pKnownEffectMarker = 0;
    pAddedEffectScroll = 0;
    pAddedEffectMarker = 0;
    pCreateButton = 0;
    pExitButton = 0;
    pKnownEffectListText = 0;
    pAddedEffectListText = 0;
    pItemRect = 0;
    pSoulGemRect = 0;
    pSoulGem = 0;
    pItemEnchant = 0;
    pEnchantableItem = 0;
    bFirstNameEdit = 1;
    bExceededMax = 0;
    pPlayerEffectList = 0;
    pEnchantment = new EnchantmentItem();
    pLastFocus = 0;
    pSoulIcon = 0;
    pItemIcon = 0;
    pNameTextField = new EditableTextField();
    iEnchantGoldCost = 0;
}

// FUNCTION PC1.2.1 0x005A1680 XB1.2.1 0x8230B760 PC1.2 0x005A1530 PC1.1 0x005944C0 PC1.0 0x005946C0 XB1.0 ?.
EnchantmentMenu::~EnchantmentMenu()
{
    delete (ItemChange*)pItemEnchant;
    delete (ItemChange*)pSoulGem;
    if (pPlayerEffectList)
    {
        ((BSSimpleList<void*>*)pPlayerEffectList)->RemoveAll();
        delete (BSSimpleList<void*>*)pPlayerEffectList;
    }
    delete pNameTextField;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A1740 XB1.2.1 0x8230BAE0 PC1.2 0x005A15F0 PC1.1 0x00593C20 PC1.0 0x00593E20 XB1.0 ?.
void EnchantmentMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eEnchantmentMenu);
    if (pTile)
    {
        EnchantmentMenu* pMenu = dynamic_cast<EnchantmentMenu*>(pTile->GetMenu());
        if (pMenu)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_ENCHANT);
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

#ifdef XENON
extern SettingT<GameSettingCollection> sEntryInstructions1;
extern SettingT<GameSettingCollection> sEntryInstructions2;
extern SettingT<GameSettingCollection> sEnchantedItem;
#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3160 XB1.2.1 0x8230BD98 PC1.2 0x005A3010 PC1.1 0x00595880 PC1.0 0x00595A80 XB1.0 ?.
void EnchantmentMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->SetEditing(0);
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pEnchantment->SetFullName(text);
    }
    else if (aiID == 2 || aiID == 0x18)
    {
#ifdef XENON
        // The Xbox takes the name from the on-screen keyboard; DoIdle collects the result.
        BSStringT<char> text;
        text.SPrintF("%s %s %s", sEntryInstructions1.uValue.str, sEnchantedItem.uValue.str, sEntryInstructions2.uValue.str);
        kKeyboard.Activate(31, bFirstNameEdit ? 0 : pEnchantmentName->GetString(Tile::eString), text.m_data);
        return;
#else
        ReadyTextField();
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pEnchantment->SetFullName(text);
#endif
    }
    switch (aiID)
    {
    case 0xF:
        if (pEnchantment)
            delete pEnchantment;
        Close();
        break;
    case 0x14:
        RepairMenu::Create(ENCHANTMENT_SELECT, 0, 0, 0);
        break;
    case 0x16:
        RepairMenu::Create(SOULGEM_SELECT, 0, 0, 0);
        break;
    case 0xE:
        CreateEnchantment();
        break;
    default:
        if ((SInt32)aiID >= 0x3E8 && (SInt32)aiID < 0xBB8)
        {
            if (pItemEnchant)
                SelectKnownEffect(apTarget);
            else
                ErrorMessage(BSStringT<char>(sNoItem.uValue.str));
        }
        else if ((SInt32)aiID >= 0xBB8)
            SelectAddedEffect(apTarget);
        break;
    }
    DoLeave(aiID, apTarget);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A1B70 XB1.2.1 0x8230C3B8 PC1.2 0x005A1A20 PC1.1 0x005941A0 PC1.0 0x005943A0 XB1.0 ?.
void EnchantmentMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    Tile* pScrollRect;
    switch (aiID)
    {
    case 10:
        pScrollRect = pKnownEffectScroll;
        break;
    case 11:
        pScrollRect = pAddedEffectScroll;
        break;
    default:
        return;
    }
    InterfaceManager* pInterfaceManager = InterfaceManager::Instance(false, true);
    float fMax = pScrollRect->GetFloat(Tile::eUser2);
    float fMin = pScrollRect->GetFloat(Tile::eUser1);
    int v = pInterfaceManager->GetCursorY();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double offset = (float)v - pScrollRect->GetRealY();
    float frac = offset / pScrollRect->GetFloat(Tile::eHeight);
    if (!(frac < 1.0f))
        frac = 1.0f;
    else if (!(frac > 0.0f))
        frac = 0.0f;
    float fNew = (fMax - fMin) * frac;
    float rounded = FloatFloor(fNew);
    double result;
    if ((fMax - fMin) * frac - rounded <= 0.5)
        result = FloorValue((fMax - fMin) * frac);
    else
        result = FloorValue((fMax - fMin) * frac) + 1.0 + fMin;
#else
    // pre-1.2 the scroll value is computed in float throughout
    float offset = (float)v - pScrollRect->GetRealY();
    float frac = offset / pScrollRect->GetFloat(Tile::eHeight);
    if (!(frac < 1.0f))
        frac = 1.0f;
    else if (!(frac > 0.0f))
        frac = 0.0f;
    float fNew = (fMax - fMin) * frac;
    float rounded = FloatFloor(fNew);
    float result;
    if ((fMax - fMin) * frac - rounded <= 0.5f)
        result = FloatFloor((fMax - fMin) * frac);
    else
        result = (FloatFloor((fMax - fMin) * frac) + 1.0f) + fMin;
#endif
    pScrollRect->Set(Tile::eUser5, -1000000000.0f);
    pScrollRect->Set(Tile::eUser5, (float)result);
    pScrollRect->Set(Tile::eUser5, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A2CD0 XB1.2.1 0x8230D8B0 PC1.2 0x005A2B80 PC1.1 0x005953C0 PC1.0 0x005955C0 XB1.0 ?.
bool EnchantmentMenu::DoKey(SInt32 aikey)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->HandleKey(aikey);
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pEnchantment->SetFullName(text);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3020 XB1.2.1 0x8230DC80 PC1.2 0x005A2ED0 PC1.1 0x00595730 PC1.0 0x00595930 XB1.0 ?.
void EnchantmentMenu::SelectKnownEffect(Tile* apTarget)
{
    BSSimpleList<EffectSetting*>* plist = pPlayerEffectList;
    SInt32 i = 0;
    SInt32 itarget = (SInt32)apTarget->GetFloat(Tile::eUser0);
    EffectSetting* pItem = 0;
    for (; plist; plist = plist->m_pkNext, ++i)
    {
        if (i == itarget)
        {
            pItem = plist->m_item;
            break;
        }
    }
    if (!pItem)
        return;
    bool bHasEffect = pEnchantment->HasEffect(pItem->GetEffectID(), ActorValue::ACTOR_VALUE_COUNT) && !pItem->IsFlagSetAny(0x180000);
    if (!bHasEffect)
    {
        EffectItem* pCurrentEffect = new EffectItem(pItem);
        if (pItem->IsFlagSet(EffectSetting::USE_ASSOCIATED_SKILL))
            pCurrentEffect->data.iActorValue = ActorValue::ARMORER;
        else if (pItem->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR))
            pCurrentEffect->data.iActorValue = ActorValue::STRENGTH;
        pCurrentEffect->SetEffect(pItem);
        EffectSettingMenu::Create(pCurrentEffect, true);
        delete pCurrentEffect;
    }
    else if (bHasEffect)
        ErrorMessage(BSStringT<char>("That effect has already been added.  Edit the effect instead."));
}

// Shows a message box with an OK button.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005D48A0 XB1.2.1 0x8230DF08 PC1.2 F0x005D4670 PC1.1 0x00595420 PC1.0 0x00595620 XB1.0 ?.
void EnchantmentMenu::ErrorMessage(BSStringT<char> sMessage)
{
    Interface::CreateMessageMenu(sMessage.m_data, 0, 1, sOk.uValue.str, (const char*)0);
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8230DF60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void EnchantmentMenu::ApplyName()
{
    UpdateName();
    pEnchantment->SetFullName(pNameTextField->GetEnteredText());
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A1600 XB1.2.1 ? PC1.2 0x005A14B0 PC1.1 0x00594440 PC1.0 0x00594640 XB1.0 ?.
void EnchantmentMenu::ReadyTextField()
{
    if (bFirstNameEdit)
    {
        pEnchantmentName->Set(Tile::eString, "");
        this->bFirstNameEdit = 0;
    }
    pNameTextField->SetFont(pEnchantmentName->GetFloat(Tile::eFont));
    pNameTextField->SetMaxSize(pEnchantmentName->GetFloat(Tile::eWrapWidth));
    pNameTextField->SetEditing(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A1E10 XB1.2.1 0x8230DE38 PC1.2 0x005A1CC0 PC1.1 0x00594580 PC1.0 0x00594780 XB1.0 ?.
void EnchantmentMenu::SelectAddedEffect(Tile* apTile)
{
    EnchantmentItem* pItem = pEnchantment;
    EffectItem* pEffect = 0;
    if (pItem)
    {
        for (UInt32 i = 0; i < pItem->ItemsInList(); i++)
        {
            if (i == (UInt32)apTile->GetFloat(Tile::eUser0))
                pEffect = pItem->GetEffectItem(i);
            if (pEffect)
                EffectSettingMenu::Create(pEffect, false);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A17B0 XB1.2.1 ? PC1.2 0x005A1660 PC1.1 0x00593C80 PC1.0 0x00593E80 XB1.0 ?.
bool EnchantmentMenu::IsWellFormedMenu()
{
    if (!pEnchantmentName)
        Warning("pEnchantmentName is NULL");
    if (!pUsesIcon)
        Warning("pUsesIcon is NULL");
    if (!pEnchantmentIcon)
        Warning("pEnchantmentIcon is NULL");
    if (!pEnchantmentGoldCost)
        Warning("pEnchantmentGoldCost is NULL");
    if (!pEnchantmentGoldCost2)
        Warning("pEnchantmentGoldCost is NULL");
    if (!pKnownEffectList)
        Warning("pKnownEffectList is NULL");
    if (!pAddedEffectList)
        Warning("pAddedEffectList is NULL");
    if (!pFocus)
        Warning("pFocus is NULL");
    if (!pKnownEffectScroll)
        Warning("pKnownEffectScroll is NULL");
    if (!pKnownEffectMarker)
        Warning("pKnownEffectMarker is NULL");
    if (!pAddedEffectScroll)
        Warning("pAddedEffectScroll is NULL");
    if (!pAddedEffectMarker)
        Warning("pAddedEffectMarker is NULL");
    if (!pCreateButton)
        Warning("pCreateButton is NULL");
    if (!pExitButton)
        Warning("pExitButton is NULL");
    if (!pKnownEffectListText)
        Warning("pKnownEffectListText is NULL");
    if (!pAddedEffectListText)
        Warning("pAddedEffectListText is NULL");
    if (!pItemRect)
        Warning("pItemRect is NULL");
    if (!pSoulGemRect)
        Warning("pSoulGemRect is NULL");
    if (pEnchantmentName
        && pUsesIcon
        && pEnchantmentIcon
        && pEnchantmentGoldCost
        && pEnchantmentGoldCost2
        && pKnownEffectList
        && pAddedEffectList
        && pFocus
        && pKnownEffectScroll
        && pKnownEffectMarker
        && pAddedEffectScroll
        && pAddedEffectMarker
        && pCreateButton
        && pExitButton
        && pKnownEffectListText
        && pAddedEffectListText
        && pItemRect
        && pSoulGemRect)
        return true;
    return false;
}

// GLOBAL PC1.2.1 0x00B389B8 XB1.2.1 ? PC1.2 0x00B389B8 PC1.1 0x00AF7F68 PC1.0 0x00ADF0F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoSoul;
// GLOBAL PC1.2.1 0x00B389C0 XB1.2.1 ? PC1.2 0x00B389C0 PC1.1 0x00AF7810 PC1.0 0x00ADE960 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoFX;
// GLOBAL PC1.2.1 0x00B389C8 XB1.2.1 ? PC1.2 0x00B389C8 PC1.1 0x00AF78C8 PC1.0 0x00ADE8E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLowSoul;
// GLOBAL PC1.2.1 0x00B389D0 XB1.2.1 ? PC1.2 0x00B389D0 PC1.1 0x00AF85C4 PC1.0 0x00ADF668 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoName;
// GLOBAL PC1.2.1 0x00B389E0 XB1.2.1 ? PC1.2 0x00B389E0 PC1.1 0x00AF84E0 PC1.0 0x00ADF8D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEnchantmentSuccess;
// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;
extern TESForm* pAzuraStone;

// Creates the enchanted item from the selected item, soul gem and enchantment.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A2D30 XB1.2.1 0x8230D910 PC1.2 0x005A2BE0 PC1.1 0x00595470 PC1.0 0x00595670 XB1.0 ?.
void EnchantmentMenu::CreateEnchantment()
{
    SInt32 iGoldDifference = pPlayer->GetGoldAmount() - iEnchantGoldCost;
    BSSimpleList<EffectItem*>* pList = pEnchantment;
    ItemChange* pItem = (ItemChange*)pItemEnchant;
    if (!pItem)
    {
        ErrorMessage(BSStringT<char>(sNoItem.uValue.str));
        return;
    }
    if (!pSoulGem)
    {
        ErrorMessage(BSStringT<char>(sNoSoul.uValue.str));
        return;
    }
    if (pList->IsEmpty())
    {
        ErrorMessage(BSStringT<char>(sNoFX.uValue.str));
        return;
    }
    if (iGoldDifference < 0)
    {
        ErrorMessage(BSStringT<char>(sNotEnoughGold.uValue.str));
        return;
    }
    if (bExceededMax)
    {
        ErrorMessage(BSStringT<char>(sLowSoul.uValue.str));
        return;
    }
    if (pEnchantment->GetFullName() && *pEnchantment->GetFullName())
    {
    TESForm* pNewForm = TESDataHandler::CreateFormOfType(pItem->GetContainerObject()->GetFormType());
    pNewForm->Copy(((ItemChange*)pItemEnchant)->GetContainerObject());
    pDataHandler->AddFormToDataHandler(pEnchantment);
    const char* text = pNameTextField->GetEnteredText();
    dynamic_cast<TESFullName*>(pNewForm)->SetFullName(text);
    TESEnchantableForm* pEnc = dynamic_cast<TESEnchantableForm*>(pNewForm);
    if (pEnc)
    {
        pEnc->SetFormEnchanting(pEnchantment);
        pEnc->iAmountofEnchantment = (SInt16)(((ItemChange*)pSoulGem)->GetSoulValue() * *fSigilStoneUseFactor.GetFloatPtr());
    }
    pDataHandler->AddFormToDataHandler(pNewForm);
    pSaveLoadGame->AddCreatedBaseObject(pNewForm);
#ifdef VIBLIVION_OBSE
    OBSEHooks::ItemCreated(OBSEHooks::kCreated_Enchanted, pNewForm, true);
#endif
    pItem = (ItemChange*)pItemEnchant;
    ExtraDataList* pextra = 0;
    if (pItem->GetExtraDataList())
        pextra = pItem->GetExtraDataList()->m_item;
    pPlayer->RemoveItem(pItem->GetContainerObject(), pextra, 1, 0, 0, 0, 0, 0, 1, 0);
    QuickKeysMenu::CheckForItemsGone();
    pPlayer->AddBoundObjectItem((TESBoundObject*)pNewForm, 0, 1);
    ItemChange* pGem = (ItemChange*)pSoulGem;
    if (pGem->GetExtraDataList())
        pextra = pGem->GetExtraDataList()->m_item;
    if (pGem->GetContainerObject() != pAzuraStone)
    {
        pPlayer->RemoveItem(pGem->GetContainerObject(), pextra, 1, 0, 0, 0, 0, 0, 1, 0);
        QuickKeysMenu::CheckForItemsGone();
    }
    else
        pextra->RemoveSoul();
    InventoryChanges* pInventory = pPlayer->GetExtra()->GetContainerChanges();
    pInventory->RemoveGold(pPlayer, iEnchantGoldCost, 0);
    Interface::ShowText(sEnchantmentSuccess.uValue.str, 0, 1, 5.0f);
    InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
    Close();
    }
    else
        ErrorMessage(BSStringT<char>(sNoName.uValue.str));
}

// GLOBAL PC1.2.1 0x00B37FE8 XB1.2.1 ? PC1.2 0x00B37FE8 PC1.1 0x00AF7440 PC1.0 0x00ADE4A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fEnchantmentGoldMult;

// Opens the enchantment menu, replacing any open one.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A1EC0 XB1.2.1 0x8230B808 PC1.2 0x005A1D70 PC1.1 0x00594610 PC1.0 0x00594810 XB1.0 ?.
Tile* EnchantmentMenu::Create()
{
    Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eEnchantmentMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\dialog\\Enchantment.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x412)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_FADE);
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        EnchantmentMenu* pme = dynamic_cast<EnchantmentMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Enchantment Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        RepairMenu::iLastLine = 0;
        BSStringT<char> strGoldInfo;
        strGoldInfo.SPrintF("%d", (SInt32)(pme->pEnchantment->GetCost(0) * fEnchantmentGoldMult.uValue.f));
        pme->pEnchantmentGoldCost->Set(Tile::eString, strGoldInfo.m_data);
        strGoldInfo.SPrintF("%d", pPlayer->GetGoldAmount());
        pme->pEnchantmentGoldCost2->Set(Tile::eString, strGoldInfo.m_data);
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A2160 XB1.2.1 0x8230C7C8 PC1.2 0x005A2010 PC1.1 0x005948A0 PC1.0 0x00594AA0 XB1.0 ?.
void EnchantmentMenu::UpdateKnownEffects()
{
    if (pPlayerEffectList)
    {
        pPlayerEffectList->RemoveAll();
        delete pPlayerEffectList;
        pPlayerEffectList = 0;
    }
    if (pItemEnchant)
        pEnchantableItem = (TESEnchantableForm*)dynamic_cast<TESEnchantableForm*>(((ItemChange*)pItemEnchant)->GetContainerObject());
    TESEnchantableForm* pEnchantable = (TESEnchantableForm*)pEnchantableItem;
    if (pEnchantable && pSoulGem
        && (pEnchantable->GetCastingType() != MagicSystem::CONSTANT_EFFECT
            || pEnchantment->IsEmpty()))
    {
        pPlayerEffectList = EffectSettingCollection::GetEffectSettings(0, false, 0, true);
        pPlayer->AdjustEffectSettingList(pPlayerEffectList);
    }
    BSSimpleList<EffectSetting*>* pprevnode = 0;
    BSSimpleList<EffectSetting*>* plist = pPlayerEffectList;
    while (plist && !plist->IsEmpty())
    {
        EffectSetting* peffect = plist->m_item;
        if (peffect && (peffect->IsFlagSet(EffectSetting::PLAYER_KNOWS))
            && EnchantmentItem::IsValidEffectForEnchantment((ItemChange*)pItemEnchant, peffect, true)
            && pEnchantment->CanAddEffect(peffect))
        {
            pprevnode = plist;
            plist = plist->m_pkNext;
        }
        else if (pprevnode)
        {
            pprevnode->Remove(peffect);
            plist = pprevnode->m_pkNext;
        }
        else
            plist->RemoveHead();
    }
    Tile* pparent = pKnownEffectList;
    pparent->DeleteChildren();
    BSStringT<char> xtemplate_name("known_effect_template");
    BSSimpleList<EffectSetting*>* pIter = pPlayerEffectList;
    SInt32 iIndex = 0;
    BSStringT<char> strGoldInfo;
    strGoldInfo.SPrintF("%d", (SInt32)(pEnchantment->GetCost(0) * fEnchantmentGoldMult.uValue.f));
    pEnchantmentGoldCost->Set(Tile::eString, strGoldInfo.m_data);
    strGoldInfo.SPrintF("%d", pPlayer->GetGoldAmount());
    pEnchantmentGoldCost2->Set(Tile::eString, strGoldInfo.m_data);
    for (; pIter; pIter = pIter->m_pkNext)
    {
        EffectSetting* peffect = pIter->m_item;
        Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
        if (!pnew || !peffect)
            continue;
        pnew->Set(Tile::eUser0, (float)iIndex);
        pnew->Set(Tile::eID, (float)(iIndex + 0x3E8));
        pnew->Set(Tile::eUser2, peffect->GetFullName());
        pnew->SetName(peffect->GetFullName());
        pnew->Set(Tile::eUser3, pKnownEffectScroll->GetFloat(Tile::eUser7));
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", peffect->GetTextureName());
        pnew->Set(Tile::eUser1, picon);
        pnew->Set(Tile::eUser4, (float)(SInt32)peffect->GetEffectID());
        pnew->Set(Tile::eUser6, 10.0f);
        pnew->Set(Tile::eTarget, 2.0f);
        iIndex++;
        pnew->Set(Tile::eUser8, pKnownEffectScroll->GetFloat(Tile::eUser7));
    }
}

extern SettingT<GameSettingCollection> sMiscConstantEffect;
float RoundToMultiple(float value, float divisor);

// Soul level capacity setting, or a zeroed fallback.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* EnchantmentSoulFloat(Setting* apSetting)
{
    if (apSetting)
        return &apSetting->uValue.f;
    Setting::stdef.f = 0.0f;
    return &Setting::stdef.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EnchantmentMenu::ScrollToTopOfAddedEffects()
{
    pAddedEffectMarker->Set(Tile::eUser9, -9999);
    pAddedEffectMarker->Set(Tile::eUser9, 0);
}

// Rebuilds the added effect list and refreshes the cost, gold, item, soul gem and charge displays.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A2520 XB1.2.1 0x8230CD68 PC1.2 0x005A23D0 PC1.1 0x00594C40 PC1.0 0x00594E40 XB1.0 ?.
void EnchantmentMenu::UpdateAddedEffects()
{
    Tile* pparent = pAddedEffectList;
    for (NiTListItem<Tile*>* pNode = pparent->xChildren.m_pkHead; pNode;)
    {
        Tile* pelem = pparent->xChildren.GetNext(pNode);
        if (pelem)
            delete pelem;
    }
    pAddedEffectList->xChildren.RemoveAll();
    BSStringT<char> xtemplate_name("added_effect_template");
    char tempString[0x104];
    if (pEnchantment)
    {
        {
            EffectItemList* pList = pEnchantment;
            UInt32 inum = pList ? pList->ItemsInList() : 0;
            for (UInt32 i = 0; i < inum; i++)
            {
                EffectItem* peffect = pList->GetEffectItem(i);
                if (pSoulGem && pEnchantableItem && ((TESEnchantableForm*)pEnchantableItem)->GetCastingType() == MagicSystem::CONSTANT_EFFECT)
                {
                    UInt16 usCharge = ((TESEnchantableForm*)pEnchantableItem)->GetFormEnchantmentAmount();
                    peffect->SetMagnitude((SInt32)RoundToMultiple(MagicFormulas::CalcConstantEffectMagnitude(peffect->GetEffectSetting()->GetBaseCost(), peffect->GetEffectSetting()->GetConstantEffectEnchantmentFactor(),
                        ((ItemChange*)pSoulGem)->GetSoul(), usCharge), 1.0f));
                }
                Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
                if (!pnew || !peffect)
                    continue;
                pnew->Set(Tile::eUser0, i);
                pnew->Set(Tile::eID, i + 0xBB8);
                pnew->Set(Tile::eUser2, peffect->GetEffectString(pEnchantment, 1.0f));
                pnew->SetName(peffect->GetEffectName());
                const char* pIcon = peffect->GetEffectSetting()->GetTextureName();
                sprintf(tempString, "%s\\%s", "Icons", pIcon);
                pnew->Set(Tile::eUser1, tempString);
                pnew->Set(Tile::eUser4, peffect->GetEffectID());
                pnew->Set(Tile::eUser6, 11.0f);
                pnew->Set(Tile::eUser8, pAddedEffectScroll->GetFloat(Tile::eUser7));
            }
        }
        if (pEnchantableItem && ((TESEnchantableForm*)pEnchantableItem)->GetCastingType() == MagicSystem::CONSTANT_EFFECT)
        {
            pEnchantmentIcon->Set(Tile::eVisible, 2);
            pEnchantmentIcon->Set(Tile::eUser0, 0.0f);
            pEnchantmentIcon->Set(Tile::eUser0, sMiscConstantEffect.uValue.str);
            pUsesIcon->Set(Tile::eVisible, 1);
            pEnchantmentIcon->Set(Tile::eUser1, 1);
            bExceededMax = 0;
            iEnchantGoldCost = 0;
            if (pEnchantment)
            {
                for (EffectItemList* pIter = pEnchantment; pIter && pIter->m_item && pSoulGem; pIter = static_cast<EffectItemList*>(pIter->m_pkNext))
                {
                    EffectSetting* psetting = pIter->m_item->GetEffectSetting();
                    iEnchantGoldCost = (SInt32)((psetting->IsFlagSet(EffectSetting::NO_MAGNITUDE) ? MagicFormulas::CalcConstantEffectMagnitude(psetting->GetBaseCost(), psetting->GetConstantEffectEnchantmentFactor(),
                            ((ItemChange*)pSoulGem)->GetSoul(), ((TESEnchantableForm*)pEnchantableItem)->GetFormEnchantmentAmount()) : (float)pIter->m_item->GetMagnitude()) * psetting->GetConstantEffectBarterFactor() + (SInt32)iEnchantGoldCost);
                }
            }
        }
        else
        {
            SInt32 isoulcost = (SInt32)pEnchantment->GetCost(0);
            if (isoulcost)
            {
                pEnchantmentIcon->Set(Tile::eVisible, 2);
                pEnchantmentIcon->Set(Tile::eUser0, isoulcost);
                float* pCapacity = EnchantmentSoulFloat(pfEnchantEffectLimits[((ItemChange*)pSoulGem)->GetSoul()]);
                float fLimit;
                if ((float)((ItemChange*)pSoulGem)->GetSoulValue() < *pCapacity)
                    fLimit = (float)((ItemChange*)pSoulGem)->GetSoulValue();
                else
                    fLimit = *EnchantmentSoulFloat(pfEnchantEffectLimits[((ItemChange*)pSoulGem)->GetSoul()]);
                bool bTooMuch = isoulcost > (SInt32)fLimit;
                this->bExceededMax = bTooMuch;
                pEnchantmentIcon->Set(Tile::eUser1, (bExceededMax != 0) + 1);
                pUsesIcon->Set(Tile::eVisible, 2);
                pUsesIcon->Set(Tile::eUser0, ((ItemChange*)pSoulGem)->GetSoulValue() / isoulcost);
            }
            else
            {
                pUsesIcon->Set(Tile::eVisible, 1);
                pEnchantmentIcon->Set(Tile::eVisible, 1);
            }
            iEnchantGoldCost = (SInt32)(pEnchantment->GetCost(0) * fEnchantmentGoldMult.Float());
        }
        sprintf(tempString, "%d", iEnchantGoldCost);
        pEnchantmentGoldCost->Set(Tile::eString, tempString);
        pEnchantmentGoldCost->Set(Tile::eUser0, ((SInt32)iEnchantGoldCost > pPlayer->GetGoldAmount()) + 1);
        sprintf(tempString, "%d", pPlayer->GetGoldAmount());
        pEnchantmentGoldCost2->Set(Tile::eString, tempString);
        pEnchantmentGoldCost2->Set(Tile::eUser0, ((SInt32)iEnchantGoldCost > pPlayer->GetGoldAmount()) + 1);
        if (pItemEnchant)
        {
            sprintf(tempString, "%s\\%s", "Icons", ((ItemChange*)pItemEnchant)->GetIconOne(pPlayer));
            pItemRect->Set(Tile::eUser0, ((ItemChange*)pItemEnchant)->GetFullName());
            pItemRect->Set(Tile::eUser1, tempString);
            pItemIcon->Set(Tile::eFilename, tempString);
            pItemRect->UpdateChildren(false);
        }
        if (pSoulGem)
        {
            sprintf(tempString, "%s\\%s", "Icons", ((ItemChange*)pSoulGem)->GetIconOne(pPlayer));
            pSoulGemRect->Set(Tile::eUser0, ((ItemChange*)pSoulGem)->GetFullName());
            pSoulGemRect->Set(Tile::eUser1, ((ItemChange*)pSoulGem)->GetSoulValue());
            pSoulIcon->Set(Tile::eFilename, tempString);
        }
    }
    ScrollToTopOfAddedEffects();
}




