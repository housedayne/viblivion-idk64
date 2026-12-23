// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/CombatFormulas.cpp).
#include "BSHavok/bhkBlendController.h"
#include "Oblivion/AI/Archery.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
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
#include "BSShared/BSUtilities.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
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
#include <hkcollide/agent/hkCollidable.h>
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
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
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
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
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
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include "Oblivion/AI/Creature.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "OblivionVersion.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSTestObjects.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"
#include "Oblivion/Pathfinding/PathAvoider.h"
#include "TESShared/GlobalFunc.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E8630 XB1.2.1 0x829EA958 PC1.2 0x009E8350 PC1.1 0x009B6400 PC1.0 0x009A8360 XB1.0 ?.
// DEST PC1.2.1 0x00A1E120 XB1.2.1 0x82A1AD70 PC1.2 0x00A1DE40 PC1.1 0x009F3750 PC1.0 0x009E20D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D00 XB1.2.1 ? PC1.2 0x00B36D00 PC1.1 0x00AF6370 PC1.0 0x00ADD4F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
// INIT PC1.2.1 0x009E8660 XB1.2.1 0x829EA998 PC1.2 0x009E8380 PC1.1 0x009B6420 PC1.0 0x009A8380 XB1.0 ?.
// DEST PC1.2.1 0x00A1E130 XB1.2.1 0x82A1AD80 PC1.2 0x00A1DE50 PC1.1 0x009F3760 PC1.0 0x009E20E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D08 XB1.2.1 ? PC1.2 0x00B36D08 PC1.1 0x00AF6270 PC1.0 0x00ADD3F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
// INIT PC1.2.1 0x009E8690 XB1.2.1 0x829EA9D8 PC1.2 0x009E83B0 PC1.1 0x009B6440 PC1.0 0x009A83A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E140 XB1.2.1 0x82A1AD90 PC1.2 0x00A1DE60 PC1.1 0x009F3770 PC1.0 0x009E20F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D10 XB1.2.1 ? PC1.2 0x00B36D10 PC1.1 0x00AF6268 PC1.0 0x00ADD3F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
// INIT PC1.2.1 0x009E86C0 XB1.2.1 0x829EAA18 PC1.2 0x009E83E0 PC1.1 0x009B6460 PC1.0 0x009A83C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E150 XB1.2.1 0x82A1ADA0 PC1.2 0x00A1DE70 PC1.1 0x009F3780 PC1.0 0x009E2100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D18 XB1.2.1 ? PC1.2 0x00B36D18 PC1.1 0x00AF6080 PC1.0 0x00ADD208 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
// INIT PC1.2.1 0x009E86F0 XB1.2.1 0x829EAA58 PC1.2 0x009E8410 PC1.1 0x009B6480 PC1.0 0x009A83E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E160 XB1.2.1 0x82A1ADB0 PC1.2 0x00A1DE80 PC1.1 0x009F3790 PC1.0 0x009E2110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D20 XB1.2.1 ? PC1.2 0x00B36D20 PC1.1 0x00AF625C PC1.0 0x00ADD3E4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
// INIT PC1.2.1 0x009E8720 XB1.2.1 0x829EAA98 PC1.2 0x009E8440 PC1.1 0x009B64A0 PC1.0 0x009A8400 XB1.0 ?.
// DEST PC1.2.1 0x00A1E170 XB1.2.1 0x82A1ADC0 PC1.2 0x00A1DE90 PC1.1 0x009F37A0 PC1.0 0x009E2120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D28 XB1.2.1 ? PC1.2 0x00B36D28 PC1.1 0x00AF6478 PC1.0 0x00ADD600 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
// INIT PC1.2.1 0x009E8750 XB1.2.1 0x829EAAD8 PC1.2 0x009E8470 PC1.1 0x009B64C0 PC1.0 0x009A8420 XB1.0 ?.
// DEST PC1.2.1 0x00A1E180 XB1.2.1 0x82A1ADD0 PC1.2 0x00A1DEA0 PC1.1 0x009F37B0 PC1.0 0x009E2130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D30 XB1.2.1 ? PC1.2 0x00B36D30 PC1.1 0x00AF64E8 PC1.0 0x00ADD670 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 2e+01f);
// INIT PC1.2.1 0x009E8780 XB1.2.1 0x829EAB18 PC1.2 0x009E84A0 PC1.1 0x009B64E0 PC1.0 0x009A8440 XB1.0 ?.
// DEST PC1.2.1 0x00A1E190 XB1.2.1 0x82A1ADE0 PC1.2 0x00A1DEB0 PC1.1 0x009F37C0 PC1.0 0x009E2140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D38 XB1.2.1 ? PC1.2 0x00B36D38 PC1.1 0x00AF6340 PC1.0 0x00ADD4C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 4e+01f);
// INIT PC1.2.1 0x009E87B0 XB1.2.1 0x829EAB58 PC1.2 0x009E84D0 PC1.1 0x009B6500 PC1.0 0x009A8460 XB1.0 ?.
// DEST PC1.2.1 0x00A1E1A0 XB1.2.1 0x82A1ADF0 PC1.2 0x00A1DEC0 PC1.1 0x009F37D0 PC1.0 0x009E2150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D40 XB1.2.1 ? PC1.2 0x00B36D40 PC1.1 0x00AF6290 PC1.0 0x00ADD418 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
// INIT PC1.2.1 0x009E87E0 XB1.2.1 0x829EAB98 PC1.2 0x009E8500 PC1.1 0x009B6520 PC1.0 0x009A8480 XB1.0 ?.
// DEST PC1.2.1 0x00A1E1B0 XB1.2.1 0x82A1AE00 PC1.2 0x00A1DED0 PC1.1 0x009F37E0 PC1.0 0x009E2160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D48 XB1.2.1 ? PC1.2 0x00B36D48 PC1.1 0x00AF622C PC1.0 0x00ADD3B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);
// INIT PC1.2.1 0x009E8800 XB1.2.1 0x829EABD8 PC1.2 0x009E8520 PC1.1 0x009B6540 PC1.0 0x009A84A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E1C0 XB1.2.1 0x82A1AE10 PC1.2 0x00A1DEE0 PC1.1 0x009F37F0 PC1.0 0x009E2170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D50 XB1.2.1 ? PC1.2 0x00B36D50 PC1.1 0x00AF6030 PC1.0 0x00ADD1B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 1.2e+02f);
// INIT PC1.2.1 0x009E8830 XB1.2.1 0x829EAC18 PC1.2 0x009E8550 PC1.1 0x009B6560 PC1.0 0x009A84C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E1D0 XB1.2.1 0x82A1AE20 PC1.2 0x00A1DEF0 PC1.1 0x009F3800 PC1.0 0x009E2180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D58 XB1.2.1 ? PC1.2 0x00B36D58 PC1.1 0x00AF6440 PC1.0 0x00ADD5C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIYieldBase("fAIYieldBase", 0.0f);
// INIT PC1.2.1 0x009E8860 XB1.2.1 0x829EAC58 PC1.2 0x009E8580 PC1.1 0x009B6580 PC1.0 0x009A84E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E1E0 XB1.2.1 0x82A1AE30 PC1.2 0x00A1DF00 PC1.1 0x009F3810 PC1.0 0x009E2190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D60 XB1.2.1 ? PC1.2 0x00B36D60 PC1.1 0x00AF624C PC1.0 0x00ADD3D4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIYieldMult("fAIYieldMult", 1.0f);
// INIT PC1.2.1 0x009E8890 XB1.2.1 0x829EAC98 PC1.2 0x009E85B0 PC1.1 0x009B65A0 PC1.0 0x009A8500 XB1.0 ?.
// DEST PC1.2.1 0x00A1E1F0 XB1.2.1 0x82A1AE40 PC1.2 0x00A1DF10 PC1.1 0x009F3820 PC1.0 0x009E21A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D68 XB1.2.1 ? PC1.2 0x00B36D68 PC1.1 0x00AF668C PC1.0 0x00ADD814 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIYieldDurationBase("fAIYieldDurationBase", 1.0f);
// INIT PC1.2.1 0x009E88C0 XB1.2.1 0x829EACD8 PC1.2 0x009E85E0 PC1.1 0x009B65C0 PC1.0 0x009A8520 XB1.0 ?.
// DEST PC1.2.1 0x00A1E200 XB1.2.1 0x82A1AE50 PC1.2 0x00A1DF20 PC1.1 0x009F3830 PC1.0 0x009E21B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D70 XB1.2.1 ? PC1.2 0x00B36D70 PC1.1 0x00AF63A8 PC1.0 0x00ADD530 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIYieldDurationMult("fAIYieldDurationMult", 3.0f);
// INIT PC1.2.1 0x009E88F0 XB1.2.1 0x829EAD18 PC1.2 0x009E8610 PC1.1 0x009B65E0 PC1.0 0x009A8540 XB1.0 ?.
// DEST PC1.2.1 0x00A1E210 XB1.2.1 0x82A1AE60 PC1.2 0x00A1DF30 PC1.1 0x009F3840 PC1.0 0x009E21C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D78 XB1.2.1 ? PC1.2 0x00B36D78 PC1.1 0x00AF6538 PC1.0 0x00ADD6C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAIYieldMaxHitCount("iAIYieldMaxHitCount", 2);
// INIT PC1.2.1 0x009E8910 XB1.2.1 0x829EAD58 PC1.2 0x009E8630 PC1.1 0x009B6600 PC1.0 0x009A8560 XB1.0 ?.
// DEST PC1.2.1 0x00A1E220 XB1.2.1 0x82A1AE70 PC1.2 0x00A1DF40 PC1.1 0x009F3850 PC1.0 0x009E21D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D80 XB1.2.1 ? PC1.2 0x00B36D80 PC1.1 0x00AF6438 PC1.0 0x00ADD5C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
// INIT PC1.2.1 0x009E8940 XB1.2.1 0x829EAD98 PC1.2 0x009E8660 PC1.1 0x009B6620 PC1.0 0x009A8580 XB1.0 ?.
// DEST PC1.2.1 0x00A1E230 XB1.2.1 0x82A1AE80 PC1.2 0x00A1DF50 PC1.1 0x009F3860 PC1.0 0x009E21E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D88 XB1.2.1 ? PC1.2 0x00B36D88 PC1.1 0x00AF632C PC1.0 0x00ADD4B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 1e+01f);
// INIT PC1.2.1 0x009E8970 XB1.2.1 0x829EADD8 PC1.2 0x009E8690 PC1.1 0x009B6640 PC1.0 0x009A85A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E240 XB1.2.1 0x82A1AE90 PC1.2 0x00A1DF60 PC1.1 0x009F3870 PC1.0 0x009E21F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D90 XB1.2.1 ? PC1.2 0x00B36D90 PC1.1 0x00AF6588 PC1.0 0x00ADD710 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
// INIT PC1.2.1 0x009E89A0 XB1.2.1 0x829EAE18 PC1.2 0x009E86C0 PC1.1 0x009B6660 PC1.0 0x009A85C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E250 XB1.2.1 0x82A1AEA0 PC1.2 0x00A1DF70 PC1.1 0x009F3880 PC1.0 0x009E2200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36D98 XB1.2.1 ? PC1.2 0x00B36D98 PC1.1 0x00AF62E0 PC1.0 0x00ADD468 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
// INIT PC1.2.1 0x009E89D0 XB1.2.1 0x829EAE58 PC1.2 0x009E86F0 PC1.1 0x009B6680 PC1.0 0x009A85E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E260 XB1.2.1 0x82A1AEB0 PC1.2 0x00A1DF80 PC1.1 0x009F3890 PC1.0 0x009E2210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DA0 XB1.2.1 ? PC1.2 0x00B36DA0 PC1.1 0x00AF6028 PC1.0 0x00ADD1B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
// INIT PC1.2.1 0x009E8A00 XB1.2.1 0x829EAE98 PC1.2 0x009E8720 PC1.1 0x009B66A0 PC1.0 0x009A8600 XB1.0 ?.
// DEST PC1.2.1 0x00A1E270 XB1.2.1 0x82A1AEC0 PC1.2 0x00A1DF90 PC1.1 0x009F38A0 PC1.0 0x009E2220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DA8 XB1.2.1 ? PC1.2 0x00B36DA8 PC1.1 0x00AF62F8 PC1.0 0x00ADD480 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
// INIT PC1.2.1 0x009E8A30 XB1.2.1 0x829EAED8 PC1.2 0x009E8750 PC1.1 0x009B66C0 PC1.0 0x009A8620 XB1.0 ?.
// DEST PC1.2.1 0x00A1E280 XB1.2.1 0x82A1AED0 PC1.2 0x00A1DFA0 PC1.1 0x009F38B0 PC1.0 0x009E2230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DB0 XB1.2.1 ? PC1.2 0x00B36DB0 PC1.1 0x00AF63D8 PC1.0 0x00ADD560 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 2e+01f);
// INIT PC1.2.1 0x009E8A60 XB1.2.1 0x829EAF18 PC1.2 0x009E8780 PC1.1 0x009B66E0 PC1.0 0x009A8640 XB1.0 ?.
// DEST PC1.2.1 0x00A1E290 XB1.2.1 0x82A1AEE0 PC1.2 0x00A1DFB0 PC1.1 0x009F38C0 PC1.0 0x009E2240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DB8 XB1.2.1 ? PC1.2 0x00B36DB8 PC1.1 0x00AF62E8 PC1.0 0x00ADD470 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 1e+01f);
// INIT PC1.2.1 0x009E8A90 XB1.2.1 0x829EAF58 PC1.2 0x009E87B0 PC1.1 0x009B6700 PC1.0 0x009A8660 XB1.0 ?.
// DEST PC1.2.1 0x00A1E2A0 XB1.2.1 0x82A1AEF0 PC1.2 0x00A1DFC0 PC1.1 0x009F38D0 PC1.0 0x009E2250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DC0 XB1.2.1 ? PC1.2 0x00B36DC0 PC1.1 0x00AF64D0 PC1.0 0x00ADD658 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
// INIT PC1.2.1 0x009E8AC0 XB1.2.1 0x829EAF98 PC1.2 0x009E87E0 PC1.1 0x009B6720 PC1.0 0x009A8680 XB1.0 ?.
// DEST PC1.2.1 0x00A1E2B0 XB1.2.1 0x82A1AF00 PC1.2 0x00A1DFD0 PC1.1 0x009F38E0 PC1.0 0x009E2260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DC8 XB1.2.1 ? PC1.2 0x00B36DC8 PC1.1 0x00AF6614 PC1.0 0x00ADD79C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPowerAttackFatigueBase("fAIPowerAttackFatigueBase", 15.0f);
// INIT PC1.2.1 0x009E8AF0 XB1.2.1 0x829EAFD8 PC1.2 0x009E8810 PC1.1 0x009B6740 PC1.0 0x009A86A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E2C0 XB1.2.1 0x82A1AF10 PC1.2 0x00A1DFE0 PC1.1 0x009F38F0 PC1.0 0x009E2270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DD0 XB1.2.1 ? PC1.2 0x00B36DD0 PC1.1 0x00AF63C8 PC1.0 0x00ADD550 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIPowerAttackFatigueMult("fAIPowerAttackFatigueMult", -15.0f);
// INIT PC1.2.1 0x009E8B20 XB1.2.1 0x829EB018 PC1.2 0x009E8840 PC1.1 0x009B6760 PC1.0 0x009A86C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E2D0 XB1.2.1 0x82A1AF20 PC1.2 0x00A1DFF0 PC1.1 0x009F3900 PC1.0 0x009E2280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DD8 XB1.2.1 ? PC1.2 0x00B36DD8 PC1.1 0x00AF61A8 PC1.0 0x00ADD330 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
// INIT PC1.2.1 0x009E8B50 XB1.2.1 0x829EB058 PC1.2 0x009E8870 PC1.1 0x009B6780 PC1.0 0x009A86E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E2E0 XB1.2.1 0x82A1AF30 PC1.2 0x00A1E000 PC1.1 0x009F3910 PC1.0 0x009E2290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DE0 XB1.2.1 ? PC1.2 0x00B36DE0 PC1.1 0x00AF65D4 PC1.0 0x00ADD75C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageSkillBase("fDamageSkillBase", 0.2f);
// INIT PC1.2.1 0x009E8B80 XB1.2.1 0x829EB098 PC1.2 0x009E88A0 PC1.1 0x009B67A0 PC1.0 0x009A8700 XB1.0 ?.
// DEST PC1.2.1 0x00A1E2F0 XB1.2.1 0x82A1AF40 PC1.2 0x00A1E010 PC1.1 0x009F3920 PC1.0 0x009E22A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DE8 XB1.2.1 ? PC1.2 0x00B36DE8 PC1.1 0x00AF6450 PC1.0 0x00ADD5D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageSkillMult("fDamageSkillMult", 1.8f);
// INIT PC1.2.1 0x009E8BB0 XB1.2.1 0x829EB0D8 PC1.2 0x009E88D0 PC1.1 0x009B67C0 PC1.0 0x009A8720 XB1.0 ?.
// DEST PC1.2.1 0x00A1E300 XB1.2.1 0x82A1AF50 PC1.2 0x00A1E020 PC1.1 0x009F3930 PC1.0 0x009E22B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DF0 XB1.2.1 ? PC1.2 0x00B36DF0 PC1.1 0x00AF6098 PC1.0 0x00ADD220 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageWeaponConditionBase("fDamageWeaponConditionBase", 0.0f);
// INIT PC1.2.1 0x009E8BE0 XB1.2.1 0x829EB118 PC1.2 0x009E8900 PC1.1 0x009B67E0 PC1.0 0x009A8740 XB1.0 ?.
// DEST PC1.2.1 0x00A1E310 XB1.2.1 0x82A1AF60 PC1.2 0x00A1E030 PC1.1 0x009F3940 PC1.0 0x009E22C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36DF8 XB1.2.1 ? PC1.2 0x00B36DF8 PC1.1 0x00AF5FD8 PC1.0 0x00ADD160 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageWeaponConditionMult("fDamageWeaponConditionMult", 1.0f);
// INIT PC1.2.1 0x009E8C10 XB1.2.1 0x829EB158 PC1.2 0x009E8930 PC1.1 0x009B6800 PC1.0 0x009A8760 XB1.0 ?.
// DEST PC1.2.1 0x00A1E320 XB1.2.1 0x82A1AF70 PC1.2 0x00A1E040 PC1.1 0x009F3950 PC1.0 0x009E22D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E00 XB1.2.1 ? PC1.2 0x00B36E00 PC1.1 0x00AF6224 PC1.0 0x00ADD3AC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 0.5f);
// INIT PC1.2.1 0x009E8C40 XB1.2.1 0x829EB198 PC1.2 0x009E8960 PC1.1 0x009B6820 PC1.0 0x009A8780 XB1.0 ?.
// DEST PC1.2.1 0x00A1E330 XB1.2.1 0x82A1AF80 PC1.2 0x00A1E050 PC1.1 0x009F3960 PC1.0 0x009E22E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E08 XB1.2.1 ? PC1.2 0x00B36E08 PC1.1 0x00AF6490 PC1.0 0x00ADD618 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
// INIT PC1.2.1 0x009E8C70 XB1.2.1 0x829EB1D8 PC1.2 0x009E8990 PC1.1 0x009B6840 PC1.0 0x009A87A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E340 XB1.2.1 0x82A1AF90 PC1.2 0x00A1E060 PC1.1 0x009F3970 PC1.0 0x009E22F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E10 XB1.2.1 ? PC1.2 0x00B36E10 PC1.1 0x00AF5FF8 PC1.0 0x00ADD180 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageToWeaponPercentage("fDamageToWeaponPercentage", 0.01f);
// INIT PC1.2.1 0x009E8CA0 XB1.2.1 0x829EB218 PC1.2 0x009E89C0 PC1.1 0x009B6860 PC1.0 0x009A87C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E350 XB1.2.1 0x82A1AFA0 PC1.2 0x00A1E070 PC1.1 0x009F3980 PC1.0 0x009E2300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E18 XB1.2.1 ? PC1.2 0x00B36E18 PC1.1 0x00AF62B0 PC1.0 0x00ADD438 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
// INIT PC1.2.1 0x009E8CD0 XB1.2.1 0x829EB258 PC1.2 0x009E89F0 PC1.1 0x009B6880 PC1.0 0x009A87E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E360 XB1.2.1 0x82A1AFB0 PC1.2 0x00A1E080 PC1.1 0x009F3990 PC1.0 0x009E2310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E20 XB1.2.1 ? PC1.2 0x00B36E20 PC1.1 0x00AF6428 PC1.0 0x00ADD5B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamagePowerAttackBonus("fDamagePowerAttackBonus", 3.0f);
// INIT PC1.2.1 0x009E8D00 XB1.2.1 0x829EB298 PC1.2 0x009E8A20 PC1.1 0x009B68A0 PC1.0 0x009A8800 XB1.0 ?.
// DEST PC1.2.1 0x00A1E370 XB1.2.1 0x82A1AFC0 PC1.2 0x00A1E090 PC1.1 0x009F39A0 PC1.0 0x009E2320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E28 XB1.2.1 ? PC1.2 0x00B36E28 PC1.1 0x00AF61E0 PC1.0 0x00ADD368 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamagePowerAttackStandBonus("fDamagePowerAttackStandBonus", 4.0f);
// INIT PC1.2.1 0x009E8D30 XB1.2.1 0x829EB2D8 PC1.2 0x009E8A50 PC1.1 0x009B68C0 PC1.0 0x009A8820 XB1.0 ?.
// DEST PC1.2.1 0x00A1E380 XB1.2.1 0x82A1AFD0 PC1.2 0x00A1E0A0 PC1.1 0x009F39B0 PC1.0 0x009E2330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E30 XB1.2.1 ? PC1.2 0x00B36E30 PC1.1 0x00AF65EC PC1.0 0x00ADD774 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamagePowerAttackSideBonus("fDamagePowerAttackSideBonus", 3.0f);
// INIT PC1.2.1 0x009E8D60 XB1.2.1 0x829EB318 PC1.2 0x009E8A80 PC1.1 0x009B68E0 PC1.0 0x009A8840 XB1.0 ?.
// DEST PC1.2.1 0x00A1E390 XB1.2.1 0x82A1AFE0 PC1.2 0x00A1E0B0 PC1.1 0x009F39C0 PC1.0 0x009E2340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E38 XB1.2.1 ? PC1.2 0x00B36E38 PC1.1 0x00AF6624 PC1.0 0x00ADD7AC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamagePowerAttackBackBonus("fDamagePowerAttackBackBonus", 3.0f);
// INIT PC1.2.1 0x009E8D90 XB1.2.1 0x829EB358 PC1.2 0x009E8AB0 PC1.1 0x009B6900 PC1.0 0x009A8860 XB1.0 ?.
// DEST PC1.2.1 0x00A1E3A0 XB1.2.1 0x82A1AFF0 PC1.2 0x00A1E0C0 PC1.1 0x009F39D0 PC1.0 0x009E2350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E40 XB1.2.1 ? PC1.2 0x00B36E40 PC1.1 0x00AF6190 PC1.0 0x00ADD318 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamagePowerAttackForwardBonus("fDamagePowerAttackForwardBonus", 3.0f);
// INIT PC1.2.1 0x009E8DC0 XB1.2.1 0x829EB398 PC1.2 0x009E8AE0 PC1.1 0x009B6920 PC1.0 0x009A8880 XB1.0 ?.
// DEST PC1.2.1 0x00A1E3B0 XB1.2.1 0x82A1B000 PC1.2 0x00A1E0D0 PC1.1 0x009F39E0 PC1.0 0x009E2360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E48 XB1.2.1 ? PC1.2 0x00B36E48 PC1.1 0x00AF6390 PC1.0 0x00ADD518 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
// INIT PC1.2.1 0x009E8DF0 XB1.2.1 0x829EB3D8 PC1.2 0x009E8B10 PC1.1 0x009B6940 PC1.0 0x009A88A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E3C0 XB1.2.1 0x82A1B010 PC1.2 0x00A1E0E0 PC1.1 0x009F39F0 PC1.0 0x009E2370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E50 XB1.2.1 ? PC1.2 0x00B36E50 PC1.1 0x00AF664C PC1.0 0x00ADD7D4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);
// INIT PC1.2.1 0x009E8E20 XB1.2.1 0x829EB418 PC1.2 0x009E8B40 PC1.1 0x009B6960 PC1.0 0x009A88C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E3D0 XB1.2.1 0x82A1B020 PC1.2 0x00A1E0F0 PC1.1 0x009F3A00 PC1.0 0x009E2380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E58 XB1.2.1 ? PC1.2 0x00B36E58 PC1.1 0x00AF63D0 PC1.0 0x00ADD558 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);
// INIT PC1.2.1 0x009E8E50 XB1.2.1 0x829EB458 PC1.2 0x009E8B70 PC1.1 0x009B6980 PC1.0 0x009A88E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E3E0 XB1.2.1 0x82A1B030 PC1.2 0x00A1E100 PC1.1 0x009F3A10 PC1.0 0x009E2390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E60 XB1.2.1 ? PC1.2 0x00B36E60 PC1.1 0x00AF61FC PC1.0 0x00ADD384 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);
// INIT PC1.2.1 0x009E8E80 XB1.2.1 0x829EB498 PC1.2 0x009E8BA0 PC1.1 0x009B69A0 PC1.0 0x009A8900 XB1.0 ?.
// DEST PC1.2.1 0x00A1E3F0 XB1.2.1 0x82A1B040 PC1.2 0x00A1E110 PC1.1 0x009F3A20 PC1.0 0x009E23A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E68 XB1.2.1 ? PC1.2 0x00B36E68 PC1.1 0x00AF6498 PC1.0 0x00ADD620 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);
// INIT PC1.2.1 0x009E8EB0 XB1.2.1 0x829EB4D8 PC1.2 0x009E8BD0 PC1.1 0x009B69C0 PC1.0 0x009A8920 XB1.0 ?.
// DEST PC1.2.1 0x00A1E400 XB1.2.1 0x82A1B050 PC1.2 0x00A1E120 PC1.1 0x009F3A30 PC1.0 0x009E23B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E70 XB1.2.1 ? PC1.2 0x00B36E70 PC1.1 0x00AF6154 PC1.0 0x00ADD2DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);
// INIT PC1.2.1 0x009E8EE0 XB1.2.1 0x829EB518 PC1.2 0x009E8C00 PC1.1 0x009B69E0 PC1.0 0x009A8940 XB1.0 ?.
// DEST PC1.2.1 0x00A1E410 XB1.2.1 0x82A1B060 PC1.2 0x00A1E130 PC1.1 0x009F3A40 PC1.0 0x009E23C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E78 XB1.2.1 ? PC1.2 0x00B36E78 PC1.1 0x00AF6088 PC1.0 0x00ADD210 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 2e+01f);
// INIT PC1.2.1 0x009E8F10 XB1.2.1 0x829EB558 PC1.2 0x009E8C30 PC1.1 0x009B6A00 PC1.0 0x009A8960 XB1.0 ?.
// DEST PC1.2.1 0x00A1E420 XB1.2.1 0x82A1B070 PC1.2 0x00A1E140 PC1.1 0x009F3A50 PC1.0 0x009E23D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E80 XB1.2.1 ? PC1.2 0x00B36E80 PC1.1 0x00AF6508 PC1.0 0x00ADD690 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandFatigueDamageMult("fHandFatigueDamageMult", 0.25f);
// INIT PC1.2.1 0x009E8F40 XB1.2.1 0x829EB598 PC1.2 0x009E8C60 PC1.1 0x009B6A20 PC1.0 0x009A8980 XB1.0 ?.
// DEST PC1.2.1 0x00A1E430 XB1.2.1 0x82A1B080 PC1.2 0x00A1E150 PC1.1 0x009F3A60 PC1.0 0x009E23E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E88 XB1.2.1 ? PC1.2 0x00B36E88 PC1.1 0x00AF621C PC1.0 0x00ADD3A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandFatigueDamageBase("fHandFatigueDamageBase", 0.0f);
// INIT PC1.2.1 0x009E8F70 XB1.2.1 0x829EB5D8 PC1.2 0x009E8C90 PC1.1 0x009B6A40 PC1.0 0x009A89A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E440 XB1.2.1 0x82A1B090 PC1.2 0x00A1E160 PC1.1 0x009F3A70 PC1.0 0x009E23F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E90 XB1.2.1 ? PC1.2 0x00B36E90 PC1.1 0x00AF6400 PC1.0 0x00ADD588 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fHandReachMult("fHandReachMult", 0.5f);
// INIT PC1.2.1 0x009E8FA0 XB1.2.1 0x829EB618 PC1.2 0x009E8CC0 PC1.1 0x009B6A60 PC1.0 0x009A89C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E450 XB1.2.1 0x82A1B0A0 PC1.2 0x00A1E170 PC1.1 0x009F3A80 PC1.0 0x009E2400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36E98 XB1.2.1 ? PC1.2 0x00B36E98 PC1.1 0x00AF6398 PC1.0 0x00ADD520 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 0.35f);
// INIT PC1.2.1 0x009E8FD0 XB1.2.1 0x829EB658 PC1.2 0x009E8CF0 PC1.1 0x009B6A80 PC1.0 0x009A89E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E460 XB1.2.1 0x82A1B0B0 PC1.2 0x00A1E180 PC1.1 0x009F3A90 PC1.0 0x009E2410 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EA0 XB1.2.1 ? PC1.2 0x00B36EA0 PC1.1 0x00AF6360 PC1.0 0x00ADD4E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 1.0f);
// INIT PC1.2.1 0x009E9000 XB1.2.1 0x829EB698 PC1.2 0x009E8D20 PC1.1 0x009B6AA0 PC1.0 0x009A8A00 XB1.0 ?.
// DEST PC1.2.1 0x00A1E470 XB1.2.1 0x82A1B0C0 PC1.2 0x00A1E190 PC1.1 0x009F3AA0 PC1.0 0x009E2420 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EA8 XB1.2.1 ? PC1.2 0x00B36EA8 PC1.1 0x00AF661C PC1.0 0x00ADD7A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArmorRatingConditionBase("fArmorRatingConditionBase", 0.0f);
// INIT PC1.2.1 0x009E9030 XB1.2.1 0x829EB6D8 PC1.2 0x009E8D50 PC1.1 0x009B6AC0 PC1.0 0x009A8A20 XB1.0 ?.
// DEST PC1.2.1 0x00A1E480 XB1.2.1 0x82A1B0D0 PC1.2 0x00A1E1A0 PC1.1 0x009F3AB0 PC1.0 0x009E2430 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EB0 XB1.2.1 ? PC1.2 0x00B36EB0 PC1.1 0x00AF6234 PC1.0 0x00ADD3BC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArmorRatingConditionMult("fArmorRatingConditionMult", 1.0f);
// INIT PC1.2.1 0x009E9060 XB1.2.1 0x829EB718 PC1.2 0x009E8D80 PC1.1 0x009B6AE0 PC1.0 0x009A8A40 XB1.0 ?.
// DEST PC1.2.1 0x00A1E490 XB1.2.1 0x82A1B0E0 PC1.2 0x00A1E1B0 PC1.1 0x009F3AC0 PC1.0 0x009E2440 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EB8 XB1.2.1 ? PC1.2 0x00B36EB8 PC1.1 0x00AF6550 PC1.0 0x00ADD6D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);
// INIT PC1.2.1 0x009E9080 XB1.2.1 0x829EB758 PC1.2 0x009E8DA0 PC1.1 0x009B6B00 PC1.0 0x009A8A60 XB1.0 ?.
// DEST PC1.2.1 0x00A1E4A0 XB1.2.1 0x82A1B0F0 PC1.2 0x00A1E1C0 PC1.1 0x009F3AD0 PC1.0 0x009E2450 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EC0 XB1.2.1 ? PC1.2 0x00B36EC0 PC1.1 0x00AF6090 PC1.0 0x00ADD218 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);
// INIT PC1.2.1 0x009E90A0 XB1.2.1 0x829EB798 PC1.2 0x009E8DC0 PC1.1 0x009B6B20 PC1.0 0x009A8A80 XB1.0 ?.
// DEST PC1.2.1 0x00A1E4B0 XB1.2.1 0x82A1B100 PC1.2 0x00A1E1D0 PC1.1 0x009F3AE0 PC1.0 0x009E2460 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EC8 XB1.2.1 ? PC1.2 0x00B36EC8 PC1.1 0x00AF6280 PC1.0 0x00ADD408 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);
// INIT PC1.2.1 0x009E90C0 XB1.2.1 0x829EB7D8 PC1.2 0x009E8DE0 PC1.1 0x009B6B40 PC1.0 0x009A8AA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E4C0 XB1.2.1 0x82A1B110 PC1.2 0x00A1E1E0 PC1.1 0x009F3AF0 PC1.0 0x009E2470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36ED0 XB1.2.1 ? PC1.2 0x00B36ED0 PC1.1 0x00AF6470 PC1.0 0x00ADD5F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);
// INIT PC1.2.1 0x009E90E0 XB1.2.1 0x829EB818 PC1.2 0x009E8E00 PC1.1 0x009B6B60 PC1.0 0x009A8AC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E4D0 XB1.2.1 0x82A1B120 PC1.2 0x00A1E1F0 PC1.1 0x009F3B00 PC1.0 0x009E2480 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36ED8 XB1.2.1 ? PC1.2 0x00B36ED8 PC1.1 0x00AF6590 PC1.0 0x00ADD718 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);
// INIT PC1.2.1 0x009E9100 XB1.2.1 0x829EB858 PC1.2 0x009E8E20 PC1.1 0x009B6B80 PC1.0 0x009A8AE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E4E0 XB1.2.1 0x82A1B130 PC1.2 0x00A1E200 PC1.1 0x009F3B10 PC1.0 0x009E2490 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EE0 XB1.2.1 ? PC1.2 0x00B36EE0 PC1.1 0x00AF64F0 PC1.0 0x00ADD678 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);
// INIT PC1.2.1 0x009E9120 XB1.2.1 0x829EB898 PC1.2 0x009E8E40 PC1.1 0x009B6BA0 PC1.0 0x009A8B00 XB1.0 ?.
// DEST PC1.2.1 0x00A1E4F0 XB1.2.1 0x82A1B140 PC1.2 0x00A1E210 PC1.1 0x009F3B20 PC1.0 0x009E24A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EE8 XB1.2.1 ? PC1.2 0x00B36EE8 PC1.1 0x00AF63A0 PC1.0 0x00ADD528 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
// INIT PC1.2.1 0x009E9150 XB1.2.1 0x829EB8D8 PC1.2 0x009E8E70 PC1.1 0x009B6BC0 PC1.0 0x009A8B20 XB1.0 ?.
// DEST PC1.2.1 0x00A1E500 XB1.2.1 0x82A1B150 PC1.2 0x00A1E220 PC1.1 0x009F3B30 PC1.0 0x009E24B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EF0 XB1.2.1 ? PC1.2 0x00B36EF0 PC1.1 0x00AF6660 PC1.0 0x00ADD7E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
// INIT PC1.2.1 0x009E9180 XB1.2.1 0x829EB918 PC1.2 0x009E8EA0 PC1.1 0x009B6BE0 PC1.0 0x009A8B40 XB1.0 ?.
// DEST PC1.2.1 0x00A1E510 XB1.2.1 0x82A1B160 PC1.2 0x00A1E230 PC1.1 0x009F3B40 PC1.0 0x009E24C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36EF8 XB1.2.1 ? PC1.2 0x00B36EF8 PC1.1 0x00AF63C0 PC1.0 0x00ADD548 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
// INIT PC1.2.1 0x009E91B0 XB1.2.1 0x829EB958 PC1.2 0x009E8ED0 PC1.1 0x009B6C00 PC1.0 0x009A8B60 XB1.0 ?.
// DEST PC1.2.1 0x00A1E520 XB1.2.1 0x82A1B170 PC1.2 0x00A1E240 PC1.1 0x009F3B50 PC1.0 0x009E24D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F00 XB1.2.1 ? PC1.2 0x00B36F00 PC1.1 0x00AF6144 PC1.0 0x00ADD2CC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
// INIT PC1.2.1 0x009E91E0 XB1.2.1 0x829EB998 PC1.2 0x009E8F00 PC1.1 0x009B6C20 PC1.0 0x009A8B80 XB1.0 ?.
// DEST PC1.2.1 0x00A1E530 XB1.2.1 0x82A1B180 PC1.2 0x00A1E250 PC1.1 0x009F3B60 PC1.0 0x009E24E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F08 XB1.2.1 ? PC1.2 0x00B36F08 PC1.1 0x00AF64E0 PC1.0 0x00ADD668 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
// INIT PC1.2.1 0x009E9210 XB1.2.1 0x829EB9D8 PC1.2 0x009E8F30 PC1.1 0x009B6C40 PC1.0 0x009A8BA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E540 XB1.2.1 0x82A1B190 PC1.2 0x00A1E260 PC1.1 0x009F3B70 PC1.0 0x009E24F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F10 XB1.2.1 0x82A71EDC PC1.2 0x00B36F10 PC1.1 0x00AF6420 PC1.0 0x00ADD5A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
// INIT PC1.2.1 0x009E9240 XB1.2.1 0x829EBA18 PC1.2 0x009E8F60 PC1.1 0x009B6C60 PC1.0 0x009A8BC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E550 XB1.2.1 0x82A1B1A0 PC1.2 0x00A1E270 PC1.1 0x009F3B80 PC1.0 0x009E2500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F18 XB1.2.1 0x82A71EE4 PC1.2 0x00B36F18 PC1.1 0x00AF60B4 PC1.0 0x00ADD23C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
// INIT PC1.2.1 0x009E9270 XB1.2.1 0x829EBA58 PC1.2 0x009E8F90 PC1.1 0x009B6C80 PC1.0 0x009A8BE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E560 XB1.2.1 0x82A1B1B0 PC1.2 0x00A1E280 PC1.1 0x009F3B90 PC1.0 0x009E2510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F20 XB1.2.1 ? PC1.2 0x00B36F20 PC1.1 0x00AF61B0 PC1.0 0x00ADD338 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
// INIT PC1.2.1 0x009E92A0 XB1.2.1 0x829EBA98 PC1.2 0x009E8FC0 PC1.1 0x009B6CA0 PC1.0 0x009A8C00 XB1.0 ?.
// DEST PC1.2.1 0x00A1E570 XB1.2.1 0x82A1B1C0 PC1.2 0x00A1E290 PC1.1 0x009F3BA0 PC1.0 0x009E2520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F28 XB1.2.1 ? PC1.2 0x00B36F28 PC1.1 0x00AF6388 PC1.0 0x00ADD510 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 2e+01f);
// INIT PC1.2.1 0x009E92D0 XB1.2.1 0x829EBAD8 PC1.2 0x009E8FF0 PC1.1 0x009B6CC0 PC1.0 0x009A8C20 XB1.0 ?.
// DEST PC1.2.1 0x00A1E580 XB1.2.1 0x82A1B1D0 PC1.2 0x00A1E2A0 PC1.1 0x009F3BB0 PC1.0 0x009E2530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F30 XB1.2.1 ? PC1.2 0x00B36F30 PC1.1 0x00AF63B0 PC1.0 0x00ADD538 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
// INIT PC1.2.1 0x009E9300 XB1.2.1 0x829EBB18 PC1.2 0x009E9020 PC1.1 0x009B6CE0 PC1.0 0x009A8C40 XB1.0 ?.
// DEST PC1.2.1 0x00A1E590 XB1.2.1 0x82A1B1E0 PC1.2 0x00A1E2B0 PC1.1 0x009F3BC0 PC1.0 0x009E2540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F38 XB1.2.1 ? PC1.2 0x00B36F38 PC1.1 0x00AF623C PC1.0 0x00ADD3C4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
// INIT PC1.2.1 0x009E9330 XB1.2.1 0x829EBB58 PC1.2 0x009E9050 PC1.1 0x009B6D00 PC1.0 0x009A8C60 XB1.0 ?.
// DEST PC1.2.1 0x00A1E5A0 XB1.2.1 0x82A1B1F0 PC1.2 0x00A1E2C0 PC1.1 0x009F3BD0 PC1.0 0x009E2550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F40 XB1.2.1 ? PC1.2 0x00B36F40 PC1.1 0x00AF655C PC1.0 0x00ADD6E4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
// INIT PC1.2.1 0x009E9360 XB1.2.1 0x829EBB98 PC1.2 0x009E9080 PC1.1 0x009B6D20 PC1.0 0x009A8C80 XB1.0 ?.
// DEST PC1.2.1 0x00A1E5B0 XB1.2.1 0x82A1B200 PC1.2 0x00A1E2D0 PC1.1 0x009F3BE0 PC1.0 0x009E2560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F48 XB1.2.1 ? PC1.2 0x00B36F48 PC1.1 0x00AF6668 PC1.0 0x00ADD7F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
// INIT PC1.2.1 0x009E9390 XB1.2.1 0x829EBBD8 PC1.2 0x009E90B0 PC1.1 0x009B6D40 PC1.0 0x009A8CA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E5C0 XB1.2.1 0x82A1B210 PC1.2 0x00A1E2E0 PC1.1 0x009F3BF0 PC1.0 0x009E2570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F50 XB1.2.1 ? PC1.2 0x00B36F50 PC1.1 0x00AF6334 PC1.0 0x00ADD4BC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
// INIT PC1.2.1 0x009E93C0 XB1.2.1 0x829EBC18 PC1.2 0x009E90E0 PC1.1 0x009B6D60 PC1.0 0x009A8CC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E5D0 XB1.2.1 0x82A1B220 PC1.2 0x00A1E2F0 PC1.1 0x009F3C00 PC1.0 0x009E2580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F58 XB1.2.1 ? PC1.2 0x00B36F58 PC1.1 0x00AF6380 PC1.0 0x00ADD508 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
// INIT PC1.2.1 0x009E93F0 XB1.2.1 0x829EBC58 PC1.2 0x009E9110 PC1.1 0x009B6D80 PC1.0 0x009A8CE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E5E0 XB1.2.1 0x82A1B230 PC1.2 0x00A1E300 PC1.1 0x009F3C10 PC1.0 0x009E2590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F60 XB1.2.1 ? PC1.2 0x00B36F60 PC1.1 0x00AF63B8 PC1.0 0x00ADD540 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
// INIT PC1.2.1 0x009E9420 XB1.2.1 0x829EBC98 PC1.2 0x009E9140 PC1.1 0x009B6DA0 PC1.0 0x009A8D00 XB1.0 ?.
// DEST PC1.2.1 0x00A1E5F0 XB1.2.1 0x82A1B240 PC1.2 0x00A1E310 PC1.1 0x009F3C20 PC1.0 0x009E25A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F68 XB1.2.1 ? PC1.2 0x00B36F68 PC1.1 0x00AF6430 PC1.0 0x00ADD5B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.25f);
// INIT PC1.2.1 0x009E9450 XB1.2.1 0x829EBCD8 PC1.2 0x009E9170 PC1.1 0x009B6DC0 PC1.0 0x009A8D20 XB1.0 ?.
// DEST PC1.2.1 0x00A1E600 XB1.2.1 0x82A1B250 PC1.2 0x00A1E320 PC1.1 0x009F3C30 PC1.0 0x009E25B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F70 XB1.2.1 0x82A71F3C PC1.2 0x00B36F70 PC1.1 0x00AF6038 PC1.0 0x00ADD1C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
// INIT PC1.2.1 0x009E9480 XB1.2.1 0x829EBD18 PC1.2 0x009E91A0 PC1.1 0x009B6DE0 PC1.0 0x009A8D40 XB1.0 ?.
// DEST PC1.2.1 0x00A1E610 XB1.2.1 0x82A1B260 PC1.2 0x00A1E330 PC1.1 0x009F3C40 PC1.0 0x009E25C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F78 XB1.2.1 ? PC1.2 0x00B36F78 PC1.1 0x00AF614C PC1.0 0x00ADD2D4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
// INIT PC1.2.1 0x009E94B0 XB1.2.1 0x829EBD58 PC1.2 0x009E91D0 PC1.1 0x009B6E00 PC1.0 0x009A8D60 XB1.0 ?.
// DEST PC1.2.1 0x00A1E620 XB1.2.1 0x82A1B270 PC1.2 0x00A1E340 PC1.1 0x009F3C50 PC1.0 0x009E25D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F80 XB1.2.1 ? PC1.2 0x00B36F80 PC1.1 0x00AF662C PC1.0 0x00ADD7B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);
// INIT PC1.2.1 0x009E94E0 XB1.2.1 0x829EBD98 PC1.2 0x009E9200 PC1.1 0x009B6E20 PC1.0 0x009A8D80 XB1.0 ?.
// DEST PC1.2.1 0x00A1E630 XB1.2.1 0x82A1B280 PC1.2 0x00A1E350 PC1.1 0x009F3C60 PC1.0 0x009E25E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F88 XB1.2.1 ? PC1.2 0x00B36F88 PC1.1 0x00AF612C PC1.0 0x00ADD2B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);
// INIT PC1.2.1 0x009E9510 XB1.2.1 0x829EBDD8 PC1.2 0x009E9230 PC1.1 0x009B6E40 PC1.0 0x009A8DA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E640 XB1.2.1 0x82A1B290 PC1.2 0x00A1E360 PC1.1 0x009F3C70 PC1.0 0x009E25F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F90 XB1.2.1 ? PC1.2 0x00B36F90 PC1.1 0x00AF6408 PC1.0 0x00ADD590 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);
// INIT PC1.2.1 0x009E9540 XB1.2.1 0x829EBE18 PC1.2 0x009E9260 PC1.1 0x009B6E60 PC1.0 0x009A8DC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E650 XB1.2.1 0x82A1B2A0 PC1.2 0x00A1E370 PC1.1 0x009F3C80 PC1.0 0x009E2600 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36F98 XB1.2.1 ? PC1.2 0x00B36F98 PC1.1 0x00AF62A8 PC1.0 0x00ADD430 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", -3.0f);
// INIT PC1.2.1 0x009E9570 XB1.2.1 0x829EBE58 PC1.2 0x009E9290 PC1.1 0x009B6E80 PC1.0 0x009A8DE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E660 XB1.2.1 0x82A1B2B0 PC1.2 0x00A1E380 PC1.1 0x009F3C90 PC1.0 0x009E2610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FA0 XB1.2.1 ? PC1.2 0x00B36FA0 PC1.1 0x00AF6104 PC1.0 0x00ADD28C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);
// INIT PC1.2.1 0x009E95A0 XB1.2.1 0x829EBE98 PC1.2 0x009E92C0 PC1.1 0x009B6EA0 PC1.0 0x009A8E00 XB1.0 ?.
// DEST PC1.2.1 0x00A1E670 XB1.2.1 0x82A1B2C0 PC1.2 0x00A1E390 PC1.1 0x009F3CA0 PC1.0 0x009E2620 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FA8 XB1.2.1 ? PC1.2 0x00B36FA8 PC1.1 0x00AF64A0 PC1.0 0x00ADD628 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);
// INIT PC1.2.1 0x009E95D0 XB1.2.1 0x829EBED8 PC1.2 0x009E92F0 PC1.1 0x009B6EC0 PC1.0 0x009A8E20 XB1.0 ?.
// DEST PC1.2.1 0x00A1E680 XB1.2.1 0x82A1B2D0 PC1.2 0x00A1E3A0 PC1.1 0x009F3CB0 PC1.0 0x009E2630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FB0 XB1.2.1 ? PC1.2 0x00B36FB0 PC1.1 0x00AF6050 PC1.0 0x00ADD1D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);
// INIT PC1.2.1 0x009E9600 XB1.2.1 0x829EBF18 PC1.2 0x009E9320 PC1.1 0x009B6EE0 PC1.0 0x009A8E40 XB1.0 ?.
// DEST PC1.2.1 0x00A1E690 XB1.2.1 0x82A1B2E0 PC1.2 0x00A1E3B0 PC1.1 0x009F3CC0 PC1.0 0x009E2640 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FB8 XB1.2.1 ? PC1.2 0x00B36FB8 PC1.1 0x00AF65A0 PC1.0 0x00ADD728 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 5e+01f);
// INIT PC1.2.1 0x009E9630 XB1.2.1 0x829EBF58 PC1.2 0x009E9350 PC1.1 0x009B6F00 PC1.0 0x009A8E60 XB1.0 ?.
// DEST PC1.2.1 0x00A1E6A0 XB1.2.1 0x82A1B2F0 PC1.2 0x00A1E3C0 PC1.1 0x009F3CD0 PC1.0 0x009E2650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FC0 XB1.2.1 ? PC1.2 0x00B36FC0 PC1.1 0x00AF65C0 PC1.0 0x00ADD748 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 1e+01f);
// INIT PC1.2.1 0x009E9660 XB1.2.1 0x829EBF98 PC1.2 0x009E9380 PC1.1 0x009B6F20 PC1.0 0x009A8E80 XB1.0 ?.
// DEST PC1.2.1 0x00A1E6B0 XB1.2.1 0x82A1B300 PC1.2 0x00A1E3D0 PC1.1 0x009F3CE0 PC1.0 0x009E2660 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FC8 XB1.2.1 ? PC1.2 0x00B36FC8 PC1.1 0x00AF65F4 PC1.0 0x00ADD77C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);
// INIT PC1.2.1 0x009E9690 XB1.2.1 0x829EBFD8 PC1.2 0x009E93B0 PC1.1 0x009B6F40 PC1.0 0x009A8EA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E6C0 XB1.2.1 0x82A1B310 PC1.2 0x00A1E3E0 PC1.1 0x009F3CF0 PC1.0 0x009E2670 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FD0 XB1.2.1 ? PC1.2 0x00B36FD0 PC1.1 0x00AF617C PC1.0 0x00ADD304 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);
// INIT PC1.2.1 0x009E96C0 XB1.2.1 0x829EC018 PC1.2 0x009E93E0 PC1.1 0x009B6F60 PC1.0 0x009A8EC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E6D0 XB1.2.1 0x82A1B320 PC1.2 0x00A1E3F0 PC1.1 0x009F3D00 PC1.0 0x009E2680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FD8 XB1.2.1 ? PC1.2 0x00B36FD8 PC1.1 0x00AF6348 PC1.0 0x00ADD4D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueAttackWeaponBase("fFatigueAttackWeaponBase", 8.0f);
// INIT PC1.2.1 0x009E96F0 XB1.2.1 0x829EC058 PC1.2 0x009E9410 PC1.1 0x009B6F80 PC1.0 0x009A8EE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E6E0 XB1.2.1 0x82A1B330 PC1.2 0x00A1E400 PC1.1 0x009F3D10 PC1.0 0x009E2690 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FE0 XB1.2.1 ? PC1.2 0x00B36FE0 PC1.1 0x00AF61D8 PC1.0 0x00ADD360 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueAttackWeaponMult("fFatigueAttackWeaponMult", 0.1f);
// INIT PC1.2.1 0x009E9720 XB1.2.1 0x829EC098 PC1.2 0x009E9440 PC1.1 0x009B6FA0 PC1.0 0x009A8F00 XB1.0 ?.
// DEST PC1.2.1 0x00A1E6F0 XB1.2.1 0x82A1B340 PC1.2 0x00A1E410 PC1.1 0x009F3D20 PC1.0 0x009E26A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FE8 XB1.2.1 ? PC1.2 0x00B36FE8 PC1.1 0x00AF6460 PC1.0 0x00ADD5E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPowerAttackFatiguePenalty("fPowerAttackFatiguePenalty", 5.0f);
// INIT PC1.2.1 0x009E9750 XB1.2.1 0x829EC0D8 PC1.2 0x009E9470 PC1.1 0x009B6FC0 PC1.0 0x009A8F20 XB1.0 ?.
// DEST PC1.2.1 0x00A1E700 XB1.2.1 0x82A1B350 PC1.2 0x00A1E420 PC1.1 0x009F3D30 PC1.0 0x009E26B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FF0 XB1.2.1 ? PC1.2 0x00B36FF0 PC1.1 0x00AF6068 PC1.0 0x00ADD1F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueBlockBase("fFatigueBlockBase", 0.0f);
// INIT PC1.2.1 0x009E9780 XB1.2.1 0x829EC118 PC1.2 0x009E94A0 PC1.1 0x009B6FE0 PC1.0 0x009A8F40 XB1.0 ?.
// DEST PC1.2.1 0x00A1E710 XB1.2.1 0x82A1B360 PC1.2 0x00A1E430 PC1.1 0x009F3D40 PC1.0 0x009E26C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36FF8 XB1.2.1 ? PC1.2 0x00B36FF8 PC1.1 0x00AF6198 PC1.0 0x00ADD320 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueBlockMult("fFatigueBlockMult", 1.0f);
// INIT PC1.2.1 0x009E97B0 XB1.2.1 0x829EC158 PC1.2 0x009E94D0 PC1.1 0x009B7000 PC1.0 0x009A8F60 XB1.0 ?.
// DEST PC1.2.1 0x00A1E720 XB1.2.1 0x82A1B370 PC1.2 0x00A1E440 PC1.1 0x009F3D50 PC1.0 0x009E26D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37000 XB1.2.1 ? PC1.2 0x00B37000 PC1.1 0x00AF6018 PC1.0 0x00ADD1A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueBlockSkillBase("fFatigueBlockSkillBase", 5.0f);
// INIT PC1.2.1 0x009E97E0 XB1.2.1 0x829EC198 PC1.2 0x009E9500 PC1.1 0x009B7020 PC1.0 0x009A8F80 XB1.0 ?.
// DEST PC1.2.1 0x00A1E730 XB1.2.1 0x82A1B380 PC1.2 0x00A1E450 PC1.1 0x009F3D60 PC1.0 0x009E26E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37008 XB1.2.1 ? PC1.2 0x00B37008 PC1.1 0x00AF6634 PC1.0 0x00ADD7BC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFatigueBlockSkillMult("fFatigueBlockSkillMult", -0.04f);
// INIT PC1.2.1 0x009E9810 XB1.2.1 0x829EC1D8 PC1.2 0x009E9530 PC1.1 0x009B7040 PC1.0 0x009A8FA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E740 XB1.2.1 0x82A1B390 PC1.2 0x00A1E460 PC1.1 0x009F3D70 PC1.0 0x009E26F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37010 XB1.2.1 ? PC1.2 0x00B37010 PC1.1 0x00AF64F8 PC1.0 0x00ADD680 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMarksmanFatigueBurnPerSecond("fMarksmanFatigueBurnPerSecond", 15.0f);
// INIT PC1.2.1 0x009E9840 XB1.2.1 0x829EC218 PC1.2 0x009E9560 PC1.1 0x009B7060 PC1.0 0x009A8FC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E750 XB1.2.1 0x82A1B3A0 PC1.2 0x00A1E470 PC1.1 0x009F3D80 PC1.0 0x009E2700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37018 XB1.2.1 ? PC1.2 0x00B37018 PC1.1 0x00AF6114 PC1.0 0x00ADD29C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMarksmanFatigueBurnPerSecondSkill("iMarksmanFatigueBurnPerSecondSkill", 20);
// INIT PC1.2.1 0x009E9860 XB1.2.1 0x829EC258 PC1.2 0x009E9580 PC1.1 0x009B7080 PC1.0 0x009A8FE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E760 XB1.2.1 0x82A1B3B0 PC1.2 0x00A1E480 PC1.1 0x009F3D90 PC1.0 0x009E2710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37020 XB1.2.1 ? PC1.2 0x00B37020 PC1.1 0x00AF63F8 PC1.0 0x00ADD580 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMarksmanFatigueBurnPerShot("fMarksmanFatigueBurnPerShot", 5.0f);
// INIT PC1.2.1 0x009E9890 XB1.2.1 0x829EC298 PC1.2 0x009E95B0 PC1.1 0x009B70A0 PC1.0 0x009A9000 XB1.0 ?.
// DEST PC1.2.1 0x00A1E770 XB1.2.1 0x82A1B3C0 PC1.2 0x00A1E490 PC1.1 0x009F3DA0 PC1.0 0x009E2720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37028 XB1.2.1 ? PC1.2 0x00B37028 PC1.1 0x00AF6008 PC1.0 0x00ADD190 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2e+03f);
// INIT PC1.2.1 0x009E98C0 XB1.2.1 0x829EC2D8 PC1.2 0x009E95E0 PC1.1 0x009B70C0 PC1.0 0x009A9020 XB1.0 ?.
// DEST PC1.2.1 0x00A1E780 XB1.2.1 0x82A1B3D0 PC1.2 0x00A1E4A0 PC1.1 0x009F3DB0 PC1.0 0x009E2730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37030 XB1.2.1 ? PC1.2 0x00B37030 PC1.1 0x00AF620C PC1.0 0x00ADD394 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 3e+02f);
// INIT PC1.2.1 0x009E98F0 XB1.2.1 0x829EC318 PC1.2 0x009E9610 PC1.1 0x009B70E0 PC1.0 0x009A9040 XB1.0 ?.
// DEST PC1.2.1 0x00A1E790 XB1.2.1 0x82A1B3E0 PC1.2 0x00A1E4B0 PC1.1 0x009F3DC0 PC1.0 0x009E2740 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37038 XB1.2.1 ? PC1.2 0x00B37038 PC1.1 0x00AF6480 PC1.0 0x00ADD608 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 1e+01f);
// INIT PC1.2.1 0x009E9920 XB1.2.1 0x829EC358 PC1.2 0x009E9640 PC1.1 0x009B7100 PC1.0 0x009A9060 XB1.0 ?.
// DEST PC1.2.1 0x00A1E7A0 XB1.2.1 0x82A1B3F0 PC1.2 0x00A1E4C0 PC1.1 0x009F3DD0 PC1.0 0x009E2750 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37040 XB1.2.1 ? PC1.2 0x00B37040 PC1.1 0x00AF60C4 PC1.0 0x00ADD24C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1.5e+03f);
// INIT PC1.2.1 0x009E9950 XB1.2.1 0x829EC398 PC1.2 0x009E9670 PC1.1 0x009B7120 PC1.0 0x009A9080 XB1.0 ?.
// DEST PC1.2.1 0x00A1E7B0 XB1.2.1 0x82A1B400 PC1.2 0x00A1E4D0 PC1.1 0x009F3DE0 PC1.0 0x009E2760 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37048 XB1.2.1 ? PC1.2 0x00B37048 PC1.1 0x00AF6164 PC1.0 0x00ADD2EC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowAgeMax("fArrowAgeMax", 9e+01f);
// INIT PC1.2.1 0x009E9980 XB1.2.1 0x829EC3D8 PC1.2 0x009E96A0 PC1.1 0x009B7140 PC1.0 0x009A90A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E7C0 XB1.2.1 0x82A1B410 PC1.2 0x00A1E4E0 PC1.1 0x009F3DF0 PC1.0 0x009E2770 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37050 XB1.2.1 ? PC1.2 0x00B37050 PC1.1 0x00AF62F0 PC1.0 0x00ADD478 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
// INIT PC1.2.1 0x009E99B0 XB1.2.1 0x829EC418 PC1.2 0x009E96D0 PC1.1 0x009B7160 PC1.0 0x009A90C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E7D0 XB1.2.1 0x82A1B420 PC1.2 0x00A1E4F0 PC1.1 0x009F3E00 PC1.0 0x009E2780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37058 XB1.2.1 ? PC1.2 0x00B37058 PC1.1 0x00AF6458 PC1.0 0x00ADD5E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
// INIT PC1.2.1 0x009E99E0 XB1.2.1 0x829EC458 PC1.2 0x009E9700 PC1.1 0x009B7180 PC1.0 0x009A90E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E7E0 XB1.2.1 0x82A1B430 PC1.2 0x00A1E500 PC1.1 0x009F3E10 PC1.0 0x009E2790 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37060 XB1.2.1 ? PC1.2 0x00B37060 PC1.1 0x00AF63E0 PC1.0 0x00ADD568 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
// INIT PC1.2.1 0x009E9A10 XB1.2.1 0x829EC498 PC1.2 0x009E9730 PC1.1 0x009B71A0 PC1.0 0x009A9100 XB1.0 ?.
// DEST PC1.2.1 0x00A1E7F0 XB1.2.1 0x82A1B440 PC1.2 0x00A1E510 PC1.1 0x009F3E20 PC1.0 0x009E27A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37068 XB1.2.1 ? PC1.2 0x00B37068 PC1.1 0x00AF6070 PC1.0 0x00ADD1F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
// INIT PC1.2.1 0x009E9A40 XB1.2.1 0x829EC4D8 PC1.2 0x009E9760 PC1.1 0x009B71C0 PC1.0 0x009A9120 XB1.0 ?.
// DEST PC1.2.1 0x00A1E800 XB1.2.1 0x82A1B450 PC1.2 0x00A1E520 PC1.1 0x009F3E30 PC1.0 0x009E27B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37070 XB1.2.1 ? PC1.2 0x00B37070 PC1.1 0x00AF65FC PC1.0 0x00ADD784 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
// INIT PC1.2.1 0x009E9A70 XB1.2.1 0x829EC518 PC1.2 0x009E9790 PC1.1 0x009B71E0 PC1.0 0x009A9140 XB1.0 ?.
// DEST PC1.2.1 0x00A1E810 XB1.2.1 0x82A1B460 PC1.2 0x00A1E530 PC1.1 0x009F3E40 PC1.0 0x009E27C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37078 XB1.2.1 ? PC1.2 0x00B37078 PC1.1 0x00AF6060 PC1.0 0x00ADD1E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
// INIT PC1.2.1 0x009E9AA0 XB1.2.1 0x829EC558 PC1.2 0x009E97C0 PC1.1 0x009B7200 PC1.0 0x009A9160 XB1.0 ?.
// DEST PC1.2.1 0x00A1E820 XB1.2.1 0x82A1B470 PC1.2 0x00A1E540 PC1.1 0x009F3E50 PC1.0 0x009E27D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37080 XB1.2.1 ? PC1.2 0x00B37080 PC1.1 0x00AF62D0 PC1.0 0x00ADD458 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowBowTimerBase("fArrowBowTimerBase", 0.25f);
// INIT PC1.2.1 0x009E9AD0 XB1.2.1 0x829EC598 PC1.2 0x009E97F0 PC1.1 0x009B7220 PC1.0 0x009A9180 XB1.0 ?.
// DEST PC1.2.1 0x00A1E830 XB1.2.1 0x82A1B480 PC1.2 0x00A1E550 PC1.1 0x009F3E60 PC1.0 0x009E27E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37088 XB1.2.1 ? PC1.2 0x00B37088 PC1.1 0x00AF657C PC1.0 0x00ADD704 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowBowTimerMult("fArrowBowTimerMult", 0.4f);
// INIT PC1.2.1 0x009E9B00 XB1.2.1 0x829EC5D8 PC1.2 0x009E9820 PC1.1 0x009B7240 PC1.0 0x009A91A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E840 XB1.2.1 0x82A1B490 PC1.2 0x00A1E560 PC1.1 0x009F3E70 PC1.0 0x009E27F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37090 XB1.2.1 ? PC1.2 0x00B37090 PC1.1 0x00AF6410 PC1.0 0x00ADD598 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowWeakSpeed("fArrowWeakSpeed", 0.01f);
// INIT PC1.2.1 0x009E9B30 XB1.2.1 0x829EC618 PC1.2 0x009E9850 PC1.1 0x009B7260 PC1.0 0x009A91C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E850 XB1.2.1 0x82A1B4A0 PC1.2 0x00A1E570 PC1.1 0x009F3E80 PC1.0 0x009E2800 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37098 XB1.2.1 ? PC1.2 0x00B37098 PC1.1 0x00AF6674 PC1.0 0x00ADD7FC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
// INIT PC1.2.1 0x009E9B60 XB1.2.1 0x829EC658 PC1.2 0x009E9880 PC1.1 0x009B7280 PC1.0 0x009A91E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E860 XB1.2.1 0x82A1B4B0 PC1.2 0x00A1E580 PC1.1 0x009F3E90 PC1.0 0x009E2810 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370A0 XB1.2.1 ? PC1.2 0x00B370A0 PC1.1 0x00AF6510 PC1.0 0x00ADD698 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowFOVZoom("fArrowFOVZoom", 3e+01f);
// INIT PC1.2.1 0x009E9B90 XB1.2.1 0x829EC698 PC1.2 0x009E98B0 PC1.1 0x009B72A0 PC1.0 0x009A9200 XB1.0 ?.
// DEST PC1.2.1 0x00A1E870 XB1.2.1 0x82A1B4C0 PC1.2 0x00A1E590 PC1.1 0x009F3EA0 PC1.0 0x009E2820 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370A8 XB1.2.1 ? PC1.2 0x00B370A8 PC1.1 0x00AF60A8 PC1.0 0x00ADD230 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowFOVTimeChange("fArrowFOVTimeChange", 0.25f);
// INIT PC1.2.1 0x009E9BC0 XB1.2.1 0x829EC6D8 PC1.2 0x009E98E0 PC1.1 0x009B72C0 PC1.0 0x009A9220 XB1.0 ?.
// DEST PC1.2.1 0x00A1E880 XB1.2.1 0x82A1B4D0 PC1.2 0x00A1E5A0 PC1.1 0x009F3EB0 PC1.0 0x009E2830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370B0 XB1.2.1 ? PC1.2 0x00B370B0 PC1.1 0x00AF6314 PC1.0 0x00ADD49C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowFOVTimeStart("fArrowFOVTimeStart", 2.75f);
// INIT PC1.2.1 0x009E9BF0 XB1.2.1 0x829EC718 PC1.2 0x009E9910 PC1.1 0x009B72E0 PC1.0 0x009A9240 XB1.0 ?.
// DEST PC1.2.1 0x00A1E890 XB1.2.1 0x82A1B4E0 PC1.2 0x00A1E5B0 PC1.1 0x009F3EC0 PC1.0 0x009E2840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370B8 XB1.2.1 ? PC1.2 0x00B370B8 PC1.1 0x00AF6020 PC1.0 0x00ADD1A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);
// INIT PC1.2.1 0x009E9C20 XB1.2.1 0x829EC758 PC1.2 0x009E9940 PC1.1 0x009B7300 PC1.0 0x009A9260 XB1.0 ?.
// DEST PC1.2.1 0x00A1E8A0 XB1.2.1 0x82A1B4F0 PC1.2 0x00A1E5C0 PC1.1 0x009F3ED0 PC1.0 0x009E2850 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370C0 XB1.2.1 ? PC1.2 0x00B370C0 PC1.1 0x00AF61E8 PC1.0 0x00ADD370 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);
// INIT PC1.2.1 0x009E9C40 XB1.2.1 0x829EC798 PC1.2 0x009E9960 PC1.1 0x009B7320 PC1.0 0x009A9280 XB1.0 ?.
// DEST PC1.2.1 0x00A1E8B0 XB1.2.1 0x82A1B500 PC1.2 0x00A1E5D0 PC1.1 0x009F3EE0 PC1.0 0x009E2860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370C8 XB1.2.1 ? PC1.2 0x00B370C8 PC1.1 0x00AF6694 PC1.0 0x00ADD81C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);
// INIT PC1.2.1 0x009E9C60 XB1.2.1 0x829EC7D8 PC1.2 0x009E9980 PC1.1 0x009B7340 PC1.0 0x009A92A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E8C0 XB1.2.1 0x82A1B510 PC1.2 0x00A1E5E0 PC1.1 0x009F3EF0 PC1.0 0x009E2870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370D0 XB1.2.1 ? PC1.2 0x00B370D0 PC1.1 0x00AF6518 PC1.0 0x00ADD6A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iArrowMaxRefCount("iArrowMaxRefCount", 15);
// INIT PC1.2.1 0x009E9C80 XB1.2.1 0x829EC818 PC1.2 0x009E99A0 PC1.1 0x009B7360 PC1.0 0x009A92C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E8D0 XB1.2.1 0x82A1B520 PC1.2 0x00A1E5F0 PC1.1 0x009F3F00 PC1.0 0x009E2880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370D8 XB1.2.1 ? PC1.2 0x00B370D8 PC1.1 0x00AF6468 PC1.0 0x00ADD5F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
// INIT PC1.2.1 0x009E9CB0 XB1.2.1 0x829EC858 PC1.2 0x009E99D0 PC1.1 0x009B7380 PC1.0 0x009A92E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E8E0 XB1.2.1 0x82A1B530 PC1.2 0x00A1E600 PC1.1 0x009F3F10 PC1.0 0x009E2890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370E0 XB1.2.1 ? PC1.2 0x00B370E0 PC1.1 0x00AF631C PC1.0 0x00ADD4A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);
// INIT PC1.2.1 0x009E9CE0 XB1.2.1 0x829EC898 PC1.2 0x009E9A00 PC1.1 0x009B73A0 PC1.0 0x009A9300 XB1.0 ?.
// DEST PC1.2.1 0x00A1E8F0 XB1.2.1 0x82A1B540 PC1.2 0x00A1E610 PC1.1 0x009F3F20 PC1.0 0x009E28A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370E8 XB1.2.1 ? PC1.2 0x00B370E8 PC1.1 0x00AF616C PC1.0 0x00ADD2F4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);
// INIT PC1.2.1 0x009E9D10 XB1.2.1 0x829EC8D8 PC1.2 0x009E9A30 PC1.1 0x009B73C0 PC1.0 0x009A9320 XB1.0 ?.
// DEST PC1.2.1 0x00A1E900 XB1.2.1 0x82A1B550 PC1.2 0x00A1E620 PC1.1 0x009F3F30 PC1.0 0x009E28B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370F0 XB1.2.1 ? PC1.2 0x00B370F0 PC1.1 0x00AF65A8 PC1.0 0x00ADD730 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);
// INIT PC1.2.1 0x009E9D40 XB1.2.1 0x829EC918 PC1.2 0x009E9A60 PC1.1 0x009B73E0 PC1.0 0x009A9340 XB1.0 ?.
// DEST PC1.2.1 0x00A1E910 XB1.2.1 0x82A1B560 PC1.2 0x00A1E630 PC1.1 0x009F3F40 PC1.0 0x009E28C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B370F8 XB1.2.1 ? PC1.2 0x00B370F8 PC1.1 0x00AF60E8 PC1.0 0x00ADD270 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);
// INIT PC1.2.1 0x009E9D70 XB1.2.1 0x829EC958 PC1.2 0x009E9A90 PC1.1 0x009B7400 PC1.0 0x009A9360 XB1.0 ?.
// DEST PC1.2.1 0x00A1E920 XB1.2.1 0x82A1B570 PC1.2 0x00A1E640 PC1.1 0x009F3F50 PC1.0 0x009E28D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37100 XB1.2.1 ? PC1.2 0x00B37100 PC1.1 0x00AF63F0 PC1.0 0x00ADD578 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);
// INIT PC1.2.1 0x009E9DA0 XB1.2.1 0x829EC998 PC1.2 0x009E9AC0 PC1.1 0x009B7420 PC1.0 0x009A9380 XB1.0 ?.
// DEST PC1.2.1 0x00A1E930 XB1.2.1 0x82A1B580 PC1.2 0x00A1E650 PC1.1 0x009F3F60 PC1.0 0x009E28E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37108 XB1.2.1 ? PC1.2 0x00B37108 PC1.1 0x00AF63E8 PC1.0 0x00ADD570 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);
// INIT PC1.2.1 0x009E9DD0 XB1.2.1 0x829EC9D8 PC1.2 0x009E9AF0 PC1.1 0x009B7440 PC1.0 0x009A93A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E940 XB1.2.1 0x82A1B590 PC1.2 0x00A1E660 PC1.1 0x009F3F70 PC1.0 0x009E28F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37110 XB1.2.1 ? PC1.2 0x00B37110 PC1.1 0x00AF6204 PC1.0 0x00ADD38C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1e+03f);
// INIT PC1.2.1 0x009E9E00 XB1.2.1 0x829ECA18 PC1.2 0x009E9B20 PC1.1 0x009B7460 PC1.0 0x009A93C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E950 XB1.2.1 0x82A1B5A0 PC1.2 0x00A1E670 PC1.1 0x009F3F80 PC1.0 0x009E2900 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37118 XB1.2.1 ? PC1.2 0x00B37118 PC1.1 0x00AF6378 PC1.0 0x00ADD500 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2e+03f);
// INIT PC1.2.1 0x009E9E30 XB1.2.1 0x829ECA58 PC1.2 0x009E9B50 PC1.1 0x009B7480 PC1.0 0x009A93E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E960 XB1.2.1 0x82A1B5B0 PC1.2 0x00A1E680 PC1.1 0x009F3F90 PC1.0 0x009E2910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37120 XB1.2.1 ? PC1.2 0x00B37120 PC1.1 0x00AF61A0 PC1.0 0x00ADD328 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 2.5f);
// INIT PC1.2.1 0x009E9E60 XB1.2.1 0x829E2870 PC1.2 0x009E9B80 PC1.1 0x009B74A0 PC1.0 0x009A9400 XB1.0 ?.
// DEST PC1.2.1 0x00A1E970 XB1.2.1 0x82A18B08 PC1.2 0x00A1E690 PC1.1 0x009F3FA0 PC1.0 0x009E2920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37128 XB1.2.1 0x82AF1F24 PC1.2 0x00B37128 PC1.1 0x00AF6324 PC1.0 0x00ADD4AC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 3e+01f);
// INIT PC1.2.1 0x009E9E90 XB1.2.1 0x829ECAD8 PC1.2 0x009E9BB0 PC1.1 0x009B74C0 PC1.0 0x009A9420 XB1.0 ?.
// DEST PC1.2.1 0x00A1E980 XB1.2.1 0x82A1B5D0 PC1.2 0x00A1E6A0 PC1.1 0x009F3FB0 PC1.0 0x009E2930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37130 XB1.2.1 ? PC1.2 0x00B37130 PC1.1 0x00AF660C PC1.0 0x00ADD794 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 1e+02f);
// INIT PC1.2.1 0x009E9EC0 XB1.2.1 0x829ECB18 PC1.2 0x009E9BE0 PC1.1 0x009B74E0 PC1.0 0x009A9440 XB1.0 ?.
// DEST PC1.2.1 0x00A1E990 XB1.2.1 0x82A1B5E0 PC1.2 0x00A1E6B0 PC1.1 0x009F3FC0 PC1.0 0x009E2940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37138 XB1.2.1 ? PC1.2 0x00B37138 PC1.1 0x00AF6548 PC1.0 0x00ADD6D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 15.0f);
// INIT PC1.2.1 0x009E9EF0 XB1.2.1 0x829ECB58 PC1.2 0x009E9C10 PC1.1 0x009B7500 PC1.0 0x009A9460 XB1.0 ?.
// DEST PC1.2.1 0x00A1E9A0 XB1.2.1 0x82A1B5F0 PC1.2 0x00A1E6C0 PC1.1 0x009F3FD0 PC1.0 0x009E2950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37140 XB1.2.1 ? PC1.2 0x00B37140 PC1.1 0x00AF60F0 PC1.0 0x00ADD278 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 7.5f);
// INIT PC1.2.1 0x009E9F20 XB1.2.1 0x829ECB98 PC1.2 0x009E9C40 PC1.1 0x009B7520 PC1.0 0x009A9480 XB1.0 ?.
// DEST PC1.2.1 0x00A1E9B0 XB1.2.1 0x82A1B600 PC1.2 0x00A1E6D0 PC1.1 0x009F3FE0 PC1.0 0x009E2960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37148 XB1.2.1 ? PC1.2 0x00B37148 PC1.1 0x00AF6254 PC1.0 0x00ADD3DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
// INIT PC1.2.1 0x009E9F50 XB1.2.1 0x829ECBD8 PC1.2 0x009E9C70 PC1.1 0x009B7540 PC1.0 0x009A94A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E9C0 XB1.2.1 0x82A1B610 PC1.2 0x00A1E6E0 PC1.1 0x009F3FF0 PC1.0 0x009E2970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37150 XB1.2.1 ? PC1.2 0x00B37150 PC1.1 0x00AF615C PC1.0 0x00ADD2E4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleStone("sHitParticleStone", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009E9F70 XB1.2.1 0x829ECC18 PC1.2 0x009E9C90 PC1.1 0x009B7560 PC1.0 0x009A94C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E9D0 XB1.2.1 0x82A1B620 PC1.2 0x00A1E6F0 PC1.1 0x009F4000 PC1.0 0x009E2980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37158 XB1.2.1 ? PC1.2 0x00B37158 PC1.1 0x00AF6078 PC1.0 0x00ADD200 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleCloth("sHitParticleCloth", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009E9F90 XB1.2.1 0x829ECC58 PC1.2 0x009E9CB0 PC1.1 0x009B7580 PC1.0 0x009A94E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1E9E0 XB1.2.1 0x82A1B630 PC1.2 0x00A1E700 PC1.1 0x009F4010 PC1.0 0x009E2990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37160 XB1.2.1 ? PC1.2 0x00B37160 PC1.1 0x00AF6604 PC1.0 0x00ADD78C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleDirt("sHitParticleDirt", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009E9FB0 XB1.2.1 0x829ECC98 PC1.2 0x009E9CD0 PC1.1 0x009B75A0 PC1.0 0x009A9500 XB1.0 ?.
// DEST PC1.2.1 0x00A1E9F0 XB1.2.1 0x82A1B640 PC1.2 0x00A1E710 PC1.1 0x009F4020 PC1.0 0x009E29A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37168 XB1.2.1 ? PC1.2 0x00B37168 PC1.1 0x00AF6368 PC1.0 0x00ADD4F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleGlass("sHitParticleGlass", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009E9FD0 XB1.2.1 0x829ECCD8 PC1.2 0x009E9CF0 PC1.1 0x009B75C0 PC1.0 0x009A9520 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA00 XB1.2.1 0x82A1B650 PC1.2 0x00A1E720 PC1.1 0x009F4030 PC1.0 0x009E29B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37170 XB1.2.1 ? PC1.2 0x00B37170 PC1.1 0x00AF64B0 PC1.0 0x00ADD638 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleGrass("sHitParticleGrass", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009E9FF0 XB1.2.1 0x829ECD18 PC1.2 0x009E9D10 PC1.1 0x009B75E0 PC1.0 0x009A9540 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA10 XB1.2.1 0x82A1B660 PC1.2 0x00A1E730 PC1.1 0x009F4040 PC1.0 0x009E29C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37178 XB1.2.1 ? PC1.2 0x00B37178 PC1.1 0x00AF60FC PC1.0 0x00ADD284 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleMetal("sHitParticleMetal", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA010 XB1.2.1 0x829ECD58 PC1.2 0x009E9D30 PC1.1 0x009B7600 PC1.0 0x009A9560 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA20 XB1.2.1 0x82A1B670 PC1.2 0x00A1E740 PC1.1 0x009F4050 PC1.0 0x009E29D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37180 XB1.2.1 ? PC1.2 0x00B37180 PC1.1 0x00AF6488 PC1.0 0x00ADD610 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleOrganic("sHitParticleOrganic", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA030 XB1.2.1 0x829ECD98 PC1.2 0x009E9D50 PC1.1 0x009B7620 PC1.0 0x009A9580 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA30 XB1.2.1 0x82A1B680 PC1.2 0x00A1E750 PC1.1 0x009F4060 PC1.0 0x009E29E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37188 XB1.2.1 ? PC1.2 0x00B37188 PC1.1 0x00AF65B0 PC1.0 0x00ADD738 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleSkin("sHitParticleSkin", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA050 XB1.2.1 0x829ECDD8 PC1.2 0x009E9D70 PC1.1 0x009B7640 PC1.0 0x009A95A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA40 XB1.2.1 0x82A1B690 PC1.2 0x00A1E760 PC1.1 0x009F4070 PC1.0 0x009E29F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37190 XB1.2.1 ? PC1.2 0x00B37190 PC1.1 0x00AF61F0 PC1.0 0x00ADD378 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleWater("sHitParticleWater", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA070 XB1.2.1 0x829ECE18 PC1.2 0x009E9D90 PC1.1 0x009B7660 PC1.0 0x009A95C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA50 XB1.2.1 0x82A1B6A0 PC1.2 0x00A1E770 PC1.1 0x009F4080 PC1.0 0x009E2A00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37198 XB1.2.1 ? PC1.2 0x00B37198 PC1.1 0x00AF6684 PC1.0 0x00ADD80C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleWood("sHitParticleWood", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA090 XB1.2.1 0x829ECE58 PC1.2 0x009E9DB0 PC1.1 0x009B7680 PC1.0 0x009A95E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA60 XB1.2.1 0x82A1B6B0 PC1.2 0x00A1E780 PC1.1 0x009F4090 PC1.0 0x009E2A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371A0 XB1.2.1 ? PC1.2 0x00B371A0 PC1.1 0x00AF6058 PC1.0 0x00ADD1E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleChain("sHitParticleChain", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA0B0 XB1.2.1 0x829ECE98 PC1.2 0x009E9DD0 PC1.1 0x009B76A0 PC1.0 0x009A9600 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA70 XB1.2.1 0x82A1B6C0 PC1.2 0x00A1E790 PC1.1 0x009F40A0 PC1.0 0x009E2A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371A8 XB1.2.1 ? PC1.2 0x00B371A8 PC1.1 0x00AF6288 PC1.0 0x00ADD410 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHitParticleSnow("sHitParticleSnow", "Effects\\DustCloud.NIF");
// INIT PC1.2.1 0x009EA0D0 XB1.2.1 0x829ECED8 PC1.2 0x009E9DF0 PC1.1 0x009B76C0 PC1.0 0x009A9620 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA80 XB1.2.1 0x82A1B6D0 PC1.2 0x00A1E7A0 PC1.1 0x009F40B0 PC1.0 0x009E2A30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371B0 XB1.2.1 0x82A7217C PC1.2 0x00B371B0 PC1.1 0x00AF6278 PC1.0 0x00ADD400 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
// INIT PC1.2.1 0x009EA0F0 XB1.2.1 0x829ECF18 PC1.2 0x009E9E10 PC1.1 0x009B76E0 PC1.0 0x009A9640 XB1.0 ?.
// DEST PC1.2.1 0x00A1EA90 XB1.2.1 0x82A1B6E0 PC1.2 0x00A1E7B0 PC1.1 0x009F40C0 PC1.0 0x009E2A40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371B8 XB1.2.1 ? PC1.2 0x00B371B8 PC1.1 0x00AF656C PC1.0 0x00ADD6F4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloodParticleExtra1("sBloodParticleExtra1", "Effects\\lichBloodSpray.nif");
// INIT PC1.2.1 0x009EA110 XB1.2.1 0x829ECF58 PC1.2 0x009E9E30 PC1.1 0x009B7700 PC1.0 0x009A9660 XB1.0 ?.
// DEST PC1.2.1 0x00A1EAA0 XB1.2.1 0x82A1B6F0 PC1.2 0x00A1E7C0 PC1.1 0x009F40D0 PC1.0 0x009E2A50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371C0 XB1.2.1 ? PC1.2 0x00B371C0 PC1.1 0x00AF6244 PC1.0 0x00ADD3CC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloodParticleExtra2("sBloodParticleExtra2", "Effects\\skeletonBloodSpray.nif");
// INIT PC1.2.1 0x009EA130 XB1.2.1 0x829ECF98 PC1.2 0x009E9E50 PC1.1 0x009B7720 PC1.0 0x009A9680 XB1.0 ?.
// DEST PC1.2.1 0x00A1EAB0 XB1.2.1 0x82A1B700 PC1.2 0x00A1E7D0 PC1.1 0x009F40E0 PC1.0 0x009E2A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371C8 XB1.2.1 0x82A72194 PC1.2 0x00B371C8 PC1.1 0x00AF6120 PC1.0 0x00ADD2A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
// INIT PC1.2.1 0x009EA150 XB1.2.1 0x829ECFD8 PC1.2 0x009E9E70 PC1.1 0x009B7740 PC1.0 0x009A96A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EAC0 XB1.2.1 0x82A1B710 PC1.2 0x00A1E7E0 PC1.1 0x009F40F0 PC1.0 0x009E2A70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371D0 XB1.2.1 ? PC1.2 0x00B371D0 PC1.1 0x00AF669C PC1.0 0x00ADD824 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloodTextureExtra1("sBloodTextureExtra1", "Effects\\lichBloodDecal.dds");
// INIT PC1.2.1 0x009EA170 XB1.2.1 0x829ED018 PC1.2 0x009E9E90 PC1.1 0x009B7760 PC1.0 0x009A96C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EAD0 XB1.2.1 0x82A1B720 PC1.2 0x00A1E7F0 PC1.1 0x009F4100 PC1.0 0x009E2A80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371D8 XB1.2.1 ? PC1.2 0x00B371D8 PC1.1 0x00AF6418 PC1.0 0x00ADD5A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sBloodTextureExtra2("sBloodTextureExtra2", "Effects\\willothewispBloodDecal.dds");
// INIT PC1.2.1 0x009EA190 XB1.2.1 0x829ED058 PC1.2 0x009E9EB0 PC1.1 0x009B7780 PC1.0 0x009A96E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EAE0 XB1.2.1 0x82A1B730 PC1.2 0x00A1E800 PC1.1 0x009F4110 PC1.0 0x009E2A90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371E0 XB1.2.1 ? PC1.2 0x00B371E0 PC1.1 0x00AF6520 PC1.0 0x00ADD6A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);
// INIT PC1.2.1 0x009EA1C0 XB1.2.1 0x829ED098 PC1.2 0x009E9EE0 PC1.1 0x009B77A0 PC1.0 0x009A9700 XB1.0 ?.
// DEST PC1.2.1 0x00A1EAF0 XB1.2.1 0x82A1B740 PC1.2 0x00A1E810 PC1.1 0x009F4120 PC1.0 0x009E2AA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371E8 XB1.2.1 ? PC1.2 0x00B371E8 PC1.1 0x00AF6134 PC1.0 0x00ADD2BC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);
// INIT PC1.2.1 0x009EA1F0 XB1.2.1 0x829ED0D8 PC1.2 0x009E9F10 PC1.1 0x009B77C0 PC1.0 0x009A9720 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB00 XB1.2.1 0x82A1B750 PC1.2 0x00A1E820 PC1.1 0x009F4130 PC1.0 0x009E2AB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371F0 XB1.2.1 ? PC1.2 0x00B371F0 PC1.1 0x00AF60A0 PC1.0 0x00ADD228 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);
// INIT PC1.2.1 0x009EA220 XB1.2.1 0x829ED118 PC1.2 0x009E9F40 PC1.1 0x009B77E0 PC1.0 0x009A9740 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB10 XB1.2.1 0x82A1B760 PC1.2 0x00A1E830 PC1.1 0x009F4140 PC1.0 0x009E2AC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B371F8 XB1.2.1 ? PC1.2 0x00B371F8 PC1.1 0x00AF66AC PC1.0 0x00ADD834 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 5e+01f);
// INIT PC1.2.1 0x009EA250 XB1.2.1 0x829ED158 PC1.2 0x009E9F70 PC1.1 0x009B7800 PC1.0 0x009A9760 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB20 XB1.2.1 0x82A1B770 PC1.2 0x00A1E840 PC1.1 0x009F4150 PC1.0 0x009E2AD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37200 XB1.2.1 ? PC1.2 0x00B37200 PC1.1 0x00AF64B8 PC1.0 0x00ADD640 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);
// INIT PC1.2.1 0x009EA270 XB1.2.1 0x829ED198 PC1.2 0x009E9F90 PC1.1 0x009B7820 PC1.0 0x009A9780 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB30 XB1.2.1 0x82A1B780 PC1.2 0x00A1E850 PC1.1 0x009F4160 PC1.0 0x009E2AE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37208 XB1.2.1 ? PC1.2 0x00B37208 PC1.1 0x00AF65E4 PC1.0 0x00ADD76C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
// INIT PC1.2.1 0x009EA290 XB1.2.1 0x829ED1D8 PC1.2 0x009E9FB0 PC1.1 0x009B7840 PC1.0 0x009A97A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB40 XB1.2.1 0x82A1B790 PC1.2 0x00A1E860 PC1.1 0x009F4170 PC1.0 0x009E2AF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37210 XB1.2.1 0x82A721DC PC1.2 0x00B37210 PC1.1 0x00AF6174 PC1.0 0x00ADD2FC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);
// INIT PC1.2.1 0x009EA2B0 XB1.2.1 0x829ED218 PC1.2 0x009E9FD0 PC1.1 0x009B7860 PC1.0 0x009A97C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB50 XB1.2.1 0x82A1B7A0 PC1.2 0x00A1E870 PC1.1 0x009F4180 PC1.0 0x009E2B00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37218 XB1.2.1 ? PC1.2 0x00B37218 PC1.1 0x00AF65B8 PC1.0 0x00ADD740 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
// INIT PC1.2.1 0x009EA2E0 XB1.2.1 0x829ED258 PC1.2 0x009EA000 PC1.1 0x009B7880 PC1.0 0x009A97E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB60 XB1.2.1 0x82A1B7B0 PC1.2 0x00A1E880 PC1.1 0x009F4190 PC1.0 0x009E2B10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37220 XB1.2.1 ? PC1.2 0x00B37220 PC1.1 0x00AF6528 PC1.0 0x00ADD6B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
// INIT PC1.2.1 0x009EA310 XB1.2.1 0x829ED298 PC1.2 0x009EA030 PC1.1 0x009B78A0 PC1.0 0x009A9800 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB70 XB1.2.1 0x82A1B7C0 PC1.2 0x00A1E890 PC1.1 0x009F41A0 PC1.0 0x009E2B20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37228 XB1.2.1 0x82A721F4 PC1.2 0x00B37228 PC1.1 0x00AF6358 PC1.0 0x00ADD4E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);
// INIT PC1.2.1 0x009EA330 XB1.2.1 0x829ED2D8 PC1.2 0x009EA050 PC1.1 0x009B78C0 PC1.0 0x009A9820 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB80 XB1.2.1 0x82A1B7D0 PC1.2 0x00A1E8A0 PC1.1 0x009F41B0 PC1.0 0x009E2B30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37230 XB1.2.1 0x82A721FC PC1.2 0x00B37230 PC1.1 0x00AF6564 PC1.0 0x00ADD6EC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);
// INIT PC1.2.1 0x009EA350 XB1.2.1 0x829ED318 PC1.2 0x009EA070 PC1.1 0x009B78E0 PC1.0 0x009A9840 XB1.0 ?.
// DEST PC1.2.1 0x00A1EB90 XB1.2.1 0x82A1B7E0 PC1.2 0x00A1E8B0 PC1.1 0x009F41C0 PC1.0 0x009E2B40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37238 XB1.2.1 0x82A72204 PC1.2 0x00B37238 PC1.1 0x00AF6010 PC1.0 0x00ADD198 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);
// INIT PC1.2.1 0x009EA370 XB1.2.1 0x829ED358 PC1.2 0x009EA090 PC1.1 0x009B7900 PC1.0 0x009A9860 XB1.0 ?.
// DEST PC1.2.1 0x00A1EBA0 XB1.2.1 0x82A1B7F0 PC1.2 0x00A1E8C0 PC1.1 0x009F41D0 PC1.0 0x009E2B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37240 XB1.2.1 ? PC1.2 0x00B37240 PC1.1 0x00AF66A4 PC1.0 0x00ADD82C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);
// INIT PC1.2.1 0x009EA390 XB1.2.1 0x829ED398 PC1.2 0x009EA0B0 PC1.1 0x009B7920 PC1.0 0x009A9880 XB1.0 ?.
// DEST PC1.2.1 0x00A1EBB0 XB1.2.1 0x82A1B800 PC1.2 0x00A1E8D0 PC1.1 0x009F41E0 PC1.0 0x009E2B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37248 XB1.2.1 ? PC1.2 0x00B37248 PC1.1 0x00AF60BC PC1.0 0x00ADD244 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);
// INIT PC1.2.1 0x009EA3B0 XB1.2.1 0x829ED3D8 PC1.2 0x009EA0D0 PC1.1 0x009B7940 PC1.0 0x009A98A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EBC0 XB1.2.1 0x82A1B810 PC1.2 0x00A1E8E0 PC1.1 0x009F41F0 PC1.0 0x009E2B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37250 XB1.2.1 ? PC1.2 0x00B37250 PC1.1 0x00AF663C PC1.0 0x00ADD7C4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);
// INIT PC1.2.1 0x009EA3D0 XB1.2.1 0x829ED418 PC1.2 0x009EA0F0 PC1.1 0x009B7960 PC1.0 0x009A98C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EBD0 XB1.2.1 0x82A1B820 PC1.2 0x00A1E8F0 PC1.1 0x009F4200 PC1.0 0x009E2B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37258 XB1.2.1 ? PC1.2 0x00B37258 PC1.1 0x00AF64C0 PC1.0 0x00ADD648 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
// INIT PC1.2.1 0x009EA400 XB1.2.1 0x829ED458 PC1.2 0x009EA120 PC1.1 0x009B7980 PC1.0 0x009A98E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EBE0 XB1.2.1 0x82A1B830 PC1.2 0x00A1E900 PC1.1 0x009F4210 PC1.0 0x009E2B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37260 XB1.2.1 ? PC1.2 0x00B37260 PC1.1 0x00AF65C8 PC1.0 0x00ADD750 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);
// INIT PC1.2.1 0x009EA420 XB1.2.1 0x829ED498 PC1.2 0x009EA140 PC1.1 0x009B79A0 PC1.0 0x009A9900 XB1.0 ?.
// DEST PC1.2.1 0x00A1EBF0 XB1.2.1 0x82A1B840 PC1.2 0x00A1E910 PC1.1 0x009F4220 PC1.0 0x009E2BA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37268 XB1.2.1 ? PC1.2 0x00B37268 PC1.1 0x00AF60D0 PC1.0 0x00ADD258 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
// INIT PC1.2.1 0x009EA450 XB1.2.1 0x829ED4D8 PC1.2 0x009EA170 PC1.1 0x009B79C0 PC1.0 0x009A9920 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC00 XB1.2.1 0x82A1B850 PC1.2 0x00A1E920 PC1.1 0x009F4230 PC1.0 0x009E2BB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37270 XB1.2.1 ? PC1.2 0x00B37270 PC1.1 0x00AF62C0 PC1.0 0x00ADD448 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);
// INIT PC1.2.1 0x009EA470 XB1.2.1 0x829ED518 PC1.2 0x009EA190 PC1.1 0x009B79E0 PC1.0 0x009A9940 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC10 XB1.2.1 0x82A1B860 PC1.2 0x00A1E930 PC1.1 0x009F4240 PC1.0 0x009E2BC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37278 XB1.2.1 ? PC1.2 0x00B37278 PC1.1 0x00AF60D8 PC1.0 0x00ADD260 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
// INIT PC1.2.1 0x009EA4A0 XB1.2.1 0x829ED558 PC1.2 0x009EA1C0 PC1.1 0x009B7A00 PC1.0 0x009A9960 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC20 XB1.2.1 0x82A1B870 PC1.2 0x00A1E940 PC1.1 0x009F4250 PC1.0 0x009E2BD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37280 XB1.2.1 ? PC1.2 0x00B37280 PC1.1 0x00AF6214 PC1.0 0x00ADD39C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
// INIT PC1.2.1 0x009EA4D0 XB1.2.1 0x829ED598 PC1.2 0x009EA1F0 PC1.1 0x009B7A20 PC1.0 0x009A9980 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC30 XB1.2.1 0x82A1B880 PC1.2 0x00A1E950 PC1.1 0x009F4260 PC1.0 0x009E2BE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37288 XB1.2.1 0x82A72254 PC1.2 0x00B37288 PC1.1 0x00AF6654 PC1.0 0x00ADD7DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
// INIT PC1.2.1 0x009EA500 XB1.2.1 0x829ED5D8 PC1.2 0x009EA220 PC1.1 0x009B7A40 PC1.0 0x009A99A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC40 XB1.2.1 0x82A1B890 PC1.2 0x00A1E960 PC1.1 0x009F4270 PC1.0 0x009E2BF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37290 XB1.2.1 ? PC1.2 0x00B37290 PC1.1 0x00AF62C8 PC1.0 0x00ADD450 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
// INIT PC1.2.1 0x009EA530 XB1.2.1 0x829ED618 PC1.2 0x009EA250 PC1.1 0x009B7A60 PC1.0 0x009A99C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC50 XB1.2.1 0x82A1B8A0 PC1.2 0x00A1E970 PC1.1 0x009F4280 PC1.0 0x009E2C00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37298 XB1.2.1 ? PC1.2 0x00B37298 PC1.1 0x00AF667C PC1.0 0x00ADD804 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);
// INIT PC1.2.1 0x009EA560 XB1.2.1 0x829ED658 PC1.2 0x009EA280 PC1.1 0x009B7A80 PC1.0 0x009A99E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC60 XB1.2.1 0x82A1B8B0 PC1.2 0x00A1E980 PC1.1 0x009F4290 PC1.0 0x009E2C10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372A0 XB1.2.1 ? PC1.2 0x00B372A0 PC1.1 0x00AF6448 PC1.0 0x00ADD5D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);
// INIT PC1.2.1 0x009EA590 XB1.2.1 0x829ED698 PC1.2 0x009EA2B0 PC1.1 0x009B7AA0 PC1.0 0x009A9A00 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC70 XB1.2.1 0x82A1B8C0 PC1.2 0x00A1E990 PC1.1 0x009F42A0 PC1.0 0x009E2C20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372A8 XB1.2.1 0x82A72274 PC1.2 0x00B372A8 PC1.1 0x00AF61B8 PC1.0 0x00ADD340 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
// INIT PC1.2.1 0x009EA5C0 XB1.2.1 0x829ED6D8 PC1.2 0x009EA2E0 PC1.1 0x009B7AC0 PC1.0 0x009A9A20 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC80 XB1.2.1 0x82A1B8D0 PC1.2 0x00A1E9A0 PC1.1 0x009F42B0 PC1.0 0x009E2C30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372B0 XB1.2.1 0x82A7227C PC1.2 0x00B372B0 PC1.1 0x00AF5FE0 PC1.0 0x00ADD168 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);
// INIT PC1.2.1 0x009EA5E0 XB1.2.1 0x829ED718 PC1.2 0x009EA300 PC1.1 0x009B7AE0 PC1.0 0x009A9A40 XB1.0 ?.
// DEST PC1.2.1 0x00A1EC90 XB1.2.1 0x82A1B8E0 PC1.2 0x00A1E9B0 PC1.1 0x009F42C0 PC1.0 0x009E2C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372B8 XB1.2.1 0x82A72284 PC1.2 0x00B372B8 PC1.1 0x00AF6644 PC1.0 0x00ADD7CC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 3.5e+02f);
// INIT PC1.2.1 0x009EA610 XB1.2.1 0x829ED758 PC1.2 0x009EA330 PC1.1 0x009B7B00 PC1.0 0x009A9A60 XB1.0 ?.
// DEST PC1.2.1 0x00A1ECA0 XB1.2.1 0x82A1B8F0 PC1.2 0x00A1E9C0 PC1.1 0x009F42D0 PC1.0 0x009E2C50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372C0 XB1.2.1 ? PC1.2 0x00B372C0 PC1.1 0x00AF6048 PC1.0 0x00ADD1D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
// INIT PC1.2.1 0x009EA640 XB1.2.1 0x829ED798 PC1.2 0x009EA360 PC1.1 0x009B7B20 PC1.0 0x009A9A80 XB1.0 ?.
// DEST PC1.2.1 0x00A1ECB0 XB1.2.1 0x82A1B900 PC1.2 0x00A1E9D0 PC1.1 0x009F42E0 PC1.0 0x009E2C60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372C8 XB1.2.1 0x82A72294 PC1.2 0x00B372C8 PC1.1 0x00AF6598 PC1.0 0x00ADD720 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
// INIT PC1.2.1 0x009EA670 XB1.2.1 0x829ED7D8 PC1.2 0x009EA390 PC1.1 0x009B7B40 PC1.0 0x009A9AA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ECC0 XB1.2.1 0x82A1B910 PC1.2 0x00A1E9E0 PC1.1 0x009F42F0 PC1.0 0x009E2C70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372D0 XB1.2.1 ? PC1.2 0x00B372D0 PC1.1 0x00AF6000 PC1.0 0x00ADD188 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);
// INIT PC1.2.1 0x009EA690 XB1.2.1 0x829ED818 PC1.2 0x009EA3B0 PC1.1 0x009B7B60 PC1.0 0x009A9AC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ECD0 XB1.2.1 0x82A1B920 PC1.2 0x00A1E9F0 PC1.1 0x009F4300 PC1.0 0x009E2C80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372D8 XB1.2.1 ? PC1.2 0x00B372D8 PC1.1 0x00AF65DC PC1.0 0x00ADD764 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);
// INIT PC1.2.1 0x009EA6B0 XB1.2.1 0x829ED858 PC1.2 0x009EA3D0 PC1.1 0x009B7B80 PC1.0 0x009A9AE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ECE0 XB1.2.1 0x82A1B930 PC1.2 0x00A1EA00 PC1.1 0x009F4310 PC1.0 0x009E2C90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372E0 XB1.2.1 ? PC1.2 0x00B372E0 PC1.1 0x00AF64D8 PC1.0 0x00ADD660 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAICombatRestoreFatiguePercentage("iAICombatRestoreFatiguePercentage", 30);
// INIT PC1.2.1 0x009EA6D0 XB1.2.1 0x829ED898 PC1.2 0x009EA3F0 PC1.1 0x009B7BA0 PC1.0 0x009A9B00 XB1.0 ?.
// DEST PC1.2.1 0x00A1ECF0 XB1.2.1 0x82A1B940 PC1.2 0x00A1EA10 PC1.1 0x009F4320 PC1.0 0x009E2CA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372E8 XB1.2.1 0x82A722B4 PC1.2 0x00B372E8 PC1.1 0x00AF60E0 PC1.0 0x00ADD268 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
// INIT PC1.2.1 0x009EA700 XB1.2.1 0x829ED8D8 PC1.2 0x009EA420 PC1.1 0x009B7BC0 PC1.0 0x009A9B20 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED00 XB1.2.1 0x82A1B950 PC1.2 0x00A1EA20 PC1.1 0x009F4330 PC1.0 0x009E2CB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372F0 XB1.2.1 0x82A722BC PC1.2 0x00B372F0 PC1.1 0x00AF61C0 PC1.0 0x00ADD348 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);
// INIT PC1.2.1 0x009EA720 XB1.2.1 0x829ED918 PC1.2 0x009EA440 PC1.1 0x009B7BE0 PC1.0 0x009A9B40 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED10 XB1.2.1 0x82A1B960 PC1.2 0x00A1EA30 PC1.1 0x009F4340 PC1.0 0x009E2CC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B372F8 XB1.2.1 ? PC1.2 0x00B372F8 PC1.1 0x00AF6304 PC1.0 0x00ADD48C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
// INIT PC1.2.1 0x009EA740 XB1.2.1 0x829ED958 PC1.2 0x009EA460 PC1.1 0x009B7C00 PC1.0 0x009A9B60 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED20 XB1.2.1 0x82A1B970 PC1.2 0x00A1EA40 PC1.1 0x009F4350 PC1.0 0x009E2CD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37300 XB1.2.1 ? PC1.2 0x00B37300 PC1.1 0x00AF6298 PC1.0 0x00ADD420 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
// INIT PC1.2.1 0x009EA760 XB1.2.1 0x829ED998 PC1.2 0x009EA480 PC1.1 0x009B7C20 PC1.0 0x009A9B80 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED30 XB1.2.1 0x82A1B980 PC1.2 0x00A1EA50 PC1.1 0x009F4360 PC1.0 0x009E2CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37308 XB1.2.1 ? PC1.2 0x00B37308 PC1.1 0x00AF5FF0 PC1.0 0x00ADD178 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
// INIT PC1.2.1 0x009EA790 XB1.2.1 0x829ED9D8 PC1.2 0x009EA4B0 PC1.1 0x009B7C40 PC1.0 0x009A9BA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED40 XB1.2.1 0x82A1B990 PC1.2 0x00A1EA60 PC1.1 0x009F4370 PC1.0 0x009E2CF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37310 XB1.2.1 ? PC1.2 0x00B37310 PC1.1 0x00AF64C8 PC1.0 0x00ADD650 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 1e+02f);
// INIT PC1.2.1 0x009EA7C0 XB1.2.1 0x829EDA18 PC1.2 0x009EA4E0 PC1.1 0x009B7C60 PC1.0 0x009A9BC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED50 XB1.2.1 0x82A1B9A0 PC1.2 0x00A1EA70 PC1.1 0x009F4380 PC1.0 0x009E2D00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37318 XB1.2.1 ? PC1.2 0x00B37318 PC1.1 0x00AF5FE8 PC1.0 0x00ADD170 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);
// INIT PC1.2.1 0x009EA7F0 XB1.2.1 0x829EDA58 PC1.2 0x009EA510 PC1.1 0x009B7C80 PC1.0 0x009A9BE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED60 XB1.2.1 0x82A1B9B0 PC1.2 0x00A1EA80 PC1.1 0x009F4390 PC1.0 0x009E2D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37320 XB1.2.1 ? PC1.2 0x00B37320 PC1.1 0x00AF610C PC1.0 0x00ADD294 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 4e+02f);
// INIT PC1.2.1 0x009EA820 XB1.2.1 0x829EDA98 PC1.2 0x009EA540 PC1.1 0x009B7CA0 PC1.0 0x009A9C00 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED70 XB1.2.1 0x82A1B9C0 PC1.2 0x00A1EA90 PC1.1 0x009F43A0 PC1.0 0x009E2D20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37328 XB1.2.1 ? PC1.2 0x00B37328 PC1.1 0x00AF6530 PC1.0 0x00ADD6B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
// INIT PC1.2.1 0x009EA850 XB1.2.1 0x829EDAD8 PC1.2 0x009EA570 PC1.1 0x009B7CC0 PC1.0 0x009A9C20 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED80 XB1.2.1 0x82A1B9D0 PC1.2 0x00A1EAA0 PC1.1 0x009F43B0 PC1.0 0x009E2D30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37330 XB1.2.1 ? PC1.2 0x00B37330 PC1.1 0x00AF62D8 PC1.0 0x00ADD460 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
// INIT PC1.2.1 0x009EA880 XB1.2.1 0x829EDB18 PC1.2 0x009EA5A0 PC1.1 0x009B7CE0 PC1.0 0x009A9C40 XB1.0 ?.
// DEST PC1.2.1 0x00A1ED90 XB1.2.1 0x82A1B9E0 PC1.2 0x00A1EAB0 PC1.1 0x009F43C0 PC1.0 0x009E2D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37338 XB1.2.1 ? PC1.2 0x00B37338 PC1.1 0x00AF630C PC1.0 0x00ADD494 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMeleeNoviceMult("fPerkSneakAttackMeleeNoviceMult", 4.0f);
// INIT PC1.2.1 0x009EA8B0 XB1.2.1 0x829EDB58 PC1.2 0x009EA5D0 PC1.1 0x009B7D00 PC1.0 0x009A9C60 XB1.0 ?.
// DEST PC1.2.1 0x00A1EDA0 XB1.2.1 0x82A1B9F0 PC1.2 0x00A1EAC0 PC1.1 0x009F43D0 PC1.0 0x009E2D50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37340 XB1.2.1 ? PC1.2 0x00B37340 PC1.1 0x00AF6500 PC1.0 0x00ADD688 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMarksmanNoviceMult("fPerkSneakAttackMarksmanNoviceMult", 6.0f);
// INIT PC1.2.1 0x009EA8E0 XB1.2.1 0x829EDB98 PC1.2 0x009EA600 PC1.1 0x009B7D20 PC1.0 0x009A9C80 XB1.0 ?.
// DEST PC1.2.1 0x00A1EDB0 XB1.2.1 0x82A1BA00 PC1.2 0x00A1EAD0 PC1.1 0x009F43E0 PC1.0 0x009E2D60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37348 XB1.2.1 ? PC1.2 0x00B37348 PC1.1 0x00AF62A0 PC1.0 0x00ADD428 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMeleeApprenticeMult("fPerkSneakAttackMeleeApprenticeMult", 6.0f);
// INIT PC1.2.1 0x009EA910 XB1.2.1 0x829EDBD8 PC1.2 0x009EA630 PC1.1 0x009B7D40 PC1.0 0x009A9CA0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EDC0 XB1.2.1 0x82A1BA10 PC1.2 0x00A1EAE0 PC1.1 0x009F43F0 PC1.0 0x009E2D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37350 XB1.2.1 ? PC1.2 0x00B37350 PC1.1 0x00AF61C8 PC1.0 0x00ADD350 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMarksmanApprenticeMult("fPerkSneakAttackMarksmanApprenticeMult", 8.0f);
// INIT PC1.2.1 0x009EA940 XB1.2.1 0x829EDC18 PC1.2 0x009EA660 PC1.1 0x009B7D60 PC1.0 0x009A9CC0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EDD0 XB1.2.1 0x82A1BA20 PC1.2 0x00A1EAF0 PC1.1 0x009F4400 PC1.0 0x009E2D80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37358 XB1.2.1 ? PC1.2 0x00B37358 PC1.1 0x00AF6574 PC1.0 0x00ADD6FC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMeleeJourneymanMult("fPerkSneakAttackMeleeJourneymanMult", 6.0f);
// INIT PC1.2.1 0x009EA970 XB1.2.1 0x829EDC58 PC1.2 0x009EA690 PC1.1 0x009B7D80 PC1.0 0x009A9CE0 XB1.0 ?.
// DEST PC1.2.1 0x00A1EDE0 XB1.2.1 0x82A1BA30 PC1.2 0x00A1EB00 PC1.1 0x009F4410 PC1.0 0x009E2D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37360 XB1.2.1 ? PC1.2 0x00B37360 PC1.1 0x00AF64A8 PC1.0 0x00ADD630 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMarksmanJourneymanMult("fPerkSneakAttackMarksmanJourneymanMult", 8.0f);
// INIT PC1.2.1 0x009EA9A0 XB1.2.1 0x829EDC98 PC1.2 0x009EA6C0 PC1.1 0x009B7DA0 PC1.0 0x009A9D00 XB1.0 ?.
// DEST PC1.2.1 0x00A1EDF0 XB1.2.1 0x82A1BA40 PC1.2 0x00A1EB10 PC1.1 0x009F4420 PC1.0 0x009E2DA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37368 XB1.2.1 ? PC1.2 0x00B37368 PC1.1 0x00AF6188 PC1.0 0x00ADD310 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMeleeExpertMult("fPerkSneakAttackMeleeExpertMult", 6.0f);
// INIT PC1.2.1 0x009EA9D0 XB1.2.1 0x829EDCD8 PC1.2 0x009EA6F0 PC1.1 0x009B7DC0 PC1.0 0x009A9D20 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE00 XB1.2.1 0x82A1BA50 PC1.2 0x00A1EB20 PC1.1 0x009F4430 PC1.0 0x009E2DB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37370 XB1.2.1 ? PC1.2 0x00B37370 PC1.1 0x00AF62B8 PC1.0 0x00ADD440 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMarksmanExpertMult("fPerkSneakAttackMarksmanExpertMult", 8.0f);
// INIT PC1.2.1 0x009EAA00 XB1.2.1 0x829EDD18 PC1.2 0x009EA720 PC1.1 0x009B7DE0 PC1.0 0x009A9D40 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE10 XB1.2.1 0x82A1BA60 PC1.2 0x00A1EB30 PC1.1 0x009F4440 PC1.0 0x009E2DC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37378 XB1.2.1 ? PC1.2 0x00B37378 PC1.1 0x00AF6040 PC1.0 0x00ADD1C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMeleeMasterMult("fPerkSneakAttackMeleeMasterMult", 6.0f);
// INIT PC1.2.1 0x009EAA30 XB1.2.1 0x829EDD58 PC1.2 0x009EA750 PC1.1 0x009B7E00 PC1.0 0x009A9D60 XB1.0 ?.
// DEST PC1.2.1 0x00A1EE20 XB1.2.1 0x82A1BA70 PC1.2 0x00A1EB40 PC1.1 0x009F4450 PC1.0 0x009E2DD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B37380 XB1.2.1 ? PC1.2 0x00B37380 PC1.1 0x00AF61D0 PC1.0 0x00ADD358 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fPerkSneakAttackMarksmanMasterMult("fPerkSneakAttackMarksmanMasterMult", 8.0f);

