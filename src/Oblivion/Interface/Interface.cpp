// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Interface.cpp).
#include "BSShader/GethitShader.h"
#ifdef XENON
#include "Oblivion/Misc/XNotifyListener.h"
#endif
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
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
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
#include "TESShared/Havok/HitCaster.h"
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
#include "Repro.h"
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
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Interface/TileRect.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/SunDamageEffect.h"
#include "Oblivion/Magic/ValueModifierEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSScissorTriShape.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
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
#include "TESShared/Magic/MagicItemForm.h"
#include "TESShared/Magic/MagicItemObject.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionDataSound.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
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
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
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
#include "TESShared/TESFlora.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESHair.h"
#include "TESShared/Havok/TEShavokUtilities.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSkill.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESSubSpace.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTexture.h"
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
#include "Oblivion/Misc/MoviePlayer.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include "xmmintrin.h"
#include "TESShared/MenuGameSettings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include "Oblivion/Magic/MagicLight.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/GamePlayFormulas.h"
#include <xmmintrin.h>
#include "OBSE/Hooks_MenuQue.h"
#include "Oblivion/Interface/Interface.h"
#include "OblivionVersion.h"
#include <io.h>
#include "Oblivion/Magic/ShieldEffect.h"
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/Settings/XINISetting.h"
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include "BSShared/NiTSimpleList.h"
#include "TESShared/NiFormArray.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Dialogue/MenuTopic.h"
#include "Oblivion/Magic/MagicBallProjectile.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicFogProjectile.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"

// GLOBAL PC1.2.1 0x00B131F8 XB1.2.1 0x82A66C30 PC1.2 0x00B131F8 PC1.1 0x00AD3DF4 PC1.0 0x00ABE804 XB1.0 ?. Name src: OR PDB
SInt32 Interface::iServiceFlag = -1;

// GLOBAL PC1.2.1 0x00B3A6D1 XB1.2.1 ? PC1.2 0x00B3A6D1 PC1.1 0x00AFA999 PC1.0 0x00AE1449 XB1.0 ?. Name src: OR PDB
bool Interface::bNeedLevelUpMenu;

// Set while the player is placed at the fast travel destination.
// GLOBAL PC1.2.1 0x00B3A6D2 XB1.2.1 ? PC1.2 0x00B3A6D2 PC1.1 0x00AFA99A PC1.0 0x00AE144A XB1.0 ?. Name src: OR PDB
bool Interface::bIsFastTraveling;

// GLOBAL PC1.2.1 0x00B3A6D3 XB1.2.1 ? PC1.2 0x00B3A6D3 PC1.1 0x00AFA99B PC1.0 0x00AE144B XB1.0 ?. Name src: OR PDB
bool Interface::bIsLoadingNewGame;

// GLOBAL PC1.2.1 0x00B3A6D4 XB1.2.1 0x82AF1542 PC1.2 0x00B3A6D4 PC1.1 0x00AFA99C PC1.0 0x00AE144C XB1.0 ?. Name src: OR PDB
bool bClosingAllSupportMenus;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578F20 XB1.2.1 ? PC1.2 0x00578E20 PC1.1 0x0056C0A0 PC1.0 0x0056C2A0 XB1.0 ?.
void Interface::PreLoadMainMenus()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Instance(false, true)->PreLoadMenus();
}

// Whether the menus are up (menu root trait 0xFAE == 2).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
__forceinline bool Interface::IsInMenuMode()
{
    return InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot()
        && InterfaceManager::Instance(false, true)->GetMenusRoot()->GetFloat(Tile::eUser0) == 2.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579060 XB1.2.1 0x822D29C8 PC1.2 0x00578F60 PC1.1 0x0056C1E0 PC1.0 0x0056C3E0 XB1.0 ?.
Interface::enumMenus Interface::GetMenuModeType()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return (Interface::enumMenus)(InterfaceManager::Instance(false, true)->GetEnterStack(0));
    }
    return Interface::eNoMenu;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00579320 XB1.2.1 0x822DE9F0 PC1.2 0x00579220 PC1.1 0x0056C4B0 PC1.0 0x0056C6B0 XB1.0 ?.
void Interface::SetCursorPos(float afX, float afY)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Instance(false, true)->SetCursorPos(afX, afY);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579770 XB1.2.1 0x822D3A18 PC1.2 0x00579670 PC1.1 0x0056C910 PC1.0 0x0056CB10 XB1.0 ?.
void Interface::EmergencyCloseAllMenusAndBreakStuff()
{
    if (IsInMenuMode())
        InterfaceManager::Instance(false, true)->EmergencyCloseAllMenusAndBreakStuff();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00578CF0 XB1.2.1 0x822D3CF0 PC1.2 0x00578BF0 PC1.1 0x0056CAA0 PC1.0 0x0056CCA0 XB1.0 ?.
void Interface::ToggleReticle(SInt32 abForceSetTo)
{
    if (pPlayer && pPlayer->Get3D())
        InterfaceManager::Instance(false, true)->ToggleReticle(abForceSetTo);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578DA0 XB1.2.1 ? PC1.2 0x00578CA0 PC1.1 0x0056CF30 PC1.0 0x0056D130 XB1.0 ?.
void Interface::CloseMessageMenu()
{
    Menu* pMenu = (Menu*)Tile::GetMenuByClass(Interface::eMessageMenu);
    if (pMenu)
        delete pMenu;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A2D0 XB1.2.1 0x822D4F70 PC1.2 0x0057A1D0 PC1.1 0x0056D570 PC1.0 0x0056D770 XB1.0 ?.
Tile* Interface::CreateInventoryMenu()
{
    if (InterfaceManager::Instance(false, true)
        && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetPlayer3D())
        return InventoryMenu::Create();
    return 0;
}

// Whether the first person weapon tile is shown.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A310 XB1.2.1 0x822D5260 PC1.2 0x0057A210 PC1.1 0x0056D5B0 PC1.0 0x0056D7B0 XB1.0 ?.
bool Interface::GetInventoryMenuVisible()
{
    if (IsInMenuMode())
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
        return pTile && pTile->GetFloat(Tile::eVisible) != 1.0f;
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057A6F0 XB1.2.1 0x822D5970 PC1.2 0x0057A5F0 PC1.1 0x0056D990 PC1.0 0x0056DB90 XB1.0 ?.
void Interface::UpdateActorValue(ActorValue::Index aiWhich)
{
    if (IsInMenuMode())
    {
        StatsMenu* pstat = dynamic_cast<StatsMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eStatsMenu))->GetMenu());
        if (pstat)
            pstat->UpdateActorValue(aiWhich);
        HUDMainMenu* phud = dynamic_cast<HUDMainMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu))->GetMenu());
        if (phud)
            phud->UpdateActorValue(aiWhich);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A7D0 XB1.2.1 0x822D5AD0 PC1.2 0x0057A6D0 PC1.1 0x0056DA80 PC1.0 0x0056DC80 XB1.0 ?.
void Interface::UpdateLevelProgression()
{
    if (IsInMenuMode())
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
        if (pTile)
        {
            StatsMenu* pMenu = (StatsMenu*)pTile->GetMenu();
            if (pMenu)
                pMenu->UpdateLevelProgression();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057A8D0 XB1.2.1 0x822D5CF8 PC1.2 0x0057A7D0 PC1.1 0x0056DBA0 PC1.0 0x0056DDA0 XB1.0 ?.
Tile* Interface::CreateContainerMenu(TESObjectREFR* apContainer, bool abBarter, bool abDialogue, bool abPickpocket)
{
    if (IsInMenuMode())
        return ContainerMenu::Create(apContainer, abBarter, abDialogue, abPickpocket);
    return 0;
}

// Opens the dialog menu with the actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057A940 XB1.2.1 0x822D5DD8 PC1.2 0x0057A840 PC1.1 0x0056DC10 PC1.0 0x0056DE10 XB1.0 ?.
Tile* Interface::CreateTrainingMenu(Actor* apSpeaker)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return TrainingMenu::Create(apSpeaker);
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057AA20 XB1.2.1 0x822D5F90 PC1.2 0x0057A920 PC1.1 0x0056DCF0 PC1.0 0x0056DEF0 XB1.0 ?.
Tile* Interface::CreateClassMenu(TESClass* apClass)
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor() && InterfaceManager::Instance(0, 1)->GetMenusRoot())
    {
        Tile* pRoot = InterfaceManager::Instance(0, 1)->GetMenusRoot();
        if (pRoot->GetFloat(Tile::eUser0) == 2.0f)
            return ClassMenu::Create(apClass);
    }
    return 0;
}

// Starts a conversation.
// Opens the dialogue menu.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057AB00 XB1.2.1 0x822D6138 PC1.2 0x0057AA00 PC1.1 0x0056DDD0 PC1.0 0x0056DFD0 XB1.0 ?.
Tile* Interface::CreateDialogMenu(TESObjectREFR* apSpeaker, TESTopic* apGreetTopic)
{
    if (IsInMenuMode())
        return DialogMenu::Create((Actor*)apSpeaker, apGreetTopic);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057AC20 XB1.2.1 0x822D6350 PC1.2 0x0057AB20 PC1.1 0x0056DEF0 PC1.0 0x0056E0F0 XB1.0 ?.
Actor* Interface::InDialogWith()
{
    if (IsInMenuMode())
    {
        DialogMenu* pMenu = dynamic_cast<DialogMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eDialogMenu))->GetMenu());
        if (pMenu)
            return pMenu->GetSpeaker();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057AF10 XB1.2.1 0x822D67C8 PC1.2 0x0057AE10 PC1.1 0x0056E1F0 PC1.0 0x0056E3F0 XB1.0 ?.
void Interface::HideText()
{
    if (IsInMenuMode())
    {
        HUDSubtitleMenu* pMenu = dynamic_cast<HUDSubtitleMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu))->GetMenu());
        if (pMenu)
            pMenu->HideText();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057AFB0 XB1.2.1 0x822D68E8 PC1.2 0x0057AEB0 PC1.1 0x0056E290 PC1.0 0x0056E490 XB1.0 ?.
