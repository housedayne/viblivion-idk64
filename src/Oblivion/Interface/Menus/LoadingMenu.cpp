// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/LoadingMenu.cpp).
#include "TESShared/FileIO/BSFileLoader.h"
#include "TESShared/FileIO/FileFinder.h"
#include "BSShared/BSAssert.h"
#include "OblivionVersion.h"
#include "Port/Platform.h"
#include "Port/Switch/SwitchPort.h"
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
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderAccumulator.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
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
#include "TESShared/BSTimer.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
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
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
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
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FC170 XB1.2.1 ? PC1.2 0x009FBE90 PC1.1 0x009CC520 PC1.0 0x009BC770 XB1.0 ?.
// DEST PC1.2.1 0x00A24B90 XB1.2.1 ? PC1.2 0x00A248B0 PC1.1 0x009F9970 PC1.0 0x009E82F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14130 XB1.2.1 ? PC1.2 0x00B14130 PC1.1 0x00AFC3C4 PC1.0 0x00AE2DC4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bShowSectionTimes("bShowSectionTimes:LoadingBar", false);
// INIT PC1.2.1 0x009FC1D0 XB1.2.1 ? PC1.2 0x009FBEF0 PC1.1 0x009CC540 PC1.0 0x009BC790 XB1.0 ?.
// DEST PC1.2.1 0x00A24BC0 XB1.2.1 ? PC1.2 0x00A248E0 PC1.1 0x009F9980 PC1.0 0x009E8300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14138 XB1.2.1 ? PC1.2 0x00B14138 PC1.1 0x00AFC3E4 PC1.0 0x00AE2DE4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fPercentageOfBar0("fPercentageOfBar0:LoadingBar", 0.06f);
// INIT PC1.2.1 0x009FC230 XB1.2.1 ? PC1.2 0x009FBF50 PC1.1 0x009CC560 PC1.0 0x009BC7B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24BF0 XB1.2.1 ? PC1.2 0x00A24910 PC1.1 0x009F9990 PC1.0 0x009E8310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14140 XB1.2.1 ? PC1.2 0x00B14140 PC1.1 0x00AFC3D8 PC1.0 0x00AE2DD8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fPercentageOfBar1("fPercentageOfBar1:LoadingBar", 0.35f);
// INIT PC1.2.1 0x009FC290 XB1.2.1 ? PC1.2 0x009FBFB0 PC1.1 0x009CC580 PC1.0 0x009BC7D0 XB1.0 ?.
// DEST PC1.2.1 0x00A24C20 XB1.2.1 ? PC1.2 0x00A24940 PC1.1 0x009F99A0 PC1.0 0x009E8320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14148 XB1.2.1 ? PC1.2 0x00B14148 PC1.1 0x00AFC394 PC1.0 0x00AE2D94 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fPercentageOfBar2("fPercentageOfBar2:LoadingBar", 0.44f);
// INIT PC1.2.1 0x009FC2F0 XB1.2.1 ? PC1.2 0x009FC010 PC1.1 0x009CC5A0 PC1.0 0x009BC7F0 XB1.0 ?.
// DEST PC1.2.1 0x00A24C50 XB1.2.1 ? PC1.2 0x00A24970 PC1.1 0x009F99B0 PC1.0 0x009E8330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14150 XB1.2.1 ? PC1.2 0x00B14150 PC1.1 0x00AFC35C PC1.0 0x00AE2D5C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fPercentageOfBar3("fPercentageOfBar3:LoadingBar", 0.15f);
// INIT PC1.2.1 0x009FC350 XB1.2.1 ? PC1.2 0x009FC070 PC1.1 0x009CC5C0 PC1.0 0x009BC810 XB1.0 ?.
// DEST PC1.2.1 0x00A24C80 XB1.2.1 ? PC1.2 0x00A249A0 PC1.1 0x009F99C0 PC1.0 0x009E8340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14158 XB1.2.1 ? PC1.2 0x00B14158 PC1.1 0x00AFC3A4 PC1.0 0x00AE2DA4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLoadingSlideDelay("fLoadingSlideDelay:LoadingBar", 15.0f);
// INIT PC1.2.1 0x009FC3B0 XB1.2.1 ? PC1.2 0x009FC0D0 PC1.1 0x009CC5E0 PC1.0 0x009BC830 XB1.0 ?.
// DEST PC1.2.1 0x00A24CB0 XB1.2.1 ? PC1.2 0x00A249D0 PC1.1 0x009F99D0 PC1.0 0x009E8350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14160 XB1.2.1 ? PC1.2 0x00B14160 PC1.1 0x00AFC370 PC1.0 0x00AE2D70 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMoveBarMaxMilliseconds("iMoveBarMaxMilliseconds:LoadingBar", 2500);
// INIT PC1.2.1 0x009FC410 XB1.2.1 ? PC1.2 0x009FC130 PC1.1 0x009CC600 PC1.0 0x009BC850 XB1.0 ?.
// DEST PC1.2.1 0x00A24CE0 XB1.2.1 ? PC1.2 0x00A24A00 PC1.1 0x009F99E0 PC1.0 0x009E8360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14168 XB1.2.1 ? PC1.2 0x00B14168 PC1.1 0x00AFC3B4 PC1.0 0x00AE2DB4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMoveBarChaseMilliseconds("iMoveBarChaseMilliseconds:LoadingBar", 100);
// INIT PC1.2.1 0x009FC470 XB1.2.1 ? PC1.2 0x009FC190 PC1.1 0x009CC620 PC1.0 0x009BC870 XB1.0 ?.
// DEST PC1.2.1 0x00A24D10 XB1.2.1 ? PC1.2 0x00A24A30 PC1.1 0x009F99F0 PC1.0 0x009E8370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14170 XB1.2.1 ? PC1.2 0x00B14170 PC1.1 0x00AFC364 PC1.0 0x00AE2D64 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMoveBarWaitingMilliseconds("iMoveBarWaitingMilliseconds:LoadingBar", 10);

