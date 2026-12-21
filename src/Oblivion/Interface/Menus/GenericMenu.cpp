// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/GenericMenu.cpp).
#include "OBSE/Hooks_MenuQue.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include <stdarg.h>
#include "TESShared/BSSimpleList.h"
#include "Types.h"

// GLOBAL PC1.2.1 0x00B3B2E0 XB1.2.1 ? PC1.2 0x00B3B2E0 PC1.1 0x00AFBFE0 PC1.0 0x00AE29E0 XB1.0 ?. Name src: OR PDB
float GenericMenu::pResults[21];

// GLOBAL PC1.2.1 0x00B3B334 XB1.2.1 ? PC1.2 0x00B3B334 PC1.1 0x00AFC034 PC1.0 0x00AE2A34 XB1.0 ?. Name src: OR PDB
BSSimpleList<GenericMenu::GenericQueueItem*> GenericMenu::pQueuedMenus;

// User trait values and the clicked button of the last generic menu. Names unknown.

// FUNCTION PC1.2.1 0x005A3BE0 XB1.2.1 ? PC1.2 0x005A3A90 PC1.1 0x00596260 PC1.0 0x00596460 XB1.0 ?.
GenericMenu::GenericMenu()
{
    fpResult = 0;
    for (int i = 0; i < 21; i++)
        GenericMenu::pResults[i] = 0;
}

// FUNCTION PC1.2.1 0x005A3C60 XB1.2.1 ? PC1.2 0x005A3B10 PC1.1 0x00596300 PC1.0 0x00596500 XB1.0 ?.
GenericMenu::~GenericMenu()
{
    InterfaceManager::Instance(false, true)->fpResult = fpResult;
}

// GLOBAL PC1.2.1 0x00B3B2D8 XB1.2.1 ? PC1.2 0x00B3B2D8 PC1.1 0x00AFBFD8 PC1.0 0x00AE29D8 XB1.0 ?. Name src: OR PDB
void* GenericMenu::pPointerReturn;

