// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/SigilStoneMenu.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks_Menu.h"
#endif
#include "BSShared/BSUtilities.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSigilStone.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x005D3EB0 XB1.2.1 0x82355E98 PC1.2 0x005D3C80 PC1.1 0x005C47B0 PC1.0 0x005C4A00 XB1.0 ?.
SigilStoneMenu::SigilStoneMenu()
{
    pSigilStoneName = 0;
    pSigilStoneIcon = 0;
    pKnownEffectList = 0;
    pAddedEffectList = 0;
    pFocus = 0;
    pKnownEffectScroll = 0;
    pKnownEffectMarker = 0;
    pAddedEffectScroll = 0;
    pAddedEffectMarker = 0;
    pCreateButton = 0;
    pExitButton = 0;
    pItemRect = 0;
    pSigilStoneRect = 0;
    pItemEnchant = 0;
    bFirstNameEdit = 1;
    pPlayerEffectList = 0;
    this->pSigilStone = 0;
    pLastFocus = 0;
    pSoulIcon = 0;
    pItemIcon = 0;
    pNameTextField = new EditableTextField();
    iCharge = 0;
}

// FUNCTION PC1.2.1 0x005D4140 XB1.2.1 0x82356048 PC1.2 0x005D3F10 PC1.1 0x005C4F90 PC1.0 0x005C51E0 XB1.0 ?.
SigilStoneMenu::~SigilStoneMenu()
{
    delete pItemEnchant;
    BSSimpleList<void*>* list = (BSSimpleList<void*>*)this->pPlayerEffectList;
    if (list)
    {
        list->RemoveAll();
        delete (BSSimpleList<void*>*)this->pPlayerEffectList;
    }
    delete pNameTextField;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D3FB0 XB1.2.1 0x823565E8 PC1.2 0x005D3D80 PC1.1 0x005C4940 PC1.0 0x005C4B90 XB1.0 ?.
void SigilStoneMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 2:
        pSigilStoneName = apTile;
        break;
    case 3:
        pSigilStoneIcon = apTile;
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
    case 20:
        pItemRect = apTile;
        break;
    case 22:
        pSigilStoneRect = apTile;
        break;
    case 25:
        pItemIcon = apTile;
        break;
    case 26:
        pSoulIcon = apTile;
        break;
    }
}

#ifdef XENON
extern SettingT<GameSettingCollection> sEntryInstructions1;
extern SettingT<GameSettingCollection> sEntryInstructions2;
extern SettingT<GameSettingCollection> sEnchantedItem;
#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5470 XB1.2.1 0x823566E8 PC1.2 0x005D5240 PC1.1 0x005C5DA0 PC1.0 0x005C5FF0 XB1.0 ?.
void SigilStoneMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->SetEditing(0);
        UpdateName();
    }
    else if (aiID == 2 || aiID == 0x18)
    {
#ifdef XENON
        // The Xbox takes the name from the on-screen keyboard; DoIdle collects the result.
        BSStringT<char> text;
        text.SPrintF("%s %s %s", sEntryInstructions1.uValue.str, sEnchantedItem.uValue.str, sEntryInstructions2.uValue.str);
        kKeyboard.Activate(31, bFirstNameEdit ? 0 : pSigilStoneName->GetString(Tile::eString), text.m_data);
        return;
#else
        ReadyTextField();
        UpdateName();
#endif
    }
    switch (aiID)
    {
    case 0x14:
        RepairMenu::Create(SIGILSTONE_SELECT, 0, 0, 0);
        break;
    case 0xF:
        Close();
        break;
    case 0xE:
        CreateEnchantedItem();
        break;
    }
    DoLeave(aiID, apTarget);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D4260 XB1.2.1 0x82356850 PC1.2 0x005D4030 PC1.1 0x005C4A50 PC1.0 0x005C4CA0 XB1.0 ?.
void SigilStoneMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 0x18 || aiID == 0x14)
    {
        if (apTarget && pFocus)
        {
            SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
            this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - this->pFocus->GetFloat(Tile::eUser15)));
            float border = (float)(iinset * 2);
            this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
            this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
            float fOffset = (float)iinset;
            this->pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset);
            this->pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
            this->pFocus->Set(Tile::eVisible, 2.0f);
            this->pFocus->Set(Tile::eClips, 2.0f);
        }
        else if (this->pFocus)
            this->pFocus->Set(Tile::eVisible, 1.0f);
    }
#ifndef XENON
    if (aiID == 0x18 || aiID == 0x14 || aiID == 0xF || aiID == 0xE)
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D5520 XB1.2.1 0x82356B18 PC1.2 0x005D52F0 PC1.1 0x005C59B0 PC1.0 0x005C5C00 XB1.0 ?.
void SigilStoneMenu::DoIdle()
{
    if (pItemEnchant)
    {
        pItemIcon->Set(Tile::eVisible, 2.0f);
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", pItemEnchant->GetIconOne(pPlayer));
        pItemRect->Set(Tile::eUser0, pItemEnchant->GetFullName());
        this->pItemRect->Set(Tile::eUser1, picon);
        this->pItemIcon->Set(Tile::eFilename, picon);
        this->pItemRect->UpdateChildren(false);
        UpdateItemsList();
        UpdateCharge();
    }
#ifdef XENON
    if (!kKeyboard.IsActive())
    {
        const char* pText = kKeyboard.GetResultText();
        if (pText)
        {
            if (!kKeyboard.WasCancelled())
            {
                pNameTextField->SetText(pText);
                UpdateName();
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
    }
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D4400 XB1.2.1 0x82356C80 PC1.2 0x005D41D0 PC1.1 0x005C4BC0 PC1.0 0x005C4E10 XB1.0 ?.
void SigilStoneMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    pFocus->Set(Tile::eVisible, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D4420 XB1.2.1 0x82356CC0 PC1.2 0x005D41F0 PC1.1 0x005C4BE0 PC1.0 0x005C4E30 XB1.0 ?.
void SigilStoneMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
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
// FUNCTION PC1.2.1 0x005D45C0 XB1.2.1 0x82356F08 PC1.2 0x005D4390 PC1.1 0x005C4D90 PC1.0 0x005C4FE0 XB1.0 ?.
void SigilStoneMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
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
        if (scrollBar)
        {
            scrollBar->Set(Tile::eUser9, (float)-scroll);
            scrollBar->Set(Tile::eUser9, 0.0f);
        }
        if (iold_y != ptargetscroll->GetFloat(Tile::eUser7))
        {
            Tile* ptargetmarker = (Tile*)apTarget;
            DoLeave(aiID, ptargetmarker);
            InterfaceManager::Instance(false, true)->ClearOverTileTarget(false);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D46C0 XB1.2.1 0x82357860 PC1.2 0x005D4490 PC1.1 0x005C5030 PC1.0 0x005C5280 XB1.0 ?.
bool SigilStoneMenu::DoKey(SInt32 aikey)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->HandleKey(aikey);
        UpdateName();
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D4880 XB1.2.1 0x82355FE8 PC1.2 0x005D4650 PC1.1 0x005C5140 PC1.0 0x005C5390 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D40C0 XB1.2.1 ? PC1.2 0x005D3E90 PC1.1 0x005C4E80 PC1.0 0x005C50D0 XB1.0 ?.
void SigilStoneMenu::ReadyTextField()
{
    if (bFirstNameEdit)
    {
        pSigilStoneName->Set(Tile::eString, "");
        this->bFirstNameEdit = 0;
    }
    pNameTextField->SetFont((SInt32)this->pSigilStoneName->GetFloat(Tile::eFont));
    pNameTextField->SetMaxSize((SInt32)this->pSigilStoneName->GetFloat(Tile::eWrapWidth));
    pNameTextField->SetEditing(1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82357CB0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void SigilStoneMenu::UpdateName()
{
    pSigilStoneName->Set(Tile::eString, pNameTextField->GetDisplayText());
}

// Menu mode the game returns to.
// GLOBAL PC1.2.1 0x00B3B720 XB1.2.1 ? PC1.2 0x00B3B720 PC1.1 0x00AFCEA4 PC1.0 0x00AE38A4 XB1.0 ?. Name src: OR PDB
char mmode;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D41E0 XB1.2.1 0x82356520 PC1.2 0x005D3FB0 PC1.1 0x005C4870 PC1.0 0x005C4AC0 XB1.0 ?.
void SigilStoneMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eSigilStoneMenu);
    if (pTile)
    {
        pPlayer->UpdatePlayer3d();
        SigilStoneMenu* pMenu = dynamic_cast<SigilStoneMenu*>(pTile->GetMenu());
        if (pMenu)
        {
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
        if (mmode == 3 || mmode == 2)
            Interface::ShowMenus();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D4700 XB1.2.1 ? PC1.2 0x005D44D0 PC1.1 0x005C4EF0 PC1.0 0x005C5140 XB1.0 ?.
bool SigilStoneMenu::StoneHasTouchEnchantment()
{
    bool bTouch = false;
    for (SInt32 i = 0; pSigilStone->EffectItemList::GetEffectItem(i); i++)
    {
        if (this->pSigilStone->EffectItemList::GetEffectItem(i)->data.iRange == 1)
            bTouch = true;
    }
    return bTouch;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D4760 XB1.2.1 ? PC1.2 0x005D4530 PC1.1 0x005C4F40 PC1.0 0x005C5190 XB1.0 ?.
bool SigilStoneMenu::StoneHasSelfEnchantment()
{
    bool bSelf = false;
    for (SInt32 i = 0; pSigilStone->EffectItemList::GetEffectItem(i); i++)
    {
        if (this->pSigilStone->EffectItemList::GetEffectItem(i)->data.iRange == 0)
            bSelf = true;
    }
    return bSelf;
}

// Refreshes the cost and uses shown for the sigil stone.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D47B0 XB1.2.1 0x82357D08 PC1.2 0x005D4580 PC1.1 0x005C5070 PC1.0 0x005C52C0 XB1.0 ?.
void SigilStoneMenu::UpdateCharge()
{
    if (pItemEnchant->GetContainerObject()->GetFormType() == WEAP_ID)
    {
        iCharge = 0;
        if (this->pSigilStone)
        {
            BSSimpleList<EffectItem*>* plist = pSigilStone;
            while (plist && plist->m_item)
            {
                EffectItem* peffectItem = plist->m_item;
                if (peffectItem->data.iRange == 1 || peffectItem->data.iRange == 2)
                    this->iCharge = (SInt32)(peffectItem->GetCost(0) + this->iCharge);
                plist = plist->m_pkNext;
            }
        }
        pMenu->Set(Tile::eUser0, (float)this->iCharge);
        this->pMenu->Set(Tile::eUser1, (float)pSigilStone->GetFormUses());
        this->iCharge = pSigilStone->GetFormUses() * this->iCharge;
    }
    else
    {
        pMenu->Set(Tile::eUser0, 0.0f);
        pMenu->Set(Tile::eUser1, 0.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D3F70 XB1.2.1 ? PC1.2 0x005D3D40 PC1.1 0x005C48F0 PC1.0 0x005C4B40 XB1.0 ?.
bool SigilStoneMenu::IsWellFormedMenu()
{
    if (!pSigilStoneName || !pSigilStoneIcon || !pKnownEffectList || !pFocus || !pKnownEffectScroll || !pKnownEffectMarker || !pCreateButton || !pExitButton || !pItemRect)
        return false;
    return true;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D5200 XB1.2.1 0x823560E0 PC1.2 0x005D4FD0 PC1.1 0x005C5730 PC1.0 0x005C5980 XB1.0 ?.
Tile* SigilStoneMenu::Create(TESSigilStone* pSigil)
{
    char picon[MAX_PATH];
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eSigilStoneMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\dialog\\SigilStone.xml");
    Menu* pmenu = ptile->GetMenu();
    mmode = InterfaceManager::Instance(false, true)->GetMenuMode();
    if (pmenu)
    {
        if (pmenu->GetClass() == 0x418)
        {
            pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
            SigilStoneMenu* pme = dynamic_cast<SigilStoneMenu*>(pmenu);
            pme->pSigilStone = pSigil;
            if (!pme->IsWellFormedMenu())
                Warning("SigilStone Menu Creation Failed... Are your menu and art resources up to date?");
            else
            {
                if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
                    ptile->Set(Tile::eDepth, ftop_depth);
                RepairMenu::iLastLine = 0;
                EffectSetting* pfilter = EffectSetting::CreateFilter();
                pfilter->SetFlag(EffectSetting::CREATE_ENCHANTING, true); pfilter->SetFlag(EffectSetting::PLAYER_KNOWS, true);
                if (pme->pPlayerEffectList)
                {
                    ((BSSimpleList<void*>*)pme->pPlayerEffectList)->RemoveAll();
                    delete (BSSimpleList<void*>*)pme->pPlayerEffectList;
                }
                BSSimpleList<EffectSetting*>* pEffects = EffectSettingCollection::GetEffectSettings(0, false, 0, true);
                pme->pPlayerEffectList = pEffects;
                pPlayer->AdjustEffectSettingList(pEffects);
                pme->pSigilStoneRect->Set(Tile::eUser0, pSigil->GetFullName());
                EffectItem* peffectitem = pme->pSigilStone->GetCostliestEffect((MagicSystem::Range)3, false);
                if (peffectitem)
                {
                    sprintf(picon, "%s\\%s\\%s", "Menus", "Icons", pme->pSigilStone->TESIcon::GetTextureName());
                    pme->pSoulIcon->Set(Tile::eFilename, picon);
                    pme->pSoulIcon->Set(Tile::eVisible, 2.0f);
                }
                else
                    pme->pSoulIcon->Set(Tile::eVisible, 1.0f);
                delete pfilter;
                pme->UpdateKnownEffects();
                pmenu->PrepForVisibility(0);
                return ptile;
            }
        }
        else if (pmenu->GetMenuTile())
            delete pmenu;
    }
    return 0;
}

// GLOBAL PC1.2.1 0x00B389B0 XB1.2.1 ? PC1.2 0x00B389B0 PC1.1 0x00AF7ABC PC1.0 0x00ADF050 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoItem;
// GLOBAL PC1.2.1 0x00B389D0 XB1.2.1 ? PC1.2 0x00B389D0 PC1.1 0x00AF85C4 PC1.0 0x00ADF668 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoName;

extern SettingT<GameSettingCollection> sOk;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D48A0 XB1.2.1 ? PC1.2 0x005D4670 PC1.1 F0x00595420 PC1.0 F0x00595620 XB1.0 ?.
void SigilStoneMenu::ErrorMessage(BSStringT<char> sMessage)
{
    Interface::CreateMessageMenu(sMessage.m_data, 0, 1, sOk.uValue.str, (const char*)0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D4900 XB1.2.1 0x823570D8 PC1.2 0x005D46D0 PC1.1 0x005C5160 PC1.0 0x005C53B0 XB1.0 ?.
void SigilStoneMenu::UpdateKnownEffects()
{
    Tile* pparent = pKnownEffectList;
    BSStringT<char> xtemplate_name("known_effect_template");
    EffectItemList* plist = pSigilStone;
    SInt32 i = 0;
    for (; plist; plist = (EffectItemList*)plist->m_pkNext)
    {
        EffectItem* peffect = plist->m_item;
        Tile* pnew = RenderTemplate(pparent, xtemplate_name.m_data, 0);
        if (!pnew || !peffect)
            continue;
        float fIndex = (float)i;
        pnew->Set(Tile::eListIndex, fIndex);
        pnew->Set(Tile::eUser0, fIndex);
        pnew->Set(Tile::eID, (float)(i + 1000));
        pnew->Set(Tile::eUser2, peffect->GetEffectString(MagicSystem::ENCHANTMENT, 1.0f, peffect->data.iRange == 0, false, peffect->data.iRange == 1).String());
        pnew->SetName(peffect->GetEffectName());
        pnew->Set(Tile::eUser3, pKnownEffectScroll->GetFloat(Tile::eUser7));
        const char* pIcon = peffect->GetEffectSetting()->TextureName.m_data;
        if (!pIcon)
            pIcon = "";
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", pIcon);
        pnew->Set(Tile::eUser1, picon);
        pnew->Set(Tile::eUser4, (float)peffect->GetEffectID());
        pnew->Set(Tile::eUser6, 10.0f);
        pnew->Set(Tile::eTarget, 2.0f);
        i++;
        pnew->Set(Tile::eUser8, this->pKnownEffectScroll->GetFloat(Tile::eUser7));
    }
}

// Makes the item enchanted with the sigil stone's effects.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D4EE0 XB1.2.1 0x823578C0 PC1.2 0x005D4CB0 PC1.1 0x005C5AA0 PC1.0 0x005C5CF0 XB1.0 ?.
void SigilStoneMenu::CreateEnchantedItem()
{
    if (!pItemEnchant)
    {
        ErrorMessage(BSStringT<char>(sNoItem.uValue.str));
        return;
    }
    if (!pNameTextField->GetEnteredText() || !*pNameTextField->GetEnteredText())
    {
        ErrorMessage(BSStringT<char>(sNoName.uValue.str));
        return;
    }
    TESForm* pNewForm = TESDataHandler::CreateFormOfType(pItemEnchant->GetContainerObject()->GetFormType());
#ifdef VIBLIVION_OBSE
    OBSEHooks::SigilStoneEnchant(pSigilStone, pItemEnchant->GetContainerObject(), pNewForm);  // OBSE's GetLastSigilStoneInfo
#endif
    pNewForm->Copy(pItemEnchant->GetContainerObject());
    pDataHandler->AddFormToDataHandler(pNewForm);
    bool bconst;
    UInt8 type = pNewForm->GetFormType();
    if (type == 0x14 || type == 0x16)
        bconst = true;
    else
        bconst = false;
    TESFullName* pfullname = dynamic_cast<TESFullName*>(pNewForm);
    if (pfullname)
        pfullname->SetFullName(pNameTextField->GetEnteredText());
    TESEnchantableForm* pEnc = dynamic_cast<TESEnchantableForm*>(pNewForm);
    if (pEnc)
    {
        EnchantmentItem* pEI = new EnchantmentItem();
        BSSimpleList<EffectItem*>* plist = static_cast<BSSimpleList<EffectItem*>*>(this->pSigilStone);
        for (; plist; plist = plist->m_pkNext)
        {
            EffectItem* peffectItem = plist->m_item;
            if (!peffectItem)
                break;
            UInt32 erange = peffectItem->data.iRange;
            if ((bconst && erange == MagicSystem::SELF) || (!bconst && (erange == MagicSystem::TOUCH || erange == MagicSystem::TARGET)))
            {
                EffectItem* paddItem = new EffectItem(peffectItem);
                pEI->AddItem(paddItem);
            }
        }
        pEI->data.eCastingType = (MagicSystem::CastingType)((bconst != 0) + 2);
        pEnc->iAmountofEnchantment = (UInt16)iCharge;
        if (pEI->IsEmpty())
        {
            ErrorMessage(BSStringT<char>(sNoItem.uValue.str));
            delete pNewForm;
            delete pEI;
            return;
        }
        pEnc->SetFormEnchanting(pEI);
        pDataHandler->AddFormToDataHandler(pEI);
    }
    pSaveLoadGame->AddCreatedBaseObject(pNewForm);
    ItemChange* pItem = pItemEnchant;
    ExtraDataList* pextra = 0;
    if (pItem->pExtraObjectList)
        pextra = pItem->pExtraObjectList->m_item;
    pPlayer->RemoveItem(pItem->GetContainerObject(), pextra, 1, 0, 0, 0, 0, 0, 1, 0);
    pPlayer->AddBoundObjectItem((TESBoundObject*)pNewForm, 0, 1);
    pPlayer->RemoveItem(pSigilStone, 0, 1, 0, 0, 0, 0, 0, 1, 0);
    QuickKeysMenu::CheckForItemsGone();
    if (pItemEnchant)
        delete pItemEnchant;
    pItemEnchant = 0;
    pSigilStone = 0;
    InterfaceManager::PlayMenuSound(MENU_SOUND_SIGIL_CREATE);
    Close();
}

// Fills the list of the effects the stone adds.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D4BE0 XB1.2.1 0x82357458 PC1.2 0x005D49B0 PC1.1 0x005C5410 PC1.0 0x005C5660 XB1.0 ?.
void SigilStoneMenu::UpdateItemsList()
{
    Tile* pParent = pAddedEffectList;
    NiTListItem<Tile*>* node = pParent->xChildren.m_pkHead;
    while (node)
        delete pParent->xChildren.GetNext(node);
    this->pAddedEffectList->xChildren.RemoveAll();
    BSStringT<char> kTemplate("added_effect_template");
    if (pSigilStone)
    {
        EffectItemList* pList = this->pSigilStone;
        SInt32 index = 0;
        for (SInt32 i = 0; i < pList->ItemsInList(); i++)
        {
            EffectItem* pEffectItem = pList->GetEffectItem(i);
            if (pItemEnchant
                && ((pEffectItem->data.iRange == 0 && (pItemEnchant->GetContainerObject()->GetFormType() == CLOT_ID || pItemEnchant->GetContainerObject()->GetFormType() == ARMO_ID))
                    || (pEffectItem->data.iRange == 1 && pItemEnchant->GetContainerObject()->GetFormType() == WEAP_ID)))
            {
                Tile* pTile = RenderTemplate(pParent, kTemplate.m_data, 0);
                if (pTile)
                {
                    float fIndex = (float)index;
                    pTile->Set(Tile::eListIndex, fIndex);
                    pTile->Set(Tile::eUser0, fIndex);
                    pTile->Set(Tile::eID, (float)(index + 3000));
                    index++;
                    pTile->Set(Tile::eUser2, pEffectItem->GetEffectString(MagicSystem::ENCHANTMENT, 1.0f, pEffectItem->data.iRange == 0, false, pEffectItem->data.iRange == 1).String());
                    pTile->SetName(pEffectItem->GetEffectName());
                    const char* pIcon = pEffectItem->GetEffectSetting()->GetTextureName();
                    char picon[0x104];
                    sprintf(picon, "%s\\%s", "Icons", pIcon);
                    pTile->Set(Tile::eUser1, picon);
                    pTile->Set(Tile::eUser4, (float)(SInt32)pEffectItem->data.iEffectID);
                    pTile->Set(Tile::eUser6, 11.0f);
                    pTile->Set(Tile::eUser8, pAddedEffectScroll->GetFloat(Tile::eUser7));
                }
            }
        }
    }
    if (pAddedEffectMarker)
    {
        this->pAddedEffectMarker->Set(Tile::eUser9, -9999.0f);
        Tile* pMarker = pAddedEffectMarker;
        pMarker->Set(Tile::eUser9, 0.0f);
    }
}
