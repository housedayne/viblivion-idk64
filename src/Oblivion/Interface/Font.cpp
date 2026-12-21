// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Font.cpp).
#include <algorithm>
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSFurnitureMarker.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include <math.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/AudioMenu.h"
#include "Oblivion/Interface/Menus/BookMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/ControlsMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/GameplayMenu.h"
#include "Oblivion/Interface/Menus/GenericMenu.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/HUDSubtitleMenu.h"
#include "Oblivion/Interface/Menus/InventoryMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#include "Oblivion/Interface/Menus/LoadMenu.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MagicPopupMenu.h"
#include "Oblivion/Interface/Menus/MainMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/MessageMenu.h"
#include "Oblivion/Interface/Menus/NegotiateMenu.h"
#include "Oblivion/Interface/Menus/OptionsMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SaveMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/SleepWaitMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/SpellPurchaseMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Menus/VideoDisplayMenu.h"
#include "Oblivion/Interface/Menus/VideoMenu.h"
#include "Oblivion/Interface/PauseMenu.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/TileRect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "TESShared/BSScissorTriShape.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FileIO/BSFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTopic.h"
#include <windows.h>
#include "BSHavok/bhkRigidBody.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/TileText.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include "TESShared/BSString.h"
#include "TESShared/FileIO/FileFinder.h"
#include "Types.h"
#include <vector>
#include <xmmintrin.h>
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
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
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "TESShared/MenuGameSettings.h"

// NiPoint2 built from two floats (Gamebryo's NiPoint2(float, float) constructor).
// Type location src: inferred.
struct FontPoint2 : public NiPoint2
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FontPoint2(float afX, float afY)
    {
        x = afX;
        y = afY;
    }
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline char& LineBreakText_Char(BSStringT<char>* apString, UInt32 auiIndex)
{
    return apString->m_data[apString->m_data ? auiIndex : 0];
}
#define BSCHAR(s, i) LineBreakText_Char(s, i)

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt8 FontManager_FoldQuote(UInt8 aucChar)
{
    switch (aucChar)
    {
    case 0x91:
    case 0x92:
        return 0x27;
    case 0x93:
    case 0x94:
        return 0x22;
    }
    return aucChar;
}

// Folds the curly quote characters to plain ones.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Font::ConvertCharacter(char& acChar)
{
    switch ((UInt8)acChar)
    {
    case 0x91:
    case 0x92:
        acChar = 0x27;
        break;
    case 0x93:
    case 0x94:
        acChar = 0x22;
        break;
    }
}

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009FAD40 XB1.2.1 ? PC1.2 0x009FAA60 PC1.1 0x009C8D40 PC1.0 0x009B9250 XB1.0 ?.
// DEST PC1.2.1 0x00A242E0 XB1.2.1 ? PC1.2 0x00A24000 PC1.1 0x009F95B0 PC1.0 0x009E7F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12E1C XB1.2.1 ? PC1.2 0x00B12E1C PC1.1 0x00AFA974 PC1.0 0x00AE1424 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> FontManager::sFont_1_Filename("sFontFile_1:Fonts", XENON_DATA_ROOT "Data\\Fonts\\Kingthings_Regular.fnt");
// INIT PC1.2.1 0x009FADA0 XB1.2.1 ? PC1.2 0x009FAAC0 PC1.1 0x009C8D60 PC1.0 0x009B9270 XB1.0 ?.
// DEST PC1.2.1 0x00A24310 XB1.2.1 ? PC1.2 0x00A24030 PC1.1 0x009F95C0 PC1.0 0x009E7F40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12E24 XB1.2.1 ? PC1.2 0x00B12E24 PC1.1 0x00AFA97C PC1.0 0x00AE142C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> FontManager::sFont_2_Filename("sFontFile_2:Fonts", XENON_DATA_ROOT "Data\\Fonts\\Kingthings_Shadowed.fnt");
// INIT PC1.2.1 0x009FAE00 XB1.2.1 ? PC1.2 0x009FAB20 PC1.1 0x009C8D80 PC1.0 0x009B9290 XB1.0 ?.
// DEST PC1.2.1 0x00A24340 XB1.2.1 ? PC1.2 0x00A24060 PC1.1 0x009F95D0 PC1.0 0x009E7F50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12E2C XB1.2.1 ? PC1.2 0x00B12E2C PC1.1 0x00AFA948 PC1.0 0x00AE13F8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> FontManager::sFont_3_Filename("sFontFile_3:Fonts", XENON_DATA_ROOT "Data\\Fonts\\Tahoma_Bold_Small.fnt");
// INIT PC1.2.1 0x009FAE60 XB1.2.1 ? PC1.2 0x009FAB80 PC1.1 0x009C8DA0 PC1.0 0x009B92B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24370 XB1.2.1 ? PC1.2 0x00A24090 PC1.1 0x009F95E0 PC1.0 0x009E7F60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12E34 XB1.2.1 ? PC1.2 0x00B12E34 PC1.1 0x00AFA930 PC1.0 0x00AE13E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> FontManager::sFont_4_Filename("sFontFile_4:Fonts", XENON_DATA_ROOT "Data\\Fonts\\Daedric_Font.fnt");
// INIT PC1.2.1 0x009FAEC0 XB1.2.1 ? PC1.2 0x009FABE0 PC1.1 0x009C8DC0 PC1.0 0x009B92D0 XB1.0 ?.
// DEST PC1.2.1 0x00A243A0 XB1.2.1 ? PC1.2 0x00A240C0 PC1.1 0x009F95F0 PC1.0 0x009E7F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12E3C XB1.2.1 ? PC1.2 0x00B12E3C PC1.1 0x00AFA950 PC1.0 0x00AE1400 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> FontManager::sFont_5_Filename("sFontFile_5:Fonts", XENON_DATA_ROOT "Data\\Fonts\\Handwritten.fnt");

// GLOBAL PC1.2.1 0x00B12E08 XB1.2.1 ? PC1.2 0x00B12E08 PC1.1 0x00AD3A28 PC1.0 0x00ABE438 XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION
SInt32 pLineWrapDistance[FONT_SLOTS] = { 35, 35, 30, 60, 60 };   // the extra fonts' are set as they load
#else
SInt32 pLineWrapDistance[5] = { 35, 35, 30, 60, 60 };
#endif

// GLOBAL PC1.2.1 0x00B3A6BC XB1.2.1 0x82AF153C PC1.2 0x00B3A6BC PC1.1 0x00AFA904 PC1.0 0x00AE13B4 XB1.0 ?. Name src: OR PDB
FontManager* FontManager::pInstance;

// Builds a point. Inlined by the game.
// NiPoint3 built from three floats (Gamebryo's NiPoint3(float, float, float) constructor).
// Type location src: inferred.
struct FontPoint3 : public NiPoint3
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FontPoint3(float afX, float afY, float afZ)
    {
        x = afX;
        y = afY;
        z = afZ;
    }
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00575870 XB1.2.1 0x822CC230 PC1.2 0x00575770 PC1.1 0x00568690 PC1.0 0x00568890 XB1.0 ?.
NiAVObject* Font::MakeString(float afStartX, float afStartY, float afZ, BSStringT<char>& apTextString, SInt32& aiWidth,
                                                SInt32 aiFlags, const NiColorA& axFontColor, bool abUpperLeftCorner)
{
    if (!apTextString.Length() || !pFontData)
        return 0;
    const char* pText = apTextString.m_data;
    NiPoint3 xpos;
    {
        float fX = (float)aiWidth;
        float fY;
        GetLineOffsets(pText, fX, fY, aiFlags, 0);
        xpos.x = fX + afStartX;
    }
    xpos.z = afStartY;
    xpos.y = afZ;
    if (abUpperLeftCorner)
        xpos.z = afStartY - (pFontData->pFontLetters[' '].fHeight - pFontData->fBaseLine) * 2.0f;
    UInt32 a = 0;
    UInt32 itext_count = apTextString.GetLength();
    for (; a < itext_count; a++)
    {
        if (!pText[pText ? a : 0])
            break;
    }
    if (!a)
        return 0;
    NiTriShape* pflat = MakeTriShape(a, axFontColor);
    {
        NiPoint3 xpos2;
        xpos2.x = afStartX;
        xpos2.y = afZ;
        xpos2.z = xpos.z;
        pflat->SetTranslate(xpos2);
    }
    NiColorA pspecial_color;
    pspecial_color.r = 0.0f;
    pspecial_color.g = 0.0f;
    pspecial_color.b = 1.0f;
    pspecial_color.a = 1.0f;
    const NiColorA* pcurrent_color = 0;
    aiWidth = 0;
    SInt32 iverts = 0;
    float fstart_x = xpos.x;
    for (a = 0; apTextString[a]; a++)
    {
        UInt8 cChar = apTextString[a];
        if (cChar == 3)
            pcurrent_color = 0;
        switch ((SInt8)cChar)
        {
        case 9:
            xpos.x = (75.0 - (float)fmod((double)xpos.x, 75.0)) + xpos.x;
            break;
        case 10:
        {
            float fLineX = (float)aiWidth;
            float fLineY;
            GetLineOffsets(apTextString.m_data, fLineX, fLineY, aiFlags, a + 1);
            xpos.x = fLineX;
            xpos.z -= pFontData->fBaseLine;
            break;
        }
        }
        char ch = (char)cChar;
        Font::ConvertCharacter(ch);
        if ((UInt8)ch > 0x100)
            ch = 0;
        AddChar(&pFontData->pFontLetters[(UInt8)ch], iverts, pflat, xpos, pcurrent_color);
        iverts++;
        aiWidth = (SInt32)max(xpos.x - fstart_x, aiWidth);
        if (apTextString[a] == 2)
            pcurrent_color = &pspecial_color;
    }
    NiGeometryData* pGeomData = pflat->GetModelData();
    pGeomData->GetBound().ComputeFromData(pGeomData->GetVertexCount(), pGeomData->GetVertices());
    return pflat;
}

