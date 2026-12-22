// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/LevelUpMenu.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"
extern SettingT<GameSettingCollection> sCantRaiseAnyAttributes;
extern SettingT<GameSettingCollection> sOk;

// FUNCTION PC1.2.1 0x005AC550 XB1.2.1 ? PC1.2 0x005AC410 PC1.1 0x0059E570 PC1.0 0x0059E5C0 XB1.0 ?.
LevelUpMenu::LevelUpMenu()
{
    pList = 0;
    fScrollOffset = 0.0f;
    iNumberCoins = 3;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AC580 XB1.2.1 0x8231C3E0 PC1.2 0x005AC440 PC1.1 0x0059E5C0 PC1.0 0x0059E610 XB1.0 ?.
void LevelUpMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 2:
        pList = (Tile*)apTile;
        break;
    }
}

// GLOBAL PC1.2.1 0x00B383A0 XB1.2.1 0x82A7336C PC1.2 0x00B383A0 PC1.1 0x00AF83C8 PC1.0 0x00ADF428 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLevelDoneWarning;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005AC7B0 XB1.2.1 0x8231C3F0 PC1.2 0x005AC670 PC1.1 0x0059E7E0 PC1.0 0x0059E830 XB1.0 ?.
void LevelUpMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 1)
    {
        Close();
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        return;
    }
    if (aiID != 3)
        return;
    if (apTarget->GetFloat(Tile::eUser0) == 1.0f)
    {
        ActorValue::Index eattribute = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, (SInt32)apTarget->GetFloat(Tile::eListIndex));
        apTarget->Set(Tile::eUser0, 2.0f);
        SInt32 inewValue = pPlayer->GetBaseActorValue(eattribute) + pPlayer->GetLevelUpBonus(eattribute);
        apTarget->Set(Tile::eUser3, (float)(inewValue <= 100 ? inewValue : 100));
        InterfaceManager::PlayMenuSound(MENU_SOUND_PLACE_TOKEN);
        iNumberCoins--;
    }
    else
    {
        ActorValue::Index eattribute = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, (SInt32)apTarget->GetFloat(Tile::eListIndex));
        apTarget->Set(Tile::eUser0, 1.0f);
        apTarget->Set(Tile::eUser3, (float)pPlayer->GetBaseActorValue((ActorValue::Index)eattribute));
        InterfaceManager::PlayMenuSound(MENU_SOUND_REMOVE_TOKEN);
        this->iNumberCoins++;
    }
    this->pMenu->Set(Tile::eUser1, (float)(this->iNumberCoins ? 1 : 2));
    for (NiTListItem<Tile*>* xelem = ((Tile*)pList)->xChildren.m_pkHead; xelem;)
    {
        Tile* pitem = ((Tile*)this->pList)->xChildren.GetNext(xelem);
        if ((SInt32)this->iNumberCoins > 0)
        {
            if (pPlayer->GetBaseActorValue(ActorValue::ToActorValue(ActorValue::ATTRIBUTE, (SInt32)pitem->GetFloat(Tile::eListIndex))) < 100)
                pitem->Set(Tile::eUser6, 2.0f);
            else
                pitem->Set(Tile::eUser6, 1.0f);
        }
        else if (pitem->GetFloat(Tile::eUser0) == 2.0f)
            pitem->Set(Tile::eUser6, 2.0f);
        else
            pitem->Set(Tile::eUser6, 1.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AC5E0 XB1.2.1 0x8231C810 PC1.2 0x005AC4A0 PC1.1 0x0059E5E0 PC1.0 0x0059E630 XB1.0 ?.
bool LevelUpMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    UInt32 menuID = GetClass();
    if (Interface::GetTopMenuID() == menuID && aiButton == Interface::eButtonB && (SInt32)iNumberCoins > 0)
    {
        Interface::CreateMessageMenu(sLevelDoneWarning.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AC630 XB1.2.1 0x8231C890 PC1.2 0x005AC4F0 PC1.1 0x0059E630 PC1.0 0x0059E680 XB1.0 ?.
void LevelUpMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 3)
    {
        UInt32 eattribute = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, (SInt32)apTarget->GetFloat(Tile::eListIndex));
        Tile* nameTile = this->GetMenuTile();
        nameTile->Set(Tile::eUser4, ActorValue::GetActorValueIcon((ActorValue::Index)eattribute));
        Tile* descTile = this->GetMenuTile();
        descTile->Set(Tile::eUser5, ActorValue::GetActorValueDesc((ActorValue::Index)eattribute));
#ifndef XENON
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AC6A0 XB1.2.1 0x8231D090 PC1.2 0x005AC560 PC1.1 0x0059E6C0 PC1.0 0x0059E710 XB1.0 ?.
void LevelUpMenu::LevelUpGivenAttributesAndCloseMenu()
{
    UInt32 eattribute1 = 0xFFFFFFFF;
    UInt32 eattribute2 = 0xFFFFFFFF;
    UInt32 eattribute3 = 0xFFFFFFFF;
    for (NiTListItem<Tile*>* node = ((Tile*)pList)->xChildren.m_pkHead; node;)
    {
        Tile* child = ((Tile*)this->pList)->xChildren.GetNext(node);
        if (child->GetFloat(Tile::eUser0) == 2.0f)
        {
            UInt32 actorValue = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, (SInt32)child->GetFloat(Tile::eListIndex));
            if (eattribute1 == 0xFFFFFFFF)
                eattribute1 = actorValue;
            else if (eattribute2 == 0xFFFFFFFF)
                eattribute2 = actorValue;
            else if (eattribute3 == 0xFFFFFFFF)
                eattribute3 = actorValue;
        }
    }
    pPlayer->LevelUp((ActorValue::Index)eattribute1, (ActorValue::Index)eattribute2, (ActorValue::Index)eattribute3);
}

// Level up title strings, one per level. Names unknown.
extern SettingT<GameSettingCollection> sLevelUp2;
extern SettingT<GameSettingCollection> sLevelUp3;
extern SettingT<GameSettingCollection> sLevelUp4;
extern SettingT<GameSettingCollection> sLevelUp5;
extern SettingT<GameSettingCollection> sLevelUp6;
extern SettingT<GameSettingCollection> sLevelUp7;
extern SettingT<GameSettingCollection> sLevelUp8;
extern SettingT<GameSettingCollection> sLevelUp9;
extern SettingT<GameSettingCollection> sLevelUp10;
extern SettingT<GameSettingCollection> sLevelUp11;
extern SettingT<GameSettingCollection> sLevelUp12;
extern SettingT<GameSettingCollection> sLevelUp13;
extern SettingT<GameSettingCollection> sLevelUp14;
extern SettingT<GameSettingCollection> sLevelUp15;
extern SettingT<GameSettingCollection> sLevelUp16;
extern SettingT<GameSettingCollection> sLevelUp17;
extern SettingT<GameSettingCollection> sLevelUp18;
extern SettingT<GameSettingCollection> sLevelUp19;
extern SettingT<GameSettingCollection> sLevelUp20;
extern SettingT<GameSettingCollection> sLevelDefault;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AC730 XB1.2.1 0x8231C310 PC1.2 0x005AC5F0 PC1.1 0x0059E770 PC1.0 0x0059E7C0 XB1.0 ?.
void LevelUpMenu::Close()
{
    AudioManager* pAudio = appMain->GetAudioManager();
    if (pAudio && pAudio->MediaOpen(0xFFFF, 0, 0))
        pAudio->MediaPlay();
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eLevelUpMenu);
    if (pTile)
    {
        LevelUpMenu* pMenu = (LevelUpMenu*)pTile->GetMenu();
        if (pMenu)
        {
            pMenu->LevelUpGivenAttributesAndCloseMenu();
            pTile->Set(0x1772, 2.0f);
            pMenu->StartFadeOut();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AC990 XB1.2.1 0x8231C998 PC1.2 0x005AC850 PC1.1 0x0059E9C0 PC1.0 0x0059EA10 XB1.0 ?.
void LevelUpMenu::SetLevelUpText()
{
    SInt32 iLevel = pPlayer->GetLevel() + 1;
    BSStringT<char> temp_text;
    switch (iLevel)
    {
    case 2:
        temp_text.Set(sLevelUp2.uValue.str, 0);
        break;
    case 3:
        temp_text.Set(sLevelUp3.uValue.str, 0);
        break;
    case 4:
        temp_text.Set(sLevelUp4.uValue.str, 0);
        break;
    case 5:
        temp_text.Set(sLevelUp5.uValue.str, 0);
        break;
    case 6:
        temp_text.Set(sLevelUp6.uValue.str, 0);
        break;
    case 7:
        temp_text.Set(sLevelUp7.uValue.str, 0);
        break;
    case 8:
        temp_text.Set(sLevelUp8.uValue.str, 0);
        break;
    case 9:
        temp_text.Set(sLevelUp9.uValue.str, 0);
        break;
    case 10:
        temp_text.Set(sLevelUp10.uValue.str, 0);
        break;
    case 11:
        temp_text.Set(sLevelUp11.uValue.str, 0);
        break;
    case 12:
        temp_text.Set(sLevelUp12.uValue.str, 0);
        break;
    case 13:
        temp_text.Set(sLevelUp13.uValue.str, 0);
        break;
    case 14:
        temp_text.Set(sLevelUp14.uValue.str, 0);
        break;
    case 15:
        temp_text.Set(sLevelUp15.uValue.str, 0);
        break;
    case 16:
        temp_text.Set(sLevelUp16.uValue.str, 0);
        break;
    case 17:
        temp_text.Set(sLevelUp17.uValue.str, 0);
        break;
    case 18:
        temp_text.Set(sLevelUp18.uValue.str, 0);
        break;
    case 19:
        temp_text.Set(sLevelUp19.uValue.str, 0);
        break;
    case 20:
        temp_text.Set(sLevelUp20.uValue.str, 0);
        break;
    default:
        temp_text.Set(sLevelDefault.uValue.str, 0);
        break;
    }
    Tile* pTile = pMenu;
    pTile->Set(Tile::eUser2, temp_text.m_data);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005ACB60 XB1.2.1 0x8231CB80 PC1.2 0x005ACA20 PC1.1 0x0059EB70 PC1.0 0x0059EBC0 XB1.0 ?.
void LevelUpMenu::UpdateList()
{
    SInt32 imax_avail = 8;
    for (SInt32 a = 0; a < 8; a++)
    {
        Tile* pnew = RenderTemplate((Tile*)pList, "levelup_template", 0);
        if (!pnew)
            continue;
        ActorValue::Index eattribute = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, a);
        pnew->Set(Tile::eListIndex, (float)a);
        SInt32 ibonus = pPlayer->GetLevelUpBonus(eattribute);
        if (pPlayer->GetBaseActorValue((ActorValue::Index)eattribute) + ibonus > 100)
            ibonus = 100 - pPlayer->GetBaseActorValue((ActorValue::Index)eattribute);
        if (ibonus > 1 && pPlayer->GetBaseActorValue((ActorValue::Index)eattribute) < 100)
        {
            BSStringT<char> temp_text;
            temp_text.SPrintF("+%i", ibonus);
            pnew->Set(Tile::eUser2, temp_text.m_data);
            pnew->Set(Tile::eUser1, 2.0f);
        }
        pnew->Set(Tile::eUser3, (float)pPlayer->GetBaseActorValue((ActorValue::Index)eattribute));
        pnew->Set(Tile::eUser4, ActorValue::GetActorValueName((ActorValue::Index)eattribute));
        pnew->Set(Tile::eUser5, ActorValue::GetActorValueIconSmall((ActorValue::Index)eattribute));
        BSStringT<char> xname(ActorValue::GetActorValueName((ActorValue::Index)eattribute));
        char ptext[0x100];
        for (SInt32 aa = 0; aa < 0x100; aa++)
        {
            ptext[aa] = xname.m_data[xname.m_data ? aa : 0];
            if (ptext[aa] == ' ')
                ptext[aa] = '_';
            if (!ptext[aa])
                break;
        }
        ptext[0xFF] = 0;
        pnew->SetName(ptext);
        if (pPlayer->GetBaseActorValue((ActorValue::Index)eattribute) >= 100)
        {
            pnew->Set(Tile::eUser6, 0.0f);
            imax_avail--;
        }
    }
    iNumberCoins = (SInt32)iNumberCoins < imax_avail ? iNumberCoins : imax_avail;
}

class AudioManager;
extern SettingT<GameSettingCollection> sTitleText;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005ACE20 XB1.2.1 0x8231BF00 PC1.2 0x005ACCE0 PC1.1 0x0059EE20 PC1.0 0x0059EE70 XB1.0 ?.
bool LevelUpMenu::Create()
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eLevelUpMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\levelup_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return false;
    if (pmenu->GetClass() == 0x403)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        LevelUpMenu* pme = dynamic_cast<LevelUpMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Level Up  Menu Creation Failed... Are your menu and art resources up to date?");
            return false;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        ptile->Set(Tile::eUser0, (float)(pin->IsInMenuMode()));
        ptile->Set(Tile::eUser4, ActorValue::GetActorValueIcon(ActorValue::STRENGTH));
        ptile->Set(Tile::eUser5, ActorValue::GetActorValueDesc(ActorValue::STRENGTH));
        pme->SetLevelUpText();
        BSStringT<char> temp_text;
        SInt32 ilevel = pPlayer->GetLevel() + 1;
        temp_text.SPrintF("%s %i", sTitleText.String(), ilevel);
        ptile->Set(Tile::eUser3, temp_text.m_data);
        pme->iNumberCoins = 3;
        pme->UpdateList();
        AudioManager* pAudioManager = appMain->GetAudioManager();
        if (pAudioManager)
        {
            pAudioManager->MediaOpen(8, (char*)".\\Data\\Music\\Special\\success.mp3", 0);
            pAudioManager->MediaPlay();
        }
        InterfaceManager::PlayMenuSound(MENU_SOUND_LEVEL_UP);
        pmenu->PrepForVisibility(false);
        ptile->Set(Tile::eVisible, 2.0f);
        if (!pme->iNumberCoins)
        {
            Interface::CreateMessageMenu(sCantRaiseAnyAttributes.uValue.str, LevelUpMenu::MessageCantRaise, 1, sOk.uValue.str, (const char*)0);
            pmenu->xFadeState = Menu::FADE_HIDDEN;
            ptile->Set(Tile::eVisible, 1.0f);
        }
        return true;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return false;
}

// Closes the level up menu when the message box is dismissed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005ACB40 XB1.2.1 ? PC1.2 0x005ACA00 PC1.1 0x0059E750 PC1.0 0x0059E7A0 XB1.0 ?.
void LevelUpMenu::MessageCantRaise()
{
    Tile* pTile = Menu::GetMenuByClass(Interface::eLevelUpMenu);
    if (pTile)
        delete pTile;
}
