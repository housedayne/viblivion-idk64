// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MagicMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#ifdef VIBLIVION
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#endif
#include "TESShared/TESActorBase.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESWeather.h"
#include "Types.h"

// Defined in Oblivion/Interface/Interface.cpp.
class MagicItemAndIndex;

// FUNCTION PC1.2.1 0x005B1DC0 XB1.2.1 ? PC1.2 0x005B1D70 PC1.1 0x005A40D0 PC1.0 0x005A4350 XB1.0 ?.
template <>
NiTPointerListBase<DFALL<MagicItemAndIndex * >, MagicItemAndIndex * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x005B28B0 XB1.2.1 0x823232E8 PC1.2 0x005B2670 PC1.1 0x005A43C0 PC1.0 0x005A46E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005B1F20 XB1.2.1 ? PC1.2 0x005B1DF0 PC1.1 0x005A4140 PC1.0 0x005A4460 XB1.0 ?.
MagicMenu::MagicMenu()
{
    pFocus = 0;
    pItemList = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pLastFocus = 0;
    iBeginActive = 0;
    fScrollOffset = 0.0f;
    iFilterFor = 7;
}

// GLOBAL PC1.2.1 0x00B3B404 XB1.2.1 ? PC1.2 0x00B3B404 PC1.1 0x00AFC4C8 PC1.0 0x00AE2EC8 XB1.0 ?. Name src: OR PDB
MenuSort MagicMenu::menuSorter;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B13C0 XB1.2.1 0x82323750 PC1.2 0x005B1310 PC1.1 0x005A31E0 PC1.0 0x005A33C0 XB1.0 ?.
void MagicMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x9:
        pFocus = apTile;
        break;
    case 0xA:
        pItemList = apTile;
        break;
    case 0xB:
        pScrollBar = apTile;
        break;
    case 0xC:
        pScrollMarker = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1540 XB1.2.1 0x823237A8 PC1.2 0x005B14F0 PC1.1 0x005A3230 PC1.0 0x005A3410 XB1.0 ?.
void MagicMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    SInt32 offset = pim->GetCursorY();
    fScrollOffset = pScrollMarker->GetRealY() - offset;
#if defined(XENON) || defined(VIBLIVION_SDL)
    if (PAD_UI() && aiID >= 1001)
        AssignQuickKey(apTarget);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1590 XB1.2.1 0x82323840 PC1.2 0x005B1540 PC1.1 0x005A3280 PC1.0 0x005A3460 XB1.0 ?.
void MagicMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0xC)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 offset = pim->GetCursorY();
        float imarker = (fScrollOffset + offset - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        pScrollMarker->Set(Tile::eUser9, (float)(SInt32)imarker);
        pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1A10 XB1.2.1 0x82324668 PC1.2 0x005B19C0 PC1.1 0x005A3340 PC1.0 0x005A3520 XB1.0 ?.
void MagicMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 1001)
    {
        pLastFocus = 0;
        pFocus->Set(Tile::eVisible, 1.0f);
        Interface::HideMagicPopupMenu();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B28D0 XB1.2.1 0x823246C0 PC1.2 0x005B2690 PC1.1 0x005A43E0 PC1.0 0x005A4700 XB1.0 ?.
bool MagicMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::IsTopMenuID(Interface::eMagicMenu))
    {
        BSStringT<char> str;
        str.SPrintF("Button: %i   - %0.2f", aiButton, afValue);
        GetMenuTile()->Set(Tile::eUser15, str.m_data);
        if (aiButton == Interface::eButtonLT)
        {
            if (afValue >= 1.0)
            {
                HUDMainMenu::ClickWeapon();
                return true;
            }
        }
        else if (aiButton == Interface::eButtonRT)
        {
            if (afValue >= 1.0)
            {
                HUDMainMenu::ClickCompass();
                return true;
            }
        }
        else if (aiButton == Interface::eButtonY)
        {
            QuickKeysMenu::CheckQuickKeys();
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B1410 XB1.2.1 0x82324800 PC1.2 0x005B1360 PC1.1 0x005A3370 PC1.0 0x005A3610 XB1.0 ?.
void MagicMenu::DoIdle()
{
    if (Interface::IsTopMenuID(Interface::eMagicMenu))
        QuickKeysMenu::CheckQuickKeys();
#ifdef VIBLIVION
    CheckForgetKey();
#endif
}

#ifdef VIBLIVION
SettingT<INISettingCollection> bForgetSpell("bForgetSpell:Menus", true);
SettingT<INISettingCollection> bForgetSpellConfirm("bForgetSpellConfirm:Menus", true);
SettingT<INISettingCollection> iForgetSpellKey("iForgetSpellKey:Menus", 211);  // Delete
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;

static UInt32 s_uiForget;  // form ID of the spell the message box asks about

bool CanForgetSpell(SpellItem* apSpell)
{
    if (!apSpell || !pPlayer)
        return false;
    MagicSystem::SpellType eType = apSpell->GetSpellType();
    return (eType == MagicSystem::SPELL || eType == MagicSystem::POWER || eType == MagicSystem::LESSER_POWER)
        && pPlayer->GetActorBase(false)->HasSpell(apSpell);
}

bool ForgetSpell(SpellItem* apSpell)
{
    if (!CanForgetSpell(apSpell) || !pPlayer->RemoveSpell(apSpell))
        return false;
    for (SInt32 i = 0; i < 8; i++)  // a quick key selects its spell without asking who knows it
        QuickKeyList[i].Remove(apSpell);
    // The open menu shows the list anew; nothing may still point at its old lines.
    if (Tile::GetMenuByClass(Interface::eMagicMenu))
    {
        Interface::HideMagicPopupMenu();
        InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        MagicMenu::UpdateList();
    }
    return true;
}

// The forget key: the spell under the cursor, or the selected one when the cursor is on nothing.
void MagicMenu::CheckForgetKey()
{
    if (!bForgetSpell.uValue.b || iForgetSpellKey.uValue.i <= 0 || iForgetSpellKey.uValue.i > 0xFF
        || !appMain->GetControls()->GetKeyboardButton(iForgetSpellKey.uValue.i, TF_PRESSED)
        || !Interface::IsTopMenuID(Interface::eMagicMenu) || Interface::IsConsoleVisible()
        || QuickKeysMenu::bMenuVisible || iFilterFor == eTypeActive)
        return;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    Tile* pTarget = pim->pOverTileTarget ? pim->pOverTileTarget : pim->pMouseOverTarget;
    SInt32 iType = pTarget && pTarget->GetMenu() == this ? (SInt32)pTarget->GetFloat(Tile::eUser7) : 0;
    SpellItem* pSpell = 0;
    if (iType == eTypeGreater || iType == eTypeLesser || iType == eTypeSpell)
    {
        SInt32 iIndex = (SInt32)pTarget->GetFloat(Tile::eUser13);
        for (BSSimpleList<SpellItem*>* pList = &xSpellList; pList && !pSpell; pList = pList->m_pkNext)
            if (!--iIndex)
                pSpell = pList->m_item;
    }
    else if (iType == eTypeScroll || iType == eTypeSpecial)
        return;
    else
        pSpell = dynamic_cast<SpellItem*>(pPlayer->GetSelectedSpell());
    if (!CanForgetSpell(pSpell))
        return;
    if (!bForgetSpellConfirm.uValue.b)
    {
        ForgetSpell(pSpell);
        return;
    }
    s_uiForget = pSpell->GetFormID();
    BSStringT<char> kText;
    kText.SPrintF("%s\n\nDo you really wish to forget this spell? There is no coming back.", pSpell->GetFullName());
    Interface::CreateMessageMenu(kText.String(), ConfirmForget, 1, sYes.String(), sNo.String(), (const char*)0);
}

void MagicMenu::ConfirmForget()
{
    SpellItem* pSpell = dynamic_cast<SpellItem*>(TESForm::GetFormByNumericID(s_uiForget));
    s_uiForget = 0;
    if (Interface::GetMessageMenuResult() == 1)
        ForgetSpell(pSpell);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1A40 XB1.2.1 0x82325C88 PC1.2 0x005B19F0 PC1.1 0x005A37F0 PC1.0 0x005A3A90 XB1.0 ?.
void MagicMenu::FilterFor(SInt32 aiID)
{
    NiTListItem<Tile*>* xelem = pItemList->xChildren.m_pkTail;
    SInt32 ilast_type = -1;
    SInt32 index = -1;
    UInt32 noHeaders = aiID & 8;
    if (noHeaders)
        index = 0;
    GetMenuTile()->Set(Tile::eUser1, -2.0f);
    GetMenuTile()->Set(Tile::eUser2, -2.0f);
    GetMenuTile()->Set(Tile::eUser3, -2.0f);
    GetMenuTile()->Set(Tile::eUser4, -2.0f);
    if (xelem)
    do
    {
        Tile* row = pItemList->xChildren.GetPrev(xelem);
        SInt32 itab = (SInt32)row->GetFloat(Tile::eUser9);
        if ((itab & (SInt32)aiID) && row->GetFloat(Tile::eID) >= 1001.0f)
        {
            SInt32 itype = (SInt32)row->GetFloat(Tile::eUser7);
            if (!noHeaders && itype != ilast_type)
            {
                if (itype & 1)
                {
                    GetMenuTile()->Set(Tile::eUser1, (float)index);
                    ++index;
                }
                else if (itype & 2)
                {
                    GetMenuTile()->Set(Tile::eUser2, (float)index);
                    ++index;
                }
                else if (itype & 4)
                {
                    GetMenuTile()->Set(Tile::eUser3, (float)index);
                    ++index;
                }
                else if (itype & 8)
                {
                    GetMenuTile()->Set(Tile::eUser4, (float)index);
                    ++index;
                }
            }
            ilast_type = itype;
            row->Set(Tile::eUser8, 2.0f);
            row->Set(Tile::eListIndex, (float)index);
            ++index;
        }
        else
            row->Set(Tile::eUser8, 1.0f);
    } while (xelem);
    SInt32 last = index - 1;
    pItemList->Set(Tile::eUser0, (float)(NiMax(0, last)));
    GetMenuTile()->Set(Tile::eUser5, (float)(last < 0 ? 0 : last));
    if (GetMenuTile()->GetFloat(Tile::eUser4) == -2.0f)
        GetMenuTile()->Set(Tile::eUser4, 999999.0f);
    if (GetMenuTile()->GetFloat(Tile::eUser3) == -2.0f)
    {
        Tile* pitem = GetMenuTile();
        pitem->Set(Tile::eUser3, pitem->GetFloat(Tile::eUser4));
    }
    if (GetMenuTile()->GetFloat(Tile::eUser2) == -2.0f)
    {
        Tile* pitem = GetMenuTile();
        pitem->Set(Tile::eUser2, pitem->GetFloat(Tile::eUser3));
    }
    if (GetMenuTile()->GetFloat(Tile::eUser1) == -2.0f)
    {
        Tile* pitem = GetMenuTile();
        pitem->Set(Tile::eUser1, pitem->GetFloat(Tile::eUser2));
    }
    if (!InterfaceManager::Instance(false, true)->bMouseInMotion)
    {
        InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
        InterfaceManager::Instance(false, true)->GetDefaultFocus();
    }
}

// Type location src: inferred.
// CLASS MagicItemAndIndex. Name src: EXE
class MagicItemAndIndex
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicItemAndIndex(ItemChange* apChange, SInt32 aiIndex) : pItem(apChange), iIndex(aiIndex) {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~MagicItemAndIndex() { delete pItem; }
    ItemChange* pItem;            // 00. Name src: OR PDB
    SInt32 iIndex;                  // 04. Name src: OR PDB
};

// Enchanted items listed by the magic menu.
// GLOBAL PC1.2.1 0x00B1435C XB1.2.1 0x82A74DFC PC1.2 0x00B1435C PC1.1 0x00AFC504 PC1.0 0x00AE2F04 XB1.0 ?. Name src: OR PDB
extern NiTList<MagicItemAndIndex*> xScrollList;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B3990 XB1.2.1 0x823239A0 PC1.2 0x005B3750 PC1.1 0x005A5410 PC1.0 0x005A5730 XB1.0 ?.
void MagicMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    QuickKeysMenu* pquickKeysTile = (QuickKeysMenu*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
    if (pquickKeysTile && (SInt32)aiID >= 0x3E9 && QuickKeysMenu::bMenuVisible)
    {
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser13);
        SInt32 itype = (SInt32)apTarget->GetFloat(Tile::eUser7);
        switch (itype)
        {
        case 8:
            for (NiTListItem<MagicItemAndIndex*>* xelem = xScrollList.m_pkHead; xelem; )
            {
                MagicItemAndIndex* xII = xScrollList.GetNext(xelem);
                if (xII->iIndex == iindex)
                {
                    TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>((TESBoundObject*)xII->pItem->GetContainerObject());
                    if (pbook && pbook->GetScroll() && pbook->GetFormEnchanting())
                        pquickKeysTile->AddItemToList(pbook);
                    ItemChange* pitem = xII->pItem;
                    if (pitem)
                    {
                        TESContainer* pCont = pPlayer->HasContainer();
                        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pCont);
                        if (pinventory)
                        {
                            ExtraDataList* pextra = 0;
                            if (pitem->pExtraObjectList)
                                pextra = pitem->pExtraObjectList->m_item;
                            TESBoundObject* type = pitem->GetContainerObject();
                            pinventory->SetQuickKeyItem(type, pextra, QuickKeysMenu::GetCurrentKey());
                        }
                    }
                    break;
                }
            }
            break;
        case 1:
        case 2:
        case 4:
            for (BSSimpleList<SpellItem*>* plist = &xSpellList; plist; plist = plist->m_pkNext)
            {
                if (!--iindex)
                {
                    pquickKeysTile->AddItemToList(plist->m_item);
                    break;
                }
            }
            break;
        }
    }
    if (Tile::GetMenuByClass(Interface::eQuantityMenu))
        return;
    if (aiID >= 1 && aiID <= 5)
    {
        SwitchTabs(aiID, apTarget);
        return;
    }
    if (aiID == 7 || aiID == 8)
    {
        SInt32 ipage = (SInt32)this->pMenu->GetFloat(Tile::eUser0);
        if (aiID == 7)
            ipage--;
        else
            ipage++;
        if (ipage < 1)
            ipage = 5;
        else if (ipage > 5)
            ipage = 1;
        this->pMenu->Set(Tile::eUser0, (float)ipage);
        SwitchTabs(ipage, 0);
        return;
    }
    if ((UInt32)(aiID - 0xD) <= 1)
    {
        SInt32 iCol = aiID - 0xD;
        if (MagicMenu::menuSorter.GetCol() == iCol)
        {
            MagicMenu::menuSorter.ToggleOrder();
            UpdateList();
        }
        else
        {
            MagicMenu::menuSorter.SetCol(iCol);
            MagicMenu::menuSorter.SetAscending();
            UpdateList();
        }
        return;
    }
    if ((SInt32)aiID < 0x3E9)
        return;
    bool bclear_target = false;
    SInt32 iheader_type = (SInt32)apTarget->GetFloat(Tile::eUser7);
    if (iheader_type == 0x10)
        return;
    if (iheader_type == 8)
    {
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser13);
        for (NiTListItem<MagicItemAndIndex*>* xelem = xScrollList.m_pkHead; xelem; )
        {
            MagicItemAndIndex* xII = xScrollList.GetNext(xelem);
            if (xII->iIndex == iindex)
            {
                pPlayer->SetSelectedScroll((TESObjectBOOK*)xII->pItem->GetContainerObject());
                InterfaceManager::PlayMenuSound(MENU_SOUND_SPELL_EQUIP);
                bclear_target = true;
            }
        }
        if (bclear_target)
        {
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
            UpdateList();
        }
        return;
    }
    else
    {
        SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser13);
        SInt32 i = 0;
        SpellItem* spell = 0;
        for (BSSimpleList<SpellItem*>* plist = &xSpellList; plist; )
        {
            spell = plist->m_item;
            plist = plist->m_pkNext;
            if (++i == iindex)
                break;
        }
        if (!spell)
        {
            Warning("Spell item index did was not in saved list.");
            return;
        }
        MagicItem* xII = spell;
        if (xII == pPlayer->GetSelectedSpell())
            return;
        if (pPlayer->GetSelectedScroll())
            pPlayer->SetSelectedScroll(0);
        pPlayer->SetSelectedSpell(xII);
        InterfaceManager::PlayMenuSound(MENU_SOUND_SPELL_EQUIP);
    }
    InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
    UpdateList();
}


