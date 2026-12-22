// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SpellMakingMenu.cpp).
#include <mbstring.h>
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include <string.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESSaveLoadGame.h"
#include "Types.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D74B0 XB1.2.1 0x8235B728 PC1.2 0x005D7280 PC1.1 0x005C7DB0 PC1.0 0x005C7F40 XB1.0 ?.
void SpellMakingMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x1:
        pBackground = apTile;
        break;
    case 0x6:
        pKnownEffectList = apTile;
        break;
    case 0x7:
        pAddedEffectList = apTile;
        break;
    case 0x8:
        pFocus = apTile;
        break;
    case 0x9:
        pKnownEffectScroll = apTile;
        break;
    case 0xA:
        pKnownEffectMarker = apTile;
        break;
    case 0xB:
        pAddedEffectScroll = apTile;
        break;
    case 0xC:
        pAddedEffectMarker = apTile;
        break;
    case 0xE:
        pCreateButton = apTile;
        break;
    case 0xF:
        pExitButton = apTile;
        break;
    case 0x2:
        pSpellNameBackground = apTile;
        break;
    case 0x14:
        pSpellNameText = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D76F0 XB1.2.1 0x8235B800 PC1.2 0x005D74C0 PC1.1 0x005C7E90 PC1.0 0x005C8020 XB1.0 ?.
void SpellMakingMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    int y = pim->GetCursorY();
    fScrollOffset = pKnownEffectMarker->GetRealY() - y;
    int y2 = pim->GetCursorY();
    fScrollOffset2 = pAddedEffectMarker->GetRealY() - y2;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D7780 XB1.2.1 0x8235BF90 PC1.2 0x005D7550 PC1.1 0x005C8350 PC1.0 0x005C84E0 XB1.0 ?.
void SpellMakingMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (!apTarget || (pPlayerEffectList->IsEmpty()))
        return;
    if (aiID == 0xE || aiID == 0xF)
        apTarget->Set(Tile::eAlpha, 0.0f);
    if ((SInt32)aiID < 0x3E8 && aiID != 2)
    {
        pFocus->Set(Tile::eVisible, 1.0f);
        return;
    }
    cDelayFocusHide = 0xFF;
    pLastFocus = 0;
    if (!pFocus)
        return;
#ifndef XENON
#ifdef VIBLIVION_SDL
    if (!PAD_UI())   // DoGamepadEvent played it
#endif
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - pFocus->GetFloat(Tile::eUser15)));
    pFocus->Set(Tile::eWidth, (float)(apTarget->GetFloat(Tile::eWidth) - 8.0f));
    pFocus->Set(Tile::eHeight, (float)(apTarget->GetFloat(Tile::eHeight) - 8.0f));
    pFocus->Set(Tile::eX, (float)(apTarget->GetRealX() + 4.0f));
    pFocus->Set(Tile::eY, (float)(apTarget->GetRealY() + 4.0f));
    pFocus->Set(Tile::eVisible, 2.0f);
    pLastFocus = apTarget;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D8130 XB1.2.1 0x8235C228 PC1.2 0x005D7F00 PC1.1 0x005C8980 PC1.0 0x005C8B10 XB1.0 ?.
void SpellMakingMenu::DoIdle()
{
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
                benterflag = 1;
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
        pSpell->SetFullName(text);
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D7910 XB1.2.1 0x8235C2D8 PC1.2 0x005D76E0 PC1.1 0x005C7F10 PC1.0 0x005C80A0 XB1.0 ?.
void SpellMakingMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    pFocus->Set(Tile::eVisible, 1.0f);
    if (aiID == 14 || aiID == 15)
        apTarget->Set(Tile::eAlpha, 255.0f);
}

// Drags the scroll bar thumb with the cursor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D7950 XB1.2.1 0x8235C360 PC1.2 0x005D7720 PC1.1 0x005C7F50 PC1.0 0x005C80E0 XB1.0 ?.
void SpellMakingMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID != 10 && aiID != 12)
        return;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    Tile* psb = aiID == 10 ? pKnownEffectScroll : pAddedEffectScroll;
    float imax = psb->GetFloat(Tile::eUser2);
    float imin = psb->GetFloat(Tile::eUser1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, psb), 0.0), 1.0);
    psb->Set(Tile::eUser5, -1000000000.0f);
    psb->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5));
