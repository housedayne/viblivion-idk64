// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/RechargeMenu.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include <mbstring.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESSoulGem.h"
#include "Types.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/Animation.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/Package.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/TESObjectREFR.h"
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;
class RechargeItemAndIndex;

// FUNCTION PC1.2.1 0x005CE820 XB1.2.1 0x8234D1A0 PC1.2 0x005CE6A0 PC1.1 0x005BF760 PC1.0 0x005BFB20 XB1.0 ?.
// FUNCTION PC1.2.1 0x005CE680 XB1.2.1 ? PC1.2 0x005CE500 PC1.1 0x005BF200 PC1.0 0x005BF5C0 XB1.0 ?.
RechargeMenu::RechargeMenu()
{
    pLastFocus = 0;
    pContentList = 0;
    pScrollMarker = 0;
    pVerticalScroll = 0;
    pExitButton = 0;
    pFocus = 0;
    pActor = 0;
    pSoulGem = 0;
    iSoul = 0;
    cDelayFocusHide = 255;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CE730 XB1.2.1 0x8234D8E0 PC1.2 0x005CE5B0 PC1.1 0x005BF390 PC1.0 0x005BF750 XB1.0 ?.
void RechargeMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x3:
        pExitButton = apTile;
        break;
    case 0x4:
        pVerticalScroll = apTile;
        break;
    case 0x5:
        pScrollMarker = apTile;
        break;
    case 0x6:
        pContentList = apTile;
        break;
    case 0x1:
        pFocus = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CEA80 XB1.2.1 0x8234E398 PC1.2 0x005CE900 PC1.1 0x005BF3F0 PC1.0 0x005BF7B0 XB1.0 ?.
void RechargeMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetscroll = pVerticalScroll;
    Tile* scrollBar = pScrollMarker;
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
// FUNCTION PC1.2.1 0x005CF980 XB1.2.1 0x8234E978 PC1.2 0x005CF7E0 PC1.1 0x005C0410 PC1.0 0x005C07D0 XB1.0 ?.
void RechargeMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    cDelayFocusHide = 2;
    Interface::HideMagicPopupMenu();
    pLastFocus = 0;
    if (pActor)
        SetGoldText(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CE790 XB1.2.1 ? PC1.2 0x005CE610 PC1.1 0x005BF4C0 PC1.0 0x005BF880 XB1.0 ?.
Tile* RechargeMenu::GetTileByID(SInt32 id)
{
    switch (id)
    {
    case 1:
        return pFocus;
    case 3:
        return pExitButton;
    case 4:
        return pVerticalScroll;
    case 5:
        return pScrollMarker;
    case 6:
        return pContentList;
    }
    return 0;
}

// Recharge cost for a charge.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CE9B0 XB1.2.1 0x8234D7B0 PC1.2 0x005CE830 PC1.1 0x005BF2C0 PC1.0 0x005BF680 XB1.0 ?.
void RechargeMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eRechargeMenu);
    if (!tile)
        return;
    RechargeMenu* menu = (RechargeMenu*)tile->GetMenu();
    if (!menu)
        return;
    tile->Set(0x1772, 2.0f);
    menu->StartFadeOut();
    appMain->GetAudioManager()->KillAllVoices();
    if (menu->pSoulGem && Interface::GetTopMenuID() == 1)
    {
        Interface::ShowMenus();
        Interface::HideMagicPopupMenu();
        return;
    }
    if (menu->pActor)
    {
        Tile* dialogTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (dialogTile)
        {
            DialogMenu* dialog = (DialogMenu*)dialogTile->GetMenu();
            dialogTile->UpdateChildren(false);
            dialogTile->Set(Tile::eVisible, 2.0f);
            InventoryMenu::UpdateList();
            dialog->SayRepairRechargeGoodBye(1);
        }
    }
    Interface::HideMagicPopupMenu();
}

