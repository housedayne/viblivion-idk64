// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/RepairMenu.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GamePlayFormulas.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/TESForm.h"
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;
class RepairItemAndIndex;

// An item stack listed in the repair menu. Only the members used so far are declared.
// Type location src: inferred.
// CLASS RepairItemAndIndex. Name src: EXE
class RepairItemAndIndex
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RepairItemAndIndex(ItemChange* apItem, SInt32 aiIndex) : pItem(apItem), iIndex(aiIndex) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~RepairItemAndIndex() { delete pItem; }

    ItemChange* pItem; // 00. Name src: OR PDB
    SInt32 iIndex; // 04. Name src: OR PDB
};

// FUNCTION PC1.2.1 0x005D1000 XB1.2.1 ? PC1.2 0x005D0E60 PC1.1 0x005C19E0 PC1.0 0x005C1DC0 XB1.0 ?.
RepairMenu::RepairMenu()
{
    pBackground = 0;
    pExitButton = 0;
    pRepairAllButton = 0;
    pFilterButton = 0;
    pHammerAmount = 0;
    iNumberHammers = 0;
    pVerticalScroll = 0;
    pFocus = 0;
    pScrollMarker = 0;
    pContentList = 0;
    pEnchantmentIcon = 0;
    pDeleteButton = 0;
    bBusy = 0;
    bFilter = 0;
    eCurrentMenu = REPAIR;
}

// FUNCTION PC1.2.1 0x005D0DD0 XB1.2.1 ? PC1.2 0x005D0C30 PC1.1 0x005C17C0 PC1.0 0x005C1BA0 XB1.0 ?.
RepairMenu::~RepairMenu()
{
    xList.Flush();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D02A0 XB1.2.1 0x8234FF50 PC1.2 0x005D0100 PC1.1 0x005C0DD0 PC1.0 0x005C1190 XB1.0 ?.
void RepairMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x1:
        pBackground = apTile;
        break;
    case 0x2:
        pExitButton = apTile;
        break;
    case 0x10:
        pRepairAllButton = apTile;
        break;
    case 0x11:
        pFilterButton = apTile;
        break;
    case 0x3:
        pHammerAmount = apTile;
        break;
    case 0x5:
        pVerticalScroll = apTile;
        break;
    case 0x6:
        pScrollMarker = apTile;
        break;
    case 0x8:
        pContentList = apTile;
        break;
    case 0x7:
        pFocus = apTile;
        break;
    case 0xB:
        pEnchantmentIcon = apTile;
        break;
    case 0xF:
        pDeleteButton = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D0490 XB1.2.1 0x82351A38 PC1.2 0x005D02F0 PC1.1 0x005C0EA0 PC1.0 0x005C1260 XB1.0 ?.
void RepairMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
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
// FUNCTION PC1.2.1 0x005D0370 XB1.2.1 ? PC1.2 0x005D01D0 PC1.1 0x005C11E0 PC1.0 0x005C15C0 XB1.0 ?.
void RepairMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    Interface::HideMagicPopupMenu();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005D0D30 XB1.2.1 ? PC1.2 F0x005D0B90 PC1.1 F0x005C1730 PC1.0 F0x005C1B80 XB1.0 ?.
// FUNCTION PC1.2.1 0x005D0D50 XB1.2.1 0x82353BA0 PC1.2 0x005D0BB0 PC1.1 0x005C1750 PC1.0 0x005C1AC0 XB1.0 ?.
void RepairMenu::RepairMenuList::Flush()
{
    while (m_uiCount)
    {
        NiTListItem<RepairItemAndIndex*>* node = (NiTListItem<RepairItemAndIndex*>*)m_pkHead;
        NiTListItem<RepairItemAndIndex*>* next = node->m_pkNext;
        m_pkHead = next;
        if (next)
            next->m_pkPrev = 0;
        else
            m_pkTail = 0;
        RepairItemAndIndex* element = node->m_element;
        DeleteItem(node);
        m_uiCount--;
        delete element;
    }
}

// Item tooltips. Names unknown.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D0560 XB1.2.1 0x82351BE0 PC1.2 0x005D03C0 PC1.1 0x005C0F70 PC1.0 0x005C1330 XB1.0 ?.
void RepairMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 0x33)
    {
        if (!apTarget || !pFocus)
            return;
#ifndef XENON
#ifdef VIBLIVION_SDL
        if (!PAD_UI())   // DoGamepadEvent played it
#endif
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
        ItemChange* pitem = pPlayer->GetInventoryItem((SInt32)apTarget->GetFloat(Tile::eUser11), 0);
        MagicItem* pmagic;
        if (pitem)
            pmagic = dynamic_cast<MagicItem*>((TESBoundObject*)pitem->GetContainerObject());
        else
            pmagic = 0;
        float fdepth = this->pMenu->GetRealDepth();
        InterfaceManager::Instance(false, true);
        Tile* pMenuTile = this->pMenu;
        float fbottom = (float)(InterfaceManager::GetScreenHeight() - pMenuTile->GetFloat(Tile::eUser12));
        if (eCurrentMenu != REPAIR && eCurrentMenu != REPAIR_BUY)
        {
            if (pmagic)
                Interface::ShowMagicPopupMenu(pmagic, GetMenuTile()->GetFloat(Tile::eUser2), apTarget->GetRealY(), fbottom, pitem, fdepth);
            else
            {
                UInt8 type = pitem->GetContainerObject()->GetFormType();
                if (type == 0x26 || type == 0x2A || type == 0x14 || type == 0x21)
                    Interface::ShowMagicPopupMenu(pitem, GetMenuTile()->GetFloat(Tile::eUser2), apTarget->GetRealY(), fbottom, fdepth);
            }
        }
        if (pitem)
            delete pitem;
    }
    else
        this->pFocus->Set(Tile::eVisible, 1.0f);
}

// Drags the scroll bar thumb with the cursor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005D0810 XB1.2.1 0x82352088 PC1.2 0x005D0670 PC1.1 0x005C11F0 PC1.0 0x005C15D0 XB1.0 ?.
void RepairMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID != 6)
        return;
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    float imax = pVerticalScroll->GetFloat(Tile::eUser2);
    float imin = this->pVerticalScroll->GetFloat(Tile::eUser1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, this->pVerticalScroll), 0.0), 1.0);
    this->pVerticalScroll->Set(Tile::eUser5, -1000000000.0f);
    this->pVerticalScroll->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5));