#else
    float fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, psb), 0.0f), 1.0f);
    psb->Set(Tile::eUser5, -1000000000.0f);
    psb->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5f));
#endif
    psb->Set(Tile::eUser5, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D7B80 XB1.2.1 0x8235C700 PC1.2 0x005D7950 PC1.1 0x005C8170 PC1.0 0x005C8300 XB1.0 ?.
void SpellMakingMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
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

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D8660 XB1.2.1 0x8235CF10 PC1.2 0x005D8430 PC1.1 0x005C8EC0 PC1.0 0x005C9050 XB1.0 ?.
bool SpellMakingMenu::DoKey(SInt32 aikey)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->HandleKey(aikey);
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pSpell->SetFullName(text);
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void SpellMakingMenu::UpdateName()
{
    pSpellNameText->Set(Tile::eString, pNameTextField->GetDisplayText());
}

template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B38990 XB1.2.1 ? PC1.2 0x00B38990 PC1.1 0x00AF807C PC1.0 0x00ADF180 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sDuplicateName;
// GLOBAL PC1.2.1 0x00B38988 XB1.2.1 ? PC1.2 0x00B38988 PC1.1 0x00AF8794 PC1.0 0x00ADF810 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSkillLevelTooLow;
// GLOBAL PC1.2.1 0x00B38998 XB1.2.1 ? PC1.2 0x00B38998 PC1.1 0x00AF7D0C PC1.0 0x00ADEE38 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAddAnEffect;
// GLOBAL PC1.2.1 0x00B389A0 XB1.2.1 ? PC1.2 0x00B389A0 PC1.1 0x00AF88C8 PC1.0 0x00ADF678 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMissingSpellName;
// GLOBAL PC1.2.1 0x00B389A8 XB1.2.1 ? PC1.2 0x00B389A8 PC1.1 0x00AF8420 PC1.0 0x00ADEDE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSpellmakingSuccess;
// GLOBAL PC1.2.1 0x00B389F8 XB1.2.1 ? PC1.2 0x00B389F8 PC1.1 0x00AF78C0 PC1.0 0x00ADE808 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEffectAlreadyAdded;
// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;
// GLOBAL PC1.2.1 0x00B37FE0 XB1.2.1 ? PC1.2 0x00B37FE0 PC1.1 0x00AF7370 PC1.0 0x00ADE4C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSpellmakingGoldMult;
namespace SkillLevel { SInt32 GetSkillLevelMinimum(Value aeLevel); }

// FUNCTION PC1.2.1 0x005D73C0 XB1.2.1 0x8235B150 PC1.2 0x005D7190 PC1.1 0x005C7C70 PC1.0 0x005C7E00 XB1.0 ?.
SpellMakingMenu::SpellMakingMenu()
{
    pBackground = 0;
    pKnownEffectList = 0;
    pAddedEffectList = 0;
    pFocus = 0;
    pKnownEffectScroll = 0;
    pKnownEffectMarker = 0;
    pAddedEffectScroll = 0;
    pAddedEffectMarker = 0;
    pCreateButton = 0;
    pExitButton = 0;
    benterflag = 0;
    pSpell = new SpellItem();
    pLastFocus = 0;
    cDelayFocusHide = 0xFF;
    fScrollOffset = 0.0f;
    fScrollOffset2 = 0.0f;
    pPlayerEffectList = 0;
    pNameTextField = new EditableTextField();
}

// FUNCTION PC1.2.1 0x005D7610 XB1.2.1 0x8235B320 PC1.2 0x005D73E0 PC1.1 0x005C82D0 PC1.0 0x005C8460 XB1.0 ?.
SpellMakingMenu::~SpellMakingMenu()
{
    if (pPlayerEffectList)
    {
        pPlayerEffectList->RemoveAll();
        delete pPlayerEffectList;
    }
    delete pNameTextField;
}

// Opens the spellmaking menu, replacing any open one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D86C0 XB1.2.1 0x8235B3A0 PC1.2 0x005D8490 PC1.1 0x005C8F20 PC1.0 0x005C90B0 XB1.0 ?.
Tile* SpellMakingMenu::Create()
{
    Menu* old = (Menu*)Tile::GetMenuByClass(Interface::eSpellMakingMenu);
    if (old)
        delete old;
    InterfaceManager* manager = InterfaceManager::Instance(false, true);
    float scale = Tile::GetMaximumDepth();
    Tile* tile = manager->GetMenusRoot()->ReadFile("Data\\Menus\\dialog\\Spellmaking.xml");
    Menu* base = tile->GetMenu();
    if (!base)
        return 0;
    if (base->GetClass() == 0x411)
    {
    InterfaceManager::PlayMenuSound(MENU_SOUND_FADE);
    base->SetMenuTile(dynamic_cast<TileMenu*>(tile));
    SpellMakingMenu* menu = dynamic_cast<SpellMakingMenu*>(base);
    if (tile->GetFloat(Tile::eStackingType) == 6006.0f || tile->GetFloat(Tile::eStackingType) == 102.0f)
        tile->Set(Tile::eDepth, scale);
    EffectSetting* pFilter = EffectSetting::CreateFilter();
    pFilter->SetFlag(EffectSetting::CREATE_SPELLMAKING, true); pFilter->SetFlag(EffectSetting::PLAYER_KNOWS, true);
    if (menu->pPlayerEffectList)
    {
        menu->pPlayerEffectList->RemoveAll();
        delete menu->pPlayerEffectList;
    }
    BSSimpleList<EffectSetting*>* pEffects = EffectSettingCollection::GetEffectSettings(pFilter, false, 0, true);
    menu->pPlayerEffectList = (BSSimpleList<EffectSetting*>*)pEffects;
    pPlayer->AdjustEffectSettingList(pEffects);
    delete pFilter;
    menu->pMenu->Set(Tile::eUser7, (float)pPlayer->GetGoldAmount());
    menu->UpdateKnownEffects();
    base->PrepForVisibility(0);
    return tile;
    }
    if (base->GetMenuTile())
        delete base;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D76A0 XB1.2.1 0x8235B690 PC1.2 0x005D7470 PC1.1 0x005C7D60 PC1.0 0x005C7EF0 XB1.0 ?.
void SpellMakingMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eSpellMakingMenu);
    if (pTile)
    {
        Menu* pMenu = pTile->GetMenu();
        if (pMenu)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_REMOVE_TOKEN);
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

#ifdef XENON
extern SettingT<GameSettingCollection> sEntryInstructions1;
extern SettingT<GameSettingCollection> sEntryInstructions2;
extern SettingT<GameSettingCollection> sSpell;
#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D7CA0 XB1.2.1 0x8235B8D0 PC1.2 0x005D7A70 PC1.1 0x005C84C0 PC1.0 0x005C8650 XB1.0 ?.
void SpellMakingMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->SetEditing(0);
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pSpell->SetFullName(text);
    }
    else if (aiID == 2)
    {
#ifdef XENON
        // The Xbox takes the name from the on-screen keyboard; DoIdle collects the result.
        BSStringT<char> text;
        text.SPrintF("%s %s %s", sEntryInstructions1.uValue.str, sSpell.uValue.str, sEntryInstructions2.uValue.str);
        kKeyboard.Activate(31, benterflag ? pSpellNameText->GetString(Tile::eString) : 0, text.m_data);
#else
        ReadyTextField();
        UpdateName();
        const char* text = pNameTextField->GetEnteredText();
        pSpell->SetFullName(text);
#endif
    }
    if (aiID == 0xF)
    {
        if (pSpell)
            delete pSpell;
        Close();
    }
    else if (aiID == 0xE)
    {
        if (pNameTextField->GetEnteredText())
        {
        if (!pSpell->IsEmpty())
        {
        bool bNameMatch = false;
        BSSimpleList<SpellItem*>* pCurrentNode = pDataHandler->GetSpellItemList();
        do
        {
            if (!pCurrentNode || !pCurrentNode->m_item)
                break;
            const char* other = ((SpellItem*)pCurrentNode->m_item)->GetFullName();
            const char* name = pSpell->GetFullName();
            bNameMatch = !_mbscmp((const unsigned char*)name, (const unsigned char*)other);
            pCurrentNode = pCurrentNode->m_pkNext;
        } while (!bNameMatch);
        if (bNameMatch)
        {
            Interface::CreateMessageMenu(sDuplicateName.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            DoLeave(0xE, apTarget);
        }
        else
        {
        SInt32 igold = pSpell->GetCost(pPlayer) * fSpellmakingGoldMult.uValue.f;
        if (pPlayer->GetGoldAmount() >= igold)
        {
        EffectItem* peffect = pSpell->GetCostliestEffect((MagicSystem::Range)3, false);
        SInt32 iskilllevel = SkillLevel::GetSkillLevelMinimum(MagicFormulas::GetMagicSpellLevel(peffect->GetCost(0)));
        if (pPlayer->GetActorValue(MagicSystem::MagicSchoolToSkill(peffect->GetMagicSchool())) >= iskilllevel)
        {
        pPlayer->AddSpell(pSpell);
        pPlayer->GetExtra()->GetContainerChanges()->RemoveGold(pPlayer, igold, 0);
        pDataHandler->AddFormToDataHandler(pSpell);
        pSaveLoadGame->AddCreatedBaseObject(pSpell);
#ifdef VIBLIVION_OBSE
        OBSEHooks::ItemCreated(OBSEHooks::kCreated_Spell, pSpell, true);
#endif
        InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
        Close();
        Interface::ShowText(sSpellmakingSuccess.uValue.str, 0, 1, 5.0f);
        }
        else
        {
            Interface::CreateMessageMenu(sSkillLevelTooLow.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            DoLeave(0xE, apTarget);
        }
        }
        else
        {
            Interface::CreateMessageMenu(sNotEnoughGold.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            DoLeave(0xE, apTarget);
        }
        }
        }
        else
        {
            Interface::CreateMessageMenu(sAddAnEffect.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            DoLeave(0xE, apTarget);
        }
        }
        else
        {
            Interface::CreateMessageMenu(sMissingSpellName.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            DoLeave(0xE, apTarget);
        }
    }
    else if (apTarget->GetFloat(Tile::eUser6) == 10.0f)
    {
        BSSimpleList<EffectSetting*>* pCurrentNode = pPlayerEffectList;
        SInt32 i = 0;
        SInt32 index = apTarget->GetFloat(Tile::eUser0);
        for (; pCurrentNode; pCurrentNode = pCurrentNode->m_pkNext, i++)
        {
            if (i == index)
            {
                EffectSetting* pItem = (EffectSetting*)pCurrentNode->m_item;
                if (!pItem)
                    return;
                if (pSpell->HasEffect(pItem->GetEffectID(), ActorValue::ACTOR_VALUE_COUNT) && !pItem->IsFlagSetAny(0x180000))
                {
                    Interface::CreateMessageMenu(sEffectAlreadyAdded.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
                    return;
                }
                EffectItem* peffect = new EffectItem(pItem);
                if (pItem->IsFlagSet(EffectSetting::USE_ASSOCIATED_SKILL))
                    peffect->data.iActorValue = ActorValue::ARMORER;
                else if (pItem->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR))
                    peffect->data.iActorValue = ActorValue::STRENGTH;
                peffect->SetEffect(pItem);
                EffectSettingMenu::Create(peffect, true);
                if (peffect)
                    delete peffect;
                return;
            }
        }
    }
    else if (aiID == 0xBB8)
    {
        SpellItem* pCurrentItem = pSpell;
        if (pCurrentItem)
        {
            for (UInt32 i = 0; i < pCurrentItem->ItemsInList(); i++)
            {
                if (i == (SInt32)apTarget->GetFloat(Tile::eUser3))
                {
                    EffectItem* peffect = pCurrentItem->GetEffectItem(i);
                    if (peffect)
                    {
                        EffectSettingMenu::Create(peffect, false);
                        return;
                    }
                }
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D8180 XB1.2.1 0x8235C8C8 PC1.2 0x005D7F50 PC1.1 0x005C89D0 PC1.0 0x005C8B60 XB1.0 ?.
void SpellMakingMenu::UpdateKnownEffects()
{
    pKnownEffectList->DeleteChildren();
    bool bhasSummonEffect = false;

    BSSimpleList<EffectItem*>* pcur = pSpell;
    do
    {
        if (!pcur || !pcur->GetItem())
            break;
        EffectItem* pItem = pcur->m_item;
        pcur = pcur->m_pkNext;
        bhasSummonEffect = pItem->GetEffectSetting()->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE);
    } while (!bhasSummonEffect);
    BSSimpleList<EffectSetting*>* plist = pPlayerEffectList;
    SInt32 i = 0;
    SInt32 ilistIndex = 0;
    for (; plist; plist = plist->m_pkNext, i++)
    {
        EffectSetting* peffect = (EffectSetting*)plist->m_item;
        if (!peffect)
            continue;
        if (IsEffectOnAddedList(peffect))
            continue;
        if (bhasSummonEffect && peffect->IsFlagSet(EffectSetting::USE_ASSOCIATED_CREATURE))
            continue;
        Tile* pnew = RenderTemplate(pKnownEffectList, "known_effect_template", 0);
        if (!pnew)
            continue;
        pnew->Set(Tile::eUser0, (float)i);
        pnew->Set(Tile::eID, (float)(ilistIndex + 1000));
        pnew->Set(Tile::eListIndex, (float)ilistIndex);
        pnew->Set(Tile::eUser3, peffect->GetFullName());
        pnew->SetName(peffect->GetFullName());
        const char* pIcon = peffect->GetTextureName();
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", pIcon);
        pnew->Set(Tile::eUser1, picon);
        pnew->Set(Tile::eUser4, (float)(SInt32)peffect->GetEffectID());
        pnew->Set(Tile::eUser6, 10.0f);
        pnew->Set(Tile::eTarget, 2.0f);
        ilistIndex++;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D8370 XB1.2.1 0x8235CB78 PC1.2 0x005D8140 PC1.1 0x005C8BC0 PC1.0 0x005C8D50 XB1.0 ?.
void SpellMakingMenu::UpdateAddedEffects()
{
    pAddedEffectList->DeleteChildren();
    if (!pSpell)
        return;
    SInt32 iline_num = 0;
    MagicItem* pMagic = pSpell;
    for (UInt32 i = 0; i < pMagic->BSSimpleList<EffectItem*>::ItemsInList(); i++)
    {
        EffectItem* peffectitem = pMagic->GetEffectItem(i);
        if (!peffectitem)
            continue;
        Tile* pnew = RenderTemplate(pAddedEffectList, "added_effect_template", 0);
        if (!pnew)
            continue;
        pnew->SetName(peffectitem->GetEffectName());
        const char* pIcon = peffectitem->GetEffectSetting()->GetTextureName();
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", pIcon);
        pnew->Set(Tile::eID, 3000.0f);
        pnew->Set(Tile::eUser0, (float)iline_num);
        iline_num++;
        pnew->Set(Tile::eUser1, picon);
        pnew->Set(Tile::eUser2, peffectitem->GetEffectString(pSpell, 1.0f));
        pnew->Set(Tile::eUser3, (float)i);
    }
    EffectItem* peffect = pSpell->GetCostliestEffect((MagicSystem::Range)3, false);
    if (peffect)
    {
        if (SkillLevel::GetSkillLevelMinimum(MagicFormulas::GetMagicSpellLevel(pSpell->GetCost(0))) > 0)
        {
            pMenu->Set(Tile::eUser3, pSpell->GetCostliestEffectString().String());
            this->pMenu->Set(Tile::eUser6, 2.0f);
        }
        else
            pMenu->Set(Tile::eUser6, 1.0f);
    }
    Tile* pnew = pMenu;
    pnew->Set(Tile::eUser4, pSpell->GetCost(pPlayer));
    pnew = pMenu;
    float fGold = pSpell->GetCost(pPlayer) * fSpellmakingGoldMult.uValue.f;
    pnew->Set(Tile::eUser5, fGold);
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8235CF70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SpellMakingMenu::ApplyName()
{
    UpdateName();
    pSpell->SetFullName(pNameTextField->GetEnteredText());
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D7590 XB1.2.1 ? PC1.2 0x005D7360 PC1.1 0x005C8260 PC1.0 0x005C83F0 XB1.0 ?.
void SpellMakingMenu::ReadyTextField()
{
    if (!benterflag)
    {
        pSpellNameText->Set(Tile::eString, "");
        benterflag = 1;
    }
    pNameTextField->SetFont((SInt32)pSpellNameText->GetFloat(Tile::eFont));
    pNameTextField->SetMaxSize((SInt32)pSpellNameText->GetFloat(Tile::eWrapWidth));
    pNameTextField->SetEditing(1);
}

// Lists every known effect the spell does not already use.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool SpellMakingMenu::IsEffectOnAddedList(EffectSetting* apEffect)
{
    return pSpell->HasEffect(apEffect->GetEffectID(), ActorValue::ACTOR_VALUE_COUNT);
}
