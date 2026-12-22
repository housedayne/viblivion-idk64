// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESNPC.cpp).
#include "OBSE/Hooks_Blockhead.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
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
#include "BSShared/BSCloningProcess.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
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
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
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
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/FaceGen/binaryFile.hpp"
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
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "SDK/FaceGen/FanControls.hpp"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESAmmo.h"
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
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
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
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"
#include "TESShared/BipedAnim.h"

// GLOBAL PC1.2.1 0x00B10BC4 XB1.2.1 ? PC1.2 0x00B10BC4 PC1.1 0x00AD1B90 PC1.0 0x00ABC590 XB1.0 ?. Name src: OR PDB
const char* sexName[2] = { "Male", "Female" };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00522230 XB1.2.1 ? PC1.2 0x00522460 PC1.1 0x00516BE0 PC1.0 0x00517170 XB1.0 ?.
float TESNPC::GetSexFaceOffset()
{
    float fResult;
    if (!GetSex())
        fResult = -2.0f;
    else
        fResult = 2.0f;
    return fResult;
}

// FUNCTION PC1.2.1 0x00526CE0 XB1.2.1 0x82275988 PC1.2 0x00526C90 PC1.1 0x0051BB10 PC1.0 0x0051BF30 XB1.0 ?.
FaceGenNpcData::~FaceGenNpcData()
{
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E3C20 XB1.2.1 0x829E55B0 PC1.2 0x009E3940 PC1.1 0x009B0CB0 PC1.0 0x009A3C90 XB1.0 ?.
// DEST PC1.2.1 0x00A1C1E0 XB1.2.1 0x82A19768 PC1.2 0x00A1BF00 PC1.1 0x009F21D0 PC1.0 0x009E0B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362E4 XB1.2.1 ? PC1.2 0x00B362E4 PC1.1 0x00AF4750 PC1.0 0x00ADBCF8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
// INIT PC1.2.1 0x009E3C50 XB1.2.1 0x829E55F0 PC1.2 0x009E3970 PC1.1 0x009B0CD0 PC1.0 0x009A3CB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C1F0 XB1.2.1 0x82A19778 PC1.2 0x00A1BF10 PC1.1 0x009F21E0 PC1.0 0x009E0B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362EC XB1.2.1 ? PC1.2 0x00B362EC PC1.1 0x00AF4704 PC1.0 0x00ADBCAC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
// INIT PC1.2.1 0x009E3BD0 XB1.2.1 0x829E5530 PC1.2 0x009E38F0 PC1.1 0x009B0C70 PC1.0 0x009A3C50 XB1.0 ?.
// DEST PC1.2.1 0x00A1C1C0 XB1.2.1 0x82A19748 PC1.2 0x00A1BEE0 PC1.1 0x009F21B0 PC1.0 0x009E0B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362D4 XB1.2.1 ? PC1.2 0x00B362D4 PC1.1 0x00AF472C PC1.0 0x00ADBCD4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESNPC::fNPCGeneticVariation("fNPCGeneticVariation", 0.5f);
// INIT PC1.2.1 0x009E3C00 XB1.2.1 0x829E5570 PC1.2 0x009E3920 PC1.1 0x009B0C90 PC1.0 0x009A3C70 XB1.0 ?.
// DEST PC1.2.1 0x00A1C1D0 XB1.2.1 0x82A19758 PC1.2 0x00A1BEF0 PC1.1 0x009F21C0 PC1.0 0x009E0B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B362DC XB1.2.1 ? PC1.2 0x00B362DC PC1.1 0x00AF4714 PC1.0 0x00ADBCBC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> TESNPC::iVampirismAgeOffset("iVampirismAgeOffset", 20);

// Pointer arrays share one compacting body with NiTArray<TESPathGridPoint*>::Compact.
template <> void NiTArray<FaceGenUndo*>::UpdateSize();

// Type location src: inferred.
// CLASS Vector3. Name src: OR PDB
struct Vector3
{
    // Out-of-line NiPoint3::operator-.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004121A0 XB1.2.1 ? PC1.2 F0x00412170 PC1.1 F0x004117B0 PC1.0 F0x00411910 XB1.0 ?.
    Vector3 operator-(const Vector3& other) const;

    float x, y, z;  // Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004121A0 XB1.2.1 ? PC1.2 F0x00412170 PC1.1 F0x004117B0 PC1.0 F0x00411910 XB1.0 ?.
Vector3 Vector3::operator-(const Vector3& other) const
{
    Vector3 result;
    result.x = x - other.x;
    result.y = y - other.y;
    result.z = z - other.z;
    return result;
}

// State and target of the yield prompt.
// GLOBAL PC1.2.1 0x00B362CC XB1.2.1 ? PC1.2 0x00B362CC PC1.1 0x00AF46DC PC1.0 0x00ADBC84 XB1.0 ?. Name src: OR PDB
SInt32 bFeed;
// GLOBAL PC1.2.1 0x00B362D0 XB1.2.1 ? PC1.2 0x00B362D0 PC1.1 0x00AF46E0 PC1.0 0x00ADBC88 XB1.0 ?. Name src: OR PDB
Actor* pInnocentref;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00522760 XB1.2.1 ? PC1.2 0x00522990 PC1.1 0x00517090 PC1.0 0x00517620 XB1.0 ?.
void TESNPC::InitDisposition()
{
    SInt32 iValue;
    if (GetSex() == SEX_FEMALE)
        iValue = GetFormRace()->GetFemaleAttribute(ActorValue::PERSONALITY);
    else
        iValue = GetFormRace()->GetMaleAttribute(ActorValue::PERSONALITY);
    SetAttributeValue(ActorValue::PERSONALITY, iValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00521B60 XB1.2.1 0x82277088 PC1.2 0x00521D90 PC1.1 0x00517320 PC1.0 0x005178B0 XB1.0 ?.
void TESNPC::GetVampireFeedOrTalk()
{
    bFeed = (Interface::GetMessageMenuResult() == 1) ? 2 : 1;
    pInnocentref->Activate(pPlayer, 0, 0, 1);
    pInnocentref = 0;
}
// Whether to print AI messages to the console.

// Activation messages.
// GLOBAL PC1.2.1 0x00B38B18 XB1.2.1 ? PC1.2 0x00B38B18 PC1.1 0x00AF8058 PC1.0 0x00ADE8A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoTalkUnConscious;
// GLOBAL PC1.2.1 0x00B38B20 XB1.2.1 ? PC1.2 0x00B38B20 PC1.1 0x00AF7840 PC1.0 0x00ADE890 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoTalkFleeing;
// GLOBAL PC1.2.1 0x00B38B28 XB1.2.1 ? PC1.2 0x00B38B28 PC1.1 0x00AF7A08 PC1.0 0x00ADE9D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoPickpocketAgain;
// GLOBAL PC1.2.1 0x00B372F8 XB1.2.1 ? PC1.2 0x00B372F8 PC1.1 0x00AF6304 PC1.0 0x00ADD48C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sActivateNPCCalmed;
// GLOBAL PC1.2.1 0x00B38DD0 XB1.2.1 ? PC1.2 0x00B38DD0 PC1.1 0x00AF85F4 PC1.0 0x00ADF6A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYieldAccepted;
// GLOBAL PC1.2.1 0x00B38DD8 XB1.2.1 ? PC1.2 0x00B38DD8 PC1.1 0x00AF7860 PC1.0 0x00ADEDF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYieldRejected;
// GLOBAL PC1.2.1 0x00B394A8 XB1.2.1 ? PC1.2 0x00B394A8 PC1.1 0x00AF7DAC PC1.0 0x00ADEE30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sVampireFeedQuestion;
// GLOBAL PC1.2.1 0x00B394B0 XB1.2.1 ? PC1.2 0x00B394B0 PC1.1 0x00AF88E4 PC1.0 0x00ADF968 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sVampireFeed;
// GLOBAL PC1.2.1 0x00B38D70 XB1.2.1 ? PC1.2 0x00B38D70 PC1.1 0x00AF80E0 PC1.0 0x00ADF160 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPickpocket;
// GLOBAL PC1.2.1 0x00B394B8 XB1.2.1 ? PC1.2 0x00B394B8 PC1.1 0x00AF80AC PC1.0 0x00ADEB88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sVampireTalk;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00521B30 XB1.2.1 0x82277070 PC1.2 0x00521D60 PC1.1 0x005172F0 PC1.0 0x00517880 XB1.0 ?.
TESCombatStyle* TESNPC::GetCombatStyle()
{
    return pCombatStyle;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00521B40 XB1.2.1 0x82277078 PC1.2 0x00521D70 PC1.1 0x00517300 PC1.0 0x00517890 XB1.0 ?.
void TESNPC::SetCombatStyle(TESCombatStyle* apCombatStyle)
{
    pCombatStyle = apCombatStyle;
    TESForm::AddChange(kModified_CombatStyle);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00521BD0 XB1.2.1 ? PC1.2 0x00521E00 PC1.1 0x005173F0 PC1.0 0x005179F0 XB1.0 ?.
void TESNPC::Revert(UInt32 aiFlags)
{
    TESActorBase::Revert(aiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00526230 XB1.2.1 0x822788A0 PC1.2 0x005261E0 PC1.1 0x0051B740 PC1.0 0x0051BB50 XB1.0 ?.
void TESNPC::SaveFaceGen(Character* apCharacter)
{
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
        {
            UInt32 inumrows = RaceFaceOffsetCoord[i][j].numRows();
            UInt32 inumcolumns = RaceFaceOffsetCoord[i][j].numCols();
            for (UInt32 r = 0; r < inumrows; r++)
            {
                for (UInt32 c = 0; c < inumcolumns; c++)
                {
                    float foffset = RaceFaceOffsetCoord[i][j][r][c];
                    SaveGameData(&foffset, 4);
                }
            }
        }
    }
    UInt32 iraceID = 0;
    if (GetFormRace())
        iraceID = GetFormRace()->GetFormID();
    SaveNumericID(&iraceID, 4);
    UInt32 ihairID = 0;
    if (pHair)
        ihairID = this->pHair->GetFormID();
    SaveNumericID(&ihairID, 4);
    UInt32 ieyeID = 0;
    if (pEyeColor)
        ieyeID = this->pEyeColor->GetFormID();
    SaveNumericID(&ieyeID, 4);
    SaveGameData(&fHairLength, 4);
    SaveGameData(&iHairColor, 4);
    bool bfemale = false;
    if (GetSex() == SEX_FEMALE)
        bfemale = true;
    SaveGameData(&bfemale, 1);
}

// FUNCTION PC1.2.1 0x00526C00 XB1.2.1 0x8227B508 PC1.2 0x00526BC0 PC1.1 0x0051BAC0 PC1.0 0x0051BF20 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526EE0 XB1.2.1 0x82272018 PC1.2 0x00526E90 PC1.1 0x0051BC30 PC1.0 0x0051C050 XB1.0 ?.

// FUNCTION PC1.2.1 0x00521D70 XB1.2.1 0x8227B550 PC1.2 0x00521FA0 PC1.1 0x00517550 PC1.0 0x00517B30 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00526C10 XB1.2.1 0x8227B500 PC1.2 0x00526BD0 PC1.1 0x0051BA40 PC1.0 0x0051BE60 XB1.0 ?.
// FUNCTION PC1.2.1 0x00521BA0 XB1.2.1 0x82278660 PC1.2 0x00521DD0 PC1.1 0x00517360 PC1.0 0x005178F0 XB1.0 ?.
UInt16 TESNPC::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESActorBase::GetSaveSize(aiFlags); // 1.0/1.1: 16-bit accumulator
    if (aiFlags & CHANGE_NPC_SKILLS)
        isize += 0x15;
    if (aiFlags & kModified_CombatStyle)
        isize += 4;
    return isize;
}

// FUNCTION PC1.2.1 0x00526C20 XB1.2.1 0x8227B518 PC1.2 0x00526BE0 PC1.1 0x0051BA80 PC1.0 0x0051BEC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526C30 XB1.2.1 0x8227B520 PC1.2 0x00526BF0 PC1.1 0x0051BAA0 PC1.0 0x0051BEF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526C40 XB1.2.1 0x8227B4D8 PC1.2 0x00526BB0 PC1.1 0x0051BA60 PC1.0 0x0051BE90 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00521DA0 XB1.2.1 0x82272430 PC1.2 0x00521FD0 PC1.1 0x00517630 PC1.0 0x00517BE0 XB1.0 ?.
void TESNPC::ClearData()
{
    if (!pSaveLoadGame->GetLoading())
    {
        spHeadBiped = 0;
        spHeadSkinned = spHeadBiped;
        spBodyModTexture = 0;
    }
    sLastRaceFaceNum = 0xFF;
    TESForm::ClearData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00526CA0 XB1.2.1 0x8227B4E8 PC1.2 0x00526C70 PC1.1 0x0051BAE0 PC1.0 0x0051BEB0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00524100 XB1.2.1 0x82274438 PC1.2 0x005240E0 PC1.1 0x00517810 PC1.0 0x00517F50 XB1.0 ?.
NiPointer<NiTexture> TESNPC::GetHeadPartModTexture(RACE_HEAD_PART aePart)
{
    if (GetActorValue(ActorValue::VAMPIRISM))
        return 0;
    TESFile* pmaster = GetFile(0);
    if (!pmaster || !pmaster->GetMaster())
        return 0;
    if (aePart > 2)
        return BSFaceGenManager::GetDefaultBaseModulationTexture();
    if ((aePart == 2 && GetSex() != SEX_FEMALE) || (aePart == 1 && GetSex() != SEX_MALE))
        return BSFaceGenManager::GetDefaultBaseModulationTexture();
    char filename[0x104];
    sprintf(filename, "data\\Textures\\Faces\\%s\\%08X_%i.dds", pmaster->GetFilename(), GetFormID(), aePart);
    NiPointer<NiTexture> spTexture(tes->CreateTextureImage(filename, 1, 1));
    return spTexture;
}

// FUNCTION PC1.2.1 0x00526CB0 XB1.2.1 0x8227B528 PC1.2 0x00526C80 PC1.1 0x0051BAD0 PC1.0 0x0051BE80 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526CC0 XB1.2.1 0x8227B530 PC1.2 0x00526C50 PC1.1 0x0051BAF0 PC1.0 0x0051BEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526CD0 XB1.2.1 0x8227B538 PC1.2 0x00526C60 PC1.1 0x0051BB00 PC1.0 0x0051BF10 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00523170 XB1.2.1 ? PC1.2 0x005233A0 PC1.1 0x005171A0 PC1.0 0x00517730 XB1.0 ?.
BipedAnim* TESNPC::CreateBipedAnim(TESObjectREFR* apRef)
{
    BipedAnim* pBipedAnim = apRef->GetBiped();
    if (pBipedAnim)
    {
        Warning("This npc \"%s\" has already been used.\r\nOnly the first reference will be used.\r\n",
            GetFormEditorID());
    }
    else
    {
        pBipedAnim = new BipedAnim(apRef, 0);
        apRef->SetBiped(pBipedAnim);
    }
    return pBipedAnim;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005232D0 XB1.2.1 0x82276F38 PC1.2 0x00523500 PC1.1 0x00517240 PC1.0 0x005177D0 XB1.0 ?.
SInt32 TESNPC::GetActorValue(ActorValue::Index aiWhich)
{
    SInt32 iresult = 0;
    if (ActorValue::IsSkill(aiWhich))
        iresult = data.cSkill[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhich)];
    else if (!ActorValue::IsVirtue(aiWhich))
        iresult = TESActorBase::GetActorValue(aiWhich);
    return iresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00523310 XB1.2.1 0x82276FD0 PC1.2 0x00523540 PC1.1 0x00517290 PC1.0 0x00517820 XB1.0 ?.
void TESNPC::SetActorValue(ActorValue::Index aiWhich, SInt32 aiValue)
{
    if (ActorValue::IsSkill(aiWhich))
    {
        data.cSkill[ActorValue::ToArrayIndex(ActorValue::SKILL, aiWhich)] = aiValue;
        TESForm::AddChange(CHANGE_NPC_SKILLS);
        return;
    }
    if (ActorValue::IsVirtue(aiWhich))
        return;
    TESActorBase::SetActorValue(aiWhich, aiValue);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00526C60 XB1.2.1 0x8227B4F0 PC1.2 0x00526C20 PC1.1 0x0051BA90 PC1.0 0x0051BED0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00523370 XB1.2.1 0x822786C0 PC1.2 0x005235A0 PC1.1 0x00517390 PC1.0 0x00517920 XB1.0 ?.
void TESNPC::SaveGame(UInt32 aiFlags)
{
    TESActorBase::SaveGame(aiFlags);
    if (aiFlags & CHANGE_NPC_SKILLS)
        SaveGameData(data.cSkill, sizeof(data.cSkill));
    if (aiFlags & kModified_CombatStyle)
    {
        UInt32 icombatstyleID = 0;
        if (pCombatStyle)
            icombatstyleID = this->pCombatStyle->GetFormID();
        SaveNumericID(&icombatstyleID, 4);
    }
}

// FUNCTION PC1.2.1 0x00526C70 XB1.2.1 0x8227B4F8 PC1.2 0x00526C30 PC1.1 0x0051BAB0 PC1.0 0x0051BF00 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526C80 XB1.2.1 0x8227B510 PC1.2 0x00526C40 PC1.1 0x0051BA70 PC1.0 0x0051BEA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00526C90 XB1.2.1 0x8227B4E0 PC1.2 0x00526C10 PC1.1 0x0051BA50 PC1.0 0x0051BE70 XB1.0 ?.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00525380 XB1.2.1 0x82278738 PC1.2 0x00525360 PC1.1 0x0051A130 PC1.0 0x00517980 XB1.0 ?.
void TESNPC::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    TESActorBase::LoadGame(aiFlags, aiCurrentFlags);
    if (aiFlags & CHANGE_NPC_SKILLS)
        LoadGameData(data.cSkill, sizeof(data.cSkill));
    if (aiFlags & kModified_CombatStyle)
    {
        UInt32 icombatstyleID;
        LoadNumericID(&icombatstyleID, 4);
        pCombatStyle = dynamic_cast<TESCombatStyle*>(TESForm::GetFormByNumericID(icombatstyleID));
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // Added in 1.1.
    if (GetFormID() != 7)
        PresetVampirismActorValue();
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005233D0 XB1.2.1 0x822787E8 PC1.2 0x00523600 PC1.1 0x00517400 PC1.0 0x00517A00 XB1.0 ?.
bool TESNPC::FindInFileFast(TESFile* apFile)
{
    if (apFile && iFileOffset && apFile->OpenTES(NiFile::READ_ONLY, false) && apFile->SetOffset(iFileOffset)
        && apFile->GetTESForm() == formEnumString[35].cFormID && apFile->GetFormData()->iFormID == GetFormID())
        return true;
    return false;
}

// Returns the default face data.

// FUNCTION PC1.2.1 0x00527220 XB1.2.1 0x82271D38 PC1.2 0x00526F50 PC1.1 0x0051C180 PC1.0 0x0051C5A0 XB1.0 ?.
TESNPC::TESNPC()
{
    SetFormType(NPC__ID);
    TESNPC::InitializeData();
    TESAIForm::SetResponsibility(50);
    TESAIForm::SetAggression(5);
    TESAIForm::SetConfidence(50);
    TESAIForm::SetEnergy(50);
    iFileOffset = 0;
}

// FUNCTION PC1.2.1 0x00526A70 XB1.2.1 0x82272078 PC1.2 0x00526A20 PC1.1 0x0051B8B0 PC1.0 0x0051BCC0 XB1.0 ?.
TESNPC::~TESNPC()
{
    ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005255A0 XB1.2.1 0x82272208 PC1.2 0x00525550 PC1.1 0x0051AFC0 PC1.0 0x0051B3D0 XB1.0 ?.
void TESNPC::InitializeData()
{
    memset(data.cSkill, 0, sizeof(data.cSkill));
    pHair = 0;
    fHairLength = 0.0f;
    pEyeColor = 0;
    if (!pSaveLoadGame->GetLoading())
    {
        spHeadSkinned = 0;
        spHeadBiped = spHeadSkinned;
        spBodyModTexture = 0;
    }
    sLastRaceFaceNum = 0xFF;
    pCl = 0;
    pCombatStyle = 0;
    iHairColor = 0x19324B;
    BSFaceGenManager::CopyFaceGenCoord(BSFaceGenManager::GetFaceGenCoord(), GetOffsetFaceCoord());
    for (SInt32 i = 0; i < 2; i++)
    {
        for (SInt32 j = 0; j < 2; j++)
        {
            RaceFaceOffsetCoord[i][j].setZero();
            VampireFaceOffsetCoord[i][j].setZero();
        }
    }
    memset(data.cSkill, 5, sizeof(data.cSkill));
    TESForm::InitializeData();
    SetFlag(0x200, false);
    iHealth = 50;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00521A10 XB1.2.1 0x822724D0 PC1.2 0x00521C40 PC1.1 0x00516900 PC1.0 0x00516E90 XB1.0 ?.
CPP_INLINE FaceGenData* TESNPC::GetOffsetFaceCoord()
{
    return (FaceGenData*)(GetActorValue(ActorValue::VAMPIRISM) ? VampireFaceOffsetCoord : RaceFaceOffsetCoord);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00521E40 XB1.2.1 0x8234CBF8 PC1.2 0x00522070 PC1.1 0x005176D0 PC1.0 0x00517C80 XB1.0 ?.
void TESNPC::ResetFaceCoord()
{
    BSFaceGenManager::CopyFaceGenCoord(BSFaceGenManager::GetFaceGenCoord(), GetOffsetFaceCoord());
    BSFaceGenManager::InitFaceGenCoord(GetOffsetFaceCoord());
    spBodyModTexture = 0;
}

// Falls back to the default skeleton.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00523F00 XB1.2.1 0x82272AB8 PC1.2 0x00523EE0 PC1.1 0x00517760 PC1.0 0x00517D10 XB1.0 ?.
const char* TESNPC::GetModel() const
{
    if (cModel.Length())
        return this->cModel.c_str();
    return "Characters\\_Male\\skeleton.nif";
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00525790 XB1.2.1 0x82272B18 PC1.2 0x00525740 PC1.1 0x0051B180 PC1.0 0x0051B590 XB1.0 ?.
void TESNPC::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESActorBaseData::Save();
    TESRaceForm::Save();
    TESSpellList::Save();
    if (pCl)
        AddChunk(CNAM_ID, pCl->GetFormID());
    SaveData(data.cSkill, sizeof(data.cSkill));
    if (pHair)
    {
        AddChunk(HNAM_ID, this->pHair->GetFormID());
        AddChunk(LNAM_ID, fHairLength);
    }
    if (pEyeColor)
        AddChunk(ENAM_ID, this->pEyeColor->GetFormID());
    AddChunk(HCLR_ID, iHairColor);
    if (GetCombatStyle())
        AddChunk(ZNAM_ID, GetCombatStyle()->GetFormID());
    {
        UInt32 imemsize = RaceFaceOffsetCoord[0][0].nrows;
        if (imemsize)
        {
            UInt32 isize = imemsize * sizeof(float);
            float* pfloats = (float*)g_formHeap.AllocateMemory(isize, 1);
            memset(pfloats, 0, isize);
            for (UInt32 i = 0; i < imemsize; i++)
                pfloats[i] = RaceFaceOffsetCoord[0][0][i][0];
            AddChunk((CHUNK_ID)'SGGF', pfloats, isize);
            g_formHeap.FreeIfNotNull(pfloats);
        }
    }
    {
        UInt32 imemsize = RaceFaceOffsetCoord[0][1].nrows;
        if (imemsize)
        {
            UInt32 isize = imemsize * sizeof(float);
            float* pfloats = (float*)g_formHeap.AllocateMemory(isize, 1);
            memset(pfloats, 0, isize);
            for (UInt32 i = 0; i < imemsize; i++)
                pfloats[i] = RaceFaceOffsetCoord[0][1][i][0];
            AddChunk((CHUNK_ID)'AGGF', pfloats, isize);
            g_formHeap.FreeIfNotNull(pfloats);
        }
    }
    {
        UInt32 imemsize = RaceFaceOffsetCoord[1][0].nrows;
        if (imemsize)
        {
            UInt32 isize = imemsize * sizeof(float);
            float* pfloats = (float*)g_formHeap.AllocateMemory(isize, 1);
            memset(pfloats, 0, isize);
            for (UInt32 i = 0; i < imemsize; i++)
                pfloats[i] = RaceFaceOffsetCoord[1][0][i][0];
            AddChunk((CHUNK_ID)'STGF', pfloats, isize);
            g_formHeap.FreeIfNotNull(pfloats);
        }
    }
    AddChunk(FNAM_ID, sLastRaceFaceNum);
    CloseForm();
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00527E40 XB1.2.1 0x82272FC8 PC1.2 0x00527B70 PC1.1 0x0051DB80 PC1.0 0x0051DFA0 XB1.0 ?.
bool TESNPC::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != NPC__ID)
        return false;
    iFileOffset = apFile->GetOffset();
    LoadForm(apFile);
    SetInitialized(0);
    bool bfacewarned = false;
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        UInt32 i = -1;
        SInt32 j = -1;
        switch (chunkid)
        {
        case '0MAN':
        case '1MAN':
        case '2MAN':
        case '3MAN':
            if (!bfacewarned)
            {
                Warning("Found face texture for NPC '%s' (%08X) in file '%s'", GetFormEditorID(), GetFormID(),
                apFile->GetFilename());
                bfacewarned = true;
            }
            break;
        case 'ATAD':
            {
                UInt32 itempint = GetDataSizeAdded();
                itempint = apFile->GetChunkSize() - itempint;
                if (itempint == 0x17)
                {
                    struct { UInt8 pad00; UInt8 skills[0x15]; UInt8 pad16; } kOldData;
                    memset(&kOldData, 0, sizeof(kOldData));
                    LoadData(apFile, &kOldData, itempint);
                    memcpy(this->data.cSkill, kOldData.skills, sizeof(this->data.cSkill));
                }
                else if (itempint == 0x15)
                    LoadData(apFile, data.cSkill, itempint);
                else
                    Warning("Unrecognized data format for NPC '%s' (%08X) in file '%s'.", GetFormEditorID(),
            GetFormID(), apFile->GetFilename());
            }
            break;
        case 'DIKP':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESAIForm::AddPackage((TESPackage*)(uintptr_t)tempint);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESScriptableForm::pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANC':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pCl = (TESClass*)(uintptr_t)tempint;
            }
            break;
        case 'MANS':
            {
                struct { UInt32 formID; UInt32 rank; } rwData;
                memset(&rwData, 0, sizeof(rwData));
                apFile->GetChunkData(&rwData, 8);
                TESActorBaseData::SetFactionRank((TESFaction*)(uintptr_t)rwData.formID, rwData.rank);
            }
            break;
        case 'MANI':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESActorBaseData::pDeathItem = (TESLevItem*)(uintptr_t)tempint;
            }
            break;
        case 'MANR':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                SetFormRace((TESRace*)(uintptr_t)tempint);
            }
            break;
        case 'MANH':
            {
                UInt32 iid;
                apFile->GetChunkData(iid);
                AddCompileIndex(iid, apFile);
                TESHair* phair = dynamic_cast<TESHair*>(pDataHandler->LookupForm(iid));
                if (phair)
                    pHair = phair;
                else
                    Warning("Could not find hair (%08X) on NPC '%s' (%08X).", iid, GetFormEditorID(), GetFormID());
            }
            break;
        case 'MANL':
            {
                float flen;
                apFile->GetChunkData(flen);
                if (flen < 0.0f)
                    flen = 0.0f;
                else if (flen > 1.0f)
                    flen = 1.0f;
                fHairLength = flen;
            }
            break;
        case 'MANE':
            {
                UInt32 iid;
                apFile->GetChunkData(iid);
                AddCompileIndex(iid, apFile);
                TESEyes* peyes = dynamic_cast<TESEyes*>(pDataHandler->LookupForm(iid));
                if (peyes)
                    pEyeColor = peyes;
                else
                    Warning("Could not find eyes (%08X) on NPC '%s' (%08X).", iid, GetFormEditorID(), GetFormID());
            }
            break;
        case 'MANF':
            if (apFile->GetChunkSize() >= 2)
                apFile->GetChunkData(sLastRaceFaceNum);
            break;
        case 'MANZ':
            {
                UInt32 iid;
                apFile->GetChunkData(iid);
                SetCombatStyle((TESCombatStyle*)(uintptr_t)iid);
            }
            break;
        case 'OTNC':
            {
                CONTAINER_OBJECT_FILE cfile;
                memset(&cfile, 0, sizeof(cfile));
                apFile->GetChunkData(&cfile, 8);
                TESContainer::SetContainerInitialized(0);
                TESContainer::AddObject(&cfile);
            }
            break;
        case 'OLPS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                TESSpellList::AddSpell((TESForm*)(uintptr_t)tempint);
            }
            break;
        case '9MAN':
        case 'RLCH':
            apFile->GetChunkData(iHairColor);
            break;
        case 'SBCA':
            apFile->GetChunkData(&(TESActorBaseData::actorData), 0x10);
            break;
        case 'SGGF':
            if (i == -1)
            {
                i = 0;
                j = 0;
            }
        case 'AGGF':
            if (i == -1)
            {
                i = 0;
                j = 1;
            }
        case 'STGF':
            if (i == -1)
            {
                i = 1;
                j = 0;
            }
            {
                UInt32 idatasize = apFile->GetChunkSize();
                UInt32 imemsize = idatasize / 4;
                RaceFaceOffsetCoord[i][j].resize(imemsize, 1);
                float* pfloats = (float*)_alloca(idatasize);
                memset(pfloats, 0, idatasize);
                apFile->GetChunkData(pfloats, idatasize);
                for (UInt32 k = 0; k < imemsize; k++)
                    RaceFaceOffsetCoord[i][j][k][0] = pfloats[k];
                BSFaceGenManager::CopyFaceGenCoord(&RaceFaceOffsetCoord, &VampireFaceOffsetCoord);
            }
            break;
        case 'TDIA':
            {
                AIDATA kAIData;
                memset(&kAIData, 0, sizeof(kAIData));
                apFile->GetChunkData(&kAIData, 0xC);
                TESAIForm::SetAIData(&kAIData);
            }
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        case 'ZFFK':
            TESAnimation::LoadAnimationChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    if (this->GetFormID() == 7 && pPlayer && !pPlayer->GetObjectReference())
        pPlayer->SetObjectReference(this);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00523F40 XB1.2.1 0x82273880 PC1.2 0x00523F20 PC1.1 0x00519F80 PC1.0 0x00517D50 XB1.0 ?.
void TESNPC::InitItem()
{
    if (TESForm::GetInitialized())
        return;
    TESScriptableForm::InitItem(this);
    TESContainer::InitItem(this);
    TESAIForm::InitItem(this);
    TESRaceForm::InitItem(this);
#ifdef VIBLIVION
    // A race override can leave the stock human skeleton on a tailed NPC.
    // Match the race menu's choice, but preserve explicit custom skeletons.
    extern SettingT<GameSettingCollection> sNPCModelBeast;
    if (GetFormRace() && GetFormRace()->GetTailModel(SEX_MALE) &&
        !_stricmp(GetModel(), "Characters\\_Male\\Skeleton.NIF") &&
        sNPCModelBeast.uValue.str && *sNPCModelBeast.uValue.str)
        TESModel::SetModel(sNPCModelBeast.uValue.str);
#endif
    TESActorBaseData::InitItem(this);
    TESSpellList::InitItem(this);
    if (pCl)
    {
        UInt32 tempID = (UInt32)(uintptr_t)pCl;
        AddCompileIndex(tempID, GetFile(-1));
        pCl = dynamic_cast<TESClass*>(TESForm::GetFormByNumericID(tempID));
    }
    if (IsAutoCalc())
        InitValues(false);
    {
        UInt32 tempint;
        if (GetCombatStyle() && (tempint = (UInt32)(uintptr_t)GetCombatStyle()) != 0)
        {
            AddCompileIndex(tempint, GetFile(-1));
            TESCombatStyle* pcombatStyle = dynamic_cast<TESCombatStyle*>(TESForm::GetFormByNumericID(tempint));
            if (pcombatStyle)
                SetCombatStyle(pcombatStyle);
            else
            {
                Warning("Combat Style (%08X) not found in InitItem for NPC (%08X) '%s'.",
                             tempint, (GetFormID()), GetFormEditorID());
            }
        }
    }
    if (static_cast<TESHealthForm*>(this)->GetFormHealth() <= 0)
        SetStartsDead(1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    else
        SetStartsDead(0);
#endif
    if (GetFormID() == 7)
    {
        TESActorBaseData::SetFatigue(0);
        SetHealth(0);
        TESActorBaseData::SetSpellPoints(0);
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    else
        PresetVampirismActorValue();
#endif
    SetInitialized(1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00521ED0 XB1.2.1 0x82273B80 PC1.2 0x00522100 PC1.1 0x00516920 PC1.0 0x00516EB0 XB1.0 ?.
void TESNPC::Copy(TESForm* apCopy)
{
    TESNPC* npc = dynamic_cast<TESNPC*>(apCopy);
    if (!npc)
        return;
    TESSpellList::CopyComponent(apCopy);
    TESRaceForm::CopyComponent(apCopy);
    TESActorBaseData::CopyComponent(apCopy);
    TESHealthForm::CopyComponent(apCopy);
    TESAttributes::CopyComponent(apCopy);
    TESFullName::CopyComponent(apCopy);
    TESModel::CopyComponent(apCopy);
    memcpy(GetData(), npc->GetData(), sizeof(data.cSkill));
    pCl = npc->pCl;
    pHair = npc->pHair;
    fHairLength = npc->fHairLength;
    pEyeColor = npc->pEyeColor;
    memcpy(&iHairColor, &npc->iHairColor, sizeof(iHairColor));
    SetCombatStyle(npc->GetCombatStyle());
    BSFaceGenManager::CopyFaceGenCoord(npc->GetOffsetFaceCoord(),
GetOffsetFaceCoord());
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00522040 XB1.2.1 0x82273CA0 PC1.2 0x00522270 PC1.1 0x00516A70 PC1.0 0x00517000 XB1.0 ?.
bool TESNPC::Compare(TESForm* apCompare)
{
    TESNPC* pComp = dynamic_cast<TESNPC*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    else
    {
        if (memcmp(&data, &pComp->data, sizeof(data)) != 0)
            return true;
        if (pCl != pComp->pCl)
            return true;
        do
        {
            if (pHair != pComp->pHair)
                return true;
            if (fHairLength != pComp->fHairLength)
                return true;
            if (pEyeColor != pComp->pEyeColor)
                return true;
        } while (0);
        if (iHairColor != pComp->iHairColor)
            return true;
        if (BSFaceGenManager::CompareFaceGenCoord(GetOffsetFaceCoord(), pComp->GetOffsetFaceCoord()))
            return true;
        if (this->sLastRaceFaceNum != pComp->sLastRaceFaceNum)
            return true;
        return GetCombatStyle() != pComp->GetCombatStyle() ? true : false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005221C0 XB1.2.1 0x82273E00 PC1.2 0x005223F0 PC1.1 0x00516B70 PC1.0 0x00517100 XB1.0 ?.
void TESNPC::GetFaceCoord(FaceGenData& aOutCoord)
{
    BSFaceGenManager::InitFaceGenCoord(&aOutCoord);
    if (!GetFormRace())
    {
        BSFaceGenManager::CopyFaceGenCoord(BSFaceGenManager::GetFaceGenCoord(), &aOutCoord);
        return;
    }
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)GetFormRace()->MeanFaceCoord, GetOffsetFaceCoord(), &aOutCoord, 0, 0.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00522260 XB1.2.1 ? PC1.2 0x00522490 PC1.1 0x005177A0 PC1.0 0x00517EE0 XB1.0 ?.
void TESNPC::ClearHeadIfPossible()
{
    spHeadBiped = 0;
    spHeadSkinned = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00521A40 XB1.2.1 0x822753C0 PC1.2 0x00521C70 PC1.1 0x005170D0 PC1.0 0x00517660 XB1.0 ?.
NiAVObject* TESNPC::Clone3D(TESObjectREFR* apRef)
{
    NiAVObject* pClone = 0;
    if (apRef)
    {
        BipedAnim* pBipedAnim = apRef->GetBiped();
        NiNode* root = (NiNode*)TESBoundObject::Clone3D(apRef, false);
        void* skeleton = BSUtilities::GetObjectByName(root, "Bip01");
        if (pBipedAnim)
        {
            if (skeleton)
            {
                pBipedAnim->InitRoot(root);
                root->UpdateProperties();
                root->UpdateEffects();
                root->Update(0.0f, false);
            }
        }
        else if (skeleton)
        {
            apRef->SetBiped(new BipedAnim(apRef, root));
            root->UpdateProperties();
            root->UpdateEffects();
            root->Update(0.0f, false);
        }
        pClone = root;
    }
    return pClone;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00524660 XB1.2.1 0x822770F8 PC1.2 0x00524640 PC1.1 0x005187D0 PC1.0 0x00518F10 XB1.0 ?.
bool TESNPC::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount)
{
    Actor* pActionActor = dynamic_cast<Actor*>(apActionRef);
    Actor* pactor = dynamic_cast<Actor*>(apItemActivated);
    if (!pactor)
        return false;
    BaseProcess* pprocess = pactor->GetCurrentAIProcess();
    if (!pprocess)
        return false;
    if (pprocess->GetCommandingActor() && !pactor->IsDead(false))
        return false;
    if (pprocess->GetFadeState())
        return false;
    TESPackage* pactionpackage = pActionActor->GetCurrentAIProcess()->GetPackageThatIsRunning();
    TESPackage* potherpackage = pprocess->GetPackageThatIsRunning();
    char text[200];
    char message[288];
    const char* refusalMessage;
    if (pactor == pPlayer)
    {
        if (pPlayer->btransporting
            || (pPlayer->GetCurrentAIProcess()->GetPackageThatIsRunning()
                && pPlayer->GetCurrentAIProcess()->GetPackageThatIsRunning()->GetPackType() == 0x16))
        {
            if (pactor->IsActoraGuard() && pactor->IsAlarmed())
                pprocess->SetLastTimeProcessed((float)(appCalendar.GetHour() - 1.0));
            return false;
        }
    }
    if (!pactor->IsDead(false) || pactor->GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
    {
        if (pactor->IsUnConscious() || pactor->GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN)
        {
            refusalMessage = sNoTalkUnConscious.uValue.str;
            sprintf(message, "%s %s", pactor->GetFullName(), refusalMessage);
            Interface::ShowText(message, 0, 1, -1.0f);
            return false;
        }
        if (pactor->IsFleeing(0))
        {
            CombatController* pcombat = pactor->GetCombatController();
            if (!pcombat || !pcombat->IsActoraCombatTarget(pPlayer) || pPlayer->GetBlocked())
            {
                sprintf(message, "%s %s", pactor->GetFullName(), sNoTalkFleeing.uValue.str);
                Interface::ShowText(message, 0, 1, -1.0f);
                return false;
            }
        }
    }
    {
    if (pactor == pPlayer)
        pPlayer->StopVanityMode();
    if (pActionActor != pPlayer)
    {
        BaseProcess* actorProcess = pActionActor->GetCurrentAIProcess();
        if (actorProcess)
            actorProcess->SetTargetActivated(1);
    }
    if (!pactor->IsDead(false) && pactor->IsSleeping() && pActionActor == pPlayer && pActionActor->IsVampire()
        && bFeed != 1 && !pactor->IsVampire())
    {
        if (bFeed == 2)
        {
            pActionActor->InitiateVampireFeedPackage(pactor, (TESObjectREFR*)pprocess->GetCurrentFurniture(), pprocess->GetFurnitureMarker(), pprocess->GetCurrentFurnitureIndex());
            bFeed = 0;
            return true;
        }
        pInnocentref = pactor;
        Interface::CreateMessageMenu(sVampireFeedQuestion.uValue.str, TESNPC::GetVampireFeedOrTalk, 1, sVampireFeed.uValue.str,
                     pPlayer->IsSneaking() ? sPickpocket.uValue.str : sVampireTalk.uValue.str, (const char*)0);
        return true;
    }
    bFeed = 0;
    if ((!pactor->IsInCombat(true) || pactor->IsKnockedOut())
        && (pActionActor != pPlayer || !pactor->GetSitSleepState() || pactor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING
            || pactor->GetSitSleepState() == SIT_SLEEP_IS_SITTING))
    {
        if (pactor->IsReanimated())
            return false;
        if (!pactor->IsDead(false))
        {
            if (!pactor->IsRestrained() && !pactor->IsParalyzed())
            {
                if (pActionActor != pPlayer
                    && AiFormulas::WantsEngageCombat(pActionActor->GetDisposition(pactor), 0, pActionActor->GetActorValue(ActorValue::AGGRESSION),
                                    pActionActor->GetDistanceFromReference(pactor), 0, 0, 0, 0x64) > 0)
                {
                    if (pActionActor->GetCurrentAIProcess()->EnterCombat(pActionActor, pactor, 1, 0, 0, 1, 0, 0, 0, 1))
                        return true;
                }
                else if (!pactor->IsActoraGuard()
                         && AiFormulas::WantsEngageCombat(pactor->GetDisposition(pActionActor), 0, pactor->GetActorValue(ActorValue::AGGRESSION),
                                         pactor->GetDistanceFromReference(pActionActor), 0, 0, 0, 0x64) > 0
                         && !pActionActor->IsSneaking()
                         && pactor->GetCurrentAIProcess()->EnterCombat(pactor, pActionActor, 1, 0, 0, 1, 0, 0, 0, 1))
                    return true;
            }
            if (pActionActor == pPlayer
                || (pactor == pPlayer
                    && (pActionActor->GetCurrentPackage()->IsInterruptPackage() || pActionActor->GetCurrentPackage()->GetPackType() == 0
                        || pActionActor->GetCurrentPackage()->GetPackType() == 9)))
            {
                if (pActionActor == pPlayer && ((pactor->IsKnockedOut() && !pactor->GetEssential())
                                             || pPlayer->IsSneaking())
                    && !pactor->GetGhost() && !Interface::GetMenuMode())
                {
                    if (!pactor->IsKnockedOut() && pactor->GetCurrentAIProcess()->GetPickpocketed())
                    {
                        sprintf(message, "%s %s", pactor->GetFullName(), sNoPickpocketAgain.uValue.str);
                        Interface::ShowText(message, 0, 1, -1.0f);
                        return false;
                    }
                    Interface::CreateContainerMenu(apItemActivated, 0, 0, 1);
                    return true;
                }
                if (!pActionActor->IsNPC())
                {
                    if (pActionActor->GetCurrentAIProcess())
                        pActionActor->GetCurrentAIProcess()->EnterCombat(pActionActor, pactor, 0, 0, 0, 1, 0, 0, 0, 1);
                    return true;
                }
                if (!pactor->GetSitSleepState())
                {
                    NiPoint3 movedir = pActionActor->GetLocationOnReference() - pactor->GetLocationOnReference();
                    float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
                    PathHigh::RotateActor(pactor, ftargetangle, 1);
                }
                TESTopic* ptopic = 0;
                if (pActionActor == pPlayer)
                {
                    pActionActor->StopAttack();
                    pactor->StopAttack();
                    if (pactor->GetCurrentTarget() == pPlayer && potherpackage && potherpackage->GetPackType() == 0)
                    {
                        if (potherpackage->GetPackageSchedule() && !potherpackage->GetPackageSchedule()->GetDuration())
                            pprocess->AddToProcedureIndexRunning(pActionActor, 2);
                        else
                            pprocess->AddToProcedureIndexRunning(pactor, 1);
                    }
                    appMain->GetAudioManager()->KillAllVoices();
                    appMain->GetAudioManager()->UpdateAudio(0, 0);
                    pactor->SetDialoguewithPlayer(1);
                    static_cast<MagicCaster*>(pactor)->InterruptCast();
                    pactor->ForceIdleAnimation();
                    pActionActor->ForceIdleAnimation();
                    if (pPlayer->GetCrimeGold() > 0.0f && pactor->IsActoraGuard())
                        PlayerCharacter::bTurnIn = true;
                    if (pprocess->GetSitSleepState() != SIT_SLEEP_IS_SLEEPING)
                    {
                        Interface::CreateDialogMenu(pactor, 0);
                        apItemActivated->SetHasSpokenFlag(true);
                        return true;
                    }
                    pactor->InitiateDialogue(pPlayer, false, 0);
                    apItemActivated->SetHasSpokenFlag(true);
                    return true;
                }
                if (Interface::GetMenuModeType() == Interface::eDialogMenu)
                    return true;
                if (!pactor->GetCurrentAIProcess()->CanForceGreet(pactor))
                    return false;
                appMain->GetAudioManager()->KillAllVoices();
                appMain->GetAudioManager()->UpdateAudio(0, 0);
                pActionActor->StopAttack();
                pactor->StopAttack();
                DialoguePackage* ppack = dynamic_cast<DialoguePackage*>(pActionActor->GetCurrentPackage());
                if (ppack)
                    ptopic = ppack->ptopic;
                pActionActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pActionActor, (pactionpackage->GetPackageSchedule() && !pactionpackage->GetPackageSchedule()->GetDuration()) ? 2 : 1);
                pActionActor->SetDialoguewithPlayer(1);
                static_cast<MagicCaster*>(pactor)->InterruptCast();
                pactor->ForceIdleAnimation();
                pActionActor->ForceIdleAnimation();
                Interface::CreateDialogMenu(pActionActor, ptopic);
                pActionActor->SetHasSpokenFlag(true);
                return true;
            }
            TESBoundObject* item = apObjecttoGet;
            if (item && !dynamic_cast<TESNPC*>(item))
            {
                pactor->RemoveItem(item, 0, aicount, 1, 0, pActionActor, 0, 0, 1, 0);
                pActionActor->PickpocketAlarm(pactor, item, aicount);
                return true;
            }
            if (pActionActor->GetCurrentPackage()->GetPackType() == 2)
            {
                pActionActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pActionActor, 2);
                return true;
            }
            if (pActionActor->GetCurrentPackage() && pActionActor->GetCurrentPackage()->GetPackType() != 1)
                pActionActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pActionActor, 1);
            if (pactor == pPlayer)
                return true;
            if (pactor != pActionActor && pactor->GetCurrentPackage() && pactor->GetCurrentPackage()->GetPackType() != 1
                && pactor->GetCurrentPackage()->GetPackType() != 2)
                pprocess->AddToProcedureIndexRunning(pactor, 1);
            NiPoint3 movedir = pActionActor->GetLocationOnReference() - pactor->GetLocationOnReference();
            float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
            if (pactor != pActionActor && !pactor->GetSitSleepState())
                PathHigh::RotateActor(pactor, ftargetangle, 1);
            if (pActionActor->IsinDialogue() || !pActionActor->IsNPC() || !pactor->IsNPC())
            {
                pActionActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pActionActor, 1);
                return true;
            }
            pActionActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pActionActor, (pactionpackage->GetPackageSchedule() && !pactionpackage->GetPackageSchedule()->GetDuration()) ? 2 : 1);
            if (!pActionActor->InitiateDialogue(pactor, false, 0))
                return true;
            pActionActor->GetCurrentAIProcess()->AddToProcedureIndexRunning(pActionActor, 2);
            if (pActionActor != pactor)
            {
                if (pprocess->pCurrentPackage && !pprocess->pCurrentPackage->GetIsCreated())
                    pactor->GetExtra()->SetPackageExtra(pprocess->pCurrentPackage, pprocess->iCurrentProcedureIndex, pprocess->GetTarget(),
                                                pprocess->GetCurrentActionComplete(), pprocess->IsTargetActivated());
                pprocess->SetRunOncePackage(0);
                pactor->GetCurrentAIProcess()->ClearActionHeadTrackTarget();
                pactor->PutCreatedPackage(pActionActor->GetCurrentPackage(), 0, 1);
                pactor->SetActionComplete(0);
            }
            pprocess->AddToProcedureIndexRunning(pactor, 2);
            return true;
        }
        else
            {
                if (pActionActor == pPlayer)
                {
                    Interface::CreateContainerMenu(apItemActivated, 0, 1, 0);
                    return true;
                }
                TESBoundObject* item = apObjecttoGet;
                if (item)
                {
                    if (!dynamic_cast<TESNPC*>(item))
                        apItemActivated->RemoveItem(item, 0, aicount, 0, 0, pActionActor, 0, 0, 1, 0);
                    return true;
                }
                pActionActor->InitiateDeadReaction(pactor);
                return true;
            }
    }
    if (!pactor->GetCombatController() || pActionActor != pPlayer)
        return true;
    if (pactor->GetCombatController()->GetStrategy() == CombatController::CALMED)
    {
        sprintf(text, "%s %s", GetFullName(), sActivateNPCCalmed.uValue.str);
        Interface::ShowText(text, 0, 1, -1.0f);
        return false;
    }
    if (!pactor->GetCombatController()->IsActoraCombatTarget(pActionActor))
        return true;
    if (!appMain->GetControls()->GetUserAction(UACTN_BLOCK, TF_NORMAL))
        return true;
    bool baccepted = pactor->WouldAcceptYield(pActionActor);
    if (baccepted)
    {
        if (CombatController::GetShowVerboseMessages())
            Interface::PrintLine("%.20s accepts the player's request to yield!", pactor->GetFullName());
        pactor->OpponentYields(pActionActor);
        if (pactor->IsActoraGuard() && pActionActor->GetCrimeGold() > 0.0f)
            pactor->InitiateDialogue(pActionActor, false, 0);
    }
    else if (CombatController::GetShowVerboseMessages())
        Interface::PrintLine("%.20s rejects the player's request to yield!", pactor->GetFullName());
    sprintf(text, "%s %s", GetFullName(), baccepted ? sYieldAccepted.uValue.str : sYieldRejected.uValue.str);
    Interface::ShowText(text, 0, 1, -1.0f);
    return false;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00523440 XB1.2.1 ? PC1.2 0x00523670 PC1.1 0x00519490 PC1.0 0x00519BD0 XB1.0 ?.
UInt16 TESNPC::GetFaceGenSaveSize(Character* apCharacter)
{
    UInt16 isize = 0;
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
            isize += 4 * (UInt16)RaceFaceOffsetCoord[i][j].nrows * (UInt16)RaceFaceOffsetCoord[i][j].ncols;
    }
    return isize + 0x15;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00525400 XB1.2.1 0x82279640 PC1.2 0x005253E0 PC1.1 0x005194D0 PC1.0 0x00519C10 XB1.0 ?.
void TESNPC::InitLoadFaceGen(Character* apCharacter)
{
    bBipedAnimUpdateSkins = true;
    apCharacter->GetCurrentAIProcess()->Update3dModel(apCharacter);
    bBipedAnimUpdateSkins = false;
    if (apCharacter == pPlayer)
    {
        NiNode* p1stPerson = (NiNode*)pPlayer->Get3D(true);
        NiAVObject* pskeleton = p1stPerson ? p1stPerson->GetAt(0) : 0;
        NiMatrix3 rot = NiMatrix3::IDENTITY;
        if (pskeleton)
            pskeleton->SetRotate(pPlayer->MultipleMatrixByRace(rot, 0));
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005234A0 XB1.2.1 ? PC1.2 0x005236D0 PC1.1 0x00519570 PC1.0 0x00519CB0 XB1.0 ?.
float TESNPC::GetFactionCrimeGoldMod()
{
    float fmod = 1.0f;
    BSSimpleList<FACTION_RANK*>* pFacList = &listFactions;
    while (pFacList && pFacList->GetItem())
    {
        TESFaction* faction = pFacList->GetItem()->pFaction;
        if (faction->GetCrimeGoldMultiplier() > fmod)
            fmod = faction->GetCrimeGoldMultiplier();
        pFacList = pFacList->m_pkNext;
    }
    return fmod;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005239C0 XB1.2.1 0x8227ACD0 PC1.2 0x00523BF0 PC1.1 0x00519A90 PC1.0 - XB1.0 ?.
void TESNPC::PresetVampirismActorValue()
{
    if (GetFormID() == 7)
        return;
    float fvampirism = 0.0f;
    for (BSSimpleList<SpellItem*>* pspellList = &spellList; pspellList; pspellList = pspellList->m_pkNext)
    {
        if (pspellList->IsEmpty())
            break;
        SpellItem* pspell = pspellList->m_item;
        if (!pspell || pspell->GetSpellType() != MagicSystem::ABILITY)
            continue;
        for (EffectItemList* plist = pspell; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
        {
            if (plist->IsEmpty())
                break;
            EffectItem* peffect = plist->m_item;
            if (peffect && peffect->data.iEffectID == 'PMAV')
                fvampirism += peffect->GetMagnitude();
        }
    }
    if (GetFormRace())
        for (BSSimpleList<SpellItem*>* pspellList = GetFormRace()->GetSpellList(); pspellList; pspellList = pspellList->m_pkNext)
        {
            if (pspellList->IsEmpty())
                break;
            SpellItem* pspell = pspellList->m_item;
            if (!pspell || pspell->GetSpellType() != MagicSystem::ABILITY)
                continue;
            for (EffectItemList* plist = pspell; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
            {
                if (plist->IsEmpty())
                    break;
                EffectItem* peffect = plist->m_item;
                if (peffect && peffect->data.iEffectID == 'PMAV')
                    fvampirism += peffect->GetMagnitude();
            }
        }
    SetActorValue(ActorValue::VAMPIRISM, (SInt32)fvampirism);
}

// Randomizes the face of the NPC from its race: the age and the two gender controls, unless asked to keep
// them, and the hair length unless asked to keep it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005273A0 XB1.2.1 0x82272520 PC1.2 0x005270D0 PC1.1 0x0051C2F0 PC1.0 0x0051C710 XB1.0 ?.
void TESNPC::RandomizeFaceCoord(bool abLockAge, bool abLockComplexion, bool abLockHairlength)
{
    FaceGenData tempcoord;
    FaceGenData destcoord;
    BSFaceGenManager::InitFaceGenCoord(&destcoord);
    BSFaceGenManager::RandomizeFaceGenetic(TESNPC::fNPCGeneticVariation.uValue.f, (FaceGenData*)GetFormRace()->MeanFaceCoord, &tempcoord);
    float fvalOldGeo = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_GEO);
    float fvalOldTex = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_TEX);
    float fvalNewGeo;
    if (abLockAge)
        fvalNewGeo = fvalOldGeo;
    else
        fvalNewGeo = (Random() / 32767.0f) * 50.0f + 15.0f;
    float fvalNewTex = fvalOldTex - (fvalOldGeo - fvalNewGeo);
    fvalNewGeo = min(max(fvalNewGeo, 15.0f), 65.0f);
    fvalNewTex = min(max(fvalNewTex, 15.0f), 65.0f);
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_GEO, fvalNewGeo);
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_TEX, fvalNewTex);
    fvalOldGeo = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_GEO) - GetSexFaceOffset();
    fvalOldTex = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_TEX) - GetSexFaceOffset();
    if (abLockComplexion)
    {
        fvalNewGeo = fvalOldGeo;
        fvalNewTex = fvalOldTex;
    }
    else
    {
        fvalNewGeo = (Random() / 32767.0f) * 4.0f - 2.0f;
        fvalNewTex = fvalOldTex - (fvalOldGeo - fvalNewGeo);
    }
    fvalNewGeo = min(max(fvalNewGeo, -2.0f), 2.0f);
    fvalNewTex = min(max(fvalNewTex, -2.0f), 2.0f);
    fvalNewGeo = GetSexFaceOffset() + fvalNewGeo;
    fvalNewTex = GetSexFaceOffset() + fvalNewTex;
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_GEO, fvalNewGeo);
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_TEX, fvalNewTex);
    if (!abLockHairlength)
    {
        float fLength = Random() / 32767.0f;
        fHairLength = fLength;
    }
    BSFaceGenManager::OffsetFaceGenCoord((FaceGenData*)GetFormRace()->MeanFaceCoord, &tempcoord, &destcoord);
    if (BSFaceGenManager::CompareFaceGenCoord(&destcoord, GetOffsetFaceCoord()))
    {
        BSFaceGenManager::CopyFaceGenCoord(&destcoord, GetOffsetFaceCoord());
        spBodyModTexture = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00527860 XB1.2.1 0x82279C68 PC1.2 0x00527590 PC1.1 0x0051D5F0 PC1.0 0x0051DA10 XB1.0 ?.
void TESNPC::SetAge(SInt32 aiAge)
{
    FaceGenData maincoord;
    FaceGenData destcoord;
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)GetFormRace()->MeanFaceCoord, GetOffsetFaceCoord(), &maincoord, 0, 0.0f);
    float fvalOldGeo = BSFaceGenManager::GetFaceCoordAttribute(&maincoord, FANATT_AGE, FANTYPE_GEO);
    float fvalOldTex = BSFaceGenManager::GetFaceCoordAttribute(&maincoord, FANATT_AGE, FANTYPE_TEX);
    float fvalNewGeo = (float)aiAge;
    float fvalNewTex = fvalOldTex - (fvalOldGeo - fvalNewGeo);
    fvalNewGeo = min(max(fvalNewGeo, 15.0f), 65.0f);
    fvalNewTex = min(max(fvalNewTex, 15.0f), 65.0f);
    BSFaceGenManager::SetFaceCoordAttribute(&maincoord, FANATT_AGE, FANTYPE_GEO, fvalNewGeo);
    BSFaceGenManager::SetFaceCoordAttribute(&maincoord, FANATT_AGE, FANTYPE_TEX, fvalNewTex);
    BSFaceGenManager::InitFaceGenCoord(&destcoord);
    FaceGenData tempcoord;
    GetFaceCoord(tempcoord);
    BSFaceGenManager::OffsetFaceGenCoord(&tempcoord, &maincoord, &destcoord);
    BSFaceGenManager::MergeFaceGenCoord(&destcoord, GetOffsetFaceCoord(),
    GetOffsetFaceCoord(), 0, 0.0f);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSFaceGenModelMap::AccessCrit.Lock();
#endif
    NiNode* pfacenode = (NiNode*)(BSFaceGenNiNode*)spHeadBiped;
    if (pfacenode)
    {
        for (UInt32 n = 2; n; n--)
        {
            if (pfacenode)
            {
                UInt32 isizeArray = pfacenode->GetArrayCount();
                for (UInt32 ichild = 0; ichild < isizeArray; ichild++)
                {
                    NiAVObject* pobj = pfacenode->GetAt(ichild);
                    if (!pobj)
                        continue;
                    NiTriBasedGeom* ptri = pobj->IsTriBasedGeom();
                    if (!ptri)
                        continue;
                    BSFaceGenModelExtraData* pmodelExtraData = BSFaceGenManager::GetFaceGenModelExtraData(ptri);
                    if (!pmodelExtraData || !pmodelExtraData->GetModel())
                        continue;
                    pmodelExtraData->GetModel()->ApplyCoordinateToExistingMesh(&destcoord, ptri, 1.0f, 0);
                    if (!strcmp(ptri->GetName(), "FaceGenHair"))
                    {
                        float length = fHairLength;
                        BSFaceGenManager::ApplyHairMorph(ptri, length);
                    }
                }
                pfacenode = (NiNode*)(BSFaceGenNiNode*)spHeadSkinned;
            }
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSFaceGenModelMap::AccessCrit.Unlock();
#endif
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00526A30 XB1.2.1 ? PC1.2 0x005269E0 PC1.1 0x0051AE20 PC1.0 0x0051B230 XB1.0 ?.
template unsigned int NiTArray<NiPointer<NiTexture> >::Add(const NiPointer<NiTexture>& element);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00524510 XB1.2.1 0x82275E78 PC1.2 0x005244F0 PC1.1 0x005185C0 PC1.0 0x00518D00 XB1.0 ?.
void TESNPC::FixDisplayedHeadParts(TESObjectREFR* apRef, NiNode* apNode)
{
    if (!apNode)
    {
        apNode = (NiNode*)(NiAVObject*)apRef->m_spData3D;
        if (!apNode)
            return;
    }
    NiAVObject* pheadBiped = (NiAVObject*)BSUtilities::GetObjectByName(apNode, "BSFaceGenNiNodeBiped");
    NiAVObject* pheadSkinned = (NiAVObject*)BSUtilities::GetObjectByName(apNode, "BSFaceGenNiNodeSkinned");
    if (!pheadBiped || !pheadSkinned)
        return;
    NiAVObject* phairObj = (NiAVObject*)BSUtilities::GetObjectByName(apNode, "FaceGenHair");
    NiAVObject* pearsObj = (NiAVObject*)BSUtilities::GetObjectByName(apNode, TESRace::GetHeadPartNodeName(RHP_EAR_MALE));
    if (!pearsObj)
        pearsObj = (NiAVObject*)BSUtilities::GetObjectByName(apNode, TESRace::GetHeadPartNodeName(RHP_EAR_FEMALE));
    InventoryChanges* pinv = InventoryChanges::GetInventoryChanges(apRef, this ? static_cast<TESContainer*>(this) : 0);
    ItemChange* pitem = pinv->GetWornItem(BO_HAIR, false);
    if (pitem)
    {
        if (pearsObj)
            pearsObj->SetAppCulled(true);
        if (phairObj)
            phairObj->SetAppCulled(true);
        pitem->~ItemChange();
        operator delete(pitem);
    }
    else
    {
        if (pearsObj)
            pearsObj->SetAppCulled(false);
        if (phairObj)
            phairObj->SetAppCulled(false);
    }
    pitem = pinv->GetWornItem(BO_HEAD, false);
    if (pitem)
    {
        pheadBiped->SetAppCulled(true);
        pheadSkinned->SetAppCulled(true);
        pitem->~ItemChange();
        operator delete(pitem);
    }
    else
    {
        pheadBiped->SetAppCulled(false);
        pheadSkinned->SetAppCulled(false);
    }
}

class NiAVObjectPalette;
// Applies the face data to the face node.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00526DB0 XB1.2.1 0x82275A68 PC1.2 0x00526D60 PC1.1 0x0051B5D0 PC1.0 0x0051B9E0 XB1.0 ?.
void TESNPC::ReplaceRefModel(TESObjectREFR* apRef)
{
    BipedAnim* pbiped = apRef->GetBiped();
    NiAVObject* pobj = (NiAVObject*)apRef->m_spData3D;
    NiNode* pNode = (NiNode*)pobj;
    SInt32 ibipedCount = 1;
    if (apRef == pPlayer)
        ibipedCount = 2;
    do
    {
        if (apRef == pPlayer && ibipedCount == 1)
        {
            bool bThirdPerson = pPlayer->Is3rdPerson();
            pbiped = (BipedAnim*)pPlayer->GetBiped(bThirdPerson);
            pNode = (NiNode*)pPlayer->Get3D(true);
        }
        InitParts(apRef, pbiped);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 queue the player's third-person head on the FaceGen thread and reload culled NPC heads in line (1.2 dropped the head queue)
        if (BSFaceGenManager::GetInstance() && BSFaceGenManager::GetUseFaceGenHeads() && BSFaceGenManager::GetUseMultiThreading()
            && pbiped->GetRoot() && apRef == pPlayer && !pPlayer->Is1stPersonBiped(pbiped)
            && !apRef->GetFaceNodeSkinned(0) && !apRef->GetFaceNodeBiped(0))
            BSFaceGenManager::AddHeadToQueue(apRef, pbiped, 10, 0);
        else if (BSFaceGenManager::GetUseMultiThreading() && apRef->m_spData3D && apRef->m_spData3D->GetAppCulled()
            && !BSFaceGenManager::AlreadyQueued(apRef, false) && apRef != pPlayer)
        {
            LinearFaceGenHeadLoad(apRef, pbiped);
            apRef->m_spData3D->SetAppCulled(false);
        }
#endif
        pbiped->LoadBipedParts();
        if (pNode)
        {
            pNode->UpdateProperties();
            pNode->UpdateEffects();
            pNode->UpdateWorldBound();
            pNode->Update(0.0f, false);
        }
        ibipedCount--;
    } while (ibipedCount);
}

// Gives a reference its own copy of the cached head and face nodes (sharing them when nothing else holds the face):
// the clones get their own geometry data, animation data, bones and skin partitions, then both are attached to the
// head bone like AttachHead does.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00525A70 XB1.2.1 0x82276248 PC1.2 0x00525A20 PC1.1 0x0051A1B0 PC1.0 0x0051A5C0 XB1.0 ?.
void TESNPC::LinearFaceGenHeadLoad(TESObjectREFR* apRef, BipedAnim* apBipedAnim)
{
    if (!BSFaceGenManager::GetInstance())
        return;
    if (!apBipedAnim->GetRoot())
        return;
    if (!BSFaceGenManager::GetUseFaceGenHeads())
        return;
    if (apRef == pPlayer && pPlayer->Is1stPersonBiped(apBipedAnim))
        return;
    NiNode* pnodeBase = 0;
    if (apRef->m_spData3D)
        pnodeBase = apRef->m_spData3D->IsNode();
    NiNode* pHeadNode = (NiNode*)apBipedAnim->GetParentBone(BIPED_BONE_HEAD);
    NiMatrix3 matrot;
    NiAVObjectPalette* ptmpPal = 0;
    if (apRef->GetAnimation() && apRef->GetAnimation()->GetControllerManager())
        ptmpPal = apRef->GetAnimation()->GetControllerManager()->GetObjectPalette();
    if (!pHeadNode || !pnodeBase)
    {
        Warning("Cannot create a head for an NPC (%d) that does not have a biped-head node.", GetFormID());
        return;
    }
    if (!apRef->GetFaceNodeBiped(pHeadNode) && !apRef->GetFaceNodeSkinned(pHeadNode))
    {
        BSFaceGenNiNode* pfaceBiped = 0;
        BSFaceGenNiNode* pfaceSkinned = 0;
        BSFaceGenAnimationData* panimdata = 0;
        NiPointer<NiGeometryData> spdata;
        NiPointer<NiSkinPartition> spskinpart;
        if (spHeadBiped)
        {
            if (spHeadSkinned && spHeadSkinned->GetRefCount() <= 1)
                pfaceBiped = spHeadBiped;
            else
            {
                BSCloningProcess cloneData(1.0f);
                pfaceBiped = (BSFaceGenNiNode*)spHeadBiped->Clone(cloneData);
            }
            UInt32 ichildcount = pfaceBiped->GetArrayCount();
            for (UInt32 ichild = 0; ichild < ichildcount; ichild++)
            {
                NiAVObject* pobjTemp = pfaceBiped->GetAt(ichild);
                if (!pobjTemp)
                    continue;
                NiTriBasedGeom*pgeom = pobjTemp->IsTriBasedGeom();
                if (!pgeom || spHeadBiped == pfaceBiped)
                    continue;
                spdata = NiSmartPointerCast(NiGeometryData, pgeom->GetModelData()->CreateDeepCopy());
                if (spdata)
                    pgeom->SetModelData(spdata);
            }
            if (spHeadBiped != pfaceBiped)
            {
                panimdata = ((BSFaceGenAnimationData*)pfaceBiped->GetAnimationData())->CreateCopyBS();
                if (panimdata)
                    pfaceBiped->SetAnimationData(panimdata);
            }
        }
        if (spHeadSkinned)
        {
            if (spHeadSkinned->GetRefCount() <= 1)
                pfaceSkinned = spHeadSkinned;
            else
            {
                BSCloningProcess cloneData(1.0f);
                pfaceSkinned = (BSFaceGenNiNode*)spHeadSkinned->Clone(cloneData);
            }
            UInt32 ichildcount = pfaceSkinned->GetArrayCount();
            for (UInt32 ichild = 0; ichild < ichildcount; ichild++)
            {
                NiAVObject* pobjTemp2 = pfaceSkinned->GetAt(ichild);
                if (!pobjTemp2)
                    continue;
                NiTriBasedGeom* pgeom = pobjTemp2->IsTriBasedGeom();
                if (!pgeom)
                    continue;
                if (spHeadSkinned != pfaceSkinned)
                {
                    spdata = NiSmartPointerCast(NiGeometryData, pgeom->GetModelData()->CreateDeepCopy());
                    if (spdata)
                        pgeom->SetModelData(spdata);
                }
                if (!pgeom->GetSkinInstance() || !pgeom->GetSkinInstance()->GetSkinPartition())
                    continue;
                BSFaceGenModelExtraData* pextraModel = BSFaceGenManager::GetFaceGenModelExtraData(pgeom);
                if (!pextraModel || !pextraModel->GetModel() || !pextraModel->GetModel()->GetSkinInstance())
                    Warning("Could not correctly handle skinning for duplicate NPC \"%s\" (%08X).", GetFormEditorID(), GetFormID());
                else
                {
                    NiSkinInstance* pskinModel = pextraModel->GetModel()->GetSkinInstance();
                    NiSkinInstance* pskinNew = pgeom->GetSkinInstance();
                    NiAVObject* const* pbones = pskinModel->GetBones();
                    UInt32 ibonecount = pskinModel->GetSkinData()->GetBoneCount();
                    for (UInt32 j = 0; j < ibonecount; j++)
                        pskinNew->SetBone(j, pbones[j]);
                }
                spskinpart = NiSmartPointerCast(NiSkinPartition,
                    pgeom->GetSkinInstance()->GetSkinPartition()->CreateDeepCopy());
                if (spskinpart)
                    pgeom->GetSkinInstance()->SetSkinPartition(spskinpart);
            }
            if (spHeadSkinned != pfaceSkinned)
            {
                if (!panimdata)
                {
                    panimdata = ((BSFaceGenAnimationData*)pfaceSkinned->GetAnimationData())->CreateCopyBS();
                    if (panimdata)
                        pfaceSkinned->SetAnimationData(panimdata);
                }
                else
                    pfaceSkinned->SetAnimationData(panimdata);
            }
        }
        if (!(BSFaceGenNiNode*)spHeadBiped && !(BSFaceGenNiNode*)spHeadSkinned && GetFormRace())
        {
            GetFormRace()->CreateHead(pfaceBiped, pfaceSkinned, this, false, false);
            sLastRaceFaceNum = GetFormRace()->GetFaceCoordNum();
            spHeadBiped = pfaceBiped;
            spHeadSkinned = pfaceSkinned;
        }
        if (!pfaceBiped && !pfaceSkinned)
        {
            Warning("Cannot create a head for an NPC (%d) (no race or bad race data).", GetFormID());
        }
        if (pfaceBiped)
        {
            if (pfaceBiped->GetAnimationData())
            {
                if (apRef->GetHealth() <= 0.0f)
                {
                    ((BSFaceGenAnimationData*)pfaceBiped->GetAnimationData())->SetDead(true, 1);
                    ((BSFaceGenAnimationData*)pfaceBiped->GetAnimationData())->SetMustUpdate(true);
                }
            }
            pfaceBiped->SetAnimationUpdate(1);
            pfaceBiped->SetApplyRotToParent(1);
            pfaceBiped->SetTranslate(NiPoint3::ZERO);
            pfaceBiped->SetRotate(NiMatrix3::IDENTITY);
            (pHeadNode)->AttachChild(pfaceBiped, true);
            pfaceBiped->pActor = (Actor*)apRef;
            RecurseAndAddObjectsToPalette(pfaceBiped, ptmpPal);
        }
        if (pfaceSkinned)
        {
            matrot = NiMatrix3::IDENTITY;
            pfaceSkinned->SetAnimationUpdate(!pfaceBiped);
            pfaceSkinned->SetApplyRotToParent(!pfaceBiped);
            pfaceSkinned->SetTranslate(NiPoint3::ZERO);
#ifdef VIBLIVION
            NiMatrix3 kBaseRot = apRef->MultipleMatrixByRace(matrot, true);   // non-const reference parameter
            pfaceSkinned->SetBaseRotation(kBaseRot);
#else
            pfaceSkinned->SetBaseRotation(apRef->MultipleMatrixByRace(matrot, true));
#endif
            pnodeBase->AttachChild(pfaceSkinned, true);
            pfaceSkinned->pActor = (Actor*)apRef;
            RecurseAndAddObjectsToPalette(pfaceSkinned, ptmpPal);
            pfaceSkinned->FixSkinInstances(pnodeBase, true);
        }
        BSFaceGenAnimationData* pAnim = 0;
        if (pfaceBiped)
            pAnim = (BSFaceGenAnimationData*)pfaceBiped->GetAnimationData();
        if (!pAnim && pfaceSkinned)
            pAnim = (BSFaceGenAnimationData*)pfaceSkinned->GetAnimationData();
        if (pAnim)
            pAnim->ResetCurrentMorphs(0.0f, 1, 1, 1, 1, 0);
    }
    pnodeBase->Update(0.0f, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00523220 XB1.2.1 ? PC1.2 0x00523450 PC1.1 0x00518720 PC1.0 0x00518E60 XB1.0 ?.
void TESNPC::InitHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned)
{
    spHeadBiped = 0;
    spHeadSkinned = 0;
    if (!(BSFaceGenNiNode*)spHeadBiped && !(BSFaceGenNiNode*)spHeadSkinned && GetFormRace())
    {
        GetFormRace()->CreateHead(apOutNodeBiped, apOutNodeSkinned, this, true, false);
        sLastRaceFaceNum = GetFormRace()->GetFaceCoordNum();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00528A10 XB1.2.1 0x82276B50 PC1.2 0x00528740 PC1.1 0x0051CC00 PC1.0 0x0051D020 XB1.0 ?.
void TESNPC::AttachHead(TESObjectREFR* apRef, BipedAnim* apBipedAnim, BSFaceGenNiNode* apOutNodeBiped, BSFaceGenNiNode* apOutNodeSkinned)
{
    NiNode* pnodeBase = 0;
    if (apRef->m_spData3D != 0)
        pnodeBase = apRef->m_spData3D->IsNode();
    NiNode* pHeadNode = (NiNode*)apBipedAnim->GetParentBone(BIPED_BONE_HEAD);
    NiAVObjectPalette* ptmpPal = 0;
    if (apRef->GetAnimation() && apRef->GetAnimation()->GetControllerManager())
        ptmpPal = apRef->GetAnimation()->GetControllerManager()->GetObjectPalette();
    if (!pHeadNode || !pnodeBase)
    {
        Warning("Cannot create a head for an NPC (%d) that does not have a biped-head node.", GetFormID());
    }
    else
    {
        if (apOutNodeBiped)
        {
            if (apOutNodeBiped->GetAnimationData())
            {
                if (apRef->GetHealth() <= 0.0f)
                {
                    ((BSFaceGenAnimationData*)apOutNodeBiped->GetAnimationData())->SetDead(true, 1);
                    ((BSFaceGenAnimationData*)apOutNodeBiped->GetAnimationData())->SetMustUpdate(true);
                }
            }
            apOutNodeBiped->SetAnimationUpdate(1);
            apOutNodeBiped->SetApplyRotToParent(1);
            apOutNodeBiped->SetTranslate(NiPoint3::ZERO);
            apOutNodeBiped->SetRotate(NiMatrix3::IDENTITY);
            pHeadNode->AttachChild(apOutNodeBiped, true);
            RecurseAndAddObjectsToPalette(apOutNodeBiped, ptmpPal);
        }
        if (apOutNodeSkinned)
        {
            NiAVObject* pobjTemp;
            if (apOutNodeSkinned->GetArrayCount() > 0 && (pobjTemp = apOutNodeSkinned->m_kChildren.GetAt(0)) != 0 && pobjTemp->GetProperty(NiProperty::TEXTURING))
            {
                FaceGenNpcData kData;
                GetFormRace()->GetFaceGenData(this, kData);
                BSFaceGenManager::PrepareHeadForShaders(apOutNodeSkinned, kData);
            }
            NiMatrix3 matrot = NiMatrix3::IDENTITY;
            apOutNodeSkinned->SetAnimationUpdate(!apOutNodeBiped);
            apOutNodeSkinned->SetApplyRotToParent(!apOutNodeBiped);
            apOutNodeSkinned->SetTranslate(NiPoint3::ZERO);
#ifdef VIBLIVION
            NiMatrix3 kBaseRot = apRef->MultipleMatrixByRace(matrot, true);   // non-const reference parameter
            apOutNodeSkinned->SetBaseRotation(kBaseRot);
#else
            apOutNodeSkinned->SetBaseRotation(apRef->MultipleMatrixByRace(matrot, true));
#endif
            pnodeBase->AttachChild(apOutNodeSkinned, true);
            RecurseAndAddObjectsToPalette(apOutNodeSkinned, ptmpPal);
            apOutNodeSkinned->FixSkinInstances(pnodeBase, true);
        }
        BSFaceGenAnimationData* panimdata = 0;
        if (apOutNodeBiped)
            panimdata = (BSFaceGenAnimationData*)apOutNodeBiped->GetAnimationData();
        if (!panimdata && apOutNodeSkinned)
            panimdata = (BSFaceGenAnimationData*)apOutNodeSkinned->GetAnimationData();
        if (panimdata)
            panimdata->ResetCurrentMorphs(0.0f, 1, 1, 1, 1, 0);
        spHeadBiped = apOutNodeBiped;
        spHeadSkinned = apOutNodeSkinned;
        pnodeBase->UpdateEffects();
        pnodeBase->UpdateProperties();
        pnodeBase->Update(0.0f, false);
    }
    FixDisplayedHeadParts(apRef, 0);
}

// One saved face: the race face data and the NPC face data.
// Type location src: inferred.
// CLASS FaceGenUndo. Name src: OR PDB
struct FaceGenUndo
{
    FR2MatrixVTC<float> Race[2][2];  // 00. Name src: OR PDB
    FR2MatrixVTC<float> NPC_Offset[2][2];   // 60. Name src: OR PDB
    // FUNCTION PC1.2.1 0x00526E70 XB1.2.1 0x8227A508 PC1.2 0x00526E20 PC1.1 0x0051BBD0 PC1.0 0x0051BFF0 XB1.0 ?.
    ~FaceGenUndo() {}
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00526F00 XB1.2.1 0x8227A5C0 PC1.2 0x00526EB0 PC1.1 0x0051BC50 PC1.0 0x0051C070 XB1.0 ?.
void TESNPC::RecallUndo()
{
    UInt16 usCount = FaceGenUndoStates.GetSize();
    if (usCount > 0)
    {
        FaceGenUndo* old1 = this->FaceGenUndoStates.GetAt(this->FaceGenUndoStates.GetSize() - 1);
        BSFaceGenManager::CopyFaceGenCoord(&old1->Race, (FaceGenData*)GetFormRace()->MeanFaceCoord);
        BSFaceGenManager::CopyFaceGenCoord(&old1->NPC_Offset, GetOffsetFaceCoord());
        FaceGenUndoStates.RemoveAt(FaceGenUndoStates.GetSize() - 1);
        delete old1;
        FaceGenUndoStates.UpdateSize();
    }
}

// FUNCTION PC1.2.1 0x00521CF0 XB1.2.1 ? PC1.2 0x00521F20 PC1.1 0x005174C0 PC1.0 0x00517AB0 XB1.0 ?.

// Names of the biped slots.

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00524280 XB1.2.1 0x82275B60 PC1.2 0x00524260 PC1.1 0x00518340 PC1.0 0x00518A80 XB1.0 ?.
void TESNPC::InitWorn(TESObjectREFR* apRef, BipedAnim* apBipedAnim)
{
    InventoryChanges* pinv = InventoryChanges::GetInventoryChanges(apRef, this ? static_cast<TESContainer*>(this) : 0);
    ItemChange* ptorch = 0;
    ItemChange* pshield = 0;
    Actor* apactor = dynamic_cast<Actor*>(apRef);
    if (!apRef || !apBipedAnim)
        return;
    for (int i = 0; i < 16; i++)
    {
        ItemChange* pitem = pinv->GetWornItem((BIPED_OBJECT)i, false);
        if (!pitem)
            continue;
        TESBoundObject* pobj = (TESBoundObject*)pitem->GetContainerObject();
        if (!pobj)
        {
            delete pitem;
            continue;
        }
        switch (i)
        {
        case 9:
            apBipedAnim->SetBipedWeapon((TESObjectWEAP*)pobj);
            break;
        case 14:
            if (apactor && apactor->pCurrentProcess->GetProcessLevel() < PROCESS_TYPE_MIDDLE_LOW)
                ptorch = apactor->GetCurrentAIProcess()->GetCurrentTorch(false);
            if (ptorch && !ptorch->GetWorn(false))
                break;
            apBipedAnim->SetBipedTorch((TESObjectLIGH*)pobj);
            break;
        case 12:
            apBipedAnim->SetBipedAmmo((TESAmmo*)pobj);
            break;
        case 0:
        case 1:
        {
            TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pobj);
            if (pbipedModel)
                pbipedModel->AddToBiped(apBipedAnim, (SEX)(TESActorBaseData::actorData.iActorBaseFlags & 1), BO_NONE);
            break;
        }
        case 13:
            if (apactor && apactor->pCurrentProcess && apactor->pCurrentProcess->GetProcessLevel() < PROCESS_TYPE_MIDDLE_LOW)
                pshield = apactor->GetCurrentAIProcess()->GetCurrentShield(false);
            if (pshield && !pshield->GetWorn(false))
                break;
            // fall through
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 15:
        {
            TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(pobj);
            bool bleft = pitem->GetWorn(true);
            if (pbipedModel)
                pbipedModel->AddToBiped(apBipedAnim, (SEX)(TESActorBaseData::actorData.iActorBaseFlags & 1), (BIPED_OBJECT)((bleft ? 1 : 0) + 6));
            else
                Warning("Bad part '%s' in TESNPC::InitWorn.", TESFullName::GetFullName(pobj));
            break;
        }
        default:
        {
            Warning("Need to add support for BipedObject '%s' object name '%s' in TESNPC::InitWorn.",
                bipedObjectName[i], TESFullName::GetFullName(pobj));
            break;
        }
        }
        delete pitem;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00529530 XB1.2.1 0x8227A278 PC1.2 0x00529260 PC1.1 0x0051D9A0 PC1.0 0x0051DDC0 XB1.0 ?.
void TESNPC::SetVampirismEffect(float afAmount)
{
    if (!pVampireRace)
        return;
    FaceGenData* pVampire = (FaceGenData*)pVampireRace->MeanFaceCoord;
    BSFaceGenManager::InitFaceGenCoord((FaceGenData*)VampireFaceOffsetCoord);
    float fMin = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float fScale = (afAmount - fMin) / (100.0f - fMin);
    for (SInt32 i = 0; i < 31; i++)
    {
        float fvalue = BSFaceGenManager::GetFaceCoordValue(pVampire, FANTYPE_TEX, FANSYMM_SYMM, i);
        float fNew = (float)((fvalue - fMin) * fScale + fMin);
        BSFaceGenManager::SetFaceCoordValue((FaceGenData*)VampireFaceOffsetCoord, FANTYPE_TEX, FANSYMM_SYMM, i, fNew);
    }
    FaceGenData tempcoord;
    GetFaceCoord(tempcoord);
    float fAge = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_GEO);
    SetAge((SInt32)((afAmount / 100.0f) * TESNPC::iVampirismAgeOffset.uValue.i + fAge));
#else
    double fScale = (afAmount - fMin) / (100.0f - fMin);
    for (SInt32 i = 0; i < 31; i++)
    {
        float fvalue = BSFaceGenManager::GetFaceCoordValue(pVampire, FANTYPE_TEX, FANSYMM_SYMM, i);
        BSFaceGenManager::SetFaceCoordValue((FaceGenData*)VampireFaceOffsetCoord, FANTYPE_TEX, FANSYMM_SYMM, i, (float)((fvalue - fMin) * fScale + fMin));
    }
    FaceGenData tempcoord;
    GetFaceCoord(tempcoord);
    float fAge = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_GEO);
    SetAge((SInt32)(afAmount / 100.0f * TESNPC::iVampirismAgeOffset.uValue.i + fAge));
#endif
    FaceGenNpcData npcData;
    GetFormRace()->GetFaceGenData(this, npcData);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)(BSFaceGenNiNode*)spHeadBiped, npcData);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)(BSFaceGenNiNode*)spHeadSkinned, npcData);
    TESEyes* pEyes;
    if (afAmount > 0.0)
    {
        BSSimpleList<TESEyes*>* peyes_list = &pVampireRace->EyeList;
        if (peyes_list)
        {
            pEyes = (TESEyes*)peyes_list->m_item;
            SwapEyes(pEyes);
        }
    }
    else
    {
        pEyes = pEyeColor;
        SwapEyes(pEyes);
    }
    if (spHeadBiped)
    {
        BSFaceGenAnimationData* panimdata = ((BSFaceGenNiNode*)spHeadBiped)->GetAnimationData();
        if (panimdata)
            panimdata->fVampirismEffectAmount = afAmount;
    }
}

SInt32 Calc_ActorBaseFatigue(SInt32 aiStrength, SInt32 aiWillpower, SInt32 aiAgility, SInt32 aiEndurance);
extern SettingT<GameSettingCollection> iClassCharactergenClass;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005222D0 XB1.2.1 0x82273E90 PC1.2 0x00522500 PC1.1 0x00516C00 PC1.0 0x00517190 XB1.0 ?.
void TESNPC::InitValues(bool abPC)
{
    SInt32 icalcLevel = GetLevel() - 1;
    if (!GetFormRace() || !pCl)
        return;
    bool isPC = false;
    if (GetFormID() == 7)
        isPC = true;
    bool bUseclass = true;
    if (isPC && iClassCharactergenClass.uValue.u == pCl->GetFormID())
        bUseclass = false;
    for (SInt32 iattribute = 0; iattribute < 8; iattribute++)
    {
        ActorValue::Index eattribute = ActorValue::ToActorValue(ActorValue::ATTRIBUTE, iattribute);
        if (eattribute == ActorValue::PERSONALITY && !isPC)
            continue;
        float fvalue;
        if (TESActorBaseData::actorData.iActorBaseFlags & 1)
            fvalue = GetFormRace()->GetFemaleAttribute(eattribute);
        else
            fvalue = GetFormRace()->GetMaleAttribute(eattribute);
        if (bUseclass)
        {
            if (eattribute == pCl->GetPrimaryAttribute())
                fvalue += fAttributeClassPrimaryBonus.uValue.f;
            else if (eattribute == pCl->GetSecondaryAttribute())
                fvalue += fAttributeClassSecondaryBonus.uValue.f;
            for (char iskill = 0; iskill < 0x15; iskill++)
            {
                if (pDataHandler->GetSkill(iskill)->GetAttribute() != eattribute)
                    continue;
                ActorValue::Index eskill = ActorValue::ToActorValue(ActorValue::SKILL, iskill);
                SInt32 igov = -1;
                for (SInt32 iclassskill = 0; iclassskill < 7; iclassskill++)
                {
                    UInt32 eclassskill = pCl->GetMajorSkill(iclassskill);
                    if (eclassskill == eskill && pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)eclassskill))->GetAttribute() == eattribute)
                        igov = 1;
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float dLevel;
#else
                double dLevel;
#endif
                switch (igov)
                {
                case 1:
                    dLevel = icalcLevel;
                    break;
                default:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    dLevel = icalcLevel * 0.2f;
#else
                    dLevel = icalcLevel * 0.20000000298023224;
#endif
                    break;
                }
                fvalue += dLevel;
            }
        }
        if (fvalue > 100.0f)
            fvalue = 100.0f;
        SetAttributeValue((ActorValue::Index)eattribute, FastFloatToInt(fvalue));
    }
    float fLevel = (float)icalcLevel;
    for (SInt32 iattribute = 0; iattribute < 0x15; iattribute++)
    {
        UInt32 eskill = ActorValue::ToActorValue(ActorValue::SKILL, iattribute);
        SInt32 igov = -1;
        if (bUseclass)
        {
            for (SInt32 iclassskill = 0; iclassskill < 7; iclassskill++)
            {
                if (pCl->GetMajorSkill(iclassskill) == eskill)
                    igov = 1;
            }
        }
        float fvalue;
        switch (igov)
        {
        case 1:
            fvalue = fLevel + 25.0f;
            break;
        default:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fvalue = fLevel * 0.1f + 5.0f;
#else
            fvalue = fLevel * 0.10000000149011612 + 5.0;
#endif
            break;
        }
        if (bUseclass)
        {
            TESClass* pClass = pCl;
            if (pClass->GetSpecialization() == pDataHandler->GetSkill(iattribute)->GetSpecialization())
                fvalue = (float)(fvalue + 5.0f) + fLevel * 0.5f;
        }
        for (UInt32 iclassskill = 0; 7 > iclassskill; iclassskill++)
        {
            SKILL_BONUS* pBonus = GetFormRace()->GetSkillBonus(iclassskill);
            if (pBonus->eSkill == (SInt32)eskill)
                fvalue += pBonus->cBonus;
        }
        if (fvalue > 100.0f)
            fvalue = 100.0f;
        data.cSkill[iattribute] = (UInt8)FastFloatToInt(fvalue);
    }
    TESForm::AddChange(CHANGE_NPC_SKILLS);
    bool bendclass = false;
    if (pCl->GetPrimaryAttribute() == ActorValue::ENDURANCE || pCl->GetSecondaryAttribute() == ActorValue::ENDURANCE)
        bendclass = true;
    SInt32 ihealth;
    if (isPC)
        ihealth = GamePlayFormulas::CalcPCBaseHealth(GetStrength(), GetEndurance());
    else
    {
        TESClass* pClass = pCl;
        ihealth = GamePlayFormulas::CalcNPCBaseHealth(GetStrength(), GetEndurance(), icalcLevel, bendclass, pClass->GetSpecialization());
    }
    if (!abPC)
    {
        SetHealth(ihealth);
        TESActorBaseData::SetSpellPoints(GamePlayFormulas::CalculateMagicka(GetIntelligence(), 0));
        TESActorBaseData::SetFatigue(Calc_ActorBaseFatigue(GetStrength(), GetEndurance(), GetAgility(), GetWillpower()));
    }
    if (pCl)
    {
        TESAIForm::SetServiceFlags(pCl->data.iServiceFlags);
        TESAIForm::SetTrainingSkill(pCl->GetTrainingSkill());
        TESAIForm::SetTrainingSkillLevel(pCl->GetTrainingSkillLevel());
    }
    else
        TESAIForm::SetServiceFlags(0);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Called from TESObjectREFR::Load3D to flag NPC 3D whose head is not built yet.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004CF600 PC1.0 0x004CF7E0 XB1.0 ?.
bool TESNPC::HasHeadModels()
{
    return spHeadBiped && spHeadSkinned;
}
#endif

bool FixNormals(NiGeometry* apSource, NiGeometry* apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00528550 XB1.2.1 0x822754C0 PC1.2 0x00528280 PC1.1 0x0051C780 PC1.0 0x0051CBA0 XB1.0 ?.
void TESNPC::FixNPCNormals(TESObjectREFR* apRef)
{
    if (!apRef || !BSFaceGenManager::GetFixNormals())
        return;
    NiNode* p3D = (NiNode*)apRef->Get3D();
    BSFaceGenNiNode* phead = (BSFaceGenNiNode*)(spHeadSkinned = (BSFaceGenNiNode*)apRef->GetFaceNode(0));
    NiAVObject* pHeadObject = (NiAVObject*)BSUtilities::GetObjectByName(p3D, TESRace::GetHeadPartNodeName(RHP_HEAD));
    if (!pHeadObject)
        return;
    NiGeometry* pface = (NiGeometry*)pHeadObject->IsTriBasedGeom();
    if (!pface || !phead)
        return;
    if (!phead->GetFixedNormals())
    {
        NiAVObject* pobj = (NiAVObject*)BSUtilities::GetObjectByName(p3D, "UpperBody");
        NiNode* pupperbody = pobj ? pobj->IsNode() : 0;
        if (pupperbody)
        {
            NiAVObject* ptemp = pupperbody->GetAt(0);
            if (ptemp)
            {
                NiNode* pnode = ptemp->IsNode();
                if (pnode)
                {
                    UInt32 ichildren = pnode->m_kChildren.GetEffectiveSize();
                    for (UInt32 i = 0; i < ichildren; i++)
                    {
                        NiAVObject* pChild = pnode->GetAt(i);
                        if (!pChild)
                            continue;
                        NiTriBasedGeom* pshape = pChild->IsTriBasedGeom();
                        if (!pshape)
                            continue;
                        NiMaterialProperty* pMaterial = NiDynamicCast(NiMaterialProperty, pshape->GetProperty(NiProperty::MATERIAL));
                        if (!pMaterial || !pMaterial->GetName())
                            continue;
                        if (_strnicmp(pMaterial->GetName(), "Skin", 4))
                            continue;
                        if (FixNormals((NiGeometry*)pshape, pface, 0.5f, 1, false))
                        {
                            phead->SetFixedNormals(1);
                            break;
                        }
                    }
                }
            }
            else
            {
                UInt32 ichildren = pupperbody->m_kChildren.GetEffectiveSize();
                for (UInt32 i = 0; i < ichildren; i++)
                {
                    NiAVObject* pChild = pupperbody->GetAt(i);
                    if (!pChild)
                        continue;
                    NiTriBasedGeom* pshape = pChild->IsTriBasedGeom();
                    if (!pshape)
                        continue;
                    NiMaterialProperty* pMaterial = NiDynamicCast(NiMaterialProperty, pshape->GetProperty(NiProperty::MATERIAL));
                    if (!pMaterial || !pMaterial->GetName())
                        continue;
                    if (_strnicmp(pMaterial->GetName(), "Skin", 4))
                        continue;
                    if (FixNormals((NiGeometry*)pshape, pface, 0.5f, 1, false))
                    {
                        phead->SetFixedNormals(1);
                        break;
                    }
                }
            }
        }
    }
    if (!GetFormRace())
        return;
    // The face data is gathered from the NPC here rather than through TESRace::GetFaceGenData.
    FaceGenNpcData npcdata;
    npcdata.pHair = pHair;
    npcdata.fHairLength = fHairLength;
    npcdata.pEyes = pEyeColor;
    npcdata.eSex = GetSex();
    npcdata.iHairColor = iHairColor;
    GetFaceCoord(npcdata.FaceCoord);
    if (!npcdata.pEyes)
    {
        if (&GetFormRace()->EyeList && !GetFormRace()->EyeList.IsEmpty())
            npcdata.pEyes = GetFormRace()->EyeList.m_item;
    }
    UInt32 i = 0;
    do
    {
        npcdata.pModel.Add(GetFormRace()->GetHeadPartModel((RACE_HEAD_PART)i));
        npcdata.pTexture.Add(GetFormRace()->GetHeadPartTexture((RACE_HEAD_PART)i));
        npcdata.pHeadPartNodeName.Add(TESRace::GetHeadPartNodeName((RACE_HEAD_PART)i));
        if (TESRace::bFaceGenTexturing.uValue.b)
            npcdata.spTexBaseMod.Add(GetHeadPartModTexture((RACE_HEAD_PART)i));
        i++;
    } while (i < 9);
    npcdata.bFaceGenTexturing = TESRace::bFaceGenTexturing.uValue.b;
#ifdef VIBLIVION_OBSE
    OBSEHooks::HeadFiles(this, npcdata);
#endif
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)(BSFaceGenNiNode*)spHeadBiped, npcdata);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)(BSFaceGenNiNode*)spHeadSkinned, npcdata);
}

// Lists the models the NPC shows: the best armor (when asked) or clothing for each body part not covered by
// an item already listed, the race body parts nothing covers, and the best weapon (when asked). The best
// amulet slot item is looked up but never listed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005234F0 XB1.2.1 0x8227A648 PC1.2 0x00523720 PC1.1 0x005195C0 PC1.0 0x00519D00 XB1.0 ?.
BSSimpleList<const char*>* TESNPC::BuildDefaultModelList(bool abArmor, bool abWeapon)
{
    BSSimpleList<const char*>* plist = new BSSimpleList<const char*>();
    SInt32 esex = GetSex();
    TESContainer* pContainer = this;
    TESBoundObject* pupperbody = 0;
    TESBoundObject* plowerbody = 0;
    TESBoundObject* pfeet = 0;
    TESBoundObject* phead = 0;
    TESBoundObject* phair = 0;
    TESBoundObject* phand = 0;
    TESBoundObject* pshield = 0;
    TESBoundObject* pweapon = 0;
    if (abArmor)
    {
        pupperbody = (TESBoundObject*)pContainer->GetBestArmor(this, BO_UPPER_BODY);
        plowerbody = (TESBoundObject*)pContainer->GetBestArmor(this, BO_LOWER_BODY);
        pfeet = (TESBoundObject*)pContainer->GetBestArmor(this, BO_FOOT);
        phand = (TESBoundObject*)pContainer->GetBestArmor(this, BO_HAND);
        phair = (TESBoundObject*)pContainer->GetBestArmor(this, BO_HAIR);
        phead = (TESBoundObject*)pContainer->GetBestArmor(this, BO_HEAD);
        pshield = (TESBoundObject*)pContainer->GetBestArmor(this, BO_SHIELD);
    }
    if (abWeapon)
        pweapon = (TESBoundObject*)pContainer->GetBestWeapon(this);
    if (!pupperbody)
        pupperbody = (TESBoundObject*)pContainer->GetBestClothing(this, BO_UPPER_BODY);
    if (!plowerbody)
        plowerbody = (TESBoundObject*)pContainer->GetBestClothing(this, BO_LOWER_BODY);
    if (!pfeet)
        pfeet = (TESBoundObject*)pContainer->GetBestClothing(this, BO_FOOT);
    if (!phand)
        phand = (TESBoundObject*)pContainer->GetBestClothing(this, BO_HAND);
    if (!phair)
        phair = (TESBoundObject*)pContainer->GetBestClothing(this, BO_HAIR);
    if (!phead)
        pContainer->GetBestClothing(this, BO_HEAD);
    if (!pshield)
        pshield = (TESBoundObject*)pContainer->GetBestClothing(this, BO_SHIELD);
    TESBipedModelForm* puppermodel = 0;
    TESBipedModelForm* plowermodel = 0;
    TESBipedModelForm* phandmodel = 0;
    TESBipedModelForm* pfeetmodel = 0;
    TESBipedModelForm* phairmodel = 0;
    const char* pfilename;
    if (pupperbody && (puppermodel = dynamic_cast<TESBipedModelForm*>(pupperbody)) != 0)
    {
        if (pfilename = puppermodel->GetBipedModel((SEX)esex))
            plist->AddHead(pfilename);
    }
    if (!puppermodel || !puppermodel->FillsBipedSlot(BO_LOWER_BODY, false))
    {
        if (plowerbody && (plowermodel = dynamic_cast<TESBipedModelForm*>(plowerbody)) != 0
            && (pfilename = plowermodel->GetBipedModel((SEX)esex)) != 0)
            plist->AddHead(pfilename);
    }
    if (!(puppermodel && puppermodel->FillsBipedSlot((BIPED_OBJECT)BO_HAND, false)) && !(plowermodel && plowermodel->FillsBipedSlot(BO_HAND, false)))
    {
        if (phand && (phandmodel = dynamic_cast<TESBipedModelForm*>(phand)) != 0
            && (pfilename = phandmodel->GetBipedModel((SEX)esex)) != 0)
            plist->AddHead(pfilename);
    }
    if (!(puppermodel && puppermodel->FillsBipedSlot((BIPED_OBJECT)BO_FOOT, false)) && !(plowermodel && plowermodel->FillsBipedSlot(BO_FOOT, false))
        && !(phandmodel && phandmodel->FillsBipedSlot(BO_FOOT, false)))
    {
        if (pfeet && (pfeetmodel = dynamic_cast<TESBipedModelForm*>(pfeet)) != 0
            && (pfilename = pfeetmodel->GetBipedModel((SEX)esex)) != 0)
            plist->AddHead(pfilename);
    }
    if (!(puppermodel && puppermodel->FillsBipedSlot((BIPED_OBJECT)BO_HAIR, false)) && !(plowermodel && plowermodel->FillsBipedSlot(BO_HAIR, false))
        && !(phandmodel && phandmodel->FillsBipedSlot((BIPED_OBJECT)BO_HAIR, false)) && !(pfeetmodel && pfeetmodel->FillsBipedSlot(BO_HAIR, false)))
    {
        if (phair && (phairmodel = dynamic_cast<TESBipedModelForm*>(phair)) != 0
            && (pfilename = phairmodel->GetBipedModel((SEX)esex)) != 0)
            plist->AddHead(pfilename);
    }
    TESBipedModelForm* pshieldmodel;
    if (pshield && (pshieldmodel = dynamic_cast<TESBipedModelForm*>(pshield)) != 0
        && (pfilename = pshieldmodel->GetBipedModel((SEX)esex)) != 0)
        plist->AddHead(pfilename);
    UInt32 auiParts[5];
    auiParts[0] = 2;
    auiParts[1] = 3;
    auiParts[2] = 4;
    auiParts[3] = 5;
    auiParts[4] = 0xF;
    for (UInt32 i = 0; i < 5; i++)
    {
        BIPED_OBJECT eobj = (BIPED_OBJECT)auiParts[i];
        if (puppermodel && puppermodel->FillsBipedSlot(eobj, false))
            continue;
        if (plowermodel && plowermodel->FillsBipedSlot(eobj, false))
            continue;
        if (phandmodel && phandmodel->FillsBipedSlot(eobj, false))
            continue;
        if (pfeetmodel && pfeetmodel->FillsBipedSlot(eobj, false))
            continue;
        if (phairmodel && phairmodel->FillsBipedSlot(eobj, false))
            continue;
        TESModel* pmodel = GetFormRace()->GetPartModel((SEX)esex, eobj);
#ifdef VIBLIVION_OBSE
        pmodel = OBSEHooks::BodyModel(this, eobj, pmodel);
#endif
        if (pmodel && (pfilename = pmodel->GetModel()) != 0)
            plist->AddHead(pfilename);
    }
    TESModel* pWeaponModel;
    if (pweapon && (pWeaponModel = dynamic_cast<TESModel*>(pweapon)) != 0 && (pfilename = pWeaponModel->GetModel()) != 0)
        plist->AddHead(pfilename);
    return plist;
}

// Puts the eye texture (the default one without eyes) on the head's FaceGenEyeLeft/Right shapes,
// through their per-pixel shader when both have one, else through a new texturing property.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005263B0 XB1.2.1 0x82279710 PC1.2 0x00526360 PC1.1 0x0051A930 PC1.0 0x0051AD40 XB1.0 ?.
void TESNPC::SwapEyes(TESEyes* apSwapToEyes)
{
    NiPointer<NiTriBasedGeom> spLeftEye;
    NiPointer<NiTriBasedGeom> spRightEye;
    NiNode* pHead = (NiNode*)(BSFaceGenNiNode*)spHeadBiped;
    if (pHead)
    {
        UInt32 isizeArray = pHead->GetArrayCount();
        for (UInt32 ichild = 0; ichild < isizeArray; ichild++)
        {
            NiAVObject* pChild = ((NiNode*)(BSFaceGenNiNode*)spHeadBiped)->GetAt(ichild);
            if (!strcmp(pChild->GetName(), "FaceGenEyeLeft"))
                spLeftEye = pChild->IsTriBasedGeom();
            if (!strcmp(pChild->GetName(), "FaceGenEyeRight"))
                spRightEye = pChild->IsTriBasedGeom();
        }
        if (spLeftEye && spRightEye)
        {
            BSStringT<char> filename;
            if (apSwapToEyes)
                filename.SPrintF("Data\\Textures\\%s", apSwapToEyes->GetTextureName());
            else
                filename.SPrintF("Data\\Textures\\Characters\\Eyes\\EyeDefault.dds");
            NiPointer<NiSourceTexture> sptexBase = tes->CreateTextureImage(filename.m_data, false, false);
            if (sptexBase)
            {
                NiTriBasedGeom* pLeft = spLeftEye;
                NiPropertyState* pLeftState = ((NiGeometry*)pLeft)->GetPropertyState();
                NiPropertyState* pRightState = ((NiGeometry*)(NiTriBasedGeom*)spRightEye)->GetPropertyState();
                if (pLeftState && pRightState)
                {
                    BSShaderProperty* pLeftProp = static_cast<BSShaderProperty*>(static_cast<NiProperty*>((*pLeftState)[4]));
                    int bLeftPP = pLeftProp && (SInt32)pLeftProp->GetShaderPropertyType() >= 5
                        && (SInt32)pLeftProp->GetShaderPropertyType() <= 10;
                    bLeftPP = pLeftProp && (SInt32)pLeftProp->GetShaderPropertyType() >= 5
                        && (SInt32)pLeftProp->GetShaderPropertyType() <= 10;
                    BSShaderPPLightingProperty* pLeftShader = bLeftPP ? (BSShaderPPLightingProperty*)pLeftProp : 0;
                    BSShaderProperty* pRightProp = static_cast<BSShaderProperty*>(static_cast<NiProperty*>((*pRightState)[4]));
                    int bRightPP = pRightProp && (SInt32)pRightProp->GetShaderPropertyType() >= 5
                        && (SInt32)pRightProp->GetShaderPropertyType() <= 10;
                    BSShaderPPLightingProperty* pRightShader = bRightPP ? (BSShaderPPLightingProperty*)pRightProp : 0;
                    if (pLeftShader && pRightShader)
                    {
                        pLeftShader->SetDiffuseTexture(0, sptexBase);
                        pRightShader->SetDiffuseTexture(0, sptexBase);
                        return;
                    }
                }
                NiTexturingProperty* ptexprop = new NiTexturingProperty;
                ptexprop->SetBaseTexture(sptexBase);
                ptexprop->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                if (pLeft->GetProperty(NiProperty::TEXTURING))
                    pLeft->RemoveProperty(6);
                pLeft->AttachProperty(ptexprop);
                NiTriBasedGeom* pRight = spRightEye;
                if (pRight->GetProperty(NiProperty::TEXTURING))
                    pRight->RemoveProperty(6);
                pRight->AttachProperty(ptexprop);
            }
        }
        NiAVObject* pobj = ((NiNode*)(BSFaceGenNiNode*)spHeadBiped)->GetObjectByName("FaceGenEyeLeft");
        if (pobj)
            BSShaderManager::PrepareObject(pobj, 1, 1, 1);
        pobj = ((NiNode*)(BSFaceGenNiNode*)spHeadBiped)->GetObjectByName("FaceGenEyeRight");
        if (pobj)
            BSShaderManager::PrepareObject(pobj, 1, 1, 1);
    }
}

// Skeleton paths for races with and without a tail.
// GLOBAL PC1.2.1 0x00B38B68 XB1.2.1 ? PC1.2 0x00B38B68 PC1.1 0x00AF8914 PC1.0 0x00ADF2B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNPCModelBeast;
// GLOBAL PC1.2.1 0x00B38B70 XB1.2.1 ? PC1.2 0x00B38B70 PC1.1 0x00AF7698 PC1.0 0x00ADF8F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNPCModel;
void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObject, NiAVObjectPalette* apPalette);
class BSFaceGenNiNode;
// Folded return-true stub called around the face node reset.

// Reads the face data, GetFormRace(), hair, eyes, hair length and color and sex from the save, and rebuilds the head
// (or the whole 3D when the race's tail changed) of the actor when any of them changed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00528D90 XB1.2.1 0x82278A68 PC1.2 0x00528AC0 PC1.1 0x0051CF50 PC1.0 0x0051D370 XB1.0 ?.
void TESNPC::LoadFaceGen(Character* apCharacter)
{
    bool bchanged = false;
    for (UInt32 i = 0; i < 2; i++)
    {
        for (UInt32 j = 0; j < 2; j++)
        {
            UInt32 inumrows = RaceFaceOffsetCoord[i][j].numRows();
            UInt32 inumcolumns = RaceFaceOffsetCoord[i][j].numCols();
            for (UInt32 uiRow = 0; uiRow < inumrows; uiRow++)
            {
                for (UInt32 uiCol = 0; uiCol < inumcolumns; uiCol++)
                {
                    float foffset;
                    LoadGameData(&foffset, 4);
                    if (RaceFaceOffsetCoord[i][j][uiRow][uiCol] != foffset)
                    {
                        RaceFaceOffsetCoord[i][j][uiRow][uiCol] = foffset;
                        bchanged = true;
                    }
                }
            }
        }
    }
    bool bbeastPrev = false;
    if (GetFormRace())
        bbeastPrev = GetFormRace()->GetTailModel(SEX_MALE) != 0;
    else
        Warning("%s has a bad current race when loading facegen", GetFullName());
    UInt32 iraceID;
    LoadNumericID(&iraceID, 4);
    TESRace* prace = dynamic_cast<TESRace*>(TESForm::GetFormByNumericID(iraceID));
    if (iraceID && !prace)
        Warning("NPC %s could not find race %08X", GetFullName(), iraceID);
    if (GetFormRace() != prace)
        bchanged = true;
    SetFormRace(prace);
    bool bbeastNow = false;
    if (prace)
        bbeastNow = prace->GetTailModel(SEX_MALE) != 0;
    else
        Warning("%s has a bad new race when loading facegen", GetFullName());
    UInt32 ihairID;
    LoadNumericID(&ihairID, 4);
    TESHair* phair = dynamic_cast<TESHair*>(TESForm::GetFormByNumericID(ihairID));
    if (ihairID && !phair)
        Warning("NPC %s could not find hair %08X", GetFullName(), ihairID);
    if (this->pHair != phair)
        bchanged = true;
    this->pHair = phair;
    UInt32 ieyeID;
    LoadNumericID(&ieyeID, 4);
    TESEyes* peyes = dynamic_cast<TESEyes*>(TESForm::GetFormByNumericID(ieyeID));
    if (ieyeID && !peyes)
        Warning("NPC %s could not find eyes %08X", GetFullName(), ieyeID);
    if (pEyeColor != peyes)
        bchanged = true;
    this->pEyeColor = peyes;
    float ftempHairLength;
    LoadGameData(&ftempHairLength, 4);
    UInt32 itempHairColor;
    LoadGameData(&itempHairColor, 4);
    if (fHairLength != ftempHairLength || iHairColor != itempHairColor)
        bchanged = true;
    this->fHairLength = ftempHairLength;
    this->iHairColor = itempHairColor;
    bool bfemale;
    LoadGameData(&bfemale, 1);
    if (TESActorBaseData::GetFlagBit(0) != bfemale)
        bchanged = true;
    TESActorBaseData::SetFlag(1, bfemale);
    if (!bchanged)
        return;
    SInt32 iVampire = GetActorValue(ActorValue::VAMPIRISM);
    SetActorValue(ActorValue::VAMPIRISM, 0);
    Character* pCharacter = (Character*)apCharacter;
    NiNode* proot = 0;
    if (apCharacter->m_spData3D)
        proot = apCharacter->m_spData3D->IsNode();
    if (bbeastPrev == bbeastNow)
    {
        if (proot)
        {
            NiAVObjectPalette* ptmpPal = 0;
            if (apCharacter->TESObjectREFR::GetAnimation() && apCharacter->TESObjectREFR::GetAnimation()->GetControllerManager())
                ptmpPal = apCharacter->TESObjectREFR::GetAnimation()->GetControllerManager()->GetObjectPalette();

            NiAVObject* pFaceSkinned = (NiAVObject*)apCharacter->GetFaceNodeSkinned(0);
            if (pFaceSkinned && pFaceSkinned->GetParent())
            {
                RecurseAndRemoveObjectsFromPalette(pFaceSkinned, ptmpPal);
                NiPointer<NiAVObject> spOld = pFaceSkinned->GetParent()->DetachChild(pFaceSkinned);
            }
            NiAVObject* pFaceBiped = (NiAVObject*)apCharacter->GetFaceNodeBiped(0);
            if (pFaceBiped && pFaceBiped->GetParent())
            {
                RecurseAndRemoveObjectsFromPalette(pFaceBiped, ptmpPal);
                NiPointer<NiAVObject> spOld = pFaceBiped->GetParent()->DetachChild(pFaceBiped);
            }
        }
        SetDeviceThreadMode(3);
        ClearHead();
        SetDeviceThreadMode(2);
        if (pCharacter->pBiped)
            LinearFaceGenHeadLoad(apCharacter, pCharacter->pBiped);
        if (apCharacter->GetFaceNodeBiped(0) && apCharacter->GetFaceNodeSkinned(0))
        {
            FaceGenNpcData npcData;
            GetFormRace()->GetFaceGenData(this, npcData);
            BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)apCharacter->GetFaceNodeBiped(0), npcData);
            BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)apCharacter->GetFaceNodeSkinned(0), npcData);
        }
        if (apCharacter->GetCurrentAIProcess())
            apCharacter->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    }
    else
    {
        NiNode* pparent = 0;
        SetDeviceThreadMode(3);
        ClearHead();
        SetDeviceThreadMode(2);
        bool b3rdPerson = pPlayer->Is3rdPerson();
        pPlayer->SetFirstPerson(false);
        if (proot)
        {
            pparent = pCharacter->Character::Get3D()->GetParent();
            pCharacter->Character::Set3D(0);
        }
        if (bbeastNow)
            ((TESModel*)this)->SetModel(sNPCModelBeast.uValue.str);
        else
            ((TESModel*)this)->SetModel(sNPCModel.uValue.str);
        if (pparent)
        {
            bBipedAnimUpdateSkins = true;
            NiAVObject* p3d = apCharacter->MobileObject::Load3D();
            NiNode* pNew = (NiNode*)p3d;
            if (!apCharacter->GetFaceNodeSkinned(0) && !apCharacter->GetFaceNodeBiped(0))
            {
                TESNPC* pnpc = (TESNPC*)apCharacter->GetActorBase(false);
                QueuedHead queuedHead(pnpc, IO_TASK_PRIORITY_CRITICAL);
                queuedHead.Run();
                QueuedFile* pFile = &queuedHead;
                pFile->CheckFinished();
                queuedHead.Attach(apCharacter, pCharacter->pBiped);
            }
            pparent->AttachChild(pNew, true);
            bBipedAnimUpdateSkins = false;
            if (apCharacter == pPlayer)
                pPlayer->Setup3rdPerson3D(pNew, false);
            apCharacter->InitHavok();
            MiddleHighProcess* pmiddleHighProcess = dynamic_cast<MiddleHighProcess*>(apCharacter->GetCurrentAIProcess());
            if (pmiddleHighProcess)
                pmiddleHighProcess->RemoveAndAttachItems(apCharacter);
        }
        pPlayer->SetFirstPerson(!b3rdPerson);
    }
    SetActorValue(ActorValue::VAMPIRISM, iVampire);
}


// Unequips everything and equips the best armor (or, without it, clothing) of each slot, the best light,
// shield, weapon and arrows from the NPC's inventory, skipping slots covered by an item equipped before it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005227A0 XB1.2.1 0x82274698 PC1.2 0x005229D0 PC1.1 0x00517980 PC1.0 0x005180C0 XB1.0 ?.
void TESNPC::InitDefaultWorn(TESObjectREFR* apRef, bool abArmor, bool abWeapon, bool abOnlyifClothes, bool abAllowChanges)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    UInt8 bresetallow = pSaveLoadGame->m_bAllowChanges;
#else
    UInt8 bresetallow = TLS_BYTE(0x185);
#endif
    if (!abAllowChanges)
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        pSaveLoadGame->m_bAllowChanges = 0;
#else
        TLS_BYTE(0x185) = 0;
#endif
    BaseProcess* pProcess;
    if (apRef->IsActor() && (pProcess = ((Actor*)apRef)->GetCurrentAIProcess()) != 0 && pProcess->IsCurrentWeaponBow())
        ((Actor*)apRef)->RemoveWeapon();
    InventoryChanges* inv = InventoryChanges::GetInventoryChanges(apRef, (TESContainer*)this);
    inv->RemoveAllObjectsWorn(true);
    Actor* apActor = dynamic_cast<Actor*>((TESObjectREFR*)apRef);
    if (apActor && apActor->GetCurrentAIProcess())
    {
        apActor->GetCurrentAIProcess()->SetCurrentAmmo(0);
        apActor->GetCurrentAIProcess()->SetCurrentShield(0);
        apActor->GetCurrentAIProcess()->SetCurrentTorch(0);
        apActor->GetCurrentAIProcess()->SetCurrentWeapon(0, 0);
    }
    ItemChange* pupperbody = 0;
    ItemChange* plowerbody = 0;
    ItemChange* pfeet = 0;
    ItemChange* phead = 0;
    ItemChange* phair = 0;
    ItemChange* phand = 0;
    ItemChange* pshield = 0;
    ItemChange* pweapon = 0;
    ItemChange* pammo = 0;
    ItemChange* pRightRing = 0;
    ItemChange* pLeftRing = 0;
    ItemChange* pAmulet = 0;
    if (abArmor || abOnlyifClothes)
    {
        pupperbody = inv->GetBestArmor(this, BO_UPPER_BODY, true);
        plowerbody = inv->GetBestArmor(this, BO_LOWER_BODY, true);
        pfeet = inv->GetBestArmor(this, BO_FOOT, true);
        phand = inv->GetBestArmor(this, BO_HAND, true);
        if (!abOnlyifClothes)
        {
            phair = inv->GetBestArmor(this, BO_HAIR, true);
            phead = inv->GetBestArmor(this, BO_HEAD, true);
            pshield = inv->GetBestArmor(this, BO_SHIELD, true);
        }
        pRightRing = inv->GetBestArmor(this, BO_RIGHT_RING, true);
        pLeftRing = inv->GetBestArmor(this, BO_LEFT_RING, true);
        pAmulet = inv->GetBestArmor(this, BO_AMULET, true);
    }
    float fval = 0.0f;
    if (abWeapon)
        pweapon = inv->GetBestWeapon(this, fval, (WEAPON_TYPE)((UInt32)-1), 1);
    ItemChange* plight = inv->GetBestLight(this, true);
    if (pweapon && pweapon->GetContainerObject())
    {
        TESObjectWEAP* pweaponObject = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)pweapon->GetContainerObject());
        if (pweaponObject && pweaponObject->GetWeaponType() == WEAPON_MARKSMAN_BOW)
            pammo = inv->GetBestAmmo(this, true);
    }
    if (!pupperbody || abOnlyifClothes)
    {
        ItemChange* pOld = 0;
        if (abOnlyifClothes)
            pOld = pupperbody;
        pupperbody = inv->GetBestClothing(this, BO_UPPER_BODY, true);
        if (!pupperbody && abOnlyifClothes)
            pupperbody = pOld;
        else
        {
            if (pOld)
            {
                pOld->~ItemChange();
                operator delete(pOld);
            }
        }
    }
    if (!plowerbody || abOnlyifClothes)
    {
        ItemChange* pOld = 0;
        if (abOnlyifClothes)
            pOld = plowerbody;
        plowerbody = inv->GetBestClothing(this, BO_LOWER_BODY, true);
        if (!plowerbody && abOnlyifClothes)
            plowerbody = pOld;
        else
        {
            if (pOld)
            {
                pOld->~ItemChange();
                operator delete(pOld);
            }
        }
    }
    if (!pfeet)
        pfeet = inv->GetBestClothing(this, BO_FOOT, true);
    if (!phand)
        phand = inv->GetBestClothing(this, BO_HAND, true);
    if (!phair)
        phair = inv->GetBestClothing(this, BO_HAIR, true);
    if (!phead)
        phead = inv->GetBestClothing(this, BO_HEAD, true);
    if (!pshield)
        pshield = inv->GetBestClothing(this, BO_SHIELD, true);
    if (!pAmulet)
        pAmulet = inv->GetBestClothing(this, BO_AMULET, true);
    if (!pRightRing)
        pRightRing = inv->GetBestClothing(this, BO_RIGHT_RING, true);
    if (!pLeftRing)
        pLeftRing = inv->GetBestClothing(this, BO_LEFT_RING, true);
    if (pAmulet && !apRef->WearingObject((TESBoundObject*)pAmulet))
        apRef->AddWornItem(pAmulet->GetContainerObject(), 1, pAmulet->pExtraObjectList ? pAmulet->pExtraObjectList->m_item : 0, 0);
    if (pLeftRing && !apRef->WearingObject((TESBoundObject*)pLeftRing))
        apRef->AddWornItem(pLeftRing->GetContainerObject(), 1, pLeftRing->pExtraObjectList ? pLeftRing->pExtraObjectList->m_item : 0, 0);
    if (pRightRing && !apRef->WearingObject((TESBoundObject*)pRightRing))
        apRef->AddWornItem(pRightRing->GetContainerObject(), 1, pRightRing->pExtraObjectList ? pRightRing->pExtraObjectList->m_item : 0, 0);
    TESBipedModelForm* puppermodel = 0;
    TESBipedModelForm* plowermodel = 0;
    TESBipedModelForm* phandmodel = 0;
    TESBipedModelForm* pfeetmodel = 0;
    TESBipedModelForm* phairmodel = 0;
    if (pupperbody && !apRef->WearingObject((TESBoundObject*)pupperbody))
    {
        apRef->AddWornItem(pupperbody->GetContainerObject(), 1, pupperbody->pExtraObjectList ? pupperbody->pExtraObjectList->m_item : 0, 0);
        puppermodel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)pupperbody->GetContainerObject());
    }
    if (!(puppermodel && puppermodel->FillsBipedSlot(BO_LOWER_BODY, false)))
    {
        if (plowerbody && !apRef->WearingObject((TESBoundObject*)plowerbody))
        {
            apRef->AddWornItem(plowerbody->GetContainerObject(), 1, plowerbody->pExtraObjectList ? plowerbody->pExtraObjectList->m_item : 0, 0);
            plowermodel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)plowerbody->GetContainerObject());
        }
    }
    if (!((puppermodel && puppermodel->FillsBipedSlot(BO_HAND, false)) || (plowermodel && plowermodel->FillsBipedSlot(BO_HAND, false))))
    {
        if (phand && !apRef->WearingObject((TESBoundObject*)phand))
        {
            apRef->AddWornItem(phand->GetContainerObject(), 1, phand->pExtraObjectList ? phand->pExtraObjectList->m_item : 0, 0);
            phandmodel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)phand->GetContainerObject());
        }
    }
    if (!((puppermodel && puppermodel->FillsBipedSlot(BO_FOOT, false)) || (plowermodel && plowermodel->FillsBipedSlot(BO_FOOT, false)) || (phandmodel && phandmodel->FillsBipedSlot(BO_FOOT, false))))
    {
        if (pfeet && !apRef->WearingObject((TESBoundObject*)pfeet))
        {
            apRef->AddWornItem(pfeet->GetContainerObject(), 1, pfeet->pExtraObjectList ? pfeet->pExtraObjectList->m_item : 0, 0);
            pfeetmodel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)pfeet->GetContainerObject());
        }
    }
    if (!((puppermodel && puppermodel->FillsBipedSlot(BO_HAIR, false)) || (plowermodel && plowermodel->FillsBipedSlot(BO_HAIR, false)) || (phandmodel && phandmodel->FillsBipedSlot(BO_HAIR, false)) || (pfeetmodel && pfeetmodel->FillsBipedSlot(BO_HAIR, false))))
    {
        if (phair && !apRef->WearingObject((TESBoundObject*)phair))
        {
            apRef->AddWornItem(phair->GetContainerObject(), 1, phair->pExtraObjectList ? phair->pExtraObjectList->m_item : 0, 0);
            phairmodel = dynamic_cast<TESBipedModelForm*>((TESBoundObject*)phair->GetContainerObject());
        }
    }
    if (!((puppermodel && puppermodel->FillsBipedSlot(BO_HEAD, false)) || (plowermodel && plowermodel->FillsBipedSlot(BO_HEAD, false)) || (phandmodel && phandmodel->FillsBipedSlot(BO_HEAD, false)) || (phairmodel && phairmodel->FillsBipedSlot(BO_HEAD, false)) || (pfeetmodel && pfeetmodel->FillsBipedSlot(BO_HEAD, false))))
    {
        if (phead && !apRef->WearingObject((TESBoundObject*)phead))
            apRef->AddWornItem(phead->GetContainerObject(), 1, phead->pExtraObjectList ? phead->pExtraObjectList->m_item : 0, 0);
    }
    if (apRef != (Actor*)pPlayer && plight && !apRef->WearingObject(plight->GetContainerObject()))
        apRef->AddWornItem(plight->GetContainerObject(), 1, plight->pExtraObjectList ? plight->pExtraObjectList->m_item : 0, 0);
    if (pshield && !apRef->WearingObject((TESBoundObject*)pshield))
        apRef->AddWornItem(pshield->GetContainerObject(), 1, pshield->pExtraObjectList ? pshield->pExtraObjectList->m_item : 0, 0);
    if (pweapon && !apRef->WearingObject(pweapon->GetContainerObject()))
    {
        apRef->AddWornItem(pweapon->GetContainerObject(), pweapon->GetCount(), pweapon->pExtraObjectList ? pweapon->pExtraObjectList->m_item : 0, 0);
        if (pammo && !apRef->WearingObject(pammo->GetContainerObject()))
            apRef->AddWornItem(pammo->GetContainerObject(), pammo->GetCount(), pammo->pExtraObjectList ? pammo->pExtraObjectList->m_item : 0, 0);
    }
    if (pupperbody)
    {
        pupperbody->~ItemChange();
        operator delete(pupperbody);
    }
    if (plowerbody)
    {
        plowerbody->~ItemChange();
        operator delete(plowerbody);
    }
    if (pfeet)
    {
        pfeet->~ItemChange();
        operator delete(pfeet);
    }
    if (phand)
    {
        phand->~ItemChange();
        operator delete(phand);
    }
    if (phair)
    {
        phair->~ItemChange();
        operator delete(phair);
    }
    if (phead)
    {
        phead->~ItemChange();
        operator delete(phead);
    }
    if (pshield)
    {
        pshield->~ItemChange();
        operator delete(pshield);
    }
    if (pweapon)
    {
        pweapon->~ItemChange();
        operator delete(pweapon);
    }
    if (pammo)
    {
        pammo->~ItemChange();
        operator delete(pammo);
    }
    if (plight)
    {
        plight->~ItemChange();
        operator delete(plight);
    }
    if (pLeftRing)
    {
        pLeftRing->~ItemChange();
        operator delete(pLeftRing);
    }
    if (pRightRing)
    {
        pRightRing->~ItemChange();
        operator delete(pRightRing);
    }
    if (pAmulet)
    {
        pAmulet->~ItemChange();
        operator delete(pAmulet);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
    pSaveLoadGame->m_bAllowChanges = bresetallow;
#else
    TLS_BYTE(0x185) = bresetallow;
#endif
    if (apActor && apActor->GetCurrentAIProcess())
        apActor->CastPermanentMagic(true);
}