// Declarations of symbols defined elsewhere.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float CombatFormulas::CalcFatigueMultForCombat(float afFatiguePercent)
{ return GamePlayFormulas::CalcFatigueMult(afFatiguePercent); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547240 XB1.2.1 ? PC1.2 0x00547300 PC1.1 0x0053B450 PC1.0 0x0053BAD0 XB1.0 ?.
float CombatFormulas::CalcDamageToWeapon(float afWeaponDamage)
{
    return fDamageToWeaponPercentage.uValue.f * afWeaponDamage;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547260 XB1.2.1 ? PC1.2 0x00547320 PC1.1 0x0053B460 PC1.0 0x0053BAE0 XB1.0 ?.
float CombatFormulas::CalcDamageToArmor(float afHealthDamage, float afArmorRatingPercent)
{
    return afHealthDamage * afArmorRatingPercent * fDamageToArmorPercentage.uValue.f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547280 XB1.2.1 0x8229C3D8 PC1.2 0x00547340 PC1.1 0x0053B470 PC1.0 0x0053BAF0 XB1.0 ?.
void CombatFormulas::CalcHandToHandDamage(SInt32 aiSkill, SInt32 aiLuck, SInt32 aiStrength, float afFatiguePercent, bool abOpponentKnockedOut, float& afHealthDamage, float& afFatigueDamage)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float fskill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck) * 0.01f * fHandDamageSkillMult.uValue.f + fHandDamageSkillBase.uValue.f;
    SInt32 strength = aiStrength;
    if (strength >= 100)
        strength = 100;
    float fdamageStrength = strength * 0.01f * fHandDamageStrengthMult.uValue.f + fHandDamageStrengthBase.uValue.f;
    float damage = fdamageStrength * fskill * CalcFatigueMultForCombat(afFatiguePercent);
    afHealthDamage = damage;
    float t = (damage < 1.0f) ? damage : 1.0f;
    afHealthDamage = fHandHealthMin.uValue.f + (fHandHealthMax.uValue.f - fHandHealthMin.uValue.f) * t;
    afFatigueDamage = (abOpponentKnockedOut & 0xFF) ? 0.0f : afHealthDamage * fHandFatigueDamageMult.uValue.f + fHandFatigueDamageBase.uValue.f;
#else
    float fdamageSkill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck);
    float fskill = fdamageSkill * 0.01f * fHandDamageSkillMult.uValue.f + fHandDamageSkillBase.uValue.f;
    SInt32 strength = aiStrength;
    if (strength >= 100)
        strength = 100;
    float fdamageStrength = strength * 0.01f * fHandDamageStrengthMult.uValue.f + fHandDamageStrengthBase.uValue.f;
    float damage = fdamageStrength * fskill * CalcFatigueMultForCombat(afFatiguePercent);
    afHealthDamage = damage;
    float t = (damage < 1.0f) ? damage : 1.0f;
    float health = fHandHealthMin.uValue.f + (fHandHealthMax.uValue.f - fHandHealthMin.uValue.f) * t;
    afHealthDamage = health;
    if (abOpponentKnockedOut & 0xFF)
        afFatigueDamage = 0.0f;
    else
        afFatigueDamage = health * fHandFatigueDamageMult.uValue.f + fHandFatigueDamageBase.uValue.f;
#endif
}