class Movie;

// FUNCTION PC1.2.1 0x005AE060 XB1.2.1 0x8231D518 PC1.2 0x005ADF20 PC1.1 0x0059FF30 PC1.0 0x0059FF80 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B3B3DC XB1.2.1 ? PC1.2 0x00B3B3DC PC1.1 0x00AFC34C PC1.0 0x00AE2D4C XB1.0 ?. Name src: inferred
float LoadingMenu::fSectionPercentage[4];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AD380 XB1.2.1 ? PC1.2 0x005AD240 PC1.1 0x0059F0D0 PC1.0 0x0059F120 XB1.0 ?.
void LoadingMenu::SetSectionPercentages(float* afSectionPercentage)
{
    float fTotal = 0.0;
    for (SInt32 i = 0; i < 4; i++)
    {
        fSectionPercentage[i] = afSectionPercentage[i];
        fTotal += afSectionPercentage[i];
        iSections[i] = 0;
    }
    if (fTotal != 1.0f)
        Warning("Total value of [LoadingBar] percentages is not equal to 1.0f in SetSectionPercentages(). It is currently %0.2f", fTotal);
}

// GLOBAL PC1.2.1 0x00B14130 XB1.2.1 ? PC1.2 0x00B14130 PC1.1 0x00AFC3C4 PC1.0 0x00AE2DC4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bShowSectionTimes;
// GLOBAL PC1.2.1 0x00B3B3EC XB1.2.1 ? PC1.2 0x00B3B3EC PC1.1 0x00AFC3FC PC1.0 0x00AE2DFC XB1.0 ?. Name src: inferred
SInt32 g_iLoadingSectionTens;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005ADEC0 XB1.2.1 0x8231DA40 PC1.2 0x005ADD80 PC1.1 0x0059FDA0 PC1.0 0x0059FDF0 XB1.0 ?.
void LoadingMenu::SetPercentage(Interface::enumLoadingSection aiSection, float afValue)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (!ptile || !ptile->GetMenu())
        return;
    ptile->Set(Tile::eVisible, 2.0f);
    ptile->UpdateChildren(false);
    LoadingMenu* pmenu = (LoadingMenu*)ptile->GetMenu();
    if (pmenu->iRealPercentage < 100)
        pFaderManager->UpdateFaders(false);
    if (bShowSectionTimes.uValue.b)
    {
        if (pmenu->iLastSection != aiSection)
        {
            SendInitFlowMessage("Loading Bar Section %d", aiSection);
            g_iLoadingSectionTens = 0;
        }
        else
        {
            SInt32 iTens = (SInt32)(afValue / 10.0f);
            if (iTens > g_iLoadingSectionTens)
            {
                g_iLoadingSectionTens = iTens;
                SendInitFlowMessage("Loading Bar Section %d %d0%%", aiSection, iTens);
            }
        }
    }
    SInt32 iLast = pmenu->iLastSection;
    if (aiSection < iLast)
    {
        Warning("LoadingMenu sections loading out of order. Trying to use (%d:%d%%) but (%d:%d%%) was our last section.", aiSection,
                pmenu->iSections[aiSection], iLast, pmenu->iSections[iLast]);
        SInt32 i = aiSection + 1;
        pmenu->iLastSection = aiSection;
        for (; i < 4; i++)
            pmenu->iSections[i] = 0;
    }
    while ((SInt32)pmenu->iLastSection < aiSection)
    {
        if (pmenu->iLastSection != -1)
            pmenu->iSections[pmenu->iLastSection] = 100;
        pmenu->iLastSection = (Interface::enumLoadingSection)(pmenu->iLastSection + 1);
    }
    if (pmenu->iLastSection == aiSection && pmenu->iSections[aiSection] < afValue)
        pmenu->iSections[aiSection] = (SInt32)afValue;
    float fpercent = 0.0f;
    SInt32 iSection = 0;
    do
        fpercent = pmenu->iSections[iSection] * fSectionPercentage[iSection] + fpercent;
    while (++iSection < 4);
    pmenu->iRealPercentage = (SInt32)fpercent;
    LoadingMenu::ChaseBarUpdate(0);
    pmenu->PickLoadScreensForForm(pmenu->pLocation);
    InterfaceManager::Instance(false, true)->PreLoadMenus();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005AD750 XB1.2.1 ? PC1.2 0x005AD610 PC1.1 0x0059F660 PC1.0 0x0059F6C0 XB1.0 ?.