// Text of a hotkey prompt.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005966F0 XB1.2.1 ? PC1.2 0x00596650 PC1.1 0x00589400 PC1.0 0x005895B0 XB1.0 ?.
UInt32 NextLastXDefault(UInt32 arg)
{
    return InterfaceManager::Instance(false, true)->iLastXDefault += arg;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CF770 XB1.2.1 0x8234E5B0 PC1.2 0x005CF5D0 PC1.1 0x005C0230 PC1.0 0x005C05F0 XB1.0 ?.
void RechargeMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    UInt32 iamount = 0;
    if (!apTarget)
        apTarget = GetTileByID(aiID);
    if ((SInt32)aiID >= 0x33)
    {
        if (!apTarget)
            return;
        cDelayFocusHide = 0xFF;
        pLastFocus = 0;
        if (pFocus)
        {
#ifndef XENON
            InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
            SInt32 iinset = (SInt32)apTarget->GetFloat(Tile::eFocusInset);
            this->pFocus->Set(Tile::eDepth, (float)(apTarget->GetRealDepth() - this->pFocus->GetFloat(Tile::eUser15)));
            float border = (float)(iinset * 2);
            this->pFocus->Set(Tile::eWidth, apTarget->GetFloat(Tile::eWidth) - border);
            this->pFocus->Set(Tile::eHeight, apTarget->GetFloat(Tile::eHeight) - border);
            float fOffset = (float)iinset;
            this->pFocus->Set(Tile::eX, apTarget->GetRealX() + fOffset);
            this->pFocus->Set(Tile::eY, apTarget->GetRealY() + fOffset);
            this->pFocus->Set(Tile::eVisible, 2.0f);
            this->pLastFocus = apTarget;
            ItemChange* pitem = pPlayer->GetInventoryItem((SInt32)apTarget->GetFloat(Tile::eUser11), 0);
            if (pActor)
            {
                TESBoundObject* object = (TESBoundObject*)pitem->GetContainerObject();
                UInt16 maxCharge = dynamic_cast<TESEnchantableForm*>(object)->GetFormEnchantmentAmount();
                iamount = GamePlayFormulas::BuyRecharge(maxCharge, pitem->GetItemCharge());
            }
            if (pitem)
                delete pitem;
        }
    }
    else
        this->pFocus->Set(Tile::eVisible, 1.0f);
    if (this->pActor)
        SetGoldText(iamount);
}

// Drags the scroll bar thumb with the cursor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005CEB70 XB1.2.1 0x8234E9E0 PC1.2 0x005CE9D0 PC1.1 0x005BF510 PC1.0 0x005BF8D0 XB1.0 ?.
void RechargeMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID != 5)
        return;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    float imax = pVerticalScroll->GetFloat(Tile::eUser2);
    float imin = this->pVerticalScroll->GetFloat(Tile::eUser1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, this->pVerticalScroll), 0.0), 1.0);
    this->pVerticalScroll->Set(Tile::eUser9, -999999.0f);
    this->pVerticalScroll->Set(Tile::eUser9, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5));
#else
    float fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, this->pVerticalScroll), 0.0f), 1.0f);
    this->pVerticalScroll->Set(Tile::eUser9, -999999.0f);
    this->pVerticalScroll->Set(Tile::eUser9, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5f));