// Settings read by the combat formulas below.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00546C60 XB1.2.1 ? PC1.2 0x00546D20 PC1.1 0x0053AC60 PC1.0 0x0053B2E0 XB1.0 ?.
float CombatFormulas::ChooseMeleeWeapon(float afWeaponDamage, SInt32 aiArmorRating, bool abHandToHand)
{
    float fdamagePart;
    if (abHandToHand)
        fdamagePart = fAIMeleeHandMult.uValue.f;
    else
        fdamagePart = fAIMeleeWeaponMult.uValue.f;
    return fdamagePart * afWeaponDamage;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546D10 XB1.2.1 ? PC1.2 0x00546DD0 PC1.1 0x0053ACE0 PC1.0 0x0053B360 XB1.0 ?.
float CombatFormulas::ChooseYield(float afFlee, SInt32 aiAggression, SInt32 aiDisposition)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    return (aiDisposition - aiAggression) * fAIYieldMult.uValue.f + (fAIYieldBase.uValue.f + afFlee);
#else
    return (aiDisposition - aiAggression) * fAIYieldMult.uValue.f + fAIYieldBase.uValue.f + afFlee;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005474A0 XB1.2.1 0x8229C4F0 PC1.2 0x00547560 PC1.1 0x0053B620 PC1.0 0x0053BCA0 XB1.0 ?.
float CombatFormulas::CalcBlock(SInt32 block, SInt32 agility, float fatigue, bool weaponBlock, bool handToHand)
{
    float skill = GamePlayFormulas::GetLuckModifiedSkill(block, agility);
    float base = (skill * 0.01f) * fBlockSkillMult.uValue.f + fBlockSkillBase.uValue.f;
    float mult = weaponBlock ? fBlockAmountWeaponMult.uValue.f : (handToHand ? fBlockAmountHandToHandMult.uValue.f : 1.0f);
    float result = mult * (GamePlayFormulas::CalcFatigueMult(fatigue) * base);
    return result < fBlockMax.uValue.f ? result : fBlockMax.uValue.f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546A40 XB1.2.1 0x8229BDB0 PC1.2 0x00546B00 PC1.1 0x0053AFE0 PC1.0 0x0053B660 XB1.0 ?.
float CombatFormulas::ChooseDodge(TESCombatStyle* apCombatStyle, SInt32 aiWalkSpeed, float afFatiguePercent, bool abTargetAttacking)
{
    float fspeedMod = apCombatStyle->GetDodgeSpeedMult() * aiWalkSpeed + apCombatStyle->GetDodgeSpeedBase();
    float ffatigueMod = apCombatStyle->GetDodgeFatigueMult() * (1.0f - afFatiguePercent) + apCombatStyle->GetDodgeFatigueBase();
    float fchance = (SInt8)apCombatStyle->GetDodgeChance() + fspeedMod + ffatigueMod;
    float fMult;
    if (abTargetAttacking)
        fMult = apCombatStyle->GetDodgeDuringAttackMult();
    else
        fMult = apCombatStyle->GetDodgeNoAttackMult();
    return fMult * fchance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547540 XB1.2.1 ? PC1.2 0x00547600 PC1.1 0x0053B6B0 PC1.0 0x0053BD30 XB1.0 ?.
float CombatFormulas::CalcWeaponReach(float afReachMultiplier)
{
    return fCombatDistance.uValue.f * afReachMultiplier;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547560 XB1.2.1 ? PC1.2 0x00547620 PC1.1 0x0053B6C0 PC1.0 0x0053BD40 XB1.0 ?.
float CombatFormulas::CalcFatigueAttacking(float afWeaponWeight, bool abPowerAttack)
{
    float ffatigueBurn = fFatigueAttackWeaponMult.uValue.f * afWeaponWeight + fFatigueAttackWeaponBase.uValue.f;
    if (abPowerAttack)
        ffatigueBurn = fPowerAttackFatiguePenalty.uValue.f * ffatigueBurn;
    return ffatigueBurn;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546B20 XB1.2.1 0x8229C6E8 PC1.2 0x00546BE0 PC1.1 0x0053B800 PC1.0 0x0053BE80 XB1.0 ?.
float CombatFormulas::GetRandomBetween(float afMin, float afMax)
{
    float lo = afMin < afMax ? afMin : afMax;
    float hi = afMin > afMax ? afMin : afMax;
    float frange = hi - lo;
    if (frange > 0.0f)
        lo = lo + frange * (Random() / 32767.0f);
    return lo;
}

// GLOBAL PC1.2.1 0x00B36D30 XB1.2.1 ? PC1.2 0x00B36D30 PC1.1 0x00AF64E8 PC1.0 0x00ADD670 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIFleeHealthMult;
// GLOBAL PC1.2.1 0x00B36D38 XB1.2.1 ? PC1.2 0x00B36D38 PC1.1 0x00AF6340 PC1.0 0x00ADD4C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIFleeConfBase;
// GLOBAL PC1.2.1 0x00B36D40 XB1.2.1 ? PC1.2 0x00B36D40 PC1.1 0x00AF6290 PC1.0 0x00ADD418 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIFleeConfMult;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00546CA0 XB1.2.1 ? PC1.2 0x00546D60 PC1.1 0x0053AC80 PC1.0 0x0053B300 XB1.0 ?.
float GetAIMagicSpellScore(float afSpellCost)
{
    return fAIMagicSpellMult.uValue.f * afSpellCost;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00546CA0 XB1.2.1 ? PC1.2 F0x00546D60 PC1.1 F0x0053AC80 PC1.0 F0x0053B300 XB1.0 ?.
float CombatFormulas::ChooseMeleeMagic(float afSpellCost)
{
    return fAIMagicSpellMult.uValue.f * afSpellCost;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00546CA0 XB1.2.1 ? PC1.2 F0x00546D60 PC1.1 F0x0053AC80 PC1.0 F0x0053B300 XB1.0 ?.
float CombatFormulas::ChooseRangedMagic(float afSpellCost)
{
    return fAIMagicSpellMult.uValue.f * afSpellCost;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546CC0 XB1.2.1 ? PC1.2 0x00546D80 PC1.1 0x0053AC90 PC1.0 0x0053B310 XB1.0 ?.
float CombatFormulas::ChooseFlee(float afHealthCur, float afHealthMax, SInt32 aiConfidence)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double dRatio;
#else
    // 1.2 change: the health ratio was a float.
    float dRatio;
#endif
    if (afHealthMax != 0.0f)
        dRatio = afHealthCur / afHealthMax;
    else
        dRatio = 0.0f;
    float fhealthPercent = dRatio;
    return (aiConfidence * fAIFleeConfMult.uValue.f + fAIFleeConfBase.uValue.f) + (1.0f - fhealthPercent) * fAIFleeHealthMult.uValue.f;
}

// GLOBAL PC1.2.1 0x00B37068 XB1.2.1 ? PC1.2 0x00B37068 PC1.1 0x00AF6070 PC1.0 0x00ADD1F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowGravityBase;
// Name & args src: OR PDB. GLOBAL PC1.2.1 0x00B37070 XB1.2.1 ? PC1.2 0x00B37070 PC1.1 0x00AF65FC PC1.0 0x00ADD784 XB1.0 ?
extern SettingT<GameSettingCollection> fArrowGravityMult;
// GLOBAL PC1.2.1 0x00B37098 XB1.2.1 ? PC1.2 0x00B37098 PC1.1 0x00AF6674 PC1.0 0x00ADD7FC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArrowWeakGravity;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547590 XB1.2.1 ? PC1.2 0x00547650 PC1.1 0x0053B6E0 PC1.0 0x0053BD60 XB1.0 ?.
float CombatFormulas::CalcFatigueBlocking(SInt32 aiBlockSkill, float afFullDamage, float afPercentBlocked)
{
    float fskillFatigue = aiBlockSkill * fFatigueBlockSkillMult.uValue.f + fFatigueBlockSkillBase.uValue.f;
    float scalePart = fFatigueBlockMult.uValue.f * afPercentBlocked + fFatigueBlockBase.uValue.f;
    float fdamageReceived = fskillFatigue + scalePart;
    return fdamageReceived;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005475D0 XB1.2.1 0x8229C5E0 PC1.2 0x00547690 PC1.1 0x0053B710 PC1.0 0x0053BD90 XB1.0 ?.
bool CombatFormulas::CheckKnockdown(SInt32 av3, SInt32 agility, float fatigue, SInt32 damage)
{
    bool result = false;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // 1.0/1.1 and Xbox: float skill
    double skill = GamePlayFormulas::GetLuckModifiedSkill(av3, agility);
#else
    float skill = GamePlayFormulas::GetLuckModifiedSkill(av3, agility);
#endif
    float agilityPart = GamePlayFormulas::CalcFatigueMult(fatigue) * skill;
    float damagePart = damage * fKnockdownDamageMult.uValue.f + fKnockdownDamageBase.uValue.f;
    float denom = fKnockdownAgilMult.uValue.f * agilityPart + fKnockdownAgilBase.uValue.f;
    float chance = damagePart / denom;
    if (chance >= fKnockdownChance.uValue.f)
        chance = fKnockdownChance.uValue.f;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON) // 1.0/1.1 and Xbox: float skill
    double maxChance = chance;
    const double& rMax = maxChance;
    if (Random() % 100 / 100.0 <= rMax)
#else
    float maxChance = chance;
    const float& rMax = maxChance;
    if (rMax >= Random() % 100 * 0.01f)
#endif
        result = true;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547690 XB1.2.1 ? PC1.2 0x00547750 PC1.1 0x0053B7B0 PC1.0 0x0053BE30 XB1.0 ?.
float CombatFormulas::GetKnockbackSpeed(SInt32 aiAgility, SInt32 aiLuck, float afFatiguePercent, SInt32 aiDamage)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    double skill = GamePlayFormulas::GetLuckModifiedSkill(aiAgility, aiLuck);
#else
    float skill = GamePlayFormulas::GetLuckModifiedSkill(aiAgility, aiLuck);
#endif
    float fmodAgility = skill / GamePlayFormulas::CalcFatigueMult(afFatiguePercent);
    float fdamage = aiDamage * fKnockbackDamageMult.uValue.f + fKnockbackDamageBase.uValue.f;
    float fagility = fKnockbackAgilMult.uValue.f * fmodAgility + fKnockbackAgilBase.uValue.f;
    float result = fdamage * fagility;
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547700 XB1.2.1 0x8229C780 PC1.2 0x005477C0 PC1.1 0x0053B880 PC1.0 0x0053BF00 XB1.0 ?.
float CombatFormulas::GetArrowGravity(float afArrowPower, float afMarksmanSkill, SInt32 aiLuck)
{
    float fmodMarksman = GamePlayFormulas::GetLuckModifiedSkill((SInt32)afMarksmanSkill, aiLuck);
    float fskillGravity = fArrowGravityBase.uValue.f - fArrowGravityMult.uValue.f * fmodMarksman;
    float fgravity = fskillGravity * afArrowPower + (1.0f - afArrowPower) * fArrowWeakGravity.uValue.f;
    if (fgravity < 0.0f)
        fgravity = 0.0f;
#ifdef VIBLIVION
    fgravity *= archery::GravityMult();
#endif
    return fgravity;
}

// GLOBAL PC1.2.1 0x00B36F10 XB1.2.1 0x82A71EDC PC1.2 0x00B36F10 PC1.1 0x00AF6420 PC1.0 0x00ADD5A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fBlockScoreNoShieldMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546D40 XB1.2.1 0x8229B970 PC1.2 0x00546E00 PC1.1 0x0053AD10 PC1.0 0x0053B390 XB1.0 ?.
float CombatFormulas::ChooseBlock(TESCombatStyle* apCombatStyle, SInt32 aiSkill, SInt32 aiLuck, bool abHasShield, bool abTargetAttacking)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float fskill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck) / 100.0f;
    fskill = apCombatStyle->GetBlockSkillMult() * fskill;
    float fScore = fskill + (SInt8)apCombatStyle->GetBlockChance();
    fScore = fScore + apCombatStyle->GetBlockSkillBase();
    float fMult;
    if (abTargetAttacking)
        fMult = apCombatStyle->GetBlockDuringAttackMult();
    else
        fMult = apCombatStyle->GetBlockNoAttackMult();
    fScore = fMult * fScore;
    float fchance;
    if (abHasShield)
        fchance = fScore;
    else
        fchance = (abTargetAttacking ? 1.0f : 0.25f) * fBlockScoreNoShieldMult.uValue.f * fScore;
    return fchance;
#else
    float fskill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck) / 100.0f;
    float fScore = apCombatStyle->GetBlockSkillMult() * fskill + (apCombatStyle->GetBlockSkillBase() + (double)(SInt8)apCombatStyle->GetBlockChance());
    float fMult;
    if (abTargetAttacking)
        fMult = apCombatStyle->GetBlockDuringAttackMult();
    else
        fMult = apCombatStyle->GetBlockNoAttackMult();
    fScore = fMult * fScore;
    float fchance;
    if (abHasShield)
        fchance = fScore;
    else
    {
        float fShield;
        if (abTargetAttacking)
            fShield = 1.0f;
        else
            fShield = 0.25f;
        fchance = fBlockScoreNoShieldMult.uValue.f * fScore * fShield;
    }
    return fchance;
#endif
}

// Attack score of a combat style.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546800 XB1.2.1 0x8229BA50 PC1.2 0x005468C0 PC1.1 0x0053ADC0 PC1.0 0x0053B440 XB1.0 ?.
float CombatFormulas::ChooseAttack(TESCombatStyle* apCombatStyle, SInt32 aiSkill, SInt32 aiLuck, bool abTargetAttacking, bool abHandToHand, bool abTargetRecoiling,
                                        bool abTargetUnconscious, bool abTargetBlocking)
{
    float fskill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck) / 100.0f;
    float frecoilStaggerMod;
    if (abTargetRecoiling)
        frecoilStaggerMod = apCombatStyle->GetAttackDuringRecoilStaggerBonus();
    else
        frecoilStaggerMod = 0.0f;
    float funconsciousMod;
    if (abTargetUnconscious)
        funconsciousMod = apCombatStyle->GetAttackDuringUnconsciousBonus();
    else
        funconsciousMod = 0.0f;
    float fhandToHandMod;
    if (abHandToHand)
        fhandToHandMod = apCombatStyle->GetAttackHandBonus();
    else
        fhandToHandMod = 0.0f;
    float fskillMod = apCombatStyle->GetAttackSkillMult() * fskill + apCombatStyle->GetAttackSkillBase();
    float fchance = (SInt8)apCombatStyle->GetAttackChance() + frecoilStaggerMod + funconsciousMod + fhandToHandMod + fskillMod;
    float fMult;
    if (abTargetAttacking)
        fMult = apCombatStyle->GetAttackDuringAttackMult();
    else
        fMult = apCombatStyle->GetAttackNoAttackMult();
    fchance = fMult * fchance;
    float fBlock;
    if (abTargetBlocking)
        fBlock = apCombatStyle->GetAttackDuringBlockMult();
    else
        fBlock = 1.0f;
    return fBlock * fchance;
}

// Whether a combat style makes a power attack.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546930 XB1.2.1 0x8229BC40 PC1.2 0x005469F0 PC1.1 0x0053AED0 PC1.0 0x0053B550 XB1.0 ?.
bool CombatFormulas::ChoosePowerAttack(TESCombatStyle* apCombatStyle, float afFatiguePercent, bool abTargetRecoiling, bool abTargetUnconscious, bool abEncumbered)
{
    if (abEncumbered)
        return false;
    float frecoilingMod;
    float funconsciousMod;
    float fchance = (SInt8)apCombatStyle->GetPowerAttackChance();
    if (fchance == 0.0f)
        return false;
    if (fchance >= 100.0f)
        return true;
    if (abTargetRecoiling)
        frecoilingMod = apCombatStyle->GetPowerAttackRecoilStaggerBonus();
    else
        frecoilingMod = 0.0f;
    if (abTargetUnconscious)
        funconsciousMod = apCombatStyle->GetPowerAttackUnconsciousBonus();
    else
        funconsciousMod = 0.0f;
    float ffatigueMod = apCombatStyle->GetPowerAttackFatigueMult() * (1.0f - afFatiguePercent) + apCombatStyle->GetPowerAttackFatigueBase();
    SInt32 iRoll = Random() % 100;
    return iRoll <= (float)(frecoilingMod + funconsciousMod + ffatigueMod + fchance);
}

// Weapon damage from skill, strength, fatigue and condition.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547070 XB1.2.1 0x8229C1C0 PC1.2 0x00547130 PC1.1 0x0053B2A0 PC1.0 0x0053B920 XB1.0 ?.
float CombatFormulas::CalcWeaponDamage(SInt32 aiSkill, SInt32 aiLuck, SInt32 aiStrength, float afFatiguePercent, SInt32 aiDamage, float afWeaponCondition, float afDamageMultiplier, bool abIgnoreFatigue)
{
    float fskill = GamePlayFormulas::GetLuckModifiedSkill(aiSkill, aiLuck);
    float fdamageWeapon = (SInt32)aiDamage * fDamageWeaponMult.uValue.f;
    float fdamageWeaponCondition = afWeaponCondition * fDamageWeaponConditionMult.uValue.f + fDamageWeaponConditionBase.uValue.f;
    float fdamageSkill = (fskill * 0.01f) * fDamageSkillMult.uValue.f + fDamageSkillBase.uValue.f;
    SInt32 iStrength = aiStrength;
    if (iStrength >= 100)
        iStrength = 100;
    float fdamageStrength = iStrength * 0.01f * fDamageStrengthMult.uValue.f + fDamageStrengthBase.uValue.f;
    float fnewDamageWeaponCondition = abIgnoreFatigue ? 1.0f : CalcFatigueMultForCombat(afFatiguePercent);
    float fdamageValue = fdamageWeaponCondition * fdamageWeapon * fdamageSkill * fdamageStrength * fnewDamageWeaponCondition;
    fdamageValue *= afDamageMultiplier;
    return fdamageValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547140 XB1.2.1 0x8229C2B8 PC1.2 0x00547200 PC1.1 0x0053B370 PC1.0 0x0053B9F0 XB1.0 ?.
float CombatFormulas::CalcWeaponScore(TESObjectWEAP* apWeapon, MagicItem* apEnchantment, float afCondition, SInt32 aiSkill, SInt32 aiLuck,
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                        SInt32 aiStrength, float afFatiguePercent)
#else
                                        SInt32 aiStrength, float afFatiguePercent, float afAdjustedDamage)
#endif
{
    float fresult = 0.0f;
    if (!apWeapon)
        return fresult;
    if (TESHealthForm::GetFormHealth(apWeapon))
    {
        SInt32 fattack = apWeapon->GetAttackDamage();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        if (afAdjustedDamage != -1.0f)
            fattack = (SInt32)afAdjustedDamage;
#endif
        float fScore = CombatFormulas::CalcWeaponDamage(aiSkill, aiLuck, aiStrength, afFatiguePercent, fattack, afCondition, 1.0f, 0);
        float fenchantScore = 0.0f;
        if (apEnchantment && apEnchantment->IsHostile())
            fenchantScore = ChooseMeleeMagic(apEnchantment->GetCost(0));
        bool bHandToHand = false;
        fresult = ChooseMeleeWeapon(fScore, 0, bHandToHand) + fenchantScore;
    }
    return fresult;
}

// GLOBAL PC1.2.1 0x00B36E98 XB1.2.1 ? PC1.2 0x00B36E98 PC1.1 0x00AF6398 PC1.0 0x00ADD520 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArmorRatingBase;
// GLOBAL PC1.2.1 0x00B36EA0 XB1.2.1 ? PC1.2 0x00B36EA0 PC1.1 0x00AF6360 PC1.0 0x00ADD4E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArmorRatingMax;
// Name & args src: OR PDB. GLOBAL PC1.2.1 0x00B36EA8 XB1.2.1 ? PC1.2 0x00B36EA8 PC1.1 0x00AF661C PC1.0 0x00ADD7A4 XB1.0 ?
extern SettingT<GameSettingCollection> fArmorRatingConditionBase;
// GLOBAL PC1.2.1 0x00B36EB0 XB1.2.1 ? PC1.2 0x00B36EB0 PC1.1 0x00AF6234 PC1.0 0x00ADD3BC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fArmorRatingConditionMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00546B00 XB1.2.1 ? PC1.2 0x00546BC0 PC1.1 0x0053B430 PC1.0 0x0053BAB0 XB1.0 ?.
float CombatFormulas::CalcCreatureDamage(float afFatiguePercent, SInt32 aiBaseDamage)
{
    float fBase = aiBaseDamage;
    return GamePlayFormulas::CalcFatigueMult(afFatiguePercent) * fBase;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547370 XB1.2.1 ? PC1.2 0x00547430 PC1.1 0x0053B540 PC1.0 0x0053BBC0 XB1.0 ?.
float CombatFormulas::CalcArmorRating(UInt16 asArmorRating, float afArmorSkill, float afluck, float afcondition)
{
    float fskill = GamePlayFormulas::GetLuckModifiedSkill((SInt32)afArmorSkill, (SInt32)afluck);
    float fskillMult = fArmorRatingBase.uValue.f + (fArmorRatingMax.uValue.f - fArmorRatingBase.uValue.f) * (fskill / 100.0f);
    float farmorRating = max(FloatFloor(fskillMult * (SInt32)asArmorRating), 1.0f);
    float farmorCondition = fArmorRatingConditionMult.uValue.f * afcondition + fArmorRatingConditionBase.uValue.f;
    return farmorRating * farmorCondition;
}

// Picks a dodge direction: 2 back/forward pick, 1 the other, 4/8 left/right (masked by auiFlags), 0 none.
// Name src: FNV PDB. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00546E10 XB1.2.1 0x8229BE90 PC1.2 0x00546ED0 PC1.1 0x0053B070 PC1.0 0x0053B6F0 XB1.0 ?.
UInt16 CombatFormulas::SelectDodgeDirection(TESCombatStyle* apCombatStyle, bool abDodgerAttacking, bool abTargetAttacking, float fTargetDistance, float fWeaponReach,
    bool abFavorLeftRight, bool abDodgerUsingRanged, UInt16 asMovementRestrictions)
{
    UInt16 sresult = 0;
    float fbackward = (abTargetAttacking ? apCombatStyle->GetDodgeBackDuringAttackMult() : apCombatStyle->GetDodgeBackNoAttackMult())
        * fAIDodgeDecisionBase.uValue.f * (float)(Random() % 5 + 1);
    float fforward = (abDodgerAttacking ? apCombatStyle->GetDodgeForwardWhileAttackingMult() : apCombatStyle->GetDodgeForwardNotAttackingMult())
        * fAIDodgeDecisionBase.uValue.f * (float)(Random() % 5 + 1);
    if (abDodgerAttacking && abDodgerUsingRanged)
    {
        fbackward *= fAIDodgeVerticalRangedAttackMult.uValue.f;
        fforward *= fAIDodgeVerticalRangedAttackMult.uValue.f;
    }
    if (asMovementRestrictions & 2)
        fbackward = 0.0f;
    if (asMovementRestrictions & 1)
        fforward = 0.0f;
    float fleftRight = (abFavorLeftRight ? fAIDodgeFavorLeftRightMult.uValue.f : 1.0f) * fAIDodgeDecisionBase.uValue.f * (float)(Random() % 5 + 1);
    if (fbackward >= fforward && fbackward > fleftRight || fTargetDistance < fWeaponReach * 0.5)
        sresult = 2;
    else if (fforward > fbackward && fforward > fleftRight && fTargetDistance > fWeaponReach * 1.5)
        sresult = 1;
    else
    {
        float fdieRoll = (float)(Random() % 100);
        if (fdieRoll <= (SInt8)apCombatStyle->GetDodgeLeftRightChance())
        {
            if ((float)(Random() % 100) <= 49.0f)
            {
                if (!(asMovementRestrictions & 4))
                    sresult = 4;
            }
            else if (!(asMovementRestrictions & 8))
                sresult = 8;
        }
    }
    return sresult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00547770 XB1.2.1 0x8229C800 PC1.2 0x00547830 PC1.1 0x0053B8D0 PC1.0 0x0053BF50 XB1.0 ?.
float CombatFormulas::GetDeathForce(float afDamage)
{
    afDamage = abs(afDamage);
    afDamage = (afDamage - fDeathForceDamageMin.uValue.f) / (fDeathForceDamageMax.uValue.f - fDeathForceDamageMin.uValue.f);
    afDamage = NiMin(1.0f, NiMax(afDamage, 0.0f));
    return (fDeathForceForceMax.uValue.f - fDeathForceForceMin.uValue.f) * afDamage + fDeathForceForceMin.uValue.f;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005477F0 XB1.2.1 ? PC1.2 0x005478B0 PC1.1 0x0053B940 PC1.0 0x0053BFC0 XB1.0 ?.
float GetSneakAttackMult(SInt32 aiSneakLevel, SInt32 aiWeaponType)
{
    float fResult = 1.0f;
    bool bMelee = (aiWeaponType == -1 || aiWeaponType == 0 || aiWeaponType == 2);
    if (!bMelee && aiWeaponType != 5)
        return fResult;
    switch (aiSneakLevel)
    {
    case 0:
        if (bMelee) fResult = *fPerkSneakAttackMeleeNoviceMult.GetFloatPtr();
        else fResult = *fPerkSneakAttackMarksmanNoviceMult.GetFloatPtr();
        break;
    case 1:
        if (bMelee) fResult = *fPerkSneakAttackMeleeApprenticeMult.GetFloatPtr();
        else fResult = *fPerkSneakAttackMarksmanApprenticeMult.GetFloatPtr();
        break;
    case 2:
        if (bMelee) fResult = *fPerkSneakAttackMeleeJourneymanMult.GetFloatPtr();
        else fResult = *fPerkSneakAttackMarksmanJourneymanMult.GetFloatPtr();
        break;
    case 3:
        if (bMelee) fResult = *fPerkSneakAttackMeleeExpertMult.GetFloatPtr();
        else fResult = *fPerkSneakAttackMarksmanExpertMult.GetFloatPtr();
        break;
    case 4:
        if (bMelee) fResult = *fPerkSneakAttackMeleeMasterMult.GetFloatPtr();
        else fResult = *fPerkSneakAttackMarksmanMasterMult.GetFloatPtr();
        break;
    }
    return fResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00547910 XB1.2.1 0x8229C988 PC1.2 0x005479D0 PC1.1 0x0053BA00 PC1.0 0x0053C080 XB1.0 ?.
float CombatFormulas::GetInitialTargetValue(float afTargetBaseHealth, float afTargetCurrentHealth, float afActorBaseHealth, float afTargetModfiedDamage, float afDistance)
{
    float fvulnerability = (afTargetBaseHealth - afTargetCurrentHealth) * fCombatVulnerabilityMod.uValue.f;
    float fthreat = afTargetModfiedDamage / afActorBaseHealth * fCombatRelativeDamageMod.uValue.f;
    float fdistanceNormal = afDistance - fCombatDistanceMin.uValue.f > 0.0f ? afDistance - fCombatDistanceMin.uValue.f : 0.0f;
    float scale = fdistanceNormal / 100.0f + 1.0f;
    float falloff = 1.0f / scale;
    float fdistanceattenuation = (float)pow(falloff, fCombatDamageScale.uValue.f);
    float ftargetvalue = fdistanceattenuation * (fthreat + fvulnerability);
    return ftargetvalue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00546BA0 XB1.2.1 0x8229B880 PC1.2 0x00546C60 PC1.1 0x0053ABD0 PC1.0 0x0053B250 XB1.0 ?.
float GetPowerAttackBonus(SInt32 aiSkill, UInt32 auiAnimGroup)
{
    float fResult = fDamagePowerAttackBonus.uValue.f;
    SInt32 iLevel = SkillLevel::GetSkillLevel(aiSkill);
    if (!iLevel)
        return fResult;
    switch (auiAnimGroup)
    {
    case 0x16:
        if (iLevel >= 1)
            fResult = *fDamagePowerAttackStandBonus.GetFloatPtr();
        break;
    case 0x17:
        if (iLevel >= 4)
            fResult = *fDamagePowerAttackForwardBonus.GetFloatPtr();
        break;
    case 0x18:
        if (iLevel >= 3)
            fResult = *fDamagePowerAttackBackBonus.GetFloatPtr();
        break;
    case 0x19:
    case 0x1A:
        if (iLevel >= 2)
            fResult = *fDamagePowerAttackSideBonus.GetFloatPtr();
        break;
    default:
        fResult = 1.0f;
        break;
    }
    return fResult;
}