void LoadingMenu::RebuildLoadScreenList(TESForm* apForm)
{
    Tile* ploadingMenuTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (ploadingMenuTile)
    {
        LoadingMenu* ploadingMenu = (LoadingMenu*)ploadingMenuTile->GetMenu();
        if (ploadingMenu)
            ploadingMenu->RebuildLoadingMenuLoadScreenList(apForm);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005AD700 XB1.2.1 0x8231E728 PC1.2 0x005AD5C0 PC1.1 - PC1.0 - XB1.0 ?.
void LoadingMenu::RebuildLoadingMenuLoadScreenList(TESForm* apForm)
{
    xRandomList.RemoveAll();
    PickLoadScreensForForm(apForm);
    pLocation = apForm;
}

// GLOBAL PC1.2.1 0x00B14158 XB1.2.1 ? PC1.2 0x00B14158 PC1.1 0x00AFC3A4 PC1.0 0x00AE2DA4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fLoadingSlideDelay;

// GLOBAL PC1.2.1 0x00B14120 XB1.2.1 ? PC1.2 0x00B14120 PC1.1 0x00AD4BD0 PC1.0 0x00ABF5E0 XB1.0 ?. Name src: OR PDB
Setting* pSectionPercentage[4] = { &fPercentageOfBar0, &fPercentageOfBar1, &fPercentageOfBar2, &fPercentageOfBar3 };

// FUNCTION PC1.2.1 0x005AD0D0 XB1.2.1 0x8231D200 PC1.2 0x005ACF90 PC1.1 0x0059F170 PC1.0 0x0059F1C0 XB1.0 ?.
LoadingMenu::LoadingMenu()
{
    fTimeOfNextSlide = 0.0f;
    iRealPercentage = -1;
    iLastSection = (Interface::enumLoadingSection)-1;
    iShownPercentage = 0;
    iChasePercentage = 0;
    bWaiting = false;
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
    bBeforeFade = true;
#endif
    if (appMain->GetAudioManager())
        appMain->GetAudioManager()->Mute();
    char sectstr[0x104];
    char message[0x400];
    float ftotalPercentage = 0.0f;
    for (SInt32 i = 0; i < 4; i++)
    {
        Setting* pSetting = pSectionPercentage[i];
        if (!pSetting)
            Warning("Missing [LoadingBar] 'fPercentageOfBar%d' in LoadingMenu::pSectionPercentage.", i);
        else
        {
            fSectionPercentage[i] = pSetting->uValue.f;
            ftotalPercentage += pSetting->uValue.f;
        }
        iSections[i] = 0;
    }
    if (!((ftotalPercentage > 1.0f ? ftotalPercentage - 1.0f : 1.0f - ftotalPercentage) < 0.01f))
    {
        _snprintf(message, 0x400, "Total value of [LoadingBar] percentages is not equal to 1.0000f in ini file.\r\n");
        for (SInt32 j = 0; j < 4; j++)
        {
            Setting* pSetting = pSectionPercentage[j];
            if (pSetting)
            {
                const char* name = pSetting->pKey;
                _snprintf(sectstr, 0x104, "\t%s - %.04f\r\n", name, (double)pSetting->uValue.f);
            }
            else
            {
                const char* name = pSectionPercentage[j]->pKey;
                _snprintf(sectstr, 0x104, "\t%s - NOT FOUND\r\n", name);
            }
            _mbsnbcat((unsigned char*)message, (const unsigned char*)sectstr, 0x400 - strlen(message));
        }
        _snprintf(sectstr, 0x104, "INI Total = %.04f", (double)ftotalPercentage);
        _mbsnbcat((unsigned char*)message, (const unsigned char*)sectstr, 0x400 - strlen(message));
        Warning(message);
    }
    BSTimer* pNewTimer = new BSTimer(GetTickCount());
    pTimer = pNewTimer;
    pNewTimer->Update(GetTickCount());
    iScreenTimerUpdate = iLastUpdateTime = pTimer->GetTime();
    fTimeOfNextSlide = fLoadingSlideDelay.Float();
#ifdef XENON // hold off new audio reads and let the audio thread finish the current one
    appMain->GetAudioManager()->SetAudioEmbargo(true);
    for (UInt32 i = 0; appMain->GetAudioManager()->GetAudioReading() && i < 1000; i++)
        Sleep(1);
#endif
#ifdef __SWITCH__
    port::nx::SetCpuBoost(true);   // CPU at 1785 MHz while loading
#endif
}

// FUNCTION PC1.2.1 0x005ADBC0 XB1.2.1 0x8231D578 PC1.2 0x005ADA80 PC1.1 0x0059FAC0 PC1.0 0x0059FB10 XB1.0 ?.
LoadingMenu::~LoadingMenu()
{
    iRealPercentage = 100;
#ifdef __SWITCH__
    port::nx::SetCpuBoost(false);   // the boost drops the GPU to its minimum
#endif
    if (!MoviePlayer::GetPlayingSequence())
        LoadingMenu::WaitForBar();
    InterfaceManager::SetCursorAlpha(0xFF);
    xRandomList.RemoveAll();
    delete pTimer;
    Interface::bIsLoadingNewGame = false;
#ifdef XENON // the Xbox lifts the audio embargo and restarts the cell music
    appMain->GetAudioManager()->EndAudioEmbargo();
    appMain->GetAudioManager()->MediaOpen(0xFFFF, 0, false);
#else
    AudioManager* audio = appMain->GetAudioManager();
    if (audio)
    {
        if (!MoviePlayer::GetPlaying() || MoviePlayer::GetPlayingBackground())
            audio->UnMute();
    }
#endif
    SetDeviceThreadMode(1);
    NiRenderer::GetRenderer()->SetSorter(BSShaderManager::GetAccumulator());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AD780 XB1.2.1 0x8231DC98 PC1.2 0x005AD640 PC1.1 0x0059F6A0 PC1.0 0x0059F700 XB1.0 ?.
void LoadingMenu::UpdateScreen(Tile* apTile)
{
    SInt32 iscreen = pMenu->GetFloat(Tile::eUser0);
    BSSimpleList<TESLoadScreen*>* plist = &xRandomList;
    if (!plist)
        return;
    while (!plist->IsEmpty() && iscreen-- > 0)
    {
        plist = plist->m_pkNext;
        if (!plist)
            return;
    }
    if (plist->IsEmpty())
        return;
    TESLoadScreen* pscreen_info = plist->m_item;
    const char* pName = pscreen_info->GetTextureName();
    BSStringT<char> filename(pName);
    const char* pPath = filename.m_data;
    if (!strstr(pPath, "Menus\\Loading"))
    {
        filename.SPrintF("%s%s", pscreen_info->GetDefaultPath(), pscreen_info->GetTextureName());
        pPath = filename.m_data;
    }
    this->pMenu->Set(Tile::eUser1, pPath);
    UInt32 istrlen = strlen(pscreen_info->GetDescription(0, (CHUNK_ID)('CSED')));
#ifdef VIBLIVION
    // Mods write tips longer than retail's 511 characters, which ran over the stack; and an empty one has no end to trim.
    char pdescstring[0x2000];
    if (istrlen >= sizeof(pdescstring))
        istrlen = sizeof(pdescstring) - 1;
    memcpy(pdescstring, pscreen_info->GetDescription(0, (CHUNK_ID)('CSED')), istrlen);
    pdescstring[istrlen] = 0;
    for (UInt32 i = 1; i <= 3 && i <= istrlen; i++)
        if (pdescstring[istrlen - i] == '\n')
            pdescstring[istrlen - i] = 0;
#else
    char pdescstring[0x200];
    strcpy(pdescstring, pscreen_info->GetDescription(0, (CHUNK_ID)('CSED')));
    char* pEnd = &pdescstring[istrlen - 1];
    if (pEnd[0] == '\n')
        pEnd[0] = 0;
    if (pEnd[-1] == '\n')
        pEnd[-1] = 0;
    if (pEnd[-2] == '\n')
        pEnd[-2] = 0;
#endif
    GetMenuTile()->Set(Tile::eUser2, pdescstring);
    float fIndex = apTile->GetFloat(Tile::eUser0) + 1.0f;
    apTile->Set(Tile::eUser0, fIndex);
}

// Advances the loading bar toward the real progress, switches the slide when it is due, and redraws.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AD980 XB1.2.1 0x8231E2F8 PC1.2 0x005AD840 PC1.1 0x0059F880 PC1.0 0x0059F8E0 XB1.0 ?.
void LoadingMenu::ChaseBarUpdate(bool abForceScreenUpdate)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (!ptile || !ptile->GetMenu())
        return;
    LoadingMenu* pmenu = (LoadingMenu*)ptile->GetMenu();
    BSTimer* pUpdate = pmenu->pTimer;
    pUpdate->Update(GetTickCount());
    BSTimer* timer = pmenu->pTimer;
    UInt32 icurrenttime = timer->GetTime();
    SInt32 ideltaTime = icurrenttime - pmenu->iLastUpdateTime;
    UInt32 iScreenDelta = icurrenttime - pmenu->iScreenTimerUpdate;
    if (ideltaTime > iMoveBarMaxMilliseconds.uValue.i)
        pmenu->iChasePercentage++;
    else if ((SInt32)pmenu->iChasePercentage < pmenu->iRealPercentage && (ideltaTime > iMoveBarChaseMilliseconds.uValue.i || (pmenu->bWaiting && ideltaTime > iMoveBarWaitingMilliseconds.uValue.i)))
        pmenu->iChasePercentage++;
    float fRemaining = pmenu->fTimeOfNextSlide = pmenu->fTimeOfNextSlide - (float)iScreenDelta / 1000.0f;
    bool btimetoswitch = fRemaining <= 0.0f || abForceScreenUpdate;
    if ((pmenu->iChasePercentage != pmenu->iShownPercentage || btimetoswitch) && (SInt32)pmenu->iShownPercentage < 100)
    {
        if (pmenu->iShownPercentage != pmenu->iChasePercentage)
        {
            pmenu->iLastUpdateTime = timer->GetTime();
            pmenu->iShownPercentage = pmenu->iChasePercentage;
        }
        float fpercent = (SInt32)pmenu->iShownPercentage;
        ptile->Set(Tile::eUser3, fpercent);
        if (fpercent < 99.9999f)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1 hold the slide while the file loader is busy.
            if (btimetoswitch && (!FileFinder::GetFinderFileLoader()
                || (FileFinder::GetFinderFileLoader() && !FileFinder::GetFinderFileLoader()->IsLocked())))
            {
                pmenu->UpdateScreen(ptile);
                pmenu->fTimeOfNextSlide = fLoadingSlideDelay.uValue.f;
            }
#else
            if (btimetoswitch)
            {
                pmenu->UpdateScreen(ptile);
                pmenu->fTimeOfNextSlide = *fLoadingSlideDelay.GetFloatPtr();
            }
#endif
            if (InterfaceManager::Instance(false, true))
            {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                if (pIOManager)
                    pIOManager->Pause();
#endif
                InterfaceManager::Instance(false, true)->PostIdleStuff();
                Interface::Click(0);
                Interface::SwapBuffers();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                if (pIOManager)
                    pIOManager->Resume();
#endif
            }
        }
    }
    pmenu->iScreenTimerUpdate = icurrenttime;
    UInt32 uiMainThread = appMain->GetThread();
    if (GetCurrentThreadId() == uiMainThread)
    {
#if defined(_WIN32) && defined(VIBLIVION_SDL)
        port::PumpLoadWindowEvents();
#else
        appMain->DoNothing();
#endif
    }
}

// Runs the loading menu up to full progress.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005ADB40 XB1.2.1 0x8231E630 PC1.2 0x005ADA00 PC1.1 0x0059FA40 PC1.0 0x0059FAA0 XB1.0 ?.
void LoadingMenu::WaitForBar()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (!pTile || !pTile->GetMenu() || tes->bRunningCellTests || tes->CellTestRunning2())
        return;
    LoadingMenu* pMenu = (LoadingMenu*)pTile->GetMenu();
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // Added in 1.1.
    if (pMenu->bBeforeFade)
    {
        appMain->CleanUpMemory(true);
        pMenu->bBeforeFade = false;
    }
#endif
    pMenu->bWaiting = true;
    pMenu->iRealPercentage = 100;
#ifdef VIBLIVION
    pMenu->iChasePercentage = 100;   // was animated 1% per GetTickCount tick (15.6 ms): up to 1.5 s per load
#endif
    while ((SInt32)pMenu->iShownPercentage < 100)
        LoadingMenu::ChaseBarUpdate(0);
    pMenu->bWaiting = false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005ADCF0 XB1.2.1 0x8231D658 PC1.2 0x005ADBB0 PC1.1 0x0059FBD0 PC1.0 0x0059FC20 XB1.0 ?.
Tile* LoadingMenu::Create(TESForm* apLocation)
{
    Menu* pold_menu_tile = (Menu*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    HUDSubtitleMenu::HideInstant();
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile(XENON_DATA_ROOT "Data\\Menus\\loading_menu.xml");
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x3EF)
    {
        InterfaceManager::SetCursorAlpha(0);
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        LoadingMenu* pme = dynamic_cast<LoadingMenu*>(pmenu);
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        InterfaceManager::Instance(false, true)->InternalSetMenuMode(InterfaceManager::eMenuModeOn);
        HUDMainMenu::SetMenuMode(true, true);
        HUDInfoMenu::SetInfoForRef(0, false, 0);
        Interface::SetCrosshairTargetType((TESObjectREFR*)0);
        pme->pLocation = apLocation;
        ptile->Set(Tile::eUser5, " ");
        pme->PickLoadScreensForForm(pme->pLocation);
        pme->UpdateScreen(ptile);
        if (pPlayer && !MoviePlayer::GetPlayingSequence())
            MoviePlayer::Stop();
        ptile->GetParent()->UpdateChildren(false);
        ptile->UpdateChildren(false);
        Menu* psleep = (Menu*)Tile::GetMenuByClass(Interface::eSleepWaitMenu);
        if (psleep)
            delete psleep;
        Interface::Click(0);
        Interface::SwapBuffers();
        Interface::Click(0);
        Interface::SwapBuffers();
        SetDeviceThreadMode(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

#if OBLIVION_VERSION < OBLIVION_1_1_425
// Whether a form can pick load screens: a cell, a placed reference or a worldspace.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 - PC1.0 0x004EF7F0 XB1.0 ?.
bool IsLoadScreenForm(TESForm* apForm)
{
    bool bResult = false;
    if (apForm)
    {
        SInt32 eType = apForm->GetFormType();
        if (eType >= CELL_ID && (eType <= ACRE_ID || eType == WRLD_ID))
            bResult = true;
    }
    return bResult;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005AD440 XB1.2.1 0x8231DF78 PC1.2 0x005AD300 PC1.1 0x0059F410 PC1.0 0x0059F450 XB1.0 ?.
void LoadingMenu::PickLoadScreensForForm(TESForm* apLoadingForm)
{
    if (!pDataHandler)
    {
        pMenu->Set(Tile::eUser0, 0.0f);
        return;
    }
    if (!xRandomList.IsEmpty())
        return;
    TESWorldSpace* pworld = 0;
    if (apLoadingForm)
    {
        BS_ASSERT_LINE(IsLoadScreenForm(apLoadingForm), "C:\\Projects\\tes4\\Oblivion\\Interface\\Menus\\LoadingMenu.cpp", 643);
        switch (apLoadingForm->GetFormType())
        {
        case WRLD_ID:
            pworld = (TESWorldSpace*)apLoadingForm;
            break;
        case CELL_ID:
            pworld = ((TESObjectCELL*)apLoadingForm)->GetWorldSpace();
            break;
        case REFR_ID:
        case ACHR_ID:
        case ACRE_ID:
            pworld = ((TESObjectREFR*)apLoadingForm)->GetWorldSpace();
            break;
        }
    }
    BSSimpleList<TESLoadScreen*>* pscan = pDataHandler->GetLoadScreenList();
    BSSimpleList<TESLoadScreen*> defaultlist;
    BSSimpleList<TESLoadScreen*> formlist;
    BSSimpleList<TESLoadScreen*> worldlist;
    SInt32 idefcount = 0;
    SInt32 iformcount = 0;
    SInt32 iworldcount = 0;
    for (; pscan; pscan = pscan->m_pkNext)
    {
        TESLoadScreen* pload = (TESLoadScreen*)pscan->m_item;
        if (!pload)
            continue;
        if (pload->CanDisplayForForm(apLoadingForm))
        {
            if (pload->IsDefaultLoadScreen())
            {
                ++idefcount;
                defaultlist.AddHead(pload);
            }
            else if (apLoadingForm)
            {
                ++iformcount;
                formlist.AddHead(pload);
            }
        }
        else if (pworld && pload->CanDisplayForForm((TESForm*)pworld))
        {
            ++iworldcount;
            worldlist.AddHead(pload);
        }
    }
    for (SInt32 iphase = 0; iphase < 3; ++iphase)
    {
        SInt32 iadd = 1;
        SInt32 icount = 0;
        BSSimpleList<TESLoadScreen*>* plist;
        switch (iphase)
        {
        case 0:
            icount = iformcount;
            plist = &formlist;
            break;
        case 1:
            icount = iworldcount;
            plist = &worldlist;
            break;
        case 2:
            plist = &defaultlist;
            icount = idefcount;
            iadd = idefcount;
            break;
        }
        for (; iadd > 0 && icount > 0; --iadd)
        {
            SInt32 iscreen = Random() % icount;
            BSSimpleList<TESLoadScreen*>* pNode = plist;
            for (SInt32 a = 0; a < iscreen; ++a)
            {
                pNode = pNode->m_pkNext;
                if (!pNode)
                    break;
            }
            if (!pNode || (pNode->IsEmpty()))
                continue;
            if (pNode->m_item)
                xRandomList.AddTail(pNode->m_item);
            plist->Remove(pNode->m_item);
            --icount;
        }
    }
    formlist.RemoveAll();
    worldlist.RemoveAll();
    defaultlist.RemoveAll();
}

// Whether the menu of class 0x3EF exists.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005AD410 XB1.2.1 ? PC1.2 0x005AD2D0 PC1.1 0x0059F140 PC1.0 0x0059F190 XB1.0 ?.
bool IsLoadingMenuOpen()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (pTile)
    {
        if (pTile->GetMenu())
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESLoadScreen*>* TESDataHandler::GetLoadScreenList()
{
    return &listLoadScreens;
}
