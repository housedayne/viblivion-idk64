// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESForm.cpp).
#include <mutex>
#include <string>
#include <unordered_map>
#include "BSShared/BSAssert.h"
#include <ctype.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include <malloc.h>
#ifdef VIBLIVION
#include <mutex>
#endif
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include <time.h>
#include "Types.h"
#include <windows.h>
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
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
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
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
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
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdexcept>
#include <stdio.h>
#include <string>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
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
#include "TESShared/Magic/EffectSettingCollection.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFlora.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESSubSpace.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <vector>
#include <xmmintrin.h>



// Out of line in InterfacedClass.cpp.
template <> NiTPointerMap<unsigned int, TESForm*>::~NiTPointerMap();

// INIT PC1.2.1 0x009DBF00 XB1.2.1 ? PC1.2 0x009DBC20 PC1.1 0x0099F940 PC1.0 0x0099BF60 XB1.0 ?.
// DEST PC1.2.1 0x00A18520 XB1.2.1 ? PC1.2 0x00A18240 PC1.1 0x009F0100 PC1.0 0x009DEAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0613C XB1.2.1 0x82A6FB04 PC1.2 0x00B0613C PC1.1 0x00AEDE44 PC1.0 0x00AD7AA4 XB1.0 ?. Name src: OR PDB
NiTPointerMap<unsigned int, TESForm*> TESForm::allForms(0x2008D);

template <> UInt32 NiTLargeArray<TESForm*>::Add(TESForm* const& form);
template <> void NiTLargeArray<TESForm*>::SetSize(UInt32 maxSize);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00412960 XB1.2.1 0x82124E58 PC1.2 0x00412920 PC1.1 0x004122F0 PC1.0 0x004124B0 XB1.0 ?.
bool TESForm::LoadEdit(TESFile* apFile)
{
    return Load(apFile);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B500 XB1.2.1 0x82192BB8 PC1.2 0x0046B400 PC1.1 0x00464860 PC1.0 0x004648B0 XB1.0 ?.
bool TESForm::SavesBefore(TESForm* apForm)
{
    return cFormType < apForm->GetFormType() ? true : false;
}

// GLOBAL PC1.2.1 0x00B05E00 XB1.2.1 ? PC1.2 0x00B05E00 PC1.1 0x00AC79E8 PC1.0 0x00AB23E8 XB1.0 ?. Name src: OR PDB
FORM_ENUM_STRING formEnumString[69] = {
    { 0, "NONE", 0 },
    { 1, "TES4", 0 },
    { 2, "GRUP", 0 },
    { 3, "GMST", 0 },
    { 4, "GLOB", 0 },
    { 5, "CLAS", 0 },
    { 6, "FACT", 0 },
    { 7, "HAIR", 0 },
    { 8, "EYES", 0 },
    { 9, "RACE", 0 },
    { 10, "SOUN", 0 },
    { 11, "SKIL", 0 },
    { 12, "MGEF", 0 },
    { 13, "SCPT", 0 },
    { 14, "LTEX", 0 },
    { 15, "ENCH", 0 },
    { 16, "SPEL", 0 },
    { 17, "BSGN", 0 },
    { 18, "ACTI", 0 },
    { 19, "APPA", 0 },
    { 20, "ARMO", 0 },
    { 21, "BOOK", 0 },
    { 22, "CLOT", 0 },
    { 23, "CONT", 0 },
    { 24, "DOOR", 0 },
    { 25, "INGR", 0 },
    { 26, "LIGH", 0 },
    { 27, "MISC", 0 },
    { 28, "STAT", 0 },
    { 29, "GRAS", 0 },
    { 30, "TREE", 0 },
    { 31, "FLOR", 0 },
    { 32, "FURN", 0 },
    { 33, "WEAP", 0 },
    { 34, "AMMO", 0 },
    { 35, "NPC_", 0 },
    { 36, "CREA", 0 },
    { 37, "LVLC", 0 },
    { 38, "SLGM", 0 },
    { 39, "KEYM", 0 },
    { 40, "ALCH", 0 },
    { 41, "SBSP", 0 },
    { 42, "SGST", 0 },
    { 43, "LVLI", 0 },
    { 44, "SNDG", 0 },
    { 45, "WTHR", 0 },
    { 46, "CLMT", 0 },
    { 47, "REGN", 0 },
    { 48, "CELL", 0 },
    { 49, "REFR", 0 },
    { 50, "ACHR", 0 },
    { 51, "ACRE", 0 },
    { 52, "PGRD", 0 },
    { 53, "WRLD", 0 },
    { 54, "LAND", 0 },
    { 55, "TLOD", 0 },
    { 56, "ROAD", 0 },
    { 57, "DIAL", 0 },
    { 58, "INFO", 0 },
    { 59, "QUST", 0 },
    { 60, "IDLE", 0 },
    { 61, "PACK", 0 },
    { 62, "CSTY", 0 },
    { 63, "LSCR", 0 },
    { 64, "LVSP", 0 },
    { 65, "ANIO", 0 },
    { 66, "WATR", 0 },
    { 67, "EFSH", 0 },
    { 68, "TOFT", 0 },
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B510 XB1.2.1 0x82192BD0 PC1.2 0x0046B410 PC1.1 0x00465840 PC1.0 0x00465920 XB1.0 ?.
bool TESForm::SavesBefore(FORM* apGroupFORM)
{
    bool result = false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString) {
#else
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString && apGroupFORM->iFormID <= 7) {
#endif

    switch (apGroupFORM->iFormID)
    {
    case 0: {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (cFormType < (SInt32)TESForm::GetFormTypeFromFormString(apGroupFORM->flags))
#else
        SInt32 ownType = cFormType;
        if (ownType < (SInt32)TESForm::GetFormTypeFromFormString(apGroupFORM->flags))
#endif
            result = true;
        break;
    }
    case 2:
    case 3:
    case 6:
        if (this->cFormType < 0x30)
            result = true;
        break;
    case 1:
    case 4:
    case 5:
        if (cFormType < 0x35)
            result = true;
        break;
    case 7:
        if (cFormType < 0x39)
            result = true;
        break;
    default:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 637);
#endif
        break;
    }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    else
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 637);
#endif
    return result;
}

// GLOBAL PC1.2.1 0x00B33C14 XB1.2.1 ? PC1.2 0x00B33C14 PC1.1 0x00AEDE04 PC1.0 0x00AD7A9C XB1.0 ?. Name src: OR PDB
void* TESForm::pFormBuffer;