#endif
    this->pVerticalScroll->Set(Tile::eUser9, 0.0f);
}
// GLOBAL PC1.2.1 0x00B3B708 XB1.2.1 ? PC1.2 0x00B3B708 PC1.1 0x00AFCD84 PC1.0 0x00AE3784 XB1.0 ?. Name src: OR PDB
Tile* pRechargeTileClicked;
// GLOBAL PC1.2.1 0x00B3B70C XB1.2.1 ? PC1.2 0x00B3B70C PC1.1 0x00AFCD88 PC1.0 0x00AE3788 XB1.0 ?. Name src: OR PDB
SInt32 iRechargeGoldAmount;
// GLOBAL PC1.2.1 0x00B38858 XB1.2.1 ? PC1.2 0x00B38858 PC1.1 0x00AF86D8 PC1.0 0x00ADEB08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmRecharge;
// GLOBAL PC1.2.1 0x00B38D20 XB1.2.1 ? PC1.2 0x00B38D20 PC1.1 0x00AF8050 PC1.0 0x00ADF0E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGold;
// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CFD90 XB1.2.1 0x8234ED48 PC1.2 0x005CFBF0 PC1.1 0x005C0810 PC1.0 0x005C0BD0 XB1.0 ?.
void RechargeMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    char buffer[300];
    if (aiID == 3)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        RechargeMenu::Close();
        return;
    }
    if ((SInt32)aiID < 0x33)
        return;
    ItemChange* ptempitem = pPlayer->GetInventoryItem((SInt32)apTarget->GetFloat(Tile::eUser11), 0);
    if (!ptempitem)
        return;
    {
        NiTListItem<Tile*>* elem = pContentList->xChildren.m_pkTail;
        Tile* pcur = 0;
        Tile* plast = 0;
        while (elem)
        {
            if (pcur == apTarget)
                break;
            if (pcur && pcur->GetFloat(Tile::eVisible) != 1.0f)
                plast = pcur;
            pcur = pContentList->xChildren.GetPrev(elem);
        }
        Tile* pnext = 0;
        if (pcur)
        {
            if (elem)
            {
                do
                {
                    pcur = pContentList->xChildren.GetPrev(elem);
                } while (elem && pcur->GetFloat(Tile::eVisible) == 1.0f);
                if (pcur && pcur->GetFloat(Tile::eVisible) != 1.0f)
                    pnext = pcur;
            }
            else
                pnext = plast;
            if (pnext)
            {
                InterfaceManager::Instance(false, true);
                UInt32& ruiLast = InterfaceManager::Instance(false, true)->iLastXDefault;
                ++ruiLast;
                pnext->Set(Tile::eXDefault, (float)ruiLast);
            }
        }
    }
    if (pSoulGem)
    {
        SInt32 inumber = ptempitem->GetExtraDataList()->GetItem()->GetCount();
        InventoryChanges* pchange = pPlayer->GetExtra()->GetContainerChanges();
        TESEnchantableForm* pcharge = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)ptempitem->GetContainerObject());
        SInt32 imaxcharge = 0x7FFFFFFF;
        if (pcharge)
            imaxcharge = pcharge->GetFormEnchantmentAmount();
        ExtraDataList* list = new ExtraDataList();
        ItemChange* pitem = pchange->GetObjectInList(ptempitem->GetContainerObject(), true, 0);
        ExtraDataList* source = ptempitem->pExtraObjectList->GetItem();
        if (source->GetCount() == 1)
        {
            delete list;
            list = source;
        }
        else
        {
            list->CopyList(ptempitem->pExtraObjectList->GetItem());
            list->SetCount(1);
        }
        if (source->GetCount() > 1)
            source->SetCount(inumber - 1);
        bool bDeleted = false;
        list->SetCharge(ptempitem->GetItemCharge() + iSoul);
        if ((float)imaxcharge <= list->GetCharge())
        {
            list->RemoveExtra(EXTRA_CHARGE);
            if (list->IsExtraListEmpty())
            {
                if (list == source)
                    pitem->pExtraObjectList->Remove(source);
                delete list;
                bDeleted = true;
            }
        }
        else
        {
            InterfaceManager::Instance(false, true);
            apTarget->Set(0xFF0, NextLastXDefault(1));
        }
        if (!bDeleted && list && list != source)
        {
            bool bMerged = false;
            for (BSSimpleList<ExtraDataList*>* plistextra = pitem->pExtraObjectList; plistextra; plistextra = plistextra->m_pkNext)
            {
                ExtraDataList* other = plistextra->GetItem();
                if (!other)
                    break;
                if (!other->CompareList(list))
                {
                    other->SetCount(other->GetCount() + 1);
                    bMerged = true;
                    break;
                }
            }
            if (!bMerged)
                pitem->pExtraObjectList->AddHead(list);
        }
        {
            ItemChange* pCurrentWeaponItem = (ItemChange*)this->pSoulGem;
            ExtraDataList* pExtra = 0;
            if (pCurrentWeaponItem->pExtraObjectList)
                pExtra = pCurrentWeaponItem->pExtraObjectList->GetItem();
            if (pCurrentWeaponItem->GetContainerObject() != pAzuraStone)
            {
                pPlayer->RemoveItem(pCurrentWeaponItem->GetContainerObject(), pExtra, 1, 0, 0, 0, 0, 0, 1, 0);
                QuickKeysMenu::CheckForItemsGone();
            }
            else if (pExtra)
                pExtra->RemoveSoul();
        }
        pPlayer->ResetInsufficientChargeMessage();
        InterfaceManager::PlayMenuSound(MENU_SOUND_ENCHANTMENT_RECHARGE);
        if (this->pMenu->GetFloat(Tile::eUser6) > 1.0f)
            UpdateList(0);
        else
            RechargeMenu::Close();
    }
    else if (pActor)
    {
        TESEnchantableForm* pcharge = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)ptempitem->GetContainerObject());
        SInt32 imaxcharge = 0x7FFFFFFF;
        if (pcharge)
            imaxcharge = pcharge->GetFormEnchantmentAmount();
        SInt32 iamount = GamePlayFormulas::BuyRecharge((float)imaxcharge, ptempitem->GetItemCharge());
        if (iamount <= 1)
            iamount = 1;
        if (pPlayer->GetGoldAmount() >= iamount)
        {
            pRechargeTileClicked = apTarget;
            iRechargeGoldAmount = iamount;
            sprintf(buffer, "%s %d %s?", sConfirmRecharge.String(), iamount, sGold.String());
            Interface::CreateMessageMenu(buffer, RechargeMenu::RechargeAll, 1, sYes.String(), sNo.String(), (const char*)0);
        }
        else
            Interface::CreateMessageMenu(sNotEnoughGold.String(), 0, 1, sOk.String(), (const char*)0);
        pPlayer->ResetInsufficientChargeMessage();
    }
    delete ptempitem;
}