#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x823262F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void MagicMenu::AssignQuickKey(Tile* apTarget)
{
    QuickKeysMenu* quickKeys = (QuickKeysMenu*)Tile::GetMenuByClass(Interface::eQuickKeysMenu);
    if (!quickKeys)
        return;
    SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser13);
    switch ((SInt32)apTarget->GetFloat(Tile::eUser7))
    {
    case 8:
        for (NiTListItem<MagicItemAndIndex*>* plist = xScrollList.m_pkHead; plist; )
        {
            MagicItemAndIndex* xII = xScrollList.GetNext(plist);
            if (xII->iIndex == iindex)
            {
                TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>((TESBoundObject*)xII->pItem->GetContainerObject());
                if (pbook && pbook->GetScroll() && pbook->GetFormEnchanting())
                    quickKeys->AddItemToList(pbook);
                ItemChange* pitem = xII->pItem;
                if (pitem)
                {
                    TESContainer* pCont = pPlayer->HasContainer();
                    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(pPlayer, pCont);
                    if (pinventory)
                    {
                        ExtraDataList* pextra = 0;
                        if (pitem->pExtraObjectList)
                            pextra = pitem->pExtraObjectList->m_item;
                        TESBoundObject* type = pitem->GetContainerObject();
                        pinventory->SetQuickKeyItem(type, pextra, QuickKeysMenu::GetCurrentKey());
                    }
                }
                break;
            }
        }
        break;
    case 1:
    case 2:
    case 4:
        for (BSSimpleList<SpellItem*>* plist = &xSpellList; plist; plist = plist->m_pkNext)
        {
            if (!--iindex)
            {
                quickKeys->AddItemToList(plist->m_item);
                break;
            }
        }
        break;
    }
}
#endif

// Spell and effect tooltips. Names unknown.
// Creates the magic popup menu tile.
// Fills the magic popup menu with the player's active effects matching an effect.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1660 XB1.2.1 0x82323FC8 PC1.2 0x005B1610 PC1.1 0x005A34A0 PC1.0 0x005A3740 XB1.0 ?.
void MagicMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (aiID < 0x3E9 && (aiID < 0xD || aiID > 0xE))
        return;
#else
    if (aiID < 0x3E9 && (UInt32)(aiID - 0xD) > 1)
        return;
#endif
    if (!apTarget)
        return;
    pLastFocus = 0;
    Interface::HideMagicPopupMenu();
    if (!pFocus)
        return;
#ifndef XENON
#ifdef VIBLIVION_SDL
    if (!PAD_UI())   // DoGamepadEvent played it
#endif
    InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float half;
#else
    double half;
#endif
    if (apTarget->GetFloat(Tile::eJustify) == 2.0f)
        half = apTarget->GetFloat(Tile::eWidth) * 0.5f;
    else
        half = 0.0f;
    pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - 0.5f));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float border = (float)(iinset * 2);
    pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
    pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
    float fOffset = (float)iinset;
    pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset - (SInt32)half);
    pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
#else
    double border = iinset * 2;
    pFocus->Set(Tile::eWidth, (float)(apTarget->GetFloat(Tile::eWidth) - border));
    pFocus->Set(Tile::eHeight, (float)(apTarget->GetFloat(Tile::eHeight) - border));
    double fOffset = iinset;
    pFocus->Set(Tile::eX, (float)(apTarget->GetRealX() + fOffset - (float)(SInt32)half));
    pFocus->Set(Tile::eY, (float)(apTarget->GetRealY() + fOffset));
