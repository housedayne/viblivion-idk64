// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/EffectsSettingsMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include <stdio.h>
#include "TESShared/ActorValue.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObject.h"
#include "Types.h"
#include "TESShared/MenuGameSettings.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FBD40 XB1.2.1 ? PC1.2 0x009FBA60 PC1.1 0x009CB410 PC1.0 0x009BB660 XB1.0 ?.
// DEST PC1.2.1 0x00A24AB0 XB1.2.1 ? PC1.2 0x00A247D0 PC1.1 0x009F98B0 PC1.0 0x009E8230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B29C XB1.2.1 ? PC1.2 0x00B3B29C PC1.1 0x00AFBEF8 PC1.0 0x00AE28F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMinCreatedArea("fMinCreatedArea", 1e+01f);
// INIT PC1.2.1 0x009FBD70 XB1.2.1 ? PC1.2 0x009FBA90 PC1.1 0x009CB430 PC1.0 0x009BB680 XB1.0 ?.
// DEST PC1.2.1 0x00A24AC0 XB1.2.1 ? PC1.2 0x00A247E0 PC1.1 0x009F98C0 PC1.0 0x009E8240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B2A4 XB1.2.1 ? PC1.2 0x00B3B2A4 PC1.1 0x00AFBED8 PC1.0 0x00AE28D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMaxCreatedArea("fMaxCreatedArea", 1e+02f);
// INIT PC1.2.1 0x009FBDA0 XB1.2.1 ? PC1.2 0x009FBAC0 PC1.1 0x009CB450 PC1.0 0x009BB6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A24AD0 XB1.2.1 ? PC1.2 0x00A247F0 PC1.1 0x009F98D0 PC1.0 0x009E8250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B2AC XB1.2.1 ? PC1.2 0x00B3B2AC PC1.1 0x00AFBEC8 PC1.0 0x00AE28C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMinCreatedMag("fMinCreatedMag", 3.0f);
// INIT PC1.2.1 0x009FBDD0 XB1.2.1 ? PC1.2 0x009FBAF0 PC1.1 0x009CB470 PC1.0 0x009BB6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A24AE0 XB1.2.1 ? PC1.2 0x00A24800 PC1.1 0x009F98E0 PC1.0 0x009E8260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B2B4 XB1.2.1 ? PC1.2 0x00B3B2B4 PC1.1 0x00AFBED0 PC1.0 0x00AE28D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMaxCreatedMag("fMaxCreatedMag", 1e+02f);
// INIT PC1.2.1 0x009FBE00 XB1.2.1 ? PC1.2 0x009FBB20 PC1.1 0x009CB490 PC1.0 0x009BB6E0 XB1.0 ?.
// DEST PC1.2.1 0x00A24AF0 XB1.2.1 ? PC1.2 0x00A24810 PC1.1 0x009F98F0 PC1.0 0x009E8270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B2BC XB1.2.1 ? PC1.2 0x00B3B2BC PC1.1 0x00AFBE98 PC1.0 0x00AE2898 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMinCreatedDur("fMinCreatedDur", 1.0f);
// INIT PC1.2.1 0x009FBE30 XB1.2.1 ? PC1.2 0x009FBB50 PC1.1 0x009CB4B0 PC1.0 0x009BB700 XB1.0 ?.
// DEST PC1.2.1 0x00A24B00 XB1.2.1 ? PC1.2 0x00A24820 PC1.1 0x009F9900 PC1.0 0x009E8280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3B2C4 XB1.2.1 ? PC1.2 0x00B3B2C4 PC1.1 0x00AFBEE0 PC1.0 0x00AE28E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMaxCreatedDur("fMaxCreatedDur", 1.2e+02f);

extern SettingT<GameSettingCollection> fEnchantmentGoldMult;
extern SettingT<GameSettingCollection> sMiscConstantEffect;
extern SettingT<GameSettingCollection> sLockLevelText;

// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pLockLevelNames[6];
template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B389F8 XB1.2.1 ? PC1.2 0x00B389F8 PC1.1 0x00AF78C0 PC1.0 0x00ADE808 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEffectAlreadyAdded;

