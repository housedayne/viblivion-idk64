// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshaderpplightingproperty.cpp).
#include "OBSE/Hooks_Blockhead.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/HairShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeBranchShaderProperty.h"
#include "BSShader/SpeedTreeFrondShaderProperty.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/BSPackedAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "BSShader/BSShader.h"

// INIT PC1.2.1 0x00A11550 XB1.2.1 ? PC1.2 0x00A04B20 PC1.1 0x009EE460 PC1.0 0x009DCE10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45DA8 XB1.2.1 0x82A8A584 PC1.2 0x00BA1928 PC1.1 0x00B6BDB0 PC1.0 0x00B52130 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSShaderPPLightingProperty, BSShaderLightingProperty);
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include <malloc.h>
#include "BSShared/BSTPersistentList.h"
#include <stdarg.h>
#include "Types.h"
#include "BSShader/GethitShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "BSShader/TallGrassShaderProperty.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESForm.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSTestObjects.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <mbstring.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "Oblivion/Misc/calendar.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/QuickKeysMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RechargeMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SigilStoneMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicLight.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include <stdexcept>
#include <string>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSBipNode.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/LipSynchAnim.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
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
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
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
#include "Oblivion/Pathfinding/PathAvoider.h"
#include <vector>
#include <xmmintrin.h>
#include "OblivionVersion.h"
// MemoryHeap.h is left out on purpose: its throw() operator new[] drops the
// EH state the retail constructor stores before each texture-array allocation.

// Forces the non-projective-shadow flag on every new per-pixel lighting property.
// GLOBAL PC1.2.1 0x00B45DA4 XB1.2.1 0x82A8A580 PC1.2 0x00BA1924 PC1.1 0x00B6BDAC PC1.0 0x00B5212C XB1.0 ?. Name src: inferred
bool g_bForceNonProjectiveShadows;

// FUNCTION PC1.2.1 0x007D94B0 XB1.2.1 0x826F2EB8 PC1.2 0x007E84F0 PC1.1 0x0087D580 PC1.0 0x0087D3B0 XB1.0 ?.
BSShaderPPLightingProperty::BSShaderPPLightingProperty()
{
    iTextureCount = 2;
    pspDiffuseTextures = new NiPointer<NiTexture>[2];
    pspDiffuseTextures[0] = 0;
    pspDiffuseTextures[1] = 0;
    pspNormalTextures = new NiPointer<NiTexture>[2];
    pspNormalTextures[0] = 0;
    pspNormalTextures[1] = 0;
    pspTexturesC4 = new NiPointer<NiTexture>[2];
    pspTexturesC4[0] = 0;
    pspTexturesC4[1] = 0;
    pbGlossMap = new UInt8[2];
    pbGlossMap[0] = 0;
    pbGlossMap[1] = 0;
#ifdef XENON
    pspTexturesC8 = new NiPointer<NiTexture>[2];
    pspTexturesC8[0] = 0;
    pspTexturesC8[1] = 0;
#endif
    pSpecularExponent = new UInt8[2];
    pSpecularExponent[0] = 30;
    pSpecularExponent[1] = 30;
    spTangentSpaceData = 0;
    spTexEffectData = 0;
    fRefractionPower = 0.0f;
    iRefractionFirePeriod = 0;
    bRefractionOverride = false;
    TextureClampMode = D3DTADDRESS_WRAP;
    pTextureSplatVertexData = 0;
    fWaterDepthCameraOffset = 1.0f;
    fEnvMapLODFade = 1.0f;
    if (g_bForceNonProjectiveShadows)
    {
        ulFlags |= 0x2000;
        iLastRenderPassState = 0;
    }
}