#else
    float fnew = SCROLL_MIN(SCROLL_MAX(SCROLL_POS(pim, this->pVerticalScroll), 0.0f), 1.0f);
    this->pVerticalScroll->Set(Tile::eUser5, -1000000000.0f);
    this->pVerticalScroll->Set(Tile::eUser5, (float)(SInt32)(float)((imax - imin) * fnew + imin + 0.5f));
#endif
    this->pVerticalScroll->Set(Tile::eUser5, 0.0f);
}

// GLOBAL PC1.2.1 0x00B38D20 XB1.2.1 ? PC1.2 0x00B38D20 PC1.1 0x00AF8050 PC1.0 0x00ADF0E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGold;
// GLOBAL PC1.2.1 0x00B38850 XB1.2.1 ? PC1.2 0x00B38850 PC1.1 0x00AF77A0 PC1.0 0x00ADEA48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmRepairAll;
// GLOBAL PC1.2.1 0x00B38CF0 XB1.2.1 0x82A73CBC PC1.2 0x00B38CF0 PC1.1 0x00AF78D8 PC1.0 0x00ADE800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOk;
// GLOBAL PC1.2.1 0x00B38DB0 XB1.2.1 ? PC1.2 0x00B38DB0 PC1.1 0x00AF7E5C PC1.0 0x00ADEED8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNotEnoughGold;
// GLOBAL PC1.2.1 0x00B38880 XB1.2.1 ? PC1.2 0x00B38880 PC1.1 0x00AF8490 PC1.0 0x00ADEDC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoRepairMagic;
// GLOBAL PC1.2.1 0x00B38860 XB1.2.1 ? PC1.2 0x00B38860 PC1.1 0x00AF7690 PC1.0 0x00ADEF58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoHammer;
// GLOBAL PC1.2.1 0x00B38840 XB1.2.1 ? PC1.2 0x00B38840 PC1.1 0x00AF7788 PC1.0 0x00ADF910 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmRepair;
// Repair hammer.
// Tile, cost and index of the pending repair.
// GLOBAL PC1.2.1 0x00B3B710 XB1.2.1 ? PC1.2 0x00B3B710 PC1.1 0x00AFCDE4 PC1.0 0x00AE37E4 XB1.0 ?. Name src: OR PDB
Tile* pRepairTileClicked;
// GLOBAL PC1.2.1 0x00B3B714 XB1.2.1 ? PC1.2 0x00B3B714 PC1.1 0x00AFCDE8 PC1.0 0x00AE37E8 XB1.0 ?. Name src: OR PDB
SInt32 iRepairGoldAmount;

// Text of a hotkey prompt.
UInt32 NextLastXDefault(UInt32 arg);
// Gold cost of a repair (TESShared/GamePlayFormulas.cpp).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D0BE0 XB1.2.1 0x82353A28 PC1.2 0x005D0A40 PC1.1 0x005C15F0 PC1.0 0x005C19D0 XB1.0 ?.
SInt32 RepairMenu::GetRepairAllGoldAmount()
{
    if (pPlayer)
    {
        NiTListItem<RepairItemAndIndex*>* piter = (NiTListItem<RepairItemAndIndex*>*)xList.m_pkHead;
        SInt32 iRepairTotal = 0;
        while (piter)
        {
            RepairItemAndIndex*& element = piter->m_element;
            piter = piter->m_pkNext;
            SInt32 iIndex = element->iIndex;
            ItemChange* pitem = pPlayer->GetInventoryItem(iIndex, false);
            if (pitem)
            {
                SInt32 type = pitem->GetContainerObject()->GetFormType();
                if ((type == 0x14 || type == 0x21) && pitem->GetItemHealth(true) < 100.0f)
                {
                    TESForm* pType = pitem->GetContainerObject();
                    SInt32 imaxhealth = TESHealthForm::GetFormHealth(pType);
                    pType = pitem->GetContainerObject();
                    SInt32 imaxvalue = TESValueForm::GetFormValue(pType);
                    SInt32 iamount = GamePlayFormulas::BuyRepair((float)imaxhealth, pitem->GetItemHealth(false), (float)imaxvalue);
                    if (iamount <= 1)
                        iamount = 1;
                    iRepairTotal += pitem->GetCount() * iamount;
                }
                delete pitem;
            }
        }
        return iRepairTotal;
    }
    return 0;
}