class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005268D0 XB1.2.1 0x82276010 PC1.2 0x00526880 PC1.1 0x0051AE60 PC1.0 0x0051B270 XB1.0 ?.
void TESNPC::InitParts(TESObjectREFR* apRef, class BipedAnim* apBipedAnim)
{
    apBipedAnim->InitNaked(GetFormRace(), (SEX)(TESActorBaseData::actorData.iActorBaseFlags & 1));
    Actor* pactor = dynamic_cast<Actor*>(apRef);
    if (pactor)
    {
        if (pactor->GetCurrentAIProcess())
            pactor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: 1.0/1.1 never re-equip the player's default worn items here.
    if (apRef != pPlayer && !apRef->m_spData3D)
#else
    if (!apRef->m_spData3D)
#endif
    {
        bool abweararmor = true;
        bool abwearweapon = true;
        TESPackage* pPack = pactor->GetCurrentPackage();
        if (pPack)
        {
            if (pPack->GetForceUnequipArmor())
                abweararmor = false;
            if (pPack->GetForceUnequipWeapon())
                abwearweapon = false;
        }
        bool brunInitDefaultWorn = true;
        if (pSaveLoadGame->GetIniting() && (pSaveLoadGame->GetChangeFlags(apRef, 1) & 0x8000000))
            brunInitDefaultWorn = false;
        if (!(apRef->IsDead(false) && (pSaveLoadGame->GetChangeFlags(apRef, 1) & 0x40)) && brunInitDefaultWorn)
            InitDefaultWorn((Actor*)apRef, abweararmor, abwearweapon, false, false);
    }
    if (!BSFaceGenManager::GetUseMultiThreading() || !BSFaceGenManager::GetUseFaceGenHeads())
        LinearFaceGenHeadLoad(apRef, apBipedAnim);
    InitWorn(apRef, apBipedAnim);
    if (apBipedAnim != pPlayer->GetBiped(true))
        FixDisplayedHeadParts(apRef, 0);
    if (pactor)
    {
        if (pactor->GetCurrentAIProcess())
            pactor->GetCurrentAIProcess()->Set3DUpdateFlag(0);
    }
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00526FA0 XB1.2.1 0x82698038 PC1.2 0x00926630 PC1.1 0x0051BD20 PC1.0 0x0051C140 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00527160 XB1.2.1 0x8227AF58 PC1.2 0x00937160 PC1.1 0x0051BF60 PC1.0 0x0051C380 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<float, FaceGenAlloc<float> >::resize(size_t, float);
#endif

void FormHeap_Free(void* apMemory);

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00521BE0 XB1.2.1 0x82210310 PC1.2 0x00521E10 PC1.1 0x004431B0 PC1.0 0x004432E0 XB1.0 ?.
template void NiTArray<TESPathGridPoint*>::Compact();

// Instantiated here: TESNPC is the adjacent caller.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00523AF0 XB1.2.1 0x8227B078 PC1.2 0x00523D20 PC1.1 0x00944020 PC1.0 0x0084F6C0 XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<float, FaceGenAlloc<float> >::_Insert_n(std::vector<float, FaceGenAlloc<float> >::iterator, size_t, const float&);
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSFaceGenManager::GetFixNormals()
{
    return bFixNormals.uValue.b;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt16 TESRace::GetFaceCoordNum() const
{
    return sFaceCoordNum;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 TESRace::GetFemaleAttribute(ActorValue::Index aeIndex) const
{
    return FemaleAttributes.GetAttributeValue(aeIndex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt8 TESRace::GetMaleAttribute(ActorValue::Index aeIndex) const
{
    return MaleAttributes.GetAttributeValue(aeIndex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SKILL_BONUS* TESRace::GetSkillBonus(SInt32 auiIndex)
{
    return &Data.eSkillBonus[auiIndex];
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00443260 PC1.0 0x00443390 XB1.0 ? NiTArray<TESForm *>::`scalar deleting destructor'.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00443290 PC1.0 0x004433C0 XB1.0 ? NiTArray<TESObjectCELL *>::`scalar deleting destructor'.
#endif

// FUNCTION PC1.2.1 0x00521D10 XB1.2.1 0x825A9C00 PC1.2 0x00521F40 PC1.1 0x005174F0 PC1.0 0x00517AD0 XB1.0 ?.
template class NiTArray<TESModel * >;

// FUNCTION PC1.2.1 0x00521D40 XB1.2.1 0x825A9C00 PC1.2 0x00521F70 PC1.1 0x00517520 PC1.0 0x00517B00 XB1.0 ?.
template class NiTArray<TESTexture * >;

// FUNCTION PC1.2.1 0x00521CB0 XB1.2.1 ? PC1.2 0x00521EE0 PC1.1 0x00517480 PC1.0 0x00517A70 XB1.0 ?.

// FUNCTION PC1.2.1 0x00521CD0 XB1.2.1 ? PC1.2 0x00521F00 PC1.1 0x005174A0 PC1.0 0x00517A90 XB1.0 ?.