#endif
    pFocus->Set(Tile::eVisible, 2.0f);
    pLastFocus = apTarget;
    if (aiID < 0x3E9)
        return;
    SInt32 iheader_type = (SInt32)apTarget->GetFloat(Tile::eUser7);
    float fMagPopX = this->pMenu->GetFloat(Tile::eUser7);
    InterfaceManager::Instance(false, true);
    Tile* menuTile = this->GetMenuTile();
    float fbottom = (float)(InterfaceManager::GetScreenHeight() - menuTile->GetFloat(Tile::eUser12));
    SInt32 iindex = (SInt32)apTarget->GetFloat(Tile::eUser13);
    if (iheader_type == 8)
    {
        NiTListItem<MagicItemAndIndex*>* node = xScrollList.m_pkHead;
        MagicItemAndIndex* xII;
        bool bFound = false;
        while (node)
        {
            xII = xScrollList.GetNext(node);
            if (xII->iIndex == iindex)
            {
                bFound = true;
                break;
            }
        }
        if (!bFound)
            return;
        float fdepth = this->pMenu->GetRealDepth();
        TESForm* pType = xII->pItem->GetContainerObject();
        TESEnchantableForm* pitem = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pType);
        EnchantmentItem* enchantment = pitem->GetFormEnchanting();
        Interface::ShowMagicPopupMenu(enchantment, fMagPopX, apTarget->GetRealY(), fbottom, 0, fdepth);
    }
    else if (iheader_type == 0x10)
    {
        SInt32 i = iBeginActive;
        MagicMenu::Pg5Item* effect = 0;
        for (BSSimpleList<MagicMenu::Pg5Item*>* node = &xPg5List; node; )
        {
            effect = node->m_item;
            node = node->m_pkNext;
            if (i++ == iindex)
                break;
        }
        if (!effect)
        {
            Warning("Spell item index did was not in saved list.");
            return;
        }
        float fdepth = this->pMenu->GetRealDepth();
        EffectItem* effectItem = effect->GetEffect()->GetEffectItem();
        Interface::ShowMagicPopupMenu(effectItem, fMagPopX, apTarget->GetRealY(), fbottom, fdepth);
    }
    else
    {
        SInt32 i = 0;
        SpellItem* spell = 0;
        for (BSSimpleList<SpellItem*>* node = &xSpellList; node; )
        {
            spell = node->m_item;
            node = node->m_pkNext;
            if (++i == iindex)
                break;
        }
        if (!spell)
        {
            Warning("Spell item index did was not in saved list.");
            return;
        }
        float fdepth = this->pMenu->GetRealDepth();
        Interface::ShowMagicPopupMenu(spell, fMagPopX, apTarget->GetRealY(), fbottom, 0, fdepth);
    }
}

// Compares two magic items by the sort column of the magic menu.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B2430 XB1.2.1 0x823268E0 PC1.2 0x005B2300 PC1.1 0x005A3D70 PC1.0 0x005A4010 XB1.0 ?.
SInt32 MagicMenu::SpellListCompareFn(SpellItem* apItem1, SpellItem* apItem2)
{
    bool bForward = MagicMenu::menuSorter.IsAscending();
    SInt32 imult = bForward ? 1 : -1;
    MagicItemForm* pA = apItem1;
    if (!MagicMenu::menuSorter.GetCol())
    {
        char ucompare1[60];
        char ucompare2[60];
        MagicItemForm* pB = apItem2;
        char cLetter;
        if (bForward)
        {
            cLetter = pA->GetSpellType() == MagicSystem::POWER ? 'A'
                : pA->GetSpellType() == MagicSystem::LESSER_POWER ? 'B'
                : (!pA->GetSpellType() || pA->GetSpellType() == MagicSystem::POISON) ? 'C'
                : (char)('D' + (pA->GetSpellType() != MagicSystem::ENCHANTMENT));
            const char* pNameA = pA->GetFullName();
            sprintf(ucompare1, "%c%.50s", cLetter, pNameA);
            cLetter = pB->GetSpellType() == MagicSystem::POWER ? 'A'
                : pB->GetSpellType() == MagicSystem::LESSER_POWER ? 'B'
                : (!pB->GetSpellType() || pB->GetSpellType() == MagicSystem::POISON) ? 'C'
                : (char)('D' + (pB->GetSpellType() != MagicSystem::ENCHANTMENT));
            const char* pNameB = pB->GetFullName();
            sprintf(ucompare2, "%c%.50s", cLetter, pNameB);
        }
        else
        {
            cLetter = pA->GetSpellType() == MagicSystem::POWER ? 'E'
                : pA->GetSpellType() == MagicSystem::LESSER_POWER ? 'D'
                : (!pA->GetSpellType() || pA->GetSpellType() == MagicSystem::POISON) ? 'C'
                : (char)('A' + (pA->GetSpellType() == MagicSystem::ENCHANTMENT));
            const char* pNameA = pA->GetFullName();
            sprintf(ucompare1, "%c%.50s", cLetter, pNameA);
            cLetter = pB->GetSpellType() == MagicSystem::POWER ? 'E'
                : pB->GetSpellType() == MagicSystem::LESSER_POWER ? 'D'
                : (!pB->GetSpellType() || pB->GetSpellType() == MagicSystem::POISON) ? 'C'
                : (char)('A' + (pB->GetSpellType() == MagicSystem::ENCHANTMENT));
            const char* pNameB = pB->GetFullName();
            sprintf(ucompare2, "%c%.50s", cLetter, pNameB);
        }
        return _mbsicmp((const unsigned char*)ucompare1, (const unsigned char*)ucompare2) * imult;
    }
    SInt32 iret = 0;
    char c1 = pA->GetSpellType() == MagicSystem::POWER ? 'A'
                : pA->GetSpellType() == MagicSystem::LESSER_POWER ? 'B'
                : (!pA->GetSpellType() || pA->GetSpellType() == MagicSystem::POISON) ? 'C'
                : (char)('D' + (pA->GetSpellType() != MagicSystem::ENCHANTMENT));
    char c2 = apItem2->GetSpellType() == MagicSystem::POWER ? 'A'
                : apItem2->GetSpellType() == MagicSystem::LESSER_POWER ? 'B'
                : (!apItem2->GetSpellType() || apItem2->GetSpellType() == MagicSystem::POISON) ? 'C'
                : (char)('D' + (apItem2->GetSpellType() != MagicSystem::ENCHANTMENT));
    if (c1 < c2)
        iret = -imult;
    else if (c1 > c2)
        iret = imult;
    else
    {
        SInt32 i1 = (SInt32)apItem1->GetCost(pPlayer);
        SInt32 i2 = (SInt32)apItem2->GetCost(pPlayer);
        if (i1 < i2)
            iret = -1;
        else if (i1 > i2)
            iret = 1;
    }
    return iret * imult;
}