// GLOBAL PC1.2.1 0x00B3B2DC XB1.2.1 ? PC1.2 0x00B3B2DC PC1.1 0x00AFBFDC PC1.0 0x00AE29DC XB1.0 ?. Name src: OR PDB
SInt32 GenericMenu::iButtonClicked;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A3D00 XB1.2.1 ? PC1.2 0x005A3BB0 PC1.1 0x00596360 PC1.0 0x00596560 XB1.0 ?.
void GenericMenu::Close(SInt32 aiID)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eGenericMenu);
    if (ptile)
    {
        Menu* pme = ptile->GetMenu();
        if (pme)
        {
            if (aiID && InterfaceManager::Instance(false, true)->cLastMessageButtonClicked == -1)
                InterfaceManager::Instance(false, true)->cLastMessageButtonClicked = aiID;
            ptile->Set(0x1772, 2.0f);
            pme->StartFadeOut();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3D80 XB1.2.1 0x8230F730 PC1.2 0x005A3C30 PC1.1 0x005963E0 PC1.0 0x005965E0 XB1.0 ?.
void GenericMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID <= 0)
        return;
#ifdef VIBLIVION_OBSE
    if (!OBSEHooks::GenericMenuClicked(aiID))
        return;
#endif
    SInt32 pusers[21] = {
        0xFAE, 0xFAF, 0xFB0, 0xFB1, 0xFB2, 0xFB3, 0xFB4, 0xFB5, 0xFB6, 0xFB7, 0xFB8,
        0xFB9, 0xFBA, 0xFBB, 0xFBC, 0xFBD, 0xFBE, 0xFBF, 0xFC0, 0xFC1, 0xFC2,
    };
    for (SInt32 i = 0; i < 21; i++)
        GenericMenu::pResults[i] = this->pMenu->GetFloat(pusers[i]);
    GenericMenu::pPointerReturn = pPointer;
    GenericMenu::iButtonClicked = aiID;
    Close(aiID);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005A44E0 XB1.2.1 0x8230EDA8 PC1.2 0x005A4390 PC1.1 0x00596B40 PC1.0 0x00596D40 XB1.0 ?.
bool GenericMenu::Create(const char* axXMLFilename, void (*afpResult)(), bool abQueue, void* apPointer, Interface::enumParamType aeType, ...)
{
    va_list xlist;
    va_start(xlist, aeType);
    return Create(axXMLFilename, afpResult, abQueue, apPointer, aeType, (VaListPtr)&xlist);
}

// A queued generic menu: its text and the user trait values.
class GenericMenu::GenericQueueItem
{
public:
    GenericQueueItem();

    BSStringT<char> xXMLFilename;         // 00. Name src: OR PDB
    void (*fpResult)();             // 08. Name src: OR PDB
    SInt32 pTypeList[21];             // 0C. Name src: OR PDB
    Tile::Value pValueList[21];        // 60. Name src: OR PDB
    void* pPointer;                 // 2AC. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A4510 XB1.2.1 0x8230F578 PC1.2 0x005A43C0 PC1.1 0x00596B70 PC1.0 0x00596D70 XB1.0 ?.
bool GenericMenu::CheckQueue()
{
    if (GenericMenu::pQueuedMenus.IsEmpty()
        || (Interface::IsMenuIDVisible(Interface::eDialogMenu, 0) && ((Tile*)Tile::GetMenuByClass(Interface::eDialogMenu))->GetMenu()->xFadeState == Menu::FADE_SHOWN))
        return false;
    GenericQueueItem* pEntry = GenericMenu::pQueuedMenus.m_item;
    GenericMenu::pQueuedMenus.RemoveHead();
    Create(pEntry->xXMLFilename.String(), pEntry->fpResult, false, pEntry->pPointer, Interface::eVALUE,
        &pEntry->pValueList[0], &pEntry->pValueList[1], &pEntry->pValueList[2], &pEntry->pValueList[3], &pEntry->pValueList[4],
        &pEntry->pValueList[5], &pEntry->pValueList[6], &pEntry->pValueList[7], &pEntry->pValueList[8], &pEntry->pValueList[9],
        &pEntry->pValueList[10], &pEntry->pValueList[11], &pEntry->pValueList[12], &pEntry->pValueList[13], &pEntry->pValueList[14],
        &pEntry->pValueList[15], &pEntry->pValueList[16], &pEntry->pValueList[17], &pEntry->pValueList[18], &pEntry->pValueList[19],
        &pEntry->pValueList[20], 0);
    InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
    return true;
}


// FUNCTION PC1.2.1 0x005A3F40 XB1.2.1 ? PC1.2 0x005A3DF0 PC1.1 0x005965B0 PC1.0 0x005967B0 XB1.0 ?.
GenericMenu::GenericQueueItem::GenericQueueItem()
{
    fpResult = 0;
    for (int i = 0; i < 21; i++)
        pTypeList[i] = 3;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005A3FF0 XB1.2.1 0x8230EDE8 PC1.2 0x005A3EA0 PC1.1 0x00596650 PC1.0 0x00596850 XB1.0 ?.
bool GenericMenu::Create(const char* axXMLFilename, void (*afpResult)(), bool abQueue, void* apPointer, Interface::enumParamType aeType, VaListPtr axList)
{
    SInt32 pusers[21] = {
        0xFAE, 0xFAF, 0xFB0, 0xFB1, 0xFB2, 0xFB3, 0xFB4, 0xFB5, 0xFB6, 0xFB7, 0xFB8,
        0xFB9, 0xFBA, 0xFBB, 0xFBC, 0xFBD, 0xFBE, 0xFBF, 0xFC0, 0xFC1, 0xFC2 };
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eGenericMenu);
    if ((pold_menu_tile && pold_menu_tile->GetMenu() && aeType != Interface::eVALUE
            && (pold_menu_tile->GetMenu()->xFadeState == Menu::FADING_IN || pold_menu_tile->GetMenu()->xFadeState == Menu::FADE_SHOWN))
        || (Interface::IsMenuIDVisible(Interface::eDialogMenu, 0) && ((Tile*)Tile::GetMenuByClass(Interface::eDialogMenu))->GetMenu()->xFadeState == Menu::FADE_SHOWN))
    {
        GenericQueueItem* pqueue = new GenericQueueItem;
        pqueue->xXMLFilename.Set(axXMLFilename, 0);
        pqueue->fpResult = afpResult;
        pqueue->pPointer = apPointer;
        if (axList && aeType != Interface::eDONE)
        {
            UInt32 itype = aeType;
            UInt32 i = 0;
            do
            {
                pqueue->pTypeList[i] = itype;
                switch (itype)
                {
                case 0: pqueue->pValueList[i].Set((float)va_arg(*axList, SInt32)); break;
                case 1: pqueue->pValueList[i].Set(va_arg(*axList, float)); break;
                case 2: pqueue->pValueList[i].Set(va_arg(*axList, const char*)); break;
                }
                itype = va_arg(*axList, UInt32);
                i++;
            } while (itype != 3);
        }
        GenericMenu::pQueuedMenus.Append(pqueue);
        return true;
    }
    {
        if (pold_menu_tile)
            delete pold_menu_tile;
        InterfaceManager* pin = InterfaceManager::Instance(false, true);
        float ftop_depth = Tile::GetMaximumDepth();
        BSStringT<char> xpath;
        xpath.SPrintF("%s\\%s", "Data\\Menus\\Generic", axXMLFilename);
        Tile* ptile = pin->GetMenusRoot()->ReadFile(xpath.m_data);
        Menu* pmenu = ptile->GetMenu();
        if (!pmenu)
            return false;
        if (pmenu->GetClass() == 0x3F3)
        {
            pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
            GenericMenu* pme = dynamic_cast<GenericMenu*>(pmenu);
            if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
                ptile->Set(Tile::eDepth, ftop_depth);
            pme->fpResult = afpResult;
            pme->pPointer = apPointer;
            if (axList && aeType != Interface::eVALUE)
            {
                if (aeType != Interface::eDONE)
                {
                    SInt32* pTrait = pusers;
                    UInt32 itype = aeType;
                    do
                    {
                        if (itype == 0)
                        {
                            SInt32 iuser = va_arg(*axList, SInt32);
                            ptile->Set(*pTrait, (float)iuser);
                            pTrait++;
                        }
                        else if (itype == 1)
                        {
                            ptile->Set(*pTrait, va_arg(*axList, float));
                            pTrait++;
                        }
                        else if (itype == 2)
                        {
                            ptile->Set(*pTrait, va_arg(*axList, const char*));
                            pTrait++;
                        }
                        itype = va_arg(*axList, UInt32);
                    } while (itype != 3);
                }
            }
            else if (aeType == Interface::eVALUE)
            {
                Tile::Value* pvalue = va_arg(*axList, Tile::Value*);
                for (SInt32* pTrait = pusers; pvalue; pTrait++)
                {
                    if (pvalue->IsString())
                        ptile->Set(*pTrait, pvalue->xString.m_data);
                    else
                        ptile->Set(*pTrait, pvalue->GetFloat());
                    pvalue = va_arg(*axList, Tile::Value*);
                }
            }
            pmenu->PrepForVisibility(0);
            ptile->Set(Tile::eVisible, 2.0f);
            ptile->UpdateChildren(0);
            return true;
        }
        if (pmenu->GetMenuTile())
            delete pmenu;
        return false;
    }
}
