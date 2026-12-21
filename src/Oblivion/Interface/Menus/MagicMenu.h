// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/MagicMenu.h).
#ifndef OBLIVION_MAGICMENU_H
#define OBLIVION_MAGICMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "TESShared/BSSimpleList.h"
#include "Types.h"

class SpellItem;
class ActiveEffect;

class MagicItemForm;

// Type location src: OR PDB.
// CLASS MagicMenu. Name src: EXE
class MagicMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    // GLOBAL PC1.2.1 0x00B3B404 XB1.2.1 ? PC1.2 0x00B3B404 PC1.1 0x00AFC4C8 PC1.0 0x00AE2EC8 XB1.0 ?. Name src: OR PDB
    static MenuSort menuSorter;
public:
#if defined(XENON) || defined(VIBLIVION_SDL)
    friend class Interface;
#endif
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3760 XB1.2.1 0x823233A0 PC1.2 0x005B3520 PC1.1 0x005A5210 PC1.0 0x005A5530 XB1.0 ?.
    static Tile* Create();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumUserTraits
    {
        eUserListIndex = 4014,
        eUserName = 4015,
        eUserCol1 = 4016,
        eUserCol2 = 4017,
        eUserCol3 = 4018,
        eUserCol4 = 4019,
        eUserIcon = 4020,
        eUserCol4S = 4021,
        eUserVisible = 4022,
        eUserType = 4023,
        eUserColEquiped = 4024,
        eUserMagicIndex = 4025,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumTabTypes
    {
        eTypeAll = 7,
        eTypeTarget = 1,
        eTypeTouch = 2,
        eTypeSelf = 4,
        eTypeActive = 8,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eAllTab = 1,
        eTargetTab = 2,
        eTouchTab = 3,
        eSelfTab = 4,
        eActiveTab = 5,
        eTabPrev = 7,
        eTabNext = 8,
        eFocus = 9,
        eItemList = 10,
        eScrollBar = 11,
        eScrollMarker = 12,
        eSortName = 13,
        eSortCol1 = 14,
        eFirstItem = 1001,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumHeaderTypes
    {
        eTypeGreater = 1,
        eTypeLesser = 2,
        eTypeSpell = 4,
        eTypeScroll = 8,
        eTypeSpecial = 16,
    };
    // Type location src: OR PDB.
    // CLASS Pg5Item. Name src: OR PDB
    class Pg5Item
    {
    public:
        // FUNCTION PC1.2.1 0x005B2190 XB1.2.1 ? PC1.2 0x005B2060 PC1.1 0x005A3B30 PC1.0 0x005A3DD0 XB1.0 ?.
        Pg5Item(ActiveEffect* apEffect);
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x005B21F0 XB1.2.1 0x823265A0 PC1.2 0x005B20C0 PC1.1 0x005A3B80 PC1.0 0x005A3E20 XB1.0 ?.
        bool IsMatch(ActiveEffect* apEffect) const;
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ActiveEffect* GetEffect() const { return pEffect; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        EffectSetting* GetEffectSetting() const { return pEffect->GetEffectSetting(); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        EffectItem* GetEffectItem() const { return pEffect->GetEffectItem(); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SInt32 GetMagnitude() const { return iTotMag; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void AddMagnitude(SInt32 aiMag) { iTotMag += aiMag; }

    private:
        ActiveEffect* pEffect;      // 00. Name src: OR PDB
        SInt32 iTotMag;             // 04. Name src: OR PDB
    };

    // The active effect rows (page 5).
    // Type location src: OR PDB.
    // CLASS MagicMenu::Pg5List. Name src: OR PDB
    class Pg5List : public BSSimpleList<Pg5Item*>
    {
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x005B1D70 XB1.2.1 0x823266D0 PC1.2 F0x005B1D20 PC1.1 F0x004E4860 PC1.0 F0x004E4C10 XB1.0 ?.
        void Flush();
        // Name & args & locals src: OR PDB.
        // FUNCTION PC1.2.1 0x005B22E0 XB1.2.1 0x82326758 PC1.2 0x005B21B0 PC1.1 0x005A3BC0 PC1.0 0x005A3E60 XB1.0 ?.
        void Apply(ActiveEffect* apEffect);
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1F60 XB1.2.1 0x82327310 PC1.2 0x005B1E30 PC1.1 0x005A4180 PC1.0 0x005A44A0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005B28B0 XB1.2.1 0x823232E8 PC1.2 0x005B2670 PC1.1 0x005A43C0 PC1.0 0x005A46E0 XB1.0 ?.
    MagicMenu();
    // FUNCTION PC1.2.1 0x005B1F70 XB1.2.1 ? PC1.2 0x005B1E40 PC1.1 0x005A4190 PC1.0 0x005A44B0 XB1.0 ?.
    virtual ~MagicMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B13C0 XB1.2.1 0x82323750 PC1.2 0x005B1310 PC1.1 0x005A31E0 PC1.0 0x005A33C0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1410 XB1.2.1 0x82324800 PC1.2 0x005B1360 PC1.1 0x005A3370 PC1.0 0x005A3610 XB1.0 ?.
    virtual void DoIdle();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1540 XB1.2.1 0x823237A8 PC1.2 0x005B14F0 PC1.1 0x005A3230 PC1.0 0x005A3410 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1590 XB1.2.1 0x82323840 PC1.2 0x005B1540 PC1.1 0x005A3280 PC1.0 0x005A3460 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1A10 XB1.2.1 0x82324668 PC1.2 0x005B19C0 PC1.1 0x005A3340 PC1.0 0x005A3520 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B28D0 XB1.2.1 0x823246C0 PC1.2 0x005B2690 PC1.1 0x005A43E0 PC1.0 0x005A4700 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1660 XB1.2.1 0x82323FC8 PC1.2 0x005B1610 PC1.1 0x005A34A0 PC1.0 0x005A3740 XB1.0 ?.
    virtual void DoEnter(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B3990 XB1.2.1 0x823239A0 PC1.2 0x005B3750 PC1.1 0x005A5410 PC1.0 0x005A5730 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
#if defined(XENON) || defined(VIBLIVION_SDL)
    // Binds the spell or scroll of an item tile to the current quick key.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x823262F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void AssignQuickKey(Tile* apTarget);
#endif
private:
#ifdef VIBLIVION
    void CheckForgetKey();
    static void ConfirmForget();
#endif
    // Shows a magic category.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B2060 XB1.2.1 0x82325B10 PC1.2 0x005B1F30 PC1.1 0x005A4280 PC1.0 0x005A45A0 XB1.0 ?.
    void SwitchTabs(SInt32 aiID, Tile* apTarget);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B2B70 XB1.2.1 0x82324838 PC1.2 0x005B2930 PC1.1 0x005A4630 PC1.0 0x005A4950 XB1.0 ?.
    static void UpdateList();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1F00 XB1.2.1 0x82323288 PC1.2 0x005B1DD0 PC1.1 0x005A4120 PC1.0 0x005A4440 XB1.0 ?.
    static SInt32 GetPg5Mag(ActiveEffect* apEffect);
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1430 XB1.2.1 0x82325A58 PC1.2 0x005B1380 PC1.1 0x005A3390 PC1.0 0x005A3630 XB1.0 ?.
    void Ints2Strings(Tile* apTile, SInt32 aiMag, SInt32 aiDur, SInt32 aiCost);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B2A10 XB1.2.1 0x82325940 PC1.2 0x005B27D0 PC1.1 0x005A4520 PC1.0 0x005A4840 XB1.0 ?.
    Tile* InsertItem(const char* apName, SInt32 aiID);
    // Rebuilds the active effect rows from the player's active effects.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005B2B30 XB1.2.1 ? PC1.2 0x005B28F0 PC1.1 0x005A4360 PC1.0 0x005A4680 XB1.0 ?.
    void BuildPg5List();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B1A40 XB1.2.1 0x82325C88 PC1.2 0x005B19F0 PC1.1 0x005A37F0 PC1.0 0x005A3A90 XB1.0 ?.
    void FilterFor(SInt32 aiID);

    Tile* pFocus; // 28. Name src: OR PDB
    Tile* pItemList; // 2C. Name src: OR PDB
    Tile* pScrollBar; // 30. Name src: OR PDB
    Tile* pScrollMarker; // 34. Name src: OR PDB
    BSSimpleList<SpellItem*> xSpellList; // 38. Name src: OR PDB
    Pg5List xPg5List;           // 40. Name src: OR PDB
    Tile* pLastFocus; // 48. Name src: OR PDB
    Tile* pEquipped; // 4C. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ScrollToEquipped()
    {
        if (pEquipped)
            pEquipped->ScrollToListItem();
    }
private:
    SInt32 iFilterFor; // 50. Name src: OR PDB
    SInt32 iBeginActive; // 54. Name src: OR PDB
    float fScrollOffset; // 58. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x005AA0E0 XB1.2.1 ? PC1.2 F0x005A9FA0 PC1.1 F0x0059C1C0 PC1.0 0x005A3550 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005B2430 XB1.2.1 0x823268E0 PC1.2 0x005B2300 PC1.1 0x005A3D70 PC1.0 0x005A4010 XB1.0 ?.
    static SInt32 SpellListCompareFn(SpellItem* apItem1, SpellItem* apItem2);
};

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION
// A spell or power on the player's own list, not one that comes with the race.
bool CanForgetSpell(SpellItem* apSpell);
// Takes it off the list and the quick keys. False if it can't be forgotten.
bool ForgetSpell(SpellItem* apSpell);
#endif

inline bool MagicMenu::IsWellFormedMenu()
{
    if (!pItemList || !pFocus || !pScrollBar || !pScrollMarker)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005B1F60 XB1.2.1 0x82327310 PC1.2 0x005B1E30 PC1.1 0x005A4180 PC1.0 0x005A44A0 XB1.0 ?.
inline SInt32 MagicMenu::GetClass()
{
    return 0x3FE;
}

#endif