void Interface::ClearAllTextAndNotices()
{
    if (IsInMenuMode())
    {
        HUDSubtitleMenu* pMenu = dynamic_cast<HUDSubtitleMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu))->GetMenu());
        if (pMenu)
            pMenu->ClearAllTextAndNotices();
    }
}

// Whether the subtitle belongs to a sound.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B050 XB1.2.1 0x822D6A08 PC1.2 0x0057AF50 PC1.1 0x0056E330 PC1.0 0x0056E530 XB1.0 ?.
bool Interface::IsSoundHandle(TESGameSoundHandle* aphandle)
{
    if (IsInMenuMode())
    {
        HUDSubtitleMenu* pmenu = dynamic_cast<HUDSubtitleMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu))->GetMenu());
        if (pmenu)
            return pmenu->SoundHandleMatch(aphandle);
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B2D0 XB1.2.1 0x822D6ED8 PC1.2 0x0057B1D0 PC1.1 0x0056E5C0 PC1.0 0x0056E7C0 XB1.0 ?.
void Interface::SetHUDMagicIcon(const char* apPathname)
{
    if (IsInMenuMode())
    {
        HUDMainMenu* pmenu = dynamic_cast<HUDMainMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu))->GetMenu());
        if (pmenu)
            pmenu->SetMagicIcon(apPathname);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B370 XB1.2.1 0x822D7000 PC1.2 0x0057B270 PC1.1 0x0056E660 PC1.0 0x0056E860 XB1.0 ?.
bool Interface::CreateGenericMenu(const char* axXMLFilename, void (*afpResult)(), bool abQueue, void* apPointer, Interface::enumParamType aeType, ...)
{
    if (IsInMenuMode())
    {
        va_list xlist;
        va_start(xlist, aeType);
        return GenericMenu::Create(axXMLFilename, afpResult, abQueue, apPointer, aeType, (VaListPtr)&xlist);
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B38F18 XB1.2.1 ? PC1.2 0x00B38F18 PC1.1 0x00AF7720 PC1.0 0x00ADE990 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPCControlsTextPrefix;
// GLOBAL PC1.2.1 0x00B38F20 XB1.2.1 ? PC1.2 0x00B38F20 PC1.1 0x00AF8140 PC1.0 0x00ADF800 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sPCControlsTextNone;
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057C240 XB1.2.1 ? PC1.2 0x0057C140 PC1.1 0x0056FEA0 PC1.0 0x005700A0 XB1.0 ?.
void Interface::GetControlPushTextFor(SInt32 aiIndex, char* axReturn)
{
    if (aiIndex < 0 || aiIndex > 0x1D)
        return;
    *axReturn = 0;
    UInt8 ictrl = appMain->GetControls()->GetControl((USERACTIONS)aiIndex, DEVICE_MOUSE);
    if (ictrl < 9)
        strcpy(axReturn, psMouse[ictrl] ? psMouse[ictrl]->uValue.str : 0);
    else
    {
        ictrl = appMain->GetControls()->GetControl((USERACTIONS)aiIndex, DEVICE_KEYBOARD);
        if (ictrl < 0xEE)
            strcpy(axReturn, psKeyboard[ictrl] ? psKeyboard[ictrl]->uValue.str : 0);
        else
        {
            ictrl = appMain->GetControls()->GetControl((USERACTIONS)aiIndex, DEVICE_JOYSTICK);
            if (ictrl < 8)
                strcpy(axReturn, psJoystick[ictrl] ? psJoystick[ictrl]->uValue.str : 0);
        }
    }
    if (*axReturn)
    {
        BSStringT<char> xtemp(axReturn);
        sprintf(axReturn, "%s %s", sPCControlsTextPrefix.String(), xtemp.m_data);
        return;
    }
    strcpy(axReturn, sPCControlsTextNone.uValue.str);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B6A0 XB1.2.1 0x822D7588 PC1.2 0x0057B5A0 PC1.1 0x0056E9C0 PC1.0 0x0056EBC0 XB1.0 ?.
void Interface::CreateLockPickMenu(TESObjectREFR* apDoor)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* ptile = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (ptile->GetFloat(Tile::eUser0) != 2.0f)
            return;
        LockPickMenu* pmenu = dynamic_cast<LockPickMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eLockPickMenu))->GetMenu());
        if (pmenu)
            delete pmenu;
        LockPickMenu::Create(apDoor);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B740 XB1.2.1 0x822D76B0 PC1.2 0x0057B640 PC1.1 0x0056EA70 PC1.0 0x0056EC70 XB1.0 ?.
void Interface::CreateBookMenu(TESObjectBOOK* apBook, TESObjectREFR* apRef)
{
    if (InterfaceManager::Instance(false, true)
        && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot()
        && InterfaceManager::Instance(false, true)->GetMenusRoot()->GetFloat(Tile::eUser0) == 2.0f)
    {
        BookMenu* pmenu = dynamic_cast<BookMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eBookMenu))->GetMenu());
        if (pmenu)
            delete pmenu;
        BookMenu::Create(apBook, apRef);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B7E0 XB1.2.1 0x822D77E0 PC1.2 0x0057B6E0 PC1.1 0x0056EB20 PC1.0 0x0056ED20 XB1.0 ?.
void Interface::CreateRaceSexMenu()
{
    if (!IsInMenuMode())
        return;
#if OBLIVION_VERSION < OBLIVION_1_1_425
    pPlayer->DispelAllSpells();
#else
    pPlayer->DispelAllSpells(false);
#endif
    pPlayer->UpdateTarget(0.0f);
    g_processManager.FinishMagicHitEffect(pPlayer);
    g_processManager.UpdateTempEffects(0.0f);
    g_afGethitBlurParams[3] = g_fGethitIntensity = 0.0f;
    RaceSexMenu* pMenu = dynamic_cast<RaceSexMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu))->GetMenu());
    if (pMenu)
        delete pMenu;
    RaceSexMenu::Create(true);
}

// Shows the loading progress text.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057B950 XB1.2.1 0x822D7980 PC1.2 0x0057B850 PC1.1 0x0056EC80 PC1.0 0x0056EE80 XB1.0 ?.
void Interface::LoadingPercent(Interface::enumLoadingSection aiSection, float afValue)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        LoadingMenu::SetPercentage(aiSection, afValue);
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FAF20 XB1.2.1 ? PC1.2 0x009FAC40 PC1.1 0x009C8F40 PC1.0 0x009B9450 XB1.0 ?.
// DEST PC1.2.1 0x00A243D0 XB1.2.1 ? PC1.2 0x00A240F0 PC1.1 0x009F9600 PC1.0 0x009E7F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13200 XB1.2.1 0x82A74C04 PC1.2 0x00B13200 PC1.1 0x00AFA9F8 PC1.0 0x00AE14A8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDialogueSubtitles("bDialogueSubtitles:GamePlay", true);
// INIT PC1.2.1 0x009FAF80 XB1.2.1 ? PC1.2 0x009FACA0 PC1.1 0x009C8F60 PC1.0 0x009B9470 XB1.0 ?.
// DEST PC1.2.1 0x00A24400 XB1.2.1 ? PC1.2 0x00A24120 PC1.1 0x009F9610 PC1.0 0x009E7F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13208 XB1.2.1 ? PC1.2 0x00B13208 PC1.1 0x00AFA9D8 PC1.0 0x00AE1488 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bGeneralSubtitles("bGeneralSubtitles:GamePlay", true);
// INIT PC1.2.1 0x009FAFE0 XB1.2.1 ? PC1.2 0x009FAD00 PC1.1 0x009C8F80 PC1.0 0x009B9490 XB1.0 ?.
// DEST PC1.2.1 0x00A24430 XB1.2.1 ? PC1.2 0x00A24150 PC1.1 0x009F9620 PC1.0 0x009E7FA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13210 XB1.2.1 ? PC1.2 0x00B13210 PC1.1 0x00AFAA34 PC1.0 0x00AE14E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bCrossHair("bCrossHair:GamePlay", true);
// INIT PC1.2.1 0x009FB040 XB1.2.1 ? PC1.2 0x009FAD60 PC1.1 0x009C8FA0 PC1.0 0x009B94B0 XB1.0 ?.
// DEST PC1.2.1 0x00A24460 XB1.2.1 ? PC1.2 0x00A24180 PC1.1 0x009F9630 PC1.0 0x009E7FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13218 XB1.2.1 ? PC1.2 0x00B13218 PC1.1 0x00AFAA08 PC1.0 0x00AE14B8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bSaveOnRest("bSaveOnRest:GamePlay", true);
// INIT PC1.2.1 0x009FB0A0 XB1.2.1 ? PC1.2 0x009FADC0 PC1.1 0x009C8FC0 PC1.0 0x009B94D0 XB1.0 ?.
// DEST PC1.2.1 0x00A24490 XB1.2.1 ? PC1.2 0x00A241B0 PC1.1 0x009F9640 PC1.0 0x009E7FC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13220 XB1.2.1 ? PC1.2 0x00B13220 PC1.1 0x00AFA9CC PC1.0 0x00AE147C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bSaveOnWait("bSaveOnWait:GamePlay", true);
// INIT PC1.2.1 0x009FB100 XB1.2.1 ? PC1.2 0x009FAE20 PC1.1 0x009C8FE0 PC1.0 0x009B94F0 XB1.0 ?.
// DEST PC1.2.1 0x00A244C0 XB1.2.1 ? PC1.2 0x00A241E0 PC1.1 0x009F9650 PC1.0 0x009E7FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13228 XB1.2.1 ? PC1.2 0x00B13228 PC1.1 0x00AFA9E0 PC1.0 0x00AE1490 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bSaveOnTravel("bSaveOnTravel:GamePlay", true);
// INIT PC1.2.1 0x009FB160 XB1.2.1 ? PC1.2 0x009FAE80 PC1.1 0x009C9000 PC1.0 0x009B9510 XB1.0 ?.
// DEST PC1.2.1 0x00A244F0 XB1.2.1 ? PC1.2 0x00A24210 PC1.1 0x009F9660 PC1.0 0x009E7FE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13230 XB1.2.1 ? PC1.2 0x00B13230 PC1.1 0x00AFAA00 PC1.0 0x00AE14B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bSaveOnInteriorExteriorSwitch("bSaveOnInteriorExteriorSwitch:GamePlay", true);
// INIT PC1.2.1 0x009FB1C0 XB1.2.1 ? PC1.2 0x009FAEE0 PC1.1 0x009C9020 PC1.0 0x009B9530 XB1.0 ?.
// DEST PC1.2.1 0x00A24520 XB1.2.1 ? PC1.2 0x00A24240 PC1.1 0x009F9670 PC1.0 0x009E7FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B13238 XB1.2.1 ? PC1.2 0x00B13238 PC1.1 0x00AFAA20 PC1.0 0x00AE14D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisableDynamicCrosshair("bDisableDynamicCrosshair:GamePlay", false);

