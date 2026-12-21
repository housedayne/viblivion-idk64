// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/TrainingMenu.h).
#ifndef OBLIVION_TRAININGMENU_H
#define OBLIVION_TRAININGMENU_H

#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class TESSkill;

// Type location src: OR PDB.
// CLASS TrainingMenu. Name src: EXE
class TrainingMenu : public Menu
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eBackground = 1,
        eNameText = 2,
        eSkillPicture = 3,
        eSkillText = 4,
        eTrainButton = 6,
        eCancelButton = 7,
        eGold = 8,
        eTrainerLevel = 9,
        eWarningText = 10,
        ePlayerLevel = 11,
        eTimesTrained = 12,
    };
    // FUNCTION PC1.2.1 0x005DD310 XB1.2.1 0x82362FA0 PC1.2 0x005DD100 PC1.1 0x005CEFC0 PC1.0 0x005CF140 XB1.0 ?.
    TrainingMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD300 XB1.2.1 0x82363A88 PC1.2 0x005DD0F0 PC1.1 0x005CED90 PC1.0 0x005CEF10 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005CEDA0 PC1.0 0x005CEF20 XB1.0 ?.
    virtual ~TrainingMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD240 XB1.2.1 0x82363878 PC1.2 0x005DD030 PC1.1 0x005CEE40 PC1.0 0x005CEFC0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD3E0 XB1.2.1 0x82363928 PC1.2 0x005DD1D0 PC1.1 0x005CEEF0 PC1.0 0x005CF070 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DoClickTrainButton();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD340 XB1.2.1 0x82363788 PC1.2 0x005DD130 PC1.1 0x005CEDB0 PC1.0 0x005CEF30 XB1.0 ?.
    static void Close();

private:
    Tile* pBackground; // 28. Name src: OR PDB
    Tile* pNameText; // 2C. Name src: OR PDB
    Tile* pSkillPicture; // 30. Name src: OR PDB
    Tile* pSkillText; // 34. Name src: OR PDB
    Tile* pTrainButton; // 38. Name src: OR PDB
    Tile* pCancelButton; // 3C. Name src: OR PDB
    Tile* pGold; // 40. Name src: OR PDB
    Tile* pTrainerLevel; // 44. Name src: OR PDB
    Tile* pWarningText; // 48. Name src: OR PDB
    Tile* pPlayerSkill; // 4C. Name src: OR PDB
    Tile* pTimesTrained; // 50. Name src: OR PDB
    class Actor* pActor;          // 54. Name src: OR PDB
    TESSkill* pSkill;                 // 58. Name src: OR PDB
    SInt32 iCost;                   // 5C. Name src: OR PDB
    SInt32 iMaxTrain;                 // 60. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x005CEB50 XB1.2.1 ? PC1.2 F0x005D8AE0 PC1.1 F0x005C9250 PC1.0 F0x005C15A0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005DD4B0 XB1.2.1 0x82363008 PC1.2 0x005DD2A0 PC1.1 0x005CEFE0 PC1.0 0x005CF160 XB1.0 ?.
#ifdef VIBLIVION
    // aiSkill, aiLevel and aiCost replace the trainer's when 0 or more; with a skill no trainer is needed.
    static Tile* Create(Actor* apActor, SInt32 aiSkill = -1, SInt32 aiLevel = -1, SInt32 aiCost = -1);
    TESSkill* GetSkill() { return pSkill; }
    SInt32 GetCost() { return iCost; }
    SInt32 GetMaxTrain() { return iMaxTrain; }
#else
    static Tile* Create(Actor* apActor);
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005DD300 XB1.2.1 0x82363A88 PC1.2 0x005DD0F0 PC1.1 0x005CED90 PC1.0 0x005CEF10 XB1.0 ?.
inline SInt32 TrainingMenu::GetClass()
{
    return 0x404;
}

#endif