// FUNCTION PC1.2.1 0x007D7490 XB1.2.1 0x826F3198 PC1.2 0x007E64C0 PC1.1 0x0087B5E0 PC1.0 0x0087B410 XB1.0 ?.
BSShaderPPLightingProperty::~BSShaderPPLightingProperty()
{
    if (pspDiffuseTextures)
    {
        for (int i = 0; i < iTextureCount; i++)
        {
            pspDiffuseTextures[i] = 0;
            pspNormalTextures[i] = 0;
            pspTexturesC4[i] = 0;
#ifdef XENON
            pspTexturesC8[i] = 0;
#endif
        }
        delete[] pspDiffuseTextures;
        delete[] pspNormalTextures;
        delete[] pspTexturesC4;
        delete pbGlossMap;
        delete pSpecularExponent;
#ifdef XENON
        delete[] pspTexturesC8;
#endif
    }
    spTexEffectData = 0;
    fRefractionPower = 0.0f;
    pTextureSplatVertexData = 0;
    spTangentSpaceData = 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D9810 XB1.2.1 0x826F59A0 PC1.2 0x007E8850 PC1.1 0x0087D8D0 PC1.0 0x0087D700 XB1.0 ?.
NiObject* BSShaderPPLightingProperty::CreateClone(NiCloningProcess& arCloneData)
{
    BSShaderPPLightingProperty* pDest = new BSShaderPPLightingProperty;
    CopyMembers(pDest, arCloneData);
    return pDest;
}

// Texture file name, or null when the texture has none.
// Defined in BSShared/BSUtilities.cpp.
namespace BSUtilities { const char* GetTextureName(NiTexture* apTexture); }

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D9890 XB1.2.1 0x826F4FF8 PC1.2 0x007E88D0 PC1.1 0x0087D940 PC1.0 0x0087D770 XB1.0 ?.
void BSShaderPPLightingProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderLightingProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    if ((ulFlags & PPLSP_FLAG_FACEGENBLEND) > 0)
        apStrings->Add(NiGetViewerString("facegenblend", true));

    const char* pcName;
    if (!GetFlag(PPLSP_FLAG_LANDSCAPE))
    {
        pcName = BSUtilities::GetTextureName(pspDiffuseTextures[0]);
        if (pcName)
            apStrings->Add(NiGetViewerString("base diff", pcName));
        else
            apStrings->Add(NiGetViewerString("base diff", (const void*)pspDiffuseTextures[0]));
        pcName = BSUtilities::GetTextureName(pspNormalTextures[0]);
        if (pcName)
            apStrings->Add(NiGetViewerString("base normal", pcName));
        else
            apStrings->Add(NiGetViewerString("base normal", (const void*)pspNormalTextures[0]));
        NiTexture* pkMultiDiffuse = pspDiffuseTextures[1];
        if (pkMultiDiffuse)
        {
            pcName = BSUtilities::GetTextureName(pkMultiDiffuse);
            if (pcName)
                apStrings->Add(NiGetViewerString("multi diff", pcName));
            else
                apStrings->Add(NiGetViewerString("multi diff", (const void*)pspDiffuseTextures[1]));
        }
        NiTexture* pkMultiNormal = pspNormalTextures[1];
        if (pkMultiNormal)
        {
            pcName = BSUtilities::GetTextureName(pkMultiNormal);
            if (pcName)
                apStrings->Add(NiGetViewerString("multi normal", pcName));
            else
                apStrings->Add(NiGetViewerString("multi normal", (const void*)pspNormalTextures[1]));
        }
    }
    else if (GetFlag(PPLSP_FLAG_LANDSCAPE))
    {
        apStrings->Add(NiGetViewerString("landscape texturing", true));
        apStrings->Add(NiGetViewerString("landscape textures", iTextureCount));
        for (int i = 0; i < 9; i++)
        {
            if (pspDiffuseTextures[i] != 0)
            {
                pcName = BSUtilities::GetTextureName(pspDiffuseTextures[i]);
                if (pcName)
                    apStrings->Add(NiGetViewerString("base tex", pcName));
                else
                    apStrings->Add(NiGetViewerString("base tex", (const void*)pspDiffuseTextures[0]));
                NiTexture* pkNormal = pspNormalTextures[i];
                if (pkNormal)
                {
                    pcName = BSUtilities::GetTextureName(pkNormal);
                    if (pcName)
                        apStrings->Add(NiGetViewerString(" normal map", pcName));
                    else
                        apStrings->Add(NiGetViewerString(" normal map", (const void*)pspNormalTextures[i]));
                }
                if (pbGlossMap[i])
                    apStrings->Add(NiGetViewerString(" specular", true));
                NiTexture* pkGlow = pspTexturesC4[i];
                if (pkGlow)
                {
                    pcName = BSUtilities::GetTextureName(pkGlow);
                    if (pcName)
                        apStrings->Add(NiGetViewerString(" glow map", pcName));
                    else
                        apStrings->Add(NiGetViewerString(" glow map", (const void*)pspTexturesC4[i]));
                }
            }
        }
    }

    if (pspTexturesC4)
    {
        pcName = BSUtilities::GetTextureName(pspTexturesC4[0]);
        if (pcName)
            apStrings->Add(NiGetViewerString("glowmap texture", pcName));
        else
            apStrings->Add(NiGetViewerString("glowmap texture", (const void*)pspTexturesC4[0]));
    }
    if (!GetClampNI())
        apStrings->Add(NiGetViewerString("clamp", true));

    UInt32 uiFlags = ulFlags;
    if ((uiFlags & PPLSP_FLAG_REFRACTION) > 0)
    {
        apStrings->Add(NiGetViewerString("refraction power", fRefractionPower));
    }
    else if ((uiFlags & PPLSP_FLAG_REFRACTION_FIRE) > 0)
    {
        apStrings->Add(NiGetViewerString("refraction power", fRefractionPower));
        apStrings->Add(NiGetViewerString("refraction period", iRefractionFirePeriod));
    }
    if ((ulFlags & 1) > 0)
        apStrings->Add(NiGetViewerString("specular lod", fWaterDepthCameraOffset));
    if ((ulFlags & 0x80) > 0)
        apStrings->Add(NiGetViewerString("envmap lod", fEnvMapLODFade));

    if (spTexEffectData)
    {
        apStrings->Add(NiGetViewerString("spTexEffectData", (const void*)spTexEffectData));
        TextureEffectData* pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Fill Color R", pkData->CurrentFillColor.r));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Fill Color G", pkData->CurrentFillColor.g));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Fill Color R", pkData->CurrentFillColor.b));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Fill Color A", pkData->CurrentFillColor.a));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Edge Color R", pkData->CurrentRimColor.r));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Edge Color G", pkData->CurrentRimColor.g));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Edge Color R", pkData->CurrentRimColor.b));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Edge Color A", pkData->CurrentRimColor.a));
        pkData = spTexEffectData;
        apStrings->Add(NiGetViewerString("Edge Falloff", pkData->fEdgeExponent));
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D73B0 XB1.2.1 0x826F2A88 PC1.2 0x007E63E0 PC1.1 0x0087B500 PC1.0 0x0087B330 XB1.0 ?.
UInt32 BSShaderPPLightingProperty::GetClampNI()
{
    switch ((D3DTEXTUREADDRESS)TextureClampMode)
    {
    case D3DTADDRESS_WRAP:
        return 3;
    case D3DTADDRESS_CLAMP:
        return 0;
    }
    return 3;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D73D0 XB1.2.1 ? PC1.2 0x007E6400 PC1.1 0x0087B520 PC1.0 0x0087B350 XB1.0 ?.
void BSShaderPPLightingProperty::SetClampNI(NiTexturingProperty::ClampMode aClampMode)
{
    switch (aClampMode)
    {
    case 0:
        TextureClampMode = D3DTADDRESS_CLAMP;
        break;
    case 1:
    case 2:
    case 3:
        TextureClampMode = D3DTADDRESS_WRAP;
        break;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7730 XB1.2.1 0x826F30F8 PC1.2 0x007E6770 PC1.1 0x0087B880 PC1.0 0x0087B6B0 XB1.0 ?.
void BSShaderPPLightingProperty::SetDiffuseTexture(UInt32 aiIndex, NiTexture* apTexture)
{
    pspDiffuseTextures[aiIndex] = apTexture;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7790 XB1.2.1 0x826F3110 PC1.2 0x007E67D0 PC1.1 0x0087B8D0 PC1.0 0x0087B700 XB1.0 ?.
void BSShaderPPLightingProperty::SetNormalTexture(UInt32 aiIndex, NiTexture* apTexture)
{
    pspNormalTextures[aiIndex] = apTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D77F0 XB1.2.1 0x826F3140 PC1.2 0x007E6830 PC1.1 0x0087B920 PC1.0 0x0087B750 XB1.0 ?.
NiTexture* BSShaderPPLightingProperty::GetDiffuseTexture(UInt32 aiIndex)
{
    return pspDiffuseTextures[aiIndex];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D7800 XB1.2.1 0x826F3150 PC1.2 0x007E6840 PC1.1 0x0087B930 PC1.0 0x0087B760 XB1.0 ?.
NiTexture* BSShaderPPLightingProperty::GetNormalTexture(UInt32 aiIndex)
{
    return pspNormalTextures[aiIndex];
}

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x826F3128 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void BSShaderPPLightingProperty::SetXenonTexture(UInt32 auiIndex, NiTexture* apTexture)
{
    pspTexturesC8[auiIndex] = apTexture;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x826F3160 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiTexture* BSShaderPPLightingProperty::GetXenonTexture(UInt32 auiIndex)
{
    return pspTexturesC8[auiIndex];
}
#endif

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7810 XB1.2.1 0x826F3170 PC1.2 0x007E6850 PC1.1 0x0087B940 PC1.0 0x0087B770 XB1.0 ?.
NiTexture* BSShaderPPLightingProperty::GetGlowTexture(UInt32 aiIndex)
{
    return pspTexturesC4[aiIndex];
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7820 XB1.2.1 0x826F3180 PC1.2 0x007E6860 PC1.1 0x0087B950 PC1.0 0x0087B780 XB1.0 ?.
void BSShaderPPLightingProperty::SetGlowTexture(UInt32 aiIndex, NiTexture* apTexture)
{
    pspTexturesC4[aiIndex] = apTexture;
}

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D8B40 XB1.2.1 0x826F4750 PC1.2 0x007E7B80 PC1.1 0x0087CC80 PC1.0 0x0087CAB0 XB1.0 ?.
UInt16 BSShaderPPLightingProperty::GetNumberofPasses(NiGeometry* apGeometry)
{
    UInt32 count = 0;
    int iExtra = (!g_bHDRPassSelect && g_spCanopyShadowTexture && (BSShaderManager::iEnabledPasses & 0x20) && BSShaderManager::eShaderLevel >= 2) ? 1 : 0;
    GetRenderPasses(apGeometry, (UInt8)iExtra ? 0x2F : 0xF, &count, 0);
    return (UInt16)count;
}

// FUNCTION PC1.2.1 0x007D97F0 XB1.2.1 0x826F3568 PC1.2 0x007E8830 PC1.1 0x0087D8B0 PC1.0 0x0087D6E0 XB1.0 ?.
// (emitted with the vtable by the destructor below)
// FUNCTION PC1.2.1 0x007D79C0 XB1.2.1 0x826F2D90 PC1.2 0x007E6A00 PC1.1 0x0087BAD0 PC1.0 0x0087B900 XB1.0 ?.
BSShaderPPLightingProperty::TextureEffectData::~TextureEffectData()
{
    spTexture = 0;
}

// FUNCTION PC1.2.1 0x007D78A0 XB1.2.1 ? PC1.2 0x007E68E0 PC1.1 0x0087B9C0 PC1.0 0x0087B7F0 XB1.0 ?.
BSShaderPPLightingProperty::TextureEffectData::TextureEffectData()
{
    spTexture = 0;
    CurrentFillColor.r = 0.0f;
    CurrentFillColor.g = 0.0f;
    CurrentFillColor.b = 0.0f;
    CurrentFillColor.a = 0.0f;
    CurrentRimColor.r = 0.0f;
    CurrentRimColor.g = 0.0f;
    CurrentRimColor.b = 0.0f;
    CurrentRimColor.a = 0.0f;
    FillColor.r = 0.0f;
    FillColor.g = 0.0f;
    FillColor.b = 0.0f;
    FillColor.a = 0.0f;
    RimColor.r = 0.0f;
    RimColor.g = 0.0f;
    RimColor.b = 0.0f;
    RimColor.a = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    fTextureUOffset = 0.0f;
    fTextureVOffset = 0.0f;
    fEdgeExponent = 0.0f;
    fBoundDiameter = 0.0f;
    eSrcBlendMode = 2;
    eDestBlendMode = 1;
    eBlendOperation = 1;
    eZTestFunction = 3;
#else
    UInt32* puiType = &eSrcBlendMode;
    puiType[0] = 2;
    fTextureUOffset = 0.0f;
    puiType[1] = 1;
    fTextureVOffset = 0.0f;
    puiType[2] = 1;
    fEdgeExponent = 0.0f;
    puiType[3] = 3;
    fBoundDiameter = 0.0f;
#endif
}

// Builds "<path><suffix><ext>" from a texture path; relative paths get a Data prefix.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B4160 XB1.2.1 0x826C8468 PC1.2 0x007C2C60 PC1.1 0x0084EC60 PC1.0 0x0084CA50 XB1.0 ?.
void BSShaderManager::GetModifiedTextureFilename(char* apOut, const char* apPath, const char* apSuffix)
{
    char szExtension[12];
    char szPath[0x104];

    strcpy(szPath, apPath);
    *apOut = 0;
    char* pDot = strrchr(szPath, '.');
    char* pSlash = strrchr(szPath, '\\');
    char* pUnderscore = strrchr(szPath, '_');
    if (pSlash && pUnderscore && pUnderscore < pSlash)
        pUnderscore = 0;
#ifdef VIBLIVION_OBSE
    if (pUnderscore && OBSEHooks::IsPartName(szPath, pUnderscore))
        pUnderscore = 0;
#endif
    if (pDot)
    {
        strcpy(szExtension, pDot);
        if (pUnderscore)
            *pUnderscore = 0;
        *pDot = 0;
        if (szPath[0] == '\\' || szPath[1] == ':' || !_strnicmp(szPath, "data", 4))
            sprintf(apOut, "%s%s%s", szPath, apSuffix, szExtension);
        else
            sprintf(apOut, "Data\\%s%s%s", szPath, apSuffix, szExtension);
    }
}

// Extra data carrying the packed tangent-space vertex stream handed over to the additional geometry data.
// Type location src: inferred.
struct BSTangentStreamExtraData : public NiExtraData
{
    void* m_pvStream;       // 0C. Name src: inferred
    UInt32 uiStreamPad10;       // 10. Name src: inferred
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7F80 XB1.2.1 0x826F3988 PC1.2 0x007E6FC0 PC1.1 0x0087C030 PC1.0 0x0087BE60 XB1.0 ?.
NiAdditionalGeometryData* BSShaderPPLightingProperty::CreateRendererSpecificProperty(NiGeometry* apGeometry)
{
    BSTangentStreamExtraData* pExtra = 0;
    UInt32 uiCount = apGeometry->GetModelData()->GetVertexCount();
    NiAdditionalGeometryData* pData = new NiAdditionalGeometryData(uiCount);
    if (apGeometry->GetParent())
        pExtra = (BSTangentStreamExtraData*)apGeometry->GetParent()->GetExtraData("tex %");
    TangentSpaceData* pTangent = (TangentSpaceData*)spTangentSpaceData;
    SInt32 iBlocks = 0;
    if (spTangentSpaceData != 0 && pTangent->pTangentExtraData && pTangent->pBinormalExtraData)
        iBlocks = 2;
    if (pExtra)
        iBlocks += 2;
    pTangent = (TangentSpaceData*)spTangentSpaceData;
    if (spTangentSpaceData != 0 && pTangent->pTangentExtraData && pTangent->pBinormalExtraData)
    {
        pData->SetDataBlockCount(iBlocks > 2 ? iBlocks - 1 : iBlocks);
        pData->SetDataStreamCount(iBlocks);
        UInt32 uiSize = uiCount * 12;
        pData->SetDataBlock(0, (UInt8*)((TangentSpaceData*)spTangentSpaceData)->pTangentExtraData, uiSize, false);
        pData->SetDataStream(0, 0, 0, 3, uiCount, 12, 12);
        pData->SetDataBlock(1, (UInt8*)((TangentSpaceData*)spTangentSpaceData)->pBinormalExtraData, uiSize, false);
        pData->SetDataStream(1, 1, 0, 3, uiCount, 12, 12);
    }
    if (pExtra)
    {
        UInt8* pStream = (UInt8*)pExtra->m_pvStream;
        pTextureSplatVertexData = (float*)pStream;
        if (pStream)
            ulFlags |= PPLSP_FLAG_LANDSCAPE;
        else
            ulFlags &= ~PPLSP_FLAG_LANDSCAPE;
        iLastRenderPassState = 0;
        SInt32 iLast = iBlocks - 1;
        pData->SetDataBlock(iLast, pStream, uiCount << 5, false);
        pData->SetDataStream(iBlocks - 2, iLast, 0, 4, uiCount, 16, 32);
        pData->SetDataStream(iLast, iLast, 16, 4, uiCount, 16, 32);
        pExtra->uiStreamPad10 = 0;
        pExtra->m_pvStream = 0;
        apGeometry->RemoveExtraData("tex %");
    }
    return pData;
}

// Picks the shader type index of a geometry from its properties.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007D1920 XB1.2.1 0x826EA728 PC1.2 0x007E0750 PC1.1 0x0087A420 PC1.0 0x0087A250 XB1.0 ?.
#ifdef VIBLIVION
static bool AutoParallaxForMesh(NiGeometry* apGeometry, NiTexturingProperty* apTexturing, NiSourceTexture* apDiffuse);
#endif

UInt32 GetGeometryShaderType(NiGeometry* apGeometry, bool abFlag, bool abSkipPreCache)
{
    NiPropertyState* pState = apGeometry->GetPropertyState();
    if (!pState)
    {
        apGeometry->UpdateProperties();
        pState = apGeometry->GetPropertyState();
    }
    if (!apGeometry)
        return 0;
    if (apGeometry->IsParticlesGeom())
        return 0;
    NiTexturingProperty* pTexturing = pState->GetTexturing();
    if (!pTexturing)
        return 0;
    NiProperty* pNamed = apGeometry->GetProperty(NiProperty::MATERIAL);
    int bHideSecret = 0;
    if (pNamed && pNamed->GetName() && !_stricmp(pNamed->GetName(), "lava"))
        return 0x11;
    NiTexturingProperty::Map* pMap = pTexturing->GetBaseMap();
    if (!pMap)
        return 0;
    NiObject* pBase = pMap->GetTexture();
    if (!pBase)
        return 0;
    NiSourceTexture* pSource = (NiSourceTexture*)NiObject::DynamicCast(&NiSourceTexture::ms_RTTI, pBase);
    if (!pSource || !pSource->m_pcPlatformFilename)
        return 1;
    bool bSkip;
    {
        char szPath[0x104];
        BSShaderManager::GetModifiedTextureFilename(szPath, pSource->m_pcPlatformFilename, "_n");
        bSkip = !BSShaderManager::GetTexture(szPath, 1u, 1u) && !abFlag;
    }
    if (bSkip)
        return 0;
    if (pNamed && pNamed->GetName() && !_strnicmp(pNamed->GetName(), "hair", 4))
    {
        if (BSShaderManager::b30Shaders || BSShaderManager::eShaderLevel >= 5)
            return 0x1A;
        return 1;
    }
    if (BSShaderManager::eShaderLevel >= 2 && pNamed && !_stricmp(pNamed->GetName(), "skin"))
    {
        NiMaterialProperty* pMaterial = (NiMaterialProperty*)pNamed;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (pMaterial->GetShineness() < 1.0)
#else
        if (pMaterial->GetShineness() < 1.0f)
#endif
            pMaterial->SetShineness(4.0f);
        return 0xE;
    }
    if (pTexturing->GetApplyMode() == NiTexturingProperty::APPLY_MODULATE_2X)
        return 0xF;
#ifdef VIBLIVION
    // the parallax passes only draw with the parallax shader, so it has to be chosen here, not just flagged later
    if (AutoParallaxForMesh(apGeometry, pTexturing, pSource))
        return 0xF;
#endif
    NiProperty* pAlpha = apGeometry->GetProperty(NiProperty::ALPHA);
    NiProperty* pDyn = apGeometry->GetProperty(NiProperty::MATERIAL);
    int iDyn = pDyn ? _strnicmp(pDyn->GetName(), "dynalpha", 7) : -1;
    bool bDefault;
    if (!pAlpha && iDyn)
        bDefault = false;
    else
    {
        if (!pAlpha)
        {
            NiAlphaProperty* pNew = new NiAlphaProperty;
            pNew->SetAlphaBlending(false);
            pAlpha = pNew;
        }
        bDefault = ((NiAlphaProperty*)pAlpha)->GetAlphaBlending() || !iDyn;
    }
    if (bDefault)
    {
        if (BSShaderManager::b30Shaders)
            return 0x1A;
    }
    else if (BSShaderManager::b30Shaders)
    {
        for (NiTimeController* pCtl = apGeometry->GetControllers(); pCtl; pCtl = pCtl->GetNext())
        {
            if (NiRTTI::IsObjectOfRTTIType(&NiGeomMorpherController::ms_RTTI, pCtl))
                return 0x1A;
        }
    }
    const char* pcName = apGeometry->GetName();
    if (pcName && strncmp(pcName, "Block", 5))
        strncmp(pcName, "STBB", 4);
    return 1;
}

// Loads the normal, glow and height maps that sit next to a diffuse texture.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007D8160 XB1.2.1 0x826F3BC0 PC1.2 0x007E71A0 PC1.1 0x0087C220 PC1.0 0x0087C050 XB1.0 ?.
void BSShaderPPLightingProperty::LoadTextures(const char* apDiffuse, bool abLoad, const char* apGlow)
{
    const char* pcPath = apDiffuse;
    char szPath[0x104];
    BSShaderManager::GetModifiedTextureFilename(szPath, pcPath, "_n");
    if (szPath[0])
    {
        pspNormalTextures[0] = BSShaderManager::GetTexture(szPath, abLoad, 1);
    }
    if (apGlow)
    {
        BSShaderManager::GetModifiedTextureFilename(szPath, apGlow, "_n");
        if (szPath[0])
        {
            pspNormalTextures[1] = BSShaderManager::GetTexture(szPath, abLoad, 1);
        }
    }
    BSShaderManager::GetModifiedTextureFilename(szPath, pcPath, "_g");
    if (szPath[0])
    {
        NiPointer<NiTexture> spGlow = BSShaderManager::GetTexture(szPath, abLoad, 1);
        SetGlowTexture(0, spGlow);
    }
    if ((ulFlags & PPLSP_FLAG_HAIR) > 0)
    {
        BSShaderManager::GetModifiedTextureFilename(szPath, pcPath, "_hl");
        if (szPath[0])
        {
            NiPointer<NiTexture> spTexture = BSShaderManager::GetTexture(szPath, abLoad, 1);
            SetDiffuseTexture(1, spTexture);
        }
    }
    if (!((ulFlags & PPLSP_FLAG_EYEREFLECT) > 0))
    {
        bool bAlpha = (ulFlags & 0x80) > 0;
        NiTexture* pNormal = pspNormalTextures[0];
        if (pNormal && (pNormal->m_pkRendererData ? pNormal->m_pkRendererData->GetPixelFormat() : 0))
        {
            const NiPixelFormat* pFormat = pNormal->m_pkRendererData ? pNormal->m_pkRendererData->GetPixelFormat() : 0;
            UInt32 eFormat = pFormat->GetFormat();
            bAlpha |= eFormat == 5 || eFormat == 6 || eFormat == 1;
        }
        SetFlag(1, bAlpha);
        NiTexture* pSecond = pspNormalTextures[1];
        bool bSecondAlpha = false;
        if (pSecond && (pSecond->m_pkRendererData ? pSecond->m_pkRendererData->GetPixelFormat() : 0))
        {
            const NiPixelFormat* pFormat = pSecond->m_pkRendererData ? pSecond->m_pkRendererData->GetPixelFormat() : 0;
            UInt32 eFormat = pFormat->GetFormat();
            bSecondAlpha |= eFormat == 5 || eFormat == 6 || eFormat == 1;
        }
        SetFlag(0x10, bSecondAlpha);
        for (SInt32 i = 0; i < iTextureCount; i++)
        {
            NiTexture* pTexture = pspNormalTextures[i];
            if (pTexture && (pTexture->m_pkRendererData ? pTexture->m_pkRendererData->GetPixelFormat() : 0))
            {
                const NiPixelFormat* pFormat = pTexture->m_pkRendererData ? pTexture->m_pkRendererData->GetPixelFormat() : 0;
                UInt32 eFormat = pFormat->GetFormat();
                bool bGloss = false;
                bGloss |= eFormat == 5 || eFormat == 6 || eFormat == 1;
                pbGlossMap[i] = bGloss;
            }
        }
    }
    NiTexture* pDiffuse = pspDiffuseTextures[0];
    bool bDiffuseAlpha = false;
    if (pDiffuse && (pDiffuse->m_pkRendererData ? pDiffuse->m_pkRendererData->GetPixelFormat() : 0))
    {
        const NiPixelFormat* pFormat = pDiffuse->m_pkRendererData ? pDiffuse->m_pkRendererData->GetPixelFormat() : 0;
        UInt32 eFormat = pFormat->GetFormat();
        bDiffuseAlpha |= eFormat == 5 || eFormat == 6 || eFormat == 1;
    }
    SetFlag(0x100, bDiffuseAlpha && !((ulFlags & PPLSP_FLAG_PARALLAX) > 0));
    iLastRenderPassState = 0;
    SetFlag(8, pspDiffuseTextures[1] != 0);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7AD0 XB1.2.1 0x826F35F0 PC1.2 0x007E6B10 PC1.1 0x0087BBD0 PC1.0 0x0087BA00 XB1.0 ?.
void BSShaderPPLightingProperty::CopyMembers(BSShaderPPLightingProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderLightingProperty::CopyMembers(pDest, arCloneData);
    if (pDest->iTextureCount != iTextureCount)
    {
        delete[] pDest->pspDiffuseTextures;
        delete[] pDest->pspNormalTextures;
        delete[] pDest->pspTexturesC4;
        delete[] pDest->pbGlossMap;
        delete[] pDest->pSpecularExponent;
#ifdef XENON
        delete[] pDest->pspTexturesC8;
#endif
        pDest->pspDiffuseTextures = new NiPointer<NiTexture>[iTextureCount];
        pDest->pspNormalTextures = new NiPointer<NiTexture>[iTextureCount];
        pDest->pspTexturesC4 = new NiPointer<NiTexture>[iTextureCount];
        pDest->pbGlossMap = new UInt8[iTextureCount];
        pDest->pSpecularExponent = new UInt8[iTextureCount];
#ifdef XENON
        pDest->pspTexturesC8 = new NiPointer<NiTexture>[iTextureCount];
#endif
        pDest->iTextureCount = iTextureCount;
    }
    for (SInt32 i = 0; i < iTextureCount; i++)
    {
        pDest->pspDiffuseTextures[i] = pspDiffuseTextures[i];
        pDest->pspNormalTextures[i] = pspNormalTextures[i];
        pDest->pspTexturesC4[i] = pspTexturesC4[i];
        pDest->pbGlossMap[i] = pbGlossMap[i];
        pDest->pSpecularExponent[i] = pSpecularExponent[i];
#ifdef XENON
        pDest->pspTexturesC8[i] = pspTexturesC8[i];
#endif
    }
    pDest->spTangentSpaceData = spTangentSpaceData;
    pDest->usLandscapeTextures = usLandscapeTextures;
    pDest->TextureClampMode = TextureClampMode;
    pDest->spTexEffectData = spTexEffectData;
    pDest->bRefractionOverride = bRefractionOverride;
    pDest->fRefractionPower = fRefractionPower;
    pDest->iRefractionFirePeriod = iRefractionFirePeriod;
    pDest->pTextureSplatVertexData = pTextureSplatVertexData;
    pDest->pHairTintColor = pHairTintColor;
}

// GLOBAL PC1.2.1 0x00B42EB0 XB1.2.1 0x82A873F4 PC1.2 0x00B9E9F0 PC1.1 0x00B68E50 PC1.0 0x00B4F198 XB1.0 ?. Name src: FNV PDB
ShadowSceneLight* BSShaderManager::pShadowMapLight;

// Lighting pass list: picks the pass set for the render mode and updates the specular and
// environment fades from the camera distance.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D85D0 XB1.2.1 0x826F40C0 PC1.2 0x007E7610 PC1.1 0x0087C6B0 PC1.0 0x0087C4E0 XB1.0 ?.
BSShaderProperty::RenderPassList* BSShaderPPLightingProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses,
    UInt32* asCount, bool abUpdateList)
{
    NiPropertyState* ppropertyState = ((NiGeometry*)apGeom)->GetPropertyState();
    UInt16 usMode = (UInt16)BSShaderManager::usRenderMode;
    UInt32 uiState = (usMode << 8) | aiEnabledPasses;
    if (usMode == 5)
    {
        GetFirstActiveLight();
        if (pDepthMapRenderPassList.GetSize())
        {
            RenderPass* pPass = pDepthMapRenderPassList.GetHead();
            if (pPass->ucMaxNumLights > 0)
                pPass->ppSceneLights[0] = BSShaderManager::pShadowMapLight;
        }
        if (!pDepthMapRenderPassList.GetSize() && (UInt8)abUpdateList && ppropertyState)
        {
            pDepthMapRenderPassList.RemoveAll();
            NiAlphaProperty* pAlpha = (NiAlphaProperty*)apGeom->GetProperty(NiProperty::ALPHA);
            if (!pAlpha)
                pAlpha = ppropertyState->GetAlpha();
            bool bAlpha = pAlpha && pAlpha->GetAlphaTesting();
            AddDepthMapPass_2x(apGeom, apGeom->GetSkinInstance() != 0, bAlpha);
        }
        return &pDepthMapRenderPassList;
    }
    if (usMode == 6)
    {
        if (!pLocalMapRenderPassList.GetSize())
            AddLocalMapPass_2x(apGeom, (ulFlags & 2) > 0, (ulFlags & PPLSP_FLAG_LOCALMAP_CLEAR) > 0);
        return &pLocalMapRenderPassList;
    }
    float fSpecular = fWaterDepthCameraOffset;
    float fEnvironment = fEnvMapLODFade;
    bool bEnv = (ulFlags & 0x80) > 0 && BSShaderManager::fEyeEnvMapLODEnd > 0.0f;
    bool bSpec = (ulFlags & 1) > 0 && BSShaderManager::fSpecularLODEnd > 0.0f;
    if (bEnv || bSpec)
    {
        NiBound kbound = apGeom->GetWorldBound();
        NiPoint3 kCenter = kbound.m_kCenter;
        NiPoint3 kEye(BSShaderLightingProperty::pShaderLightConstants[28].r, BSShaderLightingProperty::pShaderLightConstants[28].g, BSShaderLightingProperty::pShaderLightConstants[28].b);
        NiPoint3 keyepos = kCenter - kEye;
        float fDist = sqrtf(keyepos.x * keyepos.x + keyepos.y * keyepos.y + keyepos.z * keyepos.z) - kbound.m_fRadius;
        if (bEnv)
        {
            if ((ulFlags & PPLSP_FLAG_EYEREFLECT) > 0)
            {
                if (BSShaderManager::fEyeEnvMapLODStartFade > fDist || BSShaderManager::fEyeEnvMapLODEnd == 0.0f)
                    fEnvironment = 1.0f;
                else if (BSShaderManager::fEyeEnvMapLODEnd <= fDist)
                    fEnvironment = 0.0f;
                else
                {
                    float fT = (fDist - BSShaderManager::fEyeEnvMapLODStartFade) / (BSShaderManager::fEyeEnvMapLODEnd - BSShaderManager::fEyeEnvMapLODStartFade);
                    if (fT < 1.0f)
                        fEnvironment = 1.0f - fT;
                    else
                        fEnvironment = 0.0f;
                }
            }
            else
            {
                if (BSShaderManager::fEnvMapLODStartFade > fDist || BSShaderManager::fEnvMapLODEnd == 0.0f)
                    fEnvironment = 1.0f;
                else if (BSShaderManager::fEnvMapLODEnd <= fDist)
                    fEnvironment = 0.0f;
                else
                {
                    float fT = (fDist - BSShaderManager::fEnvMapLODStartFade) / (BSShaderManager::fEnvMapLODEnd - BSShaderManager::fEnvMapLODStartFade);
                    if (fT < 1.0f)
                        fEnvironment = 1.0f - fT;
                    else
                        fEnvironment = 0.0f;
                }
            }
        }
        if (bSpec)
        {
            if (BSShaderManager::fSpecularLODStartFade > fDist || BSShaderManager::fSpecularLODEnd == 0.0f)
                fSpecular = 1.0f;
            else if (BSShaderManager::fSpecularLODEnd <= fDist)
                fSpecular = 0.0f;
            else
            {
                float fT = (fDist - BSShaderManager::fSpecularLODStartFade) / (BSShaderManager::fSpecularLODEnd - BSShaderManager::fSpecularLODStartFade);
                if (fT < 1.0f)
                    fSpecular = 1.0f - fT;
                else
                    fSpecular = 0.0f;
            }
        }
        if ((0.0f == fSpecular && 0.0f < this->fWaterDepthCameraOffset) || (0.0f < fSpecular && 0.0f == this->fWaterDepthCameraOffset) || (0.0f == fEnvironment && 0.0f < fEnvMapLODFade) || (0.0f < fEnvironment && 0.0f == fEnvMapLODFade))
            iLastRenderPassState = 0;
    }
    this->fWaterDepthCameraOffset = fSpecular;
    fEnvMapLODFade = fEnvironment;
    if (ppropertyState)
        SetAlpha(ppropertyState->GetMaterial()->GetAlpha());
    if (ulFlags & PPLSP_FLAG_DYNAMICALPHA)
    {
        float fMatAlpha = ppropertyState ? ppropertyState->GetMaterial()->GetAlpha() : 1.0f;
        NiAlphaProperty* pAlpha = (NiAlphaProperty*)apGeom->GetProperty(NiProperty::ALPHA);
        if (fMatAlpha == 1.0f)
        {
            if (pAlpha && pAlpha->GetAlphaBlending())
            {
                pAlpha->SetAlphaBlending(false);
                iLastRenderPassState = 0;
            }
        }
        else if (fMatAlpha > 0.0f && pAlpha && !pAlpha->GetAlphaBlending())
        {
            pAlpha->SetAlphaBlending(true);
            iLastRenderPassState = 0;
        }
        fAlpha = fMatAlpha;
    }
    if (iLastRenderPassState != uiState || !(UInt8)abUpdateList)
    {
        UInt16* pusCount = (UInt16*)asCount;
        if ((UInt8)abUpdateList)
        {
            ClearRenderPasses();
            if (0.0f == fAlpha)
                return &pRenderPassList;
            iLastRenderPassState = uiState;
        }
        else
            *pusCount = 0;
        if (BSShaderManager::eShaderLevel == 1)
            GetRenderPasses_1x(apGeom, aiEnabledPasses, pusCount, (UInt8)abUpdateList);
        else if (BSShaderManager::eShaderLevel >= 2)
            GetRenderPasses_2x(apGeom, aiEnabledPasses, pusCount, (UInt8)abUpdateList);
        if (BSShaderManager::GetShadows())
        {
            if (!(UInt8)abUpdateList)
                return &pRenderPassList;
            if (ppropertyState)
            {
                NiAlphaProperty* pAlpha = (NiAlphaProperty*)apGeom->GetProperty(NiProperty::ALPHA);
                if (!pAlpha)
                    pAlpha = ppropertyState->GetAlpha();
                bool bAlpha = pAlpha && pAlpha->GetAlphaTesting();
                AddDepthMapPass_2x(apGeom, apGeom->GetSkinInstance() != 0, bAlpha);
            }
        }
        if ((UInt8)abUpdateList && pRenderPassList.GetSize() > 0 && pRenderPassList.GetTail())
            pRenderPassList.GetTail()->bFirstPass = true;
    }
    return &pRenderPassList;
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);
extern void* FormHeap_Allocate(size_t auiSize);
extern void FormHeap_Free(void* apMemory);

// GLOBAL PC1.2.1 0x00B2C688 XB1.2.1 ? PC1.2 0x00B27518 PC1.1 0x00AE75A4 PC1.0 0x00AD1F8C XB1.0 ?. Name src: inferred
NiPoint3 g_akBillboardTangents[4] = {
    NiPoint3(1.0f, 0.0f, 0.0f),
    NiPoint3(1.0f, 0.0f, 0.0f),
    NiPoint3(1.0f, 0.0f, 0.0f),
    NiPoint3(1.0f, 0.0f, 0.0f),
};
// GLOBAL PC1.2.1 0x00B2C6B8 XB1.2.1 ? PC1.2 0x00B27548 PC1.1 0x00AE75D4 PC1.0 0x00AD1FBC XB1.0 ?. Name src: inferred
NiPoint3 g_akBillboardBinormals[4] = {
    NiPoint3(0.0f, 0.0f, -1.0f),
    NiPoint3(0.0f, 0.0f, -1.0f),
    NiPoint3(0.0f, 0.0f, -1.0f),
    NiPoint3(0.0f, 0.0f, -1.0f),
};
// GLOBAL PC1.2.1 0x00B2C6E8 XB1.2.1 ? PC1.2 0x00B27578 PC1.1 0x00AE7604 PC1.0 0x00AD1FEC XB1.0 ?. Name src: inferred
NiPoint3 g_akBillboardNormals[4] = {
    NiPoint3(0.0f, 1.0f, 0.0f),
    NiPoint3(0.0f, 1.0f, 0.0f),
    NiPoint3(0.0f, 1.0f, 0.0f),
    NiPoint3(0.0f, 1.0f, 0.0f),
};

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 GetTextureMipmapLevels(NiTexture* apTexture)
{
    return ((NiDX9TextureData*)apTexture->GetRendererData())->GetLevels();
}

// Reads the geometry's tangent space, texturing and alpha setup into the property flags.
// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007DA220 XB1.2.1 0x826F59F0 PC1.2 0x007E9260 PC1.1 0x0087E2B0 PC1.0 0x0087E0E0 XB1.0 ?.
bool BSShaderPPLightingProperty::SetupGeometry(NiGeometry* apGeometry)
{
    NiPropertyState* ppropstate = ((NiGeometry*)apGeometry)->GetPropertyState();
    if (!ppropstate)
    {
        apGeometry->UpdateProperties();
        ppropstate = ((NiGeometry*)apGeometry)->GetPropertyState();
    }
    if (!spTangentSpaceData && !((ulFlags & PPLSP_FLAG_MODELSPACENORMALS) > 0))
    {
        NiGeometryData* pData = apGeometry->GetModelData();
        if (!NiIsKindOf(BSPackedAdditionalGeometryData, pData ? pData->GetAdditionalGeometryData() : 0))
        {
            spTangentSpaceData = BSShaderManager::CreateTangentSpaceSimple(apGeometry);
            if (!spTangentSpaceData)
            {
                NiPointer<NiProperty> spDetached = apGeometry->RemoveProperty(6);
                return false;
            }
        }
    }
    if (spTangentSpaceData)
    {
        UInt16 usVerts = apGeometry->GetModelData()->GetVertexCount();
        bool bFixed = false;
        for (int i = 0; i < usVerts; ++i)
        {
            const NiPoint3& kBinormal = spTangentSpaceData->pBinormalExtraData[i];
            if (kBinormal == NiPoint3::ZERO)
            {
                spTangentSpaceData->pBinormalExtraData[i] = NiPoint3::UNIT_X;
                bFixed = true;
            }
            const NiPoint3& kTangent = spTangentSpaceData->pTangentExtraData[i];
            if (kTangent == NiPoint3::ZERO)
            {
                spTangentSpaceData->pTangentExtraData[i] = NiPoint3::UNIT_Y;
                bFixed = true;
            }
        }
        if (bFixed && BSShaderManager::bReportBadTangentSpace)
        {
            char szText[500];
            NiNode* pParent = apGeometry->GetParent();
            if (pParent)
                sprintf(szText, "Invalid tangent space data in %s : %s", pParent->GetName(), apGeometry->GetName());
            else
                sprintf(szText, "Invalid tangent space data in NULL : %s", apGeometry->GetName());
            if (g_pfnShaderLog)
                g_pfnShaderLog(szText, 0);
        }
    }
    NiTexturingProperty* pTexturing = ppropstate->GetTexturing();
    NiProperty* pNamed = apGeometry->GetProperty(NiProperty::MATERIAL);
    const char* pcName = pNamed ? pNamed->GetName() : 0;
    if (pcName)
    {
        if (!_stricmp(pcName, "right eye") || !_stricmp(pcName, "left eye"))
        {
            ulFlags = (ulFlags & ~1) | 0x20000;
            iLastRenderPassState = 0;
        }
        else if (!_stricmp(pcName, "envmap2"))
        {
            ulFlags |= PPLSP_FLAG_ARMORREFLECT;
            iLastRenderPassState = 0;
        }
        else
        {
            if (!_strnicmp(pcName, "refract", 7))
            {
                UInt32 uiLen = strlen(pNamed->GetName()) + 1;
                char* pcCopy = (char*)FormHeap_Allocate(uiLen);
                strcpy(pcCopy, pNamed->GetName());
                char* pcToken = strtok(pcCopy, " ");
                if (pcToken)
                {
                    bool bRefract = !_stricmp(pcToken, "Refract");
                    bool bRefractF = !_stricmp(pcToken, "RefractF");
                    if (bRefract || bRefractF)
                    {
                        if (bRefractF)
                            ulFlags |= PPLSP_FLAG_REFRACTION_FIRE;
                        else
                            ulFlags |= PPLSP_FLAG_REFRACTION;
                        iLastRenderPassState = 0;
                        bRefractionOverride = true;
                        NiProperty* pAlpha = apGeometry->GetProperty(NiProperty::ALPHA);
                        if (pAlpha)
                            ((NiAlphaProperty*)pAlpha)->SetAlphaBlending(false);
                    }
                }
                FormHeap_Free(pcCopy);
            }
            else if (!_strnicmp(pcName, "dynalpha", 8))
            {
                ulFlags |= PPLSP_FLAG_DYNAMICALPHA;
                iLastRenderPassState = 0;
                NiProperty* pAlpha = apGeometry->GetProperty(NiProperty::ALPHA);
                if (!pAlpha)
                {
                    NiAlphaProperty* pNew = new NiAlphaProperty;
                    pNew->SetAlphaBlending(false);
                    apGeometry->AttachProperty(pNew);
                }
                else
                {
                    NiProperty* pClone = (NiProperty*)pAlpha->Clone();
                    apGeometry->DetachProperty(pAlpha);
                    apGeometry->AttachProperty(pClone);
                }
            }
            else if (!_strnicmp(pcName, "HideSecret", 10))
            {
                ulFlags |= PPLSP_FLAG_LOCALMAP_CLEAR;
                iLastRenderPassState = 0;
                pspDiffuseTextures[0] = (NiTexture*)g_spHideSecretTexture;
                SetClampNI(NiTexturingProperty::WRAP_S_WRAP_T);
                pTexturing = 0;
            }
            else if (!_strnicmp(pcName, "hair", 5) && !apGeometry->GetSkinInstance())
            {
                ulFlags |= 0x40001;
                iLastRenderPassState = 0;
                NiProperty* pAlpha = apGeometry->GetProperty(NiProperty::ALPHA);
                if (pAlpha && BSShaderManager::eShaderLevel < 5)
                {
                    ((NiAlphaProperty*)pAlpha)->SetAlphaBlending(false);
                    ((NiAlphaProperty*)pAlpha)->SetTestRef(0x80);
                }
            }
        }
    }
    if (pTexturing)
    {
        // Decal texturing only ever sets the flag.
        bool bDecal = pTexturing->GetApplyMode() == NiTexturingProperty::APPLY_REPLACE_AND_ALPHA || (ulFlags & 0x80) > 0;
        if (bDecal)
            ulFlags |= 0x80;
        else
            ulFlags &= ~0x80;
        iLastRenderPassState = 0;
        NiTexturingProperty::Map* pBase = pTexturing->GetBaseMap();
        SetClampNI(pBase ? pBase->GetClampMode() : NiTexturingProperty::WRAP_S_WRAP_T);
        if (pTexturing->GetApplyMode() == NiTexturingProperty::APPLY_MODULATE_2X)
            ulFlags |= PPLSP_FLAG_PARALLAX;
        else
            ulFlags &= ~PPLSP_FLAG_PARALLAX;
        iLastRenderPassState = 0;
        NiTexturingProperty::Map* pGlow = 0;
        if (pTexturing->IsMultiTexture())
        {
            ulFlags |= 8;
            iLastRenderPassState = 0;
            int iCount = pTexturing->GetDecalMapCount();
            if (iCount > 0)
            {
                for (int i = 0; !pGlow && i < iCount; ++i)
                    pGlow = pTexturing->GetDecalMap(i);
            }
            else
            {
                if ((ulFlags & 8) > 0)
                    ulFlags |= 8;
                else
                    ulFlags &= ~8;
                iLastRenderPassState = 0;
            }
            if (pGlow)
            {
                pspDiffuseTextures[1] = pGlow->GetTexture();
                if (pspDiffuseTextures[1])
                {
                    NiSourceTexture* pSource = NiDynamicCast(NiSourceTexture, (NiTexture*)pspDiffuseTextures[1]);
                    NiDX9TextureData* pRenderData = (NiDX9TextureData*)pspDiffuseTextures[1]->GetRendererData();
                    if (pRenderData && pRenderData->GetLevels() <= 1)
                    {
                        char szText[500];
                        if (pSource)
                            sprintf(szText, "TEXTURE ERROR : texture does not contain mipmaps & will not be used : %s", pSource->GetPlatformSpecificFilename());
                        else
                            sprintf(szText, "TEXTURE ERROR : texture does not contain mipmaps & will not be used : NOTASOURCETEXTURE");
                        pspDiffuseTextures[1] = 0;
                    }
                }
            }
        }
        pBase = pTexturing->GetBaseMap();
        NiTexture* pBaseTexture = pBase ? pBase->GetTexture() : 0;
        NiSourceTexture* pGlowSource = pGlow ? NiDynamicCast(NiSourceTexture, pGlow->GetTexture()) : 0;
        if (pBaseTexture)
        {
            pspDiffuseTextures[0] = pBaseTexture;
            NiSourceTexture* pDiffuse = NiDynamicCast(NiSourceTexture, (NiTexture*)pspDiffuseTextures[0]);
            NiDX9TextureData* pRenderData = (NiDX9TextureData*)pspDiffuseTextures[0]->GetRendererData();
            if (pDiffuse)
            {
                const char* pcFile = pDiffuse->GetPlatformSpecificFilename();
                const char* pcGlowFile = pGlowSource ? pGlowSource->GetPlatformSpecificFilename() : 0;
                if (pcFile)
                    LoadTextures(pcFile, 1, pcGlowFile);
            }
            if (pRenderData && pRenderData->GetLevels() <= 1)
            {
                char szText[500];
                if (pDiffuse)
                    sprintf(szText, "TEXTURE ERROR : texture does not contain mipmaps & will not be used : %s", pDiffuse->GetPlatformSpecificFilename());
                else
                    sprintf(szText, "TEXTURE ERROR : texture does not contain mipmaps & will not be used : NOTASOURCETEXTURE");
                pspDiffuseTextures[0] = 0;
            }
        }
    }
    NiProperty* pAlpha = apGeometry->GetProperty(NiProperty::ALPHA);
    if (pAlpha && ((NiAlphaProperty*)pAlpha)->GetAlphaBlending())
    {
        ulFlags |= 0x40;
        iLastRenderPassState = 0;
    }
    NiGeometryData* pData = apGeometry->GetModelData();
    if (!pData || !pData->GetAdditionalGeometryData())
    {
        NiAdditionalGeometryData* pAddData = CreateRendererSpecificProperty(apGeometry);
        apGeometry->GetModelData()->SetAdditionalGeometryData(pAddData);
    }
    NiProperty* pEffect = apGeometry->GetProperty(NiProperty::TEXTURING);
    if (pEffect)
        apGeometry->DetachProperty(pEffect);
    // Skinning only ever sets the flag.
    if (apGeometry->GetSkinInstance() || (ulFlags & 2))
        ulFlags |= 2;
    else
        ulFlags &= ~2;
    iLastRenderPassState = 0;
#ifdef VIBLIVION
    if (pTexturing && WantsAutoParallax(apGeometry, pcName))
    {
        ulFlags |= PPLSP_FLAG_PARALLAX;
        SetFlag(0x100, false);  // as for parallax set in the mesh: the diffuse alpha is height, not a mask
        iLastRenderPassState = 0;
    }
#endif
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00854B70 XB1.2.1 0x8275D818 PC1.2 0x00863FA0 PC1.1 0x009042D0 PC1.0 0x00904100 XB1.0 ?.
void BSShaderProperty::AddTextureEffectPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apFlag, bool abAlt)
{
    if (abAlt)
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXEFFECT_S, *apFlag, 0, 0);
            pRenderPassList.AddTail(pPass);
            *apFlag = 0;
        }
        else
        {
            ++*apCount;
            *apFlag = 0;
        }
    }
    else if (abAdd == true)
    {
        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXEFFECT, *apFlag, 0, 0);
        pRenderPassList.AddTail(pPass);
        *apFlag = 0;
    }
    else
    {
        ++*apCount;
        *apFlag = 0;
    }
}

// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

#ifdef VIBLIVION
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Settings/XINISetting.h"
#include <mutex>
#include <string>
#include <unordered_map>

// Parallax for meshes their NIF doesn't ask it of, when the diffuse texture's alpha holds a height map: parallax
// texture packs then work without patched meshes (TES4AutoParallaxer and the like).
SettingT<INISettingCollection> bAutoParallax("bAutoParallax:Display", true);

// The alpha of one small mip level of a DDS: a height map has mostly mid greys; a transparency mask, a flat or an
// empty alpha hasn't.
static bool LooksLikeHeight(const char* apFile)
{
    BSFile* pFile = FileFinder::GetBSFile(apFile, NiFile::READ_ONLY, 0x2800);
    if (!pFile)
        return false;
    bool bHeight = false;
    UInt8 aHead[128];
    NiFile* pNi = (NiFile*)pFile;
    if (pNi->Read(aHead, 128) == 128 && !memcmp(aHead, "DDS ", 4))
    {
        auto U32 = [&](int i) { UInt32 u; memcpy(&u, aHead + i, 4); return u; };
        UInt32 uiH = U32(12), uiW = U32(16), uiMips = U32(28) ? U32(28) : 1;
        UInt32 uiPFFlags = U32(80), uiFourCC = U32(84), uiBits = U32(88), uiAlphaMask = U32(104);
        int iKind = uiFourCC == MAKEFOURCC('D', 'X', 'T', '5')   ? 5
                    : uiFourCC == MAKEFOURCC('D', 'X', 'T', '3') ? 3
                    : !(uiPFFlags & 4) && (uiPFFlags & 1) && uiBits == 32 && uiAlphaMask == 0xFF000000u ? 32
                                                                                                         : 0;
        if (iKind && uiW && uiH)
        {
            // the largest level no wider than 64
            UInt32 uiOffset = 128, w = uiW, h = uiH, uiLevel = 0;
            auto Size = [&](UInt32 aw, UInt32 ah) {
                return iKind == 32 ? aw * ah * 4 : ((aw + 3) / 4) * ((ah + 3) / 4) * 16;
            };
            while (uiLevel + 1 < uiMips && (w > 64 || h > 64))
            {
                uiOffset += Size(w, h);
                w = w > 1 ? w / 2 : 1, h = h > 1 ? h / 2 : 1;
                ++uiLevel;
            }
            std::string kData(Size(w, h), '\0');
            pNi->Seek(uiOffset, NiFile::ms_iSeekSet);
            if (w * h >= 64 && pNi->Read(&kData[0], (UInt32)kData.size()) == kData.size())
            {
                const UInt8* p = (const UInt8*)kData.data();
                UInt32 n = 0, uiMid = 0;
                double fSum = 0, fSq = 0;
                auto Add = [&](int a) {
                    ++n;
                    uiMid += a >= 16 && a <= 239;
                    fSum += a;
                    fSq += (double)a * a;
                };
                if (iKind == 32)
                    for (UInt32 i = 0; i < w * h; ++i)
                        Add(p[i * 4 + 3]);
                else
                    for (size_t b = 0; b + 16 <= kData.size(); b += 16)
                    {
                        const UInt8* k = p + b;
                        if (iKind == 3)
                            for (int i = 0; i < 16; ++i)
                                Add(((k[i / 2] >> (i % 2 * 4)) & 15) * 17);
                        else
                        {
                            int a[8] = {k[0], k[1]};
                            for (int i = 2; i < 8; ++i)
                                a[i] = a[0] > a[1] ? ((8 - i) * a[0] + (i - 1) * a[1]) / 7
                                       : i < 6     ? ((6 - i) * a[0] + (i - 1) * a[1]) / 5
                                                   : (i == 6 ? 0 : 255);
                            unsigned long long uiBits48 = 0;
                            for (int i = 0; i < 6; ++i)
                                uiBits48 |= (unsigned long long)k[2 + i] << (8 * i);
                            for (int i = 0; i < 16; ++i)
                                Add(a[(uiBits48 >> (3 * i)) & 7]);
                        }
                    }
                const double fMean = n ? fSum / n : 0, fVar = n ? fSq / n - fMean * fMean : 0;
                bHeight = n && uiMid >= n / 2 && fVar >= 36.0;
            }
        }
    }
    delete pFile;
    return bHeight;
}

static bool HeightCached(const char* apFile)
{
    static std::mutex s_kLock;
    static std::unordered_map<std::string, bool> s_kSeen;
    std::string k(apFile);
    for (char& c : k)
        c = c == '/' ? '\\' : (char)tolower((unsigned char)c);
    {
        std::lock_guard<std::mutex> kGuard(s_kLock);
        auto it = s_kSeen.find(k);
        if (it != s_kSeen.end())
            return it->second;
    }
    const bool bHeight = LooksLikeHeight(apFile);
    std::lock_guard<std::mutex> kGuard(s_kLock);
    s_kSeen[k] = bHeight;
    // one line per texture, so a wrong-looking object can be traced to its texture
    static FILE* s_pLog = fopen("AutoParallax.log", "w");
    if (s_pLog)
    {
        fprintf(s_pLog, "%s %s\n", bHeight ? "parallax" : "no      ", k.c_str());
        fflush(s_pLog);
    }
    return bHeight;
}

// For terrain parallax (ParallaxShader.cpp): whether a texture's alpha holds a height map.
bool TextureHoldsHeight(NiTexture* apTexture)
{
    NiSourceTexture* pSource = apTexture && NiRTTI::IsKindOf(&NiSourceTexture::ms_RTTI, apTexture)
                                   ? (NiSourceTexture*)apTexture : 0;
    const char* pcFile = pSource ? pSource->GetPlatformSpecificFilename() : 0;
    return pcFile && *pcFile && HeightCached(pcFile);
}

// Whether the parallax shader should be chosen for a mesh its NIF doesn't ask it of (when the mesh first loads).
static bool AutoParallaxForMesh(NiGeometry* apGeometry, NiTexturingProperty* apTexturing, NiSourceTexture* apDiffuse)
{
    if (!bAutoParallax.uValue.b || !apDiffuse || !apDiffuse->GetPlatformSpecificFilename() ||
        apGeometry->GetSkinInstance() || apTexturing->GetGlowMap())
        return false;
    NiProperty* pMaterial = apGeometry->GetProperty(NiProperty::MATERIAL);
    const char* pcMaterial = pMaterial ? pMaterial->GetName() : 0;
    if (pcMaterial && (!_strnicmp(pcMaterial, "skin", 4) || !_strnicmp(pcMaterial, "hair", 4) ||
                       !_strnicmp(pcMaterial, "dynalpha", 7)))
        return false;
    // none at all: the parallax shader's setup takes a mesh's alpha property away, the usual one keeps it
    if (apGeometry->GetProperty(NiProperty::ALPHA) || apGeometry->GetControllers())
        return false;
    return HeightCached(apDiffuse->GetPlatformSpecificFilename());
}

bool BSShaderPPLightingProperty::WantsAutoParallax(NiGeometry* apGeometry, const char* apMaterial)
{
    if (!bAutoParallax.uValue.b || (ulFlags & PPLSP_FLAG_PARALLAX))
        return false;
    // only where the parallax shader was chosen for it: other shaders don't draw the parallax passes at all
    BSShaderManager::SDInfo* pParallax = BSShaderManager::GetSDInfo(0xF);
    if (!pParallax || apGeometry->GetShader() != (NiShader*)(NiD3DShader*)pParallax->spShader)
        return false;
    // what parallax doesn't go with, or what the diffuse alpha is used for otherwise
    const UInt32 uiNot = 2 | 8 | 0x40 | 0x80 | 0x20000 | PPLSP_FLAG_FACEGENBLEND | PPLSP_FLAG_MODELSPACENORMALS |
                         PPLSP_FLAG_LANDSCAPE | PPLSP_FLAG_REFRACTION | PPLSP_FLAG_REFRACTION_FIRE | PPLSP_FLAG_HAIR |
                         PPLSP_FLAG_DYNAMICALPHA | PPLSP_FLAG_LOCALMAP_CLEAR | PPLSP_FLAG_BILLBOARDTREE;
    if ((ulFlags & uiNot) || apGeometry->GetSkinInstance() || iTextureCount > 2 ||
        (iTextureCount == 2 && pspDiffuseTextures[1]))   // a glow map: parallax and glow exclude each other
        return false;
    if (apMaterial && (!_strnicmp(apMaterial, "skin", 4) || !_strnicmp(apMaterial, "hair", 4)))
        return false;
    NiAlphaProperty* pAlpha = (NiAlphaProperty*)apGeometry->GetProperty(NiProperty::ALPHA);
    if (pAlpha && (pAlpha->GetAlphaBlending() || pAlpha->GetAlphaTesting()))
        return false;
    NiSourceTexture* pDiffuse =
        pspDiffuseTextures[0] ? NiDynamicCast(NiSourceTexture, (NiTexture*)pspDiffuseTextures[0]) : 0;
    const char* pcFile = pDiffuse ? pDiffuse->GetPlatformSpecificFilename() : 0;
    return pcFile && *pcFile && HeightCached(pcFile);
}
#endif

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7400 XB1.2.1 0x826F2AD0 PC1.2 0x007E6430 PC1.1 0x0087B550 PC1.0 0x0087B380 XB1.0 ?.
void BSShaderPPLightingProperty::SetLandscapeSpecularExponents(SInt32 aucDefSpec, SInt32 aucSpec0, SInt32 aucSpec1, SInt32 aucSpec2, SInt32 aucSpec3, SInt32 aucSpec4, SInt32 aucSpec5, SInt32 aucSpec6, SInt32 aucSpec7, SInt32 aucSpec8)
{
    if (iTextureCount == 9)
    {
        pSpecularExponent[0] = aucDefSpec;
        pSpecularExponent[1] = aucSpec0;
        pSpecularExponent[2] = aucSpec1;
        pSpecularExponent[3] = aucSpec2;
        pSpecularExponent[4] = aucSpec3;
        pSpecularExponent[5] = aucSpec4;
        pSpecularExponent[6] = aucSpec5;
        pSpecularExponent[7] = aucSpec6;
        pSpecularExponent[8] = aucSpec7;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7A70 XB1.2.1 0x826F35B8 PC1.2 0x007E6AB0 PC1.1 0x0087BB70 PC1.0 0x0087B9A0 XB1.0 ?.
void BSShaderPPLightingProperty::SetTextureEffectData(TextureEffectData* apData)
{
    spTexEffectData = apData;
    iLastRenderPassState = 0;
}

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085AAC0 XB1.2.1 0x82763FF8 PC1.2 0x00869EF0 PC1.1 0x009007B0 PC1.0 0x00900590 XB1.0 ?.
void BSShaderProperty::AddDepthMapPass_2x(NiGeometry* apGeometry, bool abFirst, bool abSecond)
{
    ShadowSceneLight* pLight = BSShaderManager::pShadowMapLight;
    if (!abFirst)
    {
        if (!abSecond)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_DEPTHMAP, 1, 1, pLight);
            pDepthMapRenderPassList.AddTail(pPass);
        }
        else
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_DEPTHMAP_At, 1, 1, pLight);
            pDepthMapRenderPassList.AddTail(pPass);
        }
    }
    else if (!abSecond)
    {
        RenderPass* pPass = new RenderPass(apGeometry, BSSM_DEPTHMAP_S, 1, 1, pLight);
        pDepthMapRenderPassList.AddTail(pPass);
    }
    else
    {
        RenderPass* pPass = new RenderPass(apGeometry, BSSM_DEPTHMAP_SAt, 1, 1, pLight);
        pDepthMapRenderPassList.AddTail(pPass);
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0085ABD0 XB1.2.1 0x82764148 PC1.2 0x0086A000 PC1.1 0x009008E0 PC1.0 0x009006C0 XB1.0 ?.
void BSShaderProperty::AddLocalMapPass_2x(NiGeometry* apGeometry, bool abFirst, bool abSecond)
{
    UInt32 uiCount = pLocalMapRenderPassList.m_uiCount;
    if (uiCount == 0)
    {
        if (abSecond)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_LOCALMAP_CLEAR, 1, 0, 0);
            pLocalMapRenderPassList.AddTail(pPass);
        }
        else if (!abFirst)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_LOCALMAP, 1, 0, 0);
            pLocalMapRenderPassList.AddTail(pPass);
        }
        else
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_LOCALMAP_S, 1, 0, 0);
            pLocalMapRenderPassList.AddTail(pPass);
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00859720 XB1.2.1 0x82762A40 PC1.2 0x00868B50 PC1.1 0x008FF4D0 PC1.0 0x008FF2B0 XB1.0 ?.
void BSShaderProperty::AddTexturePass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abMultitexture, bool abFacegenBlend, bool abVertexColors, bool abTreeBranch, bool abProjShadow, bool abParallax, bool abHair)
{
    if (abParallax)
    {
        if (!abSkinned)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_Px, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_SPx, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    else
    {
        AddTexturePass_1x(apGeometry, apLight, apCount, abAdd, apHint, abSkinned, abMultitexture, abFacegenBlend, abVertexColors, abTreeBranch, abHair);
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085A010 XB1.2.1 ? PC1.2 0x00869440 PC1.1 0x008FFDA0 PC1.0 0x008FFB80 XB1.0 ?.
void BSShaderProperty::AddEnvmapPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abEyeReflect, bool abWindowReflect)
{
    if (!abSkinned)
    {
        if (abAdd == true)
        {
            UInt32 uiPass;
            bool bSimple = false;
            if (abEyeReflect)
                uiPass = BSSM_2x_ENVMAP_EYE;
            else if (g_bHDRPassSelect && !abWindowReflect)
                bSimple = true;
            else
                uiPass = BSSM_2x_ENVMAP;
            RenderPass* pPass;
            if (!bSimple)
            {
                if (apLight2)
                    pPass = new RenderPass(apGeometry, uiPass, *apHint, 1, apLight2);
                else
                    pPass = new RenderPass(apGeometry, uiPass, *apHint, 1, apLight1);
            }
            else
                pPass = new RenderPass(apGeometry, BSSM_2x_ENVMAP_W, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
        }
        else
        {
            ++*apCount;
        }
    }
    else
    {
        if (abAdd == true)
        {
            RenderPass* pPass = apLight2 ? new RenderPass(apGeometry, BSSM_2x_ENVMAP_S, *apHint, 1, apLight2)
                                         : new RenderPass(apGeometry, BSSM_2x_ENVMAP_S, *apHint, 1, apLight1);
            pRenderPassList.AddTail(pPass);
        }
        else
        {
            ++*apCount;
        }
    }
}

// Name & args src: inferred.
// FUNCTION PC1.2.1 0x0085A200 XB1.2.1 0x82763568 PC1.2 0x00869630 PC1.1 0x008FFF70 PC1.0 0x008FFD50 XB1.0 ?.
void BSShaderProperty::AddDecalPasses(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abAlphaTest, SInt32 aiRepeat)
{
    while (aiRepeat > 0)
    {
        if (!abAlphaTest)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DECAL, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
            aiRepeat -= g_iDecalMax;
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DECAL_A, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
            aiRepeat -= g_iDecalMax;
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00859160 XB1.2.1 0x82762460 PC1.2 0x00868590 PC1.1 0x008FEF20 PC1.0 0x008FED00 XB1.0 ?.
void BSShaderProperty::AddDiffusePt2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abFacegenBlend, bool abMultitexture, bool abParallax, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abFacegenBlend)
        {
            if (!abParallax)
            {
                if (!abTreeBranch)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2, *apHint, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2_Sb, *apHint, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2_Px, *apHint, 2, apLight1, apLight2);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2_Fg, *apHint, 2, apLight1, apLight2);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    else
    {
        if (!abFacegenBlend)
        {
            if (!abParallax)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2_S, *apHint, 2, apLight1, apLight2);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2_SPx, *apHint, 2, apLight1, apLight2);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT2_SFg, *apHint, 2, apLight1, apLight2);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00859430 XB1.2.1 0x82762740 PC1.2 0x00868860 PC1.1 0x008FF1E0 PC1.0 0x008FEFC0 XB1.0 ?.
void BSShaderProperty::AddDiffusePt3Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, ShadowSceneLight* apLight3, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abFacegenBlend, bool abMultitexture, bool abParallax, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abFacegenBlend)
        {
            if (!abParallax)
            {
                if (!abTreeBranch)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3, *apHint, 3, apLight1, apLight2, apLight3);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3_Sb, *apHint, 3, apLight1, apLight2, apLight3);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3_Px, *apHint, 3, apLight1, apLight2, apLight3);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3_Fg, *apHint, 3, apLight1, apLight2, apLight3);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    else
    {
        if (!abFacegenBlend)
        {
            if (!abParallax)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3_S, *apHint, 3, apLight1, apLight2, apLight3);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3_SPx, *apHint, 3, apLight1, apLight2, apLight3);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT3_SFg, *apHint, 3, apLight1, apLight2, apLight3);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0085ACC0 XB1.2.1 0x82764240 PC1.2 0x0086A0F0 PC1.1 0x009009F0 PC1.0 0x009007D0 XB1.0 ?.