// GLOBAL PC1.2.1 0x00B33C18 XB1.2.1 ? PC1.2 0x00B33C18 PC1.1 0x00AEDE08 PC1.0 0x00AD7AA0 XB1.0 ?. Name src: OR PDB
UInt32 TESForm::iBufferSize;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AE40 XB1.2.1 0x82193900 PC1.2 0x0046AD00 PC1.1 0x00465040 PC1.0 0x004650E0 XB1.0 ?.
void TESForm::AddChunk(CHUNK_ID aeChunkID, const void* apData, UInt32 aiSize)
{
    UInt16 sSize = aiSize;
    BS_ASSERT_LINE(TESForm::pFormBuffer, "C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 1467);
    if (aiSize > 0xFFFF)
    {
        AddChunk(XXXX_ID, &aiSize, 4);
        sSize = 0;
    }

    UInt32 iStartingSize = TESForm::iBufferSize;
    TESForm::iBufferSize += aiSize + 6;
    TESForm::pFormBuffer = g_formHeap.Reallocate(TESForm::pFormBuffer, TESForm::iBufferSize);
    CHUNK* pChunk = reinterpret_cast<CHUNK*>((char*)TESForm::pFormBuffer + iStartingSize);
    CHUNK* pOut = reinterpret_cast<CHUNK*>((char*)TESForm::pFormBuffer + iStartingSize);
    pChunk->chunk = aeChunkID;
    pChunk->length = sSize;
#ifndef XENON
    memcpy(pOut, pChunk, sizeof(CHUNK));
#endif
#ifdef XENON
    // Xbox: the subrecord header is written in file (little-endian) order.
    pChunk->chunk = __loadwordbytereverseG(0, &pChunk->chunk);
    pChunk->length = __loadshortbytereverseG(0, &pChunk->length);
#endif
    char* pChunkData = (char*)TESForm::pFormBuffer + iStartingSize + 6;
    memcpy(pChunkData, apData, aiSize);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0046AED0 XB1.2.1 0x821939D0 PC1.2 0x0046AD90 PC1.1 0x004650D0 PC1.0 0x00465190 XB1.0 ?.
bool TESForm::ExpandChunk(CHUNK* apChunk, UInt16 asExpandSize)
{
    if ((!apChunk->length && !asExpandSize) || apChunk->length + asExpandSize > 0xFFFF)
        return false;
    apChunk->length += asExpandSize;
    TESForm::iBufferSize += asExpandSize;
    TESForm::pFormBuffer = g_formHeap.Reallocate(TESForm::pFormBuffer, TESForm::iBufferSize);
    return true;
}

// The group-order switch and signature lookup are target-derived from
// Oblivion;

#ifndef XENON
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046BA80 XB1.2.1 - PC1.2 0x0046B980 PC1.1 0x00465B00 PC1.0 0x00465BD0 XB1.0 -.
void TESForm::AddChunk(CHUNK_ID aeChunkID, UInt32 aiData)
{
    AddChunk(aeChunkID, &aiData, sizeof(aiData));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0046BA80 XB1.2.1 - PC1.2 F0x0046B980 PC1.1 F0x00465B00 PC1.0 F0x00465BD0 XB1.0 -.
void TESForm::AddChunk(CHUNK_ID aeChunkID, float afData)
{
    AddChunk(aeChunkID, &afData, sizeof(afData));
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046BAD0 XB1.2.1 ? PC1.2 0x0046B9D0 PC1.1 0x00465B60 PC1.0 0x00465BF0 XB1.0 ?.
void TESForm::AddChunk(CHUNK_ID aeChunkID, UInt16 aiData)
{
    AddChunk(aeChunkID, &aiData, sizeof(aiData));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046BA10 XB1.2.1 ? PC1.2 0x0046B910 PC1.1 0x00465A90 PC1.0 0x00465BA0 XB1.0 ?.
void TESForm::AddChunk(CHUNK_ID aeChunkID)
{
    AddChunk(aeChunkID, (const void*)0, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A9E0 XB1.2.1 ? PC1.2 0x0046A8A0 PC1.1 0x004648B0 PC1.0 0x00464900 XB1.0 ?.
void TESForm::SetDelete(bool abDeleted)
{
    if (abDeleted)
        iFormFlags |= kFormFlags_Deleted;
    else
        this->iFormFlags &= ~kFormFlags_Deleted;
    AddChange(0x40000000 | kModified_FormFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046C640 XB1.2.1 0x82192DE0 PC1.2 0x0046C540 PC1.1 0x00465EB0 PC1.0 0x00465F00 XB1.0 ?.
void TESForm::SetAltered(bool abAltered)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (abAltered)
    {
        if (!GetAltered() && !GetTemporary())
        {
            bool bFound = false;
            for (UInt32 i = 0; i < TESForm::alteredForms.m_usSize; i++)
            {
                if (TESForm::alteredForms.m_pBase[i] == this)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
                TESForm::alteredForms.AddFirstEmpty(this);
        }
        this->iFormFlags |= 2;
        return;
    }
    if (GetAltered())
    {
        for (UInt32 i = 0; i < TESForm::alteredForms.m_usSize; i++)
        {
            if (TESForm::alteredForms.m_pBase[i] == this)
            {
                TESForm::alteredForms.RemoveAt(i);
                break;
            }
        }
    }
    iFormFlags &= ~2u;
#else
    if (abAltered)
    {
        if (!GetAltered() && !GetTemporary())
        {
            bool bFound = false;
            for (UInt32 i = 0; i < TESForm::alteredForms.m_uiSize; i++)
            {
                if (TESForm::alteredForms.m_pBase[i] == this)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
                TESForm::alteredForms.Add(this);
        }
        this->iFormFlags |= 2;
        return;
    }
    if (GetAltered())
    {
        UInt32 iIndex = 0;
        while (iIndex < TESForm::alteredForms.m_uiSize && TESForm::alteredForms.m_pBase[iIndex] != this)
            ++iIndex;
        if (iIndex < TESForm::alteredForms.m_uiSize)
        {
            TESForm* entry = TESForm::alteredForms.m_pBase[iIndex];
            TESForm::alteredForms.m_pBase[iIndex] = 0;
            if (entry)
                --TESForm::alteredForms.m_uiESize;
            if (iIndex == TESForm::alteredForms.m_uiSize - 1)
                --TESForm::alteredForms.m_uiSize;
        }
    }
    iFormFlags &= ~2u;
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AA80 XB1.2.1 0x82192EF0 PC1.2 0x0046A940 PC1.1 0x00464970 PC1.0 0x004649C0 XB1.0 ?.
void TESForm::SetQuestObject(bool abQuest)
{
    if (abQuest)
        iFormFlags |= kFormFlags_QuestItem;
    else
        this->iFormFlags &= ~kFormFlags_QuestItem;
    AddChange(kModified_FormFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AAB0 XB1.2.1 0x82192F28 PC1.2 0x0046A970 PC1.1 0x004649A0 PC1.0 0x004649F0 XB1.0 ?.
void TESForm::SetHasSpokenFlag(bool abSpoke)
{
    if (abSpoke)
        iFormFlags |= kFormFlags_BorderRegion;
    else
        this->iFormFlags &= ~kFormFlags_BorderRegion;
    AddChange(kModified_FormFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AAD0 XB1.2.1 0x82192F60 PC1.2 0x0046A990 PC1.1 0x004649D0 PC1.0 0x00464A20 XB1.0 ?.
void TESForm::SetHavokDeath(bool abDeath)
{
    if (abDeath)
        iFormFlags |= kFormFlags_FromMaster;
    else
        this->iFormFlags &= ~kFormFlags_FromMaster;
    AddChange(kModified_FormFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AB00 XB1.2.1 0x82192F98 PC1.2 0x0046A9C0 PC1.1 0x00464A00 PC1.0 0x00464A50 XB1.0 ?.
void TESForm::SetNeedToChangeProcess(bool abChange)
{
    if (abChange)
        iFormFlags |= kFormFlags_OffLimits;
    else
        this->iFormFlags &= ~kFormFlags_OffLimits;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AB80 XB1.2.1 ? PC1.2 0x0046AA40 PC1.1 0x00464AC0 PC1.0 0x00464B10 XB1.0 ?.
void TESForm::SetInitialized(bool abInit)
{
    if (abInit)
        iFormFlags |= 8;
    else
        this->iFormFlags &= ~8u;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046ABF0 XB1.2.1 0x82192FC0 PC1.2 0x0046AAB0 PC1.1 0x00464B30 PC1.0 0x00464B80 XB1.0 ?.
void TESForm::AddChange(UInt32 aiChange)
{
    pSaveLoadGame->AddChange(this, aiChange);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AC10 XB1.2.1 0x82193080 PC1.2 0x0046AAD0 PC1.1 0x00464B50 PC1.0 0x00464BA0 XB1.0 ?.
void TESForm::RemoveChange(UInt32 aiChange)
{
    pSaveLoadGame->RemoveChange(this, aiChange);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AC30 XB1.2.1 0x821930B0 PC1.2 0x0046AAF0 PC1.1 0x00464B70 PC1.0 0x00464BC0 XB1.0 ?.
void TESForm::ForceChange(UInt32 aiChange)
{
    pSaveLoadGame->ForceChange(this, aiChange);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AC50 XB1.2.1 0x82193118 PC1.2 0x0046AB10 PC1.1 0x00464BB0 PC1.0 0x00464C00 XB1.0 ?.
UInt16 TESForm::GetSaveSize(UInt32 aiFlags)
{
    UInt16 size = 0;
    if (aiFlags & kModified_FormFlags)
        size += 4;
    return size;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B5E0 XB1.2.1 0x82193130 PC1.2 0x0046B4E0 PC1.1 0x004658F0 PC1.0 0x00465A00 XB1.0 ?.
void TESForm::SaveGame(UInt32 aiFlags)
{
    if (aiFlags & kModified_FormFlags)
        pSaveLoadGame->SaveGameData(&iFormFlags, 4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412970 XB1.2.1 0x82124E50 PC1.2 0x00412930 PC1.1 0x00412300 PC1.0 0x004124C0 XB1.0 ?.
ENUM_FORM_ID TESForm::GetSavedFormType()
{
    return (ENUM_FORM_ID)GetFormType();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AC80 XB1.2.1 0x8213EA20 PC1.2 0x0046AB40 PC1.1 0x00464BE0 PC1.0 0x00464C30 XB1.0 ?.
void TESForm::LoadGameData(void* apData, SInt32 aiSize)
{
    pSaveLoadGame->LoadGameData(apData, aiSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046BA70 XB1.2.1 ? PC1.2 0x0046B970 PC1.1 0x00465AF0 PC1.0 0x00465BC0 XB1.0 ?.
void TESForm::AddChunk(CHUNK_ID aeChunkID, const char* apData, UInt32 aiSize)
{
    AddChunk(aeChunkID, static_cast<const void*>(apData), aiSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B7A0 XB1.2.1 ? PC1.2 0x0046B6A0 PC1.1 0x00464C30 PC1.0 0x00464C80 XB1.0 ?.
void TESForm::Copy(TESForm* apCopy)
{
    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 1131);
    Warning("Trying to copy form \"%s\".\r\nNo copy function for %s form types.\r\n",
                 apCopy->GetFormEditorID(), TESForm::GetFormTypeString(apCopy->GetFormType()));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B7D0 XB1.2.1 ? PC1.2 0x0046B6D0 PC1.1 0x00464C60 PC1.0 0x00464CC0 XB1.0 ?.
bool TESForm::Compare(TESForm* apCopy)
{
    BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 1138);
    Warning("Trying to compare form \"%s\".\r\nNo copy function for %s form types.\r\n",
                 apCopy->GetFormEditorID(), TESForm::GetFormTypeString(apCopy->GetFormType()));
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046B910 XB1.2.1 0x82193728 PC1.2 0x0046B810 PC1.1 0x00464F40 PC1.0 0x00464FC0 XB1.0 ?.
bool TESForm::BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[GRUP_ID].iFormString && apGroupFORM->iFormID == 0
        && apGroupFORM->flags == formEnumString[cFormType].iFormString)
        bretval = true;
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B950 XB1.2.1 0x82193788 PC1.2 0x0046B850 PC1.1 0x00464F80 PC1.0 0x00465000 XB1.0 ?.
void TESForm::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    BS_ASSERT_LINE(!apParentGroup, "C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 1295);
    if (apOutGroupFORM && !apParentGroup)
    {
        apOutGroupFORM->form = formEnumString[GRUP_ID].iFormString;
        apOutGroupFORM->iFormID = 0;
        apOutGroupFORM->flags = formEnumString[cFormType].iFormString;
        apOutGroupFORM->length = 0;
        apOutGroupFORM->iVersionControl = 0;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046B990 XB1.2.1 0x821937D8 PC1.2 0x0046B890 PC1.1 0x00464FC0 PC1.0 0x00465060 XB1.0 ?.
void TESForm::StartForm()
{
    if (GetTemporary())
        return;

    TESForm::iBufferSize = sizeof(FORM);
    TESForm::pFormBuffer = g_formHeap.AllocateMemory(sizeof(FORM), 1);
    FORM* pForm = reinterpret_cast<FORM*>(TESForm::pFormBuffer);
    pForm->flags = iFormFlags;
    if (cFormType != TES4_ID)
        pForm->flags &= 0x00030EE0;
    pForm->form = formEnumString[this->cFormType].iFormString;
    pForm->iFormID = iFormID;
    pForm->length = 0;
    pForm->iVersionControl = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046B9F0 XB1.2.1 0x82193898 PC1.2 0x0046B8F0 PC1.1 0x00465020 PC1.0 0x004650C0 XB1.0 ?.
void TESForm::CloseForm()
{
    if (!GetTemporary())
    {
        FORM* pForm = reinterpret_cast<FORM*>(TESForm::pFormBuffer);
        pForm->length = TESForm::iBufferSize - sizeof(FORM);
#ifdef XENON
        // Xbox: the record header is written in file (little-endian) order.
        pForm->form = __loadwordbytereverseG(0, &pForm->form);
        pForm->length = __loadwordbytereverseG(0, &pForm->length);
        pForm->flags = __loadwordbytereverseG(0, &pForm->flags);
        pForm->iFormID = __loadwordbytereverseG(0, &pForm->iFormID);
        pForm->iVersionControl = __loadwordbytereverseG(0, &pForm->iVersionControl);
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046BBB0 XB1.2.1 0x82193C38 PC1.2 0x0046BAB0 PC1.1 0x00465200 PC1.0 0x004652C0 XB1.0 ?.
void TESForm::SaveData(void* apData, UInt32 aiSize)
{
    if (aiSize > 0xFFFF)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESForm.cpp", 2804);
        Warning("Trying to SaveData that's too large.");
        return;
    }

    UInt16 sSize = 0;
    UInt32 uiChunkOffset = TESForm::iBufferSize;
    AddChunk(DATA_ID, apData, aiSize);
    CHUNK* pChunk = (CHUNK*)((char*)TESForm::pFormBuffer + uiChunkOffset);
    TESUsesForm* pUses = dynamic_cast<TESUsesForm*>(this);
    TESValueForm* pValue = dynamic_cast<TESValueForm*>(this);
    TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>(this);
    TESWeightForm* pWeight = dynamic_cast<TESWeightForm*>(this);
    TESQualityForm* pQuality = dynamic_cast<TESQualityForm*>(this);
    TESAttackDamageForm* pAttack = dynamic_cast<TESAttackDamageForm*>(this);
    TESAttributes* pAttributes = dynamic_cast<TESAttributes*>(this);
    if (pUses)
        sSize = 1;
    if (pValue)
        sSize += 4;
    if (pHealth)
        sSize += 4;
    if (pWeight)
        sSize += 4;
    if (pQuality)
        sSize += 4;
    if (pAttack)
        sSize += 2;
    if (pAttributes)
        sSize += 8;
    if (!sSize)
        return;
    UInt32 iBufSize = TESForm::iBufferSize;
    if (!ExpandChunk(pChunk, sSize))
        return;
    char* pData = (char*)TESForm::pFormBuffer + iBufSize;
    if (pUses)
        *pData++ = pUses->GetFormUses();
    if (pValue)
    {
        *(UInt32*)pData = pValue->GetFormValue();
        pData += 4;
    }
    if (pHealth)
    {
        *(UInt32*)pData = pHealth->GetFormHealth();
        pData += 4;
    }
    if (pWeight)
    {
        *(float*)pData = pWeight->GetFormWeight();
        pData += 4;
    }
    if (pQuality)
    {
        *(float*)pData = (float)pQuality->GetFormQuality();
        pData += 4;
    }
    if (pAttack)
    {
        *(UInt16*)pData = pAttack->GetAttackDamage();
        pData += 2;
    }
    if (pAttributes)
        pAttributes->FillComponentValues(pData);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046BFD0 XB1.2.1 0x82194230 PC1.2 0x0046BED0 PC1.1 0x004655F0 PC1.0 0x004656C0 XB1.0 ?.
UInt32 TESForm::GetDataSizeAdded()
{
    TESUsesForm* pUses = dynamic_cast<TESUsesForm*>(this);
    TESValueForm* pValue = dynamic_cast<TESValueForm*>(this);
    TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>(this);
    TESWeightForm* pWeight = dynamic_cast<TESWeightForm*>(this);
    TESQualityForm* pQuality = dynamic_cast<TESQualityForm*>(this);
    TESAttackDamageForm* pAttack = dynamic_cast<TESAttackDamageForm*>(this);
    TESAttributes* pAttributes = dynamic_cast<TESAttributes*>(this);
    UInt32 iretsize = 0;
    if (pUses)
        iretsize = 1;
    if (pValue)
        iretsize += 4;
    if (pHealth)
        iretsize += 4;
    if (pWeight)
        iretsize += 4;
    if (pQuality)
        iretsize += 4;
    if (pAttack)
        iretsize += 2;
    if (pAttributes)
        iretsize += 8;
    return iretsize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046C700 XB1.2.1 0x821944C8 PC1.2 0x0046C600 PC1.1 0x004660A0 PC1.0 0x004660F0 XB1.0 ?.
void TESForm::GetFormDetailedString(BSStringT<char>& aString)
{
    aString.SPrintF("%s Form '%s' (%08X)", TESForm::GetFormTypeString(cFormType), "", GetFormID());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D7030 XB1.2.1 0x82124E40 PC1.2 0x004CCBC0 PC1.1 0x004C1740 PC1.0 0x004C1650 XB1.0 ?.
bool TESForm::GetQuestObject()
{
    return (iFormFlags & kFormFlags_QuestItem) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004CA690 XB1.2.1 0x82124E10 PC1.2 F0x004CA6C0 PC1.1 F0x004C0840 PC1.0 F0x004C0740 XB1.0 ?.
bool TESForm::GetNeedtoChangeProcess()
{
    return (iFormFlags & kFormFlags_OffLimits) ? true : false;
}

// Default implementations.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 0x00905740 PC1.0 0x00905580 XB1.0 ?.
bool TESForm::Load(TESFile* apFile)
{
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046C2E0 XB1.2.1 0x821923D8 PC1.2 0x0046C1C0 PC1.1 0x00465730 PC1.0 0x00465810 XB1.0 ?.
void TESForm::InitializeData()
{
    InitializeDataAllComponents();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046C2F0 XB1.2.1 ? PC1.2 0x0046C1D0 PC1.1 0x00465740 PC1.0 0x00465820 XB1.0 ?.
void TESForm::ClearData()
{
    ClearDataAllComponents();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESForm::Save()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B340 XB1.2.1 0x821928A0 PC1.2 0x0046B240 PC1.1 0x00464690 PC1.0 0x004646E0 XB1.0 ?.
bool TESForm::Save(TESFile* apFile)
{
    if (GetTemporary())
        return false;
    Save();
    TES_RETURN_CODE eRetVal = apFile->AddFormA(this);
    return eRetVal ? false : true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 0x00465800 XB1.0 ?.
void TESForm::PostDuplicateProcess(NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void TESForm::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESForm::Revert(UInt32 aiFlags)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 0x00401230 PC1.1 F0x006D2060 PC1.0 0x00401500 XB1.0 ?.
bool TESForm::FindInFileFast(TESFile* apFile)
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool TESForm::IsParentForm()
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00415FF0 XB1.2.1 ? PC1.2 0x00415FC0 PC1.1 0x006E7C50 PC1.0 0x006E7DB0 XB1.0 ?.
bool TESForm::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount)
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004129A0 XB1.2.1 0x8239E7B0 PC1.2 0x00412960 PC1.1 0x00412330 PC1.0 0x00415D60 XB1.0 ?.
char* TESForm::GetObjectTypeName()
{
    return "";
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B4C0 XB1.2.1 0x82192A68 PC1.2 0x0046B3C0 PC1.1 0x00464820 PC1.0 0x00464870 XB1.0 ?.
bool TESForm::SaveEdit(TESFile* apFile)
{
    if (GetTemporary())
        return false;
    if (GetDelete())
    {
        apFile->StartForm(this);
        apFile->CloseForm();
        return true;
    }
    return Save(apFile);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046B600 XB1.2.1 0x82193158 PC1.2 0x0046B500 PC1.1 0x00465910 PC1.0 0x00465A20 XB1.0 ?.
void TESForm::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    if (aiFlags & kModified_FormFlags)
    {
        // The saved flags are read over the mask.
        UInt32 itempFormFlags;
        pSaveLoadGame->LoadGameData(&itempFormFlags, 4);
        if (dynamic_cast<TESObjectREFR*>(this))
            iFormFlags = (iFormFlags & ~0x112860) | (itempFormFlags & 0x112860);
        else
            this->iFormFlags = (this->iFormFlags & ~0xC20) | (itempFormFlags & 0xC20);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046B800 XB1.2.1 0x82193588 PC1.2 0x0046B700 PC1.1 0x00464E00 PC1.0 0x00464E80 XB1.0 ?.
void TESForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESForm* pCopy = dynamic_cast<TESForm*>(apCopyFC);
    if (pCopy)
    {
        if (GetAltered() != pCopy->GetAltered())
            SetAltered(pCopy->GetAltered());
        SetFormType(pCopy->GetFormType());
        iFormFlags = (pCopy->iFormFlags & ~kFormFlags_Temporary) | (iFormFlags & kFormFlags_Temporary);
    }
}

// Set while GetFormEditorIDLength runs.
// GLOBAL PC1.2.1 0x00B333F4 XB1.2.1 0x82AF38D8 PC1.2 0x00B333F4 PC1.1 0x00AEAD0C PC1.0 0x00AD53FC XB1.0 ?. Name src: inferred
bool g_bInGetFormEditorID;

// FUNCTION PC1.2.1 0x0046C280 XB1.2.1 0x82192318 PC1.2 0x0046C160 PC1.1 0x00465D80 PC1.0 0x00465DD0 XB1.0 ?.
TESForm::~TESForm()
{
    RemoveFromDataStructures();
    ClearFiles();
    if (!GetTemporary() && pSaveLoadGame)
    {
        pSaveLoadGame->RemoveChanges(this, false);
        pSaveLoadGame->RemoveFormFromDeferredDeletionList(this);
    }
}

#ifdef VIBLIVION
// File-scope constexpr-initialized mutex avoids /Zc:threadSafeInit- races and pre-WinMain static init order hazards.
static std::mutex s_kAllFormsMutex;

void TESForm::LockAllForms()
{
    s_kAllFormsMutex.lock();
}

void TESForm::UnlockAllForms()
{
    s_kAllFormsMutex.unlock();
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B250 XB1.2.1 0x821926D8 PC1.2 0x0046B150 PC1.1 0x00465750 PC1.0 0x00465830 XB1.0 ?.
TESForm* TESForm::GetFormByNumericID(UInt32 aiSearchID)
{
#ifdef VIBLIVION
    ScopedAllFormsLock kAllFormsLock;
#endif
    TESForm* pTempForm = 0;
    return TESForm::allForms.GetAt(aiSearchID, pTempForm) ? pTempForm : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046B2C0 XB1.2.1 0x82192788 PC1.2 0x0046B1C0 PC1.1 0x004657C0 PC1.0 0x004658A0 XB1.0 ?.
void TESForm::RemoveFromDataStructures()
{
    if (GetTemporary())
        return;
#ifdef VIBLIVION
    ScopedAllFormsLock kAllFormsLock;
#endif
    TESForm::allForms.RemoveAt(GetFormID());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    for (UInt32 iIndex = 0; iIndex < TESForm::alteredForms.m_usSize; iIndex++)
    {
        if (TESForm::alteredForms.m_pBase[iIndex] == this)
        {
            TESForm::alteredForms.RemoveAt(iIndex);
            break;
        }
    }
    if (pDataHandler)
        pDataHandler->RemoveIDFromDataHandler(GetFormID());
#else
    UInt32 iIndex = 0;
    for (; iIndex < TESForm::alteredForms.m_uiSize; iIndex++)
    {
        if (TESForm::alteredForms.m_pBase[iIndex] == this)
            break;
    }
    if (iIndex < TESForm::alteredForms.m_uiSize)
    {
        TESForm* old = TESForm::alteredForms.m_pBase[iIndex];
        TESForm::alteredForms.m_pBase[iIndex] = 0;
        if (old)
            TESForm::alteredForms.m_uiESize--;
        UInt32 last = TESForm::alteredForms.m_uiSize - 1;
        if (iIndex == last)
            TESForm::alteredForms.m_uiSize = last;
    }
    if (pDataHandler)
        pDataHandler->RemoveIDFromDataHandler(GetFormID());
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046B590 XB1.2.1 0x82192C98 PC1.2 0x0046B490 PC1.1 0x004658C0 PC1.0 0x004659D0 XB1.0 ?.
void TESForm::SetTemporary()
{
    RemoveFromDataStructures();
    if (pSaveLoadGame)
        pSaveLoadGame->RemoveChanges(this, false);
    iFormFlags |= 0x4000;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A9A0 XB1.2.1 ? PC1.2 0x0046A860 PC1.1 0x00464870 PC1.0 0x004648C0 XB1.0 ?.
void TESForm::SetMaster(bool abMaster)
{
    if (abMaster)
        iFormFlags |= 0x1;
    else
        this->iFormFlags &= ~0x1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A9C0 XB1.2.1 ? PC1.2 0x0046A880 PC1.1 0x00464890 PC1.0 0x004648E0 XB1.0 ?.
void TESForm::SetNoCollision(bool abNoCollision)
{
    if (abNoCollision)
        iFormFlags |= 0x10;
    else
        this->iFormFlags &= ~0x10;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AA00 XB1.2.1 0x82192D38 PC1.2 0x0046A8C0 PC1.1 0x004648E0 PC1.0 0x00464930 XB1.0 ?.
void TESForm::SetEmpty(bool abEmpty)
{
    if (abEmpty)
    {
        if (!pSaveLoadGame->GetLoading())
            AddChange(0x10000);
        iFormFlags |= 0x2000;
    }
    else
    {
        if (!pSaveLoadGame->GetLoading())
            RemoveChange(0x10000);
        this->iFormFlags &= ~0x2000;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046ABD0 XB1.2.1 ? PC1.2 0x0046AA90 PC1.1 0x00464B10 PC1.0 0x00464B60 XB1.0 ?.
bool TESForm::IsDefaultForm(UInt32 aiID)
{
    if (aiID && aiID <= 0x7FF)
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AB20 XB1.2.1 ? PC1.2 0x0046A9E0 PC1.1 0x00464A30 PC1.0 0x00464A80 XB1.0 ?.
void TESForm::SetIgnoreFriendlyHits(bool abIgnoreFriendlyHits)
{
    if (abIgnoreFriendlyHits)
        iFormFlags |= 0x100000;
    else
        this->iFormFlags &= ~0x100000;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046ABA0 XB1.2.1 ? PC1.2 0x0046AA60 PC1.1 0x00464AE0 PC1.0 0x00464B30 XB1.0 ?.
void TESForm::SetDisabled(bool abDisabled)
{
    if (abDisabled)
        iFormFlags |= 0x800;
    else
        this->iFormFlags &= ~0x800;
    AddChange(0x40000001);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AC70 XB1.2.1 ? PC1.2 0x0046AB30 PC1.1 0x00464BD0 PC1.0 0x00464C20 XB1.0 ?.
void TESForm::SaveGameData(void* apData, SInt32 aiSize)
{
    pSaveLoadGame->SaveGameData(apData, aiSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AC90 XB1.2.1 ? PC1.2 0x0046AB50 PC1.1 0x00464BF0 PC1.0 0x00464C40 XB1.0 ?.
void TESForm::SaveNumericID(UInt32* apNumericID, SInt32 aiSize)
{
    pSaveLoadGame->SaveNumericID(apNumericID, aiSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046ACA0 XB1.2.1 ? PC1.2 0x0046AB60 PC1.1 0x00464C00 PC1.0 0x00464C50 XB1.0 ?.
void TESForm::LoadNumericID(UInt32* apNumericID, SInt32 aiSize)
{
    pSaveLoadGame->LoadNumericID(apNumericID, aiSize);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B680 XB1.2.1 0x82193208 PC1.2 0x0046B580 PC1.1 0x00465980 PC1.0 0x00465A90 XB1.0 ?.
TESFile* TESForm::GetFile(SInt32 aiIndex)
{
    BSSimpleList<TESFile*>* pList = &pSourceFiles;
    SInt32 index = 0;
    TESFile* pFile = 0;
    while (pList)
    {
        TESFile* pLast = (TESFile*)pList->m_item;
        TESFile* data = pLast;
        pList = pList->m_pkNext;
        if (data)
// Name & args & locals src: OR PDB. GLOBAL PC1.2.1 0x00B33C1C XB1.2.1 ? PC1.2 0x00B33C1C PC1.1 0x00AEDE88 PC1.0 0x00AD7AC8 XB1.0 ? `TESForm::GetFormTypeFromFormString'::`2'::lasttype
// GLOBAL PC1.2.1 0x00B33C20 XB1.2.1 ? PC1.2 0x00B33C20 PC1.1 0x00AEDE8C PC1.0 0x00AD7ACC XB1.0 ? `TESForm::GetFormTypeFromFormString'::`2'::ilastformstring. Name src: OR PDB
        {
            pFile = data;
            if (aiIndex != -1 && ++index > aiIndex)
                break;
        }
    }
    return pFile;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046ACB0 XB1.2.1 0x821933E0 PC1.2 0x0046AB70 PC1.1 0x00464C90 PC1.0 0x00464D10 XB1.0 ?.
void TESForm::CopyAllComponents(TESForm* apCopy)
{
    FormComponentCollection components;
    FormComponentCollection copyComponents;
    components.InitFormComponentArray(this);
    copyComponents.InitFormComponentArray(apCopy);
    components.CopyAllComponents(&copyComponents);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046AD70 XB1.2.1 0x82193498 PC1.2 0x0046AC30 PC1.1 0x00464D40 PC1.0 0x00464DC0 XB1.0 ?.
bool TESForm::CompareAllComponents(TESForm* apCompare)
{
    if (!apCompare)
        return true;
    FormComponentCollection components;
    FormComponentCollection compareComponents;
    components.InitFormComponentArray(this);
    compareComponents.InitFormComponentArray(apCompare);
    return components.CompareAllComponents(&compareComponents);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00449070 XB1.2.1 0x8216FC00 PC1.2 0x00449250 PC1.1 - PC1.0 - XB1.0 ?.
template <>
UInt32 NiTLargeArray<TESForm*>::Add(TESForm* const& form)
{
    if (!form)
        return 0xFFFFFFFF;
    UInt32 used = m_uiSize;
    for (UInt32 i = 0; i < used; i++)
    {
        if (!m_pBase[i])
        {
            m_pBase[i] = form;
            m_uiESize++;
            return i;
        }
    }
    if (used >= m_uiMaxSize)
        SetSize(used + m_uiGrowBy);
    if (used >= m_uiSize)
    {
        m_uiSize = used + 1;
        if (form)
            m_uiESize++;
    }
    else if (form)
    {
        if (!m_pBase[used])
            m_uiESize++;
    }
    else if (m_pBase[used])
        m_uiESize--;
    m_pBase[used] = form;
    return used;
}

// Shared with the other NiTLargeArray resizes.
// Name src: Gamebryo 2.3. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452910 XB1.2.1 0x8218C668 PC1.2 0x004528F0 PC1.1 0x00452C40 PC1.0 0x00452D90 XB1.0 ?.
template <>
inline void NiTLargeArray<TESForm*>::SetSize(UInt32 maxSize)
{
    if (maxSize == m_uiMaxSize)
        return;
    UInt32 i;
    if (maxSize < m_uiSize)
    {
        for (i = maxSize; i < m_uiSize; i++)
        {
            if (m_pBase[i])
            {
                m_pBase[i] = 0;
                m_uiESize--;
            }
        }
        m_uiSize = maxSize;
    }
    TESForm** pSaveBase = m_pBase;
    m_uiMaxSize = maxSize;
    if (maxSize > 0)
    {
        m_pBase = new TESForm*[m_uiMaxSize];
        for (i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_uiSize; i < m_uiMaxSize; i++)
            m_pBase[i] = 0;
    }
    else
    {
        m_pBase = 0;
    }
    delete pSaveBase;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046B660 XB1.2.1 ? PC1.2 0x0046B560 PC1.1 0x00464C10 PC1.0 0x00464C60 XB1.0 ?.
bool TESForm::IsDefaultForm()
{
    if (iFormID && iFormID <= 0x7FF)
        return true;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046B870 XB1.2.1 0x82193630 PC1.2 0x0046B770 PC1.1 0x00464E70 PC1.0 0x00464EF0 XB1.0 ?.
bool TESForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESForm* pCompare = dynamic_cast<TESForm*>(apCompareFC);
    if (!pCompare)
        return true;
    else
    {
        if (cFormType != pCompare->GetFormType())
            return true;
        if (GetFormEditorIDLength() || pCompare->GetFormEditorIDLength())
        {
            if (GetFormEditorIDLength() != pCompare->GetFormEditorIDLength())
                return true;
            if (_stricmp(GetFormEditorID(), pCompare->GetFormEditorID()))
                return true;
        }
        return ((pCompare->iFormFlags ^ iFormFlags) & 0xFFFFBFF4) ? true : false;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046AF30 XB1.2.1 ? PC1.2 0x0046ADF0 PC1.1 0x00465130 PC1.0 0x004651F0 XB1.0 ?.
void TESForm::FreeFormBuffer()
{
    g_formHeap.FreeIfNotNull(TESForm::pFormBuffer);
    TESForm::pFormBuffer = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AF50 XB1.2.1 ? PC1.2 0x0046AE10 PC1.1 0x00465150 PC1.0 0x00465210 XB1.0 ?.
bool TESForm::FormIDMatchesWithoutIndex(UInt32 aiID) const
{
    if ((iFormID ^ aiID) & 0xFFFFFF)
        return false;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046C300 XB1.2.1 0x82193AA8 PC1.2 0x0046C1E0 PC1.1 0x00465F80 PC1.0 0x00465FD0 XB1.0 ?.
void TESForm::SetFormID(UInt32 aiID, bool abUpdateFile)
{
    if (aiID == iFormID)
        return;
    if (!GetTemporary())
    {
#ifdef VIBLIVION
        ScopedAllFormsLock kAllFormsLock;
#endif
        if (GetFormID())
            TESForm::allForms.RemoveAt(GetFormID());
        if (abUpdateFile && this->iFormID)
            pDataHandler->RemoveIDFromDataHandler(GetFormID());
        if (aiID)
            TESForm::allForms.SetAt(aiID, this);
    }
    iFormID = aiID;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046BB20 XB1.2.1 0x82193B58 PC1.2 0x0046BA20 PC1.1 0x00465170 PC1.0 0x00465230 XB1.0 ?.
void TESForm::AddCompileIndex(UInt32& aiID, TESFile* apFile)
{
    if (pSaveLoadGame->GetLoadingCreatedBaseObjects())
    {
        aiID = pSaveLoadGame->ConvertNumericID(aiID);
        return;
    }
    if ((aiID == 0 || aiID > 0x7FF) && apFile)
    {
        TESFile* pMaster = apFile->GetIndexFile((aiID >> 24) + 1);
        if (pMaster)
            aiID = (pMaster->GetCompileIndex() << 24) | (aiID & 0xFFFFFF);
        else
            aiID = (apFile->GetCompileIndex() << 24) | (aiID & 0xFFFFFF);
    }
}

// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0046B090 XB1.2.1 ? PC1.2 0x0046AF90 PC1.1 0x004644D0 PC1.0 0x00464520 XB1.0 ?.
void TESForm::InitializeDataAllComponents()
{
    switch (cFormType)
    {
    case SCPT_ID: case REFR_ID: case ACHR_ID: case ACRE_ID: case PGRD_ID: case LAND_ID: case PACK_ID:
        break;
    case CELL_ID:
        ((TESObjectCELL*)this)->TESFullName::InitializeDataComponent();
        break;
    default:
        {
            FormComponentCollection components;
            components.InitFormComponentArray(this);
            components.InitializeDataAllComponents();
        }
        break;
    }
}

// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0046B170 XB1.2.1 ? PC1.2 0x0046B070 PC1.1 0x004645B0 PC1.0 0x00464600 XB1.0 ?.
void TESForm::ClearDataAllComponents()
{
    switch (cFormType)
    {
    case SCPT_ID: case REFR_ID: case ACHR_ID: case ACRE_ID: case PGRD_ID: case LAND_ID: case PACK_ID:
        break;
    case CELL_ID:
        ((TESObjectCELL*)this)->TESFullName::ClearDataComponent();
        break;
    default:
        {
            FormComponentCollection components;
            components.InitFormComponentArray(this);
            components.ClearDataAllComponents();
        }
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046C360 XB1.2.1 0x82194388 PC1.2 0x0046C240 PC1.1 0x00465FE0 PC1.0 0x00466030 XB1.0 ?.
TESForm* TESForm::CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap)
{
    TESForm* pdupform = TESDataHandler::CreateFormOfType(GetFormType());
    if (pdupform)
    {
        {
            BSStringT<char> tempstr("");
            SetFormEditorID("");
            pdupform->Copy(this);
            char* data = tempstr.String();
            if (data)
                SetFormEditorID(data);
        }
        if (apCopyMap)
            apCopyMap->SetAt(this, pdupform);
    }
    return pdupform;
}

// Cache of the last looked up signature and its form type.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046AF70 XB1.2.1 0x82194460 PC1.2 0x0046AE30 PC1.1 0x004656F0 PC1.0 0x004657C0 XB1.0 ?.
ENUM_FORM_ID TESForm::GetFormTypeFromFormString(UInt32 aiFormString)
{
    static ENUM_FORM_ID lasttype;
    static UInt32 ilastformstring;
    if (aiFormString == ilastformstring)
        return lasttype;
    for (SInt32 i = 0; i < 69; i++)
    {
        if (formEnumString[i].iFormString == aiFormString)
        {
            lasttype = (ENUM_FORM_ID)i;
            ilastformstring = aiFormString;
            return (ENUM_FORM_ID)i;
        }
    }
    return NO_FORM;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AA50 XB1.2.1 ? PC1.2 0x0046A910 PC1.1 0x00464940 PC1.0 0x00464990 XB1.0 ?.
void TESForm::SetDestroyed(bool abVal)
{
    if (abVal)
        iFormFlags |= 0x2000;
    else
        this->iFormFlags &= ~0x2000;
    AddChange(CHANGE_FORM_FLAGS);
}

// GLOBAL PC1.2.1 0x00B33C10 XB1.2.1 ? PC1.2 0x00B33C10 PC1.1 0x00AEDE00 PC1.0 0x00AD7A98 XB1.0 ?. Name src: OR PDB
static bool bEnumStringsChecked;
void (Error)(const char* format, ...);

// FUNCTION PC1.2.1 0x0046C460 XB1.2.1 0x82192150 PC1.2 0x0046C360 PC1.1 0x004660D0 PC1.0 0x00466120 XB1.0 ?.
TESForm::TESForm()
{
    if (!bEnumStringsChecked)
    {
        bool failed = false;
        bool saved = MessageHandler::QDisableWarningMessageBox();
        MessageHandler::SetDisableWarningMessageBox(true);
        for (UInt32 m = 0; m < 0x45; m++)
        {
            formEnumString[m].iFormString = (((((SInt8)formEnumString[m].pFormString[3] << 8) | (SInt8)formEnumString[m].pFormString[2]) << 8 | (SInt8)formEnumString[m].pFormString[1]) << 8) | (SInt8)formEnumString[m].pFormString[0];
            if (formEnumString[m].cFormID != m)
            {
                Warning("formEnumString[ %d ].cFormID in TESForm.cpp is out of order.", m);
                failed = true;
            }
            for (UInt32 n = 0; n < 0x45; n++)
            {
                if (m != n && formEnumString[m].iFormString == formEnumString[n].iFormString)
                {
                    Warning("formEnumString[ %d ] and formEnumString[ %d ] have the same iFormString %s in TESForm.cpp.", m, n, formEnumString[m].pFormString);
                    failed = true;
                }
            }
        }
        MessageHandler::SetDisableWarningMessageBox(saved);
        if (failed)
            Error("You must fix the problems in TESForm.cpp to run this game.");
        bEnumStringsChecked = true;
    }
    SetFormType(NO_FORM);
    iFormFlags = 8;
    iFormID = 0;
#ifdef VIBLIVION
    if (pDataHandler && !pDataHandler->GetSaveLoad())
    {
        TESFile* file = (TESFile*)pDataHandler->GetActiveFile();
        if (file)
            SetFile(file);
        ScopedAllFormsLock kAllFormsLock;
        UInt32 uiNextID = pDataHandler->GetNextIDUnlocked();
        if (uiNextID <= 0x7FF)
            uiNextID = 0x800;
        this->iFormID = uiNextID;
        TESForm::allForms.SetAt(this->iFormID, this);
    }
#else
    if (pDataHandler && !pDataHandler->GetSaveLoad())
    {
        this->iFormID = pDataHandler->GetNextID();
        TESFile* file = (TESFile*)pDataHandler->GetActiveFile();
        if (file)
            SetFile(file);
        if (iFormID <= 0x7FF)
            SetFormID(0x800, true);
    }
    if (GetFormID())
        TESForm::allForms.SetAt(GetFormID(), this);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046AB60 XB1.2.1 ? PC1.2 0x0046AA20 PC1.1 0x00464A90 PC1.0 0x00464AE0 XB1.0 ?.
void TESForm::SetFireOff(bool abVal)
{
    if (abVal)
        iFormFlags |= 0x80;
    else
        this->iFormFlags &= ~0x80;
}

// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046BDA0 XB1.2.1 0x82193F20 PC1.2 0x0046BCA0 PC1.1 0x004653F0 PC1.0 0x004654C0 XB1.0 ?.
void TESForm::LoadData(TESFile* apFile, void* apData, UInt16 asSize)
{
    UInt16 sSize = apFile->GetChunkSize();
    UInt16 sOffset = asSize;
    UInt8* pData = (UInt8*)_alloca(sSize);
    apFile->GetChunkData(pData, sSize);
    memcpy(apData, pData, sSize < asSize ? sSize : asSize);
    TESUsesForm* pUses = dynamic_cast<TESUsesForm*>(this);
    TESValueForm* pValue = dynamic_cast<TESValueForm*>(this);
    TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>(this);
    TESWeightForm* pWeight = dynamic_cast<TESWeightForm*>(this);
    TESQualityForm* pQuality = dynamic_cast<TESQualityForm*>(this);
    TESAttackDamageForm* pAttack = dynamic_cast<TESAttackDamageForm*>(this);
    TESAttributes* pAttributes = dynamic_cast<TESAttributes*>(this);
    UInt32 ivalue;
    float fvalue;
    UInt16 svalue;
    if (pUses && sOffset < sSize)
    {
        pUses->SetFormUses(pData[sOffset]);
        sOffset += 1;
    }
    if (pValue && sOffset < sSize)
    {
        ivalue = *(UInt32*)(pData + sOffset);
        sOffset += 4;
        pValue->SetFormValue(ivalue);
    }
    if (pHealth && sOffset < sSize)
    {
        ivalue = *(UInt32*)(pData + sOffset);
        sOffset += 4;
        pHealth->SetFormHealth(ivalue);
    }
    if (pWeight && sOffset < sSize)
    {
        char pTemp[4];
        memcpy(pTemp, pData + sOffset, 4);
        fvalue = *(float*)pTemp;
        sOffset += 4;
        pWeight->SetFormWeight(fvalue);
    }
    if (pQuality && sOffset < sSize)
    {
        char pTemp[4];
        memcpy(pTemp, pData + sOffset, 4);
        fvalue = *(float*)pTemp;
        sOffset += 4;
        pQuality->SetFormQuality((UInt8)fvalue);
    }
    if (pAttack && sOffset < sSize)
    {
        svalue = *(UInt16*)(pData + sOffset);
        sOffset += 2;
        pAttack->SetAttackDamage(svalue);
    }
    if (pAttributes)
        pAttributes->UpdateComponentValues(pData + sOffset);
}

// Map with a value type that zeroes itself on construction and destruction.
// Type location src: inferred.
struct ZeroedValue
{
    UInt32 m_uiValue;  // Name src: inferred
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ZeroedValue() : m_uiValue(0) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~ZeroedValue() { m_uiValue = 0; }
};
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTMapClearValue(ZeroedValue& value) { value = ZeroedValue(); }
// Name src: EXE.
// FUNCTION PC1.2.1 0x0046C0D0 XB1.2.1 0x82302AB0 PC1.2 0x0057E200 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00573D00 XB1.2.1 0x821D7450 PC1.2 0x004CD230 PC1.1 - PC1.0 - XB1.0 ?.
template class NiTMap<unsigned int,ZeroedValue>;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B6C0 XB1.2.1 0x82193250 PC1.2 0x0046B5C0 PC1.1 0x004659B0 PC1.0 0x00465AC0 XB1.0 ?.
void TESForm::SetFile(TESFile* apFile)
{
    if (apFile)
    {
        TESFile* pparent = apFile->GetThreadSafeParent();
        if (pparent)
            apFile = pparent;
    }
    if (!apFile)
    {
        BSSimpleList<TESFile*>* pLastList = 0;
        for (BSSimpleList<TESFile*>* pList = &pSourceFiles; pList; pList = pList->m_pkNext)
        {
            if (pList->GetItem())
                pLastList = pList;
        }
        if (pLastList)
            pLastList->RemoveHead();
        else
            pSourceFiles.RemoveHead();
        return;
    }
    if (apFile->GetMaster())
    {
        pSourceFiles.RemoveAll();
        pSourceFiles.AddHead(apFile);
        return;
    }
    BSSimpleList<TESFile*>* pList = &pSourceFiles;
    BSSimpleList<TESFile*>* pLastList = 0;
    for (BSSimpleList<TESFile*>* pNode = &pSourceFiles; pNode; pNode = pNode->m_pkNext)
    {
        TESFile* plistFile = pNode->m_item;
        if (plistFile)
        {
            pLastList = pNode;
            if (plistFile == apFile)
                return;
        }
    }
    if (pLastList)
        pLastList->Append(apFile);
    else
        pList->AddHead(apFile);
}

void* FormHeap_Allocate(size_t auiSize);
void FormHeap_Free(void* apMemory);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046B370 XB1.2.1 0x82192918 PC1.2 0x0046B270 PC1.1 0x004646C0 PC1.0 0x00464710 XB1.0 ?.
void TESForm::CompressSaveBuffer()
{
    FORM* pFORM = (FORM*)TESForm::pFormBuffer;
    if (!pFORM || TESForm::iBufferSize <= sizeof(FORM) || (pFORM->flags & 0x40000))
        return;
    UInt32 ioriginalsize = TESForm::iBufferSize - sizeof(FORM);
    Bytef* pSource = (Bytef*)TESForm::pFormBuffer + sizeof(FORM);
    z_stream zstream;
    zstream.zalloc = 0;
    zstream.zfree = 0;
    zstream.opaque = 0;
    if (deflateInit(&zstream, Z_DEFAULT_COMPRESSION) != Z_OK)
    {
        Warning("Error initializing ZLib stream for deflate.");
        return;
    }
    UInt32 icompbuffsize = ioriginalsize * 2;
    Bytef* pbuffer = (Bytef*)FormHeap_Allocate(icompbuffsize);
    zstream.avail_in = ioriginalsize;
    zstream.next_in = pSource;
    zstream.avail_out = icompbuffsize;
    zstream.next_out = pbuffer;
    if (deflate(&zstream, Z_FINISH) == Z_STREAM_ERROR)
    {
        Warning("Error deflating ZLib stream.");
        FormHeap_Free(pbuffer);
        return;
    }
    UInt32 icompressedsize = icompbuffsize - zstream.avail_out;
    UInt32 inewbuffersize = icompressedsize + sizeof(FORM) + 4;
    FORM* pNew = (FORM*)FormHeap_Allocate(inewbuffersize);
    pFORM->flags |= 0x40000;
    pFORM->length = inewbuffersize - sizeof(FORM);
    *pNew = *pFORM;
    *(UInt32*)(pNew + 1) = ioriginalsize;
    memcpy((UInt8*)(pNew + 1) + 4, pbuffer, icompressedsize);
    FormHeap_Free(TESForm::pFormBuffer);
    TESForm::pFormBuffer = pNew;
    TESForm::iBufferSize = inewbuffersize;
    deflateEnd(&zstream);
    FormHeap_Free(pbuffer);
}

// FUNCTION PC1.2.1 0x0046C430 XB1.2.1 0x82194920 PC1.2 0x0046C330 PC1.1 0x00465DD0 PC1.0 0x00465E20 XB1.0 ?.


// Swaps the per-thread flag byte at +185 and returns the previous value.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046B5C0 XB1.2.1 ? PC1.2 0x0046B4C0 PC1.1 0x00464B90 PC1.0 0x00464BE0 XB1.0 ?.
UInt8 TESForm::AllowChanges(UInt8 abAllow)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    UInt8 boriginalValue = TLS_BYTE(0x185);
    TLS_BYTE(0x185) = abAllow;
#else
    // 1.0/1.1 keep the flag in the save/load manager instead of per thread.
    UInt8 boriginalValue = pSaveLoadGame->m_bAllowChanges;
    pSaveLoadGame->m_bAllowChanges = abAllow;
#endif
    return boriginalValue;
}

struct IDLE_ANIM_ROOT;
template <class T0, class T1> class BSTPersistentList;
template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x0046C240 XB1.2.1 0x82194728 PC1.2 0x0046C120 PC1.1 0x00465D40 PC1.0 0x00465D90 XB1.0 ?.
// FUNCTION PC1.2.1 0x0046C160 XB1.2.1 ? PC1.2 0x0046C040 PC1.1 0x00465BE0 PC1.0 0x00465C30 XB1.0 ?.
template class NiTMap<char const *, TESForm * >;

// FUNCTION PC1.2.1 0x0046C260 XB1.2.1 0x82194788 PC1.2 0x0046C140 PC1.1 0x00465D60 PC1.0 0x00465DB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0046C1D0 XB1.2.1 ? PC1.2 0x0046C0B0 PC1.1 0x00465C50 PC1.0 0x00465CA0 XB1.0 ?.
template class NiTStringTemplateMap<NiTMap<char const *, TESForm * >, TESForm * >;

// FUNCTION PC1.2.1 0x0046C0F0 XB1.2.1 0x82194AF8 PC1.2 0x0046BFD0 PC1.1 0x00433FF0 PC1.0 0x004340C0 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, TESForm * >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x0046C220 XB1.2.1 0x82194A98 PC1.2 0x0046C100 PC1.1 0x00435200 PC1.0 0x00435340 XB1.0 ?.
template class NiTPointerMap<unsigned int, TESForm * >;

struct ReferenceVolume;

struct IDLE_ANIM_ROOT;
template <class T0, class T1> class BSTPersistentList;
template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x0046B010 XB1.2.1 0x82194850 PC1.2 0x0046AF10 PC1.1 0x00465BC0 PC1.0 0x00465C10 XB1.0 ?.
template class NiTMapBase<DFALL<TESForm *>,char const *,TESForm *>;

// FUNCTION PC1.2.1 0x0046B060 XB1.2.1 0x821946C0 PC1.2 0x0046AF60 PC1.1 0x00465D00 PC1.0 0x00465D50 XB1.0 ?.
template class NiTMapBase<DFALL<TESForm * >, char const *, TESForm * >;

// FUNCTION PC1.2.1 0x0046AFF0 XB1.2.1 0x821947E8 PC1.2 0x0046AEF0 PC1.1 0x00433FD0 PC1.0 0x004340A0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,TESForm *>;

// FUNCTION PC1.2.1 0x0046B030 XB1.2.1 0x82194A30 PC1.2 0x0046AF30 PC1.1 0x004343F0 PC1.0 0x00434480 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, TESForm * >;

// Editor ID to form map.
// INIT PC1.2.1 0x009DBF80 XB1.2.1 ? PC1.2 0x009DBCA0 PC1.1 0x0099F980 PC1.0 0x0099BFA0 XB1.0 ?.
// DEST PC1.2.1 0x00A18530 XB1.2.1 ? PC1.2 0x00A18250 PC1.1 0x009F0110 PC1.0 0x009DEAC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06164 XB1.2.1 0x82A6FB2C PC1.2 0x00B06164 PC1.1 0x00AEDE54 PC1.0 0x00AD7AB4 XB1.0 ?. Name src: OR PDB
#ifdef VIBLIVION
// Port fix: the map copies its keys. Retail keys on the forms' editor-ID strings, which overrides and discarded
// records free (retail survives the read-after-free because its heap never unmaps).
BSTCaseInsensitiveStringMap<TESForm*> TESForm::allFormsByEditorID(0xFA1, true);
#else
BSTCaseInsensitiveStringMap<TESForm*> TESForm::allFormsByEditorID(0xFA1, false);
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void TESForm::InitializeDataComponent()
{
}

// Forms changed by the active plugin; entries are cleared rather than removed.
// INIT PC1.2.1 0x009DBF50 XB1.2.1 ? PC1.2 0x009DBC70 PC1.1 0x0099F960 PC1.0 0x0099BF80 XB1.0 ?.
// DEST PC1.2.1 0x00A18500 XB1.2.1 ? PC1.2 0x00A18220 PC1.1 0x009F00E0 PC1.0 0x009DEA90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0614C XB1.2.1 ? PC1.2 0x00B0614C PC1.1 0x00AC7D24 PC1.0 0x00AB2724 XB1.0 ?. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
NiTArray<TESForm*> TESForm::alteredForms(0x20, 0x20);
#else
NiTLargeArray<TESForm*> TESForm::alteredForms(0x20, 0x20);
#endif

#ifdef VIBLIVION
// The names forms had in the editor, both ways. References load on other threads too, hence the lock. Names are
// never removed, so the pointers GetKeptEditorID hands out stay good.
struct KeptEditorIDs
{
    std::mutex kLock;
    std::unordered_map<UInt32, const std::string*> kNames;
    std::unordered_map<std::string, UInt32> kForms;   // lower case

    static KeptEditorIDs& Get()
    {
        static KeptEditorIDs* spIDs = new KeptEditorIDs;
        return *spIDs;
    }
    static std::string Lower(const char* apText)
    {
        std::string sLower(apText);
        for (char& c : sLower)
            if (c >= 'A' && c <= 'Z')
                c += 'a' - 'A';
        return sLower;
    }
};

bool TESForm::SetFormEditorID(const char* apEditorID)
{
    UInt32 uiID = GetFormID();
    if (!apEditorID || !*apEditorID || !uiID || uiID >> 24 == 0xFF)
        return true;
    KeptEditorIDs& kIDs = KeptEditorIDs::Get();
    std::lock_guard<std::mutex> kGuard(kIDs.kLock);
    const std::string*& rpName = kIDs.kNames[uiID];
    if (!rpName || *rpName != apEditorID)
        rpName = new std::string(apEditorID);
    UInt32& ruiForm = kIDs.kForms[KeptEditorIDs::Lower(apEditorID)];
    if (uiID >> 24 >= ruiForm >> 24)   // of two forms with one name, the later plugin's
        ruiForm = uiID;
    return true;
}

const char* TESForm::GetKeptEditorID(UInt32 auiFormID)
{
    KeptEditorIDs& kIDs = KeptEditorIDs::Get();
    std::lock_guard<std::mutex> kGuard(kIDs.kLock);
    auto kFound = kIDs.kNames.find(auiFormID);
    return kFound != kIDs.kNames.end() ? kFound->second->c_str() : 0;
}

static TESForm* FindKeptForm(const char* apSearchID)
{
    if (!apSearchID || !*apSearchID)
        return 0;
    UInt32 uiID = 0;
    {
        KeptEditorIDs& kIDs = KeptEditorIDs::Get();
        std::lock_guard<std::mutex> kGuard(kIDs.kLock);
        auto kFound = kIDs.kForms.find(KeptEditorIDs::Lower(apSearchID));
        if (kFound != kIDs.kForms.end())
            uiID = kFound->second;
    }
    return uiID ? TESForm::GetFormByNumericID(uiID) : 0;
}
#endif

// Form with an editor ID.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046B280 XB1.2.1 0x82192728 PC1.2 0x0046B180 PC1.1 0x00465780 PC1.0 0x00465860 XB1.0 ?.
TESForm* TESForm::GetFormByEditorID(const char* apSearchID)
{
    TESForm* pTempForm = 0;
    if (apSearchID && *apSearchID && TESForm::allFormsByEditorID.GetAt(apSearchID, pTempForm))
        return pTempForm;
#ifdef VIBLIVION
    return FindKeptForm(apSearchID);
#else
    return 0;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESFile* TESDataHandler::GetActiveFile()
{
    return pActiveFile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESHealthForm::SetFormHealth(UInt32 a)
{
    iHealth = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetLoadingCreatedBaseObjects()
{
    return ((m_iSaveLoadStates >> 17) & 1) ? true : false;
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00443260 PC1.0 0x00443390 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00465DC0 PC1.0 0x00465E10 XB1.0 ?.