// Lowest debug text line drawn last frame.
// Set when the cursor texture has to be reloaded.
// GLOBAL PC1.2.1 0x00B3A6D0 XB1.2.1 ? PC1.2 0x00B3A6D0 PC1.1 0x00AFA998 PC1.0 0x00AE1448 XB1.0 ?. Name src: OR PDB
bool Interface::bIsDroppingInInventory;

// Defined in Oblivion/Interface/Menus/MagicMenu.cpp.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B420 XB1.2.1 0x822D7100 PC1.2 0x0057B320 PC1.1 0x0056E730 PC1.0 0x0056E930 XB1.0 ?.
void Interface::CreateSleepMenu(bool abSleep)
{
    if (InterfaceManager::Instance(false, true)
        && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot()
        && InterfaceManager::Instance(false, true)->GetMenusRoot()->GetFloat(Tile::eUser0) == 2.0f)
    {
        SleepWaitMenu* pmenu = dynamic_cast<SleepWaitMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eSleepWaitMenu))->GetMenu());
        if (pmenu)
            delete pmenu;
        SleepWaitMenu::Create(abSleep);
    }
}
// Message box callback of the serve time question.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057BD80 XB1.2.1 0x822D8280 PC1.2 0x0057BC80 PC1.1 0x0056F140 PC1.0 0x0056F340 XB1.0 ?.
void Interface::HideMagicPopupMenu()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor())
        MagicPopupMenu::Hide();
}

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822D3880 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Interface::HideMenuPopups()
{
    if (!IsInMenuMode())
        return;
    if (Interface::IsMenuIDVisible(Interface::eStatsMenu, 0))
        StatsMenu::HidePopup();
    if (Interface::IsMenuIDVisible(Interface::eInventoryMenu, 0))
    {
        Tile* ptile = Tile::GetMenuByClass(Interface::eInventoryMenu);
        if (ptile)
        {
            InventoryMenu* pmenu = (InventoryMenu*)ptile->GetMenu();
            if (pmenu && pmenu->pLastFocus)
                HideMagicPopupMenu();
        }
    }
    if (Interface::IsMenuIDVisible(Interface::eMagicMenu, 0))
    {
        Tile* ptile = Tile::GetMenuByClass(Interface::eMagicMenu);
        if (ptile)
        {
            MagicMenu* pmenu = (MagicMenu*)ptile->GetMenu();
            if (pmenu && pmenu->pLastFocus)
                HideMagicPopupMenu();
        }
    }
}
#endif

// Opens the loading menu.

// Whether a menu is open.

// Set while the world map tiles are being preloaded.

// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;

#include "TESShared/BSTimer.h"
#include "FpsUnlock.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// Values of the fKeyRepeatTime:Interface and fKeyRepeatInterval:Interface INI settings.
// GLOBAL PC1.2.1 0x00B135B0 XB1.2.1 ? PC1.2 0x00B135B0 PC1.1 0x00AFAA84 PC1.0 0x00AE1534 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fKeyRepeatTime;
// GLOBAL PC1.2.1 0x00B135B8 XB1.2.1 ? PC1.2 0x00B135B8 PC1.1 0x00AFAAE8 PC1.0 0x00AE1598 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fKeyRepeatInterval;

// Message menu tile under the warning cursor.
// GLOBAL PC1.2.1 0x00B3A6D8 XB1.2.1 ? PC1.2 0x00B3A6D8 PC1.1 0x00AFA9A0 PC1.0 0x00AE1450 XB1.0 ?. Name src: OR PDB
Tile* gpTarget_old;
// Menu of gpTarget_old.
// GLOBAL PC1.2.1 0x00B3A6DC XB1.2.1 ? PC1.2 0x00B3A6DC PC1.1 0x00AFA9A4 PC1.0 0x00AE1454 XB1.0 ?. Name src: OR PDB
MessageMenu* gpMenu_old;

// Menu page getters used by Interface::SaveGame; -1 when the menus are not set up.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char Interface::GetStatsPageNumber()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetStatsPageNumber();
    return -1;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char Interface::GetInventoryPageNumber()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetInventoryPageNumber();
    return -1;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char Interface::GetMagicPageNumber()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetMagicPageNumber();
    return -1;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char Interface::GetMapPageNumber()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetMapPageNumber();
    return -1;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 Interface::GetCurrentMainMenu()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetCurrentMainMenu();
    return -1;
}

// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
// GLOBAL PC1.2.1 0x00B12DB4 XB1.2.1 ? PC1.2 0x00B12DB4 PC1.1 0x00AFA858 PC1.0 0x00AE1308 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextFont;
#include "TESShared/BSTimer.h"
#include "Port/Platform.h"
extern SettingT<GameSettingCollection> sCantQuickSave;
extern SettingT<GameSettingCollection> sCantQuickLoad;
// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pLockLevelNames[6];

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005790E0 XB1.2.1 0x822D2AA0 PC1.2 0x00578FE0 PC1.1 0x0056C260 PC1.0 0x0056C460 XB1.0 ?.
bool Interface::IsMenuIDVisible(Interface::enumMenus aeMenuID, UInt32 abFadeStatesThatCountAsVisible)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
        {
            Tile* ptile = (Tile*)Tile::GetMenuByClass(aeMenuID);
            if (ptile)
            {
                if (abFadeStatesThatCountAsVisible && !(ptile->GetMenu()->xFadeState & abFadeStatesThatCountAsVisible))
                    return false;
                return ptile->GetFloat(Tile::eVisible) != 1.0f;
            }
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057BB20 XB1.2.1 0x822D7ED8 PC1.2 0x0057BA20 PC1.1 0x0056EF10 PC1.0 0x0056F110 XB1.0 ?.
bool Interface::ShowMagicPopupMenu(MagicItem* apTarget, float afX, float afY, float afBotBuffer, ItemChange* apObject, float afDepth)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && apTarget)
    {
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
        if (ptile || (ptile = MagicPopupMenu::Create()) != 0)
        {
            MagicPopupMenu* pmenu;
            if (ptile->GetMenu() && (pmenu = dynamic_cast<MagicPopupMenu*>(ptile->GetMenu())) != 0)
            {
                ptile->Set(Tile::eDepth, 0.0f);
                MagicPopupMenu::Show(apTarget, afX, afY, afBotBuffer, apObject, afDepth);
                return true;
            }
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057BCC0 XB1.2.1 0x822D8150 PC1.2 0x0057BBC0 PC1.1 0x0056F090 PC1.0 0x0056F290 XB1.0 ?.
bool Interface::ShowMagicPopupMenu(ItemChange* apItem, float afX, float afY, float afBotBuffer, float afDepth)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
        if (ptile || (ptile = MagicPopupMenu::Create()) != 0)
        {
            MagicPopupMenu* pmenu;
            if (ptile->GetMenu() && (pmenu = dynamic_cast<MagicPopupMenu*>(ptile->GetMenu())) != 0)
            {
                ptile->Set(Tile::eDepth, 0.0f);
                MagicPopupMenu::Show(apItem, afX, afY, afBotBuffer, afDepth);
                return true;
            }
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A060 XB1.2.1 0x822D4848 PC1.2 0x00579F60 PC1.1 0x0056D300 PC1.0 0x0056D500 XB1.0 ?.
void Interface::UpdateMap()
{
    if (Interface::IsInMenuMode())
        MapMenu::UpdateCurrentPage();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005791A0 XB1.2.1 0x822D2C30 PC1.2 0x005790A0 PC1.1 0x0056C330 PC1.0 0x0056C530 XB1.0 ?.
void Interface::PreIdleStuff()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor())
        InterfaceManager::Instance(0, 1)->PreIdleStuff();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005791E0 XB1.2.1 0x822D2C88 PC1.2 0x005790E0 PC1.1 0x0056C370 PC1.0 0x0056C570 XB1.0 ?.
void Interface::Idle()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Instance(false, true)->Idle();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579220 XB1.2.1 0x822D2CE0 PC1.2 0x00579120 PC1.1 0x0056C3B0 PC1.0 0x0056C5B0 XB1.0 ?.
void Interface::PostIdleStuff()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor())
        InterfaceManager::Instance(0, 1)->PostIdleStuff();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00579260 XB1.2.1 0x822D2D38 PC1.2 0x00579160 PC1.1 0x0056C3F0 PC1.0 0x0056C5F0 XB1.0 ?.
void Interface::Click(BSRenderedTexture* ap3DTarget)
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor() && !MoviePlayer::GetPlayingSequence())
        InterfaceManager::Instance(0, 1)->Click(ap3DTarget);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005792B0 XB1.2.1 ? PC1.2 0x005791B0 PC1.1 0x0056C440 PC1.0 0x0056C640 XB1.0 ?.
void Interface::SwapBuffers()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor())
        MoviePlayer::GetPlayingSequence();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057C980 XB1.2.1 0x822D2FB8 PC1.2 0x0057C880 PC1.1 0x0056FD70 PC1.0 0x0056FF70 XB1.0 ?.
