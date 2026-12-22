// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/TrainingMenu.cpp).
#include <ctype.h>
#include <mbstring.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include <stdio.h>
#include "TESShared/ActorValue.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESTopic.h"
#include "Types.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "TESShared/BSString.h"
extern SettingT<GameSettingCollection> sGold;
extern SettingT<GameSettingCollection> iTrainingSkills;
extern SettingT<GameSettingCollection> sCanNotTrainHigher;
extern SettingT<GameSettingCollection> sCanNotTrainAnymore;
extern SettingT<GameSettingCollection> fTrainingCostMult;

// FUNCTION PC1.2.1 0x005DD310 XB1.2.1 0x82362FA0 PC1.2 0x005DD100 PC1.1 0x005CEFC0 PC1.0 0x005CF140 XB1.0 ?.
// FUNCTION PC1.2.1 0x005DD200 XB1.2.1 ? PC1.2 0x005DCFF0 PC1.1 0x005CED50 PC1.0 0x005CEED0 XB1.0 ?.
TrainingMenu::TrainingMenu()
{
    pBackground = 0;
    pNameText = 0;
    pSkillPicture = 0;
    pSkillText = 0;
    pTrainButton = 0;
    pCancelButton = 0;
    pGold = 0;
    pTrainerLevel = 0;
    pWarningText = 0;
    pActor = 0;
    pSkill = 0;
    pPlayerSkill = 0;
    pTimesTrained = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DD240 XB1.2.1 0x82363878 PC1.2 0x005DD030 PC1.1 0x005CEE40 PC1.0 0x005CEFC0 XB1.0 ?.
void TrainingMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x1:
        pBackground = apTile;
        break;
    case 0x2:
        pNameText = apTile;
        break;
    case 0x3:
        pSkillPicture = apTile;
        break;
    case 0x4:
        pSkillText = apTile;
        break;
    case 0x9:
        pTrainerLevel = apTile;
        break;
    case 0x6:
        pTrainButton = apTile;
        break;
    case 0x7:
        pCancelButton = apTile;
        break;
    case 0x8:
        pGold = apTile;
        break;
    case 0xA:
        pWarningText = apTile;
        break;
    case 0xB:
        pPlayerSkill = apTile;
        break;
    case 0xC:
        pTimesTrained = apTile;
        break;
    }
}

// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DD340 XB1.2.1 0x82363788 PC1.2 0x005DD130 PC1.1 0x005CEDB0 PC1.0 0x005CEF30 XB1.0 ?.
void TrainingMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eTrainingMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
            appMain->GetAudioManager()->KillAllVoices();
            Tile* dialogTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
            if (dialogTile)
            {
                DialogMenu* dialog = (DialogMenu*)dialogTile->GetMenu();
                dialogTile->UpdateChildren(false);
                dialogTile->Set(Tile::eVisible, 2.0f);
                dialog->bServiceMenu = true;
                dialog->SayTrainingGoodBye();
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005DD3E0 XB1.2.1 0x82363928 PC1.2 0x005DD1D0 PC1.1 0x005CEEF0 PC1.0 0x005CF070 XB1.0 ?.
void TrainingMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    Tile* pmenu_tile = (Tile*)Tile::GetMenuByClass(Interface::eTrainingMenu);
    if (!pmenu_tile)
        return;
    Menu* pmenu = pmenu_tile->GetMenu();
    if (!pmenu)
        return;
    TrainingMenu* pme = dynamic_cast<TrainingMenu*>(pmenu);
    if (!pme)
        return;
    if (aiID == 6)
    {
        if (pme->iCost <= pPlayer->GetGoldAmount())
        {
            pPlayer->TrainPlayer(pme->pSkill);
            InventoryChanges* pinventory = pPlayer->GetExtra()->GetContainerChanges();
            pinventory->RemoveGold(pPlayer, pme->iCost, 0);
            Close();
        }
        else
            Interface::CreateMessageMenu(sNotEnoughGold.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
    }
    else if (aiID == 7)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        Close();
    }
}

namespace SkillLevel { const char* GetSkillLevelName(Value aeLevel); }
namespace SkillLevel { Value GetSkillLevel(SInt32 value); }
extern SettingT<GameSettingCollection> sYour;

// Opens the training menu for a trainer: the skill, its cost and mastery texts, the player's gold, level and training count,
// and the reason training is unavailable; then the trainer greets the player.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005DD4B0 XB1.2.1 0x82363008 PC1.2 0x005DD2A0 PC1.1 0x005CEFE0 PC1.0 0x005CF160 XB1.0 ?.
#ifdef VIBLIVION
Tile* TrainingMenu::Create(Actor* apActor, SInt32 aiSkill, SInt32 aiLevel, SInt32 aiCost)
#else
Tile* TrainingMenu::Create(Actor* apActor)
#endif
{
    char TempString[300];
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eTrainingMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\training_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x404)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        TrainingMenu* pme = dynamic_cast<TrainingMenu*>(pmenu);
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pActor = apActor;
#ifdef VIBLIVION
        ActorValue::Index eTrained = (ActorValue::Index)(aiSkill >= 0 ? aiSkill : (SInt32)apActor->GetActorBase(false)->GetTrainingSkill());
        pme->pSkill = (TESSkill*)pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, eTrained));
        pme->iMaxTrain = aiLevel >= 0 ? aiLevel : apActor ? (SInt32)apActor->GetActorBase(false)->GetTrainingSkillLevel() : 100;
        pme->iCost = aiCost >= 0 ? aiCost : (SInt32)(pPlayer->GetActorFloatValue(eTrained) * fTrainingCostMult.uValue.f);