// GLOBAL PC1.2.1 0x00B3B718 XB1.2.1 ? PC1.2 0x00B3B718 PC1.1 0x00AFCDEC PC1.0 0x00AE37EC XB1.0 ?. Name src: OR PDB
SInt32 RepairMenu::iLastLine;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D22C0 XB1.2.1 0x82352628 PC1.2 0x005D2120 PC1.1 0x005C2C80 PC1.0 0x005C3060 XB1.0 ?.
void RepairMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (bBusy)
        return;
    switch (aiID)
    {
    case 2:
        InterfaceManager::PlayMenuSound(MENU_SOUND_CANCEL);
        Close();
        break;
    case 15:
        if (eCurrentMenu == ALCHEMY_SELECT)
            SelectIngredient(0, true);
        break;
    case 17:
        bFilter = !bFilter;
        if (pFilterButton->GetFloat(Tile::eUser3) == 2.0f)
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        UpdateList(true);
        break;
    case 16:
    {
        SInt32 cost = GetRepairAllGoldAmount();
        if (cost > 0)
        {
            if (pPlayer->GetGoldAmount() >= cost)
            {
                char buffer[300];
                pRepairTileClicked = apTarget;
                iRepairGoldAmount = cost;
                sprintf(buffer, "%s %d %s?", sConfirmRepairAll.String(), cost, sGold.String());
                Interface::CreateMessageMenu(buffer, RepairAll, 1, sYes.String(), sNo.String(), (const char*)0);
                this->bBusy = 1;
            }
            else
                Interface::CreateMessageMenu(sNotEnoughGold.String(), 0, 1, sOk.String(), (const char*)0);
        }
        break;
    }
    }
    InventoryChanges* pchange = pPlayer->GetExtra()->GetContainerChanges();
    if ((SInt32)aiID < 0x33)
        return;
    RepairMenu::iLastLine = (SInt32)apTarget->GetFloat(Tile::eListIndex);
    ItemChange* pitem = pPlayer->GetInventoryItem((SInt32)apTarget->GetFloat(Tile::eUser11), 0);
    SInt32 iLevel = pPlayer->GetSkillLevel(ActorValue::ARMORER);
    bool full = false;
    bool done = true;
    if (!pitem)
        return;
    switch (this->eCurrentMenu)
    {
    case REPAIR:
    {
        if (apTarget->GetFloat(Tile::eUser0) == 2.0f)
        {
            Interface::CreateMessageMenu(sNoRepairMagic.String(), 0, 1, sOk.String(), (const char*)0);
            break;
        }
        if (iNumberHammers > 0)
        {
            SInt32 iamount = GamePlayFormulas::RepairItem(pPlayer->GetActorValue((ActorValue::Index)ActorValue::ARMORER), pPlayer->GetActorValue(ActorValue::STRENGTH), 1.0f);
            SInt32 count = 0;
            if (pitem->pExtraObjectList && pitem->pExtraObjectList->m_item)
                count = (SInt16)pitem->pExtraObjectList->m_item->GetCount();
            if (pitem->pExtraObjectList && pitem->pExtraObjectList->m_item && pitem->IsFirstExtraLeveledCreature())
                pitem->pExtraObjectList->m_item->RemoveCannotWearExtra();
            SInt32 imaxhealth = TESHealthForm::GetFormHealth(pitem->GetContainerObject());
            TESBoundObject* pobject = pitem->GetContainerObject();
            ExtraDataList* list;
            if (!pitem->pExtraObjectList || !(list = pitem->pExtraObjectList->m_item))
            {
                list = new ExtraDataList();
                if (!pitem->pExtraObjectList)
                    pitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                pitem->SetCountDelta(0);
                pitem->pExtraObjectList->AddHead(list);
                done = false;
            }
            ItemChange* ptempitem = pchange->GetObjectInList(pobject, true, 0);
            if (ptempitem)
            {
                ExtraDataList* repaired;
                if (list->GetCount() == 1)
                    repaired = list;
                else
                {
                    repaired = new ExtraDataList();
                    repaired->CopyList(pitem->pExtraObjectList->m_item);
                    repaired->SetCount(1);
                }
                if (done && list->GetCount() > 1)
                    list->SetCount(count - 1);
                SInt32 iCurrentHealth = (SInt32)repaired->GetHealth();
                if (iCurrentHealth == -1)
                    iCurrentHealth = imaxhealth;
                SInt32 newHealth = iCurrentHealth + iamount;
                float imaxvalue;
                if (!(imaxhealth > newHealth))
                {
                    if (iLevel >= 3)
                    {
                        float capped = (float)newHealth;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        double cap = imaxhealth * 1.25f;
#else
                        double cap = imaxhealth * 1.25;
#endif
                        if (capped < cap)
                            imaxvalue = capped;
                        else
                            imaxvalue = (float)cap;
                    }
                    else
                        imaxvalue = (float)imaxhealth;
                }
                else
                    imaxvalue = (float)newHealth;
                repaired->SetHealth(imaxvalue);
                if (GamePlayFormulas::BreakHammer(pPlayer->GetActorValue((ActorValue::Index)ActorValue::ARMORER), pPlayer->GetActorValue(ActorValue::LUCK)))
                {
                    this->iNumberHammers--;
                    InterfaceManager::PlayMenuSound(MENU_SOUND_HAMMER_BREAK);
                    pPlayer->RemoveItem((TESBoundObject*)pRepairHammer, 0, 1, 0, 0, 0, 0, 0, 1, 1);
                    if (this->iNumberHammers <= 0)
                        QuickKeysMenu::CheckForItemsGone();
                    pHammerAmount->Set(Tile::eUser0, (float)this->iNumberHammers);
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (pitem->GetItemHealth(true) >= 100.0f)
#else
                if (pitem->GetItemHealth(true) >= 100.0)
#endif
                    full = true;
                if (repaired)
                {
                    bool bMerged = false;
                    BSSimpleList<ExtraDataList*>* plistextra;
                    for (plistextra = ptempitem->pExtraObjectList; plistextra; plistextra = plistextra->m_pkNext)
                    {
                        ExtraDataList* other = plistextra->m_item;
                        if (!other)
                            break;
                        if (!other->CompareList(repaired))
                        {
                            if (other != repaired)
                            {
                                other->SetCount(other->GetCount() + 1);
                                plistextra->Remove(repaired);
                            }
                            done = true;
                            if (iamount > imaxhealth - iCurrentHealth)
                                full = true;
                            bMerged = true;
                            break;
                        }
                    }
                    if (!bMerged)
                    {
                        if (!ptempitem->pExtraObjectList)
                            ptempitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>;
                        ptempitem->pExtraObjectList->AddHead(repaired);
                        done = true;
                    }
                }
                if (!done)
                {
                    pchange->AddChangeItem(pitem, true);
                    InterfaceManager::Instance(false, true);
                    apTarget->Set(0xFF0, NextLastXDefault(1));
                }
                else
                    InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(0, 0xFDD, 0);
                pPlayer->UseSkill(ActorValue::ARMORER, SA_REPAIR, 0.0f);
                pPlayer->ResetArmorRating();
                UpdateList(full);
                PlayRepairSound();
            }
            if (!done)
                return;
            delete pitem;
            return;
        }
        Interface::CreateMessageMenu(sNoHammer.String(), 0, 1, sOk.String(), (const char*)0);
        break;
    }
    case REPAIR_BUY:
    {
        char buffer[300];
        SInt32 imaxhealth = TESHealthForm::GetFormHealth(pitem->GetContainerObject());
        SInt32 imaxvalue = TESValueForm::GetFormValue(pitem->GetContainerObject());
        SInt32 cost = GamePlayFormulas::BuyRepair((float)imaxhealth, pitem->GetItemHealth(false), (float)imaxvalue);
        if (cost <= 1)
            cost = 1;
        if (pPlayer->GetGoldAmount() >= cost)
        {
            pRepairTileClicked = apTarget;
            iRepairGoldAmount = cost;
            sprintf(buffer, "%s %d %s?", sConfirmRepair.String(), cost, sGold.String());
            Interface::CreateMessageMenu(buffer, DoAction, 1, sYes.String(), sNo.String(), (const char*)0);
            this->bBusy = 1;
        }
        else
            Interface::CreateMessageMenu(sNotEnoughGold.String(), 0, 1, sOk.String(), (const char*)0);
        pFocus->Set(Tile::eVisible, 1.0f);
        break;
    }
    case ALCHEMY_SELECT:
        if (apTarget->GetFloat(Tile::eUser12) == 1.0f)
        {
            SelectIngredient(pitem, true);
            pPlayer->PlayPickUpSound(pitem->GetContainerObject(), 1, 0);
        }
        return;
    case ENCHANTMENT_SELECT:
    {
        Tile* pEnchant = (Tile*)Tile::GetMenuByClass(Interface::eEnchantmentMenu);
        EnchantmentMenu* pech;
        if (!pEnchant || !(pech = (EnchantmentMenu*)pEnchant->GetMenu()))
        {
            this->pFocus->Set(Tile::eVisible, 1.0f);
            break;
        }
        ItemChange* current = (ItemChange*)pech->pItemEnchant;
        if (current)
        {
            UInt8 newType = pitem->GetContainerObject()->GetFormType();
            if (!((newType == 0x22 || newType == 0x21)
                    && (current->GetContainerObject()->GetFormType() == AMMO_ID || current->GetContainerObject()->GetFormType() == WEAP_ID))
                && !((newType == 0x14 || newType == 0x16)
                    && (current->GetContainerObject()->GetFormType() == ARMO_ID || current->GetContainerObject()->GetFormType() == CLOT_ID))
                && (newType == 0x22 || newType == 0x21 || newType == 0x14 || newType == 0x16
                || current->GetContainerObject()->GetFormType() == AMMO_ID || current->GetContainerObject()->GetFormType() == WEAP_ID
                || current->GetContainerObject()->GetFormType() == ARMO_ID || current->GetContainerObject()->GetFormType() == CLOT_ID))
                pech->pEnchantment->RemoveAllEffects();
        }
        pech->pEnchantment->data.eCastingType = (MagicSystem::CastingType)((pitem->GetContainerObject()->GetFormType() != WEAP_ID) + 2);
        if (pech->pItemEnchant)
            delete (ItemChange*)pech->pItemEnchant;
        pech->pItemEnchant = (ItemChange*)pitem;
        pech->UpdateKnownEffects();
        pech->UpdateAddedEffects();
        pPlayer->PlayPickUpSound(pitem->GetContainerObject(), 1, 0);
        Close();
        return;
    }
    case SIGILSTONE_SELECT:
    {
        Tile* pSigil = (Tile*)Tile::GetMenuByClass(Interface::eSigilStoneMenu);
        SigilStoneMenu* pech;
        if (!pSigil || !(pech = (SigilStoneMenu*)pSigil->GetMenu()))
        {
            this->pFocus->Set(Tile::eVisible, 1.0f);
            break;
        }
        if (pech->pItemEnchant)
            delete pech->pItemEnchant;
        pech->pItemEnchant = pitem;
        pPlayer->PlayPickUpSound(pitem->GetContainerObject(), 1, 0);
        Close();
        return;
    }
    case SOULGEM_SELECT:
    {
        Tile* pEnchant = (Tile*)Tile::GetMenuByClass(Interface::eEnchantmentMenu);
        EnchantmentMenu* pech;
        if (!pEnchant || !(pech = (EnchantmentMenu*)pEnchant->GetMenu()))
        {
            this->pFocus->Set(Tile::eVisible, 1.0f);
            break;
        }
        if (pech->pSoulGem)
            delete (ItemChange*)pech->pSoulGem;
        pech->pSoulGem = (ItemChange*)pitem;
        pech->UpdateKnownEffects();
        pech->UpdateAddedEffects();
        pPlayer->PlayPickUpSound(pitem->GetContainerObject(), 1, 0);
        Close();
        return;
    }
    default:
        this->pFocus->Set(Tile::eVisible, 1.0f);
        break;
    }
    delete pitem;
}