// FUNCTION PC1.2.1 0x00576570 XB1.2.1 ? PC1.2 0x00576470 PC1.1 0x005692D0 PC1.0 0x005694D0 XB1.0 ?.
FontManager::~FontManager()
{
    for (SInt32 i = 0; i < FONT_SLOTS; i++)
    {
        Font* pFont = this->pFont[i];
        if (pFont)
            delete pFont;
        this->pFont[i] = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00576670 XB1.2.1 0x822CC5E0 PC1.2 0x00576570 PC1.1 0x00569D20 PC1.0 0x00569F20 XB1.0 ?.
NiAVObject* Font::CreateText(BSStringT<char>& axTextString, SInt32& aiWidth, SInt32& aiHeight, SInt32 aiLineStart, SInt32 aiLineEnd,
                                                SInt32 aiFlags, char aiLineBreakChar, const NiColorA& axFontColor, bool apUpperLeftCorner)
{
    BSStringT<char> xtext(axTextString.m_data);
    if (!aiHeight)
        aiHeight = 0x7FFFFFFF;
    if (!aiLineEnd)
        aiLineEnd = 0x7FFFFFFF;
    SInt32 iSpacing = 0;
    if (iFontNum == 3)
        iSpacing = 6;
    Font::TextData xdata(aiWidth, aiHeight, aiLineStart, aiLineEnd, aiLineBreakChar);
    PrepText(xtext, xdata);
    xtext = xdata.xNewText;
    aiWidth = xdata.iWidth;
    aiHeight = xdata.iHeight;
    SInt32 iline_num = 0;
    SInt32 start_x = 0;
    if (aiFlags == 4)
        start_x = -xdata.GetLineWidth(iline_num);
    else if (aiFlags == 2)
        start_x = -(xdata.GetLineWidth(0) / 2);
    NiPoint3 xpos;
    xpos.x = (float)start_x;
    xpos.y = xpos.z = 0.0f;
    if (apUpperLeftCorner)
        xpos.z = 0.0f - ((fFontHeight - pFontData->fBaseLine) * 2.0f + iSpacing);
    NiTriShape* pflat = MakeTriShape(xdata.iCharCount, axFontColor);
    pflat->SetTranslate(0.0f, 0.0f, xpos.z);
    SInt32 iUsed = 0;
    SInt32 i = 0;
    if (xtext[(UInt32)i])
    {
        double dX = xpos.x;
        double dStart = dX;
        for (; xtext[(UInt32)i]; i++)
        {
            UInt8 cChar = xtext[(UInt32)i];
            if (cChar == (UInt8)aiLineBreakChar)
            {
                iline_num++;
                xpos.x = 0.0f;
                if (aiFlags == 4)
                    xpos.x = (float)-xdata.GetLineWidth(iline_num);
                else if (aiFlags == 2)
                    xpos.x = (float)-(xdata.GetLineWidth(iline_num) / 2);
                xpos.z = xpos.z - ((double)iSpacing + pFontData->fBaseLine);
            }
            else if (cChar == 9)
            {
                float fMod = fmod(xpos.x, 75.0f);
                xpos.x = (75.0 - fMod) + dX;
            }
            char ch = xtext[(UInt32)i];
            Font::ConvertCharacter(ch);
            UInt8 ucChar = ch;
            if (ucChar > 0x100)
                ch = 0;
            FontLetter* pfont_letter = &pFontData->pFontLetters[(UInt8)ch];
            AddChar(pfont_letter, iUsed, pflat, xpos, &axFontColor);
            iUsed++;
            dX = xpos.x;
            double dWidth = dX - dStart;
            aiWidth = (SInt32)(aiWidth < dWidth ? dWidth : aiWidth);
        }
    }
    NiGeometryData* pGeomData = pflat->GetModelData();
    pGeomData->GetBound().ComputeFromData(pGeomData->GetVertexCount(), pGeomData->GetVertices());
    return pflat;
}

// Decodes the &entity; control names of a text, then lays it out into lines that fit the width, breaking at spaces,
// at ~ (with a hyphen) or inside a word, and keeps the requested range of lines.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00575B40 XB1.2.1 0x822CCA78 PC1.2 0x00575A40 PC1.1 0x00568960 PC1.0 0x00568B60 XB1.0 ?.
void Font::PrepText(BSStringT<char>& axTextString, Font::TextData& axData)
{
    if (!axTextString.m_data)
        return;
    if (axData.iWidth <= 0)
        axData.iWidth = 0x7FFFFFFF;
    if (axData.iHeight <= 0)
        axData.iHeight = 0x7FFFFFFF;
    if (axData.iLineEnd <= 0)
        axData.iLineEnd = 0x7FFFFFFF;
    SInt32 iExtra = 0;
    if (iFontNum == 3)
        iExtra = 6;
    SInt32 iwidth = 0;
    SInt32 imax_width = 0;
    SInt32 iBreakIndex = 0;
    SInt32 iSpaceStart = 0;
    SInt32 iheight = (SInt32)pFontData->pFontLetters[' '].fHeight;
    SInt32 iline_count = 1;
    UInt32 uiLength = axTextString.Length();
    SInt32 iLineEnd = axData.iLineEnd;

    UInt32 uiCapacity = uiLength + 4;
    char* psrc = (char*)g_formHeap.AllocateMemory(uiCapacity, 1);
    memset(psrc, 0, uiCapacity);
    char* pdest = (char*)g_formHeap.AllocateMemory(uiCapacity, 1);
    memset(pdest, 0, uiCapacity);
    sprintf(psrc, "%s", axTextString.m_data);

    // Entity decoding.
    UInt32 uiOut = 0;
    bool bsubstituted = false;
    bool bsoftHyphen = false;
    char ptemp[0x80];
    char psub[1024];
    psub[0] = 0;
    for (UInt32 i = 0; i < uiLength; i++)
    {
        char* pCur = &psrc[i];
        if (*pCur == '&')
        {
            SInt32 n = 0;
            for (; pCur[n + 1]; n++)
            {
                if (!(n < 0x7F && pCur[n] != ';' && pCur[n] != '\n' && pCur[n] != axData.cLineSep))
                    break;
                ptemp[n] = pCur[n + 1];
            }
            n = n ? n - 1 : 0;
            ptemp[n] = 0;
            UInt32 uiNameLength = strlen(ptemp) + 2;
            Setting* pEntitySetting = 0;
            SettingT<GameSettingCollection>::stCollection.SettingsA.GetAt(ptemp, pEntitySetting);
#ifdef VIBLIVION
            uintptr_t iEntity = (uintptr_t)pEntitySetting;
            SInt32 iindex = 0;
            for (; iindex < 0x1D; iindex++)
            {
                if (iEntity == (uintptr_t)psUserActions[iindex])
                    break;
            }
#else
            SInt32 iEntity = (SInt32)(uintptr_t)pEntitySetting;
            SInt32 iindex = 0;
            for (; iindex < 0x1D; iindex++)
            {
                if (iEntity == (SInt32)(uintptr_t)psUserActions[iindex])
                    break;
            }
#endif
            if (iindex == 0x1D)
            {
                for (iindex = 0; iindex < 0x1D; iindex++)
                {
                    const char* pName = psUserActions[iindex] ? *psUserActions[iindex] : 0;
                    if (!_mbscmp((const unsigned char*)pName, (const unsigned char*)ptemp))
                        break;
                }
            }
            if (iindex >= 0x1D)
            {
                pdest[uiOut++] = *pCur;
                bsubstituted = true;
                continue;
            }
            Interface::GetControlPushTextFor(iindex, psub);
            UInt32 uiReplacement = strlen(psub);
            if (uiReplacement != uiNameLength)
            {
                uiCapacity += uiReplacement - uiNameLength;
                pdest = (char*)g_formHeap.Reallocate(pdest, uiCapacity);
            }
            for (UInt32 j = 0; j < uiReplacement; j++)
                pdest[uiOut++] = psub[j];
            i += uiNameLength - 1;
            bsubstituted = true;
        }
        else
            pdest[uiOut++] = *pCur;
    }
    pdest[uiOut] = 0;
    if (bsubstituted)
    {
        psrc = (char*)g_formHeap.Reallocate(psrc, uiOut + 4);
        char* pFrom = pdest;
        char* pTo = psrc;
        while ((*pTo++ = *pFrom++) != 0)
            ;
    }
    pdest[0] = 0;
    uiLength = uiOut;

    // Layout.
    SInt32 iSpaceEnd = 0;
    UInt32 uiPos = 0;
    for (UInt32 i = 0; psrc[i]; i++)
    {
        UInt8 cChar = psrc[i];
        if (cChar == 0x0B)
            continue;
        if (cChar == axData.cLineSep)
        {
            pdest[uiPos++] = cChar;
            if (uiPos >= uiCapacity)
            {
                uiCapacity = uiPos + 4;
                pdest = (char*)g_formHeap.Reallocate(pdest, uiCapacity);
            }
            iheight = (SInt32)(pFontData->fBaseLine + iheight + iExtra);
            axData.xLineWidths.Append(iwidth);
            if (imax_width < iwidth)
                imax_width = iwidth;
            iline_count++;
            iwidth = 0;
            iBreakIndex = 0;
        }
        else if (cChar == 9)
        {
            iwidth = (iwidth / 75 + 1) * 75;
            continue;
        }
        else
        {
            Font::ConvertCharacter((char&)cChar);
            FontLetter* pGlyph = &pFontData->pFontLetters[cChar];
            SInt32 iAdvance = (SInt32)(pGlyph->fSpacing + pGlyph->fWidth);
            iwidth += iAdvance;
            if (cChar == ' ')
            {
                iSpaceStart = iwidth - iAdvance;
                iSpaceEnd = iwidth;
                bsoftHyphen = false;
                iBreakIndex = uiPos;
            }
            else if (cChar == '~')
            {
                iSpaceStart = iwidth;
                iSpaceEnd = iwidth;
                bsoftHyphen = true;
                iwidth -= iAdvance;
                iBreakIndex = uiPos;
            }
            if (iwidth > axData.iWidth)
            {
                FontLetter* pHyphen = &pFontData->pFontLetters['-'];
                if (iBreakIndex)
                {
                    if (bsoftHyphen)
                    {
                        pdest = (char*)g_formHeap.Reallocate(pdest, uiCapacity + 4);
                        uiCapacity += 4;
                        memmove(pdest + iBreakIndex + 2, pdest + iBreakIndex, uiPos - iBreakIndex);
                        pdest[iBreakIndex + 1] = '\n';
                        pdest[iBreakIndex] = '-';
                        uiPos += 2;
                        iheight = (SInt32)(pFontData->fBaseLine + iheight + iExtra);
                        SInt32 iHyphen = (SInt32)(pHyphen->fSpacing + pHyphen->fWidth);
                        axData.xLineWidths.Append(iwidth - iHyphen);
                        if (imax_width < iwidth - iHyphen)
                            imax_width = iwidth - iHyphen;
#ifdef VIBLIVION
                        // Retail reads the heap byte before the buffer, which can index unmapped memory here.
                        pGlyph = &pFontData->pFontLetters[(UInt8)pdest[uiPos - 1]];
#else
                        // The retail code reads the byte before the buffer here, not the last character.
                        pGlyph = &pFontData->pFontLetters[(SInt8)pdest[-1]];
#endif
                        iwidth = (SInt32)(pGlyph->fSpacing + pGlyph->fWidth);
                        FontLetter* pCurrent = &pFontData->pFontLetters[cChar];
                        iwidth += (SInt32)(pCurrent->fSpacing + pCurrent->fWidth);
                    }
                    else
                    {
                        if (iBreakIndex == uiPos)
                            cChar = axData.cLineSep;
                        else
                            pdest[iBreakIndex] = axData.cLineSep;
                        iheight = (SInt32)(pFontData->fBaseLine + iheight + iExtra);
                        axData.xLineWidths.Append(iSpaceStart);
                        if (imax_width < iSpaceStart)
                            imax_width = iSpaceStart;
                        iwidth -= iSpaceEnd;
                    }
                    iline_count++;
                    iBreakIndex = 0;
                }
#ifdef VIBLIVION
                else if (uiPos)   // retail breaks before the first character too, through pdest[-1] (heap header)
#else
                else
#endif
                {
                    if (uiPos + 3 >= uiCapacity)
                    {
                        pdest = (char*)g_formHeap.Reallocate(pdest, uiPos + 6);
                        uiCapacity = uiPos + 6;
                    }
                    char ch = pdest[uiPos];
                    pdest[uiPos + 1] = pdest[uiPos - 1];
                    pdest[uiPos + 2] = ch;
                    pdest[uiPos] = '\n';
                    pdest[uiPos - 1] = '-';
                    uiPos += 2;
                    iheight = (SInt32)(pFontData->fBaseLine + iheight + iExtra);
                    SInt32 iHyphen = (SInt32)(pHyphen->fSpacing + pHyphen->fWidth);
                    axData.xLineWidths.Append(iwidth - iHyphen);
                    if (imax_width < iwidth - iHyphen)
                        imax_width = iwidth - iHyphen;
                    iline_count++;
#ifdef VIBLIVION
                    pGlyph = &pFontData->pFontLetters[(UInt8)pdest[uiPos - 1]];   // retail: signed, so chars >= 0x80 index before the table
#else
                    pGlyph = &pFontData->pFontLetters[(SInt8)pdest[uiPos - 1]];
#endif
                    iwidth = (SInt32)(pGlyph->fSpacing + pGlyph->fWidth);
                    FontLetter* pCurrent = &pFontData->pFontLetters[cChar];
                    iwidth += (SInt32)(pCurrent->fSpacing + pCurrent->fWidth);
                    iBreakIndex = 0;
                }
            }
            if (cChar != '~')
            {
                pdest[uiPos++] = cChar;
                if (uiPos >= uiCapacity)
                {
                    pdest = (char*)g_formHeap.Reallocate(pdest, uiPos + 4);
                    uiCapacity = uiPos + 4;
                }
            }
        }
        if (iLineEnd > 0 && iline_count > iLineEnd && uiPos)
        {
#ifdef VIBLIVION
            while (uiPos && pdest[uiPos] != axData.cLineSep)   // retail walks on below the buffer if hyphen breaks left no separator
#else
            while (pdest[uiPos] != axData.cLineSep)
#endif
                uiPos--;
            pdest[uiPos] = 0;
            iheight = (SInt32)(iheight - (pFontData->fBaseLine + iExtra));
            break;
        }
    }
    if (imax_width < iwidth)
        imax_width = iwidth;

    // Keep only the requested range of lines.
    if (pdest[0] && axData.iLineStart)
    {
        UInt32 uiKept = 0;
        SInt32 iLine = 0;
        for (UInt32 i = 0; i < uiPos; i++)
        {
            if (iLine >= axData.iLineStart && iLine < axData.iLineEnd)
                pdest[uiKept++] = pdest[i];
            if (pdest[i] == '\n')
                iLine++;
        }
        pdest[uiKept] = 0;
        uiPos = uiKept;
    }
    if (!pdest[0])
    {
        pdest[0] = ' ';
        pdest[1] = 0;
        uiPos = 1;
        iline_count = 1;
        iheight = (SInt32)pFontData->pFontLetters[' '].fHeight;
        iwidth = (SInt32)pFontData->pFontLetters[' '].fWidth;
    }
    axData.xLineWidths.Append(iwidth);
    if (imax_width < iwidth)
        imax_width = iwidth;
    pdest[uiPos] = 0;
    axData.xNewText.Set(pdest, 0);
    axData.iWidth = imax_width;
    axData.iHeight = iheight;
    axData.iLineStart = 0;
    axData.iLineEnd = iline_count;
    axData.iCharCount = uiPos;
    g_formHeap.FreeIfNotNull(psrc);
    g_formHeap.FreeIfNotNull(pdest);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00577690 XB1.2.1 0x822D2070 PC1.2 0x00577590 PC1.1 0x0056A9D0 PC1.0 0x0056ABD0 XB1.0 ?.
void FontManager::CharData::RevertToDefault()
{
    iFontIndex = 0;
    xColor = NiColorA(0.4588f, 0.2314f, 0.1294f, 1.0f);
    iJustification = 1;
    xFilename.Free();
    SetChar(' ');
}

// FUNCTION PC1.2.1 0x005765B0 XB1.2.1 ? PC1.2 0x005764B0 PC1.1 0x005685B0 PC1.0 0x005687B0 XB1.0 ?.
FontManager::TextPage::TextPage(TextDoc* apDoc, TextLine* apLine, SInt32 aiPageWidth, SInt32 aiPageHeight)
{
    iHeight = apLine->iRise + apLine->iDrop;
    iPageWidth = aiPageWidth;
    iPageHeight = aiPageHeight;
    pDoc = apDoc;
    xLines.AddTail(apLine);
    iLastFontHeight = 0x23;
    apLine->pPage = this;
    pCharsPerFont[0] = 0;
    pCharsPerFont[1] = 0;
    pCharsPerFont[2] = 0;
    pCharsPerFont[3] = 0;
    pCharsPerFont[4] = 0;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005757A0 XB1.2.1 0x822CBC70 PC1.2 0x005756A0 PC1.1 0x00567B30 PC1.0 0x00567CE0 XB1.0 ?.
Font::Font(SInt32 aiFontNum, char* apFilename, bool abLoad)
{
    pFontFile = 0;
    iRefCount = 0;
    pFontData = 0;
    if (apFilename)
    {
        UInt32 uiLength = strlen(apFilename);
        if (uiLength)
        {
            pFontFile = (char*)FormHeap_Allocate(uiLength + 1);
            strcpy(pFontFile, apFilename);
        }
        iFontNum = aiFontNum;
        if (abLoad)
            Load();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00576A30 XB1.2.1 0x822CE758 PC1.2 0x00576930 PC1.1 0x00569260 PC1.0 0x00569460 XB1.0 ?.
FontManager* FontManager::Instance()
{
    if (!pInstance)
        pInstance = new FontManager;
    return pInstance;
}

// FUNCTION PC1.2.1 0x00576420 XB1.2.1 0x822CE7B8 PC1.2 0x00576320 PC1.1 0x00568310 PC1.0 0x005684C0 XB1.0 ?.
FontManager::FontManager()
{
    pFont[0] = new Font(1, (char*)FontManager::sFont_1_Filename.String(), true);
    this->pFont[1] = new Font(2, (char*)FontManager::sFont_2_Filename.String(), true);
    pFont[2] = new Font(3, (char*)FontManager::sFont_3_Filename.String(), true);
    pFont[3] = new Font(4, (char*)FontManager::sFont_4_Filename.String(), true);
    pFont[4] = new Font(5, (char*)FontManager::sFont_5_Filename.String(), true);
    bUseNewFonts = 0;
#ifdef VIBLIVION
    for (SInt32 i = FONT_COUNT; i < FONT_SLOTS; i++)
        pFont[i] = 0;
    LoadExtraFonts();
#endif
}

#ifdef VIBLIVION
void FontManager::LoadExtraFonts()
{
    std::vector<std::string> files;
    WIN32_FIND_DATAA kFound;
    HANDLE hFind = FindFirstFileA("Data\\Fonts\\Extra\\*.fnt", &kFound);
    if (hFind == INVALID_HANDLE_VALUE)
        return;
    do
        files.push_back(kFound.cFileName);
    while (FindNextFileA(hFind, &kFound));
    FindClose(hFind);
    std::sort(files.begin(), files.end());
    SInt32 iIndex = 6;   // number 7, as in MenuQue
    for (const std::string& sFile : files)
    {
        if (iIndex >= FONT_SLOTS)
        {
            Warning("Only 25 extra fonts fit; '%s' and later ones are left out.", sFile.c_str());
            break;
        }
        Font* pExtra = new Font(iIndex + 1, (char*)("Data\\Fonts\\Extra\\" + sFile).c_str(), true);
        if (!pExtra->IsLoaded())
        {
            Warning("Can't load the font '%s'.", sFile.c_str());
            delete pExtra;
            continue;
        }
        pLineWrapDistance[iIndex] = (SInt32)(pExtra->GetFontHeight() > 1.0f ? pExtra->GetFontHeight() : 30.0f);
        pFont[iIndex++] = pExtra;
    }
}

std::string FontManager::GetFontName(SInt32 aiNumber)
{
    if (aiNumber < 1 || aiNumber > FONT_SLOTS || !pFont[aiNumber - 1] || !pFont[aiNumber - 1]->GetFilename())
        return "";
    std::string sName = pFont[aiNumber - 1]->GetFilename();
    size_t uiSlash = sName.find_last_of("\\/");
    if (uiSlash != std::string::npos)
        sName.erase(0, uiSlash + 1);
    size_t uiDot = sName.rfind('.');
    return uiDot == std::string::npos ? sName : sName.substr(0, uiDot);
}

SInt32 FontManager::GetFontNumber(const char* apName)
{
    for (SInt32 i = 1; i <= FONT_SLOTS; i++)
    {
        std::string sName = GetFontName(i);
        if (!sName.empty() && !_stricmp(sName.c_str(), apName))
            return i;
    }
    return 0;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00576AB0 XB1.2.1 0x822D0168 PC1.2 0x005769B0 PC1.1 0x0056A0C0 PC1.0 0x0056A2C0 XB1.0 ?.
void FontManager::TextDoc::Render(NiNode* apParent, TextData* apData)
{
    TextPage* ppage = 0;
    UInt32 uiPage = iPageNum;
    NiTListItem<TextPage*>* pos = xPages.GetHeadPos();
    while (pos && uiPage--)
        xPages.GetNext(pos);
    if (!pos)
        return;
    ppage = pos->m_element;
    SInt32 ptri_index[FONT_SLOTS];
    NiTriShape* pflats[FONT_SLOTS];
    for (SInt32 i = 0; i < FONT_SLOTS; i++)
    {
        ptri_index[i] = 0;
        pflats[i] = 0;
        SInt32 iCount = ppage->GetCharCountForFont(i);
        if (iCount > 0)
        {
            pflats[i] = FontManager::Instance()->GetFont(i)->MakeTriShape(iCount, NiColorA(117.0f / 255.0f, 59.0f / 255.0f, 33.0f / 255.0f, 1.0f));
            NiTriShape* ptri = pflats[i];
            ptri->SetTranslate(NiPoint3::ZERO);
        }
    }
    NiTList<NiTriShape*> ximages;
    if (ppage)
    {
        NiPoint3 xpos2 = NiPoint3::ZERO;
        float fX = 0.0f;
        for (NiTListItem<TextLine*>* pLineItem = ppage->xLines.m_pkHead; pLineItem && apData->iLines > 0; )
        {
            xpos2.x = fX;
            TextLine* pline = ppage->xLines.GetNext(pLineItem);
            SInt32 iWidth = 0;
            if (apData->bIsHypertext)
                iWidth = this->iPageWidth;
            if (pline->iJustify == 4)
                xpos2.x = (float)(iWidth - pline->iWidth);
            if (pline->iJustify == 2)
                xpos2.x = (float)((iWidth - pline->iWidth) / 2);
            xpos2.y = fX;
            xpos2.z -= pline->iSkippedSpace + pline->iRise;
            for (NiTListItem<CharData*>* pCharItem = pline->xChars.m_pkHead; pCharItem; )
            {
                CharData* pchar = pline->xChars.GetNext(pCharItem);
                Font* pfont = FontManager::Instance()->GetFont(pchar->iFontIndex);
                if (pchar->IsCharacter())
                {
                    NiPoint3 xpos = xpos2;
                    xpos.x = pchar->iX + xpos.x;
                    pfont->AddChar(&pfont->pFontData->pFontLetters[(UInt8)pchar->cChar], ptri_index[pchar->iFontIndex]++,
                                        pflats[pchar->iFontIndex], xpos, &pchar->xColor);
                }
                else
                {
                    NiPoint3 xpos = xpos2;
                    xpos.x = pchar->iX + xpos.x;
                    NiTriShape* ptri = FontManager::Instance()->MakeImage(BSStringT<char>(pchar->xFilename.m_data),
                        xpos, pchar->iWidth, pchar->iDrop + pchar->iRise);
                    if (ptri)
                        ximages.AddTail(ptri);
                }
            }
        }
        for (UInt32 a = 0; a < FONT_SLOTS; a++)
        {
            NiTriShape* ptri = pflats[a];
            if (ptri)
            {
                NiGeometryData* pData = ptri->GetModelData();
                pData->GetBound().ComputeFromData(pData->GetVertexCount(), pData->GetVertices());
                ptri->SetTranslate(NiPoint3::ZERO);
                ptri->UpdateProperties();
                ptri->UpdateEffects();
                ptri->Update(0.0f, true);
                apParent->AttachChild(ptri, true);
            }
        }
        while (ximages.GetSize())
        {
            NiTriShape* ptri = ximages.RemoveHead();
            NiGeometryData* pData = ptri->GetModelData();
            pData->GetBound().ComputeFromData(pData->GetVertexCount(), pData->GetVertices());
            ptri->SetTranslate(NiPoint3::ZERO);
            ptri->UpdateProperties();
            ptri->UpdateEffects();
            ptri->Update(0.0f, true);
            apParent->AttachChild(ptri, true);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005772A0 XB1.2.1 0x822D0BF8 PC1.2 0x005771A0 PC1.1 0x0056A580 PC1.0 0x0056A780 XB1.0 ?.
FontManager::TextLine* FontManager::TextLine::AddChar(CharData* apChar, bool abToFront)
{
    TextLine* pNewLine = 0;
    if (iWidth + apChar->iWidth > iPageWidth)
    {
        if (apChar->cChar != ' ')
        {
            NiTListItem<CharData*>* pItem = xChars.m_pkTail;
            while (pItem)
            {
                if (pItem->m_element->cChar == ' ')
                    break;
                xChars.GetPrev(pItem);
            }
            if (pItem)
            {
                pNewLine = new TextLine(pPage, apChar, 0, iPageWidth);
                pNewLine->iRise = pLineWrapDistance[apChar->iFontIndex];
                CharData* pMoved = xChars.RemoveTail();
                CharData* pLast = 0;
                while (xChars.GetSize() && pMoved->cChar != ' ')
                {
                    pNewLine->AddChar(pMoved, true);
                    pLast = xChars.RemoveTail();
                    iWidth -= pLast->iWidth;
                    pMoved = pLast;
                }
                if (pMoved)
                    delete pMoved;
            }
            else
            {
            pNewLine = new TextLine(pPage, apChar, 0, iPageWidth);
            pNewLine->iRise = pLineWrapDistance[apChar->iFontIndex];
            CharData* phyphen = new CharData(0, '-', NiColorA(0.4588f, 0.2314f, 0.1294f, 1.0f), 1);
            SInt32 iend_width = 0;
            while (xChars.GetSize() && phyphen->iWidth - iend_width + iWidth > iPageWidth)
            {
                CharData* pMoved = xChars.RemoveTail();
                pNewLine->AddChar(pMoved, true);
                iend_width += pMoved->iWidth;
            }
            iWidth -= iend_width;
            AddChar(phyphen, false);
            }
        }
        else
        {
            apChar->SetChar(0);
            pNewLine = new TextLine(pPage, apChar, 0, iPageWidth);
            pNewLine->iRise = pLineWrapDistance[apChar->iFontIndex];
        }
    }
    else
    {
    if (apChar->IsCharacter())
    {
        bool bAdjustLineHeight = false;
        if (!xChars.GetSize())
            iRise = pLineWrapDistance[apChar->iFontIndex];
        if (abToFront)
        {
            if (xChars.GetSize() && xChars.m_pkHead->m_element && apChar->iFontIndex != xChars.m_pkHead->m_element->iFontIndex)
                bAdjustLineHeight = true;
            apChar->iX = apChar->iLeadingEdge;
            iWidth = apChar->iWidth;
            for (NiTListItem<CharData*>* pItem = xChars.m_pkHead; pItem; )
            {
                CharData* pchar = xChars.GetNext(pItem);
                pchar->iX = pchar->iLeadingEdge + iWidth;
                iWidth += pchar->iWidth;
            }
        }
        else
        {
            if (xChars.GetSize() && xChars.m_pkTail->m_element && apChar->iFontIndex != xChars.m_pkTail->m_element->iFontIndex)
                bAdjustLineHeight = true;
            apChar->iX = apChar->iLeadingEdge + iWidth;
            iWidth += apChar->iWidth;
        }
        if (bAdjustLineHeight)
            iRise = iRise > apChar->iRise ? iRise : apChar->iRise;
        iDrop = iDrop > apChar->iDrop ? iDrop : apChar->iDrop;
    }
    else
    {
        if (abToFront)
        {
            apChar->iX = 0;
            iWidth = apChar->iWidth;
            for (NiTListItem<CharData*>* pItem = xChars.m_pkHead; pItem; )
            {
                CharData* pchar = xChars.GetNext(pItem);
                pchar->iX = pchar->iLeadingEdge + iWidth;
                iWidth += pchar->iWidth;
            }
        }
        else
        {
            apChar->iX = iWidth;
            iWidth += apChar->iWidth;
        }
        iRise = iRise > apChar->iRise ? iRise : apChar->iRise;
        iDrop = iDrop > apChar->iDrop ? iDrop : apChar->iDrop;
    }
    if (abToFront)
        xChars.AddHead(apChar);
    else
        xChars.AddTail(apChar);
    pPage->iWidth = pPage->iWidth > iWidth ? pPage->iWidth : iWidth;

    }

    return pNewLine;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00577270 XB1.2.1 ? PC1.2 0x00577170 PC1.1 0x0056AB00 PC1.0 0x0056AD00 XB1.0 ?.
void FontManager::Free()
{
    if (pInstance)
    {
        FontManager* pFontManager = pInstance;
        delete pFontManager;
        pInstance = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00573760 XB1.2.1 0x822CE928 PC1.2 0x00573680 PC1.1 0x00566CB0 PC1.0 0x00566E90 XB1.0 ?.
SInt32 FontManager::GetCharType(char acchar)
{
    switch (acchar)
    {
    case 0:
        return 0x20;
    case '<':
    case '{':
        return 1;
    case '>':
    case '}':
        return 2;
    case '"':
    case 0x27:
        return 8;
    case '=':
        return 0x10;
    }
    return acchar <= ' ' ? 4 : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00574E00 XB1.2.1 0x822CEB80 PC1.2 0x00574D00 PC1.1 0x00569300 PC1.0 0x00569500 XB1.0 ?.
BSStringT<char> FontManager::CollectTo(char* apSource, SInt32& aiIndex, SInt32 aebfMatches, SInt32 aebfInvMatches, SInt32& aeResultMatch,
    char& acResultChar, bool bKeep)
{
    BSStringT<char> presult;
    SInt32 itype = 0;
    char pbuf[2052];
    pbuf[0] = 0;
    for (;;)
    {
        acResultChar = apSource[aiIndex];
        UInt32 uiType = GetCharType(acResultChar);
        if (uiType & 0x20)
        {
            aeResultMatch = 0x20;
            break;
        }
        if (aebfMatches & uiType)
        {
            aeResultMatch = uiType;
            (aiIndex)++;
            break;
        }
        if (aebfInvMatches && !(aebfInvMatches & uiType))
        {
            acResultChar = apSource[aiIndex];
            aeResultMatch = GetCharType(acResultChar);
            break;
        }
        if (acResultChar != 0x0A && acResultChar != 0x0D && bKeep)
        {
            pbuf[itype] = apSource[aiIndex];
            itype++;
            pbuf[itype] = 0;
            if (itype > 2000)
            {
                presult.operator+=(pbuf);
                pbuf[0] = 0;
                itype = 0;
            }
        }
        (aiIndex)++;
    }
    presult.operator+=(pbuf);
    return presult;
}

// Lays out a marked up text (<IMG SRC WIDTH HEIGHT>, <DIV ALIGN>, <FONT FACE COLOR>, <BR>, <P>, <HR>, </FONT>)
// into pages; returns 0 when the text has no markup. The plain text is written back into apText and the layout
// metrics of the current page into apParams.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00577C10 XB1.2.1 0x822CECE0 PC1.2 0x00577B10 PC1.1 0x0056AFA0 PC1.0 0x0056B1A0 XB1.0 ?.
FontManager::TextDoc* FontManager::PrepHypertext(BSStringT<char>& axTextString, TextData& axData)
{
    UInt32 uiLength = axTextString.Length() + 1;
    char* psrc = (char*)g_formHeap.AllocateMemory(uiLength, 1);
    memset(psrc, 0, uiLength);
    strcpy(psrc, axTextString.m_data);
    SInt32 iindex = 0;
    SInt32 itype = 0;
    char cchar = 0;
    BSStringT<char> xtext;
    BSStringT<char> xtag;
    BSStringT<char> xsubtag;
    BSStringT<char> xsubval;
    BSStringT<char> xoutput;
    CharData xchar(0, ' ', NiColorA(0.4588f, 0.2314f, 0.1294f, 1.0f), 1);
    bool bimage = false;
    SInt32 inew_line = 0;
    bool bnew_page = false;
    TextDoc* pdocument = 0;
    CollectTo(psrc, iindex, 0, 4, itype, cchar, false);
    if (itype == 1)
    {
        pdocument = new TextDoc(axData.iWidth, axData.iHeight, axData.iPageNum);
        iindex = 0;
        for (;;)
        {
            xtext = CollectTo(psrc, iindex, 1, 0, itype, cchar, true);
            char* pToken = xtext.m_data;
            if (pToken)
            {
                if (bimage)
                {
                    bimage = false;
                    xchar.cChar = 0;
                    pdocument->AddChar(xchar.Copy(), inew_line, bnew_page);
                    inew_line = 0;
                    bnew_page = false;
                    xchar.xFilename = "";
                }
                xoutput.operator+=(pToken);
                for (UInt32 c = 0; c < xtext.Length(); c++)
                {
                    xchar.SetChar(pToken[c]);
                    pdocument->AddChar(xchar.Copy(), inew_line, bnew_page);
                    inew_line = 0;
                    bnew_page = false;
                }
            }
            if (itype & 0x20)
                break;
            xtag = CollectTo(psrc, iindex, 6, 0, itype, cchar, true);
            for (UInt32 i = 0; i < xtag.Length(); i++)
            {
                xtag[i] = toupper(xtag[i]);
            }
            if (itype & 0x20)
                break;
            if (itype & 4)
            {
                do
                {
                    CollectTo(psrc, iindex, 0, 4, itype, cchar, false);
                    if (itype & 0x22)
                        break;
                    xsubtag = CollectTo(psrc, iindex, 0x16, 0, itype, cchar, true);
                    for (UInt32 i = 0; i < xsubtag.Length(); i++)
                    {
                        xsubtag[i] = toupper(xsubtag[i]);
                    }
                    if (itype & 0x22)
                        break;
                    if (itype & 4)
                        xsubval = "true";
                    else
                    {
                        CollectTo(psrc, iindex, 0, 4, itype, cchar, false);
                        if (itype & 0x22)
                            break;
                        if (itype == 8)
                        {
                            iindex++;
                            xsubval = CollectTo(psrc, iindex, 0xA, 0, itype, cchar, true);
                            cchar = psrc[iindex++];
                            itype = GetCharType(cchar);
                        }
                        else
                        {
                            xsubval = CollectTo(psrc, iindex, 6, 0, itype, cchar, true);
                            for (UInt32 i = 0; i < xsubval.Length(); i++)
                            {
                                xsubval[i] = toupper(xsubval[i]);
                            }
                        }
                    }
                    if (xtag == "IMG")
                    {
                        bimage = true;
                        if (xsubtag == "SRC")
                            xchar.xFilename = xsubval;
                        else if (xsubtag == "WIDTH")
                            sscanf(xsubval.m_data, "%i", &xchar.iWidth);
                        else if (xsubtag == "HEIGHT")
                        {
                            sscanf(xsubval.m_data, "%i", &xchar.iRise);
                            xchar.iDrop = 0;
                        }
                    }
                    else if (bimage)
                    {
                        bimage = false;
                        xchar.cChar = 0;
                        pdocument->AddChar(xchar.Copy(), inew_line, bnew_page);
                        inew_line = 0;
                        bnew_page = false;
                        xchar.xFilename = "";
                    }
                    if (xtag == "DIV")
                    {
                        inew_line++;
                        if (xsubtag == "ALIGN")
                        {
                            if (xsubval == "LEFT")
                                xchar.iJustification = 1;
                            else if (xsubval == "CENTER")
                                xchar.iJustification = 2;
                            else if (xsubval == "RIGHT")
                                xchar.iJustification = 4;
                        }
                    }
                    else if (xtag == "FONT")
                    {
                        if (xsubtag == "FACE")
                        {
                            for (SInt32 i = 0; i < FONT_SLOTS; i++)
                            {
#ifdef VIBLIVION
                                if (!pFont[i])
                                    continue;
#endif
                                if (!_stricmp(xsubval.m_data, GetFont(i)->GetFilename()) || i + 1 == atol(xsubval.m_data))
                                {
                                    xchar.SetFont(i);
                                    break;
                                }
                            }
                        }
                        if (xsubtag == "COLOR" && xsubval.Length() == 6)
                        {
                            const char* pValue = xsubval.m_data;
                            SInt32 r = (toupper(pValue[0]) >= 'A' ? toupper(pValue[0]) - 0x37 : toupper(pValue[0]) - 0x30) * 16;
                            r += toupper(pValue[1]) >= 'A' ? toupper(pValue[1]) - 0x37 : toupper(pValue[1]) - 0x30;
                            r = r > 0 ? r : 0;
                            r = r < 0xFF ? r : 0xFF;
                            SInt32 g = (toupper(pValue[2]) >= 'A' ? toupper(pValue[2]) - 0x37 : toupper(pValue[2]) - 0x30) * 16;
                            g += toupper(pValue[3]) >= 'A' ? toupper(pValue[3]) - 0x37 : toupper(pValue[3]) - 0x30;
                            g = g > 0 ? g : 0;
                            g = g < 0xFF ? g : 0xFF;
                            SInt32 b = (toupper(pValue[4]) >= 'A' ? toupper(pValue[4]) - 0x37 : toupper(pValue[4]) - 0x30) * 16;
                            b += toupper(pValue[5]) >= 'A' ? toupper(pValue[5]) - 0x37 : toupper(pValue[5]) - 0x30;
                            b = b > 0 ? b : 0;
                            b = b < 0xFF ? b : 0xFF;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                            NiColorA xcolor((float)(r / 255.0f), (float)(g / 255.0f),
                                (float)(b / 255.0f), 1.0f);
#else
                            NiColorA xcolor((float)(r / 255.0), (float)(g / 255.0),
                                (float)(b / 255.0), 1.0f);
#endif
                            xchar.xColor = xcolor;
                        }
                    }
                } while (!(itype & 0x22));
            }
            if (xtag == "BR")
                inew_line++;
            else if (xtag == "P")
                inew_line += 2;
            else if (xtag == "HR")
            {
                if (axData.iHeight == 0x7FFFFFFF)
                    inew_line += 2;
                else
                {
                    bnew_page = true;
                    inew_line = 0;
                }
            }
            else if (xtag == "/FONT")
                xchar.RevertToDefault();
        }
        axTextString = xoutput;
    }
    g_formHeap.FreeIfNotNull(psrc);
    if (pdocument)
    {
        axData.bIsHypertext = true;
        axData.iNumPages = pdocument->xPages.GetSize();
        if (pdocument->xPages.GetSize())
        {
            TextPage* ppage = pdocument->CurrentPage();
            if (ppage)
            {
                axData.iHeight = 0;
                axData.iWidth = 0;
                for (NiTListIterator kPos = ppage->xLines.GetHeadPos(); kPos; )
                {
                    TextLine* pline = ppage->xLines.GetNext(kPos);
                    axData.iHeight += pline->iSkippedSpace + pline->iRise;
                    axData.iWidth = axData.iWidth > pline->iWidth ? axData.iWidth : pline->iWidth;
                }
                axData.iNumLines = ppage->xLines.GetSize();
            }
        }
    }
    return pdocument;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00578960 XB1.2.1 0x822CFCC8 PC1.2 0x00578860 PC1.1 0x0056BCB0 PC1.0 0x0056BEB0 XB1.0 ?.
FontManager::TextDoc* FontManager::PrepText(BSStringT<char>& axTextString, TextData& axData)
{
    char* pText = axTextString.m_data;
    if (!pText)
        return 0;
    SInt32 iWrapWidth = axData.iWidth;
    if (iWrapWidth < 2)
        axData.iWidth = 0x7FFFFFFF;
    if (axData.iHeight < 2)
        axData.iHeight = 0x7FFFFFFF;
    TextDoc* pDoc = PrepHypertext(axTextString, axData);
    if (pDoc)
        return pDoc;
    pDoc = new TextDoc(axData.iWidth, axData.iHeight, axData.iPageNum);
    CharData xchar(0, ' ', NiColorA(0.4588f, 0.2314f, 0.1294f, 1.0f), 1);
    xchar.RevertToDefault();
    xchar.iFontIndex = axData.iDefaultFont;
    xchar.xColor = axData.xColor;
    xchar.iJustification = axData.iJustification;
    if (axTextString.Length() <= 0)
        axTextString.Set(" ", 0);
    axData.xNewText = axTextString;
    SInt32 iBreaks = 0;
    for (UInt32 i = 0; i < axTextString.GetLength(); i++)
    {
        UInt8 cChar = axTextString.m_data[axTextString.m_data ? i : 0];
        Font::ConvertCharacter((char&)cChar);
        if (cChar == (char)axData.cLineSep)
            iBreaks++;
        else if (cChar == 9 || cChar >= ' ')
        {
            xchar.SetChar(cChar);
            pDoc->AddChar(xchar.Copy(), iBreaks, false);
            iBreaks = 0;
        }
    }
    axData.bIsHypertext = false;
    axData.iNumPages = 0;
    axData.iWidth = 0;
    axData.iHeight = 0;
    axData.iNumLines = 0;
    if (pDoc)
    {
        axData.iNumPages = pDoc->xPages.GetSize();
        if (pDoc->xPages.GetSize())
        {
            TextPage* pPage = pDoc->CurrentPage();
            if (pPage)
            {
                axData.iHeight = 0;
                axData.iWidth = 0;
                for (NiTListIterator kPos = pPage->xLines.GetHeadPos(); kPos; )
                {
                    TextLine* pLine = pPage->xLines.GetNext(kPos);
                    axData.iHeight += pLine->iSkippedSpace + pLine->iRise;
                    axData.iWidth = axData.iWidth > pLine->iWidth ? axData.iWidth : pLine->iWidth;
                }
                axData.iNumLines = pPage->xLines.GetSize();
            }
        }
    }
    return pDoc;
}

// FUNCTION PC1.2.1 0x00577A10 XB1.2.1 ? PC1.2 0x00577910 PC1.1 0x0056AD10 PC1.0 0x0056AF10 XB1.0 ?.
FontManager::TextPage::TextPage(TextDoc* apDoc, CharData* apChar, SInt32 aiPageWidth, SInt32 aiPageHeight)
{
    iPageWidth = aiPageWidth;
    iPageHeight = aiPageHeight;
    pDoc = apDoc;
    iHeight = 0;
    for (SInt32 i = 0; i < FONT_SLOTS; i++)
        pCharsPerFont[i] = 0;
    iLastFontHeight = 0x23;
    AddChar(apChar, 0);
}

// Name src: FNV PDB. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00578C10 XB1.2.1 0x822D0040 PC1.2 0x00578B10 PC1.1 0x0056BF70 PC1.0 0x0056C170 XB1.0 ?.
bool FontManager::CreateText(BSStringT<char> axTextString, TextData& axTextData, NiNode* apNode)
{
    {
    BSStringT<char> xtext(axTextString.m_data);
    TextDoc* pdocument = PrepText(xtext, axTextData);
    if (pdocument)
    {
        pdocument->Render(apNode, &axTextData);
        delete pdocument;
    }
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00577B40 XB1.2.1 0x822D0800 PC1.2 0x00577A40 PC1.1 0x0056AE40 PC1.0 0x0056B040 XB1.0 ?.
void FontManager::TextDoc::AddChar(CharData* apChar, SInt32 aiNewLines, bool abNewPage)
{
    TextPage* ppage;
    if (xPages.GetSize() && !abNewPage)
        ppage = xPages.GetTail()->AddChar(apChar, aiNewLines);
    else
        ppage = new TextPage(this, apChar, iPageWidth, iPageHeight);
    if (ppage)
        xPages.AddTail(ppage);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00577840 XB1.2.1 0x822D0918 PC1.2 0x00577740 PC1.1 0x0056AB30 PC1.0 0x0056AD30 XB1.0 ?.
FontManager::TextPage* FontManager::TextPage::AddChar(CharData* apChar, SInt32 aiNewLines)
{
    SInt32 iskipped = 0;
    if (aiNewLines > 1)
    {
        SInt32 iExtra = aiNewLines - 1;
        aiNewLines -= iExtra;
        iskipped = iLastFontHeight * iExtra;
    }
    TextLine* pline;
    if (xLines.GetSize() != 0 && aiNewLines == 0)
        pline = xLines.GetTail()->AddChar(apChar, false);
    else
        pline = new TextLine(this, apChar, iskipped, iPageWidth);
    if (apChar && (apChar->IsCharacter()))
    {
        FontLetter* pGlyph = &FontManager::Instance()->GetFont(apChar->iFontIndex)->pFontData->pFontLetters[(UInt8)apChar->cChar];
        UInt32 iFontIndex = apChar->iFontIndex;
        iLastFontHeight = (SInt32)(pGlyph->fHeight - pGlyph->fTopEdge + FontManager::Instance()->GetFont(iFontIndex)->pFontData->fBaseLine);
    }
    if (pline)
    {
        TextPage* ppage = this;
        const SInt32& iLineRise = pline->iRise;
        if ((SInt32)((pline->iSkippedSpace + iLineRise) + iHeight) > (SInt32)iPageHeight)
        {
            pline->iSkippedSpace = 0;
            ppage = new TextPage(pDoc, pline, iPageWidth, iPageHeight);
            ppage->iHeight = iLineRise;
            pline->pPage = ppage;
        }
        else
        {
            xLines.AddTail(pline);
            iHeight += pline->iSkippedSpace + iLineRise;
        }
        if (apChar->IsCharacter())
            ppage->pCharsPerFont[apChar->iFontIndex]++;
        if (ppage != this)
            return ppage;
    }
    else if (apChar && (apChar->IsCharacter()))
        ++pCharsPerFont[apChar->iFontIndex];
    return 0;
}

// FUNCTION PC1.2.1 0x005771C0 XB1.2.1 ? PC1.2 0x005770C0 PC1.1 0x0056AA50 PC1.0 0x0056AC50 XB1.0 ?.
FontManager::TextLine::~TextLine()
{
    while (xChars.GetSize())
    {
        CharData* pChar = xChars.RemoveHead();
        delete pChar;
    }
}

// FUNCTION PC1.2.1 0x00577AA0 XB1.2.1 ? PC1.2 0x005779A0 PC1.1 0x0056ADA0 PC1.0 0x0056AFA0 XB1.0 ?.
FontManager::TextDoc::~TextDoc()
{
    while (xPages.GetSize())
    {
        TextPage* pPage = xPages.RemoveHead();
        delete pPage;
    }
}

// FUNCTION PC1.2.1 0x00574F80 XB1.2.1 ? PC1.2 0x00574E80 PC1.1 F0x00567A60 PC1.0 F0x00568610 XB1.0 ?.
// FUNCTION PC1.2.1 0x005756F0 XB1.2.1 ? PC1.2 0x005755F0 PC1.1 F0x00567970 PC1.0 F0x00567B90 XB1.0 ?.
// FUNCTION PC1.2.1 0x00575700 XB1.2.1 ? PC1.2 0x00575600 PC1.1 F0x005679C0 PC1.0 F0x00567BE0 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00574200 XB1.2.1 0x822CD940 PC1.2 0x00574100 PC1.1 0x00567C80 PC1.0 0x00567E30 XB1.0 ?.
NiTriShape* Font::MakeTriShape(SInt32 aiChars, const NiColorA& axColor)
{
    SInt32 iverts = aiChars * 4;
    NiPoint3* pvertices = new NiPoint3[iverts];
    NiPoint3* pnormals = new NiPoint3[iverts];
    NiPoint2* ptextures = new NiPoint2[iverts];
    NiColorA* pColors = new NiColorA[iverts];
    // The quads face -y.
    for (SInt32 n = 0; n < iverts; n++)
    {
        pColors[n] = axColor;
        pnormals[n] = NiPoint3(0.0f, -1.0f, 0.0f);
    }
    UInt16* pvert_order = new UInt16[aiChars * 6];
    NiTriShape*pshape = new BSScissorTriShape(iverts, pvertices, pnormals, pColors, ptextures, 1, NiGeometryData::NBT_METHOD_NONE,
        aiChars * 2, pvert_order, 0, 0, 0, 0);
    pshape->AttachProperty(pTextureData[0]);
    pshape->UpdateProperties();
    return pshape;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00573950 XB1.2.1 ? PC1.2 0x00573870 PC1.1 0x00566E90 PC1.0 0x00567070 XB1.0 ?.
void Font::KillData()
{
    SInt32 n = 0;
    if (pFontData)
    {
        NiPointer<NiTexturingProperty>* pTexture = pTextureData;
        for (; pFontData && n < pFontData->iTextureCount; n++, pTexture++)
            *pTexture = 0;
    }
    delete pFontData;
    pFontData = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005739C0 XB1.2.1 0x822CBF20 PC1.2 0x005738E0 PC1.1 0x005669F0 PC1.0 0x00566BD0 XB1.0 ?.
SInt32 Font::GetStringDimensions(const char* apTextString, float& afX, float& afY, SInt32 aiCharsToDo,
                                                  float afMaxWidth, bool abUseParagraphHeight, UInt32 aiStart)
{
    SInt32 inum_lines = 1;
    afX = 0.0f;
    afY = fFontHeight;
    float fMaxX = 0.0f;
    if (apTextString[aiStart])
    {
        const char* pText = apTextString + aiStart;
        do
        {
            if (aiCharsToDo == 0)
                break;
            if (aiCharsToDo > 0)
                aiCharsToDo--;
            UInt8 cChar = FontManager_FoldQuote((UInt8)*pText);
            if (cChar > 0x100)
                cChar = 0;
            if (cChar == 9)
            {
                afX = (75.0f - fmod(afX, 75.0f)) + afX;
            }
            else
            {
                UInt32 a = cChar;
                FontLetter* pGlyph = &pFontData->pFontLetters[a];
                afX = pGlyph->fLeadingEdge + pGlyph->fWidth + pGlyph->fSpacing + afX;
            }
            pText++;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            char cNext = *pText;
            if (cNext == 0x0A)
#else
            if (*pText == 0x0A)
#endif
            {
                if (afX > fMaxX)
                    fMaxX = afX;
                if (abUseParagraphHeight)
                    afY = pFontData->fBaseLine + afY;
                else
                    afY = afY + fFontHeight;
                if (aiCharsToDo == -2)
                    break;
                afX = 0.0f;
                inum_lines++;
            }
            if (afMaxWidth != 0.0f)
            {
                if (*pText && aiCharsToDo != 0)
                {
                    float fAdvance;
                    UInt8 ucNext = FontManager_FoldQuote((UInt8)*pText);
                    if (ucNext > 0x100)
                        ucNext = 0;
                    if (ucNext == 9)
                    {
                        fAdvance = 75.0f - fmod(afX, 75.0f);
                    }
                    else
                    {
                        UInt32 a = ucNext;
                        FontLetter* pGlyph = &pFontData->pFontLetters[a];
                        fAdvance = pGlyph->fLeadingEdge + pGlyph->fWidth + pGlyph->fSpacing;
                    }
                    if (afX + fAdvance > afMaxWidth)
                    {
                        if (abUseParagraphHeight)
                            afY = pFontData->fBaseLine + afY;
                        else
                            afY = afY + fFontHeight;
                        if (aiCharsToDo == -2)
                            break;
                        afX = 0.0f;
                        inum_lines++;
                    }
                }
            }
        } while (*pText);
    }
    if (fMaxX > afX)
        afX = fMaxX;
    return inum_lines;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00573F10 XB1.2.1 0x822CD5B0 PC1.2 0x00573E10 PC1.1 0x00566F00 PC1.0 0x005670E0 XB1.0 ?.
void Font::AddChar(FontLetter* apLetter, SInt32 aiVert, NiTriShape* apShape, NiPoint3& axPos, const NiColorA* apColor)
{
    FontLetter* pGlyph = apLetter;
    axPos.x += pGlyph->fLeadingEdge;
    static FontPoint3 kNormal(0.0f, 0.0f, -1.0f);
    SInt32 iindex = aiVert * 4;
    NiTriShapeData* pData = (NiTriShapeData*)apShape->GetModelData();
    NiPoint3* pVertices = pData->GetVertices() + iindex;
    pVertices[0] = FontPoint3(axPos.x, axPos.y, pGlyph->fTopEdge + axPos.z);
    pVertices[1] = FontPoint3(axPos.x, axPos.y, pGlyph->fTopEdge + axPos.z - pGlyph->fHeight);
    pVertices[2] = FontPoint3(pGlyph->fWidth + axPos.x, axPos.y, pGlyph->fTopEdge + axPos.z);
    pVertices[3] = FontPoint3(pGlyph->fWidth + axPos.x, axPos.y, pGlyph->fTopEdge + axPos.z - pGlyph->fHeight);
    NiPoint3* pnormals = ((NiTriShapeData*)apShape->GetModelData())->GetNormals();
    if (pnormals)
    {
        pnormals += iindex;
        pnormals[0] = kNormal;
        pnormals[1] = kNormal;
        pnormals[2] = kNormal;
        pnormals[3] = kNormal;
    }
    if (apColor)
    {
        NiColorA* pcolors = ((NiTriShapeData*)apShape->GetModelData())->GetColors() + iindex;
        pcolors[0] = *apColor;
        pcolors[1] = *apColor;
        pcolors[2] = *apColor;
        pcolors[3] = *apColor;
    }
    NiPoint2* ptextures = ((NiTriShapeData*)apShape->GetModelData())->GetTextures() + iindex;
    ptextures[0] = FontPoint2(pGlyph->pMapping[0].fU, pGlyph->pMapping[0].fV);
    ptextures[1] = FontPoint2(pGlyph->pMapping[2].fU, pGlyph->pMapping[2].fV);
    ptextures[2] = FontPoint2(pGlyph->pMapping[1].fU, pGlyph->pMapping[1].fV);
    ptextures[3] = FontPoint2(pGlyph->pMapping[3].fU, pGlyph->pMapping[3].fV);
    UInt16* pTriangles = ((NiTriShapeData*)apShape->GetModelData())->GetTriList() + aiVert * 6;
    pTriangles[0] = (UInt16)iindex;
    pTriangles[1] = (UInt16)(iindex + 1);
    pTriangles[2] = (UInt16)(iindex + 2);
    pTriangles[3] = (UInt16)(iindex + 2);
    pTriangles[4] = (UInt16)(iindex + 1);
    pTriangles[5] = (UInt16)(iindex + 3);
    float fAdvance = pGlyph->fWidth > 0.0f ? pGlyph->fSpacing : 0.0f;
    axPos.x = pGlyph->fWidth + fAdvance + axPos.x;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
SInt32 HavokPrintf(UInt32 auiLevel, const char* apFormat, ...);
#endif

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822CDCC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void FontData::Endian()
{
    NiEndian::Swap32((char*)&fBaseLine, 1);
    NiEndian::Swap32((char*)&iTextureCount, 1);
    for (SInt32 i = 0; i < 256; i++)
    {
        FontLetter& kL = pFontLetters[i];
        NiEndian::Swap32((char*)&kL.iTextureIndex, 1);
        for (SInt32 j = 0; j < 4; j++)
        {
            NiEndian::Swap32((char*)&kL.pMapping[j].fU, 1);
            NiEndian::Swap32((char*)&kL.pMapping[j].fV, 1);
        }
        NiEndian::Swap32((char*)&kL.fWidth, 1);
        NiEndian::Swap32((char*)&kL.fHeight, 1);
        NiEndian::Swap32((char*)&kL.fLeadingEdge, 1);
        NiEndian::Swap32((char*)&kL.fSpacing, 1);
        NiEndian::Swap32((char*)&kL.fTopEdge, 1);
    }
    for (SInt32 i = 0; i < iTextureCount; i++)
        NiEndian::Swap32((char*)&pTextureFiles[i].iType, 1);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005744E0 XB1.2.1 0x822CDDA0 PC1.2 0x005743E0 PC1.1 0x00567230 PC1.0 0x00567410 XB1.0 ?.
void Font::Load()
{
    if (!GetRefCount() && pFontFile)
    {
        {
            BSFile* pfontFile = FileFinder::GetBSFile(pFontFile, NiFile::READ_ONLY, 0x2800, 0x80);
            if (!pfontFile || !pfontFile->m_bGood)
            {
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                Warning("Font file not found: %s. \n", pFontFile);
#else
                // 1.1 change: font load errors go to the warning log instead of the debug printf.
                HavokPrintf(1, "Font file not found: %s. \n", pFontFile);
#endif
                if (pfontFile)
                    delete pfontFile;
                return;
            }
            pFontData = (FontData*)FormHeap_Allocate(sizeof(FontData));
#ifdef VIBLIVION
            memset(pFontData, 0, sizeof(FontData));
            pfontFile->ReadBytes(pFontData, min((UInt32)pfontFile->GetSize(), (UInt32)sizeof(FontData)));
#else
            pfontFile->ReadBytes(pFontData, pfontFile->GetSize());
#endif
            delete pfontFile;
#ifdef XENON
            pFontData->Endian();
#endif

            FontData* pData = pFontData;
            fFontHeight = 0.0f;
            float fmax_height = 0.0f;
            fMaxDrop = 0.0f;
            for (SInt32 i = 0; i < 256; i++)
            {
                FontLetter& kL = pData->pFontLetters[i];
                float fDrop = pData->fBaseLine - kL.fTopEdge;
                float fAbove = fDrop;
                fAbove += kL.fHeight;
                fFontHeight = fFontHeight > fAbove ? fFontHeight : fAbove;
                fmax_height = fmax_height > kL.fHeight ? fmax_height : kL.fHeight;
                fMaxDrop = fMaxDrop < (kL.fTopEdge - kL.fHeight) ? fMaxDrop : (kL.fTopEdge - kL.fHeight);
            }
            FontLetter* pSpace = &pData->pFontLetters[' '];
            float fWidth = pSpace->fWidth;
            pSpace->fWidth = pSpace->fSpacing;
            pFontData->pFontLetters[' '].fSpacing = fWidth;
            pFontData->pFontLetters[' '].fHeight = fmax_height;
            pFontData->pFontLetters[' '].fTopEdge = fMaxDrop + fmax_height;
            pFontData->pFontLetters[127].fWidth = pFontData->pFontLetters[124].fWidth;
            pFontData->pFontLetters[127].fLeadingEdge = pFontData->pFontLetters[124].fLeadingEdge;
            pFontData->pFontLetters[127].fSpacing = pFontData->pFontLetters[124].fSpacing;
            pFontData->pFontLetters[127].fHeight = pFontData->pFontLetters[124].fHeight;
            pFontData->pFontLetters[127].fTopEdge = pFontData->pFontLetters[124].fTopEdge;
            pFontData->pFontLetters[0].fWidth = 0.0f;
            pFontData->pFontLetters[0].fSpacing = 0.0f;
            pFontData->pFontLetters[0].fHeight = fmax_height;
            pFontData->pFontLetters[0].fTopEdge = fMaxDrop + fmax_height;
            pFontData->pFontLetters[0].pMapping[0].fU = 0.0f;
            pFontData->pFontLetters[0].pMapping[1].fU = 0.0f;
            pFontData->pFontLetters[0].pMapping[2].fU = 0.0f;
            pFontData->pFontLetters[0].pMapping[3].fU = 0.0f;
            pFontData->pFontLetters[0].pMapping[0].fV = 0.0f;
            pFontData->pFontLetters[0].pMapping[1].fV = 0.0f;
            pFontData->pFontLetters[0].pMapping[2].fV = 0.0f;
            pFontData->pFontLetters[0].pMapping[3].fV = 0.0f;

            if (pFontData->iTextureCount > 8)
            {
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                Warning("Too many font textures for %s.\nMax textures is %d yours has %d.\n", pFontFile, 8,
                        pFontData->iTextureCount);
#else
                // 1.1 change: font load errors go to the warning log instead of the debug printf.
                HavokPrintf(1, "Too many font textures for %s.\nMax textures is %d yours has %d.\n", pFontFile, 8,
                             pFontData->iTextureCount);
#endif
                return;
            }
            for (SInt32 k = 0; k < pFontData->iTextureCount; k++)
            {
                char message[1024];
#ifdef VIBLIVION
                snprintf(message, sizeof(message), "Data\\Fonts\\%s%s.tex", iFontNum > FONT_COUNT ? "Extra\\" : "",
                         pFontData->pTextureFiles[k].pFilename);
#else
                sprintf(message, "%s\\%s.tex", XENON_DATA_ROOT "Data\\Fonts", pFontData->pTextureFiles[k].pFilename);
#endif
                BSFile* ptexFile = FileFinder::GetBSFile(message, NiFile::READ_ONLY, 0x2800, 0x80);
                if (!ptexFile || !ptexFile->m_bGood)
                {
#if OBLIVION_VERSION >= OBLIVION_1_1_425
                    Warning("Font file not found: %S. \n", message);
#else
                    // 1.1 change: font load errors go to the warning log instead of the debug printf.
                    HavokPrintf(1, "Font file not found: %S. \n", message);
#endif
                    if (ptexFile)
                        delete ptexFile;
                    return;
                }
                UInt32 auiSize[2];
                {
                    UInt32 uiComponent = 1;
                    ptexFile->BinaryRead(auiSize, 8, &uiComponent, 1);
                }
#ifdef XENON  // texture headers are little-endian
                NiEndian::Swap32((char*)&auiSize[0], 1);
                NiEndian::Swap32((char*)&auiSize[1], 1);
#endif
                NiPixelData* ptex_data = new NiPixelData(auiSize[0], auiSize[1], NiPixelFormat::RGBA32, 1, 1);
                void* pPixelBuf = ptex_data->GetPixels();
                {
                    UInt32 uiComponent = 1;
                    ptexFile->BinaryRead(pPixelBuf, auiSize[0] * auiSize[1] * 4, &uiComponent, 1);
                }
                NiTexturingProperty* pprop = new NiTexturingProperty(ptex_data);
                pprop->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
                pTextureData[k] = pprop;
                delete ptexFile;
            }
        }
    }
    iRefCount++;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00573C10 XB1.2.1 0x822CC198 PC1.2 0x00573B30 PC1.1 0x00566C20 PC1.0 0x00566E00 XB1.0 ?.
void Font::GetLineOffsets(const char* apTextString, float& afX, float& afY, SInt32 aiFlags, UInt32 aiStart)
{
    float fX;
    switch (aiFlags & 0xF)
    {
    case 2:
        GetStringDimensions(apTextString, fX, afY, -2, afX, false, aiStart);
        afX = -fX * 0.5f;
        return;
    case 4:
        GetStringDimensions(apTextString, fX, afY, -2, afX, false, aiStart);
        afX = -fX;
        return;
    }
    afX = 0.0f;
}

// FUNCTION PC1.2.1 0x00573E70 XB1.2.1 0x822CBD38 PC1.2 0x00573D70 PC1.1 0x00567BF0 PC1.0 0x00567DA0 XB1.0 ?.
Font::~Font()
{
    // GLOBAL PC1.2.1 0x00B3A6B8 XB1.2.1 ? PC1.2 0x00B3A6B8 PC1.1 0x00AFA900 PC1.0 0x00AE13B0 XB1.0 ?. Name src: inferred
    static UInt32 g_uiFontScratchSize;
    // GLOBAL PC1.2.1 0x00B3A6B4 XB1.2.1 ? PC1.2 0x00B3A6B4 PC1.1 0x00AFA8FC PC1.0 0x00AE13AC XB1.0 ?. Name src: inferred
    static void* g_pFontScratch;
    g_formHeap.FreeIfNotNull(g_pFontScratch);
    g_uiFontScratchSize = 0;
    g_pFontScratch = 0;
    KillData();
    delete pFontFile;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00574FB0 XB1.2.1 ? PC1.2 0x00574EB0 PC1.1 0x005678E0 PC1.0 0x00567AC0 XB1.0 ?.
SInt32 FontManager::TextPage::GetCharCountForFont(SInt32 aiFont)
{
    SInt32 iCount = 0;
    for (NiTListItem<TextLine*>* pLineItem = xLines.m_pkHead; pLineItem; )
    {
        TextLine*& rpLine = pLineItem->m_element;
        pLineItem = pLineItem->m_pkNext;
        TextLine* pLine = rpLine;
        if (!pLine)
            continue;
        for (NiTListItem<CharData*>* pCharItem = pLine->xChars.m_pkHead; pCharItem; )
        {
            CharData*& rpChar = pCharItem->m_element;
            pCharItem = pCharItem->m_pkNext;
            CharData* pChar = rpChar;
            if (pChar && (!pChar->xFilename.m_data || !*pChar->xFilename.m_data) && pChar->iFontIndex == aiFont)
                iCount++;
        }
    }
    return iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float Font::GetMaxDrop() const
{
    return fMaxDrop;
}

// Inserts line breaks into a text so it fits a width, returning the line count.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00574A80 XB1.2.1 0x822CE2A0 PC1.2 0x00574980 PC1.1 0x00567F40 PC1.0 0x005680F0 XB1.0 ?.
SInt32 Font::LineBreakText(BSStringT<char>& axTextString, SInt32& aiWidth, SInt32& aiHeight, bool abSkipHyperLinkedCharacters, char acEolChar)
{
    if (axTextString.m_data && pFontData)
    {
    UInt32 iindex = 0;
    SInt32 iindex_width = 0;
    SInt32 imax_width = 0;
    SInt32 iheight = (SInt32)pFontData->pFontLetters[' '].fHeight;
    SInt32 iline_count = 0;
    UInt32 icount = axTextString.Length();
    SInt32 imax_lines = aiHeight;
    if (!aiWidth)
        aiWidth = 999999;
    SInt32 iwidth = 0;
    UInt32 a = 0;
    for (; a < icount; a++)
    {
        char* pChar = &axTextString[a];
        char ch = *pChar;
        if (!ch)
            break;
        UInt8 cGlyph;
        switch (ch)
        {
        case 9:
            iwidth = (iwidth / 75 + 1) * 75;
            break;
        case 10:
            axTextString[a] = acEolChar;
            iheight += pFontData->fBaseLine;
            if (imax_width <= iwidth)
                imax_width = iwidth;
            iwidth = 0;
            iline_count++;
            iindex = 0;
            break;
        case 32:
            iindex = a;
        default:
            Font::ConvertCharacter(ch);
            cGlyph = (UInt8)ch;
            FontLetter* pGlyph = &pFontData->pFontLetters[cGlyph];
            iwidth += (SInt32)(pGlyph->fSpacing + pGlyph->fWidth);
            if (iindex == (SInt32)a)
                iindex_width = iwidth;
            if (iwidth > aiWidth)
            {
                if (iindex)
                {
                    axTextString[(UInt32)iindex] = acEolChar;
                    iheight += pFontData->fBaseLine;
                    if (imax_width <= iindex_width)
                        imax_width = iindex_width;
                    iline_count++;
                    iindex = 0;
                    iwidth -= iindex_width;
                }
                else
                {
                    if (axTextString.Length() >= axTextString.MaxLength())
                    {
                        if (axTextString.Length() + 1 >= axTextString.MaxLength())
                        {
                            axTextString.operator+=("\n\n");
                            { UInt32 uiLen = axTextString.Length(); axTextString[uiLen - 1] = 0; }
                            { UInt32 uiLen = axTextString.Length(); axTextString[uiLen - 2] = 0; }
                        }
                        else
                        {
                            axTextString.operator+=("\n");
                            { UInt32 uiLen = axTextString.Length(); axTextString[uiLen - 1] = 0; }
                        }
                    }
                    for (UInt32 j = icount + 2; j > a; j--)
                        axTextString[j] = axTextString[j - 2];
                    axTextString[a - 1] = '-';
                    axTextString[a] = acEolChar;
                    iheight += pFontData->fBaseLine;
                    SInt32 iGlyphWidth = (SInt32)(pGlyph->fSpacing + pGlyph->fWidth);
                    if (imax_width <= iwidth - iGlyphWidth)
                        imax_width = iwidth - iGlyphWidth;
                    iwidth = 0;
                    iline_count++;
                    iindex = 0;
                }
            }
        }
        if (imax_lines > 0 && iline_count >= imax_lines)
        {
            while (axTextString[a] != acEolChar)
                a--;
            axTextString[a] = 0;
            iheight = (SInt32)((float)iheight - pFontData->fBaseLine);
            break;
        }
    }
    if (axTextString[0u] && a >= icount)
        iline_count++;
    if (imax_width <= iwidth)
        imax_width = iwidth;
    aiWidth = imax_width;
    aiHeight = iheight;
    return iline_count;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00575000 XB1.2.1 0x822D1170 PC1.2 0x00574F00 PC1.1 0x00569490 PC1.0 0x00569690 XB1.0 ?.
NiTriShape* FontManager::MakeImage(BSStringT<char> axFilename, NiPoint3 axPos, SInt32 aiWidth, SInt32 aiHeight)
{
    NiPoint3* pvertices = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    NiPoint3* pnormals = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    NiPoint2* ptextures = (NiPoint2*)FormHeap_Allocate(sizeof(NiPoint2) * 4);
    NiColorA* pcolors = new NiColorA[4];
    UInt16* pvert_order = (UInt16*)FormHeap_Allocate(sizeof(UInt16) * 6);
    pvertices[0] = NiPoint3(axPos.x, axPos.y, axPos.z + (double)aiHeight);
    pvertices[1] = NiPoint3(axPos.x, axPos.y, axPos.z);
    double dWidth = aiWidth;
    pvertices[2] = NiPoint3(axPos.x + dWidth, axPos.y, axPos.z + (double)aiHeight);
    pvertices[3] = NiPoint3(axPos.x + dWidth, axPos.y, axPos.z);
    pnormals[0] = NiPoint3(0.0f, 0.0f, -1.0f);
    pnormals[1] = NiPoint3(0.0f, 0.0f, -1.0f);
    pnormals[2] = NiPoint3(0.0f, 0.0f, -1.0f);
    pnormals[3] = NiPoint3(0.0f, 0.0f, -1.0f);
    ptextures[0] = NiPoint2(0.0f, 0.0f);
    ptextures[1] = NiPoint2(0.0f, 1.0f);
    ptextures[2] = NiPoint2(1.0f, 0.0f);
    ptextures[3] = NiPoint2(1.0f, 1.0f);
    for (UInt32 a = 0; a < axFilename.Length(); a++)
    {
        if (axFilename[a] == '/')
            axFilename[a] = '\\';
    }
    float fscale = 1.0f;
    NiTexture* ptex = 0;
    if (axFilename.m_data && *axFilename.m_data)
    {
        ptex = TileImage::AddToTesTextures(axFilename.m_data, BSStringT<char>("(BookIMG)"), fscale, 0.0f, 0);
        if (ptex)
        {
            ptextures[0] = NiPoint2(0.0f, 0.0f);
            ptextures[1] = NiPoint2(0.0f, fscale * (double)aiHeight / (float)ptex->GetHeight());
            ptextures[2] = NiPoint2(fscale * dWidth / (float)ptex->GetWidth(), 0.0f);
            ptextures[3] = NiPoint2(fscale * dWidth / (float)ptex->GetWidth(), fscale * (double)aiHeight / (float)ptex->GetHeight());
        }
    }
    for (SInt32 j = 0; j < 4; j++)
        pcolors[j] = NiColorA::WHITE;
    pvert_order[0] = 0;
    pvert_order[1] = 1;
    pvert_order[2] = 2;
    pvert_order[3] = 2;
    pvert_order[4] = 1;
    pvert_order[5] = 3;
    NiTriShape*pshape = new BSScissorTriShape(4, pvertices, pnormals, pcolors, ptextures, 1, NiGeometryData::NBT_METHOD_NONE, 2, pvert_order,
        0, 0, 0, 0);
    NiTexturingProperty* ptexture_property = new NiTexturingProperty();
    ptexture_property->SetBaseTexture(ptex);
    ptexture_property->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
    pshape->AttachProperty(ptexture_property);
    pshape->UpdateProperties();
    return pshape;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005755D0 XB1.2.1 ? PC1.2 0x005754D0 PC1.1 0x00567930 PC1.0 0x00567B10 XB1.0 ?.
bool BSStringT<char>::IsEqualI(const char* str) const
{
    return CompareI(str) == 0;
}