void BSShaderProperty::AddTextureEffectPass_2x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned)
{
    if (abSkinned)
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_TEXEFFECT_S, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
            *apHint = 0;
        }
        else
        {
            ++*apCount;
            *apHint = 0;
        }
    }
    else
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_TEXEFFECT, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
            *apHint = 0;
        }
        else
        {
            ++*apCount;
            *apHint = 0;
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00855E80 XB1.2.1 0x8275EEC0 PC1.2 0x008652B0 PC1.1 0x008FBD40 PC1.0 0x008FBB20 XB1.0 ?.
void BSShaderProperty::AddAmbDiff2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abGlowMap)
        {
            if (!abFacegenBlend)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abTreeBranch)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_Sb, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abTreeBranch)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_Shp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SbShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_Px, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_PxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_Fg, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_FgShp, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (!abFacegenBlend)
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_G, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_GShp, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle BSSM_AD2_GFg ( glowmap & facegenblend )", 0);
            }
        }
    }
    else
    {
        if (!abGlowMap)
        {
            if (!abFacegenBlend)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_S, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SPx, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SPxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SFg, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SFgShp, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (!abFacegenBlend)
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SG, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD2_SGShp, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle BSSM_AD2_SGFg ( skinned & glowmap & facegenblend )", 0);
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00856510 XB1.2.1 0x8275F530 PC1.2 0x00865940 PC1.1 0x008FC3A0 PC1.0 0x008FC180 XB1.0 ?.
void BSShaderProperty::AddAmbDiff3Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, ShadowSceneLight* apLight3, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abGlowMap)
        {
            if (!abFacegenBlend)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abTreeBranch)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3, 1, 3, apLight1, apLight2, apLight3);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_Sb, 1, 3, apLight1, apLight2, apLight3);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abTreeBranch)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_Shp, 1, 3, apLight1, apLight2, apLight3);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SbShp, 1, 3, apLight1, apLight2, apLight3);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_Px, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_PxShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_Fg, 1, 3, apLight1, apLight2, apLight3);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_FgShp, 1, 3, apLight1, apLight2, apLight3);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (!abFacegenBlend)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_G, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_GShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_GPx, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_GPxShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle BSSM_AD3_GFg ( glowmap & facegenblend )", 0);
            }
        }
    }
    else
    {
        if (!abGlowMap)
        {
            if (!abFacegenBlend)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_S, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SPx, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SPxShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SFg, 1, 3, apLight1, apLight2, apLight3);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SFgShp, 1, 3, apLight1, apLight2, apLight3);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (!abFacegenBlend)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SG, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SGShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SGPx, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AD3_SGPxShp, 1, 3, apLight1, apLight2, apLight3);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle BSSM_AD3_SGFg ( skinned & glowmap & facegenblend )", 0);
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00856D60 XB1.2.1 0x8275FD20 PC1.2 0x00866190 PC1.1 0x008FCBC0 PC1.0 0x008FC9A0 XB1.0 ?.
void BSShaderProperty::AddAmbDiffTexPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abModelSpaceNormals, bool abTreeBranch, bool abTreeBillboard, bool abHair)
{
    if (!abSkinned)
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADT_GFg ( glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_G, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_GShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_GPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_GPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Fg, 1, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_FgShp, 1, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (!abParallax)
                {
                    if (!abModelSpaceNormals)
                    {
                        if (!abProjShadow)
                        {
                            if (!abTreeBranch && !abTreeBillboard)
                            {
                                if (!abHair)
                                {
                                    if (abAdd == true)
                                    {
                                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT, 1, 1, apLight1);
                                        pRenderPassList.AddTail(pPass);
                                    }
                                    else
                                    {
                                        ++*apCount;
                                    }
                                }
                                else
                                {
                                    if (abAdd == true)
                                    {
                                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_H, 1, 1, apLight1);
                                        pRenderPassList.AddTail(pPass);
                                    }
                                    else
                                    {
                                        ++*apCount;
                                    }
                                }
                            }
                            else if (abTreeBillboard)
                            {
                                if (abAdd == true)
                                {
#ifdef XENON
                                    // Xenon has no BSSM_AMBDIFFTEX_GA pass; it uses BSSM_ADT_Sbb
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Sbb, 1, 1, apLight1);
#else
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Sbb, 1, 1, apLight1);
#endif
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Sb, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (!abTreeBranch)
                            {
                                if (!abHair)
                                {
                                    if (abAdd == true)
                                    {
                                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Shp, 1, 1, apLight1);
                                        pRenderPassList.AddTail(pPass);
                                    }
                                    else
                                    {
                                        ++*apCount;
                                    }
                                }
                                else
                                {
                                    if (abAdd == true)
                                    {
                                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_HShp, 1, 1, apLight1);
                                        pRenderPassList.AddTail(pPass);
                                    }
                                    else
                                    {
                                        ++*apCount;
                                    }
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SbShp, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                    }
                    else
                    {
                        if (!abProjShadow)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Mn, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_MnShp, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_Px, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_PxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADT_SGFg ( skinned & glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SG, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SGShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SGPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SGPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SFg, 1, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SFgShp, 1, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_S, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SH, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SShp, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SHShp, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT_SPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00857750 XB1.2.1 0x82760808 PC1.2 0x00866B80 PC1.1 0x008FD580 PC1.0 0x008FD360 XB1.0 ?.
void BSShaderProperty::AddAmbDiffTex2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair)
{
    if (!abSkinned)
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADT2_GFg ( 2 lights & glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_G, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_GShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_GPx, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_GPxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_Fg, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_FgShp, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_H, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_Sb, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_Shp, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_HShp, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SbShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_Px, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_PxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADT_SGFg ( 2 lights & skinned & glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SG, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SGShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SGPx, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SGPxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (!abProjShadow)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SFg, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SFgShp, 1, 2, apLight1, apLight2);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_S, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SH, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SHShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SPx, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADT2_SPxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x008580E0 XB1.2.1 0x82761240 PC1.2 0x00867510 PC1.1 0x008FDEE0 PC1.0 0x008FDCC0 XB1.0 ?.
void BSShaderProperty::AddAmbDiffTexSpecularPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair)
{
    if (!abSkinned)
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS_GFg ( glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_G, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_GShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_GPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_GPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS_Fg ( facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_H, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_Sb, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_Shp, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_HShp, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SbShp, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_Px, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_PxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADT_SGFg ( skinned & glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SG, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SGShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SGPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SGPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS_SFg ( skinned & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_S, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SH, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SShp, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SHShp, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS_SPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x008588E0 XB1.2.1 0x82761B28 PC1.2 0x00867D10 PC1.1 0x008FE6C0 PC1.0 0x008FE4A0 XB1.0 ?.
void BSShaderProperty::AddAmbDiffTexSpecular2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair)
{
    if (!abSkinned)
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS2_GFg ( 2 lights & glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_G, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_GShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_GPx, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_GPxShp, 1, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS2_Fg ( facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_H, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_Sb, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_Shp, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_HShp, 1, 2, apLight1, apLight2);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SbShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_Px, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_PxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (abGlowMap)
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS2_SGFg ( 2 lights & skinned & glowmap & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SG, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SGShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SGPx, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SGPxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
        else
        {
            if (abFacegenBlend)
            {
                if (g_pfnShaderLog)
                    g_pfnShaderLog("SHADER ERROR : no shader to handle ADTS2_SFg ( skinned & facegenblend )", 0);
            }
            else
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_S, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SH, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SHShp, 1, 2, apLight1, apLight2);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SPx, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ADTS2_SPxShp, 1, 2, apLight1, apLight2);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00859880 XB1.2.1 0x82762B70 PC1.2 0x00868CB0 PC1.1 0x008FF620 PC1.0 0x008FF400 XB1.0 ?.
void BSShaderProperty::AddSpecularPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair)
{
    bool bFlagFC = apLight1->bPointLight;
    bool bBlack = apLight1->GetLight()->GetDiffuseColor() == NiColor::BLACK;
    if (!bBlack)
    {
        if (!abSkinned)
        {
            if (!bFlagFC)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR, *apHint, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_H, *apHint, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_Sb, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abTreeBranch)
                        {
                            if (!abHair)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_Shp, *apHint, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_HShp, *apHint, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_SbShp, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_Px, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_PxShp, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (!abParallax)
                {
                    if (!abTreeBranch)
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT_H, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT_Sb, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT_Px, *apHint, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (!bFlagFC)
            {
                if (!abParallax)
                {
                    if (!abProjShadow)
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_S, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_SH, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abHair)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_SShp, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_SHShp, *apHint, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
                else
                {
                    if (!abProjShadow)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_SPx, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARDIR_SPxShp, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
            }
            else
            {
                if (!abParallax)
                {
                    if (!abHair)
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT_S, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                    else
                    {
                        if (abAdd == true)
                        {
                            RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT_SH, *apHint, 1, apLight1);
                            pRenderPassList.AddTail(pPass);
                        }
                        else
                        {
                            ++*apCount;
                        }
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_2x_SPECULARPT_SPx, *apHint, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        *apHint = 0;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00853580 XB1.2.1 0x8275C310 PC1.2 0x008629B0 PC1.1 0x00902CE0 PC1.0 0x00902B10 XB1.0 ?.
void BSShaderProperty::AddAmbDiffDirAndPtPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abTreeBranch)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFDIRANDPT, 1, 2, apLight1, apLight2);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFDIRANDPT_Sb, 1, 2, apLight1, apLight2);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
    }
    else
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFDIRANDPT_S, 1, 2, apLight1, apLight2);
            pRenderPassList.AddTail(pPass);
            *apHint = 0;
        }
        else
        {
            ++*apCount;
            *apHint = 0;
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00853720 XB1.2.1 0x8275C478 PC1.2 0x00862B50 PC1.1 0x00902E80 PC1.0 0x00902CB0 XB1.0 ?.
void BSShaderProperty::AddDiffusePass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abPointLight, bool abMultitexture, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abPointLight)
        {
            if (!abTreeBranch)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEDIR, *apHint, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEDIR_Sb, *apHint, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (!abTreeBranch)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT, *apHint, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT_Sb, *apHint, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
    }
    else
    {
        if (!abPointLight)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEDIR_S, *apHint, 1, apLight1);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_DIFFUSEPT_S, *apHint, 1, apLight1);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00853DC0 XB1.2.1 0x8275CAD0 PC1.2 0x008631F0 PC1.1 0x00903540 PC1.0 0x00903370 XB1.0 ?.
void BSShaderProperty::AddSpecularPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abPointLight, UInt32 abMultitexture, UInt32 abBaseSpecular, UInt32 abDecalSpecular, UInt32 abTreeBranch)
{
    if (!abSkinned)
    {
        if (!abPointLight)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_SPECULARDIR, *apHint, 1, apLight1);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_SPECULARPT, *apHint, 1, apLight1);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
    }
    else
    {
        if (!abPointLight)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_SPECULARDIR_S, *apHint, 1, apLight1);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_SPECULARPT_S, *apHint, 1, apLight1);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00853F80 XB1.2.1 0x8275CC80 PC1.2 0x008633B0 PC1.1 0x00903700 PC1.0 0x00903530 XB1.0 ?.
void BSShaderProperty::AddEnvmapPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abVertexColors)
{
    if (!abSkinned)
    {
        if (!abVertexColors)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ENVMAP, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ENVMAP_Vc, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
    }
    else
    {
        if (!abVertexColors)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ENVMAP_S, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_ENVMAP_SVc, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00854190 XB1.2.1 0x8275CE28 PC1.2 0x008635C0 PC1.1 0x00903900 PC1.0 0x00903730 XB1.0 ?.
void BSShaderProperty::AddFogPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abTreeBranch, bool abAlphaBlend)
{
    if (!abTreeBranch)
    {
        if (!abSkinned)
        {
            if (!abAlphaBlend)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_FOG, *apHint, 0, 0);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_FOG_A, *apHint, 0, 0);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (!abAlphaBlend)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_FOG_S, *apHint, 0, 0);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_FOG_SA, *apHint, 0, 0);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
    }
    else
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_FOG_Sb, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
        }
        else
        {
            ++*apCount;
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00854CD0 XB1.2.1 0x8275D918 PC1.2 0x00864100 PC1.1 0x00904430 PC1.0 0x00904260 XB1.0 ?.
void BSShaderProperty::AddRenderNormalsPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abRefractionFire)
{
    if (abRefractionFire)
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_RENDERNORMALS_FIRE, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
            *apHint = 0;
        }
        else
        {
            ++*apCount;
            *apHint = 0;
        }
    }
    else
    {
        if (!abSkinned)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_RENDERNORMALS, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_RENDERNORMALS_S, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
                *apHint = 0;
            }
            else
            {
                ++*apCount;
                *apHint = 0;
            }
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00854E90 XB1.2.1 0x8275DA70 PC1.2 0x008642C0 PC1.1 0x009045E0 PC1.0 0x00904410 XB1.0 ?.
void BSShaderProperty::AddZOnlyPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned)
{
    if (abSkinned)
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ZONLY_S, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
            *apHint = 0;
        }
        else
        {
            ++*apCount;
            *apHint = 0;
        }
    }
    else
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_ZONLY, *apHint, 0, 0);
            pRenderPassList.AddTail(pPass);
            *apHint = 0;
        }
        else
        {
            ++*apCount;
            *apHint = 0;
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00854FF0 XB1.2.1 0x8275DB70 PC1.2 0x00864420 PC1.1 0x00904730 PC1.0 0x00904560 XB1.0 ?.
void BSShaderProperty::AddSelfIllumAlphaPass(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, bool abAlt, UInt32 auiUnused)
{
    NiGeometry* pView = (NiGeometry*)apGeometry;
    NiMaterialProperty* pMaterial;
    {
        pMaterial = pView->GetPropertyState()->GetMaterial();
    }
    if (!pMaterial)
        return;
    if (NiColor(pMaterial->GetEmittance()) != NiColor::BLACK)
    {
        RenderPass* pLast = pRenderPassList.GetTail();
        if (pLast)
            pLast->bFirstPass = true;
        if (!abAlt)
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_SELFILLUMALPHA, 0, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_SELFILLUMALPHA_S, 0, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00853970 XB1.2.1 0x8275C6D8 PC1.2 0x00862DA0 PC1.1 0x009030C0 PC1.0 0x00902EF0 XB1.0 ?.
void BSShaderProperty::AddTexturePass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abMultitexture, bool abFacegenBlend, bool abVertexColors, bool abTreeBranch, bool abHair)
{
    if (!abSkinned)
    {
        if (!abTreeBranch)
        {
            if (!abVertexColors)
            {
                if (!abFacegenBlend)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE, *apHint, 0, 0);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_Fg, *apHint, 0, 0);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
            else
            {
                if (!abHair)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_Vc, *apHint, 0, 0);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_H, *apHint, 0, 0);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (abAdd == true)
            {
                RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_Sb, *apHint, 0, 0);
                pRenderPassList.AddTail(pPass);
            }
            else
            {
                ++*apCount;
            }
        }
    }
    else
    {
        if (!abFacegenBlend)
        {
            if (!abVertexColors)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_S, *apHint, 0, 0);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (!abHair)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_SVc, *apHint, 0, 0);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_SH, *apHint, 0, 0);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
        else
        {
            if (!abVertexColors)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_TEXTURE_SFg, *apHint, 0, 0);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                char szNames[0x80];
                char szMessage[0x100];
                if (apGeometry)
                {
                    if (apGeometry->GetParent() && apGeometry->GetParent()->GetName())
                    {
                        if (apGeometry->GetName())
                            sprintf(szNames, "Parent:%s,Child:%s", apGeometry->GetParent()->GetName(), apGeometry->GetName());
                        else
                            sprintf(szNames, "Parent:%s", apGeometry->GetParent()->GetName());
                    }
                    else
                    {
                        if (apGeometry->GetName())
                            sprintf(szNames, "%s", apGeometry->GetName());
                        else
                            sprintf(szNames, "none");
                    }
                }
                else
                {
                    sprintf(szNames, "none");
                }
                sprintf(szMessage, "SHADER ERROR (%s)(%08X) : no shader to handle TEXTURE_SFgVc ( texture skinned facegen vertexcolors )", szNames, (UInt32)(uintptr_t)apGeometry);
                if (g_pfnShaderLog)
                    g_pfnShaderLog(szMessage, 0);
            }
        }
    }
    *apHint = 0;
}

// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 0x00855170 XB1.2.1 ? PC1.2 0x008645A0 PC1.1 0x009048B0 PC1.0 0x009046E0 XB1.0 ?.
void BSShaderProperty::AddSelfIllumAlphaBlockPass(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, bool abSkinned)
{
    if (!abSkinned)
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_SELFILLUMALPHABLOCK, 0, 0, 0);
            pSIBlockRenderPassList.AddTail(pPass);
        }
    }
    else
    {
        if (abAdd == true)
        {
            RenderPass* pPass = new RenderPass(apGeometry, BSSM_SELFILLUMALPHABLOCK_S, 0, 0, 0);
            pSIBlockRenderPassList.AddTail(pPass);
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00852150 XB1.2.1 0x8275AAF8 PC1.2 0x00861580 PC1.1 0x00901930 PC1.0 0x00901760 XB1.0 ?.
void BSShaderProperty::AddAmbientPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abAlphaTest, bool abGlowMap, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (abAlphaTest)
        {
            if (abGlowMap)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_GAt, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_At, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (abGlowMap)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_G, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (!abTreeBranch)
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT, 1, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
                else
                {
                    if (abAdd == true)
                    {
                        RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_Sb, 1, 1, apLight1);
                        pRenderPassList.AddTail(pPass);
                    }
                    else
                    {
                        ++*apCount;
                    }
                }
            }
        }
    }
    else
    {
        if (abAlphaTest)
        {
            if (abGlowMap)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_SGAt, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_SAt, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
        else
        {
            if (abGlowMap)
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_SG, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
            else
            {
                if (abAdd == true)
                {
                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBIENT_S, 1, 1, apLight1);
                    pRenderPassList.AddTail(pPass);
                }
                else
                {
                    ++*apCount;
                }
            }
        }
    }
    *apHint = 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00852470 XB1.2.1 0x8275AE60 PC1.2 0x008618A0 PC1.1 0x00901C30 PC1.0 0x00901A60 XB1.0 ?.