// The NiTList object that owns the enchanted item rows.
// INIT PC1.2.1 0x009FC4D0 XB1.2.1 ? PC1.2 0x009FC1F0 PC1.1 0x009CCA60 PC1.0 0x009BCCB0 XB1.0 ?.
// DEST PC1.2.1 0x00A24D40 XB1.2.1 ? PC1.2 0x00A24A60 PC1.1 0x009F9A00 PC1.0 0x009E8380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B1435C XB1.2.1 0x82A74DFC PC1.2 0x00B1435C PC1.1 0x00AFC504 PC1.0 0x00AE2F04 XB1.0 ?. Name src: OR PDB
NiTList<MagicItemAndIndex*> xScrollList;

// Same function as TESWeatherList::FlushList.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005B1D70 XB1.2.1 0x823266D0 PC1.2 F0x005B1D20 PC1.1 F0x004E4860 PC1.0 F0x004E4C10 XB1.0 ?.
void MagicMenu::Pg5List::Flush()
{
    BSSimpleList<MagicMenu::Pg5Item*>* node = this;
    while (node)
    {
        delete node->m_item;
        node = node->m_pkNext;
    }
    RemoveAll();
}

// FUNCTION PC1.2.1 0x005B1F70 XB1.2.1 ? PC1.2 0x005B1E40 PC1.1 0x005A4190 PC1.0 0x005A44B0 XB1.0 ?.
MagicMenu::~MagicMenu()
{
    while (xScrollList.GetSize())
    {
        MagicItemAndIndex* item = xScrollList.RemoveHead();
        if (item)
        {
            delete item;
        }
    }
    xSpellList.RemoveAll();
    xPg5List.Flush();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B2B30 XB1.2.1 ? PC1.2 0x005B28F0 PC1.1 0x005A4360 PC1.0 0x005A4680 XB1.0 ?.
void MagicMenu::BuildPg5List()
{
    Pg5List* pList = &xPg5List;
    pList->Flush();
    BSSimpleList<ActiveEffect*>* pNode = pPlayer->GetActiveEffectList();
    while (pNode)
    {
        pList->Apply(pNode->m_item);
        pNode = pNode->m_pkNext;
    }
}

// FUNCTION PC1.2.1 0x005B1510 XB1.2.1 ? PC1.2 0x005B14C0 PC1.1 0x005A3470 PC1.0 0x005A3710 XB1.0 ?.
template class NiTListBase<DFALL<MagicItemAndIndex *>,MagicItemAndIndex *>;

// FUNCTION PC1.2.1 0x005B1520 XB1.2.1 0x823270F0 PC1.2 0x005B14D0 PC1.1 0x005A3480 PC1.0 0x005A3720 XB1.0 ?.
template class NiTListBase<DFALL<MagicItemAndIndex * >, MagicItemAndIndex * >;
// Name & args src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005A40B0 PC1.0 F0x005A4420 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B2A10 XB1.2.1 0x82325940 PC1.2 0x005B27D0 PC1.1 0x005A4520 PC1.0 0x005A4840 XB1.0 ?.
Tile* MagicMenu::InsertItem(const char* apName, SInt32 aiID)
{
    char pname[256];
    BSStringT<char> xtemplate_name("item_template");
    char* templateName = xtemplate_name.m_data;
    Tile* pnew = RenderTemplate(pItemList, templateName, 0);
    if (pnew)
    {
        pnew->Set(Tile::eUser1, apName);
        for (SInt32 i = 0; i < 256; i++)
        {
            pname[i] = apName[i];
            if (pname[i] == ' ')
                pname[i] = '_';
            if (!pname[i])
                break;
        }
        pname[255] = 0;
        pnew->SetName(pname);
    }
    pnew->Set(Tile::eID, (float)aiID);
    xtemplate_name.m_data = templateName;
    return pnew;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B1430 XB1.2.1 0x82325A58 PC1.2 0x005B1380 PC1.1 0x005A3390 PC1.0 0x005A3630 XB1.0 ?.
void MagicMenu::Ints2Strings(Tile* apTile, SInt32 aiMag, SInt32 aiDur, SInt32 aiCost)
{
    char pnums[256];
    if (aiMag >= 0)
    {
        sprintf(pnums, "%i", aiMag);
        apTile->Set(Tile::eUser3, pnums);
    }
    else
        apTile->Set(Tile::eUser3, " ");
    if (aiDur >= 0)
    {
        sprintf(pnums, "%i", aiDur);
        apTile->Set(Tile::eUser4, pnums);
    }
    else
        apTile->Set(Tile::eUser4, " ");
    if (aiCost >= 0)
    {
        sprintf(pnums, "%i", aiCost);
        apTile->Set(Tile::eUser5, pnums);
    }
    else
        apTile->Set(Tile::eUser5, " ");
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B2060 XB1.2.1 0x82325B10 PC1.2 0x005B1F30 PC1.1 0x005A4280 PC1.0 0x005A45A0 XB1.0 ?.
void MagicMenu::SwitchTabs(SInt32 aiID, Tile* apTarget)
{
    pMenu->Set(Tile::eUser0, (float)aiID);
    InterfaceManager::Instance(false, true)->cMagicPageNumber = (char)aiID;
    if (aiID > 1)
        iFilterFor = 1 << (aiID - 2);
    else
        iFilterFor = 7;
    FilterFor(iFilterFor);
    pScrollMarker->Set(Tile::eUser9, -9999999.0f);
    pScrollMarker->Set(Tile::eUser9, 0.0f);
    Tile* ptile = InterfaceManager::Instance(false, true)->GetMouseOverTarget();
    if (ptile)
    {
        DoLeave((SInt32)ptile->GetFloat(Tile::eID), ptile);
    }
    InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
    InterfaceManager::Instance(false, true)->GetDefaultFocus();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B1F00 XB1.2.1 0x82323288 PC1.2 0x005B1DD0 PC1.1 0x005A4120 PC1.0 0x005A4440 XB1.0 ?.
// FUNCTION PC1.2.1 0x005B2140 XB1.2.1 0x82326548 PC1.2 0x005B2010 PC1.1 0x005A3B00 PC1.0 0x005A3DA0 XB1.0 ?.
SInt32 MagicMenu::GetPg5Mag(ActiveEffect* apEffect)
{
    float fMag;
    if (apEffect && !apEffect->GetEffectItem()->GetEffectSetting()->IsFlagSet(EffectSetting::NO_MAGNITUDE))
        fMag = (float)fabs(apEffect->GetMagnitude());
    else
        fMag = -1.0f;
    return (SInt32)fMag;
}

// FUNCTION PC1.2.1 F0x005B1F00 XB1.2.1 ? PC1.2 F0x005B1DD0 PC1.1 F0x005A4120 PC1.0 F0x005A4440 XB1.0 ?.
// FUNCTION PC1.2.1 0x005B2190 XB1.2.1 ? PC1.2 0x005B2060 PC1.1 0x005A3B30 PC1.0 0x005A3DD0 XB1.0 ?.
MagicMenu::Pg5Item::Pg5Item(ActiveEffect* apEffect)
{
    pEffect = apEffect;
    iTotMag = GetPg5Mag(apEffect);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005B21F0 XB1.2.1 0x823265A0 PC1.2 0x005B20C0 PC1.1 0x005A3B80 PC1.0 0x005A3E20 XB1.0 ?.
bool MagicMenu::Pg5Item::IsMatch(ActiveEffect* apEffect) const
{
    EffectSetting* psetting1 = GetEffectSetting();
    EffectItem* pOther = apEffect->GetEffectItem();
    EffectSetting* psetting2 = pOther->GetEffectSetting();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 change: scripted effects match by effect name.
    UInt32 uiCode = psetting1->GetEffectID();
    if (uiCode == 0x46464553 && psetting2->GetEffectID() == uiCode)
    {
        UInt8 bSame = !stricmp(pEffect->GetEffectItem()->GetEffectName().String(), pOther->GetEffectName().String());
        return bSame;
    }
#endif
    return psetting1 == psetting2 && (!(psetting1->IsFlagSet(EffectSetting::USE_ASSOCIATED_SKILL) || psetting1->IsFlagSet(EffectSetting::USE_ASSOCIATED_ATTR)) || GetEffectItem()->GetActorValueIndex() == pOther->GetActorValueIndex());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005B22E0 XB1.2.1 0x82326758 PC1.2 0x005B21B0 PC1.1 0x005A3BC0 PC1.0 0x005A3E60 XB1.0 ?.
void MagicMenu::Pg5List::Apply(ActiveEffect* apEffect)
{
    if (!apEffect)
        return;
    BSSimpleList<MagicMenu::Pg5Item*>* pCurrentNode = this;
    while (pCurrentNode->m_pkNext)
    {
        if (pCurrentNode->m_item->IsMatch(apEffect))
        {
            pCurrentNode->m_item->AddMagnitude(MagicMenu::GetPg5Mag(apEffect));
            return;
        }
        pCurrentNode = pCurrentNode->m_pkNext;
    }
    if (pCurrentNode->m_item)
    {
        if (pCurrentNode->m_item->IsMatch(apEffect))
        {
            pCurrentNode->m_item->AddMagnitude(MagicMenu::GetPg5Mag(apEffect));
            return;
        }
        pCurrentNode->m_pkNext = new BSSimpleList<MagicMenu::Pg5Item*>(new MagicMenu::Pg5Item(apEffect));
    }
    else
        pCurrentNode->m_item = new MagicMenu::Pg5Item(apEffect);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B3760 XB1.2.1 0x823233A0 PC1.2 0x005B3520 PC1.1 0x005A5210 PC1.0 0x005A5530 XB1.0 ?.
Tile* MagicMenu::Create()
{
    Tile* pOld = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    if (pOld)
        delete pOld;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pManager->GetMenusRoot()->ReadFile("Data\\Menus\\Main\\magic_menu.xml");
    Menu* pBase = pTile->GetMenu();
    Menu::RemoveFromXMLArchive("Data\\Menus\\Main\\magic_menu.xml", pBase);
    if (!pBase)
        return 0;
    if (pBase->GetClass() == 0x3FE)
    {
        pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
        MagicMenu* pMenu = dynamic_cast<MagicMenu*>(pBase);
        if (!pMenu->IsWellFormedMenu())
        {
            Warning("Magic Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (pTile->GetFloat(Tile::eStackingType) == 6006.0f || pTile->GetFloat(Tile::eStackingType) == 102.0f)
            pTile->Set(Tile::eDepth, fDepth);
        pMenu->pScrollBar->Set(Tile::eUser5, 0.0f);
        pTile->Set(Tile::eUser1, -2.0f);
        pTile->Set(Tile::eUser2, -2.0f);
        pTile->Set(Tile::eUser3, -2.0f);
        pTile->Set(Tile::eUser4, -2.0f);
        pTile->Set(Tile::eUser5, 0.0f);
        pTile->Set(Tile::eUser6, " ");
        UpdateList();
        char cPage = InterfaceManager::Instance(false, true)->GetMagicPageNumber();
        if (cPage != -1)
            pMenu->SwitchTabs(cPage, 0);
        pMenu->pScrollBar->Set(Tile::eUser5, -99999.0f);
        pMenu->pScrollBar->Set(Tile::eUser5, 0.0f);
        pBase->PrepForVisibility(1);
        return pTile;
    }
    if (pBase->GetMenuTile())
        delete pBase;
    return 0;
}

// Range bits of a magic item for the tab filter. Inlined by the game.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 MagicMenuRangeFlags(EffectItemList* apList)
{
    UInt32 uiFlags = 0;
    if (apList->HasTargetEffect())
        uiFlags |= MagicMenu::eTypeTarget;
    if (apList->HasTouchEffect())
        uiFlags |= MagicMenu::eTypeTouch;
    if (!apList->HasTargetEffect() && !apList->HasTouchEffect())
        uiFlags |= MagicMenu::eTypeSelf;
    return uiFlags;
}

// GLOBAL PC1.2.1 0x00B38D30 XB1.2.1 ? PC1.2 0x00B38D30 PC1.1 0x00AF8040 PC1.0 0x00ADF0E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMissingName;
// GLOBAL PC1.2.1 0x00B39518 XB1.2.1 ? PC1.2 0x00B39518 PC1.1 0x00AF85EC PC1.0 0x00ADF688 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sSpellEffectiveness;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B2B70 XB1.2.1 0x82324838 PC1.2 0x005B2930 PC1.1 0x005A4630 PC1.0 0x005A4950 XB1.0 ?.
void MagicMenu::UpdateList()
{
    Tile* pnew = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    if (!pnew)
        return;
    MagicMenu* pme = (MagicMenu*)pnew->GetMenu();
    while (xScrollList.GetSize())
    {
        MagicItemAndIndex* pItem = xScrollList.RemoveHead();
        if (pItem)
        {
            delete pItem;
        }
    }
    if (!pPlayer)
        return;
    Tile* plisting = pme->pItemList;
    BSSimpleList<SpellItem*>* pspells = pPlayer->GetActorBase(false)->GetSpellList();
    pme->pEquipped = 0;
    pspells->Sort((int (*)(SpellItem*, SpellItem*))MagicMenu::SpellListCompareFn);
    SInt32 icount = pPlayer->GetInventoryCount(false);
    SInt32 a = 0;
    while (a < icount)
    {
        ItemChange* pitem = pPlayer->GetInventoryItem(a, false);
        if (pitem)
        {
            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>((TESBoundObject*)pitem->GetContainerObject());
            if (!pbook || !pbook->GetScroll() || !pbook->GetFormEnchanting())
                delete pitem;
            else
            {
                NiTListItem<MagicItemAndIndex*>* pPos = xScrollList.m_pkHead;
                NiTListItem<MagicItemAndIndex*>* pInsert = 0;
                while (pPos)
                {
                    NiTListItem<MagicItemAndIndex*>* pCurrent = pPos;
                    if (MagicMenu::menuSorter.Compare(pitem, xScrollList.GetNext(pPos)->pItem) <= 0)
                    {
                        pInsert = pCurrent;
                        break;
                    }
                }
                if (pInsert)
                    xScrollList.InsertBefore(pInsert, new MagicItemAndIndex(pitem, a));
                else
                    xScrollList.AddTail(new MagicItemAndIndex(pitem, a));
            }
        }
        a++;
    }
    if (pme->pLastFocus)
        pme->DoLeave((SInt32)pme->pLastFocus->GetFloat(Tile::eID), pme->pLastFocus);
    for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkHead; pNode;)
    {
        Tile* ptile = plisting->xChildren.GetNext(pNode);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (ptile->GetFloat(Tile::eID) >= 1001.0f)
#else
        if (ptile->GetFloat(Tile::eID) >= 1001.0)
#endif
            ptile->Set(Tile::eListIndex, -99.0f);
    }
    pme->pMenu->Set(Tile::eUser1, -2.0f);
    pme->pMenu->Set(Tile::eUser2, -2.0f);
    pme->pMenu->Set(Tile::eUser3, -2.0f);
    pme->pMenu->Set(Tile::eUser4, -2.0f);
    SInt32 iposy = 0;
    UInt32 iheader_type = 1;
    UInt32 itab_type = 0;
    SInt32 iSpellRows = 0;
    pme->xSpellList.RemoveAll();
    pme->BuildPg5List();
    NiTListItem<MagicItemAndIndex*>* pScroll = xScrollList.m_pkHead;
    BSSimpleList<MagicMenu::Pg5Item*>* pEffectIter = &pme->xPg5List;
    BSSimpleList<SpellItem*>* pspell_list = pspells;
    char picon[0x104];
    char uniname[0x40];
    for (;;)
    {
        if (!(pspell_list && pspell_list->ItemsInList()) && !pScroll && !(pEffectIter && pEffectIter->ItemsInList()))
            break;
        BSStringT<char> xname;
        xname.Set("", 0);
        SInt32 icost = 0;
        bool bis_equiped = false;
        SInt32 iindex = -1;
        if (pspell_list && pspell_list->ItemsInList())
        {
            SpellItem* pSpell = pspell_list->GetItem();
            pspell_list = pspell_list->m_pkNext;
            if (!pSpell || !pSpell->GetCostliestEffect((MagicSystem::Range)3, false))
                continue;
            if (pSpell->GetSpellType() == MagicSystem::DISEASE || pSpell->GetSpellType() == MagicSystem::ABILITY)
                continue;
            pme->xSpellList.Append(pSpell);
            iSpellRows++;
            itab_type = pSpell->HasTargetEffect() != 0;
            itab_type += !pSpell->HasTargetEffect() && pSpell->HasTouchEffect() ? 2 : 0;
            itab_type += !pSpell->HasTargetEffect() && !pSpell->HasTouchEffect() ? 4 : 0;
            iheader_type = pSpell->GetSpellType() == MagicSystem::POWER;
            iheader_type += pSpell->GetSpellType() == MagicSystem::LESSER_POWER ? 2 : 0;
            iheader_type += !pSpell->GetSpellType() ? 4 : 0;
            iheader_type += pSpell->GetSpellType() == MagicSystem::POISON ? 4 : 0;
            const char* pPath = pSpell->GetCostliestEffect((MagicSystem::Range)3, false)->GetEffectSetting()->GetTextureName();
            sprintf(picon, "%s\\%s", "Icons", pPath);
            const char* pSpellName = pSpell->GetFullName();
            xname.Set(pSpellName, 0);
            icost = (SInt32)static_cast<EffectItemList*>(pSpell)->GetCost(pPlayer);
            bis_equiped = (MagicItem*)pSpell == pPlayer->GetSelectedSpell();
        }
        else if (pScroll)
        {
            MagicItemAndIndex* xII = pScroll->m_element;
            ItemChange* pitem = xII->pItem;
            pScroll = pScroll->m_pkNext;
            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>((TESBoundObject*)pitem->GetContainerObject());
            EnchantmentItem* pench = pbook->GetFormEnchanting();
            if (pench)
            {
                itab_type = pench->HasTargetEffect() != 0;
                itab_type += !pench->HasTargetEffect() && pench->HasTouchEffect() ? 2 : 0;
                itab_type += !pench->HasTargetEffect() && !pench->HasTouchEffect() ? 4 : 0;
                iheader_type = 8;
                sprintf(picon, "%s\\%s", "Icons", pitem->GetIconOne(pPlayer));
                xname.Set(pitem->GetFullName(), 0);
                iindex = xII->iIndex;
                icost = (SInt32)static_cast<EffectItemList*>(pench)->GetCost(0);
                bis_equiped = pbook == pPlayer->GetSelectedScroll();
            }
        }
        else if (pEffectIter && pEffectIter->GetItem())
        {
            ActiveEffect* pActive = pEffectIter->GetItem()->GetEffect();
            if (pActive)
            {
                iSpellRows++;
                if (pEffectIter == &pme->xPg5List)
                    pme->iBeginActive = iSpellRows;
                EffectItem* peffect = pActive->GetEffectItem();
                const char* pPath = peffect->GetEffectSetting()->TextureName.m_data;
                itab_type = 8;
                iheader_type = 0x10;
                sprintf(picon, "%s\\%s", "Icons", pPath ? pPath : "");
                peffect->GetEffectName(uniname);
                xname.Set(uniname, 0);
                icost = pEffectIter->GetItem()->GetMagnitude();
                bis_equiped = false;
            }
            pEffectIter = pEffectIter->m_pkNext;
            if (!pActive)
                continue;
        }
        Tile* pelem = 0;
        for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkTail; pNode;)
        {
            Tile* ptile = plisting->xChildren.GetPrev(pNode);
            const char* pRowName;
            if (ptile->GetFloat(Tile::eListIndex) == -99.0f && ptile->GetString(Tile::eUser1) && xname.m_data
                && (pRowName = ptile->GetString(Tile::eUser1)) != 0 && !_stricmp(xname.m_data, pRowName))
            {
                pelem = ptile;
                break;
            }
        }
        if (pelem)
        {
            pme->Ints2Strings(pelem, -1, -1, icost);
            if (iindex != -1)
                pelem->Set(Tile::eUser13, (float)iindex);
            else
                pelem->Set(Tile::eUser13, (float)iSpellRows);
            pelem->Set(Tile::eUser6, picon);
            pelem->Set(Tile::eUser7, (float)(SInt32)iheader_type);
            pelem->Set(Tile::eUser9, (float)(SInt32)itab_type);
            pelem->Set(Tile::eUser10, (float)(bis_equiped + 1));
            pelem->Set(Tile::eUser11, (float)(iSpellRows - 1));
            pelem->Set(Tile::eListIndex, (float)iposy);
            if (bis_equiped)
            {
                SInt32 imax = 0x80000000;
                InterfaceManager::Instance(false, true)->ScanForMaxFocus(imax, pnew);
                pelem->Set(Tile::eXDefault, (float)(imax + 1));
                pme->pEquipped = pelem;
            }
            NiTList<Tile*>* pSiblings = &pelem->GetParent()->xChildren;
            pSiblings->Remove(pelem);
            pSiblings->AddHead(pelem);
        }
        else
        {
            if (!xname.m_data)
                xname.Set(sMissingName, 0);
            pelem = pme->InsertItem(xname.m_data, iposy + 0x3E9);
            pme->Ints2Strings(pelem, -1, -1, icost);
            if (iindex != -1)
                pelem->Set(Tile::eUser13, (float)iindex);
            else
                pelem->Set(Tile::eUser13, (float)iSpellRows);
            pelem->Set(Tile::eUser6, picon);
            pelem->Set(Tile::eUser7, (float)(SInt32)iheader_type);
            pelem->Set(Tile::eUser9, (float)(SInt32)itab_type);
            pelem->Set(Tile::eUser10, (float)(bis_equiped + 1));
            pelem->Set(Tile::eUser11, (float)(iSpellRows - 1));
            pelem->Set(Tile::eListIndex, (float)iposy);
            if (bis_equiped)
                pme->pEquipped = pelem;
        }
        iposy++;
    }
    pme->pItemList->Set(Tile::eUser0, (float)(iposy - 1));
    for (NiTListItem<Tile*>* pNode = plisting->xChildren.m_pkHead; pNode;)
    {
        Tile* ptile = plisting->xChildren.GetNext(pNode);
        if (ptile->GetFloat(Tile::eListIndex) == -99.0f && ptile)
            delete ptile;
    }
    pme->FilterFor(pme->iFilterFor);
    BSStringT<char> tempString;
    tempString.SPrintF("%s: %0.0f%%", sSpellEffectiveness.uValue.str,
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pPlayer->GetMagicEffectivenessModifier(false, 0.0f) * 100.0f);
#else
        pPlayer->GetMagicEffectivenessModifier(false, 0.0f) * 100.0);
#endif
    pnew->Set(Tile::eUser6, tempString.m_data);
    InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
}

template void BSSimpleList<void*>::Sort(int (*compare)(void*, void*));

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B27A0 XB1.2.1 ? PC1.2 0x005133D0 PC1.1 0x004E4A10 PC1.0 0x004E4C90 XB1.0 ?.
template <class T>
void BSSimpleList<T>::Sort(int (*apCompareFn)(T, T))
{
    SInt32 count = 0;
    for (BSSimpleList<T>* node = this; node; node = node->m_pkNext)
    {
        if (node->m_item)
            count++;
    }
    T* items = (T*)_alloca((count + 1) * sizeof(T));
    if (!items)
    {
        BubbleSort(apCompareFn);
        return;
    }
    BSSimpleList<T>* node = this;
    for (SInt32 i = 0; i < count; i++, node = node->m_pkNext)
        items[i] = node->m_item;
    ShellSort(items, apCompareFn, count);
    RemoveAll();
    BSSimpleList<T>* pkPrev = 0;
    BSSimpleList<T>* pkCur = this;
    for (SInt32 i = 0; i < count; i++)
    {
        if (i > 0)
            pkCur = new BSSimpleList<T>(items[i]);
        else
        {
            pkCur->m_item = items[i];
            pkCur->m_pkNext = 0;
        }
        if (pkPrev)
            pkPrev->m_pkNext = pkCur;
        pkPrev = pkCur;
    }
}
template void BSSimpleList<void*>::Sort(int (*compare)(void*, void*));
template void BSSimpleList<TESObjectREFR*>::Sort(int (*compare)(TESObjectREFR*, TESObjectREFR*));
// FUNCTION PC1.2.1 - XB1.2.1 0x8231BB78 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<class InventoryItemAndIndex*>::Sort(int (*compare)(class InventoryItemAndIndex*, class InventoryItemAndIndex*));
#ifdef XENON
// Xbox keeps one copy per element type.
template void BSSimpleList<struct CombatTarget*>::Sort(int (*compare)(struct CombatTarget*, struct CombatTarget*));
// FUNCTION PC1.2.1 - XB1.2.1 0x8231BCC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<class InventoryItemAndIndex*>::BubbleSort(int (*compare)(class InventoryItemAndIndex*, class InventoryItemAndIndex*));
// FUNCTION PC1.2.1 - XB1.2.1 0x82326E90 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<SpellItem*>::Sort(int (*compare)(SpellItem*, SpellItem*));
// FUNCTION PC1.2.1 - XB1.2.1 0x82327148 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<SpellItem*>::BubbleSort(int (*compare)(SpellItem*, SpellItem*));
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B1E70 XB1.2.1 ? PC1.2 0x006778E0 PC1.1 0x004E4900 PC1.0 0x005A43A0 XB1.0 ?.
template <class T>
void BSSimpleList<T>::BubbleSort(int (*apCompareFn)(T, T))
{
    BSSimpleList<T>* node = this;
    BSSimpleList<T>* prev = 0;
    if (!node)
        return;
    UInt32 count = ItemsInList();
    bool bSwapped = true;
    if (!count)
        return;
    do
    {
        if (!bSwapped)
            break;
        bSwapped = false;
        for (; node; node = node->m_pkNext)
        {
            if (prev)
            {
                T b = node->m_item;
                T a = prev->m_item;
                if (apCompareFn(a, b) > 0)
                {
                    if (a)
                        node->m_item = a;
                    if (b)
                        prev->m_item = b;
                    bSwapped = true;
                }
            }
            prev = node;
        }
    } while (--count);
}
template void BSSimpleList<void*>::BubbleSort(int (*compare)(void*, void*));

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x005AA0E0 XB1.2.1 ? PC1.2 F0x005A9FA0 PC1.1 F0x0059C1C0 PC1.0 0x005A3550 XB1.0 ?.
void MagicMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    reinterpret_cast<InventoryMenu*>(this)->InventoryMenu::DoWheelMove(aiID, apTarget);
}