// FUNCTION PC1.2.1 0x005CE6C0 XB1.2.1 0x825EDBD0 PC1.2 0x005CE540 PC1.1 0x005BF250 PC1.0 0x005BF610 XB1.0 ?.
RechargeMenu::~RechargeMenu()
{
    delete (ItemChange*)this->pSoulGem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CF9B0 XB1.2.1 0x8234F4F8 PC1.2 0x005CF810 PC1.1 0x005C0440 PC1.0 0x005C0800 XB1.0 ?.
void RechargeMenu::RechargeAll()
{
    if (Interface::GetMessageMenuResult() == 1)
    {
        Menu* base = ((Tile*)Tile::GetMenuByClass(Interface::eRechargeMenu))->GetMenu();
        RechargeMenu* menu = dynamic_cast<RechargeMenu*>(base);
        SInt32 index = (SInt32)pRechargeTileClicked->GetFloat(Tile::eUser11);
        ItemChange* entry = pPlayer->GetInventoryItem(index, 0);
        if (entry)
        {
            if (menu->pActor)
            {
                InterfaceManager::PlayMenuSound(MENU_SOUND_ENCHANTMENT_RECHARGE);
                TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(entry->GetContainerObject());
                SInt32 cost = iRechargeGoldAmount;
                SInt32 maxCharge = 0x7FFFFFFF;
                if (enchantable)
                    maxCharge = enchantable->GetFormEnchantmentAmount();
                InventoryChanges* goldChanges = pPlayer->GetExtra()->GetContainerChanges();
                goldChanges->RemoveGold(pPlayer, cost, 0);
                SInt32 count = entry->pExtraObjectList->m_item->GetCount();
                InventoryChanges* changes = pPlayer->GetExtra()->GetContainerChanges();
                if (count > 1)
                {
                    entry->pExtraObjectList->m_item->SetCount(count - 1);
                }
                else
                {
                    ExtraDataList* pExtra = 0;
                    if (entry->pExtraObjectList)
                        pExtra = entry->pExtraObjectList->m_item;
                    entry->SetItemCharge((float)maxCharge, changes, pExtra);
                }
                pPlayer->ResetInsufficientChargeMessage();
                menu->SetGoldText(0);
            }
            delete entry;
        }
        menu->UpdateList(1);
    }
    else
    {
        InterfaceManager::Instance(false, true);
        UInt32& ruiLast = InterfaceManager::Instance(false, true)->iLastXDefault;
        ++ruiLast;
        pRechargeTileClicked->Set(Tile::eXDefault, (float)ruiLast);
    }
}

// FUNCTION PC1.2.1 0x005CE7E0 XB1.2.1 ? PC1.2 0x005CE660 PC1.1 0x005BF730 PC1.0 0x005BFAF0 XB1.0 ?.
template class NiTListBase<DFALL<RechargeItemAndIndex *>,RechargeItemAndIndex *>;

// FUNCTION PC1.2.1 0x005CE7F0 XB1.2.1 0x8234F8D8 PC1.2 0x005CE670 PC1.1 0x005BF740 PC1.0 0x005BFB00 XB1.0 ?.
template class NiTListBase<DFALL<RechargeItemAndIndex * >, RechargeItemAndIndex * >;

// FUNCTION PC1.2.1 0x005CED80 XB1.2.1 ? PC1.2 0x005CEBE0 PC1.1 0x005BF8E0 PC1.0 0x005BFCA0 XB1.0 ?.
template class NiTPointerListBase<DFALL<RechargeItemAndIndex *>,RechargeItemAndIndex *>;

// FUNCTION PC1.2.1 0x005CEDE0 XB1.2.1 ? PC1.2 0x005CEC40 PC1.1 F0x005BF8E0 PC1.0 0x0042F6D0 XB1.0 ?.
template class NiTList<RechargeItemAndIndex *>;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CEDF0 XB1.2.1 0x8234E1D8 PC1.2 0x005CEC50 PC1.1 0x005BF930 PC1.0 0x005BFCF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005CEE10 XB1.2.1 0x8234E238 PC1.2 0x005CEC70 PC1.1 0x005BF950 PC1.0 0x005BFD10 XB1.0 ?.
Tile* RechargeMenu::InsertItem(const char* apIcon, const char* apName, SInt32 aiY, SInt32 aiID)
{
    char pname[256];
    BSStringT<char> xicon_normal(apIcon);
    Tile* pnew = RenderTemplate(pContentList, "recharge_item_template", 0);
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
        pnew->Set(Tile::eUser3, xicon_normal.m_data);
        pnew->Set(Tile::eUser0, (float)aiY);
        pnew->Set(Tile::eID, (float)aiID);
        pLastTile = (Tile*)pnew;
    }
    return pnew;
}