// FUNCTION PC1.2.1 0x005D0390 XB1.2.1 0x82353CD0 PC1.2 0x005D01F0 PC1.1 0x005C1570 PC1.0 0x005C1950 XB1.0 ?.

// FUNCTION PC1.2.1 0x005D0D30 XB1.2.1 0x82353D28 PC1.2 0x005D0B90 PC1.1 0x005C1730 PC1.0 0x005C1B80 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D0E50 XB1.2.1 0x82351860 PC1.2 0x005D0CB0 PC1.1 0x005C1850 PC1.0 0x005C1C30 XB1.0 ?.
Tile* RepairMenu::InsertItem(const char* apIcon, const char* apName, SInt32 aiType, SInt32 aiY, SInt32 aiID)
{
    char pname[256];
    BSStringT<char> xicon_normal(apIcon);
    BSStringT<char> xtemplate_name(eCurrentMenu == REPAIR_BUY ? "rep_buy_item_template" : "rep_item_template");
    Tile* pnew = RenderTemplate(pContentList, xtemplate_name.m_data, 0);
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
        pnew->Set(Tile::eUser6, xicon_normal.m_data);
        pnew->Set(Tile::eUser9, (float)aiType);
        pnew->Set(Tile::eListIndex, (float)aiY);
        pnew->Set(Tile::eID, (float)aiID);
        pLastTile = (Tile*)pnew;
    }
    return pnew;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D03B0 XB1.2.1 0x8234FDF8 PC1.2 0x005D0210 PC1.1 0x005C0D00 PC1.0 0x005C10C0 XB1.0 ?.
void RepairMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eRepairMenu);
    if (tile)
    {
        RepairMenu* menu = (RepairMenu*)tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            if (menu->eCurrentMenu == REPAIR_BUY)
                appMain->GetAudioManager()->KillAllVoices();
            menu->StartFadeOut();
            if (menu->eCurrentMenu == REPAIR)
            {
                if (Interface::GetTopMenuID() == 1)
                {
                    Interface::ShowMenus();
                    Interface::HideMagicPopupMenu();
                    Interface::CloseMagicPopupMenu();
                    return;
                }
            }
            else
            {
                Tile* dialogTile = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
                if (dialogTile)
                {
                    DialogMenu* dialog = (DialogMenu*)dialogTile->GetMenu();
                    dialogTile->UpdateChildren(false);
                    dialogTile->Set(Tile::eVisible, 2.0f);
                    InventoryMenu::UpdateList();
                    dialog->bServiceMenu = true;
                    dialog->SayRepairRechargeGoodBye(0);
                }
            }
            Interface::HideMagicPopupMenu();
            Interface::CloseMagicPopupMenu();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D1E50 XB1.2.1 0x82353428 PC1.2 0x005D1CB0 PC1.1 0x005C2820 PC1.0 0x005C2C00 XB1.0 ?.
void RepairMenu::DoAction()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eRepairMenu);
    RepairMenu* pMenu = dynamic_cast<RepairMenu*>(pTile ? pTile->GetMenu() : 0);
    if (!pMenu)
        return;
    if (Interface::GetMessageMenuResult() == 1)
    {
        SInt32 iIndex = (SInt32)pRepairTileClicked->GetFloat(Tile::eUser11);
        ItemChange* pItem = pPlayer->GetInventoryItem(iIndex, false);
        if (pItem)
        {
            SInt32 iHealth = TESHealthForm::GetFormHealth(pItem->GetContainerObject());
            SInt32 iCost = iRepairGoldAmount;
            InventoryChanges* pGoldChanges = pPlayer->GetExtra()->GetContainerChanges();
            pGoldChanges->RemoveGold(pPlayer, iCost, 0);
            pMenu->pHammerAmount->Set(Tile::eUser0, (float)pPlayer->GetGoldAmount());
            InventoryChanges* pChanges = pPlayer->GetExtra()->GetContainerChanges();
            SInt32 iCount = pItem->pExtraObjectList->m_item->GetCount();
            if (iCount > 1)
                pItem->pExtraObjectList->m_item->SetCount(iCount - 1);
            else
            {
                BSSimpleList<ExtraDataList*>* pList = pItem->pExtraObjectList;
                ExtraDataList* pExtra = 0;
                if (pList)
                    pExtra = pList->m_item;
                pItem->SetItemHealth((float)iHealth, pChanges, pExtra, true);
            }
            delete pItem;
            pMenu->pFocus->Set(Tile::eVisible, 1.0f);
        }
        pPlayer->ResetArmorRating();
        pMenu->PlayRepairSound();
        pMenu->UpdateList(true);
    }
    pMenu->bBusy = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline TESBoundObject* RepairMenu_GetItemType(ItemChange* apItem)
{
    if (apItem)
        return apItem->GetContainerObject();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D1FC0 XB1.2.1 0x823536A8 PC1.2 0x005D1E20 PC1.1 0x005C2990 PC1.0 0x005C2D70 XB1.0 ?.
void RepairMenu::RepairAll()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eRepairMenu);
    if (tile)
    {
        RepairMenu* menu = (RepairMenu*)tile->GetMenu();
        if (menu)
        {
            if (Interface::GetMessageMenuResult() == 1)
            {
                InventoryChanges* changes = pPlayer->GetExtra()->GetContainerChanges();
                changes->RemoveAllHealth();
                changes->RemoveGold(pPlayer, iRepairGoldAmount, 0);
                menu->pHammerAmount->Set(Tile::eUser0, (float)pPlayer->GetGoldAmount());
                pPlayer->ResetArmorRating();
                menu->PlayRepairSound();
                menu->UpdateList(true);
            }
            menu->bBusy = 0;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D0A20 XB1.2.1 0x823537C0 PC1.2 0x005D0880 PC1.1 0x005C1410 PC1.0 0x005C17F0 XB1.0 ?.
void RepairMenu::SelectIngredient(ItemChange* apItem, bool abFullUpdate)
{
    Tile* pAlchemy = (Tile*)Tile::GetMenuByClass(Interface::eAlchemyMenu);
    if (!pAlchemy)
        return;
    AlchemyMenu* palc = dynamic_cast<AlchemyMenu*>(pAlchemy->GetMenu());
    if (palc)
    {
        TESBoundObject* pingr[4];
        pingr[0] = RepairMenu_GetItemType(palc->pIngredientItem[0]);
        pingr[1] = RepairMenu_GetItemType(palc->pIngredientItem[1]);
        pingr[2] = RepairMenu_GetItemType(palc->pIngredientItem[2]);
        pingr[3] = RepairMenu_GetItemType(palc->pIngredientItem[3]);
        SInt32 i = 1;
        if (apItem)
        {
            SInt32 iorigslot = AlchemyMenu::iSlot;
            TESBoundObject** ppType = pingr;
            bool bFound = false;
            do
            {
                if (i > 4)
                    break;
                if (i != (SInt32)iorigslot && *ppType == apItem->GetContainerObject())
                {
                    AlchemyMenu::iSlot = i;
                    SelectIngredient(0, false);
                    AlchemyMenu::iSlot = iorigslot;
                    bFound = true;
                }
                else
                {
                    i++;
                    ppType++;
                }
            } while (!bFound);
            apItem->SetCountDelta(pPlayer->GetExtra()->GetContainerChanges()->GetObjectCount(apItem->GetContainerObject()));
        }
        ItemChange* pOld = palc->pIngredientItem[AlchemyMenu::iSlot];
        if (pOld)
            delete pOld;
        palc->pIngredientItem[AlchemyMenu::iSlot] = apItem;
        InterfaceManager::PlayMenuSound(MENU_SOUND_INGREDIENT_SELECTED);
        palc->UpdateIngredient(abFullUpdate);
    }
    Close();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005D0B80 XB1.2.1 0x82353988 PC1.2 0x005D09E0 PC1.1 0x005C1590 PC1.0 0x005C1970 XB1.0 ?.
void RepairMenu::PlayRepairSound()
{
    TESSound* psound = pDataHandler->GetSound("UIArmorWeaponRepair");
    if (psound)
    {
        UInt32 uiSoundID = psound->GetFormID();
        TESGameSoundHandle* psoundHandle = appMain->GetAudioManager()->GetSoundHandle(uiSoundID, 0x21, 0);
        if (psoundHandle)
        {
            if (!psoundHandle->IsPlaying())
                psoundHandle->Play(false);
            delete psoundHandle;
        }
    }
}

// FUNCTION PC1.2.1 0x005D0CD0 XB1.2.1 ? PC1.2 0x005D0B30 PC1.1 0x005C16E0 PC1.0 0x005C1B30 XB1.0 ?.
NiTPointerListBase<DFALL<RepairItemAndIndex*>, RepairItemAndIndex*>::~NiTPointerListBase()
{
    FreeAllNodes();
}


// Repair cost of an item.
// Row of the item that keeps the focus.
// GLOBAL PC1.2.1 0x00B38898 XB1.2.1 ? PC1.2 0x00B38898 PC1.1 0x00AF85A8 PC1.0 0x00ADF648 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFilter;
// GLOBAL PC1.2.1 0x00B388A0 XB1.2.1 ? PC1.2 0x00B388A0 PC1.1 0x00AF7F08 PC1.0 0x00ADECB8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sViewAll;

typedef NiTListItem<RepairItemAndIndex*> RIItem;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListBase<DFALL<RepairItemAndIndex*>, RepairItemAndIndex*>::AddNodeTail(NiTListItem<RepairItemAndIndex*>* pkNode)
{
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = (RIItem*)m_pkTail;
    if (m_pkTail)
        ((RIItem*)m_pkTail)->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    m_pkTail = pkNode;
    m_uiCount++;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline RepairItemAndIndex*& NiTPointerListBase<DFALL<RepairItemAndIndex*>, RepairItemAndIndex*>::GetPrev(void*& pos) const
{
    RepairItemAndIndex** element = &((RIItem*)pos)->m_element;
    pos = ((RIItem*)pos)->m_pkPrev;
    return *element;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline RepairItemAndIndex*& NiTPointerListBase<DFALL<RepairItemAndIndex*>, RepairItemAndIndex*>::GetNext(void*& pos) const
{
    RepairItemAndIndex** element = &((RIItem*)pos)->m_element;
    pos = ((RIItem*)pos)->m_pkNext;
    return *element;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTPointerListBase<DFALL<RepairItemAndIndex*>, RepairItemAndIndex*>::AddTail(RepairItemAndIndex* const& element)
{
    RIItem* pkNode = (RIItem*)NewItem();
    pkNode->m_element = element;
    AddNodeTail(pkNode);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D1080 XB1.2.1 0x82350010 PC1.2 0x005D0EE0 PC1.1 0x005C1A60 PC1.0 0x005C1E40 XB1.0 ?.
void RepairMenu::UpdateList(bool abClearFocus)
{
    if (!pPlayer)
        return;
    Tile* plisting = pContentList;
    SInt32 iInventoryCount = pPlayer->GetInventoryCount(false);
    AlchemyMenu* palc = dynamic_cast<AlchemyMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eAlchemyMenu))->GetMenu());
    SInt32 iLevel = pPlayer->GetSkillLevel(ActorValue::ARMORER);
    SInt32 imaxvalue = iLevel >= 3 ? 125 : 100;
    bool bExpert = iLevel >= 2;
    xList.Flush();
    for (SInt32 i = 0; i < iInventoryCount; i++)
    {
        ItemChange* pitem = pPlayer->GetInventoryItem(i, false);
        TESForm* pForm = 0;
        if (pitem)
        {
            pForm = pitem->GetItemChangeObject();
            if (!pitem->ShouldDisplayItem(pPlayer, false, true, true, false) || TESContainer::IsGold(pitem->GetItemChangeObject()))
            {
                delete pitem;
                pitem = 0;
            }
        }
        if (pitem && eCurrentMenu == ALCHEMY_SELECT)
        {
            // Ingredients; with the filter on, only those sharing an effect with the chosen ones.
            if (pForm->GetFormType() != INGR_ID || !palc || pForm->GetQuestObject())
            {
                delete pitem;
                pitem = 0;
            }
            else
            {
                BSSimpleList<EffectItem*>* plist = &palc->selectedItemEffects;
                if (bFilter && !plist->IsEmpty())
                {
                    bool bFound = false;
                    SInt32 iEffects = MagicSystem::GetWortcraftEffectCount(pPlayer->GetBaseActorValue(ActorValue::ALCHEMY));
                    for (SInt32 j = 0; !bFound && j < iEffects; j++)
                    {
                        for (BSSimpleList<EffectItem*>* pNode = plist; !bFound && pNode; pNode = pNode->m_pkNext)
                        {
                            EffectItemList* pEffects = static_cast<IngredientItem*>(pForm);
                            if (pEffects->GetEffectItem(j)
                                && ((EffectItem*)pNode->GetItem())->MatchesEffect(pEffects->GetEffectItem(j)))
                                bFound = true;
                        }
                    }
                    if (!bFound)
                    {
                        delete pitem;
                        pitem = 0;
                    }
                }
            }
        }
        else if (pitem && this->eCurrentMenu == ENCHANTMENT_SELECT)
        {
            // Unenchanted weapons, armour and clothing.
            bool bWear = pitem->pExtraObjectList && pitem->pExtraObjectList->GetItem()
                ? pitem->IsFirstExtraLeveledCreature() : false;
            UInt8 itype = pForm->GetFormType();
            if ((itype != 0x21 && itype != 0x16 && itype != 0x14) || pForm->GetQuestObject())
            {
                delete pitem;
                pitem = 0;
            }
            else
            {
                TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>(pForm);
                if ((pEnchantable && pEnchantable->GetFormEnchanting()) || bWear)
                {
                    delete pitem;
                    pitem = 0;
                }
            }
        }
        else if (pitem && eCurrentMenu == SIGILSTONE_SELECT)
        {
            // Sigil stone targets.
            bool bWeap = false;
            bool bArmor = false;
            SigilStoneMenu* pStone = dynamic_cast<SigilStoneMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eSigilStoneMenu))->GetMenu());
            if (pStone)
            {
                if (pStone->StoneHasTouchEnchantment())
                    bWeap = true;
                if (pStone->StoneHasSelfEnchantment())
                    bArmor = true;
                UInt8 itype = pForm->GetFormType();
                if (!((bWeap && itype == 0x21) || (bArmor && (itype == 0x16 || itype == 0x14)))
                    || TESEnchantableForm::GetFormEnchanting(pForm)
                    || (pitem->pExtraObjectList && pitem->pExtraObjectList->GetItem()
                        && pitem->IsFirstExtraLeveledCreature() == true))
                {
                    delete pitem;
                    pitem = 0;
                }
                if (pForm->GetQuestObject())
                {
                    delete pitem;
                    pitem = 0;
                }
            }
        }
        else if (pitem && eCurrentMenu == SOULGEM_SELECT)
        {
            if (!pitem->GetSoul())
            {
                delete pitem;
                pitem = 0;
            }
        }
        else if (eCurrentMenu == REPAIR_BUY)
        {
            // Damaged weapons and armour.
            if (pitem)
            {
                UInt8 itype = pForm->GetFormType();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if ((itype != 0x14 && itype != 0x21) || pitem->GetItemHealth(true) >= 100.0f)
#else
                if ((itype != 0x14 && itype != 0x21) || pitem->GetItemHealth(true) >= 100.0)
#endif
                {
                    delete pitem;
                    pitem = 0;
                }
            }
        }
        else if (eCurrentMenu == REPAIR)
        {
            // Weapons and armour below the armorer's limit.
            if (pitem)
            {
                UInt8 itype = pForm->GetFormType();
                if ((itype != 0x14 && itype != 0x21) || pitem->GetItemHealth(true) >= imaxvalue)
                {
                    delete pitem;
                    pitem = 0;
                }
            }
        }
        void* pNode = xList.m_pkHead;
        SInt32 iCategory = 0;
        if (pitem)
            iCategory = pitem->GetTypeforMenu();
        bool bgroupLikeItems = eCurrentMenu == ALCHEMY_SELECT || eCurrentMenu == SIGILSTONE_SELECT || eCurrentMenu == SOULGEM_SELECT;
        bool bPlaced = false;
        RepairMenuList* pEntries = &this->xList;
        while (pNode && pitem)
        {
            NiTListItem<RepairItemAndIndex*>* pAt = (NiTListItem<RepairItemAndIndex*>*)pNode;
            RepairItemAndIndex* pOtherEntry = xList.GetNext(pNode);
            ItemChange* psorted = pOtherEntry->pItem;
            SInt32 iOtherCategory = psorted->GetTypeforMenu();
            if (bgroupLikeItems && psorted->pContainerObj == pitem->pContainerObj)
            {
                // Another stack of the same form adds to the listed one.
                psorted->SetCountDelta(psorted->GetCount() + pitem->GetCount());
                bPlaced = true;
                break;
            }
            if (iOtherCategory < iCategory || (iOtherCategory == iCategory
                && _mbsicmp((const unsigned char*)psorted->GetFullName(),
                    (const unsigned char*)pitem->GetFullName()) <= 0))
            {
                RepairItemAndIndex* xII = new RepairItemAndIndex(pitem, i);
                NiTListItem<RepairItemAndIndex*>* pNewTile = (NiTListItem<RepairItemAndIndex*>*)pEntries->NewItem();
                pNewTile->m_element = xII;
                pNewTile->m_pkNext = pAt;
                pNewTile->m_pkPrev = pAt->m_pkPrev;
                if (pAt->m_pkPrev)
                    pAt->m_pkPrev->m_pkNext = pNewTile;
                else
                    pEntries->m_pkHead = pNewTile;
                pAt->m_pkPrev = pNewTile;
                pEntries->m_uiCount++;
                bPlaced = true;
                break;
            }
        }
        if (!bPlaced && pitem)
            xList.AddTail(new RepairItemAndIndex(pitem, i));
    }
    for (NiTListItem<Tile*>* xelem_vis = plisting->xChildren.m_pkHead; xelem_vis;)
    {
        Tile* pTempTile = plisting->xChildren.GetNext(xelem_vis);
        if (pTempTile->GetValue(Tile::eUser10))
            pTempTile->Set(Tile::eListIndex, -99.0f);
    }
    SInt32 iposy = 0;
    UInt32 uiLastCategory = 0;
    char picon[0x104];
    for (void* xelem = xList.m_pkTail; xelem;)
    {
        RepairItemAndIndex* xII = xList.GetPrev(xelem);
        ItemChange* pitem = xII->pItem;
        SInt32 iindex = xII->iIndex;
        UInt32 uiCategory = pitem->GetTypeforMenu();
        if (uiCategory != uiLastCategory)
            uiLastCategory = uiCategory;
        sprintf(picon, "%s\\%s", "Icons", pitem->GetIconOne(pPlayer));
        Tile* pelem;
        bool bFound = false;
        for (NiTListItem<Tile*>* pChild = plisting->xChildren.m_pkHead; pChild;)
        {
            Tile* pTempTile = plisting->xChildren.GetNext(pChild);
            if (pTempTile->GetString(Tile::eUser1) && xII->pItem->GetFullName() && pTempTile->GetFloat(Tile::eListIndex) == -99.0f
                && !_mbscmp((const unsigned char*)pTempTile->GetString(Tile::eUser1), (const unsigned char*)pitem->GetFullName()))
            {
                pelem = pTempTile;
                bFound = true;
                break;
            }
        }
        if (bFound)
        {
            SInt32 iCondition;
            if (eCurrentMenu == REPAIR_BUY)
            {
                SInt32 imaxvalue = TESHealthForm::GetFormHealth(pitem->GetContainerObject());
                iCondition = GamePlayFormulas::BuyRepair((float)imaxvalue, pitem->GetItemHealth(false), (float)TESValueForm::GetFormValue(pitem->GetContainerObject()));
                if (iCondition <= 1)
                    iCondition = 1;
            }
            else
                iCondition = 1;
            BSStringT<char> stramount;
            stramount.SPrintF("%d", iCondition);
            pelem->Set(Tile::eUser1, pitem->GetFullName());
            pelem->Set(Tile::eUser2, stramount.m_data);
            pelem->Set(Tile::eUser3, pitem->GetValueforMenu(2, 1, 0, 0, 0));
            pelem->Set(Tile::eUser4, pitem->GetValueforMenu(3, 1, 0, 0, 0));
            pelem->Set(Tile::eUser5, pitem->GetValueforMenu(4, 1, 0, 0, 0));
            pelem->Set(Tile::eUser6, picon);
            pelem->Set(Tile::eUser7, pitem->GetValueforMenu(0, 1, 0, 0, 0));
            pelem->Set(Tile::eUser9, (float)(SInt32)uiCategory);
            pelem->Set(Tile::eUser10, (float)((pitem->GetWorn(false) != 0) + 1));
            pelem->Set(Tile::eUser11, (float)iindex);
            pelem->Set(Tile::eUser12, (float)(palc && palc->IsSelected(pitem) ? 2 : 1));
            pelem->Set(Tile::eListIndex, (float)iposy);
            if (iposy == RepairMenu::iLastLine)
            {
                InterfaceManager::Instance(false, true);
                pelem->Set(Tile::eXDefault, (float)InterfaceManager::Instance(false, true)->GetLastXDefault(1));
            }
            if (eCurrentMenu == REPAIR)
            {
                TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>((TESForm*)pitem->GetItemChangeObject());
                if (pEnchantable && pEnchantable->GetFormEnchanting())
                    pelem->Set(Tile::eUser0, (float)(bExpert ? 1 : 2));
            }
            pelem->GetParent()->xChildren.Remove(pelem);
            pelem->GetParent()->xChildren.AddHead(pelem);
        }
        else
        {
            SInt32 iCondition;
            if (eCurrentMenu == REPAIR_BUY)
            {
                SInt32 imaxvalue = TESHealthForm::GetFormHealth(pitem->GetContainerObject());
                iCondition = GamePlayFormulas::BuyRepair((float)imaxvalue, pitem->GetItemHealth(false), (float)TESValueForm::GetFormValue(pitem->GetContainerObject()));
                if (iCondition <= 1)
                    iCondition = 1;
            }
            else
                iCondition = 1;
            Tile* pnew = InsertItem(picon, pitem->GetFullName(), pitem->GetTypeforMenu(), iposy, iposy + 0x33);
            BSStringT<char> stramount;
            stramount.SPrintF("%d", iCondition);
            pnew->Set(Tile::eUser2, stramount.m_data);
            pnew->Set(Tile::eUser3, pitem->GetValueforMenu(2, 1, 0, 0, 0));
            pnew->Set(Tile::eUser4, pitem->GetValueforMenu(3, 1, 0, 0, 0));
            pnew->Set(Tile::eUser5, pitem->GetValueforMenu(4, 1, 0, 0, 0));
            pnew->Set(Tile::eUser7, pitem->GetValueforMenu(0, 1, 0, 0, 0));
            pnew->Set(Tile::eUser10, (float)((pitem->GetWorn(false) != 0) + 1));
            pnew->Set(Tile::eUser11, (float)iindex);
            pnew->Set(Tile::eUser12, (float)(palc && palc->IsSelected(pitem) ? 2 : 1));
            if (iposy == RepairMenu::iLastLine)
            {
                InterfaceManager::Instance(false, true);
                pnew->Set(Tile::eXDefault, (float)InterfaceManager::Instance(false, true)->GetLastXDefault(1));
            }
            if (eCurrentMenu == REPAIR)
            {
                TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>((TESForm*)pitem->GetItemChangeObject());
                if (pEnchantable && pEnchantable->GetFormEnchanting())
                    pnew->Set(Tile::eUser0, (float)(bExpert ? 1 : 2));
            }
        }
        iposy++;
    }
    this->pContentList->Set(Tile::eUser0, (float)(iposy - 1));
    for (NiTListItem<Tile*>* xelem = plisting->xChildren.m_pkHead; xelem;)
    {
        Tile* pTempTile = plisting->xChildren.GetNext(xelem);
        if (pTempTile->GetFloat(Tile::eListIndex) == -99.0f && pTempTile)
            delete pTempTile;
    }
    if (eCurrentMenu == REPAIR_BUY)
    {
        pRepairAllButton->Set(Tile::eUser3, 2.0f);
        SInt32 iGold = GetRepairAllGoldAmount();
        this->pRepairAllButton->Set(Tile::eUser1, iGold > 0 && pPlayer->GetGoldAmount() >= iGold ? 2.0f : 1.0f);
    }
    if (eCurrentMenu == ALCHEMY_SELECT)
    {
        pFilterButton->Set(Tile::eUser3, 2.0f);
        this->pFilterButton->Set(Tile::eUser3, palc && palc->selectedItemEffects.IsEmpty() ? 1.0f : 2.0f);
        if (this->bFilter)
            this->pFilterButton->Set(Tile::eUser0, sViewAll.String());
        else
            this->pFilterButton->Set(Tile::eUser0, sFilter.String());
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x005CEB50 XB1.2.1 ? PC1.2 F0x005D8AE0 PC1.1 F0x005C9250 PC1.0 0x005C15A0 XB1.0 ?.
void RepairMenu::DoIdle()
{
    appMain->GetAudioManager()->UpdateAudio(1, 1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005D2070 XB1.2.1 0x8234F9F0 PC1.2 0x005D1ED0 PC1.1 0x005C2A40 PC1.0 0x005C2E20 XB1.0 ?.
Tile* RepairMenu::Create(CURRENT_MENU aeMenu, SInt32 aiNumberHammers, ItemChange* pSoulGem, Actor* apActor)
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eRepairMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\repair_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x40B)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        RepairMenu* pme = dynamic_cast<RepairMenu*>(pmenu);
        ptile->Set(Tile::eUser0, (float)(SInt32)aeMenu);
        InventoryChanges* pchange = pPlayer->GetExtra()->GetContainerChanges();
        pme->iNumberHammers = pchange->GetObjectCount((TESBoundObject*)pRepairHammer);
        Actor* vendor = apActor;
        pme->eCurrentMenu = aeMenu;
        pme->pActor = vendor;
        pme->pSoulGem = pSoulGem;
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        pme->pHammerAmount->Set(Tile::eUser0, (float)pme->iNumberHammers);
        if (aeMenu == REPAIR_BUY)
        {
            pme->pHammerAmount->Set(Tile::eUser0, (float)pPlayer->GetGoldAmount());
            appMain->GetAudioManager()->KillAllVoices();
            TESTopic* pTopic = TESTopic::GetTopic(DT_SERVICE, 3);
            vendor->VoiceSoundFunction(pTopic, pPlayer, true, true, 0);
        }
        else if (aeMenu != REPAIR && aeMenu == ALCHEMY_SELECT)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
            AlchemyMenu* palc = dynamic_cast<AlchemyMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eAlchemyMenu))->GetMenu());
            if (palc && palc->pIngredientItem[AlchemyMenu::iSlot])
                pme->pDeleteButton->Set(Tile::eVisible, 2.0f);
            pme->bFilter = 1;
        }
        pme->UpdateList(true);
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Implicit destructor (jmp to base dtor); referenced from EH unwind funclets.
// FUNCTION PC1.2.1 0x005D0DC0 XB1.2.1 ? PC1.2 0x005D0C20 PC1.1 F0x005C16E0 PC1.0 F0x005C1B30 XB1.0 ? RepairMenu::RepairMenuList::~RepairMenuList.

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x823523F0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool RepairMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (Interface::GetTopMenuID() != GetClass() || eCurrentMenu != ALCHEMY_SELECT || aeButton != Interface::eButtonY)
        return false;
    BSStringT<char> sName;
    sName.Set(0, 0);
    Tile* pTarget = InterfaceManager::Instance(false, true)->pMouseOverTarget;
    if (!pTarget)
        return false;
    SInt32 iID = (SInt32)pTarget->GetFloat(Tile::eID);
    if (iID >= 0x33)
        sName.Set(pTarget->GetString(Tile::eUser1), 0);
    DoClick(0x11, pFilterButton);
    for (NiTListItem<Tile*>* pNode = pContentList->xChildren.m_pkHead; pNode; )
    {
        Tile* pChild = pContentList->xChildren.GetNext(pNode);
        if (!sName.Compare(pChild->GetString(Tile::eUser1), true))
        {
            // refocuses the tile that was hovered before the list was rebuilt
            InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(pTarget, 0xFDD, 0);
            DoEnter(iID, pTarget);
            break;
        }
    }
    return true;
}
#endif

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x005C1560 PC1.0 0x005C1940 XB1.0 ?.