// FUNCTION PC1.2.1 0x0059F9B0 XB1.2.1 ? PC1.2 0x0059F860 PC1.1 0x005922A0 PC1.0 0x005924A0 XB1.0 ?.
EffectSettingMenu::EffectSettingMenu()
{
    pFocus = 0;
    pEffectIcon = 0;
    pEffectName = 0;
    pAttributeButton = 0;
    pSkillButton = 0;
    pRangeButton = 0;
    pMagnitudeLayout = 0;
    pMagnitudeSlider = 0;
    pMagnitudeSliderMarker = 0;
    pAreaLayout = 0;
    pAreaSlider = 0;
    pAreaSliderMarker = 0;
    pDurationSlider = 0;
    pDurationSliderMarker = 0;
    pOkButton = 0;
    pDeleteButton = 0;
    pExitButton = 0;
    pLastFocus = 0;
    bNew = false;
    fMouseDownX = 0.0f;
    pSpellMakingMenu = 0;
    pEnchantmentMenu = 0;
    pEffect = 0;
    cDelayFocusHide = 0xFF;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059FA20 XB1.2.1 0x823090B8 PC1.2 0x0059F8D0 PC1.1 0x00592310 PC1.0 0x00592510 XB1.0 ?.
Tile* EffectSettingMenu::GetTileByID(SInt32 aiID)
{
    switch (aiID)
    {
    case 36: return pAreaLayout;
    case 17: return pAreaSliderMarker;
    case 16: return pAreaSlider;
    case 19: return pDurationSliderMarker;
    case 18: return pDurationSlider;
    case 34: return pMagnitudeLayout;
    case 14: return pMagnitudeSlider;
    case 15: return pMagnitudeSliderMarker;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059FAB0 XB1.2.1 0x8230A110 PC1.2 0x0059F960 PC1.1 0x005923B0 PC1.0 0x005925B0 XB1.0 ?.
void EffectSettingMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 1: pFocus = apTile; break;
    case 2: pEffectIcon = apTile; break;
    case 3: pEffectName = apTile; break;
    case 31: pAttributeButton = apTile; break;
    case 32: pSkillButton = apTile; break;
    case 33: pRangeButton = apTile; break;
    case 34: pMagnitudeLayout = apTile; break;
    case 14: pMagnitudeSlider = apTile; break;
    case 15: pMagnitudeSliderMarker = apTile; break;
    case 36: pAreaLayout = apTile; break;
    case 16: pAreaSlider = apTile; break;
    case 17: pAreaSliderMarker = apTile; break;
    case 18: pDurationSlider = apTile; break;
    case 19: pDurationSliderMarker = apTile; break;
    case 21: pOkButton = apTile; break;
    case 22: pDeleteButton = apTile; break;
    case 23: pExitButton = apTile; break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059FCD0 XB1.2.1 0x8230A250 PC1.2 0x0059FB80 PC1.1 0x005924F0 PC1.0 0x005926F0 XB1.0 ?.
void EffectSettingMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if ((aiID == 17 || aiID == 19 || aiID == 15) && GetTileByID(aiID))
    {
        int mid = pim->GetCursorX();
        fMouseDownX = (float)mid - GetTileByID(aiID)->GetRealX();
    }
}

// Whether two different effect items have the same effect and actor value.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool SameEffect(EffectItem* a, EffectItem* b)
{
    if (a != b && a->GetEffectID() == b->GetEffectID() && a->GetActorValueIndex() == b->GetActorValueIndex())
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059FF60 XB1.2.1 0x8230A310 PC1.2 0x0059FE10 PC1.1 0x00592E50 PC1.0 0x00593050 XB1.0 ?.
void EffectSettingMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 31)
    {
        SkillsMenu::Create(pEffect->data.iActorValue, true);
        DoLeave(31, apTarget);
    }
    else if (aiID == 32)
    {
        SkillsMenu::Create(pEffect->data.iActorValue, false);
        DoLeave(32, apTarget);
    }
    else if (aiID == 34)
    {
        if (pMagnitudeLayout->GetFloat(Tile::eUser0) == 2.0f)
        {
            eCurLockLevel = (LOCK_LEVEL)(eCurLockLevel + 1 < 5 ? eCurLockLevel + 1 : 0);
            pEffect->SetMagnitude(REFR_LOCK::EnumToNumericValue((LOCK_LEVEL)eCurLockLevel));
            Setting* setting = pLockLevelNames[eCurLockLevel];
            pMagnitudeLayout->Set(Tile::eUser1, setting ? setting->uValue.str : 0);
        }
    }
    else if (aiID == 23)
    {
        if (bNew)
            RemoveEffect(pEffect);
        else
            RestoreEffects(pEffect);
        Close();
    }
    else if (aiID == 21)
    {
        EffectItem* pCurrentItem = pEffect;
        bool bDup = false;
        if (pCurrentItem->GetEffectSetting()->IsFlagSetAny(0x180000))
        {
            BSSimpleList<EffectItem*>* pCurrentNode;
            if (pSpellMakingMenu)
                pCurrentNode = ((SpellMakingMenu*)pSpellMakingMenu)->pSpell;
            else if (pEnchantmentMenu)
                pCurrentNode = ((EnchantmentMenu*)pEnchantmentMenu)->pEnchantment;
            else
                pCurrentNode = 0;
            BSSimpleList<EffectItem*>* node = pCurrentNode;
            while (!bDup && node && node->m_item)
            {
                bDup = SameEffect(pCurrentItem, node->m_item);
                node = node->m_pkNext;
            }
            if (bDup)
            {
                RemoveEffect(pCurrentItem);
                Interface::CreateMessageMenu(sEffectAlreadyAdded.String(), 0, 1, sOk.String(), (const char*)0);
            }
        }
        Close();
    }
    else if (aiID == 22)
    {
        RemoveEffect(pEffect);
        Close();
    }
    else if (aiID == 33 || aiID == 39)
    {
        if (aiID == 33)
        {
            SInt32 i = 1;
            bool done;
            do
            {
                done = pEffect->SetRange((MagicSystem::Range)(((SInt32)pEffect->data.iRange + i) % 3));
                i++;
            } while (!done);
        }
        else
        {
            SInt32 i = 2;
            InterfaceManager::PlayMenuSound(MENU_SOUND_NEXT_PREVIOUS);
            bool done;
            do
            {
                done = pEffect->SetRange((MagicSystem::Range)(((SInt32)pEffect->data.iRange + i) % 3));
                i--;
            } while (!done);
        }
        pRangeButton->Set(Tile::eUser0, MagicSystem::GetMagicRangeName(pEffect->data.iRange));
        pRangeButton->UpdateTile();
        if (!pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_AREA) && pEffect->data.iRange)
        {
            pAreaSlider->Set(Tile::eUser19, 2.0f);
            pAreaSlider->Set(Tile::eVisible, 2.0f);
        }
        else
        {
            pAreaSlider->Set(Tile::eUser19, 1.0f);
            pAreaSlider->Set(Tile::eVisible, 1.0f);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059FD50 XB1.2.1 0x8230B308 PC1.2 0x0059FC00 PC1.1 0x00592560 PC1.0 0x00592760 XB1.0 ?.
void EffectSettingMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (aiID == 17 || aiID == 19 || aiID == 15)
    {
        Tile* pmarker = GetTileByID(aiID);
        Tile* pbar = GetTileByID(aiID - 1);
        int v = pim->GetCursorX();
        float imarker = ((float)v - pbar->GetRealX() - fMouseDownX) / pmarker->GetFloat(Tile::eUser8);
        pmarker->Set(Tile::eUser9, -1000000000.0f);
        pmarker->Set(Tile::eUser9, (float)(int)imarker);
        pmarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0059FF10 XB1.2.1 0x8230B4F0 PC1.2 0x0059FDC0 PC1.1 0x00592700 PC1.0 0x00592900 XB1.0 ?.
bool EffectSettingMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    UInt32 menuID = GetClass();
    return Interface::GetTopMenuID() == menuID && aiButton == Interface::eButtonA
        && InterfaceManager::Instance(false, false)->GetCurrentFocusTarget() == pRangeButton;
}

extern SettingT<GameSettingCollection> fMagicLevelMagnitudeMult;
extern SettingT<GameSettingCollection> fSpellmakingGoldMult;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* SettingFloat(Setting* setting)
{
    if (!setting)
        Setting::stdef.f = 0.0f;
    return setting ? &setting->uValue.f : &Setting::stdef.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A0260 XB1.2.1 0x8230A800 PC1.2 0x005A0110 PC1.1 0x005927E0 PC1.0 0x005929E0 XB1.0 ?.
void EffectSettingMenu::DoIdle()
{
    if (xFadeState == Menu::FADING_OUT)
        return;
    float value;
    if (pMagnitudeSlider->GetFloat(Tile::eVisible) == 2.0f)
        value = pMagnitudeSlider->GetFloat(Tile::eUser7);
    else
        value = (float)pEffect->GetMagnitude();
    SInt32 iMagnitude = (SInt32)value;
    if (pEnchantmentMenu)
    {
        if (pEnchantmentMenu->pEnchantableItem->GetCastingType() == MagicSystem::CONSTANT_EFFECT)
        {
            iMagnitude = (SInt32)RoundToMultiple(MagicFormulas::CalcConstantEffectMagnitude(pEffect->GetEffectSetting()->GetBaseCost(), pEffect->GetEffectSetting()->GetConstantEffectEnchantmentFactor(), pEnchantmentMenu->pSoulGem->GetSoul(), pEnchantmentMenu->pEnchantableItem->GetFormEnchantmentAmount()), 1.0f);
        }
    }
    if (iMagnitude != pEffect->GetMagnitude())
    {
        pEffect->SetMagnitude(iMagnitude);
        if (pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::MAGNITUDE_LEVEL))
            pMagnitudeLayout->Set(Tile::eUser3, (float)iMagnitude * fMagicLevelMagnitudeMult.Float());
    }
    if (pDurationSlider->GetFloat(Tile::eVisible) == 2.0f)
        value = pDurationSlider->GetFloat(Tile::eUser7);
    else
        value = (float)pEffect->GetDuration();
    SInt32 iDuration = (SInt32)value;
    if (iDuration != pEffect->GetDuration())
        pEffect->SetDuration(iDuration);
    if (pAreaSlider->GetFloat(Tile::eVisible) == 2.0f)
        value = pAreaSlider->GetFloat(Tile::eUser7);
    else
        value = (float)pEffect->GetArea();
    SInt32 iArea = (SInt32)value;
    if ((float)iArea < fMinCreatedArea.Float())
        iArea = 0;
    if (iArea != pEffect->GetArea())
    {
        pEffect->SetArea(iArea);
        pAreaLayout->Set(Tile::eUser0, (float)iArea);
    }
    if (!iArea)
        pAreaLayout->Set(Tile::eUser0, "-");
    if (pAttributeButton->GetFloat(Tile::eVisible) != 1.0f)
    {
        const char* pText = ActorValue::GetActorValueName((ActorValue::Index)pEffect->data.iActorValue);
        pAttributeButton->Set(Tile::eUser0, pText);
    }
    if (pSkillButton->GetFloat(Tile::eVisible) != 1.0f)
    {
        const char* pText = ActorValue::GetActorValueName((ActorValue::Index)pEffect->data.iActorValue);
        pSkillButton->Set(Tile::eUser0, pText);
    }
    char strTemp[64];
    if (pSpellMakingMenu)
    {
        PlayerCharacter* player = pPlayer;
        float fcost = pSpellMakingMenu->pSpell->GetCost(player);
        sprintf(strTemp, "%d", (SInt32)fcost);
        this->pMenu->Set(Tile::eUser1, strTemp);
        sprintf(strTemp, "%d", (SInt32)(fSpellmakingGoldMult.Float() * fcost));
        this->pMenu->Set(Tile::eUser2, strTemp);
        sprintf(strTemp, "%d", pPlayer->GetGoldAmount());
        this->pMenu->Set(Tile::eUser9, strTemp);
        return;
    }
    if (pEnchantmentMenu->pEnchantableItem->GetCastingType() == MagicSystem::CONSTANT_EFFECT)
    {
        this->pMenu->Set(Tile::eUser1, sMiscConstantEffect.uValue.str);
        float charge = pEffect->GetEffectSetting()->GetConstantEffectBarterFactor() * iMagnitude;
        sprintf(strTemp, "%d", (SInt32)charge);
        this->pMenu->Set(Tile::eUser2, strTemp);
        sprintf(strTemp, "%d", pPlayer->GetGoldAmount());
        this->pMenu->Set(Tile::eUser9, strTemp);
        SInt32 state = 2;
        if (!(charge > pPlayer->GetGoldAmount()))
            state = 1;
        this->pMenu->Set(Tile::eUser5, (float)state);
        return;
    }
    MagicItemForm* item = pEnchantmentMenu->pEnchantment;
    float fcost = item->GetCost(pPlayer);
    float capacity;
    if (*SettingFloat(pfEnchantEffectLimits[pEnchantmentMenu->pSoulGem->GetSoul()]) < pEnchantmentMenu->pSoulGem->GetSoulValue())
        capacity = *SettingFloat(pfEnchantEffectLimits[pEnchantmentMenu->pSoulGem->GetSoul()]);
    else
        capacity = (float)pEnchantmentMenu->pSoulGem->GetSoulValue();
    SInt32 imax = (SInt32)capacity;
    SInt32 costInt = (SInt32)fcost;
    sprintf(strTemp, "%d (%d)", costInt, imax);
    this->pMenu->Set(Tile::eUser1, strTemp);
    sprintf(strTemp, "%d", (SInt32)(fEnchantmentGoldMult.Float() * fcost));
    this->pMenu->Set(Tile::eUser2, strTemp);
    sprintf(strTemp, "%d", pPlayer->GetGoldAmount());
    this->pMenu->Set(Tile::eUser9, strTemp);
    SInt32 uses;
    if (fcost >= 1.0f)
        uses = pEnchantmentMenu->pSoulGem->GetSoulValue() / costInt;
    else
        uses = -1;
    this->pMenu->Set(Tile::eUser3, (float)uses);
    SInt32 state = (fcost > imax) ? 2 : 1;
    this->pMenu->Set(Tile::eUser4, (float)state);
    state = (fEnchantmentGoldMult.Float() * fcost > pPlayer->GetGoldAmount()) ? 2 : 1;
    this->pMenu->Set(Tile::eUser5, (float)state);
}

extern SettingT<GameSettingCollection> sMagnitudeText;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A08E0 XB1.2.1 0x82309180 PC1.2 0x005A0790 PC1.1 0x00593140 PC1.0 0x00593340 XB1.0 ?.
Tile* EffectSettingMenu::Create(EffectItem* apEffect, bool abNew)
{
    Tile* pold_menu_tile = Tile::GetMenuByClass(Interface::eEffectSettingMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\dialog\\enchantmentsetting_menu.xml");
    EffectSettingMenu* pmenu = (EffectSettingMenu*)ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x413)
    {
    pmenu->SetMenuTile((TileMenu*)ptile);
    if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
        ptile->Set(Tile::eDepth, ftop_depth);
    pmenu->SetParentMenu();
    SInt32 nNumValidRanges = 0;
    pmenu->bNew = abNew;
    bool bEmptyMenu = true;
    bool isConstant = pmenu->pEnchantmentMenu
        && dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pmenu->pEnchantmentMenu->pItemEnchant->GetContainerObject())->GetCastingType() == MagicSystem::CONSTANT_EFFECT;
    bool isWeapon = pmenu->pEnchantmentMenu
        && dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pmenu->pEnchantmentMenu->pItemEnchant->GetContainerObject())->GetCastingType() == MagicSystem::WHEN_STRIKES;
    if (abNew)
    {
        pmenu->pEffect = new EffectItem(apEffect);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pmenu->pEffect->SetArea((SInt32)(fMinCreatedArea.uValue.f - 1.0f));
#else
        pmenu->pEffect->SetArea((SInt32)(fMinCreatedArea.uValue.f - 1.0));
#endif
        pmenu->pEffect->SetMagnitude((SInt32)fMinCreatedMag.uValue.f);
        pmenu->pEffect->SetDuration((SInt32)fMinCreatedDur.uValue.f);
        if (!isWeapon && pmenu->pEffect->SetRange((MagicSystem::Range)0))
            nNumValidRanges = 1;
        if (!isConstant)
        {
            if (!isWeapon && pmenu->pEffect->SetRange((MagicSystem::Range)2))
                nNumValidRanges++;
            if (pmenu->pEffect->SetRange((MagicSystem::Range)1))
                nNumValidRanges++;
        }
        pmenu->pDeleteButton->Set(Tile::eVisible, 1);
        pmenu->AddEffect(pmenu->pEffect);
    }
    else
    {
        pmenu->pEffect = apEffect;
        if (!isWeapon && apEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RANGE_SELF))
            nNumValidRanges = 1;
        if (!isConstant)
        {
            if (!isWeapon && apEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RANGE_TARGET))
                nNumValidRanges++;
            if (apEffect->GetEffectSetting()->IsFlagSet(EffectSetting::RANGE_TOUCH))
                nNumValidRanges++;
        }
        pmenu->pDeleteButton->Set(Tile::eVisible, 2);
        if (apEffect->GetArea())
        {
            BSStringT<char> strtmp;
            strtmp.SPrintF("%d", apEffect->GetArea());
            pmenu->pAreaLayout->Set(Tile::eUser0, strtmp.m_data);
        }
        else
            pmenu->pAreaLayout->Set(Tile::eUser0, "-");
    }
    UInt32 actorValue = pmenu->pEffect->data.iActorValue;
    pmenu->nSaveActorValueIndex = (ActorValue::Index)actorValue;
    if (apEffect->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR))
    {
        const char* pText = ActorValue::GetActorValueName((ActorValue::Index)actorValue);
        pmenu->pSkillButton->Set(Tile::eVisible, 1);
        pmenu->pAttributeButton->Set(Tile::eVisible, 2);
        pmenu->pAttributeButton->Set(Tile::eUser0, pText);
        bEmptyMenu = false;
    }
    else if (apEffect->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_SKILL))
    {
        const char* pText = ActorValue::GetActorValueName((ActorValue::Index)actorValue);
        pmenu->pAttributeButton->Set(Tile::eVisible, 1);
        pmenu->pSkillButton->Set(Tile::eVisible, 2);
        pmenu->pSkillButton->Set(Tile::eUser0, pText);
        bEmptyMenu = false;
    }
    else
    {
        pmenu->pAttributeButton->Set(Tile::eVisible, 1);
        pmenu->pSkillButton->Set(Tile::eVisible, 1);
        ptile->Set(Tile::eUser1, 0);
    }
    pmenu->nSaveRange = pmenu->pEffect->data.iRange;
    if (pmenu->pSpellMakingMenu && nNumValidRanges > 1)
    {
        pmenu->pRangeButton->Set(Tile::eVisible, 2);
        pmenu->pRangeButton->Set(Tile::eUser0, MagicSystem::GetMagicRangeName(pmenu->nSaveRange));
        bEmptyMenu = false;
    }
    else
        pmenu->pRangeButton->Set(Tile::eVisible, 1);
    pmenu->nSaveArea = pmenu->pEffect->GetArea();
    float fmin;
    float frange;
    float fJump;
    if (!pmenu->pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_AREA) && pmenu->pEffect->data.iRange)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fmin = *fMinCreatedArea.GetFloatPtr() - 1.0f;