void Interface::SetTargetREFR(TESObjectREFR* apRef)
{
    if (IsInMenuMode())
    {
        BSStringT<char> xMessage;
        if (apRef)
        {
            xMessage.SPrintF("\"%s\" (%08x)", apRef->GetFullName(), apRef->GetFormID());
            DebugText::Instance(true)->Print(xMessage.m_data, 640.0f, (float)(iDebugTextTopBottomOffset.Int() + 0x14), 2, -1, -1.0f, 0);
        }
        InterfaceManager::Instance(false, true)->SetTargetREFR(apRef);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057CAC0 XB1.2.1 0x822D3520 PC1.2 0x0057C9C0 PC1.1 0x0056FB60 PC1.0 0x0056FD60 XB1.0 ?.
void Interface::ShowMenus()
{
    if (!IsInMenuMode())
        return;
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    SInt32 iMenu = (SInt32)pManager->GetMenusRoot()->GetFloat(0x1771);
    if (!iMenu)
    {
        InterfaceManager::Instance(false, true)->PreLoadMenus();
        iMenu = 0x3EB;
    }
    InterfaceManager::PlayMenuSound(MENU_SOUND_INVENTORY_OPEN);
    switch (iMenu)
    {
    case 0x3FF:
        SetMapMenuVisible(true, false);
        break;
    case 0x3FE:
        SetMagicMenuVisible(true, false);
        break;
    case 0x3EA:
        SetInventoryMenuVisible(true, false);
        break;
    case 0x3EB:
        SetStatsMenuVisible(true, false);
        break;
    }
    pPlayer->CheckShieldTorch(0, 0);
    pManager->StealPlayerModel();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057CC00 XB1.2.1 0x822D3748 PC1.2 0x0057CB00 PC1.1 0x0056FCB0 PC1.0 0x0056FEB0 XB1.0 ?.
void Interface::HideMenus()
{
    if (IsInMenuMode())
    {
        InterfaceManager* pManager = InterfaceManager::Instance(false, true);
        SetMapMenuVisible(false, true);
        SetMagicMenuVisible(false, true);
        SetInventoryMenuVisible(false, true);
        SetStatsMenuVisible(false, true);
        pManager->ReturnPlayerModel();
        Interface::CloseContainer();
        Interface::ClosePauseMenu();
        pPlayer->CheckShieldTorch(0, 1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579870 XB1.2.1 0x822D3C08 PC1.2 0x00579770 PC1.1 0x0056CA20 PC1.0 0x0056CC20 XB1.0 ?.
void Interface::AboutToChangeCells()
{
    if (IsInMenuMode() && Interface::GetMenuMode())
        InterfaceManager::Instance(false, true)->ReturnPlayerModel();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005798F0 XB1.2.1 0x822D3DB0 PC1.2 0x005797F0 PC1.1 0x0056CB10 PC1.0 0x0056CD10 XB1.0 ?.
void Interface::ToggleSafeZone(SInt32 abForceSetTo)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Instance(false, true)->ToggleSafeZone(abForceSetTo);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579930 XB1.2.1 ? PC1.2 0x00579830 PC1.1 0x0056CB50 PC1.0 0x0056CD50 XB1.0 ?.
void Interface::WarningPrepCursor()
{
    Tile* pcursor = InterfaceManager::Instance(false, true)->GetCursor();
    pcursor->Set(Tile::eVisible, 2.0f);
    if (!pcursor->GetModel())
        pcursor->bfNeedsUpdate |= 2;
    pcursor->UpdateTile();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579970 XB1.2.1 ? PC1.2 0x00579870 PC1.1 0x0056CB90 PC1.0 0x0056CD90 XB1.0 ?.
void Interface::WarningUpdateCursor()
{
    if (!InterfaceManager::Instance(false, true) || !InterfaceManager::Instance(false, true)->GetCursor())
        return;
    InterfaceManager::Instance(false, true)->UpdateCursor();
    SInt32 iClick = appMain->GetControls()->GetUserAction(UACTN_USE, TF_RELEASED);
    Tile* pTile = InterfaceManager::Instance(false, true)->PickMenus(false);
    MessageMenu* pMenu = 0;
    if (pTile)
        pMenu = dynamic_cast<MessageMenu*>(pTile->GetMenu());
    if (pMenu != gpMenu_old)
    {
        gpMenu_old = 0;
        gpTarget_old = 0;
    }
    if (iClick)
    {
        if (!pMenu)
            return;
        if (pTile->GetValue(Tile::eID))
        {
#ifdef VIBLIVION_OBSE
            if (OBSEHooks::MenuClicked(pMenu, (SInt32)pTile->GetFloat(Tile::eID), pTile))
#endif
            pMenu->DoClick((SInt32)pTile->GetFloat(Tile::eID), pTile);
            gpTarget_old = 0;
            gpMenu_old = 0;
            return;
        }
    }
    if (!pMenu || !pTile->GetValue(Tile::eID) || pTile == gpTarget_old)
        return;
    if (gpTarget_old && gpMenu_old)
    {
        gpMenu_old->DoLeave((SInt32)gpTarget_old->GetFloat(Tile::eID), gpTarget_old);
    }
    if (pTile)
    {
        pMenu->DoEnter((SInt32)pTile->GetFloat(Tile::eID), pTile);
    }
    gpTarget_old = pTile;
    gpMenu_old = pMenu;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579AE0 XB1.2.1 ? PC1.2 0x005799E0 PC1.1 0x0056CCF0 PC1.0 0x0056CEF0 XB1.0 ?.
void Interface::SetFirstChanceTextureRelease()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        InterfaceManager::Instance(false, true)->bTextureRelease = true;
        Tile::UpdateAll();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579B20 XB1.2.1 0x822D3E18 PC1.2 0x00579A20 PC1.1 0x0056CD30 PC1.0 0x0056CF30 XB1.0 ?.
void Interface::ForceTextureRelease()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Instance(false, true)->ForceTextureRelease();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579F80 XB1.2.1 0x822D43D0 PC1.2 0x00579E80 PC1.1 0x0056D220 PC1.0 0x0056D420 XB1.0 ?.
Tile* Interface::CreateMapMenu()
{
    if (InterfaceManager::Instance(false, true)
        && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetPlayer3D())
        return MapMenu::Create();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057C420 XB1.2.1 0x822D4448 PC1.2 0x0057C320 PC1.1 0x0056F600 PC1.0 0x0056F800 XB1.0 ?.
void Interface::SetMapMenuVisible(bool abVisibility, bool abAnyVisibleState)
{
    if (!IsInMenuMode())
        return;
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    Tile* pinv = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    Tile* pmagic = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    Tile* pmap = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    bool bis_vis = Interface::IsMenuIDVisible(Interface::eMapMenu, abAnyVisibleState ? 0xB : 0);
    if (abVisibility)
    {
        if (!bis_vis)
        {
            if (pstat)
                pstat->GetMenu()->StartFadeOut();
            if (pmagic)
                pmagic->GetMenu()->StartFadeOut();
            if (pinv)
                pinv->GetMenu()->StartFadeOut();
            if (pmap || (pmap = CreateMapMenu()) != 0)
            {
                InterfaceManager* pManager = InterfaceManager::Instance(false, true);
                pManager->GetMenusRoot()->Set(0x1771, 1023.0f);
            }
            InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags &= ~1;
            MagicPopupMenu::HideImmediately();
            if (pmap)
                pmap->GetMenu()->StartFadeIn();
            Interface::UpdateMap();
        }
    }
    else if (bis_vis && pmap)
    {
        pmap->GetMenu()->StartFadeOut();
        InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags |= 1;
        pmap->GetMenu()->DoLeave(0, 0);
        MagicPopupMenu::HideImmediately();
    }
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    pManager->GetPlayer3D()->Update(0.0f, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579FC0 XB1.2.1 0x822D46E0 PC1.2 0x00579EC0 PC1.1 0x0056D260 PC1.0 0x0056D460 XB1.0 ?.
bool Interface::GetMapMenuVisible()
{
    if (IsInMenuMode())
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
        return pTile && pTile->GetFloat(Tile::eVisible) != 1.0f;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A0D0 XB1.2.1 0x822D4910 PC1.2 0x00579FD0 PC1.1 0x0056D370 PC1.0 0x0056D570 XB1.0 ?.
bool Interface::PreloadWorldMap()
{
    if (IsInMenuMode())
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
        if (pTile && pTile->GetMenu())
        {
            Tile* pMap = MapMenu::UpdateWorldMap();
            if (pMap)
            {
                Tile::bLoadHiddensAnyway = true;
                pMap->UpdateChildren(false);
                Tile::bLoadHiddensAnyway = false;
                return true;
            }
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A180 XB1.2.1 0x822D4A40 PC1.2 0x0057A080 PC1.1 0x0056D420 PC1.0 0x0056D620 XB1.0 ?.
Tile* Interface::CreateMagicMenu()
{
    if (InterfaceManager::Instance(false, true)
        && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetPlayer3D())
        return MagicMenu::Create();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057C5F0 XB1.2.1 0x822D4AB8 PC1.2 0x0057C4F0 PC1.1 0x0056F7D0 PC1.0 0x0056F9D0 XB1.0 ?.
void Interface::SetMagicMenuVisible(bool abVisibility, bool abAnyVisibleState)
{
    if (!IsInMenuMode())
        return;
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    Tile* pinv = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    Tile* pmagic = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    Tile* pmap = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    bool bis_vis = Interface::IsMenuIDVisible(Interface::eMagicMenu, abAnyVisibleState ? 0xB : 0);
    if (abVisibility)
    {
        if (!bis_vis)
        {
            if (pstat)
                pstat->GetMenu()->StartFadeOut();
            if (pinv)
                pinv->GetMenu()->StartFadeOut();
            if (pmap)
                pmap->GetMenu()->StartFadeOut();
            if (pmagic || (pmagic = CreateMagicMenu()) != 0)
            {
                InterfaceManager* pManager = InterfaceManager::Instance(false, true);
                pManager->GetMenusRoot()->Set(0x1771, 1022.0f);
            }
            InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags &= ~1;
            MagicPopupMenu::HideImmediately();
            Interface::UpdateMagic();
            if (pmagic)
            {
                ((MagicMenu*)pmagic->GetMenu())->ScrollToEquipped();
                pmagic->GetMenu()->StartFadeIn();
            }
        }
    }
    else if (bis_vis && pmagic)
    {
        pmagic->GetMenu()->StartFadeOut();
        InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags |= 1;
        MagicPopupMenu::HideImmediately();
    }
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    pManager->GetPlayer3D()->Update(0.0f, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A1C0 XB1.2.1 0x822D4D40 PC1.2 0x0057A0C0 PC1.1 0x0056D460 PC1.0 0x0056D660 XB1.0 ?.
bool Interface::GetMagicMenuVisible()
{
    if (IsInMenuMode())
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
        return pTile && pTile->GetFloat(Tile::eVisible) != 1.0f;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057C7C0 XB1.2.1 0x822D4FE8 PC1.2 0x0057C6C0 PC1.1 0x0056F9A0 PC1.0 0x0056FBA0 XB1.0 ?.
void Interface::SetInventoryMenuVisible(bool abVisibility, bool abAnyVisibleState)
{
    if (!IsInMenuMode())
        return;
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    Tile* pinv = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    Tile* pmagic = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    Tile* pmap = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    bool bis_vis = Interface::IsMenuIDVisible(Interface::eInventoryMenu, abAnyVisibleState ? 0xB : 0);
    if (abVisibility)
    {
        if (!bis_vis)
        {
            if (pstat)
                pstat->GetMenu()->StartFadeOut();
            if (pmagic)
                pmagic->GetMenu()->StartFadeOut();
            if (pmap)
                pmap->GetMenu()->StartFadeOut();
            if (!pinv)
                pinv = CreateInventoryMenu();
            else
                Interface::UpdateInventory(1);
            if (pinv)
            {
                InterfaceManager* pManager = InterfaceManager::Instance(false, true);
                pManager->GetMenusRoot()->Set(0x1771, 1002.0f);
            }
            InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags &= ~1;
            MagicPopupMenu::HideImmediately();
            if (pinv)
                pinv->GetMenu()->StartFadeIn();
        }
    }
    else if (bis_vis && pinv)
    {
        pinv->GetMenu()->StartFadeOut();
        InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags |= 1;
        MagicPopupMenu::HideImmediately();
    }
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    pManager->GetPlayer3D()->Update(0.0f, false);
}

// Names unknown.
// Refreshes the inventory menus.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057A3B0 XB1.2.1 0x822D53C8 PC1.2 0x0057A2B0 PC1.1 0x0056D650 PC1.0 0x0056D850 XB1.0 ?.
void Interface::UpdateInventory(bool abForceUpdate)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
        {
            Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
            if (ptile && (abForceUpdate || ptile->IsVisible()))
                InventoryMenu::UpdateList();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057BBF0 XB1.2.1 0x822D8018 PC1.2 0x0057BAF0 PC1.1 0x0056EFD0 PC1.0 0x0056F1D0 XB1.0 ?.
bool Interface::ShowMagicPopupMenu(EffectItem* apTarget, float afX, float afY, float afBotBuffer, float afDepth)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && apTarget)
    {
        Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eMagicPopupMenu);
        if (!ptile)
            ptile = MagicPopupMenu::Create();
        if (ptile && ptile->GetMenu() && dynamic_cast<MagicPopupMenu*>(ptile->GetMenu()))
        {
            ptile->Set(Tile::eDepth, 0.0f);
            MagicPopupMenu::Show(apTarget, afX, afY, afBotBuffer, afDepth);
            return true;
        }
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A440 XB1.2.1 0x822D54E0 PC1.2 0x0057A340 PC1.1 0x0056D6E0 PC1.0 0x0056D8E0 XB1.0 ?.
Tile* Interface::CreateStatsMenu()
{
    if (InterfaceManager::Instance(false, true)
        && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetPlayer3D())
        return StatsMenu::Create();
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057A480 XB1.2.1 0x822D5558 PC1.2 0x0057A380 PC1.1 0x0056D720 PC1.0 0x0056D920 XB1.0 ?.
void Interface::SetStatsMenuVisible(bool abVisibility, bool abAnyVisibleState)
{
    if (!IsInMenuMode())
        return;
    Tile* pstat = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    Tile* pinv = (Tile*)Tile::GetMenuByClass(Interface::eInventoryMenu);
    Tile* pmagic = (Tile*)Tile::GetMenuByClass(Interface::eMagicMenu);
    Tile* pmap = (Tile*)Tile::GetMenuByClass(Interface::eMapMenu);
    bool bis_vis = Interface::IsMenuIDVisible(Interface::eStatsMenu, abAnyVisibleState ? 0xB : 0);
    if (abVisibility)
    {
        if (!bis_vis)
        {
            if (pinv)
                pinv->GetMenu()->StartFadeOut();
            if (pmagic)
                pmagic->GetMenu()->StartFadeOut();
            if (pmap)
                pmap->GetMenu()->StartFadeOut();
            if (pstat || (pstat = CreateStatsMenu()) != 0)
            {
                InterfaceManager* pManager = InterfaceManager::Instance(false, true);
                pManager->GetMenusRoot()->Set(0x1771, 1003.0f);
            }
            InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags &= ~1;
            MagicPopupMenu::HideImmediately();
            if (pstat)
            {
                ((StatsMenu*)pstat->GetMenu())->UpdateAll();
                pstat->UpdateChildren(false);
                pstat->GetMenu()->StartFadeIn();
            }
        }
    }
    else if (bis_vis && pstat)
    {
        pstat->GetMenu()->StartFadeOut();
        InterfaceManager::Instance(false, true)->GetPlayer3D()->m_uFlags |= 1;
        MagicPopupMenu::HideImmediately();
    }
    InterfaceManager* pManager = InterfaceManager::Instance(false, true);
    pManager->GetPlayer3D()->Update(0.0f, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A650 XB1.2.1 0x822D5808 PC1.2 0x0057A550 PC1.1 0x0056D8F0 PC1.0 0x0056DAF0 XB1.0 ?.
bool Interface::GetStatsMenuVisible()
{
    if (IsInMenuMode())
    {
        Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
        return pTile && pTile->GetFloat(Tile::eVisible) != 1.0f;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B4C0 XB1.2.1 0x822D7228 PC1.2 0x0057B3C0 PC1.1 0x0056E7E0 PC1.0 0x0056E9E0 XB1.0 ?.
void Interface::CloseSleepMenu()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() &&
        InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* pRoot = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (pRoot->GetFloat(Tile::eUser0) == 2.0f)
        {
            SleepWaitMenu* pMenu = dynamic_cast<SleepWaitMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eSleepWaitMenu))->GetMenu());
            if (pMenu)
                pMenu->Close();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B560 XB1.2.1 0x822D7348 PC1.2 0x0057B460 PC1.1 0x0056E880 PC1.0 0x0056EA80 XB1.0 ?.
void Interface::CreatePauseMenu()
{
    if (IsInMenuMode() && !dynamic_cast<PauseMenu*>(((Tile*)Tile::GetMenuByClass(Interface::ePauseMenu))->GetMenu()))
        PauseMenu::Create();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00578E10 XB1.2.1 ? PC1.2 0x00578D10 PC1.1 0x0056EDF0 PC1.0 0x0056EFF0 XB1.0 ?.
void Interface::CreateLoadingMenu(TESForm* apLocation)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (!ptile)
        LoadingMenu::Create(apLocation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578E30 XB1.2.1 ? PC1.2 0x00578D30 PC1.1 0x0056EE10 PC1.0 0x0056F010 XB1.0 ?.
void Interface::CloseLoadingMenu()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (pTile)
    {
        LoadingMenu* pMenu = dynamic_cast<LoadingMenu*>(pTile->GetMenu());
        if (pMenu)
            InterfaceManager::Instance(false, true)->PopFromEnterStack(0x3EF, 0);
        delete pMenu;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00578E90 XB1.2.1 0x822D7D30 PC1.2 0x00578D90 PC1.1 0x0056EE70 PC1.0 0x0056F070 XB1.0 ?.
void Interface::SetSectionPercentages(float* afSectionPercentage)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    if (ptile)
    {
        LoadingMenu* pmenu = dynamic_cast<LoadingMenu*>(ptile->GetMenu());
        if (pmenu)
            pmenu->SetSectionPercentages(afSectionPercentage);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057BAC0 XB1.2.1 0x822D7DD8 PC1.2 0x0057B9C0 PC1.1 0x0056EEB0 PC1.0 0x0056F0B0 XB1.0 ?.
bool Interface::GetLoadingMenuVisible()
{
    if (!InterfaceManager::Instance(false, true) || !InterfaceManager::Instance(false, true)->GetCursor())
        return false;
    Tile* pMenu = (Tile*)Tile::GetMenuByClass(Interface::eLoadingMenu);
    return pMenu && (pMenu->GetFloat(Tile::eVisible) != 1.0f ? true : false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057BDB0 XB1.2.1 ? PC1.2 0x0057BCB0 PC1.1 0x0056F170 PC1.0 0x0056F370 XB1.0 ?.
void Interface::CloseMagicPopupMenu()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        MagicPopupMenu::Close();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057BDE0 XB1.2.1 0x822D82D0 PC1.2 0x0057BCE0 PC1.1 0x0056F1A0 PC1.0 0x0056F3A0 XB1.0 ?.
PersuasionMenu* Interface::GetPersuasionMenu()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::ePersuasionMenu);
    PersuasionMenu* pMenu = 0;
    if (pTile)
        pMenu = dynamic_cast<PersuasionMenu*>(pTile->GetMenu());
    return pMenu;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057CCC0 XB1.2.1 0x822D8358 PC1.2 0x0057CBC0 PC1.1 0x00570060 PC1.0 0x00570260 XB1.0 ?.
void Interface::CloseAllSupportMenus(bool abExceptSubtitleMenu)
{
    bClosingAllSupportMenus = true;
    Tile* proot = InterfaceManager::Instance(false, true)->GetMenusRoot();
    NiTListItem<Tile*>* xelem = proot->xChildren.m_pkHead;
    while (xelem)
    {
        Tile* pitem = proot->xChildren.GetNext(xelem);
        if (pitem && pitem->GetMenu())
        {
            switch (pitem->GetMenu()->GetClass())
            {
            case 0x3EA:
            case 0x3EB:
            case 0x3EC:
            case 0x3EF:
            case 0x3FE:
            case 0x3FF:
            case 0x415:
                continue;
            case 0x3F2:
                if (abExceptSubtitleMenu)
                    continue;
            }
            delete proot->xChildren.Remove(pitem);
        }
    }
    bClosingAllSupportMenus = false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057BE10 XB1.2.1 ? PC1.2 0x0057BD10 PC1.1 0x0056F1D0 PC1.0 0x0056F3D0 XB1.0 ?.
UInt16 Interface::GetSaveSize()
{
    SInt32 count = 8;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
        count = 9;
    return count;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057BE30 XB1.2.1 0x822D84E0 PC1.2 0x0057BD30 PC1.1 0x0056F1F0 PC1.0 0x0056F3F0 XB1.0 ?.
void Interface::SaveGame()
{
    char acStatsTab = GetStatsPageNumber();
    char acInventoryTab = GetInventoryPageNumber();
    char acMagicTab = GetMagicPageNumber();
    char acMapTab = GetMapPageNumber();
    SInt32 icurrentMainMenu = GetCurrentMainMenu();
    if (acStatsTab < 1)
        acStatsTab = 1;
    if (acInventoryTab < 1)
        acInventoryTab = 1;
    if (acMagicTab < 1)
        acMagicTab = 1;
    if (acMapTab < 1)
        acMapTab = 1;
    pSaveLoadGame->SaveGameData(&acStatsTab, 1);
    pSaveLoadGame->SaveGameData(&acInventoryTab, 1);
    pSaveLoadGame->SaveGameData(&acMagicTab, 1);
    pSaveLoadGame->SaveGameData(&acMapTab, 1);
    pSaveLoadGame->SaveGameData(&icurrentMainMenu, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
        pSaveLoadGame->SaveGameData(&RaceSexMenu::bFirstDisplay, 1);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057C000 XB1.2.1 0x822D8778 PC1.2 0x0057BF00 PC1.1 0x0056F3C0 PC1.0 0x0056F5C0 XB1.0 ?.
void Interface::LoadGame()
{
    char acInventoryTab;
    char acMagicTab;
    char acMapTab;
    char acStatsTab;
    SInt32 icurrentMainMenu;
    pSaveLoadGame->LoadGameData(&acInventoryTab, 1);
    pSaveLoadGame->LoadGameData(&acMagicTab, 1);
    pSaveLoadGame->LoadGameData(&acMapTab, 1);
    pSaveLoadGame->LoadGameData(&acStatsTab, 1);
    pSaveLoadGame->LoadGameData(&icurrentMainMenu, 4);
    SetMenuPageNumbers(acInventoryTab, acMagicTab, acMapTab, acStatsTab, icurrentMainMenu);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
        pSaveLoadGame->LoadGameData(&RaceSexMenu::bFirstDisplay, 1);
}

// GLOBAL PC1.2.1 0x00B131FC XB1.2.1 ? PC1.2 0x00B131FC PC1.1 0x00AD3DF8 PC1.0 0x00ABE808 XB1.0 ?. Name src: inferred
static UInt8 g_ucMessageButtonResult = 255;
class FaderManager;
extern SettingT<GameSettingCollection> fNoticeTextTimePerCharacter;
extern SettingT<GameSettingCollection> fDefaultNoticeTextDisplayTime;

// ---- moved from InterfaceManager.cpp: exe layout puts these in this TU ----
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00578CC0 XB1.2.1 ? PC1.2 0x00578BC0 PC1.1 0x0056C040 PC1.0 0x0056C240 XB1.0 ?.
void Interface::Init(bool abInitialLoad)
{
    InterfaceManager::Instance(true, abInitialLoad);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578CD0 XB1.2.1 0x822D2E00 PC1.2 0x00578BD0 PC1.1 0x0056C050 PC1.0 0x0056C250 XB1.0 ?.
void Interface::InitSecond()
{
    InterfaceManager::Instance(false, true)->InitSecond();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00578D50 XB1.2.1 0x822D3D58 PC1.2 0x00578C50 PC1.1 0x0056CAF0 PC1.0 0x0056CCF0 XB1.0 ?.
void Interface::SetCrosshairTargetType(TESObjectREFR* apObject)
{
    if (pPlayer && pPlayer->Get3D())
        HUDReticle::SetTargetType(apObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578EF0 XB1.2.1 ? PC1.2 0x00578DF0 PC1.1 0x0056C070 PC1.0 0x0056C270 XB1.0 ?.
void Interface::Free()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Free();
}

// ---- moved from Interface.cpp: exe layout puts these in this TU ----
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578F60 XB1.2.1 0x822D2470 PC1.2 0x00578E60 PC1.1 0x0056C0E0 PC1.0 0x0056C2E0 XB1.0 ?.
bool Interface::GetMenuMode()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->IsInMenuMode() != 0;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578FA0 XB1.2.1 0x822D2500 PC1.2 0x00578EA0 PC1.1 0x0056C120 PC1.0 0x0056C320 XB1.0 ?.
bool Interface::GetEnteringMenuMode()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->GetMenuMode() == 3;
    return false;
}

// Whether the debug text is shown.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005792E0 XB1.2.1 ? PC1.2 0x005791E0 PC1.1 0x0056C470 PC1.0 0x0056C670 XB1.0 ?.
bool Interface::IsDebugTextVisible()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor())
        return InterfaceManager::Instance(false, true)->IsDebugTextVisible();
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578FE0 XB1.2.1 0x822D2580 PC1.2 0x00578EE0 PC1.1 0x0056C160 PC1.0 0x0056C360 XB1.0 ?.
Interface::enumMenus Interface::GetTopMenuID()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return (Interface::enumMenus)InterfaceManager::Instance(false, true)->GetEnterStackTop();
    }
    return (Interface::enumMenus)0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0057C140 XB1.2.1 0x822D2658 PC1.2 0x0057C040 PC1.1 0x0056F500 PC1.0 0x0056F700 XB1.0 ?.
bool Interface::IsTopMenuID(Interface::enumMenus aeMenuID)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
        {
            SInt32 topid = InterfaceManager::Instance(false, true)->GetEnterStackTop();
            if (topid == 1 && (aeMenuID == Interface::eStatsMenu || aeMenuID == Interface::eInventoryMenu || aeMenuID == Interface::eMagicMenu || aeMenuID == Interface::eMapMenu))
                return Interface::IsMenuIDVisible(aeMenuID, 0);
            return topid == aeMenuID;
        }
    }
    return false;
}

#ifdef XENON
// Whether the file cache may read ahead: only once the top menu (the open one of the four menu pages) has fully faded in.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822D2798 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool Interface::AllowFileCaching()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor()
        && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
        {
            SInt32 topid = InterfaceManager::Instance(false, true)->GetEnterStackTop();
            Tile* pTile;
            if (topid == 1)
            {
                if (Interface::IsMenuIDVisible(Interface::eStatsMenu, 0))
                    pTile = Tile::GetMenuByClass(Interface::eStatsMenu);
                else if (Interface::IsMenuIDVisible(Interface::eInventoryMenu, 0))
                    pTile = Tile::GetMenuByClass(Interface::eInventoryMenu);
                else if (Interface::IsMenuIDVisible(Interface::eMagicMenu, 0))
                    pTile = Tile::GetMenuByClass(Interface::eMagicMenu);
                else if (Interface::IsMenuIDVisible(Interface::eMapMenu, 0))
                    pTile = Tile::GetMenuByClass(Interface::eMapMenu);
                else
                    return false;
            }
            else
                pTile = Tile::GetMenuByClass(topid);
            if (pTile && pTile->GetMenu())
                return pTile->GetMenu()->xFadeState == Menu::FADE_SHOWN;
        }
    }
    return false;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057C200 XB1.2.1 ? PC1.2 0x0057C100 PC1.1 0x0056F5C0 PC1.0 0x0056F7C0 XB1.0 ?.
void Interface::ToggleDebugTextVisible()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        InterfaceManager::Instance(false, true)->ToggleDebugTextVisible();
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0057C370 XB1.2.1 0x822D3E70 PC1.2 0x0057C270 PC1.1 0x0056FFC0 PC1.0 0x005701C0 XB1.0 ?.
void Interface::PrintLine(BSStringT<char> aFormat, ...)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        if ((MenuConsole::Instance(false) && MenuConsole::Instance(true)->IsVisible())
            || CombatController::GetShowVerboseMessages() || Repro::bActive)
        {
            va_list xlist;
            va_start(xlist, aFormat);
            MenuConsole::Instance(true)->PrintLine(aFormat.m_data, xlist);
            va_end(xlist);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00579370 XB1.2.1 ? PC1.2 0x00579270 PC1.1 0x0056C500 PC1.0 0x0056C700 XB1.0 ?.
void Interface::UpdateScreenShape(SInt32 isizex, SInt32 isizey)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        InterfaceManager::Instance(false, true)->UpdateScreenShape(isizex, isizey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005793B0 XB1.2.1 ? PC1.2 0x005792B0 PC1.1 0x0056C550 PC1.0 0x0056C750 XB1.0 ?.
void Interface::ToggleFullHelp()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor())
        InterfaceManager::Instance(0, 1)->bFullHelp = !InterfaceManager::Instance(0, 1)->bFullHelp;
}

// Whether subtitles show the speaker name.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579400 XB1.2.1 0x822D2E70 PC1.2 0x00579300 PC1.1 0x0056C5A0 PC1.0 0x0056C7A0 XB1.0 ?.
bool Interface::GetFullHelp()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
        return InterfaceManager::Instance(false, true)->bFullHelp;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00578D30 XB1.2.1 ? PC1.2 0x00578C30 PC1.1 0x0056CAD0 PC1.0 0x0056CCD0 XB1.0 ?.
void Interface::SetCrosshairTargetType(Interface::enumTargetType abType)
{
    if (pPlayer && pPlayer->Get3D())
        HUDReticle::SetTargetType(abType);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579440 XB1.2.1 0x822D2EE0 PC1.2 0x00579340 PC1.1 0x0056C5E0 PC1.0 0x0056C7E0 XB1.0 ?.
TESObjectREFR* Interface::GetTargetREFR()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return InterfaceManager::Instance(false, true)->pPickRef;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005794C0 XB1.2.1 0x822D30C0 PC1.2 0x005793C0 PC1.1 0x0056C660 PC1.0 0x0056C860 XB1.0 ?.
void Interface::SetPickREFR(TESObjectREFR* apRef)
{
    if (IsInMenuMode())
        InterfaceManager::Instance(false, true)->pCrossHairRef = (TESObjectREFR*)apRef;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579540 XB1.2.1 0x822D3198 PC1.2 0x00579440 PC1.1 0x0056C6E0 PC1.0 0x0056C8E0 XB1.0 ?.
TESObjectREFR* Interface::GetActivateREFR()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return (TESObjectREFR*)InterfaceManager::Instance(false, true)->GetActivateREFR();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005795C0 XB1.2.1 0x822D3270 PC1.2 0x005794C0 PC1.1 0x0056C760 PC1.0 0x0056C960 XB1.0 ?.
TESObjectREFR* Interface::GetTelekinesisREFR()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return InterfaceManager::Instance(false, true)->GetTelekinesisREFR();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579640 XB1.2.1 0x822D3348 PC1.2 0x00579540 PC1.1 0x0056C7E0 PC1.0 0x0056C9E0 XB1.0 ?.
NiPoint3 Interface::GetActivatePickLocation()
{
    if (IsInMenuMode())
    {
        InterfaceManager* pManager = InterfaceManager::Instance(false, true);
        return pManager->GetActivatePickLocation();
    }
    return NiPoint3::ZERO;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005796F0 XB1.2.1 0x822D3448 PC1.2 0x005795F0 PC1.1 0x0056C890 PC1.0 0x0056CA90 XB1.0 ?.
bool Interface::IsActivatePickFuzzy()
{
    if (IsInMenuMode())
        return InterfaceManager::Instance(false, true)->IsActivatePickFuzzy();
    return false;
}

// Shows or hides the menu scene graph while the menus are faded in.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005797E0 XB1.2.1 0x822D3AF0 PC1.2 0x005796E0 PC1.1 - PC1.0 - XB1.0 ?.
void Interface::SetMenuSystemVisible(bool abVisible)
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() &&
        InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* pRoot = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (pRoot->GetFloat(Tile::eUser0) == 2.0f)
            InterfaceManager::Instance(false, true)->GetMenusRoot()->GetModel()->SetBit(!abVisible, 1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00579B60 XB1.2.1 0x822E32F0 PC1.2 0x00579A60 PC1.1 0x0056CD70 PC1.0 0x0056CF70 XB1.0 ?.
void Interface::PrintLine(const char* apString, ...)
{
#ifdef VIBLIVION_OBSE
    if (OBSEHooks::QConsoleOutputSuppressed())  // OBSE's ToggleConsoleOutput
        return;
#endif
#ifdef VIBLIVION
    {
        va_list kArgs;
        va_start(kArgs, apString);
        FpsUnlock::HarnessConsoleLine(apString, kArgs);  // bHarnessConsoleLog: console output to Harness.log
        va_end(kArgs);
    }
#endif
#ifdef XENON
    // Xbox: console output is compiled out; the function is an empty stub.
#else
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        if (MenuConsole::Instance(true)->IsVisible() || CombatController::GetShowVerboseMessages() || Repro::bActive)
        {
            va_list args;
            va_start(args, apString);
            MenuConsole::Instance(true)->PrintLine(apString, args);
            va_end(args);
        }
    }
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00579BC0 XB1.2.1 0x822D3EB8 PC1.2 0x00579AC0 PC1.1 0x0056CDD0 PC1.0 0x0056CFD0 XB1.0 ?.
bool Interface::IsConsoleVisible()
{
    if (InterfaceManager::Instance(0, 1) && InterfaceManager::Instance(0, 1)->GetCursor() && MenuConsole::Instance(false))
        return MenuConsole::Instance(true)->IsVisible();
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00579C10 XB1.2.1 0x822D3F48 PC1.2 0x00579B10 PC1.1 0x0056CE20 PC1.0 0x0056D020 XB1.0 ?.
bool Interface::CreateMessageMenu(const char* aText, void (*afpResult)(), int aiFirstButtonResult, const char* axFirst, ...)
{
    if (!InterfaceManager::Instance(false, true) || !InterfaceManager::Instance(false, true)->GetCursor())
        return false;
    va_list xlist;
    va_start(xlist, axFirst);
    if (IsInMenuMode())
        return MessageMenu::Create(aText, afpResult, aiFirstButtonResult, axFirst, &xlist);
    return MessageMenu::CreateVisible(aText, afpResult, aiFirstButtonResult, axFirst, &xlist);
}

// Returns the pressed message box button.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578D70 XB1.2.1 0x822D4090 PC1.2 0x00578C70 PC1.1 0x0056CF00 PC1.0 0x0056D100 XB1.0 ?.
char Interface::GetMessageMenuResult()
{
    char ucButton = InterfaceManager::Instance(false, true)->cLastMessageButtonClicked;
    InterfaceManager::Instance(false, true)->cLastMessageButtonClicked = -1;
    return ucButton;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578DC0 XB1.2.1 0x822D40E8 PC1.2 0x00578CC0 PC1.1 0x0056CF50 PC1.0 0x0056D150 XB1.0 ?.
void InterfaceManager::LocalMessgeResults()
{
    g_ucMessageButtonResult = Interface::GetMessageMenuResult();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00579CF0 XB1.2.1 0x822D4110 PC1.2 0x00579BF0 PC1.1 0x0056CF80 PC1.0 0x0056D180 XB1.0 ?.
char Interface::CreateModalMessageMenu(const char* aText, SInt32 aiFirstButtonResult, const char* axFirst, ...)
{
#ifdef VIBLIVION
    if (FpsUnlock::QHarnessAutoAnswer(aText))
        return (char)aiFirstButtonResult;
#endif
    FaderManager* pFaders = pFaderManager;
    g_ucMessageButtonResult = 0xFF;
    pFaders->RemoveFader(FADER_TO_BLACK, true);
    if (!InterfaceManager::Instance(false, true) || !InterfaceManager::Instance(false, true)->GetCursor())
        return 0;
    va_list xlist;
    va_start(xlist, axFirst);
    bool bShown;
    if (IsInMenuMode())
        bShown = MessageMenu::Create(aText, InterfaceManager::LocalMessgeResults, aiFirstButtonResult, axFirst, &xlist);
    else
        bShown = MessageMenu::CreateVisible(aText, InterfaceManager::LocalMessgeResults, aiFirstButtonResult, axFirst, &xlist);
    if (!bShown)
        return 0;
    if (g_ucMessageButtonResult != 0xFF)
        return g_ucMessageButtonResult;
    do
    {
#ifndef XENON
        // The Xbox has no window message pump.
#ifdef VIBLIVION_SDL
        port::PumpEvents();
#else
        MSG kMsg;
        memset(&kMsg, 0, sizeof(kMsg));
        while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&kMsg);
            DispatchMessageA(&kMsg);
        }
#endif
#endif
        appMain->GetControls()->Poll();
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
            InterfaceManager::Instance(false, true)->PreIdleStuff();
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
            InterfaceManager::Instance(false, true)->Idle();
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
            InterfaceManager::Instance(false, true)->PostIdleStuff();
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && !MoviePlayer::GetPlayingSequence())
            InterfaceManager::Instance(false, true)->Click(0);
        if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
            MoviePlayer::GetPlayingSequence();
    } while (g_ucMessageButtonResult == 0xFF);
    return g_ucMessageButtonResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A260 XB1.2.1 0x822D4EA8 PC1.2 0x0057A160 PC1.1 0x0056D500 PC1.0 0x0056D700 XB1.0 ?.
void Interface::UpdateMagic()
{
    if (IsInMenuMode())
        MagicMenu::UpdateList();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057AA90 XB1.2.1 0x822D6070 PC1.2 0x0057A990 PC1.1 0x0056DD60 PC1.0 0x0056DF60 XB1.0 ?.
void Interface::CloseContainer()
{
    if (IsInMenuMode())
        ContainerMenu::Close();
}

// Opens the birth-sign page of the skills menu (SkillsMenu mode 3) during character generation.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057A9B0 XB1.2.1 0x822D5EB8 PC1.2 0x0057A8B0 PC1.1 0x0056DC80 PC1.0 0x0056DE80 XB1.0 ?.
Tile* Interface::CreateBirthSignMenu()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor() && InterfaceManager::Instance(false, true)->GetMenusRoot())
    {
        Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
        if (root->GetFloat(Tile::eUser0) == 2.0f)
            return SkillsMenu::Create(0, 3);
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057AB70 XB1.2.1 0x822D6218 PC1.2 0x0057AA70 PC1.1 0x0056DE40 PC1.0 0x0056E040 XB1.0 ?.
bool Interface::InDialog()
{
    if (IsInMenuMode())
    {
        DialogMenu* menu = dynamic_cast<DialogMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eDialogMenu))->GetMenu());
        return menu && menu->IsDialogActive();
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057ACC0 XB1.2.1 0x822D6478 PC1.2 0x0057ABC0 PC1.1 0x0056DF90 PC1.0 0x0056E190 XB1.0 ?.
bool Interface::ShowText(const char* apString, TESGameSoundHandle* apHandle, SInt32 abIsNotice, float afShowSeconds)
{
#ifdef VIBLIVION_OBSE
    if (OBSEHooks::QUIMessagesSuppressed())  // OBSE's ToggleUIMessages
        return false;
#endif
    float fDisplayTime = 0.0f;
    if (afShowSeconds > 0.0f)
        fDisplayTime = afShowSeconds;
    if (IsInMenuMode())
    {
        Tile* ptile;
        HUDSubtitleMenu* pmenu = dynamic_cast<HUDSubtitleMenu*>((ptile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu))->GetMenu());
        if (!pmenu)
            pmenu = dynamic_cast<HUDSubtitleMenu*>(HUDSubtitleMenu::Create()->GetMenu());
        if (pmenu)
            return pmenu->ShowText(apString, apHandle, (abIsNotice != 0) + 1, fDisplayTime);
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057ADD0 XB1.2.1 0x822D65F8 PC1.2 0x0057ACD0 PC1.1 0x0056E0A0 PC1.0 0x0056E2A0 XB1.0 ?.
bool Interface::ShowNotify(const char* apString, float afShowSeconds, const char* apIconFilename, const char* apSoundName)
{
    float fTempDisplayTime;
    float fDisplayTime = (afShowSeconds <= 0.0f)
        ? (fTempDisplayTime = strlen(apString) * fNoticeTextTimePerCharacter.uValue.f,
           fTempDisplayTime > fDefaultNoticeTextDisplayTime.uValue.f ? fTempDisplayTime : fDefaultNoticeTextDisplayTime.uValue.f)
        : afShowSeconds;
    if (IsInMenuMode())
    {
        Tile* ptile;
        HUDSubtitleMenu* pmenu = dynamic_cast<HUDSubtitleMenu*>((ptile = (Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu))->GetMenu());
        if (!pmenu)
            pmenu = dynamic_cast<HUDSubtitleMenu*>(HUDSubtitleMenu::Create()->GetMenu());
        if (pmenu)
            return pmenu->ShowNotify(apString, fDisplayTime, apIconFilename, apSoundName);
    }
    return false;
}

// Sets the sound the subtitle belongs to.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B0F0 XB1.2.1 0x822D6B40 PC1.2 0x0057AFF0 PC1.1 0x0056E3E0 PC1.0 0x0056E5E0 XB1.0 ?.
void Interface::SetSoundHandle(TESGameSoundHandle* aphandle)
{
    if (Interface::IsInMenuMode())
    {
        HUDSubtitleMenu* pmenu = dynamic_cast<HUDSubtitleMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDSubtitleMenu))->GetMenu());
        if (pmenu)
            pmenu->SetSoundHandle(aphandle);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0057B190 XB1.2.1 0x822D6C68 PC1.2 0x0057B090 PC1.1 0x0056E480 PC1.0 0x0056E680 XB1.0 ?.
void Interface::SetHUDWeaponIcon(const char* apPathname)
{
    if (IsInMenuMode())
    {
        HUDMainMenu* pmenu = dynamic_cast<HUDMainMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu))->GetMenu());
        if (pmenu)
            pmenu->SetWeaponIcon(apPathname);
    }
}

// Refreshes the HUD weapon display.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B230 XB1.2.1 0x822D6DB0 PC1.2 0x0057B130 PC1.1 0x0056E520 PC1.0 0x0056E720 XB1.0 ?.
void Interface::UpdateWeaponStatus()
{
    if (IsInMenuMode())
    {
        HUDMainMenu* pMenu = dynamic_cast<HUDMainMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu))->GetMenu());
        if (pMenu)
            pMenu->UpdateWeaponStatus(1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B600 XB1.2.1 0x822D7468 PC1.2 0x0057B500 PC1.1 0x0056E920 PC1.0 0x0056EB20 XB1.0 ?.
void Interface::ClosePauseMenu()
{
    if (IsInMenuMode() && !dynamic_cast<PauseMenu*>(((Tile*)Tile::GetMenuByClass(Interface::ePauseMenu))->GetMenu()))
        PauseMenu::Close();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B8E0 XB1.2.1 ? PC1.2 0x0057B7E0 PC1.1 0x0056EC20 PC1.0 0x0056EE20 XB1.0 ?.
SInt32 Interface::Print(const char* apText, float afX, float afY, SInt32 aiJustify, SInt32 aiLine)
{
    if (!InterfaceManager::Instance(false, true) || !InterfaceManager::Instance(false, true)->GetCursor())
        return 0;
    return DebugText::Instance(true)->Print(apText, afX, afY, aiJustify, aiLine, -1.0f, 0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0057B990 XB1.2.1 0x822D79F0 PC1.2 0x0057B890 PC1.1 0x0056ECC0 PC1.0 0x0056EEC0 XB1.0 ?.
void Interface::SetMenuPageNumbers(SInt8 acStatsPage, SInt8 acInventoryPage, SInt8 acMagicPage, SInt8 acMapPage, UInt32 auiMenu)
{
    if (!InterfaceManager::Instance(0, 1) || !InterfaceManager::Instance(0, 1)->GetCursor())
        return;
    InterfaceManager::Instance(0, 1)->SetStatsPageNumber(acStatsPage >= 1 ? NiMin(5, (SInt32)acStatsPage) : 1);
    InterfaceManager::Instance(0, 1)->SetInventoryPageNumber(acInventoryPage >= 1 ? NiMin(5, (SInt32)acInventoryPage) : 1);
    InterfaceManager::Instance(0, 1)->SetMagicPageNumber(acMagicPage >= 1 ? NiMin(5, (SInt32)acMagicPage) : 1);
    InterfaceManager::Instance(0, 1)->SetMapPageNumber(acMapPage >= 1 ? NiMin(5, (SInt32)acMapPage) : 1);
    if (auiMenu != 0x3EB && auiMenu != 0x3EA && auiMenu != 0x3FE && auiMenu != 0x3FF)
        auiMenu = 0x3EB;
    InterfaceManager::Instance(0, 1)->SetCurrentMainMenu(auiMenu);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578DF0 XB1.2.1 ? PC1.2 0x00578CF0 PC1.1 0x0056E700 PC1.0 0x0056E900 XB1.0 ?.
bool Interface::CheckGenericQueue()
{
    return GenericMenu::CheckQueue();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B400 XB1.2.1 ? PC1.2 0x0057B300 PC1.1 0x0056E710 PC1.0 0x0056E910 XB1.0 ?.
SInt32 Interface::GetGenericButtonClicked()
{
    return GenericMenu::GetButtonClicked();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0057A850 XB1.2.1 0x822D5BC8 PC1.2 0x0057A750 PC1.1 0x0056DB10 PC1.0 0x0056DD10 XB1.0 ?.
void UpdateStatsMenu()
{
    if (!InterfaceManager::Instance(false, true))
        return;
    if (!InterfaceManager::Instance(false, true)->GetCursor())
        return;
    if (!InterfaceManager::Instance(false, true)->GetMenusRoot())
        return;
    Tile* pRoot = InterfaceManager::Instance(false, true)->GetMenusRoot();
    if (pRoot->GetFloat(Tile::eUser0) != 2.0f)
        return;
    Tile* pStats = (Tile*)Tile::GetMenuByClass(Interface::eStatsMenu);
    if (!pStats)
        return;
    StatsMenu* pMenu = (StatsMenu*)pStats->GetMenu();
    if (pMenu)
        pMenu->UpdateAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool DialogMenu::IsDialogActive()
{
    return bDialogActive;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 GenericMenu::GetButtonClicked()
{
    return iButtonClicked;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057B410 XB1.2.1 ? PC1.2 0x0057B310 PC1.1 0x0056E720 PC1.0 0x0056E920 XB1.0 ?.
void* Interface::GetGenericPointerResult()
{
    return GenericMenu::pPointerReturn;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00578E00 XB1.2.1 ? PC1.2 0x00578D00 PC1.1 0x0056ECB0 PC1.0 0x0056EEB0 XB1.0 ?.
void Interface::ChaseBarUpdate()
{
    LoadingMenu::ChaseBarUpdate(0);
}

#ifdef XENON
// Whether a system notification (guide, sign-in, disconnected pad) is blocking the game.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822D8928 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool InterfaceManager::IsXUIUp()
{
    return XNotifyListener::Instance()->XUIIsUp();
}
#endif

// Number of interface values in the save being loaded.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0057C0A0 XB1.2.1 ? PC1.2 0x0057BFA0 PC1.1 0x0056F460 PC1.0 0x0056F660 XB1.0 ?.
void Interface::SetMainMenuDefaults()
{
    if (InterfaceManager::Instance(false, true) && InterfaceManager::Instance(false, true)->GetCursor())
    {
        InterfaceManager::Instance(false, true)->SetStatsPageNumber(1);
        InterfaceManager::Instance(false, true)->SetInventoryPageNumber(1);
        InterfaceManager::Instance(false, true)->SetMagicPageNumber(1);
        InterfaceManager::Instance(false, true)->SetMapPageNumber(4);
        InterfaceManager::Instance(false, true)->SetCurrentMainMenu(Interface::eStatsMenu);
    }
    RaceSexMenu::bFirstDisplay = true;
}