// FUNCTION PC1.2.1 F0x005CEDF0 XB1.2.1 ? PC1.2 F0x005CEC50 PC1.1 F0x005BF930 PC1.0 F0x005BFCF0 XB1.0 ?.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005CE840 XB1.2.1 0x8234D220 PC1.2 0x005CE6C0 PC1.1 0x005BF780 PC1.0 0x005BFB40 XB1.0 ?.
Tile* RechargeMenu::Create()
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eRechargeMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\recharge_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x419)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        RechargeMenu* pme = dynamic_cast<RechargeMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Recharge Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pVerticalScroll->Set(Tile::eUser9, -999999.0f);
        pme->pVerticalScroll->Set(Tile::eUser9, 0.0f);
        pme->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

extern SettingT<GameSettingCollection> sMagicEffectItemPointsPlural;

// Opens the recharge menu for a soul gem.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CFB50 XB1.2.1 0x8234D4B8 PC1.2 0x005CF9B0 PC1.1 0x005C05E0 PC1.0 0x005C09A0 XB1.0 ?.
Tile* RechargeMenu::Create(ItemChange* apSoulGem)
{
    if (!apSoulGem)
        return 0;
    Tile* ptile = RechargeMenu::Create();
    RechargeMenu* pme = ptile ? dynamic_cast<RechargeMenu*>(ptile->GetMenu()) : 0;
    if (!apSoulGem->GetCount())
        apSoulGem->SetCountDelta(1);
    if (pme)
    {
        pme->pSoulGem = apSoulGem;
        ptile->Set(Tile::eUser0, 0.0f);
        BSStringT<char> strIcon;
        const char* icon = ((TESSoulGem*)apSoulGem->GetContainerObject())->TESIcon::GetTextureName();
        strIcon.SPrintF("%s\\%s", "Icons", icon);
        ptile->Set(Tile::eUser1, strIcon.m_data);
        ptile->Set(Tile::eUser2, apSoulGem->GetFullName());
        BSStringT<char> strsoul;
        pme->iSoul = TESSoulGem::GetSoulLevelValue(apSoulGem->GetSoul());
        strsoul.SPrintF("%d %s", pme->iSoul, sMagicEffectItemPointsPlural.uValue.str);
        const char* value = strsoul.m_data;
        ptile->Set(Tile::eUser4, value);
        pme->UpdateList(1);
        pme->PrepForVisibility(0);
    }
    return ptile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005CEF60 XB1.2.1 0x8234F788 PC1.2 0x005CEDC0 PC1.1 0x005BFA90 PC1.0 0x005BFE50 XB1.0 ?.
void RechargeMenu::SetGoldText(SInt32 aiCost)
{
    BSStringT<char> strInfo;
    strInfo.SPrintF("%d", pPlayer->GetGoldAmount());
    GetMenuTile()->Set(Tile::eUser2, strInfo.m_data);
    if (aiCost)
        strInfo.SPrintF("%d", aiCost);
    else
        strInfo.Set("-", 0);
    GetMenuTile()->Set(Tile::eUser4, strInfo.m_data);
}

// One rechargeable item of the list.
// Type location src: inferred.
// CLASS RechargeItemAndIndex. Name src: EXE
class RechargeItemAndIndex
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RechargeItemAndIndex(ItemChange* apItem, SInt32 aiIndex) : pItem(apItem), iIndex(aiIndex) {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~RechargeItemAndIndex() { if (pItem) delete pItem; }
    ItemChange* pItem;              // 00. Name src: OR PDB
    SInt32 iIndex;                  // 04. Name src: OR PDB
};

// Rebuilds the item list: gathers the player's enchanted items that are not fully charged, sorted by menu category
// and name, then reuses or creates a tile for each with its icon, name and charge, and deletes the stale tiles.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CF030 XB1.2.1 0x8234D948 PC1.2 0x005CEE90 PC1.1 0x005BFB50 PC1.0 0x005BFF10 XB1.0 ?.
void RechargeMenu::UpdateList(bool abClearFocus)
{
    if (!pPlayer)
        return;
    Tile* pList = pContentList;
    SInt32 icount = pPlayer->GetInventoryCount(false);
    NiTList<RechargeItemAndIndex*> xlist;
    for (SInt32 a = 0; a < icount; a++)
    {
        ItemChange* pitem = pPlayer->GetInventoryItem(a, false);
        TESEnchantableForm* pcharge = pitem ? dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pitem->GetContainerObject()) : 0;
        UInt16 usmaxcharge = pcharge ? pcharge->GetFormEnchantmentAmount() : 0xFFFF;
        if (pitem && pSoulGem && pitem->GetContainerObject() == ((ItemChange*)pSoulGem)->GetContainerObject() && pitem->GetItemCharge() > 0.0f)
        {
            Tile* pCount = pMenu;
            pCount->Set(Tile::eUser6, (float)pitem->GetCount());
        }
        if (!pcharge || pitem->GetContainerObject()->GetFormType() == BOOK_ID || pitem->GetContainerObject()->GetFormType() == CLOT_ID || pitem->GetContainerObject()->GetFormType() == ARMO_ID
            || !pcharge->GetFormEnchanting() || pitem->GetItemCharge() >= (float)usmaxcharge)
        {
            if (pitem)
                delete pitem;
            pitem = 0;
        }
        NiTListItem<RechargeItemAndIndex*>* pPos = (NiTListItem<RechargeItemAndIndex*>*)xlist.GetHeadPos();
        SInt32 itype1 = 0;
        if (pitem)
            itype1 = pitem->GetTypeforMenu();
        while (pPos && pitem)
        {
            NiTListItem<RechargeItemAndIndex*>* pCurrent = pPos;
            RechargeItemAndIndex* xII = xlist.GetNext(pPos);
            ItemChange* psorted = xII->pItem;
            SInt32 itype2 = psorted->GetTypeforMenu();
            if (itype2 < itype1)
            {
                xlist.InsertBefore(pCurrent, new RechargeItemAndIndex(pitem, a));
                pitem = 0;
                break;
            }
            else if (itype2 == itype1)
            {
                const char* pName = pitem->GetFullName();
                const char* pOtherName = psorted->GetFullName();
                if (_mbsicmp((const unsigned char*)pOtherName, (const unsigned char*)pName) <= 0)
                {
                    xlist.InsertBefore(pCurrent, new RechargeItemAndIndex(pitem, a));
                    pitem = 0;
                    break;
                }
            }
        }
        if (pitem)
            xlist.AddTail(new RechargeItemAndIndex(pitem, a));
    }
    if (abClearFocus)
    {
        Tile* pTile = pFocus;
        pLastFocus = 0;
        pTile->Set(Tile::eVisible, 1.0f);
    }
    for (NiTListItem<Tile*>* pNode = pList->xChildren.m_pkHead; pNode;)
    {
        Tile* pTile = pList->xChildren.GetNext(pNode);
        pTile->Set(Tile::eUser0, -99.0f);
    }
    SInt32 iposy = 0;
    UInt32 uiLastType = 0;
    NiTListItem<RechargeItemAndIndex*>* pPos = (NiTListItem<RechargeItemAndIndex*>*)xlist.GetTailPos();
    while (pPos)
    {
        RechargeItemAndIndex* xII = xlist.GetPrev(pPos);
        ItemChange* pitem = xII->pItem;
        SInt32 iindex = xII->iIndex;
        UInt32 itype = pitem->GetTypeforMenu();
        if (itype != uiLastType)
            uiLastType = itype;
        char picon[0x104];
        sprintf(picon, "%s\\%s", "Icons", pitem->GetIconOne(pPlayer));
        bool bFound = false;
        for (NiTListItem<Tile*>* pNode = pList->xChildren.m_pkHead; pNode;)
        {
            Tile* pTile = pList->xChildren.GetNext(pNode);
            if (pTile->GetString(Tile::eUser1) && xII->pItem->GetFullName() && pTile->GetFloat(Tile::eUser0) == -99.0f)
            {
                const char* pName = xII->pItem->GetFullName();
                const char* pString = pTile->GetString(Tile::eUser1);
                if (!_mbscmp((const unsigned char*)pString, (const unsigned char*)pName))
                {
                    TESEnchantableForm* pcharge = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pitem->GetContainerObject());
                    SInt32 imaxcharge = pcharge ? pcharge->GetFormEnchantmentAmount() : 0x7FFFFFFF;
                    pTile->Set(Tile::eUser1, pitem->GetFullName());
                    pTile->Set(Tile::eUser3, picon);
                    pTile->Set(Tile::eUser11, (float)iindex);
                    pTile->Set(Tile::eUser0, (float)iposy);
                    BSStringT<char> strChargeText;
                    strChargeText.SPrintF("%d/%d", (SInt32)pitem->GetItemCharge(), imaxcharge);
                    pTile->Set(Tile::eUser2, strChargeText.m_data);
                    pTile->GetParent()->xChildren.Remove(pTile);
                    pTile->GetParent()->xChildren.AddHead(pTile);
                    bFound = true;
                    break;
                }
            }
        }
        if (!bFound)
        {
            TESEnchantableForm* pcharge = dynamic_cast<TESEnchantableForm*>((TESBoundObject*)pitem->GetContainerObject());
            SInt32 imaxcharge = pcharge ? pcharge->GetFormEnchantmentAmount() : 0x7FFFFFFF;
            Tile* pnew = InsertItem(picon, pitem->GetFullName(), iposy, iposy + 0x33);
            pnew->Set(Tile::eUser11, (float)iindex);
            BSStringT<char> strChargeText;
            strChargeText.SPrintF("%d/%d", (SInt32)pitem->GetItemCharge(), imaxcharge);
            pnew->Set(Tile::eUser2, strChargeText.m_data);
        }
        iposy++;
    }
    for (NiTListItem<Tile*>* pNode = pList->xChildren.m_pkHead; pNode;)
    {
        Tile* pTile = pList->xChildren.GetNext(pNode);
        if (pTile->GetFloat(Tile::eUser0) == -99.0f && pTile)
            delete pTile;
    }
    while (xlist.GetSize())
    {
        RechargeItemAndIndex* xII = xlist.RemoveHead();
        if (xII)
        {
            delete xII;
        }
    }
}


// Creates the recharge menu tile.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005CFCE0 XB1.2.1 0x8234D690 PC1.2 0x005CFB40 PC1.1 0x005C0760 PC1.0 0x005C0B20 XB1.0 ?.
Tile* CreateRechargeMenu(Actor* actor)
{
    if (!actor)
        return 0;
    Tile* tile = RechargeMenu::Create();
    if (tile)
    {
        RechargeMenu* menu = dynamic_cast<RechargeMenu*>(tile->GetMenu());
        if (menu)
        {
            menu->pActor = actor;
            appMain->GetAudioManager()->KillAllVoices();
            TESTopic* topic = TESTopic::GetTopic(DT_SERVICE, 0xB);
            actor->VoiceSoundFunction(topic, pPlayer, true, true, 0);
            tile->Set(Tile::eUser0, 1.0f);
            menu->SetGoldText(0);
            menu->UpdateList(1);
            menu->PrepForVisibility(0);
        }
    }
    return tile;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x0042F6C0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x0042F740 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x0042F830 XB1.0 ?.