void BSShaderProperty::AddAmbDiffTexPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abAlphaTest, bool abGlowMap, bool abFacegenBlend, bool abFog, bool abVertexColors, bool abTreeBranch)
{
    if (!abSkinned)
    {
        if (abAlphaTest)
        {
            if (abGlowMap)
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FGFgA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FGFgAVc ( fog & glow & facegen & alpha & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_GFgA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_GFgAVc ( glow & facegen & alpha & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FGA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FGAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_GA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_GAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
            else
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FFgA ( fog & facegenblend & alpha )", 0);
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FFgAVc ( fog & facegenblend & alpha & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FgA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FgAVc ( facegenblend & alpha & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_A, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_AVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (abGlowMap)
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FFgG ( fog & glowmap & facegenblend )", 0);
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FFgGVc ( fog & glowmap & facegenblend & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FgG ( glowmap & facegenblend )", 0);
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FgGVc ( glowmap & facegenblend & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FG, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FGVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_G, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_GVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
            else
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FFg, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FFgVc ( fog & facegenblend & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_Fg, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_FgVc ( facegenblend & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_F, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (!abTreeBranch)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_FVc, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SbF, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (!abTreeBranch)
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_Vc, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                            else
                            {
                                if (abAdd == true)
                                {
                                    RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_Sb, 1, 1, apLight1);
                                    pRenderPassList.AddTail(pPass);
                                }
                                else
                                {
                                    ++*apCount;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        if (abAlphaTest)
        {
            if (abGlowMap)
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFGFgA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFGFgAVc ( skinned & fog & glow & facegenblend & alpha & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SGFgA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SGFgAVc ( skinned & glow & facegenblend & alpha & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFGA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFGAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SGA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SGAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
            else
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFFgA ( skinned & fog & facegenblend & alpha )", 0);
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFFgAVc ( skinned & fog & facegenblend & alpha & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFgA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFgAVc ( skinned & facegenblend & alpha & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SA, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SAVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (abGlowMap)
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFFgG ( skinned & fog & glowmap & facegenblend )", 0);
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFFgGVc ( skinned & fog & glowmap & facegenblend & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFgG ( skinned & glowmap & facegenblend )", 0);
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFgGVc ( skinned & glowmap & facegenblend & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFG, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFGVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SG, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SGVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
            else
            {
                if (abFacegenBlend)
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFFg, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFFgVc ( skinned & fog & facegenblend & vertexcolors )", 0);
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFg, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (g_pfnShaderLog)
                                g_pfnShaderLog("SHADER ERROR : no shader to handle AMBDIFFTEX_SFgVc ( skinned & facegenblend & vertexcolors )", 0);
                        }
                    }
                }
                else
                {
                    if (abFog)
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SF, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SFVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                    else
                    {
                        if (!abVertexColors)
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_S, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                        else
                        {
                            if (abAdd == true)
                            {
                                RenderPass* pPass = new RenderPass(apGeometry, BSSM_AMBDIFFTEX_SVc, 1, 1, apLight1);
                                pRenderPassList.AddTail(pPass);
                            }
                            else
                            {
                                ++*apCount;
                            }
                        }
                    }
                }
            }
        }
    }
    *apHint = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D8BA0 XB1.2.1 0x826F47F0 PC1.2 0x007E7BE0 PC1.1 0x0087CCE0 PC1.0 0x0087CB10 XB1.0 ?.
void BSShaderPPLightingProperty::SetLandscapeTextures(NiTexture* apTex0, NiTexture* apTex1, NiTexture* apTex2, NiTexture* apTex3, NiTexture* apTex4, NiTexture* apTex5, NiTexture* apTex6, NiTexture* apTex7, NiTexture* apTex8)
{
    NiPointer<NiTexture>* pkSources = pspDiffuseTextures;
    NiPointer<NiTexture>* pkNormals = pspNormalTextures;
    NiPointer<NiTexture>* pkGlows = pspTexturesC4;
    if (iTextureCount < 10)
    {
        pkSources = new NiPointer<NiTexture>[10];
        pkNormals = new NiPointer<NiTexture>[10];
        pkGlows = new NiPointer<NiTexture>[10];
        UInt8* pucGloss = new UInt8[10];
        UInt8* pucSpecular = new UInt8[10];
        delete[] pspDiffuseTextures;
        delete[] pspNormalTextures;
        delete[] pspTexturesC4;
        delete pbGlossMap;
        delete pSpecularExponent;
        pspDiffuseTextures = pkSources;
        pspNormalTextures = pkNormals;
        pspTexturesC4 = pkGlows;
        pbGlossMap = pucGloss;
        pSpecularExponent = pucSpecular;
        iTextureCount = 10;
    }
    pkSources[0] = apTex0;
    pkSources[1] = apTex1;
    pkSources[2] = apTex2;
    pkSources[3] = apTex3;
    pkSources[4] = apTex4;
    pkSources[5] = apTex5;
    pkSources[6] = apTex6;
    pkSources[7] = apTex7;
    pkSources[8] = apTex8;
    pkSources[9] = 0;
    memset(pSpecularExponent, 0, 9);
    memset(pbGlossMap, 0, 9);

    int i;
    for (i = 0; i < 9; i++)
    {
        NiTexture* pTex = pkSources[i];
        if (!pTex)
            break;
        NiSourceTexture* pSource = pTex->IsKindOf(&NiSourceTexture::ms_RTTI) ? (NiSourceTexture*)pTex : 0;
        if (!pSource)
            continue;
        const char* pcName = pSource->GetPlatformSpecificFilename();
        char szPath[0x104];
        BSShaderManager::GetModifiedTextureFilename(szPath, pcName, "_n");
        if (szPath[0])
        {
            pkNormals[i] = BSShaderManager::GetTexture(szPath, true, true);
            NiTexture* pNormal = pkNormals[i];
            if (pNormal && pNormal->GetPixelFormat())
            {
                const NiPixelFormat* pFormat = pNormal->GetPixelFormat();
                UInt32 uiFormat = pFormat->GetFormat();
                pbGlossMap[i] = (uiFormat == 5 || uiFormat == 6 || uiFormat == 1) ? 1 : 0;
            }
        }
        BSShaderManager::GetModifiedTextureFilename(szPath, pcName, "_g");
        if (szPath[0])
        {
            pkGlows[i] = BSShaderManager::GetTexture(szPath, true, true);
        }
    }
    usLandscapeTextures = i >= 1 ? (UInt16)(i - 1) : 0;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007D7720 XB1.2.1 ? PC1.2 0x007E6760 PC1.1 0x0087B870 PC1.0 0x0087B6A0 XB1.0 ?.
void BSShaderPPLightingProperty::SetClampD3D(UInt32 aClampMode)
{
    TextureClampMode = aClampMode;
}

// FUNCTION PC1.2.1 0x007D7310 XB1.2.1 ? PC1.2 0x007E6340 PC1.1 0x0087B460 PC1.0 0x0087B290 XB1.0 ?.
BSShaderPPLightingProperty::TangentSpaceData::TangentSpaceData(bool abOwnsMemory)
{
    bOwnsMemory = abOwnsMemory;
    pTangentExtraData = 0;
    pBinormalExtraData = 0;
}

// FUNCTION PC1.2.1 0x007D7880 XB1.2.1 0x826F3518 PC1.2 0x007E68C0 PC1.1 0x0087B9A0 PC1.0 0x0087B7D0 XB1.0 ?.
// (emitted with the vtable by the destructor below)
// FUNCTION PC1.2.1 0x007D7350 XB1.2.1 0x826F2BA0 PC1.2 0x007E6380 PC1.1 0x0087B4A0 PC1.0 0x0087B2D0 XB1.0 ?.
BSShaderPPLightingProperty::TangentSpaceData::~TangentSpaceData()
{
    if (bOwnsMemory && pTangentExtraData)
        delete pTangentExtraData;
    pTangentExtraData = 0;
    if (bOwnsMemory && pBinormalExtraData)
        delete pBinormalExtraData;
    pBinormalExtraData = 0;
}

// Sets or clears shader property flags over a whole object tree.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007D93E0 XB1.2.1 0x826F4E78 PC1.2 0x007E8420 PC1.1 0x0087D4B0 PC1.0 0x0087D2E0 XB1.0 ?.
void BSShaderPPLightingProperty::SetFlagRecurse(NiAVObject* apObject, UInt32 auiFlags, bool abSet)
{
    if (apObject->IsTriBasedGeom())
    {
        BSShaderProperty* pProperty = (BSShaderProperty*)apObject->GetProperty(NiProperty::SHADE);
        if (pProperty)
        {
            if ((SInt32)pProperty->GetShaderPropertyType() >= 5 && (SInt32)pProperty->GetShaderPropertyType() <= 10)
            {
                if (abSet)
                    pProperty->ulFlags |= auiFlags;
                else
                    pProperty->ulFlags &= ~auiFlags;
                pProperty->iLastRenderPassState = 0;
            }
        }
        return;
    }
    NiNode* pNode = apObject->IsNode();
    if (pNode)
    {
        UInt32 uiCount = pNode->GetArrayCount();
        for (UInt32 i = 0; i < uiCount; i++)
        {
            if (pNode->m_kChildren.m_usSize > i)
            {
                NiAVObject* pChild = pNode->m_kChildren.m_pBase[i].m_pObject;
                if (pChild)
                    SetFlagRecurse(pChild, auiFlags, abSet);
            }
        }
    }
}

// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 0x007D92C0 XB1.2.1 0x826F4CF0 PC1.2 0x007E8300 PC1.1 0x0087D3B0 PC1.0 0x0087D1E0 XB1.0 ?.
void BSShaderPPLightingProperty::SetRefractionRecurse(NiNode* node, bool on, float alpha, bool abSetFirePeriod, float afFirePeriod)
{
    if (!node)
        return;
    if (node->IsTriBasedGeom())
    {
        BSShaderPPLightingProperty* property = (BSShaderPPLightingProperty*)node->GetProperty(NiProperty::SHADE);
        if (!property)
            return;
        if ((SInt32)property->GetShaderPropertyType() < 5 || (SInt32)property->GetShaderPropertyType() > 10)
            return;
        property->bRefractionOverride = false;
        UInt32 uiFlag = abSetFirePeriod ? 0x10000 : 0x8000;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        property->SetFlag(uiFlag, on);
        property->fRefractionPower = alpha;
#else
        if (on)
            property->ulFlags |= uiFlag;
        else
            property->ulFlags &= ~uiFlag;
        property->fRefractionPower = alpha;
        property->iLastRenderPassState = 0;
#endif
        if (abSetFirePeriod)
            property->iRefractionFirePeriod = (SInt32)afFirePeriod;
        return;
    }
    NiNode* pNode = node->IsNode();
    if (!pNode)
        return;
    UInt32 uiCount = pNode->GetArrayCount();
    for (UInt32 i = 0; i < uiCount; i++)
    {
        NiAVObject* child = pNode->GetAt(i);
        if (child)
            BSShaderPPLightingProperty::SetRefractionRecurse((NiNode*)child, on, alpha, abSetFirePeriod, afFirePeriod);
    }
}