#else
        pme->pSkill = (TESSkill*)pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, apActor->GetActorBase(false)->GetTrainingSkill()));
        pme->iMaxTrain = apActor->GetActorBase(false)->GetTrainingSkillLevel();
        pme->iCost = (SInt32)(pPlayer->GetActorFloatValue(apActor->GetActorBase(false)->GetTrainingSkill()) * fTrainingCostMult.uValue.f);
#endif
        if (pme->iCost > pPlayer->GetGoldAmount())
            pme->pTrainButton->Set(Tile::eUser1, 1.0f);
        const char* pTrainerLevel = SkillLevel::GetSkillLevelName(SkillLevel::GetSkillLevel(pme->iMaxTrain));
        sprintf(TempString, "%s %s: %d", sYour.String(), sGold.String(), pPlayer->GetGoldAmount());
        char* pgold = (char*)(_mbsstr((unsigned char*)TempString, (const unsigned char*)sGold.uValue.str));
        *pgold = (unsigned char)toupper((char)*pgold);
        ptile->Set(Tile::eUser0, TempString);
        TESSkill* pSkill = (TESSkill*)pme->pSkill;
        sprintf(TempString, "%s", ActorValue::GetActorValueName((ActorValue::Index)pSkill->GetIndex()));
        pme->pNameText->Set(Tile::eString, TempString);
        sprintf(TempString, "%s %s", pme->pTrainerLevel->GetString(Tile::eString), pTrainerLevel);
        pme->pTrainerLevel->Set(Tile::eString, TempString);
        sprintf(TempString, "%s %i", pme->pGold->GetString(Tile::eString), pme->iCost);
        pme->pGold->Set(Tile::eString, TempString);
        ActorValue::Index eSkill = (ActorValue::Index)(((TESSkill*)pme->pSkill)->GetData()->eIndex);
        const char* cstring = SkillLevel::GetSkillLevelName(pPlayer->GetSkillLevel(eSkill));
        sprintf(TempString, "%s %s", pme->pPlayerSkill->GetString(Tile::eString), cstring);
        pme->pPlayerSkill->Set(Tile::eString, TempString);
        UInt32 uiTimesTrained;
        sprintf(TempString, "%s %i/%i", pme->pTimesTrained->GetString(Tile::eString), uiTimesTrained = pPlayer->iNumberTraining, iTrainingSkills.uValue.i);
        pme->pTimesTrained->Set(Tile::eString, TempString);
        pSkill = (TESSkill*)pme->pSkill;
        sprintf(TempString, "%s", pSkill->GetDescription(0, DESC_ID));
        pme->pSkillText->Set(Tile::eString, TempString);
        const char* pIcon = ((TESSkill*)pme->pSkill)->TextureName.m_data;
        pme->pSkillPicture->Set(Tile::eFilename, pIcon ? pIcon : "");
        PlayerCharacter* pPlayerRef = pPlayer;
        eSkill = (ActorValue::Index)(((TESSkill*)pme->pSkill)->GetData()->eIndex);
        if (pPlayerRef->GetActorValue(eSkill) >= (SInt32)pme->iMaxTrain)
        {
            pme->pWarningText->Set(Tile::eString, sCanNotTrainHigher.uValue.str);
            pme->pTrainButton->Set(Tile::eVisible, 1.0f);
            pme->pWarningText->Set(Tile::eVisible, 2.0f);
        }
        else if ((SInt32)pPlayer->iNumberTraining >= iTrainingSkills.uValue.i)
        {
            pme->pWarningText->Set(Tile::eString, sCanNotTrainAnymore.uValue.str);
            pme->pTrainButton->Set(Tile::eVisible, 1.0f);
            pme->pWarningText->Set(Tile::eVisible, 2.0f);
        }
        pmenu->PrepForVisibility(false);
        appMain->GetAudioManager()->KillAllVoices();
#ifdef VIBLIVION
        if (!apActor)
            return ptile;
#endif
        TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 5);
        apActor->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005CEB50 XB1.2.1 ? PC1.2 F0x005D8AE0 PC1.1 F0x005C9250 PC1.0 F0x005C15A0 XB1.0 ?.
void TrainingMenu::DoIdle()
{
    appMain->GetAudioManager()->UpdateAudio(1, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CEB50 XB1.2.1 0x8234E960 PC1.2 F0x005D8AE0 PC1.1 F0x005C9250 PC1.0 F0x005C15A0 XB1.0 ?.
void RechargeMenu::DoIdle()
{
    appMain->GetAudioManager()->UpdateAudio(1, 1);
}