#else
        fmin = *fMinCreatedArea.GetFloatPtr() - 1.0;
#endif
        frange = *fMaxCreatedArea.GetFloatPtr();
        fJump = frange - fmin;
        pmenu->pAreaSlider->Set(Tile::eVisible, 2);
        pmenu->pAreaSlider->Set(Tile::eUser1, fmin);
        pmenu->pAreaSlider->Set(Tile::eUser2, frange);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fJump = fJump / 10.0f;
#else
        fJump = fJump / 10.0;
#endif
        pmenu->pAreaSlider->Set(Tile::eUser4, RoundToMultiple(fJump, 5.0f));
        fJump = (float)pmenu->nSaveArea - fmin;
        pmenu->pAreaSlider->Set(Tile::eUser5, fJump);
        pmenu->pAreaSlider->Set(Tile::eUser5, 0.0f);
        bEmptyMenu = false;
    }
    else
        pmenu->pAreaSlider->Set(Tile::eVisible, 1);
    pmenu->nSaveMagnitude = pmenu->pEffect->GetMagnitude();
    if (!pmenu->pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE)
        && !(pmenu->pEnchantmentMenu && pmenu->pEnchantmentMenu->pEnchantableItem->GetCastingType() == MagicSystem::CONSTANT_EFFECT))
    {
        pmenu->pMagnitudeLayout->Set(Tile::eVisible, 2);
        bEmptyMenu = false;
        BSStringT<char> strLabel;
        if (pmenu->pEffect->data.iEffectID != 'NEPO' && pmenu->pEffect->data.iEffectID != 'KCOL')
        {
            fmin = *fMinCreatedMag.GetFloatPtr();
            frange = *fMaxCreatedMag.GetFloatPtr();
            strLabel.SPrintF("%s:", sMagnitudeText.String());
            fJump = frange - fmin;
            pmenu->pMagnitudeLayout->Set(Tile::eUser0, 1);
            pmenu->pMagnitudeSlider->Set(Tile::eUser1, fmin);
            pmenu->pMagnitudeSlider->Set(Tile::eUser2, frange);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fJump = fJump / 10.0f;
#else
            fJump = fJump / 10.0;
#endif
            pmenu->pMagnitudeSlider->Set(Tile::eUser4, RoundToMultiple(fJump, 5.0f));
            fJump = (float)pmenu->nSaveMagnitude - fmin;
            pmenu->pMagnitudeSlider->Set(Tile::eUser5, fJump);
            pmenu->pMagnitudeSlider->Set(Tile::eUser5, 0);
            if (pmenu->pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::MAGNITUDE_LEVEL))
            {
                fJump = (float)pmenu->nSaveMagnitude * *fMagicLevelMagnitudeMult.GetFloatPtr();
                pmenu->pMagnitudeLayout->Set(Tile::eUser3, fJump);
            }
        }
        else
        {
            strLabel.SPrintF("%s:", sLockLevelText.String());
            pmenu->pMagnitudeLayout->Set(Tile::eUser0, 2);
            pmenu->eCurLockLevel = REFR_LOCK::NumericValueToEnum(pmenu->nSaveMagnitude);
            Setting* setting = pLockLevelNames[pmenu->eCurLockLevel];
            if (setting)
                pmenu->pMagnitudeLayout->Set(Tile::eUser1, setting->uValue.str);
            else
                pmenu->pMagnitudeLayout->Set(Tile::eUser1, (const char*)0);
            pmenu->pEffect->SetMagnitude(REFR_LOCK::EnumToNumericValue((LOCK_LEVEL)pmenu->eCurLockLevel));
        }
        pmenu->pMagnitudeLayout->Set(Tile::eUser2, strLabel.m_data);
    }
    else
        pmenu->pMagnitudeLayout->Set(Tile::eVisible, 1);
    pmenu->nSaveDuration = pmenu->pEffect->GetDuration();
    if (!pmenu->pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::NO_DURATION) && !isConstant)
    {
        fmin = *fMinCreatedDur.GetFloatPtr();
        frange = *fMaxCreatedDur.GetFloatPtr();
        fJump = frange - fmin;
        pmenu->pDurationSlider->Set(Tile::eVisible, 2);
        pmenu->pDurationSlider->Set(Tile::eUser1, fmin);
        pmenu->pDurationSlider->Set(Tile::eUser2, frange);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fJump = fJump / 10.0f;
#else
        fJump = fJump / 10.0;
#endif
        pmenu->pDurationSlider->Set(Tile::eUser4, RoundToMultiple(fJump, 5.0f));
        fJump = (float)pmenu->nSaveDuration - fmin;
        pmenu->pDurationSlider->Set(Tile::eUser5, fJump);
        pmenu->pDurationSlider->Set(Tile::eUser5, 0.0f);
        bEmptyMenu = false;
    }
    else
        pmenu->pDurationSlider->Set(Tile::eVisible, 1.0f);
    const char* icon = apEffect->GetEffectSetting()->GetTextureName();
    char path[0x104];
    sprintf(path, "%s\\%s", "Icons", icon);
    pmenu->pEffectIcon->Set(Tile::eFilename, path);
    pmenu->pEffectName->Set(Tile::eString, apEffect->GetEffectName());
    pmenu->PrepForVisibility(0);
    if (!bEmptyMenu)
        return ptile;
    if (abNew)
    {
        Close();
        return ptile;
    }
    pmenu->DoClick(22, pmenu->pDeleteButton);
    }
    else if (!pmenu->pMenu)
        return 0;
    delete pmenu;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059FC60 XB1.2.1 0x8230A050 PC1.2 0x0059FB10 PC1.1 0x00592770 PC1.0 0x00592970 XB1.0 ?.
void EffectSettingMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eEffectSettingMenu);
    if (pTile)
    {
        EffectSettingMenu* pMenu = (EffectSettingMenu*)pTile->GetMenu();
        if (pMenu)
        {
            pMenu->UpdateParentMenu();
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Finds the spellmaking or enchantment menu that opened this menu.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059FE70 XB1.2.1 ? PC1.2 0x0059FD20 PC1.1 0x00592660 PC1.0 0x00592860 XB1.0 ?.
void EffectSettingMenu::SetParentMenu()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eSpellMakingMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
            pSpellMakingMenu = (SpellMakingMenu*)pMenu;
        return;
    }
    pTile = (Tile*)Tile::GetMenuByClass(Interface::eEnchantmentMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
            pEnchantmentMenu = (EnchantmentMenu*)pMenu;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059FBF0 XB1.2.1 ? PC1.2 0x0059FAA0 PC1.1 0x00592630 PC1.0 0x00592830 XB1.0 ?.
void EffectSettingMenu::AddEffect(EffectItem* effect)
{
    if (pSpellMakingMenu)
        pSpellMakingMenu->pSpell->AddItem(effect);
    else if (pEnchantmentMenu)
        pEnchantmentMenu->pEnchantment->AddItem(effect);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059FE30 XB1.2.1 0x8230B480 PC1.2 0x0059FCE0 PC1.1 0x00592E10 PC1.0 0x00593010 XB1.0 ?.
void EffectSettingMenu::RemoveEffect(EffectItem* apEffect)
{
    if (pSpellMakingMenu)
    {
        ((SpellMakingMenu*)pSpellMakingMenu)->pSpell->RemoveEffect(apEffect);
        delete apEffect;
    }
    else if (pEnchantmentMenu)
    {
        ((EnchantmentMenu*)pEnchantmentMenu)->pEnchantment->RemoveEffect(apEffect);
        delete apEffect;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0059FEC0 XB1.2.1 ? PC1.2 0x0059FD70 PC1.1 0x005926B0 PC1.0 0x005928B0 XB1.0 ?.
void EffectSettingMenu::RestoreEffects(EffectItem* effect)
{
    effect->SetRange((MagicSystem::Range)nSaveRange);
    effect->data.iActorValue = nSaveActorValueIndex;
    effect->SetDuration(nSaveDuration);
    effect->SetMagnitude(nSaveMagnitude);
    effect->SetArea(nSaveArea);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void EffectSettingMenu::UpdateParentMenu()
{
    if (pSpellMakingMenu)
    {
        ((SpellMakingMenu*)pSpellMakingMenu)->UpdateKnownEffects();
        ((SpellMakingMenu*)pSpellMakingMenu)->UpdateAddedEffects();
    }
    else if (pEnchantmentMenu)
    {
        ((EnchantmentMenu*)pEnchantmentMenu)->UpdateKnownEffects();
        ((EnchantmentMenu*)pEnchantmentMenu)->UpdateAddedEffects();
    }
}
