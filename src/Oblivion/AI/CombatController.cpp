// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/CombatController.cpp).
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include <unordered_map>
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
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
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSFurnitureMarker.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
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
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DefaultCombatStyle.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/Audio/ImpactMixer.h"
#include "Oblivion/Dialogue/DialogueItem.h"
#include "Oblivion/Dialogue/DialogueResponse.h"
#include "TESShared/Havok/HitCaster.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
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
#include "Oblivion/Magic/ReanimateEffect.h"
#include "Oblivion/Magic/SummonCreatureEffect.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarGrid.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathBuilder.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathLow.h"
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
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/CombatFormulas.h"
#include "TESShared/InventoryChanges.h"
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
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/IOManager.h"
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
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/Havok/TEShavokUtilities.h"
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
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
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
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Magic/ParalysisEffect.h"
#include "TESShared/TESEnchantableForm.h"

// Specializations defined below, declared before first use (clang).
template <> NiTPointerMap<unsigned int, TESGameSoundHandle*>::~NiTPointerMap();

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float CombatTimer::ElapsedTime(float afTime)
{
    return afTime - fStartTime;
}

// GLOBAL PC1.2.1 0x00B3B910 XB1.2.1 ? PC1.2 0x00B3B910 PC1.1 0x00AFD824 PC1.0 0x00AE4150 XB1.0 ?. Name src: OR PDB
SInt32 CombatController::iStaggerPeriodicUpdateCounter;

// GLOBAL PC1.2.1 0x00B14B74 XB1.2.1 ? PC1.2 0x00B14B74 PC1.1 0x00AD54AC PC1.0 0x00ABFEBC XB1.0 ?. Name src: OR PDB
bool CombatController::bProcessCombat = true;

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CombatController::UpdateTimer(float afElapsedTime)
{
    fTimer = afElapsedTime + fTimer;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CombatController::SetCombatState(CombatState aeState)
{
    eLastCombatState = eCombatState;
    this->eCombatState = aeState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool CombatController::IsMagicStrategy(Strategy aeStrategy)
{
    return aeStrategy == RANGED_MAGIC || aeStrategy == MELEE_MAGIC || aeStrategy == BUFF || aeStrategy == RESTORE;
}

// GLOBAL PC1.2.1 0x00B37038 XB1.2.1 ? PC1.2 0x00B37038 PC1.1 0x00AF6480 PC1.0 0x00ADD608 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAICombatFleeScoreThreshold;
// Launch angle of a projectile.
// Clamped arc sine.

// Combat check between an actor and a target.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00621B40 XB1.2.1 0x823A7A60 PC1.2 0x006218C0 PC1.1 0x00610860 PC1.0 0x006109F0 XB1.0 ?.
CombatController::Strategy CombatController::ChooseStrategy(Actor* apAttacker, ItemChange* apWeapon, Actor* apTarget, float* afScore, bool abForceCombat, bool abCanYield)
{
    SInt32 action = 13;
    float fscore = -1.0f;
    bool bpreferRanged = apAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::PREFER_RANGED);
    bool bunderWater = apAttacker->IsSwimming();
    bool btargetReachable;
    if (apAttacker->GetCombatController())
    {
        CombatController* pcontroller = apAttacker->GetCombatController();
        if (pcontroller->GetTarget() && pcontroller->GetTarget()->IsSwimming() && !pcontroller->pAttacker->IsSwimming()
            && !pcontroller->pAttacker->FightsInWater())
            btargetReachable = false;
        else
            btargetReachable = pcontroller->bCanReachTarget;
    }
    else
    {
        BaseProcess* pProcess = apAttacker->GetCurrentAIProcess();
        btargetReachable = CombatController::CanReachTarget(apAttacker, apTarget, pProcess ? pProcess->GetLineSightonActor(apAttacker, apTarget)
            : (bool)apAttacker->LineOfSight(0, apTarget, 1, 0, 0));
    }
    ItemChange* puseWeapon = apWeapon ? apWeapon : apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1);
    TESObjectWEAP* pweapon = puseWeapon ? dynamic_cast<TESObjectWEAP*>(puseWeapon->GetContainerObject()) : 0;
    if (!pweapon && apAttacker->GetCombatController())
    {
        puseWeapon = 0;
        pweapon = apAttacker->GetCombatController()->pSummonableWeapon;
    }
    EnchantmentItem* pEnchantment;
    if (pweapon && (UInt8)pweapon->GetWeaponType() == WEAPON_STAFF && (pEnchantment = pweapon->GetFormEnchanting()) != 0)
    {
        EffectItemList* pList = pEnchantment;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float dCharge = puseWeapon->GetItemCharge();
#else
        double dCharge = puseWeapon->GetItemCharge();
#endif
        if (pList->GetCost(0) > dCharge)
        {
            puseWeapon = 0;
            pweapon = 0;
        }
    }
    CombatController* pcontroller = apAttacker->GetCombatController();
    bool bhasWeaponEquip = CombatController::CheckHasEquip(apAttacker, puseWeapon);
    UInt8 unarmed;
    if (pcontroller)
        unarmed = pcontroller->bHasHandToHandEquip;
    else
    {
        bool bhasHandToHandEquip = false;
        UInt16 group = apAttacker->GetAnimGroup(ANIM_GROUP_EQUIP, 0, 1);
        if (group)
        {
            Animation* pAnim = apAttacker->GetAnimation();
            void* sequence;
            if (pAnim && pAnim->GetAnimSequenceMap()->GetAt(group, (AnimSequenceBase*&)sequence))
                bhasHandToHandEquip = true;
        }
        unarmed = bhasHandToHandEquip;
    }
    SInt32 eattackSkill = -1;
    if (apAttacker->GetUseWeaponShield() && pweapon && bhasWeaponEquip)
    {
        if (apWeapon)
            fscore = CalcWeaponScore(apAttacker, apWeapon);
        else if (!puseWeapon)
            fscore = CombatController::CalcWeaponScore(apAttacker, pweapon, 1.0f, 0);
        else if (apAttacker->GetCombatController() && apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1))
            fscore = CalcWeaponScore(apAttacker, apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1));
        else
            fscore = apAttacker->GetCurrentAIProcess()->GetWeaponScore();
        UInt8 type = pweapon->GetWeaponType();
        if (type == 5 || type == 4)
        {
            action = 2;
            if (bunderWater)
            {
                fscore = 0.0f;
                action = 13;
            }
        }
        else
            action = 1;
        eattackSkill = pweapon->GetWeaponSkill();
    }
    if (pcontroller)
    {
        pcontroller->CheckSwimming();
        if (pcontroller->eCurrentStrategy == CombatController::SWIM_FLEE)
            return CombatController::SWIM_FLEE;
        if (pcontroller->eManeuverState != CombatController::ON_STATION && !btargetReachable && action == 1)
            fscore = 0.0f;
    }
    if (btargetReachable || apAttacker->IsCreature())
    {
        float range = 0.0f;
        if (pcontroller)
        {
            CombatMagicItem* spell = pcontroller->ChooseOffensiveSpell(range, CombatController::MELEE_MAGIC, pcontroller->bUseNoAreaSpells);
            pcontroller->pMeleeMagic = spell;
            if (range > fscore && range > 0.0f && spell && !puseWeapon)
            {
                fscore = range;
                action = 3;
                eattackSkill = spell->pMagicItem->GetAssociatedSkill();
            }
        }
        range = CombatFormulas::ChooseMeleeWeapon((float)apAttacker->GetAttackDamage(), 0, true);
        if (range > fscore && unarmed)
        {
            if (eattackSkill == -1 || apAttacker->GetActorValue((ActorValue::Index)ActorValue::HANDTOHAND) > apAttacker->GetActorValue((ActorValue::Index)eattackSkill))
            {
                fscore = range;
                action = 0;
            }
        }
    }
    if (pcontroller && !bunderWater)
    {
        float range = 0.0f;
        CombatMagicItem* spell = pcontroller->ChooseOffensiveSpell(range, CombatController::RANGED_MAGIC, pcontroller->bUseNoAreaSpells);
        pcontroller->pRangedMagic = spell;
        bool bweaponCheck = bpreferRanged ? true : !puseWeapon;
        if (range > fscore && spell && bweaponCheck)
        {
            fscore = range;
            action = 4;
            spell->pMagicItem->GetAssociatedSkill();
        }
    }
    if (bpreferRanged)
    {
        if (action == 2 || !apAttacker->GetCombatController() || apAttacker->GetCombatController()->pRangedMagic)
        {
            if (action == 3)
            {
                action = 4;
                if (pcontroller)
                    pcontroller->pRangedMagic->pMagicItem->GetAssociatedSkill();
            }
        }
    }
    if (!abForceCombat)
    {
        float fflee = CombatFormulas::ChooseFlee(apAttacker->GetActorFloatValue(ActorValue::HEALTH), (float)apAttacker->GetBaseActorValue(ActorValue::HEALTH),
            apAttacker->GetActorValue(ActorValue::CONFIDENCE));
        if (apAttacker->IsOverEncumbered())
            fflee = 0.0f;
        if (fflee > fscore && fflee > fAICombatFleeScoreThreshold.uValue.f
            && !apAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::FLEE_DISABLED))
        {
            fscore = fflee;
            action = 7;
        }
        if (abCanYield && apTarget == pPlayer && apAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::YIELD_ENABLED))
        {
            fflee = CombatFormulas::ChooseYield(fflee, apAttacker->GetActorValue(ActorValue::AGGRESSION), apAttacker->GetDisposition(apTarget));
            if (fflee > fscore && apTarget->WouldAcceptYield(apAttacker))
            {
                fscore = fflee;
                action = 5;
            }
        }
    }
    if (afScore)
        *afScore = fscore;
    return (CombatController::Strategy)action;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006156C0 XB1.2.1 0x823B2AC0 PC1.2 0x00615440 PC1.1 0x00605DC0 PC1.0 0x00605F50 XB1.0 ?.
Actor* CombatController::GetFacingTarget(Actor* apAttacker, float afRadius)
{
    if (apAttacker->GetCombatController())
    {
        Actor* ptarget = apAttacker->GetCombatController()->GetTarget();
        if (ptarget)
        {
            if (CombatController::IsTargetWithinStrikeAngle(apAttacker, ptarget, 0)
                && CombatController::GetDistanceBetweenFacingActors(apAttacker, ptarget, true) <= afRadius)
                return ptarget;
            return 0;
        }
    }
    Actor* result = 0;
    float fclosestDelta = 3.402823466e+38F;
    ReferenceProcessList* preflist = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    BSSimpleList<MobileObject*>* plist = preflist->GetHead();
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        Actor* pclosestTarget = (Actor*)plist->m_item;
        Actor* pItem = pclosestTarget;
        Actor* pactor = dynamic_cast<Actor*>((MobileObject*)pItem);
        plist = plist->m_pkNext;
        if (!pactor)
            continue;
        if (pactor != apAttacker && !pactor->IsDead(false) && pactor->Get3D())
        {
            if (CombatController::GetDistanceBetweenFacingActors(apAttacker, pactor, false) <= afRadius)
            {
                float fdelta = 3.402823466e+38F;
                if (CombatController::IsTargetWithinStrikeAngle(apAttacker, pactor, &fdelta) && fdelta <= fclosestDelta)
                {
                    result = pactor;
                    fclosestDelta = fdelta;
                }
            }
        }
        ExtraFollower* pfollow = pactor->GetExtra()->GetFollowerExtra();
        if (!pfollow)
            continue;
        for (BSSimpleList<Actor*>* ptemp = pfollow->pActorlist; ptemp; ptemp = ptemp->m_pkNext)
        {
            if (!ptemp->GetItem())
                break;
            Actor* pact = ptemp->m_item;
            if (pact->GetCurrentAIProcess() && !pact->GetCurrentAIProcess()->GetProcessLevel() && pact != apAttacker && !pact->IsDead(false) && pact->Get3D())
            {
                if (CombatController::GetDistanceBetweenFacingActors(apAttacker, pact, false) <= afRadius)
                {
                    float fdelta = 3.402823466e+38F;
                    if (CombatController::IsTargetWithinStrikeAngle(apAttacker, pact, &fdelta) && fdelta <= fclosestDelta)
                    {
                        result = pact;
                        fclosestDelta = fdelta;
                    }
                }
            }
        }
    }
    if (apAttacker != pPlayer)
    {
        float fplayerDistance = CombatController::GetDistanceBetweenFacingActors(apAttacker, pPlayer, false);
        float fdelta = 3.402823466e+38F;
        bool binStrikeAngle = CombatController::IsTargetWithinStrikeAngle(apAttacker, pPlayer, &fdelta);
        if (fplayerDistance <= afRadius && binStrikeAngle && fdelta <= fclosestDelta)
            result = pPlayer;
    }
    if (result && apAttacker->IsPc() && !pPlayer->LineOfSight(1, result, 1, 0, 0))
        result = 0;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006132D0 XB1.2.1 0x823B3AB0 PC1.2 0x00612F90 PC1.1 0x00602420 PC1.0 0x006024C0 XB1.0 ?.
float CombatController::FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity)
{
    float a = afDeltaXY * afGravity * afDeltaXY / (2.0f * afSpeed * afSpeed);
    float c = afDeltaZ * afDeltaZ + afDeltaXY * afDeltaXY;
    float b = -2.0f * a * afDeltaZ - afDeltaXY * afDeltaXY;
    float a2 = a * a;
    float d = b * b - c * 4.0f * a2;
    if (d >= 0.0f)
    {
        float fRoot = sqrt(d);
        float root1 = (fRoot - b) / (c + c);
        float root2 = (-b - fRoot) / (c + c);
        float t = NiMax(root1, root2);
        if (t >= 0.0f && t <= 1.0f)
        {
            t = sqrt(root1);
            float fAngle = NiACos(t);
            return NiSign(afDeltaZ) * fAngle;
        }
    }
    return NI_PI * 0.25f;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FD3F0 XB1.2.1 ? PC1.2 0x009FD110 PC1.1 0x009CFF40 PC1.0 0x009C0030 XB1.0 ?.
// DEST PC1.2.1 0x00A254F0 XB1.2.1 ? PC1.2 0x00A25210 PC1.1 0x009F9D30 PC1.0 0x009E86B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14B94 XB1.2.1 ? PC1.2 0x00B14B94 PC1.1 0x00AFD894 PC1.0 0x00AE41C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxHiPerfPCTargetCount("iMaxHiPerfPCTargetCount:Combat", 4);
// INIT PC1.2.1 0x009FD450 XB1.2.1 ? PC1.2 0x009FD170 PC1.1 0x009CFF60 PC1.0 0x009C0050 XB1.0 ?.
// DEST PC1.2.1 0x00A25520 XB1.2.1 ? PC1.2 0x00A25240 PC1.1 0x009F9D40 PC1.0 0x009E86C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14B9C XB1.2.1 ? PC1.2 0x00B14B9C PC1.1 0x00AFD86C PC1.0 0x00AE4198 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHiPerfPCTargetLOSTimer("fHiPerfPCTargetLOSTimer:Combat", 0.25f);
// INIT PC1.2.1 0x009FD4B0 XB1.2.1 ? PC1.2 0x009FD1D0 PC1.1 0x009CFF80 PC1.0 0x009C0070 XB1.0 ?.
// DEST PC1.2.1 0x00A25550 XB1.2.1 ? PC1.2 0x00A25270 PC1.1 0x009F9D50 PC1.0 0x009E86D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14BA4 XB1.2.1 ? PC1.2 0x00B14BA4 PC1.1 0x00AFD864 PC1.0 0x00AE4190 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLowPerfPCTargetLOSTimer("fLowPerfPCTargetLOSTimer:Combat", 0.5f);
// INIT PC1.2.1 0x009FD510 XB1.2.1 ? PC1.2 0x009FD230 PC1.1 0x009CFFA0 PC1.0 0x009C0090 XB1.0 ?.
// DEST PC1.2.1 0x00A25580 XB1.2.1 ? PC1.2 0x00A252A0 PC1.1 0x009F9D60 PC1.0 0x009E86E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14BAC XB1.2.1 ? PC1.2 0x00B14BAC PC1.1 0x00AFD850 PC1.0 0x00AE417C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1e+03f);
// INIT PC1.2.1 0x009FD570 XB1.2.1 ? PC1.2 0x009FD290 PC1.1 0x009CFFC0 PC1.0 0x009C00B0 XB1.0 ?.
// DEST PC1.2.1 0x00A255B0 XB1.2.1 ? PC1.2 0x00A252D0 PC1.1 0x009F9D70 PC1.0 0x009E86F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14BB4 XB1.2.1 ? PC1.2 0x00B14BB4 PC1.1 0x00AFD82C PC1.0 0x00AE4158 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMaxHiPerfNPCTargetCount("iMaxHiPerfNPCTargetCount:Combat", 4);
// INIT PC1.2.1 0x009FD5D0 XB1.2.1 ? PC1.2 0x009FD2F0 PC1.1 0x009CFFE0 PC1.0 0x009C00D0 XB1.0 ?.
// DEST PC1.2.1 0x00A255E0 XB1.2.1 ? PC1.2 0x00A25300 PC1.1 0x009F9D80 PC1.0 0x009E8700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14BBC XB1.2.1 ? PC1.2 0x00B14BBC PC1.1 0x00AFD874 PC1.0 0x00AE41A0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHiPerfNPCTargetLOSTimer("fHiPerfNPCTargetLOSTimer:Combat", 0.5f);
// INIT PC1.2.1 0x009FD630 XB1.2.1 ? PC1.2 0x009FD350 PC1.1 0x009D0000 PC1.0 0x009C00F0 XB1.0 ?.
// DEST PC1.2.1 0x00A25610 XB1.2.1 ? PC1.2 0x00A25330 PC1.1 0x009F9D90 PC1.0 0x009E8710 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14BC4 XB1.2.1 ? PC1.2 0x00B14BC4 PC1.1 0x00AFD8B4 PC1.0 0x00AE41E0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLowPerfNPCTargetLOSTimer("fLowPerfNPCTargetLOSTimer:Combat", 1.0f);
// INIT PC1.2.1 0x009FD690 XB1.2.1 ? PC1.2 0x009FD3B0 PC1.1 0x009D0020 PC1.0 0x009C0110 XB1.0 ?.
// DEST PC1.2.1 0x00A25640 XB1.2.1 ? PC1.2 0x00A25360 PC1.1 0x009F9DA0 PC1.0 0x009E8720 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14BCC XB1.2.1 ? PC1.2 0x00B14BCC PC1.1 0x00AFD884 PC1.0 0x00AE41B0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDebugCombatAvoidance("bDebugCombatAvoidance:Combat", false);

extern SettingT<GameSettingCollection> fCombatBuffStandoffTimer;
extern SettingT<GameSettingCollection> fCombatInTheWayTimer;
extern SettingT<GameSettingCollection> iAICombatMinDetection;
extern SettingT<GameSettingCollection> fArrowMaxDistance;
extern SettingT<GameSettingCollection> fArrowSpeedMult;
extern SettingT<GameSettingCollection> iAIYieldMaxHitCount;
extern SettingT<GameSettingCollection> fCrimeDispAttack;
extern SettingT<GameSettingCollection> fCombatSpeakTauntChance;
extern SettingT<GameSettingCollection> fCombatSpeakAttackChance;
extern SettingT<GameSettingCollection> fCombatStaffTimer;
extern SettingT<GameSettingCollection> fAIMagicTimer;
extern SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt16 CombatMagicItem::GetSaveSize()
{
    UInt16 size = 1;
    if (pEnchantedItem)
        size = pEnchantedItem->GetSaveSize() + 1;
    return size;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SaveCombatItem(CombatMagicItem* item)
{
    bool hasData = item->pEnchantedItem != 0;
    pSaveLoadGame->SaveGameData(&hasData, 1);
    if (item->pEnchantedItem)
        item->pEnchantedItem->SaveGame();
    UInt32 formID = 0;
    if (item->pMagicItem)
        formID = item->pMagicItem->GetMagicItemFormID();
    pSaveLoadGame->SaveNumericID(&formID, 4);
}

// Resolves the form IDs of an item after loading.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823BC1D0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CombatMagicItem::InitLoadGame()
{
    if (pEnchantedItem)
        pEnchantedItem->InitLoadGame();
    if (pMagicItem)
        pMagicItem = MagicItem::GetMagicItemByNumericID((UInt32)(uintptr_t)pMagicItem);
}

// GLOBAL PC1.2.1 0x00B372C8 XB1.2.1 0x82A72294 PC1.2 0x00B372C8 PC1.1 0x00AF6598 PC1.0 0x00ADD720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance;

// Whether the timer ran past its target time, also reporting when it ran past the minimum time.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612790 XB1.2.1 0x823BB0C8 PC1.2 0x00612440 PC1.1 0x00602BB0 PC1.0 0x00602C50 XB1.0 ?.
bool CombatTimer::Check(float afTime, bool* apbPastMinimum)
{
    if (apbPastMinimum && fMinimumTime > 0.0f)
        *apbPastMinimum = afTime - fStartTime > fMinimumTime;
    return afTime - fStartTime > fTargetTime;
}

// Orders magic items by descending raw cost.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00612740 XB1.2.1 0x823B95D0 PC1.2 0x006123F0 PC1.1 0x00602950 PC1.0 0x006029F0 XB1.0 ?.
SInt32 CombatController::MagicItemListCompareFn(CombatMagicItem* apCompare1, CombatMagicItem* apCompare2)
{
    float fcost1 = apCompare1->pMagicItem->GetRawCost();
    float fcost2 = apCompare2->pMagicItem->GetRawCost();
    if (fcost1 > fcost2)
        return -1;
    if (fcost1 < fcost2)
        return 1;
    return 0;
}

// GLOBAL PC1.2.1 0x00B36F70 XB1.2.1 0x82A71F3C PC1.2 0x00B36F70 PC1.1 0x00AF6038 PC1.0 0x00ADD1C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer;
template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B380F8 XB1.2.1 ? PC1.2 0x00B380F8 PC1.1 0x00AF7188 PC1.0 0x00ADE5A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMagicTrackingLimit;
extern SettingT<GameSettingCollection> fMagicTrackingLimitComplex;

// GLOBAL PC1.2.1 0x00B3B90C XB1.2.1 0x82AF15E4 PC1.2 0x00B3B90C PC1.1 0x00AFD820 PC1.0 0x00AE414C XB1.0 ?. Name src: OR PDB
SInt32 CombatController::iPCTargetCount;

// GLOBAL PC1.2.1 0x00B3B914 XB1.2.1 0x82AF15EC PC1.2 0x00B3B914 PC1.1 0x00AFD828 PC1.0 0x00AE4154 XB1.0 ?. Name src: OR PDB
SInt32 CombatController::iCombatantCount;

// Starts the combat music when the first combatant joins.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006136B0 XB1.2.1 ? PC1.2 0x00613370 PC1.1 0x006026B0 PC1.0 0x00602750 XB1.0 ?.
void CombatController::AddPCTarget()
{
    if (!iPCTargetCount)
    {
        AudioManager* audio = appMain->GetAudioManager();
        if (audio)
            audio->MediaQueue(4, 0, 1.0f);
    }
    iPCTargetCount++;
}

// Stops the combat music once the player leaves combat.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006136E0 XB1.2.1 0x823B6A38 PC1.2 0x006133A0 PC1.1 0x006026E0 PC1.0 0x00602780 XB1.0 ?.
void CombatController::RemovePCTarget()
{
    bool flag = pSaveLoadGame->GetSaveGameLoading();
    if (flag)
        return;
    if (iPCTargetCount <= 0)
        return;
    if (--iPCTargetCount > 0)
        return;
    iPCTargetCount = 0;
    if (!appMain->bQuitGame)
        pPlayer->SetBeenAttacked(false);
    AudioManager* audio = appMain->GetAudioManager();
    if (audio && !pPlayer->IsDying() && !pPlayer->IsDead(false))
        audio->MediaQueue(0xFFFF, 0, 1.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006183C0 XB1.2.1 0x823A5FC0 PC1.2 0x00618140 PC1.1 0x006094F0 PC1.0 0x00609680 XB1.0 ?.
void CombatController::Copy(TESForm* apCopy)
{
    if (apCopy->GetFormType() != CSTY_ID || !apCopy)
        return;
    CombatController* other = static_cast<CombatController*>(apCopy);
    TESPackage::Copy(other);
    BSSimpleList<CombatTarget*>* plist = other->pTargetList;
    if (plist && (!plist->IsEmpty()))
    {
        CombatTarget* ptarget = plist->m_item;
        if (ptarget)
            AddTarget(ptarget->pTargetActor, ptarget->GetPriority(), 0, 0.0f, 0.0f);
    }
    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_COMBAT;
    SetProcedure(PROCEDURE_COMBAT);
    fTimer = other->fTimer;
    bHasAcquired = other->bHasAcquired;
    bBlocking = other->bBlocking;
    bYielding = other->bYielding;
    bForceCombat = other->bForceCombat;
    SetEngageDistance(other->GetEngageDistance());
    eCurrentStrategy = other->eCurrentStrategy;
    eManeuverState = other->eManeuverState;
    eCombatState = other->eCombatState;
    eCurrentAttack = ANIM_GROUP_NONE;
    fLastDistance = -1.0f;
    bTimeUnchangingDistance = 0;
    bFirstUpdate = 0;
    fCombatPosition = other->fCombatPosition;
    eTargetSegmentInView = other->eTargetSegmentInView;
    iAdvanceMoveMode = other->iAdvanceMoveMode;
    fStandoffDistance = other->fStandoffDistance;
    bCanReachTarget = other->bCanReachTarget;
    bTurning = other->bTurning;
    bShootNow = other->bShootNow;
    bUseNoAreaSpells = other->bUseNoAreaSpells;
    ManeuverTimer.Copy(&other->ManeuverTimer);
    MeleeTimer.Copy(&other->MeleeTimer);
    AdvanceTimer.Copy(&other->AdvanceTimer);
    CloseTimer.Copy(&other->CloseTimer);
    bHasHandToHandEquip = other->bHasHandToHandEquip;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612F30 XB1.2.1 - PC1.2 0x00612BF0 PC1.1 0x00602090 PC1.0 0x00602130 XB1.0 ?.
float CombatController::GetEngageDistance()
{
    return pPackTarg->GetTargValue();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00614ED0 XB1.2.1 0x823A6190 PC1.2 0x00614C50 PC1.1 0x00605500 PC1.0 0x00605690 XB1.0 ?.
bool CombatController::Compare(TESForm* apCompare)
{
    CombatController* psource = dynamic_cast<CombatController*>(apCompare);
    if (!psource)
        return false;
    return TESPackage::Compare(apCompare) && GetTarget() == psource->GetTarget()
        && bHasAcquired == psource->bHasAcquired && bBlocking == psource->bBlocking && bYielding == psource->bYielding
        && bForceCombat == psource->bForceCombat && GetEngageDistance() == psource->GetEngageDistance();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614BE0 XB1.2.1 0x823BBB10 PC1.2 0x006148A0 PC1.1 0x006051C0 PC1.0 0x00605290 XB1.0 ?.
UInt16 CombatController::GetCombatMagicItemListSaveSize(BSSimpleList<CombatMagicItem*>* list)
{
    UInt16 size = 2;
    for (BSSimpleList<CombatMagicItem*>* node = list; node && (node->m_pkNext || node->GetItem()); node = node->m_pkNext)
    {
        if (node->GetItem())
            size += node->m_item->GetSaveSize() + 4;
    }
    return size;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612530 XB1.2.1 0x823A62A0 PC1.2 0x006121E0 PC1.1 0x00601D10 PC1.0 0x00601DB0 XB1.0 ?.
void CombatController::Save()
{
    TESPackage::Save();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612540 XB1.2.1 0x823A62A8 PC1.2 0x006121F0 PC1.1 0x00601D20 PC1.0 0x00601DC0 XB1.0 ?.
void CombatController::InitItem()
{
    TESPackage::InitItem();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006176C0 XB1.2.1 0x823B9C68 PC1.2 0x00617440 PC1.1 0x00607F70 PC1.0 0x00608100 XB1.0 ?.
UInt16 CombatController::GetSaveSize()
{
    UInt16 isize = TESPackage::GetSaveSize();
    UInt16 base = isize;
    if (pSaveLoadGame->UseSaveGameBlocks())
        isize += 6;
    UInt8 version = pSaveLoadGame->GetCurrentVersion();
    if (version >= 0x29)
    {
        UInt32 count = pTargetList->ItemsInList();
        isize += count * 0x10 + count + 2;
    }
    if (pSaveLoadGame->GetCurrentVersion() < 0x29)
    {
        UInt32 count = pTargetList->ItemsInList();
        isize += count * 8 + count + 2;
    }
    isize += 0x7F;
    if (version >= 0x3A)
        isize += 4;
    if (version >= 0x3D)
        isize += 1;
    if (version >= 0x5F)
    {
        isize += GetCombatMagicItemListSaveSize(pRangeMagicItems);
        isize += GetCombatMagicItemListSaveSize(pMeleeMagicItems);
        isize += GetCombatMagicItemListSaveSize(pRestoreMagicItems) + 0x15;
        if (pChosenBuffMagic)
            isize += pChosenBuffMagic->GetSaveSize() + 4;
        isize += 1;
        if (pChosenBoundArmorMagic)
            isize += pChosenBoundArmorMagic->GetSaveSize() + 4;
        isize += 1;
        if (pChosenBoundWeaponMagic)
            isize += pChosenBoundWeaponMagic->GetSaveSize() + 4;
        isize += 1;
        if (pChosenSummoningMagic)
            isize += pChosenSummoningMagic->GetSaveSize() + 4;
        isize += 1;
        if (pDiseaseMagic)
            isize += pDiseaseMagic->GetSaveSize() + 4;
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x66)
        isize += GetCombatMagicItemListSaveSize(pBackupBuffItems);
    LOG_SAVE_SIZE(isize - base, 0x2844, ".\\AI\\CombatController.cpp");
    return isize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00617930 XB1.2.1 0x823B9FB0 PC1.2 0x006176B0 PC1.1 0x00608170 PC1.0 0x00608300 XB1.0 ?.
void CombatController::SaveGame()
{
    TESPackage::SaveGame();
    SAVE_BLOCK_BEGIN_LOG();
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    BSSimpleList<CombatTarget*>* plist = pTargetList;
    while (plist)
    {
        if (plist->IsEmpty())
            break;
        CombatTarget* ptarget = plist->m_item;
        UInt32 itargetID = 0;
        if (ptarget->pTargetActor)
            itargetID = ptarget->pTargetActor->GetFormID();
        pSaveLoadGame->SaveNumericID(&itargetID, 4);
        SInt32 ipriority = ptarget->GetPriority();
        pSaveLoadGame->SaveGameData(&ipriority, 4);
        pSaveLoadGame->SaveGameData(&ptarget->bHighPriority, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x29)
        {
            pSaveLoadGame->SaveGameData(&ptarget->fDamageDone, 4);
            pSaveLoadGame->SaveGameData(&ptarget->fDamagetaken, 4);
        }
        icount++;
        plist = plist->m_pkNext;
    }
    *pcount = icount;
#ifdef XENON  // saves are little-endian
    NiEndian::Swap16((char*)pcount, 1);
#endif
    SaveGameData(&fTimer, 4);
    SaveGameData(&bHasAcquired, 1);
    SaveGameData(&bBlocking, 1);
    SaveGameData(&bYielding, 1);
    SaveGameData(&bHasEngagedPlayer, 1);
    SaveGameData(&bHasHandledPlayerYield, 1);
    SaveGameData(&bForceCombat, 1);
    SaveGameData(&cYieldHitCount, 1);
    SaveGameData(&cFleeHitCount, 1);
    pSaveLoadGame->SaveGameData(&eCurrentAttack, 4);
    SaveGameData(&fLastDistance, 4);
    SaveGameData(&bTimeUnchangingDistance, 1);
    SaveGameData(&bFirstUpdate, 1);
    pSaveLoadGame->SaveGameData(&eManeuverState, 4);
    pSaveLoadGame->SaveGameData(&eCurrentStrategy, 4);
    pSaveLoadGame->SaveGameData(&eCombatState, 4);
    SaveGameData(fPowerAttackRanges, 0x14);
    SaveGameData(&fCombatPosition, 4);
    SaveGameData(&iAdvanceMoveMode, 4);
    pSaveLoadGame->SaveGameData(&ManeuverTimer, 0xC);
    pSaveLoadGame->SaveGameData(&MeleeTimer, 0xC);
    pSaveLoadGame->SaveGameData(&AdvanceTimer, 0xC);
    pSaveLoadGame->SaveGameData(&CloseTimer, 0xC);
    UInt32 itakeCoverID;
    UInt32* pTakeCoverID = &itakeCoverID;
    *pTakeCoverID = pTakeCoverTarget ? pTakeCoverTarget->GetFormID() : 0;
    pSaveLoadGame->SaveNumericID(pTakeCoverID, 4);
    pSaveLoadGame->SaveGameData(&InTheWayTimer, 0xC);
    SaveGameData(&bHasSwitched, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3A)
        SaveGameData(&fStandoffDistance, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3D)
        SaveGameData(&bTurning, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5F)
    {
        SaveCombatMagicItemList(pRangeMagicItems);
        SaveCombatMagicItemList(pMeleeMagicItems);
        SaveCombatMagicItemList(pRestoreMagicItems);
        SaveCombatMagicItemID(pMeleeMagic);
        SaveCombatMagicItemID(pRangedMagic);
        SaveCombatMagicItemID(pRestoreMagic);
        SaveCombatMagicItemID(pCounterEffectMagic);
        SaveCombatMagicItemID(pBuffMagic);
        SaveCombatMagicItem(pChosenBuffMagic);
        SaveCombatMagicItem(pChosenBoundArmorMagic);
        SaveCombatMagicItem(pChosenBoundWeaponMagic);
        SaveCombatMagicItem(pChosenSummoningMagic);
        SaveCombatMagicItem(pDiseaseMagic);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x66)
        SaveCombatMagicItemList(pBackupBuffItems);
    SAVE_BLOCK_END(0x28AD, ".\\AI\\CombatController.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612860 XB1.2.1 0x823BBF00 PC1.2 0x00612510 PC1.1 0x00603280 PC1.0 0x00603320 XB1.0 ?.
void CombatController::SaveCombatMagicItemID(CombatMagicItem* item)
{
    UInt32 formID;
    if (item && item->pMagicItem)
        formID = item->pMagicItem->GetMagicItemFormID();
    else
        formID = 0;
    pSaveLoadGame->SaveNumericID(&formID, 4);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00614C30 XB1.2.1 0x823BBBC8 PC1.2 0x006148F0 PC1.1 0x00605210 PC1.0 0x006052E0 XB1.0 ?.
void CombatController::SaveCombatMagicItemList(BSSimpleList<CombatMagicItem*>* apList)
{
    UInt16 icount = 0;
    UInt16* pcount = (UInt16*)pSaveLoadGame->GetBufferPointer();
    pSaveLoadGame->SaveGameData(&icount, 2);
    for (BSSimpleList<CombatMagicItem*>* plist = apList; plist; plist = plist->m_pkNext)
    {
        if (!plist->m_pkNext && !plist->m_item)
            break;
        CombatMagicItem* pitem = plist->m_item;
        if (pitem)
            SaveCombatItem(pitem);
        icount++;
    }
    *pcount = icount;
#ifdef XENON  // saves are little-endian
    NiEndian::Swap16((char*)pcount, 1);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CombatController::SaveCombatMagicItem(CombatMagicItem* apItem)
{
    bool bHasItem = apItem != 0;
    pSaveLoadGame->SaveGameData(&bHasItem, 1);
    if (apItem)
        apItem->SaveGame();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CombatController::LoadCombatMagicItemID(CombatMagicItem** apItem)
{
    UInt32 uiFormID = 0;
    pSaveLoadGame->LoadNumericID(&uiFormID, 4);
    *apItem = (CombatMagicItem*)(uintptr_t)uiFormID;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006181F0 XB1.2.1 0x823BBC78 PC1.2 0x00617F70 PC1.1 0x006052F0 PC1.0 0x006053C0 XB1.0 ?.
void CombatController::LoadCombatMagicItemList(BSSimpleList<CombatMagicItem*>** apList)
{
    UInt16 icount = 0;
    pSaveLoadGame->LoadGameData(&icount, 2);
    if ((UInt16)icount)
    {
        *apList = new BSSimpleList<CombatMagicItem*>;
        for (SInt32 i = 0; i < (UInt16)icount; i++)
        {
            CombatMagicItem* pitem = new CombatMagicItem;
            pitem->LoadGame();
            (*apList)->Append(pitem);
        }
    }
    else
        *apList = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00618290 XB1.2.1 0x823BBFB8 PC1.2 0x00618010 PC1.1 0x00605430 PC1.0 0x00605500 XB1.0 ?.
void CombatController::LoadCombatMagicItem(CombatMagicItem** item)
{
    bool hasItem = item != 0;
    pSaveLoadGame->LoadGameData(&hasItem, 1);
    if (hasItem)
    {
        *item = new CombatMagicItem;
        (*item)->LoadGame();
    }
    else
        *item = 0;
}

// GLOBAL PC1.2.1 0x00B37200 XB1.2.1 ? PC1.2 0x00B37200 PC1.1 0x00AF64B8 PC1.0 0x00ADD640 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAINPCRacePowerChance;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006245B0 XB1.2.1 0x823A6BF0 PC1.2 0x00624330 PC1.1 0x006131A0 PC1.0 0x00613330 XB1.0 ?.
CombatController::Strategy CombatController::Update(float afElapsedTime)
{
    fFacingTargetDistance = -1.0f;
    if (!CombatController::bProcessCombat || !GetAttacker() || !pAttacker->Get3D() || !pAttacker->GetAnimation() || !pAttacker->GetCurrentAIProcess())
        return CombatController::NONE;
    Actor* pcurrentTarget = GetTarget();
    if (!pcurrentTarget)
    {
        pAttacker->StopCombat(0);
        return CombatController::NONE;
    }
    if (pAttacker->pCurrentProcess->GetFadeState())
        return CombatController::NONE;
    if (!pAttacker->GetActorValue(ActorValue::SPEED))
    {
        float ffudge = pAttacker->GetReach() * 0.25;
        float fdistance = pAttacker->GetDistanceFromReference(static_cast<TESObjectREFR*>(GetTarget()));
        if (fdistance > pAttacker->GetReach() + ffudge)
        {
            RemoveTarget(GetTarget());
            if (!GetTarget())
            {
                pAttacker->StopCombat(0);
                return CombatController::NONE;
            }
            return (CombatController::Strategy)eCurrentStrategy;
        }
    }
    if (!bFirstUpdate)
    {
        FirstUpdate();
        this->bFirstUpdate = 1;
        if (eManeuverState == CombatController::ON_STATION)
            CombatController::StartOnStation();
    }
    if (pAttacker->IsDead(false))
    {
        pAttacker->StopCombat(0);
        return CombatController::NONE;
    }
    UpdateTimer(afElapsedTime);
    if (static_cast<TESObjectREFR*>(GetTarget())->IsDead(false) || GetTarget()->GetDisabled())
    {
        GetAttacker()->StopCombat(static_cast<Actor*>(GetTarget()));
        return CombatController::NONE;
    }
    if (this->eCurrentStrategy == CombatController::CALMED)
        return CombatController::CALMED;
    bool bmidAttack = pAttacker->GetAnimation() && TESAnimGroup::IsPowerAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    if (bmidAttack)
    {
        FaceTarget();
        return (CombatController::Strategy)eCurrentStrategy;
    }
    if (pAttacker->GetAnimation() && (pAttacker->GetAnimAction() == ANIM_ACTION_RECOIL || pAttacker->GetAnimAction() == ANIM_ACTION_STAGGER))
        return (CombatController::Strategy)eCurrentStrategy;
    if (pAttacker->IsKnockedOut() || pAttacker->IsParalyzed())
        return (CombatController::Strategy)eCurrentStrategy;
    if (eCurrentStrategy == CombatController::FLEE || eCurrentStrategy == CombatController::SWIM_FLEE || this->eManeuverState == CombatController::RUN_AWAY)
    {
        Actor* plocalAttacker = pAttacker;
        CombatController::HandleFlee();
        return plocalAttacker->IsInCombat(true) ? (CombatController::Strategy)eCurrentStrategy : CombatController::NONE;
    }
    UpdatePeriodicItems(0);
    if (bInitializing)
        return (CombatController::Strategy)eCurrentStrategy;
    UpdateInTheWay();
    if (pAttacker->IsKnockedOut())
    {
        if (eCurrentStrategy != CombatController::NONE)
        {
            fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
        }
        if (!this->eManeuverState)
            return CombatController::NONE;
        SetManeuverState(ENGAGE);
        return CombatController::NONE;
    }
    FaceTarget();
    if (pAttacker->IsOverEncumbered() && this->eManeuverState != CombatController::MELEE_ALERT && this->eManeuverState != CombatController::RANGED_ALERT && eCurrentStrategy != CombatController::NONE)
        StartAlert();
    if (pAttacker->Actor::IsSurfacing())
        return CombatController::NONE;
    if (this->eManeuverState == CombatController::DISMOUNT)
    {
        HandleDismount();
        return CombatController::NONE;
    }
    if (pAttacker->GetHorse())
    {
        SetManeuverState(DISMOUNT);
        return (CombatController::Strategy)eCurrentStrategy;
    }
    if (eCurrentStrategy == CombatController::POST_YIELD)
    {
        HandlePostYield();
        return (CombatController::Strategy)eCurrentStrategy;
    }
    if (eCurrentStrategy == CombatController::YIELD)
    {
        HandleYield();
        return (CombatController::Strategy)eCurrentStrategy;
    }
    bool battackStatusChecked = false;
    if (eCurrentStrategy == CombatController::NONE && this->eManeuverState != CombatController::ACQUIRE)
    {
        CombatController::Strategy estrategy = SelectStrategy(0, 0);
        SetStrategy(estrategy);
        CheckAttackStatus();
        battackStatusChecked = true;
        if (!CanReachTarget())
        {
            if (IsRangeStrategy((CombatController::Strategy)estrategy))
            {
                StartRangedAlert();
                return (CombatController::Strategy)eCurrentStrategy;
            }
            if (pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::MELEE_ALERT_ALLOWED))
                StartMeleeAlert();
            return (CombatController::Strategy)eCurrentStrategy;
        }
    }
    if (GetTarget() == pPlayer && bHasEngagedPlayer)
    {
        if ((UInt8)pPlayer->IsYielding() && !bHasHandledPlayerYield)
        {
            bHasHandledPlayerYield = 1;
            pAttacker->OpponentYields(pPlayer);
            return (CombatController::Strategy)eCurrentStrategy;
        }
        if (!(UInt8)pPlayer->IsYielding() && bHasHandledPlayerYield)
            bHasHandledPlayerYield = 0;
    }
    if (eCurrentStrategy == CombatController::SWITCH)
    {
        HandleSwitch();
        return (CombatController::Strategy)eCurrentStrategy;
    }
    if (this->eManeuverState == CombatController::DISARMED)
    {
        HandleDisarmed();
        return (CombatController::Strategy)eCurrentStrategy;
    }
    CheckSwimming();
    if (!battackStatusChecked)
        CheckAttackStatus();
    if (iLastDetectionLevel < iAICombatMinDetection.uValue.i&& this->eManeuverState != CombatController::ON_STATION && this->eManeuverState != CombatController::REPOSITION && this->eManeuverState != CombatController::MELEE_ALERT && this->eManeuverState != CombatController::RANGED_ALERT && !CheckSwitchTarget(0))
    {
        TESTopic* pTopic = TESTopic::GetTopic(DT_DETECTION, 2);
        pAttacker->SetDialogueItemTarget(pPlayer);
        pAttacker->pCurrentProcess->ProcessGreet(pAttacker, pTopic, 0, 0, 1);
        StartAlert();
        return (CombatController::Strategy)eCurrentStrategy;
    }
    switch (this->eManeuverState)
    {
    case CombatController::ENGAGE:
        HandleEngage();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::RANGED_ALERT:
        HandleRangedAlert();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::ON_STATION:
        HandleOnStation();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::REPOSITION:
        HandleReposition();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::MELEE_ALERT:
        HandleMeleeAlert();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::DODGE:
        HandleDodge();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::IDLE:
        HandleIdle();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::CLOSE:
        HandleClose();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::ADVANCE:
        HandleAdvance();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::STANDOFF:
    case CombatController::STANDOFF_BACKUP:
        HandleStandoff();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::TAKE_COVER:
        HandleTakeCover();
        return (CombatController::Strategy)eCurrentStrategy;
    case CombatController::ACQUIRE:
        HandleAcquire();
        break;
    }
    return (CombatController::Strategy)eCurrentStrategy;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061FE90 XB1.2.1 0x823AD2F0 PC1.2 0x0061FC10 PC1.1 0x0060F960 PC1.0 0x0060FAF0 XB1.0 ?.
void CombatController::StartRangedAlert()
{
    if (CheckSwitchTarget(0))
        return;
    bShootNow = 1;
    if (CombatController::StartOnStation())
        return;
    ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
    SetManeuverState(RANGED_ALERT);
    StopMoving();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00621850 XB1.2.1 0x823AF828 PC1.2 0x006215D0 PC1.1 0x00610140 PC1.0 0x006102D0 XB1.0 ?.
void CombatController::HandleIdle()
{
    if (eManeuverState != CombatController::IDLE)
        return;
    if (ManeuverTimer.Check(fTimer, 0))
    {
        SetManeuverState(ENGAGE);
        return;
    }
    if ((GetTarget() && GetTarget()->IsAttacking()) || bRangedAllyWantsToShoot)
    {
        if (eCombatState == CombatController::HOLD)
        {
            eLastCombatState = CombatController::HOLD;
            this->eCombatState = CombatController::DONE;
            AttackDecision();
        }
        ManeuverDecision();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00612DA0 XB1.2.1 0x823B2628 PC1.2 0x00612A60 PC1.1 0x00601F50 PC1.0 0x00601FF0 XB1.0 ?.
void CombatController::SetProcedure(PROCEDURE aeProcedure)
{
    SInt32 iindex;
    for (iindex = 0; iindex < 2; iindex++)
    {
        if (CombatInterrupt[iindex] == aeProcedure)
            break;
    }
    BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
    if (iindex >= 2)
        return;
    pprocess->SetProcedureIndexRunning(iindex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614290 XB1.2.1 0x823B97D8 PC1.2 0x00613F50 PC1.1 0x00604FD0 PC1.0 0x006050A0 XB1.0 ?.
bool CombatController::CanReachTarget()
{
    if (GetTarget() && GetTarget()->IsSwimming() && !pAttacker->IsSwimming() && !pAttacker->FightsInWater())
        return false;
    return bCanReachTarget;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00613670 XB1.2.1 0x823B6318 PC1.2 0x00613330 PC1.1 0x006041C0 PC1.0 0x00604290 XB1.0 ?.
bool CombatController::IsActoraCombatTarget(Actor* apActor)
{
    bool found = false;
    for (BSSimpleList<CombatTarget*>* plist = pTargetList; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
    {
        if (plist->m_item->pTargetActor == apActor)
        {
            found = true;
            break;
        }
    }
    return found;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061B190 XB1.2.1 0x823B7810 PC1.2 0x0061AF10 PC1.1 0x0060C550 PC1.0 0x0060C6E0 XB1.0 ?.
void CombatController::BuildMagicLists()
{
    if (pAttacker->GetActorBase(false))
    {
        for (BSSimpleList<SpellItem*>* pspells = pAttacker->GetActorBase(false)->GetSpellList(); pspells; pspells = pspells->m_pkNext)
        {
            if (pspells->IsEmpty())
                break;
            SpellItem* pspell = pspells->m_item;
            if (!pspell)
                continue;
            MagicItem* item = pspell;
            if (item->GetSpellType() != MagicSystem::ABILITY && item->GetSpellType() != MagicSystem::DISEASE && pAttacker->CheckCast((MagicItem*)item, 0, 0, 0))
                AddMagicItemToLists(item, 0);
            if (item->GetSpellType() == MagicSystem::DISEASE)
                AddMagicItemToLists(item, 0);
        }
    }
    if (pAttacker->IsNPC())
    {
        bool bAllowTouch = Random() % 100 < iAINPCRacePowerChance.uValue.i;
        if (pAttacker->GetRace())
        {
            for (BSSimpleList<SpellItem*>* pspells = pAttacker->GetRace()->GetSpellList(); pspells; pspells = pspells->m_pkNext)
            {
                if (pspells->IsEmpty())
                    break;
                SpellItem* pspell = pspells->m_item;
                if (!pspell)
                    continue;
                MagicItem* item = pspell;
                if (item->GetSpellType() != MagicSystem::ABILITY && item->GetSpellType() != MagicSystem::DISEASE && pAttacker->CheckCast((MagicItem*)item, 0, 0, 0)
                    && ((item->GetSpellType() != MagicSystem::POWER && item->GetSpellType() != MagicSystem::LESSER_POWER) || bAllowTouch))
                    AddMagicItemToLists(item, 0);
                if (item->GetSpellType() == MagicSystem::DISEASE)
                    AddMagicItemToLists(item, 0);
            }
        }
    }
    for (BSSimpleList<SpellItem*>* pspells = pAttacker->GetCurrentAIProcess()->GetLeveledSpells(pAttacker, true); pspells; pspells = pspells->m_pkNext)
    {
        if (pspells->IsEmpty())
            break;
        SpellItem* pspell = pspells->m_item;
        if (!pspell)
            continue;
        MagicItem* item = pspell;
        if (item->GetSpellType() == MagicSystem::DISEASE)
            AddMagicItemToLists(item, 0);
        else if (pAttacker->CheckCast((MagicItem*)item, 0, 0, 0))
            AddMagicItemToLists(item, 0);
    }
    SInt32 icount = pAttacker->GetInventoryCount(false);
    for (SInt32 i = 0; i < icount; i++)
    {
        ItemChange* pitem = pAttacker->GetInventoryItem(i, false);
        if (!pitem)
            continue;
        switch (pitem->GetContainerObject()->GetFormType())
        {
        case ARMO_ID:
        case CLOT_ID:
        case WEAP_ID:
            delete pitem;
            continue;
        case ALCH_ID:
        {
            AlchemyItem* ppotion = dynamic_cast<AlchemyItem*>((TESBoundObject*)pitem->GetContainerObject());
            if (ppotion)
                AddMagicItemToLists(ppotion, pitem);
            break;
        }
        case BOOK_ID:
        {
            TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>((TESBoundObject*)pitem->GetContainerObject());
            if (pbook && pbook->GetFormEnchanting())
            {
                AddMagicItemToLists(pbook->GetFormEnchanting(), pitem);
                continue;
            }
            break;
        }
        }
        delete pitem;
    }
    if (pDiseaseMagic)
        ((MagicItem*)pDiseaseMagic->pMagicItem)->Preload(0);
    if (pChosenSummoningMagic)
        ((MagicItem*)pChosenSummoningMagic->pMagicItem)->Preload(0);
    if (pChosenBuffMagic)
        ((MagicItem*)pChosenBuffMagic->pMagicItem)->Preload(0);
    if (pChosenBoundArmorMagic)
        ((MagicItem*)pChosenBoundArmorMagic->pMagicItem)->Preload(0);
    if (pChosenBoundWeaponMagic)
    {
        ((MagicItem*)pChosenBoundWeaponMagic->pMagicItem)->Preload(0);
        if (pChosenBoundWeaponMagic->pMagicItem)
        {
            for (EffectItemList* plist = pChosenBoundWeaponMagic->pMagicItem; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
            {
                if (plist->IsEmpty())
                    break;
                if (pSummonableWeapon)
                    break;
                EffectItem* peffect = plist->m_item;
                if (peffect)
                {
                    EffectSetting* setting = peffect->GetEffectSetting();
                    if (setting->IsFlagSet(EffectSetting::USE_ASSOCIATED_WEAPON))
                        pSummonableWeapon = (TESObjectWEAP*)TESForm::GetFormByNumericID(setting->IsAssociatedItemUsed() ? setting->GetAssociatedItemID() : 0);
                }
            }
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0061B550 XB1.2.1 0x823BA5E8 PC1.2 0x0061B2D0 PC1.1 0x006086D0 PC1.0 0x00608860 XB1.0 ?.
void CombatController::LoadGame()
{
    TESPackage::LoadGame();
    LOAD_BLOCK_BEGIN_OUTER(0x28B5, ".\\AI\\CombatController.cpp");
    UInt16 icount;
    LoadGameData(&icount, 2);
    SInt32 i = 0;
    while (i < icount)
    {
        bool bhighPriority = false;
        float flastDamageTaken = 0.0f;
        float flastDamageDone = 0.0f;
        UInt32 itargetID;
        pSaveLoadGame->LoadNumericID(&itargetID, 4);
        SInt32 ipriority;
        pSaveLoadGame->LoadGameData(&ipriority, 4);
        if (ipriority < 0)
            ipriority = 0;
        if (pSaveLoadGame->GetCurrentVersion() >= 0x1E)
            pSaveLoadGame->LoadGameData(&bhighPriority, 1);
        if (pSaveLoadGame->GetCurrentVersion() >= 0x29)
        {
            pSaveLoadGame->LoadGameData(&flastDamageTaken, 4);
            pSaveLoadGame->LoadGameData(&flastDamageDone, 4);
        }
        if (itargetID)
        {
            CombatTarget* ptarget = new CombatTarget;
            ptarget->pTargetActor = (Actor*)(uintptr_t)itargetID;
            ptarget->SetPriority(ipriority);
            ptarget->bHighPriority = bhighPriority;
            ptarget->fDamageDone = flastDamageTaken;
            ptarget->fDamagetaken = flastDamageDone;
            pTargetList->Append(ptarget);
        }
        i++;
    }
    LoadGameData(&fTimer, 4);
    LoadGameData(&bHasAcquired, 1);
    LoadGameData(&bBlocking, 1);
    LoadGameData(&bYielding, 1);
    LoadGameData(&bHasEngagedPlayer, 1);
    LoadGameData(&bHasHandledPlayerYield, 1);
    LoadGameData(&bForceCombat, 1);
    LoadGameData(&cYieldHitCount, 1);
    LoadGameData(&cFleeHitCount, 1);
    pSaveLoadGame->LoadGameData(&eCurrentAttack, 4);
    LoadGameData(&fLastDistance, 4);
    LoadGameData(&bTimeUnchangingDistance, 1);
    LoadGameData(&bFirstUpdate, 1);
    pSaveLoadGame->LoadGameData(&eManeuverState, 4);
    pSaveLoadGame->LoadGameData(&eCurrentStrategy, 4);
    pSaveLoadGame->LoadGameData(&eCombatState, 4);
    LoadGameData(fPowerAttackRanges, 0x14);
    LoadGameData(&fCombatPosition, 4);
    LoadGameData(&iAdvanceMoveMode, 4);
    pSaveLoadGame->LoadGameData(&ManeuverTimer, 0xC);
    pSaveLoadGame->LoadGameData(&MeleeTimer, 0xC);
    pSaveLoadGame->LoadGameData(&AdvanceTimer, 0xC);
    pSaveLoadGame->LoadGameData(&CloseTimer, 0xC);
    UInt32 itakeCoverID = 0;
    pSaveLoadGame->LoadNumericID(&itakeCoverID, 4);
    if (itakeCoverID)
        pTakeCoverTarget = (Actor*)(uintptr_t)itakeCoverID;
    pSaveLoadGame->LoadGameData(&InTheWayTimer, 0xC);
    LoadGameData(&bHasSwitched, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3A)
        LoadGameData(&fStandoffDistance, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x3D)
        LoadGameData(&bTurning, 1);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5F)
    {
        LoadCombatMagicItemList(&pRangeMagicItems);
        LoadCombatMagicItemList(&pMeleeMagicItems);
        LoadCombatMagicItemList(&pRestoreMagicItems);
        LoadCombatMagicItemID(&pMeleeMagic);
        LoadCombatMagicItemID(&pRangedMagic);
        LoadCombatMagicItemID(&pRestoreMagic);
        LoadCombatMagicItemID(&pCounterEffectMagic);
        LoadCombatMagicItemID(&pBuffMagic);
        LoadCombatMagicItem(&pChosenBuffMagic);
        LoadCombatMagicItem(&pChosenBoundArmorMagic);
        LoadCombatMagicItem(&pChosenBoundWeaponMagic);
        LoadCombatMagicItem(&pChosenSummoningMagic);
        LoadCombatMagicItem(&pDiseaseMagic);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x66)
        LoadCombatMagicItemList(&pBackupBuffItems);
    LOAD_BLOCK_END(0x2922, ".\\AI\\CombatController.cpp");
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614D10 XB1.2.1 0x823BBDC8 PC1.2 0x006149D0 PC1.1 0x00605390 PC1.0 0x00605460 XB1.0 ?.
void CombatController::InitCombatMagicItemList(BSSimpleList<CombatMagicItem*>* apList)
{
    for (BSSimpleList<CombatMagicItem*>* node = apList; node && (node->m_pkNext || node->GetItem()); node = node->m_pkNext)
    {
        if (node->GetItem())
            node->m_item->InitLoadGame();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614D60 XB1.2.1 0x823BBE68 PC1.2 0x00614A20 PC1.1 0x006053E0 PC1.0 0x006054B0 XB1.0 ?.
CombatMagicItem* CombatController::FindCombatMagicItem(UInt32 formID, BSSimpleList<CombatMagicItem*>* list)
{
    CombatMagicItem* found = 0;
    for (BSSimpleList<CombatMagicItem*>* node = list; node && !node->IsEmpty() && !found; node = node->GetNext())
    {
        CombatMagicItem* item = node->GetItem();
        if (item && node->GetItem()->pMagicItem && node->GetItem()->pMagicItem->GetMagicItemFormID() == formID)
            found = node->GetItem();
    }
    return found;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00617E80 XB1.2.1 0x823BAE00 PC1.2 0x00617C00 PC1.1 0x00608CD0 PC1.0 0x00608E60 XB1.0 ?.
void CombatController::InitLoadGame()
{
    TESPackage::InitLoadGame();
    BSSimpleList<CombatTarget*>* plist = pTargetList;
    BSSimpleList<CombatTarget*>* plastList = 0;
    while (plist && !plist->IsEmpty())
    {
        CombatTarget* ptarget = plist->m_item;
        ptarget->pTargetActor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID((UInt32)(uintptr_t)ptarget->pTargetActor));
        if (ptarget->pTargetActor && !ptarget->pTargetActor->GetDisabled() && !ptarget->pTargetActor->GetDelete())
        {
            plastList = plist;
            plist = plist->m_pkNext;
        }
        else
        {
            if (!plastList)
                plist->RemoveHead();
            else
            {
                plastList->Remove(ptarget);
                plist = plastList->m_pkNext;
            }
            delete ptarget;
        }
    }
    if (pTakeCoverTarget)
    {
        UInt32 itakeCoverID = (UInt32)(uintptr_t)pTakeCoverTarget;
        pTakeCoverTarget = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(itakeCoverID));
    }
    eLastCombatState = eCombatState;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5F)
    {
        InitCombatMagicItemList(pRangeMagicItems);
        InitCombatMagicItemList(pMeleeMagicItems);
        InitCombatMagicItemList(pRestoreMagicItems);
        if (pChosenBuffMagic)
            pChosenBuffMagic->InitLoadGame();
        if (pChosenBoundArmorMagic)
            pChosenBoundArmorMagic->InitLoadGame();
        if (pChosenBoundWeaponMagic)
            pChosenBoundWeaponMagic->InitLoadGame();
        if (pChosenSummoningMagic)
            pChosenSummoningMagic->InitLoadGame();
        if (pDiseaseMagic)
            pDiseaseMagic->InitLoadGame();
        if (pChosenBuffMagic && pChosenBuffMagic->pMagicItem && (UInt32)(uintptr_t)pBuffMagic == pChosenBuffMagic->pMagicItem->GetMagicItemFormID())
            pBuffMagic = pChosenBuffMagic;
        else
            pBuffMagic = 0;
        pMeleeMagic = FindCombatMagicItem((UInt32)(uintptr_t)pMeleeMagic, this->pMeleeMagicItems);
        pRangedMagic = FindCombatMagicItem((UInt32)(uintptr_t)pRangedMagic, this->pRangeMagicItems);
        pRestoreMagic = FindCombatMagicItem((UInt32)(uintptr_t)pRestoreMagic, this->pRestoreMagicItems);
        pCounterEffectMagic = FindCombatMagicItem((UInt32)(uintptr_t)pCounterEffectMagic, this->pRestoreMagicItems);
    }
    if (pSaveLoadGame->GetCurrentVersion() >= 0x66)
        InitCombatMagicItemList(pBackupBuffItems);
    bFirstUpdate = 0;
    bInitializing = 1;
}

// Distance under which an added ally flags the combat.
// GLOBAL PC1.2.1 0x00B372B8 XB1.2.1 0x82A72284 PC1.2 0x00B372B8 PC1.1 0x00AF6644 PC1.0 0x00ADD7CC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614F80 XB1.2.1 0x823A6A60 PC1.2 0x00614D00 PC1.1 0x006055A0 PC1.0 0x00605730 XB1.0 ?.
bool CombatController::CheckAddAlly(Actor* apAlly)
{
    bool bResult = false;
    if (apAlly && apAlly != pAttacker && !CurrentAllies.IsInList(apAlly))
    {
        CurrentAllies.AddHead(apAlly);
        iCurrentAllyCount += 1;
        bResult = true;
        if (!pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::IGNORE_ALLIES_IN_AREA))
        {
            if (CombatController::GetDistanceBetweenFacingActors(apAlly, GetTarget(), false) < fAICombatNoAreaEffectAllyDistance.uValue.f)
                bUseNoAreaSpells = bResult;
        }
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00615010 XB1.2.1 0x823A6B78 PC1.2 0x00614D90 PC1.1 0x006033F0 PC1.0 0x006034C0 XB1.0 ?.
void CombatController::CheckRemoveAlly(Actor* apAlly)
{
    if (apAlly == pAttacker)
        return;
    CurrentAllies.Remove(apAlly);
    UInt32 count = CurrentAllies.ItemsInList();
    iCurrentAllyCount = count;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061FEF0 XB1.2.1 0x823AD5B0 PC1.2 0x0061FC70 PC1.1 0x0060FA20 PC1.0 0x0060FBB0 XB1.0 ?.
void CombatController::StartMeleeAlert()
{
    if (CheckSwitchTarget(0))
        return;
    bFirstReposition = true;
    if (CombatController::StartOnStation())
        return;
    SetManeuverState(MELEE_ALERT);
    ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
}

// GLOBAL PC1.2.1 0x00B37288 XB1.2.1 0x82A72254 PC1.2 0x00B37288 PC1.1 0x00AF6654 PC1.0 0x00ADD7DC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatMonitorBuffsTimer;
// GLOBAL PC1.2.1 0x00B372B0 XB1.2.1 0x82A7227C PC1.2 0x00B372B0 PC1.1 0x00AF5FE0 PC1.0 0x00ADD168 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatMaxAllySummonCount;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061FF40 XB1.2.1 0x823B1828 PC1.2 0x0061FCC0 PC1.1 0x0060FAE0 PC1.0 0x0060FC70 XB1.0 ?.
void CombatController::MonitorBuffs()
{
    if (eCurrentStrategy == CombatController::BUFF)
        return;
    CombatTimer* timer = &MonitorBuffsTimer;
    if (!(fTimer - timer->fStartTime > timer->fTargetTime))
        return;
    float duration = fCombatMonitorBuffsTimer.uValue.f;
    timer->Reset(fTimer, duration, -1.0f);
    if ((SInt32)iCurrentAllyCount <= iAICombatMaxAllySummonCount.uValue.i && !pAttacker->IsSwimming() && MonitorBuff(pChosenSummoningMagic))
        return;
    if (MonitorBuff(pChosenBoundArmorMagic))
        return;
    if (MonitorBuff(pChosenBoundWeaponMagic))
        return;
    if (!pChosenBuffMagic && pBackupBuffItems)
    {
        CombatMagicItem* item = this->pBackupBuffItems->m_item;
        pChosenBuffMagic = item;
        if (item)
            ((MagicItem*)item->pMagicItem)->Preload(0);
        ((BSSimpleList<CombatMagicItem*>*)this->pBackupBuffItems)->RemoveHead();
        BSSimpleList<CombatMagicItem*>* list = (BSSimpleList<CombatMagicItem*>*)this->pBackupBuffItems;
        if (list->IsEmpty())
        {
            delete list;
            this->pBackupBuffItems = 0;
        }
    }
    MonitorBuff(pChosenBuffMagic);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612EA0 XB1.2.1 0x823B28B8 PC1.2 0x00612B60 PC1.1 0x00602040 PC1.0 0x006020E0 XB1.0 ?.
void CombatController::SetEngageDistance(float afEngageDistance)
{
    pPackLoc->SetRadius((UInt32)FloatFloor(afEngageDistance));
    pPackTarg->SetTargValue(FloatToInt(afEngageDistance));
}

// Picks the next strategy, yielding first, and readies the weapon it needs.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006239D0 XB1.2.1 0x823A7720 PC1.2 0x00623750 PC1.1 0x006125A0 PC1.0 0x00612730 XB1.0 ?.
CombatController::Strategy CombatController::SelectStrategy(float* afScore, bool abForceCombat)
{
    TESForm* pWeapon;
    BaseProcess* pProcess;
    if (!pAttacker || !(pProcess = pAttacker->GetCurrentAIProcess()) || !pProcess->GetCurrentWeapon(1) || !(pWeapon = pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1)->GetContainerObject()))
        pWeapon = pSummonableWeapon;
    if (pSummonableWeapon || pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::DO_NOT_ACQUIRE))
        bHasAcquired = 1;
    if (pAttacker->GetUseWeaponShield() && !pWeapon && !bHasAcquired && eCurrentStrategy != CombatController::POST_YIELD)
        return CombatController::NONE;
    CombatController::Strategy eoldStrategy = this->eCurrentStrategy;
    SetStrategy(CombatController::YIELD);
    Actor* pActor = pAttacker;
    pYieldIdle = pIdleManager->GetIdleToPlay(pActor, GetTarget());
    SetStrategy(eoldStrategy);
    CombatController::Strategy estrategy = CombatController::ChooseStrategy(GetAttacker(), 0, GetTarget(), afScore, abForceCombat || bForceCombat, pYieldIdle != 0);
    if (pWeapon)
    {
        if (estrategy == CombatController::HANDTOHAND)
        {
            Actor* pOwner = pAttacker;
            pOwner->UnEquipObject((TESBoundObject*)GetCurrentWeapon(), 1, 0, 0, 1, 0);
        }
        else if (estrategy == CombatController::NONE)
        {
            TESObjectWEAP* pweap = (TESObjectWEAP*)pWeapon;
            switch (pweap->GetWeaponType())
            {
            case WEAPON_MARKSMAN_BOW:
                if (!pAttacker->GetCurrentAIProcess()->GetCurrentAmmo(1) && !bHasAcquired)
                    pAttacker->InitiateFindWeaponorArrow(1, 5);
            case WEAPON_STAFF:
                estrategy = CombatController::RANGED_WEAPON;
                pAttacker->SetWantWeaponDrawn(1);
                break;
            case WEAPON_BLADE_ONE_HAND:
            case WEAPON_BLADE_TWO_HAND:
            case WEAPON_BLUNT_ONE_HAND:
            case WEAPON_BLUNT_TWO_HAND:
                estrategy = CombatController::MELEE_WEAPON;
                pAttacker->SetWantWeaponDrawn(1);
                break;
            default:
                estrategy = CombatController::NONE;
                break;
            }
        }
    }
    if (IsAttackStrategy(estrategy))
    {
        SetStrategy(estrategy);
        DeterminePowerAttackDeltas();
        SetEngageDistance(GetCurrentAttackReach());
        SetStrategy(eoldStrategy);
    }
    return estrategy;
}

// GLOBAL PC1.2.1 0x00B3B908 XB1.2.1 ? PC1.2 0x00B3B908 PC1.1 0x00AFD81C PC1.0 0x00AE4148 XB1.0 ?. Name src: OR PDB
bool CombatController::bShowVerboseMessages;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00621270 XB1.2.1 0x823A8D48 PC1.2 0x00620FF0 PC1.1 0x00610700 PC1.0 0x00610890 XB1.0 ?.
void CombatController::CheckSwimming()
{
    if (!GetTarget())
        return;
    if (pAttacker->IsSwimming() && !pAttacker->FightsInWater())
    {
        GetTarget();
        if (eManeuverState == CombatController::ACQUIRE && pAttacker->GetCurrentAIProcess()->GetRunOncePackage() != this)
            pAttacker->GetCurrentAIProcess()->SetRunOncePackage(0);
        Strategy eStrategy = SWIM_FLEE;
        SetStrategy(eStrategy);
        SetManeuverState(ENGAGE);
        CombatController::HandleFlee();
        return;
    }
    if (this->eManeuverState == CombatController::ON_STATION || this->eManeuverState == CombatController::RANGED_ALERT)
        return;
    bool bOnStation = false;
    bool btargetSwimming = GetTarget()->IsSwimming();
    if (btargetSwimming && !pAttacker->IsSwimming() && pAttacker->IsAllowedToSwim())
    {
        if (IsRangeStrategy((CombatController::Strategy)eCurrentStrategy))
        {
            if (bNoMeleeWeapon && !pMeleeMagic)
            {
                if (bCanBeOnStation)
                    bOnStation = true;
                else
                {
                    StopMoving();
                    StartRangedAlert();
                    return;
                }
            }
        }
        else if (!pAttacker->FightsInWater())
        {
            StopMoving();
            StartMeleeAlert();
        }
    }
    if (!bOnStation)
    {
        if (pAttacker->SwimsOnly())
        {
            if (btargetSwimming)
                return;
        }
        else if ((pAttacker->IsAllowedToSwim() && pAttacker->FightsInWater()) || !btargetSwimming)
            return;
    }
    if (bCanBeOnStation)
    {
        CombatController::StartOnStation();
    }
    else
        StartAlert();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006213D0 XB1.2.1 0x823A9708 PC1.2 0x00621150 PC1.1 0x0060FCD0 PC1.0 0x0060FE60 XB1.0 ?.
void CombatController::AttackDecision()
{
    switch (eCombatState)
    {
    case CombatController::ATTACK:
        CombatController::HandleAttack();
        return;
    case CombatController::BLOCK:
        CombatController::HandleBlock();
        return;
    case CombatController::HOLD:
        HandleHold();
        return;
    case CombatController::DONE:
    {
        BaseProcess::FADE_STATE etargetFadeState = GetTarget() && GetTarget()->GetCurrentAIProcess() ? GetTarget()->GetCurrentAIProcess()->GetFadeState() : (BaseProcess::FADE_STATE)0;
        if (IsTargetUndetectable() || etargetFadeState)
            return;
        if (IsMeleeStrategy(eCurrentStrategy))
            MeleeDecision(0);
        else if (pMeleeMagic)
            MeleeDecision(1);
        if (eManeuverState != CombatController::ADVANCE && IsRangeStrategy((CombatController::Strategy)this->eCurrentStrategy))
            RangeDecision(0);
        if (pRangedMagic && !IsRangeStrategy((CombatController::Strategy)eCurrentStrategy))
            RangeDecision(1);
        break;
    }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061D320 XB1.2.1 0x823AFCC8 PC1.2 0x0061D0A0 PC1.1 0x0060E070 PC1.0 0x0060E200 XB1.0 ?.
void CombatController::StartAdvance()
{
    if (IsStandingOff())
        return;
    if (pAttacker->IsOverEncumbered())
        return;
    SetManeuverState(ADVANCE);
    float duration;
    if (AdvanceTimer.Check(fTimer, 0) && !pAttacker->IsMoving())
    {
        iAdvanceMoveMode = 0x101;
        duration = pAttacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)ANIM_GROUP_MOVE_FORWARD) > 0.5f ? pAttacker->GetAnimGroupDuration(ANIM_GROUP_MOVE_FORWARD) : 0.5f;
        AdvanceTimer.Reset(fTimer, duration, -1.0f);
    }
    else
    {
        iAdvanceMoveMode = 0x201;
        AdvanceTimer.Reset(fTimer, 0.0f, -1.0f);
    }
    ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061D5D0 XB1.2.1 0x823B0B20 PC1.2 0x0061D350 PC1.1 0x0060E310 PC1.0 0x0060E4A0 XB1.0 ?.
void CombatController::HandleDismount()
{
    if (eManeuverState != CombatController::DISMOUNT)
        return;
    BaseProcess* process = pAttacker->GetCurrentAIProcess();
    UInt8 type = process->GetPackageThatIsRunning()->GetPackType();
    if (pAttacker->GetHorse())
    {
        if (type == 0x16)
            return;
        Actor* self = pAttacker;
        TESPackage* package = process->GetPackageThatIsRunning();
        if (package && package->GetPackType() == 0x17)
            return;
        if (!self->GetHorse()->IsMountPointClear())
            self->GetHorse()->InitiateClearMountPositionPackage();
        self->InitiateDisMountHorsePackage();
        return;
    }
    if (process->GetPackageThatIsRunning() != this)
        process->SetRunOncePackage(0);
    if (eCurrentStrategy != CombatController::NONE)
        fCurrentAttackReach = -1.0f;
    this->eCurrentStrategy = CombatController::NONE;
    StartAdvance();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00623FA0 XB1.2.1 0x823B0A28 PC1.2 0x00623D20 PC1.1 0x00612B30 PC1.0 0x00612CC0 XB1.0 ?.
void CombatController::HandleAcquire()
{
    BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
    if (eManeuverState != CombatController::ACQUIRE || pprocess->GetPackageThatIsRunning() != this)
        return;
    if (!GetCurrentWeapon())
    {
        if (CombatController::bShowVerboseMessages)
            Interface::PrintLine("%.20s cannot find any weapons or ammo!", pAttacker->GetFullName());
        SetStrategy(SelectStrategy(0, 0));
        SetManeuverState(ENGAGE);
        return;
    }
    if (eCurrentStrategy != CombatController::NONE)
        fCurrentAttackReach = -1.0f;
    this->eCurrentStrategy = CombatController::NONE;
    StartAdvance();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006160B0 XB1.2.1 0x823B56D8 PC1.2 0x00615E30 PC1.1 0x00603FA0 PC1.0 0x00604070 XB1.0 ?.
void CombatController::StopMoving()
{
    pAttacker->ClearMoveMode(0xF);
    pAttacker->GetCurrentAIProcess()->SetMoveMode(0x200, 0);
    pAttacker->GetCurrentAIProcess()->SetMoveMode(0x100, 0);
    if (Main::GetSceneIsComplex())
        return;
    NiPoint3 d = MovementRestrictions.Location - pAttacker->GetLocationOnReference();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float dist = d.x * d.x + d.y * d.y + d.z * d.z;
#else
    float dist = d.SqrLength();
#endif
    if (dist >= fAIUpdateMovementRestrictionsDistance.uValue.f * fAIUpdateMovementRestrictionsDistance.uValue.f)
    {
        Maneuver t = eManeuverState;
        if (t != ADVANCE && t != ACQUIRE && t != DISMOUNT && t != RUN_AWAY && t != REPOSITION)
            MovementRestrictions.bReset = true;
    }
}

// GLOBAL PC1.2.1 0x00B37128 XB1.2.1 0x82AF1F24 PC1.2 0x00B37128 PC1.1 0x00AF6324 PC1.0 0x00ADD4AC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatMaxHoldScore;

// Chooses a hold maneuver while advancing.
// Movement of a power attack: the animation's delta per second over its attack time, scaled.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00615F70 XB1.2.1 0x823B5150 PC1.2 0x00615CF0 PC1.1 0x00603E70 PC1.0 0x00603F40 XB1.0 ?.
bool CombatController::GetPowerAttackDelta(Actor* apActor, ANIM_GROUP_ENUM aePowerAttack, NiPoint3& aNewPos)
{
    bool bresult = false;
    if (!apActor)
        return false;
    NiPoint3* pOut = &aNewPos;
    *pOut = NiPoint3::ZERO;
    UInt16 eanimGroup = apActor->GetAnimGroup(aePowerAttack, 0, 0);
    if (TESAnimGroup::IsPowerAttackAction(eanimGroup))
    {
        Animation* panim = apActor->GetAnimation();
        NiTPointerMap<unsigned short, AnimSequenceBase*>* pMap = (NiTPointerMap<unsigned short, AnimSequenceBase*>*)panim->GetAnimSequenceMap();
        AnimSequenceBase* panimSeq;
        if (pMap->GetAt(eanimGroup, panimSeq))
        {
            TESAnimGroup* panimGroup = panimSeq->GetSequenceToPlay(-1)->GetAnimGroup();
            NiPoint3 kDelta = panimGroup->GetDeltaPerSecond() * (panimGroup->GetTime(AGA_ATTACK_SWITCH) - panimGroup->GetTime(AGA_START));
            float fScale = apActor->GetScale();
            bresult = true;
            *pOut = kDelta * fScale;
        }
    }
    return bresult;
}

// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
#include "TESShared/Magic/MagicFormulas.h"
#include "TESShared/GlobalFunc.h"

// Draws one "<label> Magic: <name> (<type>)" line of the combat debug text.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00616840 XB1.2.1 ? PC1.2 0x006165C0 PC1.1 0x00604200 PC1.0 0x006042D0 XB1.0 ?.
void CombatController::DisplayMagicDebugText(CombatMagicItem* apItem, char* apLabel, bool abLeft, SInt32 aiLineHeight, SInt32* apY)
{
    SInt32 iY = *apY;
    char acBuffer[200];
    SInt32 iX;
    if (abLeft)
        iX = 10;
    else
        iX = 0x500 - iDebugTextLeftRightOffset.uValue.i;
    float fX = (float)iX;
    SInt32 iColor = abLeft ? 1 : 3;
    if (apItem && apItem->pMagicItem)
    {
        if (apItem->pEnchantedItem)
        {
            const char* pcType = MagicSystem::GetMagicTypeName((MagicSystem::SpellType)apItem->pMagicItem->GetSpellType());
            sprintf(acBuffer, "%s Magic: %s (%s)", apLabel, apItem->pEnchantedItem->GetFullName(), pcType);
        }
        else
        {
            const char* pcType = MagicSystem::GetMagicTypeName((MagicSystem::SpellType)apItem->pMagicItem->GetSpellType());
            sprintf(acBuffer, "%s Magic: %s (%s)", apLabel, apItem->pMagicItem->GetFullName(), pcType);
        }
        Interface::Print(acBuffer, fX, (float)iY, iColor, (UInt32)-1);
        iY += aiLineHeight;
    }
    *apY = iY;
}

// Whether the combat style allows a power attack of the given action.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006134C0 XB1.2.1 0x823B54A8 PC1.2 0x00613180 PC1.1 0x00602590 PC1.0 0x00602630 XB1.0 ?.
bool CombatController::CanDoPowerAttack(ANIM_GROUP_ENUM aeAnimGroup)
{
    bool bResult = false;
    if ((float)(SInt8)pAttacker->GetCombatStyle()->GetPowerAttackChance() > 0.0f)
    {
        bResult = true;
        if (pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::USE_PA_PERCENT_CHANCE))
        {
            switch (aeAnimGroup)
            {
            case ANIM_GROUP_ATTACK_NORMAL_POWER:
                bResult = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackNormalChance() > 0;
                break;
            case ANIM_GROUP_ATTACK_FORWARD_POWER:
                bResult = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackForwardChance() > 0;
                break;
            case ANIM_GROUP_ATTACK_BACK_POWER:
                bResult = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackBackwardChance() > 0;
                break;
            case ANIM_GROUP_ATTACK_LEFT_POWER:
                bResult = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackLeftChance() > 0;
                break;
            case ANIM_GROUP_ATTACK_RIGHT_POWER:
                bResult = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackRightChance() > 0;
                break;
            }
        }
    }
    return bResult;
}

// Recomputes the five power attack weights.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float CombatController::GetPowerAttackForwardDistance(ANIM_GROUP_ENUM aePowerAttack)
{
    float fValue = 0.0f;
    NiPoint3 kOut = NiPoint3::ZERO;
    if (CombatController::GetPowerAttackDelta(GetAttacker(), aePowerAttack, kOut))
        fValue = kOut.y;
    return fValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061E5A0 XB1.2.1 0x823B4CC0 PC1.2 0x0061E320 PC1.1 0x0060ADC0 PC1.0 0x0060AF50 XB1.0 ?.
#ifdef VIBLIVION
// Decisions made by dice, each at most 30 times a second (see DecisionDue).
enum
{
    DECIDE_MELEE,
    DECIDE_LEAP,
    DECIDE_RANGED,
    DECIDE_SHOOT,
    DECIDE_MANEUVER,
    DECIDE_ADVANCE_ATTACK,
    DECIDE_STOP_BLOCK
};
static bool DecisionDue(const void* apController, int aiKind, float afNow);
#endif

void CombatController::CheckForwardPowerAttack(float afDistance, float afReach)
{
    if (eCombatState != CombatController::DONE || !GetTarget() || !bHasForwardAttacks || IsRangeStrategy(GetStrategy()))
        return;
#ifdef VIBLIVION
    if (!DecisionDue(this, DECIDE_LEAP, fTimer))
        return;
#endif
    if (pAttacker->IsOverEncumbered() || !pAttacker->GetCurrentAIProcess()->CanAttack())
        return;
    bool bmidAttack = pAttacker->GetAnimation() && TESAnimGroup::IsPowerAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    if (bmidAttack)
        return;
    if (pAttacker->IsNPC() && pAttacker->IsSwimming())
        return;
    if (!bTargetLineOfSight)
        return;
    Actor* pActor = pAttacker;
    if (!CombatController::IsTargetWithinStrikeAngle(pActor, GetTarget(), 0))
        return;
    bool btargetAttacking = GetTarget()->IsAttacking();
    bool btargetPostAttack = GetTarget()->GetAnimAction() == ANIM_ACTION_ATTACK_FOLLOW_THROUGH;
    bool btargetRecoiling = GetTarget()->GetAnimAction() == ANIM_ACTION_RECOIL || GetTarget()->GetAnimAction() == ANIM_ACTION_STAGGER;
    bool btargetBlocking = GetTarget()->GetBlocked();
    ANIM_GROUP_ENUM eattack = SelectPowerAttack(afDistance, afReach, btargetAttacking, btargetPostAttack, 1);
    if (eattack == ANIM_GROUP_NONE || !CanDoPowerAttack(eattack))
        return;
    SInt32 idieRoll = Random() % 100;
    if (idieRoll >= (SInt8)pAttacker->GetCombatStyle()->GetRushingAttackPercentChance())
        return;
    Actor* pTarget = GetTarget();
    pActor = pAttacker;
    UInt32 uiState = eCurrentStrategy;
    float fattackScore = CombatFormulas::ChooseAttack(pActor->GetCombatStyle(), CombatController::GetAttackSkill(), pActor->GetActorValue(ActorValue::LUCK), btargetAttacking, uiState == 0, btargetRecoiling,
                                 pTarget->IsKnockedOut(), btargetBlocking);
    pActor = pAttacker;
    float fblockScore = CombatFormulas::ChooseBlock(pActor->GetCombatStyle(), pActor->GetActorValue((ActorValue::Index)ActorValue::BLOCK), pActor->GetActorValue(ActorValue::LUCK),
                                               pActor->GetCurrentAIProcess()->GetCurrentShield(1) != 0, btargetAttacking);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float fScore = 100.0f - (fblockScore + fattackScore);
    if (!(fScore > *fCombatMaxHoldScore.GetFloatPtr()))
        fScore = *fCombatMaxHoldScore.GetFloatPtr();
#else
    double dScore = 100.0 - (fblockScore + fattackScore);
    if (!(dScore > *fCombatMaxHoldScore.GetFloatPtr()))
        dScore = *fCombatMaxHoldScore.GetFloatPtr();
    float fScore = dScore;
#endif
    if (fattackScore > fblockScore && fattackScore > fScore)
    {
        StartAttack(eattack, 0);
        SetManeuverState(ENGAGE);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061EAE0 XB1.2.1 ? PC1.2 0x0061E860 PC1.1 0x0060EDB0 PC1.0 0x0060EF40 XB1.0 ?.
void CombatController::RecalculateTargetPriority(Actor* apActor)
{
    RecalculateTargetPriority(apActor, apActor == GetTarget() ? !CanReachTarget() : true, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061E8A0 XB1.2.1 0x823B5370 PC1.2 0x0061E620 PC1.1 0x0060B090 PC1.0 0x0060B220 XB1.0 ?.
void CombatController::DeterminePowerAttackDeltas()
{
    SInt32 iChance = (SInt8)GetAttacker()->GetCombatStyle()->GetPowerAttackChance();
    bool bcanDoPowerAttacks = 0.0f < (float)iChance;
    bHasForwardAttacks = 0;
    for (SInt32 i = 0; i < 5; i++)
    {
        float fValue = GetPowerAttackForwardDistance((ANIM_GROUP_ENUM)(i + 0x16));
        if (bcanDoPowerAttacks && fValue > 0.0f)
        {
            fPowerAttackRanges[i] = GetAttacker()->GetScale() * fValue;
            bHasForwardAttacks = 1;
        }
        else
            fPowerAttackRanges[i] = 0.0f;
    }
}

// Draws the combat debug page of a reference: the combat counts and magic tracking value, then for the player its
// bow timers, speeds, selected spell and the actors of each process level targeting it, and for another actor
// its combat state, targets, allies and bounds. The two columns' next lines are returned.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061EB80 XB1.2.1 ? PC1.2 0x0061E900 PC1.1 0x0060B830 PC1.0 0x0060B9C0 XB1.0 ?.
void CombatController::DisplayDebugText(TESObjectREFR* apRef, SInt32 aiLineHeight, SInt32* apYLeft, SInt32* apYRight)
{
    SInt32 iY = *apYLeft;
    SInt32 iYRight = *apYRight;
    char acText[200];
    Actor* pActor = dynamic_cast<Actor*>(apRef);
    sprintf(acText, "COMBAT INFO: %d actors in combat with PC, %d in combat total", CombatController::GetPCTargetCount(), CombatController::GetCombatantCount());
    Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiLineHeight;
    SInt32 iYAllies = iY;
    float fTracking = MagicProjectile::fProjectileTracker;
    if (fTracking > 0.0f)
    {
        float fLimit = Main::GetSceneIsComplex() ? fMagicTrackingLimitComplex.uValue.f : fMagicTrackingLimit.uValue.f;
        sprintf(acText, "Magic Projectile tracking value: %.2f/%.2f", fTracking, fLimit);
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    Interface::Print(apRef->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiLineHeight;
    if (!pActor)
    {
        Interface::Print("Current ref is not an actor.", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    else if (pActor == pPlayer)
    {
        Interface::Print("Current ref is the player -- no combat info to display.",
            (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
        sprintf(acText, "Bow Timer: %.2f zoom timer: %.2f", pPlayer->GetBowTimer(), fBowZoomTimer);
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
        sprintf(acText, "SPEEDS: Walk: %.2f Run: %.2f Swim: %.2f SwimFast: %.2f Fly: %.2f", pActor->GetWalkSpeed(),
            pActor->GetRunSpeed(), pActor->GetSwimWalkSpeed(), pActor->GetSwimRunSpeed(), pActor->GetFlySpeed());
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
        MagicItem::CannotCastReason uiReason = MagicItem::NOCAST_OK;
        if (pPlayer->GetSelectedSpell())
        {
            if (pPlayer->CheckCast((MagicItem*)pPlayer->GetSelectedSpell(), 0, &uiReason, false))
            {
                const char* pName = pPlayer->GetSelectedSpell()->GetFullName();
                sprintf(acText, "Selected Spell: %s (can cast)", pName);
            }
            else
            {
                sprintf(acText, "Selected Spell: %s Cannot Cast: %s", pPlayer->GetSelectedSpell()->GetFullName(),
                    pPlayer->GetSelectedSpell()->GetCannotCastString((MagicItem::CannotCastReason)uiReason));
            }
            Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiLineHeight;
        }
        {
            BSSimpleList<MobileObject*>* pNode = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead();
            if (pNode)
            {
                if (!pNode->IsEmpty())
                {
                    Interface::Print("High Process Actors targeting the Player", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                    iY += aiLineHeight;
                }
                do
                {
                    if (pNode->IsEmpty())
                        break;
                    Actor* pActor = dynamic_cast<Actor*>((MobileObject*)pNode->m_item);
                    pNode = pNode->m_pkNext;
                    if (!pActor)
                        continue;
                    CombatController* pController = pActor->GetCombatController();
                    if (pController && pController->IsActoraCombatTarget(pPlayer))
                    {
                        Interface::Print(pActor->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                        iY += aiLineHeight;
                    }
                    ExtraFollower* pFollowers = pActor->GetExtra()->GetFollowerExtra();
                    if (!pFollowers)
                        continue;
                    for (BSSimpleList<Actor*>* pFollower = pFollowers->pActorlist; pFollower; pFollower = pFollower->m_pkNext)
                    {
                        Actor* pMember = pFollower->m_item;
                        if (!pMember)
                            break;
                        CombatController* pMemberController;
                        if (pMember->GetCurrentAIProcess() && (pMemberController = pMember->GetCombatController()) != 0
                            && pMemberController->IsActoraCombatTarget(pPlayer))
                        {
                            Interface::Print(pMember->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                            iY += aiLineHeight;
                        }
                    }
                } while (pNode);
            }
        }
        {
            BSSimpleList<MobileObject*>* pNode = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead();
            if (pNode)
            {
                if (!pNode->IsEmpty())
                {
                    Interface::Print("Middle High Process Actors targeting the Player", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                    iY += aiLineHeight;
                }
                do
                {
                    if (pNode->IsEmpty())
                        break;
                    Actor* pActor = dynamic_cast<Actor*>((MobileObject*)pNode->m_item);
                    pNode = pNode->m_pkNext;
                    if (!pActor)
                        continue;
                    CombatController* pController = pActor->GetCombatController();
                    if (pController && pController->IsActoraCombatTarget(pPlayer))
                    {
                        Interface::Print(pActor->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                        iY += aiLineHeight;
                    }
                    ExtraFollower* pFollowers = pActor->GetExtra()->GetFollowerExtra();
                    if (!pFollowers)
                        continue;
                    for (BSSimpleList<Actor*>* pFollower = pFollowers->pActorlist; pFollower; pFollower = pFollower->m_pkNext)
                    {
                        Actor* pMember = pFollower->m_item;
                        if (!pMember)
                            break;
                        CombatController* pMemberController;
                        if (pMember->GetCurrentAIProcess() && (pMemberController = pMember->GetCombatController()) != 0
                            && pMemberController->IsActoraCombatTarget(pPlayer))
                        {
                            Interface::Print(pMember->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                            iY += aiLineHeight;
                        }
                    }
                } while (pNode);
            }
        }
        {
            BSSimpleList<MobileObject*>* pNode = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_LOW)->GetHead();
            if (pNode)
            {
                if (!pNode->IsEmpty())
                {
                    Interface::Print("Middle Low Process Actors targeting the Player", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                    iY += aiLineHeight;
                }
                do
                {
                    if (pNode->IsEmpty())
                        break;
                    Actor* pActor = dynamic_cast<Actor*>((MobileObject*)pNode->m_item);
                    pNode = pNode->m_pkNext;
                    if (!pActor)
                        continue;
                    CombatController* pController = pActor->GetCombatController();
                    if (pController && pController->IsActoraCombatTarget(pPlayer))
                    {
                        Interface::Print(pActor->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                        iY += aiLineHeight;
                    }
                    ExtraFollower* pFollowers = pActor->GetExtra()->GetFollowerExtra();
                    if (!pFollowers)
                        continue;
                    for (BSSimpleList<Actor*>* pFollower = pFollowers->pActorlist; pFollower; pFollower = pFollower->m_pkNext)
                    {
                        Actor* pMember = pFollower->m_item;
                        if (!pMember)
                            break;
                        CombatController* pMemberController;
                        if (pMember->GetCurrentAIProcess() && (pMemberController = pMember->GetCombatController()) != 0
                            && pMemberController->IsActoraCombatTarget(pPlayer))
                        {
                            Interface::Print(pMember->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                            iY += aiLineHeight;
                        }
                    }
                } while (pNode);
            }
        }
        {
            BSSimpleList<MobileObject*>* pNode = g_processManager.GetReferenceProcessList(PROCESS_TYPE_LOW)->GetHead();
            if (pNode)
            {
                if (!pNode->IsEmpty())
                {
                    Interface::Print("Low Process Actors targeting the Player", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                    iY += aiLineHeight;
                }
                do
                {
                    if (pNode->IsEmpty())
                        break;
                    Actor* pActor = dynamic_cast<Actor*>((MobileObject*)pNode->m_item);
                    pNode = pNode->m_pkNext;
                    if (!pActor)
                        continue;
                    CombatController* pController = pActor->GetCombatController();
                    if (pController && pController->IsActoraCombatTarget(pPlayer))
                    {
                        Interface::Print(pActor->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                        iY += aiLineHeight;
                    }
                    ExtraFollower* pFollowers = pActor->GetExtra()->GetFollowerExtra();
                    if (!pFollowers)
                        continue;
                    for (BSSimpleList<Actor*>* pFollower = pFollowers->pActorlist; pFollower; pFollower = pFollower->m_pkNext)
                    {
                        Actor* pMember = pFollower->m_item;
                        if (!pMember)
                            break;
                        CombatController* pMemberController;
                        if (pMember->GetCurrentAIProcess() && (pMemberController = pMember->GetCombatController()) != 0
                            && pMemberController->IsActoraCombatTarget(pPlayer))
                        {
                            Interface::Print(pMember->GetFullName(), (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                            iY += aiLineHeight;
                        }
                    }
                } while (pNode);
            }
        }
    }
    else if (!pActor->IsInCombat(true))
    {
        Interface::Print("Current ref is not in combat.", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    else if (!pActor->GetCombatController())
    {
        Interface::Print("Current ref is in combat but has no controller (COMBAT LOW).",
            (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    else
    {
        CombatController* pController = pActor->GetCombatController();
        CombatController::DisplayAttackerDebugText(pActor, pController->GetTarget(), true, aiLineHeight, &iY, &iYRight);
        if (!pController->GetTarget())
        {
            Interface::Print("Current ref has no targets.", (float)(0x500 - iDebugTextLeftRightOffset.uValue.i),
                (float)iYRight, 3, -1);
            iY += aiLineHeight;
        }
        else
        {
            Interface::Print(pController->GetTarget()->GetFullName(),
                (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iYRight, 3, -1);
            iYRight += aiLineHeight;
            CombatController::DisplayAttackerDebugText(pController->GetTarget(), pActor, false, aiLineHeight, &iY, &iYRight);
        }
        if (pController->pTargetList->CountItems() >= 1)
        {
            Interface::Print("Current Targets", (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiLineHeight;
            for (BSSimpleList<CombatTarget*>* pTarget = pController->pTargetList; pTarget; pTarget = pTarget->m_pkNext)
            {
                if (pTarget->IsEmpty())
                    break;
                if (pTarget->m_item && pTarget->m_item->pTargetActor)
                {
                    sprintf(acText, "%s: %d", pTarget->m_item->pTargetActor->GetFullName(), pTarget->m_item->GetPriority());
                    Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
                    iY += aiLineHeight;
                }
            }
        }
        BSSimpleList<Actor*>* pAlly = pController->GetCurrentAllies();
        if (pAlly)
        {
            float fLeft = (float)iDebugTextLeftRightOffset.uValue.i;
            float fRight = (float)(0x500 - iDebugTextLeftRightOffset.uValue.i);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fMiddle = (fRight - fLeft) * 0.5f + fLeft;
#else
            float fMiddle = (fRight - fLeft) * 0.5 + fLeft;
#endif
            Interface::Print("ALLIES", fMiddle, (float)iYAllies, 2, -1);
            iYAllies += aiLineHeight;
            do
            {
                Actor* pAllyActor = (Actor*)pAlly->m_item;
                pAlly = pAlly->m_pkNext;
                if (!pAllyActor || pAllyActor == pActor)
                    continue;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float fPos = pAllyActor->GetCombatController() ? pAllyActor->GetCombatController()->GetCombatPosition() * 57.2957763671875f
#else
                float fPos = pAllyActor->GetCombatController() ? pAllyActor->GetCombatController()->GetCombatPosition() * 57.2957763671875
#endif
                    : 0.0;
                sprintf(acText, "%.20s: (%08X) pos %.2f", pAllyActor->GetFullName(), pAllyActor->GetObjectReference()->GetFormID(),
                    fPos);
                Interface::Print(acText, fMiddle, (float)iYAllies, 2, -1);
                iYAllies += aiLineHeight;
            } while (pAlly);
        }
        NiPoint3 kMax = pActor->GetBoundMax();
        NiPoint3 kMin = pActor->GetBoundMin();
        sprintf(acText, "BOUNDS: (%.2f, %.2f, %.2f)-(%.2f, %.2f, %.2f)", kMin.x, kMin.y, kMin.z, kMax.x, kMax.y,
            kMax.z);
        Interface::Print(acText, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
        iY += aiLineHeight;
    }
    *apYLeft = iY;
    *apYRight = iYRight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612A10 XB1.2.1 ? PC1.2 0x006126D0 PC1.1 0x00601DE0 PC1.0 0x00601E80 XB1.0 ?.
bool CombatController::IsTargetUndetectable()
{
    return iLastDetectionLevel < iAICombatMinDetection.uValue.i;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006150C0 XB1.2.1 ? PC1.2 0x00614E40 PC1.1 0x00603660 PC1.0 0x00603730 XB1.0 ?.
void CombatController::StopCalmed()
{
    if (eCurrentStrategy == CombatController::CALMED)
    {
        fCurrentAttackReach = -1.0f;
        this->eCurrentStrategy = CombatController::NONE;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612C60 XB1.2.1 ? PC1.2 0x00612920 PC1.1 0x00601EE0 PC1.0 0x00601F80 XB1.0 ?.
bool CombatController::IsCalmed()
{
    return eCurrentStrategy == CombatController::CALMED;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061C680 XB1.2.1 0x823ACE48 PC1.2 0x0061C400 PC1.1 0x0060A430 PC1.0 0x0060A5C0 XB1.0 ?.
void CombatController::StartSwitch(TESObjectWEAP* apSwitchWeapon)
{
    pSwitchWeapon = apSwitchWeapon;
    SetStrategy(CombatController::SWITCH);
    HandleSwitch();
    bHasSwitched = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00619420 XB1.2.1 0x823ACEE8 PC1.2 0x006191A0 PC1.1 0x006056A0 PC1.0 0x00605830 XB1.0 ?.
void CombatController::HandleSwitch()
{
    ANIMATION_ACTION eaction;
    if (eCurrentStrategy != CombatController::SWITCH || (eaction = pAttacker->GetAnimAction()) == ANIM_ACTION_UNEQUIP_WEAPON)
        return;
    if (!pAttacker->IsWeaponDrawn())
    {
        if (pSwitchWeapon)
        {
            pAttacker->EquipObject(pSwitchWeapon, 1, 0, 0, 0);
            SInt8 ucType = (SInt8)pSwitchWeapon->GetWeaponType();
            if (ucType == 5 || ucType == 4)
            {
                SetStrategy(CombatController::RANGED_WEAPON);
            }
            else
            {
                SetStrategy(CombatController::MELEE_WEAPON);
            }
            SetEngageDistance(GetCurrentAttackReach());
            pSwitchWeapon = 0;
        }
        else
        {
            if (GetCurrentWeapon())
            {
                Actor* pActor = pAttacker;
                pActor->UnEquipObject((TESBoundObject*)GetCurrentWeapon(), 1, 0, 0, 1, 0);
            }
            SetStrategy(CombatController::HANDTOHAND);
            SetEngageDistance(GetCurrentAttackReach());
        }
    }
    else
        pAttacker->SetWantWeaponDrawn(0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00622BD0 XB1.2.1 0x823AD380 PC1.2 0x00622950 PC1.1 0x00611840 PC1.0 0x006119D0 XB1.0 ?.
void CombatController::HandleRangedAlert()
{
    if (eManeuverState != CombatController::RANGED_ALERT)
        return;
    float fdistance = GetFacingTargetDistance();
    float foptimal = 0.0f;
    float fmax = 0.0f;
    CombatController::GetRangedDistances(foptimal, fmax);
    if (!bBlocking && eCombatState != CombatController::BLOCK)
    {
        if (fdistance > foptimal && fdistance <= fmax)
            AttackDecision();
        else if (fdistance <= foptimal)
        {
            CheckSwimming();
            if (this->eManeuverState != CombatController::RANGED_ALERT && this->eManeuverState != CombatController::ON_STATION)
                SetManeuverState(ENGAGE);
        }
        if (CombatController::CheckTargetDistance())
            return;
        if (ManeuverTimer.Check(fTimer, 0))
        {
            if (CheckSwitchRangeMelee())
                return;
            if (CanReachTarget() || CheckSwitchTarget(0))
                StartAdvance();
            else
            {
                ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
            }
            if (!pRangedMagic)
            {
                float fscore;
                pRangedMagic = ChooseOffensiveSpell(fscore, CombatController::RANGED_MAGIC, bUseNoAreaSpells);
            }
        }
    }
    else
        CheckStopBlocking();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00620E50 XB1.2.1 0x823AD538 PC1.2 0x00620BD0 PC1.1 0x0060FDC0 PC1.0 0x0060FF50 XB1.0 ?.
void CombatController::StartAlert()
{
    StopMoving();
    if (IsRangeStrategy(GetStrategy()))
        StartRangedAlert();
    else
        StartMeleeAlert();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612D30 XB1.2.1 ? PC1.2 0x006129F0 PC1.1 0x00603720 PC1.0 0x006037F0 XB1.0 ?.
void CombatController::UpdateInTheWay()
{
    if (bRangedAllyWantsToShoot && InTheWayTimer.Check(fTimer, 0))
        bRangedAllyWantsToShoot = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00622D40 XB1.2.1 0x823AD638 PC1.2 0x00622AC0 PC1.1 0x006119C0 PC1.0 0x00611B50 XB1.0 ?.
void CombatController::HandleMeleeAlert()
{
    if (eManeuverState != CombatController::MELEE_ALERT)
        return;
    if (!GetTarget() || !GetTarget()->IsSwimming() || pAttacker->IsSwimming() || pAttacker->FightsInWater())
    {
        if (bCanReachTarget)
        {
            StartAdvance();
            return;
        }
    }
    if (CombatController::CheckTargetDistance())
        return;
    if (ManeuverTimer.Check(fTimer, 0))
    {
        if (CheckSwitchRangeMelee())
            return;
        if (CanReachTarget() || CheckSwitchTarget(0))
        {
            StartAdvance();
            return;
        }
        if (!pRangedMagic)
        {
            float fscore;
            pRangedMagic = ChooseOffensiveSpell(fscore, CombatController::RANGED_MAGIC, bUseNoAreaSpells);
        }
        ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0061D410 XB1.2.1 0x823B0568 PC1.2 0x0061D190 PC1.1 0x0060E160 PC1.0 0x0060E2F0 XB1.0 ?.
void CombatController::HandleTakeCover()
{
    if (eManeuverState != CombatController::TAKE_COVER)
        return;
    BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
    if (ManeuverTimer.Check(fTimer, 0))
    {
        SetManeuverState(ENGAGE);
        pTakeCoverTarget = 0;
        if (pprocess->GetRunOncePackage() && ((TESPackage*)pprocess->GetRunOncePackage())->GetPackType() != 0xC)
            pprocess->SetRunOncePackage(0);
    }
    else if (pprocess->GetPackageThatIsRunning() == this)
    {
        SetManeuverState(ENGAGE);
        pTakeCoverTarget = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00615480 XB1.2.1 0x823B1320 PC1.2 0x00615200 PC1.1 0x00605D40 PC1.0 0x00605ED0 XB1.0 ?.
void CombatController::NotifyAlliesOfAcceptedYield(Actor* apYieldingActor)
{
    if ((SInt32)iCurrentAllyCount <= 0)
        return;
    BSSimpleList<Actor*>* plist = &CurrentAllies;
    while (plist)
    {
        Actor* pally = (Actor*)plist->m_item;
        plist = plist->m_pkNext;
        if (pally && pally->GetCombatController() && pally->GetCombatController()->IsActoraCombatTarget(apYieldingActor)
            && pally->WouldAcceptYield(apYieldingActor))
        {
            pally->StopCombat(apYieldingActor);
            plist = &CurrentAllies;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612D60 XB1.2.1 0x823B1DC8 PC1.2 0x00612A20 PC1.1 0x00601F10 PC1.0 0x00601FB0 XB1.0 ?.
TESObjectWEAP* CombatController::GetCurrentWeapon()
{
    if (GetAttacker())
    {
        if (pAttacker->GetCurrentAIProcess() && pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1))
            return (TESObjectWEAP*)pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1)->GetContainerObject();
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614BB0 XB1.2.1 ? PC1.2 0x00614870 PC1.1 0x00603240 PC1.0 0x006032E0 XB1.0 ?.
void CombatController::CheckResetMovementRestrictions()
{
    Maneuver eState = GetManeuverState();
    if (eState != ADVANCE && eState != ACQUIRE && eState != DISMOUNT && eState != RUN_AWAY && eState != REPOSITION)
        MovementRestrictions.bReset = true;
}

// Starts the half-second wait maneuver (state 0xD).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061DD10 XB1.2.1 ? PC1.2 0x0061DA90 PC1.1 0x0060E9D0 PC1.0 0x0060EB60 XB1.0 ?.
void CombatController::Disarmed(Actor* apOpponent)
{
    bHasAcquired = 0;
    CombatTimer* waitTimer = &ManeuverTimer;
    waitTimer->Reset(fTimer, 0.5f, -1.0f);
    SetManeuverState(DISARMED);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061DDC0 XB1.2.1 ? PC1.2 0x0061DB40 PC1.1 0x0060EA70 PC1.0 0x0060EC00 XB1.0 ?.
void CombatController::HandleDisarmed()
{
    if (eManeuverState == CombatController::DISARMED && ManeuverTimer.Check(fTimer, 0))
        SetManeuverState(ENGAGE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612DE0 XB1.2.1 0x823B2680 PC1.2 0x00612AA0 PC1.1 0x00601F80 PC1.0 0x00602020 XB1.0 ?.
void CombatController::SetStrategy(CombatController::Strategy aeStrategy)
{
    if (aeStrategy != eCurrentStrategy)
    {
        if (CombatController::bShowVerboseMessages && aeStrategy != CombatController::NONE)
        {
            const char* str;
            if (aeStrategy == CombatController::HANDTOHAND)
                str = "fight Hand-to-Hand";
            else if (aeStrategy == CombatController::MELEE_WEAPON)
                str = "fight with a Melee Weapon";
            else if (aeStrategy == CombatController::RANGED_WEAPON)
                str = "fight with a Ranged Weapon";
            else if (aeStrategy == CombatController::MELEE_MAGIC)
                str = "cast Touch spells";
            else if (aeStrategy == CombatController::RANGED_MAGIC)
                str = "cast Ranged spells";
            else if (aeStrategy == CombatController::YIELD)
                str = "attempt to Yield";
            else if (aeStrategy == CombatController::SWITCH)
                str = "Switch weapons";
            else if (aeStrategy == CombatController::SWIM_FLEE)
                str = "Get out of the water";
            else
            {
                str = "attempt to Flee";
                if (aeStrategy != CombatController::FLEE)
                    str = "...just kinda stand around";
            }
            Interface::PrintLine("%.20s is going to %s!", pAttacker->GetFullName(), str);
        }
        fCurrentAttackReach = -1.0f;
    }
    this->eCurrentStrategy = aeStrategy;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00619920 XB1.2.1 0x823B27B0 PC1.2 0x006196A0 PC1.1 0x0060A600 PC1.0 0x0060A790 XB1.0 ?.
void CombatController::SetManeuverState(Maneuver aeManeuverState)
{
    if (eManeuverState != aeManeuverState)
    {
        if (aeManeuverState == CombatController::ENGAGE && this->eManeuverState == CombatController::ADVANCE && CombatController::IsTargetMovingAway())
            return;
        if (aeManeuverState == CombatController::ADVANCE)
        {
            fCombatPosition = -1.0f;
            fCombatPosition = CalcCombatPosition();
        }
        else if (this->eManeuverState == CombatController::ADVANCE)
            fCombatPosition = -1.0f;
        if (this->eManeuverState == CombatController::TAKE_COVER)
            pTakeCoverTarget = 0;
        if (this->eManeuverState == CombatController::ADVANCE)
        {
            float timer = fCombatBetweenAdvanceTimer.Float();
            CombatTimer* advanceTimer = &AdvanceTimer;
            advanceTimer->Reset(fTimer, timer, -1.0f);
        }
        if (this->eManeuverState != CombatController::ADVANCE && this->eManeuverState != CombatController::ACQUIRE && this->eManeuverState != CombatController::DISMOUNT && this->eManeuverState != CombatController::RUN_AWAY && this->eManeuverState != CombatController::REPOSITION)
            MovementRestrictions.bReset = true;
    }
    this->eManeuverState = aeManeuverState;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061C9A0 XB1.2.1 0x823AE158 PC1.2 0x0061C720 PC1.1 0x0060D7C0 PC1.0 0x0060D950 XB1.0 ?.
void CombatController::StartReposition(NiPoint3* apCoordinate)
{
    pAttacker->EndMovement();
    SetManeuverState(REPOSITION);
    pAttacker->GetCurrentAIProcess()->SetMoveMode(0x101, 1);
    float duration = pAttacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)ANIM_GROUP_MOVE_FORWARD) > 0.5f ? pAttacker->GetAnimGroupDuration(ANIM_GROUP_MOVE_FORWARD) : 0.5f;
    CombatTimer* timer = &AdvanceTimer;
    timer->Reset(fTimer, duration, -1.0f);
    pRepositionCoordinate = apCoordinate;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612690 XB1.2.1 ? PC1.2 0x00612340 PC1.1 0x00602100 PC1.0 0x006021A0 XB1.0 ?.
bool CombatController::IsRangeStrategy(CombatController::Strategy aeStrategy)
{
    return aeStrategy == CombatController::RANGED_WEAPON || aeStrategy == CombatController::RANGED_MAGIC;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00615980 XB1.2.1 0x823B3150 PC1.2 0x00615700 PC1.1 0x00606060 PC1.0 0x006061F0 XB1.0 ?.
float CombatController::GetFacingTargetDistance()
{
    if (fFacingTargetDistance < 0.0f)
    {
        Actor* self = pAttacker;
        fFacingTargetDistance = GetDistanceBetweenFacingActors(self, GetTarget(), false);
    }
    return fFacingTargetDistance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00613410 XB1.2.1 ? PC1.2 0x006130D0 PC1.1 0x00602500 PC1.0 0x006025A0 XB1.0 ?.
float CombatController::ComputeProjectileTime(float afDeltaXY, float afAngle, float afSpeed)
{
    float cosAngle = cos(afAngle);
    return afDeltaXY / (cosAngle * afSpeed);
}

// Drops stale empty heads until a target is found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006135F0 XB1.2.1 0x823B5808 PC1.2 0x006132B0 PC1.1 0x00604060 PC1.0 0x00604130 XB1.0 ?.
Actor* CombatController::GetTarget()
{
    Actor* result = 0;
    if (pTargetList && !pTargetList->IsEmpty())
    {
        if (pTargetList->GetItem())
            result = pTargetList->GetItem()->pTargetActor;
        else
        {
            pTargetList->RemoveHead();
            result = GetTarget();
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00615420 XB1.2.1 ? PC1.2 0x006151A0 PC1.1 0x00605CF0 PC1.0 0x00605E80 XB1.0 ?.
void CombatController::HandlePostYield()
{
    if (eCurrentStrategy == CombatController::POST_YIELD)
    {
        if (pAttacker->GetBlocked())
            pAttacker->SetBlock(0);
        if (ManeuverTimer.Check(fTimer, 0))
        {
            GetAttacker()->StopCombat(GetTarget());
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612640 XB1.2.1 ? PC1.2 0x006122F0 PC1.1 0x006020B0 PC1.0 0x00602150 XB1.0 ?.
bool CombatController::IsAttackStrategy(CombatController::Strategy arg)
{
    return arg == 0 || arg == 1 || arg == 3 || arg == 2 || arg == 4;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612670 XB1.2.1 ? PC1.2 0x00612320 PC1.1 0x006020E0 PC1.0 0x00602180 XB1.0 ?.
bool CombatController::IsMeleeStrategy(CombatController::Strategy arg)
{
    return arg == 0 || arg == 1 || arg == 3;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x823A5F60 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void CombatController::ClearTargetList()
{
    BSSimpleList<CombatTarget*>* pList = pTargetList;
    if (pList)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        while (pList && pList->m_item)
            RemoveTarget(pList->m_item->pTargetActor);
#else
        while (pList->m_item)
            RemoveTarget(pList->m_item->pTargetActor);
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006162D0 XB1.2.1 0x823B5AE0 PC1.2 0x00616050 PC1.1 0x006040C0 PC1.0 0x00604190 XB1.0 ?.
void CombatController::RemoveTarget(Actor* apActor)
{
    bool bremoved = false;
    BSSimpleList<CombatTarget*>* plist = pTargetList;
    while (plist && (!plist->IsEmpty()))
    {
        CombatTarget* ptarget = plist->m_item;
        if (ptarget->pTargetActor == apActor)
        {
            plist->Remove(ptarget);
            if (apActor == pPlayer)
                RemovePCTarget();
            delete ptarget;
            bremoved = true;
            break;
        }
        plist = plist->m_pkNext;
    }
    if (this->pPackTarg->GetTargReference() == apActor || pPackLoc->GetLocReference() == apActor)
    {
        PackageTarget* packageTarget = this->pPackTarg;
        TESObjectREFR* ref = GetTarget();
        packageTarget->SetTargReference(ref);
        PackageLocation* packageLocation = this->pPackLoc;
        TESObjectREFR* ref2 = GetTarget();
        packageLocation->SetLocReference(ref2);
    }
    if (bremoved && !pDataHandler->GetClearingData() && !bBeingDeleted)
    {
        LineOfSightTimer.Reset(fTimer, 0.1f, -1.0f);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00613640 XB1.2.1 0x823B62B8 PC1.2 0x00613300 PC1.1 0x00604190 PC1.0 0x00604260 XB1.0 ?.
CombatTarget* CombatController::GetCombatTarget(Actor* apActor)
{
    CombatTarget* ptarget = 0;
    for (BSSimpleList<CombatTarget*>* plist = pTargetList; plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        ptarget = plist->m_item;
        if (ptarget->pTargetActor == apActor)
            break;
        ptarget = 0;
    }
    return ptarget;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006163A0 XB1.2.1 0x823B6380 PC1.2 0x00616120 PC1.1 0x006064A0 PC1.0 0x00606630 XB1.0 ?.
bool CombatController::IsTargetMovingAway()
{
    NiPoint3 kVelocity = NiPoint3::ZERO;
    if (!GetTarget() || !GetTarget()->IsMoving())
        return false;
    GetTarget()->GetLinearVelocity(kVelocity);
    kVelocity.z = 0.0f;
    NiPoint3 kPredicted = GetTarget()->GetLocationOnReference() + kVelocity;
    float fRange = GetFacingTargetDistance();
    float fDistance;
    if (!pAttacker->IsMoving())
        fDistance = GetAttacker()->GetDistanceFromPoint(kPredicted);
    else
        fDistance = (GetAttacker()->GetLocationOnReference() - kPredicted).Length();
    return fDistance >= fRange;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006167F0 XB1.2.1 ? PC1.2 0x00616570 PC1.1 0x0060B6F0 PC1.0 0x0060B880 XB1.0 ?.
void CombatController::SpeakToTarget(Actor* apTarget, SInt32 aiDialogueTopic, bool abInterrupt)
{
    TESGameSoundHandle* psound = 0;
    if (pAttacker)
    {
        if (pAttacker->GetCurrentAIProcess())
            psound = pAttacker->GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
    }
    SpeakCombatTopic(&psound, pAttacker, apTarget, aiDialogueTopic, abInterrupt);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00619FA0 XB1.2.1 0x823B68B8 PC1.2 0x00619D20 PC1.1 0x0060B740 PC1.0 0x0060B8D0 XB1.0 ?.
void CombatController::PlayMagicSound(UInt32 aiSoundID, bool abLooping)
{
    if (pMagicSounds)
    {
        TESGameSoundHandle* sound = 0;
        this->pMagicSounds->GetAt(aiSoundID, sound);
        TESGameSoundHandle* soundCopy = sound;
        if (soundCopy)
        {
            TESGameSoundHandle* phandle = soundCopy;
            phandle->Stop();
            phandle->Play(abLooping);
            return;
        }
    }
    TESGameSoundHandle* soundCopy = pAttacker->PlaySoundA(aiSoundID, abLooping, 2, 1);
    if (soundCopy)
    {
        if (!this->pMagicSounds)
            this->pMagicSounds = new CombatSoundMap(0x25);
        this->pMagicSounds->SetAt(aiSoundID, soundCopy);
    }
}

// Applies the next poison of the list to the current weapon.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00616CA0 XB1.2.1 0x823B7668 PC1.2 0x00616A20 PC1.1 0x006046E0 PC1.0 0x006047B0 XB1.0 ?.
void CombatController::CheckPoisonWeapon()
{
    if (!pPoisons || !pPoisons->GetItem())
        return;
    ItemChange* pweaponItem = pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1);
    TESForm* pweapon = pweaponItem ? pweaponItem->GetContainerObject() : 0;
    if (!pweapon)
        return;
    if (!pweaponItem->GetPoison() && !((TESObjectWEAP*)pweapon)->GetFormEnchanting())
    {
        MagicItem* item = pPoisons->m_item;
        AlchemyItem* poison = static_cast<AlchemyItem*>(item);
        if (CombatController::bShowVerboseMessages)
            Interface::PrintLine("%.20s poisons current weapon with %s!", pAttacker->GetFullName(), poison->GetFullName());
        item = pPoisons->m_item;
        pweaponItem->SetPoison(static_cast<AlchemyItem*>(item));
        pPoisons->RemoveHead();
        pAttacker->RemoveItem(poison, 0, 1, 0, 0, 0, 0, 0, 1, 0);
        if (!pPoisons->GetItem())
        {
            delete pPoisons;
            pPoisons = 0;
        }
    }
}

// GLOBAL PC1.2.1 0x00B36D70 XB1.2.1 ? PC1.2 0x00B36D70 PC1.1 0x00AF63A8 PC1.0 0x00ADD530 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIYieldDurationMult;
// GLOBAL PC1.2.1 0x00B36D68 XB1.2.1 ? PC1.2 0x00B36D68 PC1.1 0x00AF668C PC1.0 0x00ADD814 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIYieldDurationBase;

// Stops the movement override and drops the target when it is no longer detected.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00615050 XB1.2.1 0x823ABD10 PC1.2 0x00614DD0 PC1.1 0x00605630 PC1.0 0x006057C0 XB1.0 ?.
void CombatController::StopFaceTarget()
{
    if (bTurning)
    {
        pAttacker->GetCurrentAIProcess()->SetCurrentMovementComplete(1);
        pAttacker->ClearMoveMode(0x30);
        bTurning = 0;
    }
    if (IsTargetUndetectable())
    {
        if (pAttacker->GetCurrentAIProcess()->GetCurrentHeadTrackTarget() == GetTarget())
            pAttacker->GetCurrentAIProcess()->ClearCombatHeadTrackTarget();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006193D0 XB1.2.1 ? PC1.2 0x00619150 PC1.1 0x0060A3E0 PC1.0 0x0060A570 XB1.0 ?.
void CombatController::StartCalmed()
{
    SetStrategy(CombatController::CALMED);
    StopMoving();
    CheckStopBlocking();
}

// Stops combat when the target is beyond the allowed range.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006195B0 XB1.2.1 0x823AD768 PC1.2 0x00619330 PC1.1 0x0060A490 PC1.0 0x0060A620 XB1.0 ?.
bool CombatController::CheckTargetDistance()
{
    float foptimalDistance = 0.0f;
    float fmaximumDistance = 0.0f;
    CombatController::GetRangedDistances(foptimalDistance, fmaximumDistance);
    if (GetFacingTargetDistance() > fmaximumDistance)
    {
        GetAttacker()->StopCombat(GetTarget());
        return true;
    }
    return false;
}

// Starts the in-the-way timer once.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612CF0 XB1.2.1 ? PC1.2 0x006129B0 PC1.1 0x006036E0 PC1.0 0x006037B0 XB1.0 ?.
void CombatController::PleaseMove()
{
    if (!bRangedAllyWantsToShoot)
    {
        float fDuration = fCombatInTheWayTimer.uValue.f;
        InTheWayTimer.Reset(fTimer, fDuration, -1.0f);
        bRangedAllyWantsToShoot = 1;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612CD0 XB1.2.1 ? PC1.2 0x00612990 PC1.1 0x00601EF0 PC1.0 0x00601F90 XB1.0 ?.
bool CombatController::IsStandingOff()
{
    return eManeuverState == CombatController::STANDOFF || eManeuverState == CombatController::STANDOFF_BACKUP;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612930 XB1.2.1 ? PC1.2 0x006125F0 PC1.1 0x00601CF0 PC1.0 0x00601D90 XB1.0 ?.
float MagicProjectile::GetProjectileTrackingLimit()
{
    float limit;
    if (Main::GetSceneIsComplex())
        limit = fMagicTrackingLimitComplex.uValue.f;
    else
        limit = fMagicTrackingLimit.uValue.f;
    return limit;
}

// Runs the yield state: starts the yield idle and tells the target, then once the idle is done goes back
// to standing around for a random time.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00619640 XB1.2.1 0x823B1088 PC1.2 0x006193C0 PC1.1 0x00605B30 PC1.0 0x00605CC0 XB1.0 ?.
void CombatController::HandleYield()
{
    if (eCurrentStrategy != CombatController::YIELD)
        return;
    if (!bYielding)
    {
        if (pAttacker->GetBlocked())
            pAttacker->SetBlock(0);
        bYielding = 1;
        cYieldHitCount = 0;
        if (pYieldIdle)
        {
            Actor* pActor = pAttacker;
            pActor->GetAnimation()->SpecialIdleAuto(pYieldIdle, pActor, pYieldIdle->GetIdleAnimGroupSection(), AnimIdle::PLAY_TYPE_AUTO);
        }
        {
            GetAttacker()->CombatVocalization(GetTarget(), 5, 1);
        }
        if (CombatController::bShowVerboseMessages && GetTarget())
        {
            Actor* pActor = pAttacker;
            Interface::PrintLine("%.20s wants to yield to %.20s!", pActor->GetFullName(), GetTarget()->GetFullName());
        }
        return;
    }
    if (pYieldIdle && !pAttacker->GetAnimation()->SpecialIdleDonePlaying())
        return;
    bYielding = 0;
    if (GetTarget())
        GetTarget()->OpponentYields(pAttacker);
    if (pAttacker->GetBlocked())
        pAttacker->SetBlock(0);
    StopMoving();
    float fmaneuverTargetTime = (Random() % 10) / 10.0f * fAIYieldDurationMult.uValue.f + fAIYieldDurationBase.uValue.f;
    CombatTimer* timer = &ManeuverTimer;
    timer->Reset(fTimer, fmaneuverTargetTime, -1.0f);
    SetStrategy(CombatController::POST_YIELD);
    bTurning = 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006127E0 XB1.2.1 ? PC1.2 0x00612490 PC1.1 0x00602C00 PC1.0 0x00602CA0 XB1.0 ?.
void CombatController::SetMoveAwayPosition(NiPoint3 apoint)
{
    MoveAwayPostion.x = apoint.x;
    MoveAwayPostion.y = apoint.y;
    MoveAwayPostion.z = apoint.z;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612550 XB1.2.1 ? PC1.2 0x00612200 PC1.1 0x00601E00 PC1.0 0x00601EA0 XB1.0 ?.
bool CombatController::HasLineOfSight()
{
    return bTargetLineOfSight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612C30 XB1.2.1 ? PC1.2 0x006128F0 PC1.1 0x00603630 PC1.0 0x00603700 XB1.0 ?.
void CombatController::HandleHold()
{
    if (GetCombatState() == HOLD && MeleeTimer.Check(fTimer, 0))
        SetCombatState(DONE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612810 XB1.2.1 ? PC1.2 0x006124C0 PC1.1 0x00603270 PC1.0 0x00603310 XB1.0 ?.
void CombatController::SetTargetSegmentInView(ACTOR_SEGMENT_INVIEW aeInView)
{
    eTargetSegmentInView = (ACTOR_SEGMENT_INVIEW)aeInView;
}

// Type location src: inferred.
class CombatActionActor : public Actor
{
public:
};

// Starts a combat action on the actor and moves the pending state at +0x74 to +0x78.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612BD0 XB1.2.1 0x823AB3C8 PC1.2 0x00612890 PC1.1 0x006035D0 PC1.0 0x006036A0 XB1.0 ?.
void CombatController::StartAttack(ANIM_GROUP_ENUM aeAttack, bool abSwitchAttack)
{
    if (aeAttack == ANIM_GROUP_NONE || !eCombatState)
        return;
    if (!abSwitchAttack)
        pAttacker->GetAnimation()->ClearGroup(AGS_RIGHT_ARM, 0.0f);
    bool bstarted = static_cast<CombatActionActor*>(pAttacker)->StartAttack(aeAttack);
    if (bstarted)
    {
        SetCombatState(ATTACK);
        eCurrentAttack = aeAttack;
    }
}

// Frees the owned item list at +0x118 (items, nodes, then the list itself).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612C70 XB1.2.1 0x823AE5C0 PC1.2 0x00612930 PC1.1 0x00603680 PC1.0 0x00603750 XB1.0 ?.
void CombatController::ClearOnStationCoordinateList()
{
    if (pOnStationCoordinates)
    {
        BSSimpleList<NiPoint3*>* node = pOnStationCoordinates;
        while (node && !(node->IsEmpty()))
        {
            if (node->m_item)
                delete node->m_item;
            node = node->m_pkNext;
        }
        pOnStationCoordinates->RemoveAll();
        delete pOnStationCoordinates;
        pOnStationCoordinates = 0;
    }
}

// Live combat controllers.

// FUNCTION PC1.2.1 0x0061C130 XB1.2.1 0x823A59A0 PC1.2 0x0061BEB0 PC1.1 0x00609100 PC1.0 0x00609290 XB1.0 ?.
CombatController::~CombatController()
{
    --iCombatantCount;
    if (!pSaveLoadGame->GetLoading() && pAttacker && pAttacker->GetBlocked())
        pAttacker->SetBlock(0);
    if (IsActoraCombatTarget(pPlayer))
        pPlayer->ModNumberActorsInCombat(-1);
    if (--CombatController::iStaggerPeriodicUpdateCounter < 0)
        CombatController::iStaggerPeriodicUpdateCounter = 0;
    bBeingDeleted = true;
    if (pMagicSounds)
    {
        void* iter = this->pMagicSounds->GetFirstPos();
        while (iter)
        {
            UInt32 uiKey;
            TESGameSoundHandle* psound = 0;
            this->pMagicSounds->GetNext(iter, uiKey, psound);
            if (psound)
            {
                psound->Stop();
                delete psound;
            }
        }
        this->pMagicSounds->RemoveAll();
        delete this->pMagicSounds;
    }
    ClearTargetList();
    if (pTargetList)
        delete pTargetList;
    if (pOnStationCoordinates)
        ClearOnStationCoordinateList();
    BSSimpleList<CombatMagicItem*>* plist = pMeleeMagicItems;
    while (plist)
    {
        BSSimpleList<CombatMagicItem*>* pnext = plist->m_pkNext;
        if (plist->IsEmpty())
            break;
        if (plist->GetItem())
        {
            if (plist->GetItem()->pEnchantedItem)
                delete plist->GetItem()->pEnchantedItem;
            if (plist->GetItem()->pMagicItem)
                plist->GetItem()->pMagicItem->Unload(1);
            delete plist->GetItem();
        }
        plist = pnext;
    }
    if (this->pMeleeMagicItems)
    {
        ((BSSimpleList<CombatMagicItem*>*)this->pMeleeMagicItems)->RemoveAll();
        delete this->pMeleeMagicItems;
    }
    if (pBackupBuffItems)
    {
        ((BSSimpleList<CombatMagicItem*>*)this->pBackupBuffItems)->RemoveAll();
        delete this->pBackupBuffItems;
    }
    plist = pRestoreMagicItems;
    while (plist)
    {
        BSSimpleList<CombatMagicItem*>* pnext = plist->m_pkNext;
        if (plist->IsEmpty())
            break;
        if (plist->GetItem())
        {
            if (plist->GetItem()->pEnchantedItem)
                delete plist->GetItem()->pEnchantedItem;
            if (plist->GetItem()->pMagicItem)
                plist->GetItem()->pMagicItem->Unload(1);
            delete plist->GetItem();
        }
        plist = pnext;
    }
    if (this->pRestoreMagicItems)
    {
        ((BSSimpleList<CombatMagicItem*>*)this->pRestoreMagicItems)->RemoveAll();
        delete this->pRestoreMagicItems;
    }
    plist = pRangeMagicItems;
    while (plist)
    {
        BSSimpleList<CombatMagicItem*>* pnext = plist->m_pkNext;
        if (plist->IsEmpty())
            break;
        if (plist->GetItem())
        {
            if (plist->GetItem()->pEnchantedItem)
                delete plist->GetItem()->pEnchantedItem;
            if (plist->GetItem()->pMagicItem)
                plist->GetItem()->pMagicItem->Unload(1);
            delete plist->GetItem();
        }
        plist = pnext;
    }
    if (this->pRangeMagicItems)
    {
        ((BSSimpleList<CombatMagicItem*>*)this->pRangeMagicItems)->RemoveAll();
        delete this->pRangeMagicItems;
    }
    if (pPoisons)
    {
        pPoisons->RemoveAll();
        delete pPoisons;
    }
    if (pChosenBoundArmorMagic)
    {
        if (pChosenBoundArmorMagic->pMagicItem)
            pChosenBoundArmorMagic->pMagicItem->Unload(1);
        delete pChosenBoundArmorMagic;
    }
    if (pChosenBoundWeaponMagic)
    {
        if (pChosenBoundWeaponMagic->pMagicItem)
            pChosenBoundWeaponMagic->pMagicItem->Unload(1);
        delete pChosenBoundWeaponMagic;
    }
    if (pChosenSummoningMagic)
    {
        if (pChosenSummoningMagic->pMagicItem)
            pChosenSummoningMagic->pMagicItem->Unload(1);
        delete pChosenSummoningMagic;
    }
    if (pChosenBuffMagic)
    {
        if (pChosenBuffMagic->pMagicItem)
            pChosenBuffMagic->pMagicItem->Unload(1);
        delete pChosenBuffMagic;
    }
    if (pDiseaseMagic)
    {
        if (pDiseaseMagic->pMagicItem)
            pDiseaseMagic->pMagicItem->Unload(1);
        delete pDiseaseMagic;
    }
    CurrentAllies.RemoveAll();
}

// FUNCTION PC1.2.1 0x00614E80 XB1.2.1 ? PC1.2 0x00614C00 PC1.1 0x006054A0 PC1.0 0x00605570 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,TESGameSoundHandle *>;

// FUNCTION PC1.2.1 0x00614EA0 XB1.2.1 0x823BC578 PC1.2 0x00614C20 PC1.1 0x006054C0 PC1.0 0x00605650 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, TESGameSoundHandle * >;

// FUNCTION PC1.2.1 0x00618350 XB1.2.1 ? PC1.2 0x006180D0 PC1.1 0x00609090 PC1.0 0x00609220 XB1.0 ?.
template <>
NiTPointerMap<unsigned int, TESGameSoundHandle *>::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x0061BB40 XB1.2.1 0x823BC220 PC1.2 0x0061B8C0 PC1.1 0x00609070 PC1.0 0x00609200 XB1.0 ?.
// FUNCTION PC1.2.1 0x00618300 XB1.2.1 ? PC1.2 0x00618080 PC1.1 0x00609020 PC1.0 0x006091B0 XB1.0 ?.
template class NiTPointerMap<unsigned int, TESGameSoundHandle * >;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00613810 XB1.2.1 0x823B6FB8 PC1.2 0x006134D0 PC1.1 0x00604330 PC1.0 0x00604400 XB1.0 ?.
CombatMagicItem* CombatController::ChooseRestorativeSpell(MagicSystem::EffectID aeEffectID)
{
    CombatMagicItem* presult = 0;
    for (BSSimpleList<CombatMagicItem*>* plist = pRestoreMagicItems; plist && (!plist->IsEmpty()) && !presult;)
    {
        CombatMagicItem* pitem = plist->m_item;
        if (pitem->pMagicItem->HasEffect(aeEffectID, ActorValue::ACTOR_VALUE_COUNT))
            presult = pitem;
        else
            plist = plist->m_pkNext;
    }
    if (presult && presult->pMagicItem && !presult->pMagicItem->IsLoadingOrLoaded())
        presult->pMagicItem->Preload(0);
    return presult;
}

// Priority added to the previous target when the target changes.
// GLOBAL PC1.2.1 0x00B36C70 XB1.2.1 0x82A71C3C PC1.2 0x00B36C70 PC1.1 0x00AF5B54 PC1.0 0x00ADCB58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCombatCurrentTargetBonus;

extern SettingT<GameSettingCollection> iAimingNumIterations;

// Aims a shot from a position at a target: the target point (actor eyes, chest or feet by mode, else the bound
// center) is led by the target's velocity over a few iterations of the flight time, straight or on an arc when
// gravity is given; the out vector gets the pitch and the heading.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006159C0 XB1.2.1 0x823B3F20 PC1.2 0x00615740 PC1.1 0x006038D0 PC1.0 0x006039A0 XB1.0 ?.
NiPoint3 CombatController::GetAngleToProjectedTarget(NiPoint3 aStartLocation, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_SEGMENT_INVIEW aeTargetSegmentInView)
{
    if (!apTarget)
    {
        return NiPoint3::ZERO;
    }
    NiPoint3 kVelocity = NiPoint3::ZERO;
    Actor* ptargetActor = dynamic_cast<Actor*>(apTarget);
    if (ptargetActor)
    {
        if (ptargetActor->GetHorse() && ptargetActor->GetHorse()->GetCharController())
            ptargetActor->GetHorse()->GetCharController()->GetLinearVelocity(kVelocity);
        if (ptargetActor->GetCharController())
        {
            bhkCharacterController* pController = ptargetActor->GetCharController();
            if (pController)
            {
                hkCharacterProxy* pProxy = **pController;
                if (pProxy)
                    HK2NI(&kVelocity, &pProxy->getLinearVelocity());
            }
        }
    }
    float fPitch = 0.0f;
    NiPoint3 targetLocation = apTarget->GetData()->Location;
    SInt32 inumIterations = iAimingNumIterations.uValue.i;
    if (ptargetActor)
    {
        switch (aeTargetSegmentInView)
        {
        case ACTOR_SEGMENT_INVIEW_TOP:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            targetLocation.z += ptargetActor->GetHeight() * 0.75f;
#else
            targetLocation.z += ptargetActor->GetHeight() * 0.75;
#endif
            break;
        case ACTOR_SEGMENT_INVIEW_MIDDLE:
        case ACTOR_SEGMENT_INVIEW_NONE:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            targetLocation.z += ptargetActor->GetHeight() * 0.5f;
#else
            targetLocation.z += ptargetActor->GetHeight() * 0.5;
#endif
            break;
        case ACTOR_SEGMENT_INVIEW_BOTTOM:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            targetLocation.z += ptargetActor->GetHeight() * 0.25f;
#else
            targetLocation.z += ptargetActor->GetHeight() * 0.25;
#endif
            break;
        }
    }
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        targetLocation.z += (apTarget->GetBoundMax().z - apTarget->GetBoundMin().z) * apTarget->GetScale() * 0.5f;
#else
        targetLocation.z += (apTarget->GetBoundMax().z - apTarget->GetBoundMin().z) * apTarget->GetScale() * 0.5;
#endif
    }
    NiPoint3 kAim = targetLocation;
    SInt32 i = 0;
    if (afGravity == 0.0f)
    {
        while (i < inumIterations)
        {
            NiPoint3 kDelta = kAim - aStartLocation;
            float fprojectedDistance = kDelta.Length();
            if (fprojectedDistance < 1.0f || fprojectedDistance > 8192.0f)
                break;
            float ftime = fprojectedDistance / afSpeed;
            ++i;
            kAim = targetLocation + kVelocity * ftime;
        }
    }
    else
    {
        while (i < inumIterations)
        {
            NiPoint3 kDelta = kAim - aStartLocation;
            NiPoint3 kFlat(kDelta.x, kDelta.y, 0.0f);
            float fprojectedHDistance = kFlat.Length();
            if (kDelta.z > 8192.0f || fprojectedHDistance < 1.0f || fprojectedHDistance > 8192.0f)
                break;
            fPitch = CombatController::FindAngleOfProjectile(fprojectedHDistance, kDelta.z, afSpeed, afGravity);
            float ftime = ComputeProjectileTime(fprojectedHDistance, fPitch, afSpeed);
            ++i;
            kAim = targetLocation + kVelocity * ftime;
        }
    }
    NiPoint3 finalDirection = kAim - aStartLocation;
    if (afGravity == 0.0f)
    {
        float fSin = finalDirection.z / finalDirection.Length();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (-1.0f < fSin)
#else
        if (-1.0 < fSin)
#endif
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (fSin < 1.0f)
#else
            if (fSin < 1.0)
#endif
                fPitch = asin(fSin);
            else
                fPitch = NI_HALF_PI;
        }
        else
            fPitch = -NI_HALF_PI;
    }
    finalDirection.Unitize();
    float fangleX = -fPitch;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (fangleX <= -3.1415927410125732f)
        fangleX += 6.2831854820251465f;
    else if (fangleX > 3.1415927410125732f)
        fangleX -= 6.2831854820251465f;
#else
    if (fangleX <= -3.1415927410125732)
        fangleX += 6.2831854820251465;
    else if (fangleX > 3.1415927410125732)
        fangleX -= 6.2831854820251465;
#endif
    float fangleZ = PathHigh::GetZAngleFromVector(finalDirection);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (fangleZ <= -3.1415927410125732f)
        fangleZ += 6.2831854820251465f;
    else if (fangleZ > 3.1415927410125732f)
        fangleZ -= 6.2831854820251465f;
#else
    if (fangleZ <= -3.1415927410125732)
        fangleZ += 6.2831854820251465;
    else if (fangleZ > 3.1415927410125732)
        fangleZ -= 6.2831854820251465;
#endif
    return NiPoint3(fangleX, 0.0f, fangleZ);
}

// Angles from an actor's eyes towards its aim point, relative to its rotation.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006199F0 XB1.2.1 0x823B3BE0 PC1.2 0x00619770 PC1.1 0x006060A0 PC1.0 0x00606230 XB1.0 ?.
NiPoint3 CombatController::GetAngleToProjectedTarget(Actor* apAttacker, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_SEGMENT_INVIEW aeTargetSegmentInView)
{
    NiPoint3 shooterLocation = apAttacker->GetLocationOnReference();
    shooterLocation.z += apAttacker->GetHeight() * 0.75f;
    NiPoint3 kResult = CombatController::GetAngleToProjectedTarget(shooterLocation, apTarget, afSpeed, afGravity, aeTargetSegmentInView);
    kResult = kResult - apAttacker->GetData()->Angle;
    kResult.y = 0.0f;
    if (kResult.x <= -3.1415927410125732f)
        kResult.x += 6.2831854820251465f;
    else if (kResult.x > 3.1415927410125732f)
        kResult.x -= 6.2831854820251465f;
    if (kResult.z <= -3.1415927410125732f)
        kResult.z += 6.2831854820251465f;
    else if (kResult.z > 3.1415927410125732f)
        kResult.z -= 6.2831854820251465f;
    return kResult;
}

// Angles from a reference towards its aim point, relative to its rotation.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00619B10 XB1.2.1 0x823B3D48 PC1.2 0x00619890 PC1.1 0x006061E0 PC1.0 0x00606370 XB1.0 ?.
NiPoint3 CombatController::GetAngleToProjectedTarget(TESObjectREFR* apAttacker, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_SEGMENT_INVIEW aeTargetSegmentInView)
{
    Actor* pactorAttacker = dynamic_cast<Actor*>(apAttacker);
    NiPoint3 shooterLocation = apAttacker->GetLocationOnReference();
    if (pactorAttacker)
        shooterLocation.z += pactorAttacker->GetHeight() * 0.75f;
    else
        shooterLocation.z += (apAttacker->GetBoundMax().z - apAttacker->GetBoundMin().z) * 0.5f;
    NiPoint3 kResult = CombatController::GetAngleToProjectedTarget(shooterLocation, apTarget, afSpeed, afGravity, aeTargetSegmentInView);
    kResult = kResult - apAttacker->GetData()->Angle;
    kResult.y = 0.0f;
    if (kResult.x <= -3.1415927410125732f)
        kResult.x += 6.2831854820251465f;
    else if (kResult.x > 3.1415927410125732f)
        kResult.x -= 6.2831854820251465f;
    if (kResult.z <= -3.1415927410125732f)
        kResult.z += 6.2831854820251465f;
    else if (kResult.z > 3.1415927410125732f)
        kResult.z -= 6.2831854820251465f;
    return kResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612A30 XB1.2.1 0x823A8348 PC1.2 0x006126F0 PC1.1 0x00603430 PC1.0 0x00603500 XB1.0 ?.
bool CombatController::CheckHasEquip(Actor* apAttacker, ItemChange* apWeapon)
{
    bool bResult = false;
    UInt16 eanimGroup = apAttacker->GetAnimGroup(ANIM_GROUP_EQUIP, apWeapon, apWeapon == 0);
    if (eanimGroup)
    {
        Animation* panim = apAttacker->GetAnimation();
        if (panim)
        {
            NiTPointerMap<unsigned short, AnimSequenceBase*>* pMap = panim->GetAnimSequenceMap();
            AnimSequenceBase* pSeq;
            if (pMap->GetAt(eanimGroup, pSeq))
                bResult = true;
        }
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061CAA0 XB1.2.1 0x823AE698 PC1.2 0x0061C820 PC1.1 0x0060D8B0 PC1.0 0x0060DA40 XB1.0 ?.
void CombatController::StartStandoff(Actor* apTarget, float afDuration, float afStandoffDistance)
{
    if (IsStandingOff())
        return;
    if (afStandoffDistance <= 0.0f || afDuration <= 0.0f)
        return;
    if (GetFacingTargetDistance() >= afStandoffDistance)
        return;
    if (!GetAttacker() || !GetAttacker()->GetCurrentAIProcess())
        return;
    fStandoffDistance = afStandoffDistance;
    if (CombatController::IsTargetWithinStrikeAngle(GetAttacker(), GetTarget(), 0) && CanMove(2))
    {
        CheckResetMovementRestrictions();
        float fmoveCycleDuration = pAttacker->GetAnimGroupDuration(ANIM_GROUP_MOVE_BACK);
        float fTargetTime = fmoveCycleDuration > afDuration ? fmoveCycleDuration : afDuration;
        ManeuverTimer.Reset(fTimer, fTargetTime, afDuration);
        SetManeuverState(STANDOFF_BACKUP);
        StopMoving();
        pAttacker->GetCurrentAIProcess()->SetMoveMode(0x102, true);
    }
    else
    {
        ManeuverTimer.Reset(fTimer, afDuration, -1.0f);
        SetManeuverState(STANDOFF);
        pAttacker->SetMovementComplete(0);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061D4B0 XB1.2.1 0x823B0660 PC1.2 0x0061D230 PC1.1 0x0060E1F0 PC1.0 0x0060E380 XB1.0 ?.
void CombatController::StartTakeCover(Actor* apPursuer, float afDuration, bool abForce)
{
    if (pAttacker->IsCreature())
    {
        if (!abForce)
            return;
    }
    else if (!abForce)
    {
        if (eCurrentStrategy == CombatController::FLEE || eCurrentStrategy == CombatController::SWIM_FLEE)
            return;
        if (eManeuverState == CombatController::RUN_AWAY || eManeuverState == CombatController::DISMOUNT || eManeuverState == CombatController::WITHDRAW || eManeuverState == CombatController::TAKE_COVER)
            return;
    }
    Actor* pActor;
    if (!(GetDistanceBetweenFacingActors(pActor = pAttacker, apPursuer, 0) <= 250.0f) && !abForce)
        return;
    GetAttacker()->InitiateFlee(GetTarget(), 1, 1, 0, 0);
    FleePackage* pFlee = dynamic_cast<FleePackage*>(pAttacker->GetCurrentPackage());
    if (pFlee)
    {
        pFlee->AddPursuingActor(apPursuer);
        pTakeCoverTarget = apPursuer;
        SetManeuverState(TAKE_COVER);
        CombatTimer* timer = &ManeuverTimer;
        timer->Reset(fTimer, afDuration, -1.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061D5B0 XB1.2.1 ? PC1.2 0x0061D330 PC1.1 0x0060E2F0 PC1.0 0x0060E480 XB1.0 ?.
void CombatController::ForceTakeCover(Actor* apTarget, float afDuration)
{
    StartTakeCover(apTarget, afDuration, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00613440 XB1.2.1 0x823B4B90 PC1.2 0x00613100 PC1.1 0x00602510 PC1.0 0x006025B0 XB1.0 ?.
bool CombatController::WithinAttackRange(float afDistance, float afReach, ANIM_GROUP_ENUM* aeAttackWithinReach)
{
    bool bresult = false;
    double dMargin;
    float fMargin = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackChance() < 100 && eCurrentStrategy
        ? (dMargin = afReach * 0.25, dMargin < 32.0 ? dMargin : 32.0)
        : 0.0f;
    if (IsRangeStrategy(GetStrategy()))
        fMargin = 0.0f;
    if (afDistance <= afReach + fMargin)
        bresult = true;
    return bresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061E980 XB1.2.1 ? PC1.2 0x0061E700 PC1.1 0x0060EC80 PC1.0 0x0060EE10 XB1.0 ?.
void CombatController::CalculateTargetPriorities(Actor* apActor)
{
    bool bSingle = false;
    if (apActor)
        bSingle = true;
    else
    {
        apActor = GetTarget();
        if (!apActor)
            return;
    }
    if (!GetCombatTarget(GetTarget())->bHighPriority)
    {
        BSSimpleList<CombatTarget*>* plist = pTargetList;
        while (apActor)
        {
            RecalculateTargetPriority(apActor, apActor == GetTarget() ? !CanReachTarget() : false, 0);
            if (bSingle)
                break;
            if (plist)
            {
                plist = plist->m_pkNext;
                if (!plist || !plist->m_item)
                    break;
                apActor = plist->m_item->pTargetActor;
            }
        }
    }
    SortTargetPriorities();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00619C90 XB1.2.1 0x823B5D70 PC1.2 0x00619A10 PC1.1 0x0060B170 PC1.0 0x0060B300 XB1.0 ?.
void CombatController::SortTargetPriorities()
{
    UInt32 uiCount = 0;
    BSSimpleList<CombatTarget*>* pNode = pTargetList;
    if (!pNode)
        return;
    do
    {
        if (pNode->GetItem())
            uiCount++;
        pNode = pNode->m_pkNext;
    } while (pNode);
    if (uiCount <= 1)
        return;
    TESObjectREFR* ptargetref = pPackTarg->GetTargReference();
    pTargetList->Sort(TargetListCompareFn);
    if (!GetTarget())
        return;
    {
        PackageTarget* pTarget = this->pPackTarg;
        pTarget->SetTargReference(GetTarget());
    }
    if (GetTarget() == ptargetref)
        return;
    CombatTarget* pCombatTarget = GetCombatTarget((Actor*)ptargetref);
    if (pCombatTarget && (float)(SInt32)pCombatTarget->GetPriority() != -1.0f)
    {
        pCombatTarget->iPriority += iCombatCurrentTargetBonus.uValue.i;
        pTargetList->Sort(TargetListCompareFn);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061D6B0 XB1.2.1 0x823B13F0 PC1.2 0x0061D430 PC1.1 0x0060E3E0 PC1.0 0x0060E570 XB1.0 ?.
void CombatController::StartBuff(CombatMagicItem* apItem)
{
    if (!apItem || eCurrentStrategy == CombatController::BUFF)
        return;
    if (GetTarget() && pAttacker->GetCombatStyle()->GetBuffStandoffDistance() > 0.0f)
    {
        TESCombatStyle* pStyle = pAttacker->GetCombatStyle();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float dDistance = GetFacingTargetDistance();
#else
        double dDistance = GetFacingTargetDistance();
#endif
        bool bStandoff = true;
        if (pStyle->GetBuffStandoffDistance() > dDistance)
        {
            if (apItem == pChosenBoundArmorMagic || apItem == pChosenBoundWeaponMagic || apItem == pChosenSummoningMagic)
                bStandoff = false;
            else if (bUnableToBuffStandoff)
                return;
        }
        if (bStandoff)
        {
            TESCombatStyle* pStyle2 = pAttacker->GetCombatStyle();
            float* pTimer = fCombatBuffStandoffTimer.GetFloatPtr();
            StartStandoff(GetTarget(), *pTimer, pStyle2->GetBuffStandoffDistance());
        }
    }
    pBuffMagic = apItem;
    SetStrategy(CombatController::BUFF);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00613780 XB1.2.1 0x823B6B40 PC1.2 0x00613440 PC1.1 0x00602780 PC1.0 0x00602820 XB1.0 ?.
SInt32 CombatController::GetAttackSkill()
{
    SInt32 iresult = 0;
    if (!pAttacker->IsCreature())
    {
        if (!eCurrentStrategy)
            iresult = pAttacker->GetActorValue(ActorValue::HANDTOHAND);
        else if (GetCurrentWeapon())
        {
            iresult = GetAttacker()->GetActorValue(GetCurrentWeapon()->GetWeaponSkill());
        }
    }
    else
    {
        Creature* pcreature = dynamic_cast<Creature*>(GetAttacker());
        if (pcreature)
            iresult = (SInt32)pcreature->GetWeaponSkill();
    }
    return iresult;
}

// Priority bonus of a target flagged at +08.
// GLOBAL PC1.2.1 0x00B37210 XB1.2.1 0x82A721DC PC1.2 0x00B37210 PC1.1 0x00AF6174 PC1.0 0x00ADD2FC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCombatHighPriorityModifier;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006243D0 XB1.2.1 0x823B5C50 PC1.2 0x00624150 PC1.1 0x00612F50 PC1.0 0x006130E0 XB1.0 ?.
void CombatController::ChangeTargetPriority(Actor* apActor, SInt32 aiPriority)
{
    if (!apActor)
        return;
    BSSimpleList<CombatTarget*>* pNode = pTargetList;
    Actor* pOldTarget = GetTarget();
    if (pNode->GetItem() && !pNode->GetNext())
    {
        CombatTarget* pTarget = pNode->m_item;
        if (pTarget->pTargetActor == apActor && !pTarget->bHighPriority)
            pTarget->SetPriority(aiPriority);
        return;
    }
    for (; pNode->m_pkNext || pNode->m_item; )
    {
        CombatTarget* pTarget = pNode->m_item;
        if (pTarget->pTargetActor == apActor && !pTarget->bHighPriority)
        {
            aiPriority += pTarget->bHighPriority ? iCombatHighPriorityModifier.uValue.i : 0;
            if (pTarget->GetPriority() != aiPriority)
            {
                pTarget->SetPriority(aiPriority);
                SortTargetPriorities();
            }
            if (pOldTarget != GetTarget())
                UpdatePeriodicItems(1);
            return;
        }
        pNode = pNode->m_pkNext;
        if (!pNode)
            return;
    }
}

// GLOBAL PC1.2.1 0x00B372D0 XB1.2.1 ? PC1.2 0x00B372D0 PC1.1 0x00AF6000 PC1.0 0x00ADD188 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage;
// GLOBAL PC1.2.1 0x00B372D8 XB1.2.1 ? PC1.2 0x00B372D8 PC1.1 0x00AF65DC PC1.0 0x00ADD764 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage;
// GLOBAL PC1.2.1 0x00B372E0 XB1.2.1 ? PC1.2 0x00B372E0 PC1.1 0x00AF64D8 PC1.0 0x00ADD660 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAICombatRestoreFatiguePercentage;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612960 XB1.2.1 0x823A63E8 PC1.2 0x00612620 PC1.1 0x00601D30 PC1.0 0x00601DD0 XB1.0 ?.
ItemChange* CombatController::GetBestWeapon(bool abMelee)
{
    ItemChange* presult;
    if (abMelee)
    {
        presult = pAttacker->GetBestWeapon(WEAPON_BLADE_ONE_HAND);
        if (!presult)
        {
            presult = pAttacker->GetBestWeapon(WEAPON_BLADE_TWO_HAND);
            if (!presult)
            {
                presult = pAttacker->GetBestWeapon(WEAPON_BLUNT_ONE_HAND);
                if (!presult)
                    presult = pAttacker->GetBestWeapon(WEAPON_BLUNT_TWO_HAND);
            }
        }
    }
    else
    {
        ItemChange* ranged = pAttacker->GetBestWeapon(WEAPON_MARKSMAN_BOW);
        if (ranged)
            return ranged;
        presult = pAttacker->GetBestWeapon(WEAPON_STAFF);
    }
    if (presult && abMelee)
    {
        TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>((TESBoundObject*)presult->GetContainerObject());
        if (pweapon)
        {
            UInt8 type = (UInt8)pweapon->GetWeaponType();
            if (type == 4 || type == 5)
                return 0;
        }
    }
    return presult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00615520 XB1.2.1 0x823B2918 PC1.2 0x006152A0 PC1.1 0x00603750 PC1.0 0x00603820 XB1.0 ?.
float CombatController::GetCurrentAttackReach()
{
    if (fCurrentAttackReach >= 0.0f)
        return this->fCurrentAttackReach;
    float fresult = 0.0f;
    float fReach;
    UInt32 eState = eCurrentStrategy;
    if (eState == 0 || eState == 1 || eState == 3 || eState == 2 || eState == 4 || eState == 13)
    {
        switch (eState)
        {
        case 0:
        case 13:
        {
            Actor* pActor = pAttacker;
            fresult = pActor->GetReach() * pActor->GetScale();
            break;
        }
        case 3:
        {
            Actor* pActor = pAttacker;
            fresult = pActor->GetReach() * pActor->GetScale();
            break;
        }
        case 1:
        {
            if (GetCurrentWeapon())
                fReach = GetCurrentWeapon()->GetData()->fReach;
            else
                fReach = pAttacker->GetReach();
            fresult = CombatFormulas::CalcWeaponReach(fReach) * pAttacker->GetScale();
            break;
        }
        case 2:
        case 4:
        {
            float foptimalDistance = fresult;
            float fmaximumDistance = fresult;
            CombatController::GetRangedDistances(foptimalDistance, fmaximumDistance);
            fresult = foptimalDistance;
            break;
        }
        }
    }
    this->fCurrentAttackReach = fresult;
    return fresult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00613880 XB1.2.1 0x823B7090 PC1.2 0x00613540 PC1.1 0x006043A0 PC1.0 0x00604470 XB1.0 ?.
bool CombatController::CheckWantRestore()
{
    if (eCurrentStrategy == CombatController::RESTORE)
        return false;
    if (!(MagicTimer.Check(fTimer, 0)))
        return false;
    if (bLastSpellRestore)
        return false;
    if (!pRestoreMagic || !pAttacker->CheckCast((MagicItem*)pRestoreMagic->pMagicItem, 0, 0, 0))
    {
        if (!pCounterEffectMagic || !pAttacker->CheckCast((MagicItem*)pCounterEffectMagic->pMagicItem, 0, 0, 0))
        {
            if (!pRestoreMagic)
            {
                CombatMagicItem* prestoreMagic = 0;
                SInt32 ibaseHealth = pAttacker->GetBaseActorValue(ActorValue::HEALTH);
                float fhealthPercent = ibaseHealth > 0 ? pAttacker->GetActorFloatValue(ActorValue::HEALTH) / ibaseHealth : 1.0f;
                if (fhealthPercent < iAICombatRestoreHealthPercentage.uValue.i / 100.0f)
                {
                    prestoreMagic = ChooseRestorativeSpell(MagicSystem::RESTORE_HEALTH);
                    if (!prestoreMagic)
                        prestoreMagic = ChooseRestorativeSpell(MagicSystem::FORTIFY_HEALTH);
                }
                SInt32 ibaseMagicka = pAttacker->GetBaseActorValue(ActorValue::MAGICKA);
                float fmagickaPercent = ibaseMagicka > 0 ? pAttacker->GetActorFloatValue(ActorValue::MAGICKA) / ibaseMagicka : 1.0f;
                if (fmagickaPercent < iAICombatRestoreMagickaPercentage.uValue.i / 100.0f && !prestoreMagic)
                {
                    prestoreMagic = ChooseRestorativeSpell(MagicSystem::RESTORE_SPELL_POINTS);
                    if (!prestoreMagic)
                        prestoreMagic = ChooseRestorativeSpell(MagicSystem::FORTIFY_SPELL_POINTS);
                }
                float ffatiguePercent = pAttacker->GetFatiguePercentage();
                if (ffatiguePercent < iAICombatRestoreFatiguePercentage.uValue.i / 100.0f && !prestoreMagic)
                {
                    prestoreMagic = ChooseRestorativeSpell(MagicSystem::RESTORE_FATIGUE);
                    if (!prestoreMagic)
                        prestoreMagic = ChooseRestorativeSpell(MagicSystem::FORTIFY_FATIGUE);
                }
                if (prestoreMagic && pAttacker->CheckCast((MagicItem*)prestoreMagic->pMagicItem, 0, 0, 0))
                {
                    pRestoreMagic = prestoreMagic;
                    SetStrategy(CombatController::RESTORE);
                    return true;
                }
            }
            return false;
        }
        pRestoreMagic = pCounterEffectMagic;
        pCounterEffectMagic = 0;
        SetStrategy(CombatController::RESTORE);
        return true;
    }
    SetStrategy(CombatController::RESTORE);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00613AF0 XB1.2.1 0x823B86F0 PC1.2 0x006137B0 PC1.1 0x006028A0 PC1.0 0x00602940 XB1.0 ?.
bool CombatController::CheckBuffMagic(CombatMagicItem* apItem, EffectSetting::EffectFlag aeFlag, CombatMagicItem** apBest)
{
    bool result = false;
    if (!apBest)
        return false;
    if (pAttacker->IsCreature())
    {
        if (aeFlag == EffectSetting::USE_ASSOCIATED_ARMOR)
            return false;
        if (aeFlag == EffectSetting::USE_ASSOCIATED_WEAPON && !pAttacker->GetUseWeaponShield())
            return false;
    }
    if (apItem->pMagicItem->HasEffect(aeFlag))
    {
        bool bReplace = true;
        if (*apBest)
        {
            if ((*apBest)->pMagicItem->GetCost(0) < apItem->pMagicItem->GetCost(0))
                delete *apBest;
            else
                bReplace = false;
        }
        if (bReplace)
        {
            result = true;
            *apBest = apItem;
        }
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00613D60 XB1.2.1 0x823B8D50 PC1.2 0x00613A20 PC1.1 0x00604AC0 PC1.0 0x00604B90 XB1.0 ?.
void CombatController::RemoveMagicItem(CombatMagicItem* apMagicItem)
{
    if (!apMagicItem)
        return;
    if (pRangeMagicItems)
        this->pRangeMagicItems->Remove(apMagicItem);
    if (pMeleeMagicItems)
        this->pMeleeMagicItems->Remove(apMagicItem);
    if (pRestoreMagicItems)
        this->pRestoreMagicItems->Remove(apMagicItem);
    if (apMagicItem->pEnchantedItem)
        delete apMagicItem->pEnchantedItem;
    if (apMagicItem == pChosenBoundArmorMagic)
        pChosenBoundArmorMagic = 0;
    else if (apMagicItem == pChosenBoundWeaponMagic)
        pChosenBoundWeaponMagic = 0;
    else if (apMagicItem == pChosenBuffMagic)
        pChosenBuffMagic = 0;
    else if (apMagicItem == pChosenSummoningMagic)
        pChosenSummoningMagic = 0;
    apMagicItem->pMagicItem->Unload(1);
    delete apMagicItem;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00618120 XB1.2.1 0x823BBA68 PC1.2 0x00617EA0 PC1.1 0x00608F70 PC1.0 0x00609100 XB1.0 ?.
void CombatController::ProjectileHitObstruction(const NiPoint3& aContactPoint, bool abActor)
{
    if (!abActor)
    {
        NiPoint3 distance = pAttacker->GetLocationOnReference() - aContactPoint;
        if (distance.Length() < GetFacingTargetDistance())
        {
            bProjectileBlocked = true;
            return;
        }
    }
    bProjectileBlocked = false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00612560 XB1.2.1 0x823A8C18 PC1.2 0x00612210 PC1.1 0x00601E10 PC1.0 0x00601EB0 XB1.0 ?.
float CombatController::CalcWeaponScore(Actor* apAttacker, TESObjectWEAP* apWeapon, float afCondition, MagicItem* apEnchantment)
{
    float fresult = 0.0f;
    if (!apWeapon)
        return fresult;
    if (TESHealthForm::GetFormHealth(apWeapon))
    {
        float fskill = apAttacker->GetActorFloatValue(apWeapon->GetWeaponSkill());
        float fluck = apAttacker->GetActorFloatValue(ActorValue::LUCK);
        float fstrength = apAttacker->GetActorValue(ActorValue::STRENGTH);
        float ffatigue = apAttacker->GetFatiguePercentage();
        fresult = CombatFormulas::CalcWeaponScore(apWeapon, apEnchantment, afCondition, fskill, fluck, fstrength, ffatigue, -1.0f);
    }
    return fresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612A90 XB1.2.1 0x823A8A50 PC1.2 0x00612750 PC1.1 0x00603490 PC1.0 0x00603560 XB1.0 ?.
float CombatController::CalcWeaponScore(Actor* apAttacker, ItemChange* apWeaponItem)
{
    if (!apWeaponItem)
        return 0.0f;
    MagicItem* paugmentationMagic = 0;
    TESActorBase* base = apAttacker->GetActorBase(0);
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(apAttacker, base ? static_cast<TESContainer*>(base) : 0);
    if (pinventory)
    {
        SInt32 icount = 0;
        TESBoundObject* pobject = pinventory->GetObjectbyType(ALCH_ID, icount);
        AlchemyItem* ppotion = dynamic_cast<AlchemyItem*>(pobject);
        if (ppotion && icount > 0 && static_cast<EffectItemList*>(ppotion)->CanBePoison())
            paugmentationMagic = ppotion;
    }
    TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(apWeaponItem->GetContainerObject());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float health = apWeaponItem->GetItemHealth(true) * 0.01f;
#else
    float health = apWeaponItem->GetItemHealth(true) / 100.0f;
#endif
    TESEnchantableForm* penchantable = pweapon;
    EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
    if (penchantment)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        EffectItemList* effects = static_cast<EffectItemList*>(penchantment);
        float charge = apWeaponItem->GetItemCharge();
#else
        double charge = apWeaponItem->GetItemCharge();
        EffectItemList* effects = static_cast<EffectItemList*>(penchantment);
#endif
        if (!(effects->GetCost(0) > charge))
        {
            if (!paugmentationMagic)
                paugmentationMagic = penchantment;
            else
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                float magicCost = static_cast<EffectItemList*>(paugmentationMagic)->GetCost(0);
#else
                double magicCost = static_cast<EffectItemList*>(paugmentationMagic)->GetCost(0);
#endif
                if (!(effects->GetCost(0) < magicCost))
                    paugmentationMagic = penchantment;
            }
        }
    }
    return CombatController::CalcWeaponScore(apAttacker, pweapon, health, paugmentationMagic);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00616BA0 XB1.2.1 0x823B7500 PC1.2 0x00616920 PC1.1 0x006045F0 PC1.0 0x006046C0 XB1.0 ?.
void CombatController::CheckCounterEffects(ActiveEffect* apEffect)
{
    EffectSetting* setting = apEffect->GetEffectItem()->GetEffectSetting();
    if (!apEffect->GetEffectItem()->IsHostile())
        return;
    if (!(apEffect->GetDuration() > 0.0f) && setting->IsFlagSet(EffectSetting::RECOVER))
        return;
    CombatMagicItem* spell = 0;
    MagicItem* item = apEffect->GetSpell();
    AlchemyItem* potion = dynamic_cast<AlchemyItem*>(item);
    if (apEffect->GetSpell()->GetSpellType() == MagicSystem::POISON || (potion && potion->CanBePoison()))
        spell = ChooseRestorativeSpell(MagicSystem::CURE_POISON);
    else if (apEffect->GetSpell()->GetSpellType() == MagicSystem::DISEASE)
        spell = ChooseRestorativeSpell(MagicSystem::CURE_DISEASE);
    else
    {
        MagicSystem::EffectID* counters = setting->GetCounterEffects();
        for (SInt32 i = 0; i < (SInt16)setting->GetNumCounterEffects() && !spell; i++)
            spell = ChooseRestorativeSpell((MagicSystem::EffectID)counters[i]);
    }
    pCounterEffectMagic = spell;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061FAD0 XB1.2.1 0x823ABE08 PC1.2 0x0061F850 PC1.1 0x0060D1B0 PC1.0 0x0060D340 XB1.0 ?.
void CombatController::UpdateFaceTarget()
{
    if (!bTurning)
        return;
    float fHeading;
    bool bTurn;
    if (IsRangeStrategy(eCurrentStrategy))
    {
        Actor* pActor = pAttacker;
        float fPitch;
        fHeading = GetAngleToTarget(pActor, GetTarget(), fPitch, (ACTOR_SEGMENT_INVIEW)eTargetSegmentInView);
        float fAngle = fHeading * 57.2957763671875f;
        fAngle = (float)fabs(fAngle);
        bTurn = fAngle > 0.1f;
        fHeading += pAttacker->GetHeading();
    }
    else
    {
        Actor* pActor = pAttacker;
        Actor* pTarget = GetTarget();
        NiPoint3* pos = (NiPoint3*)&pActor->GetLocationOnReference();
        NiPoint3* targetPos = (NiPoint3*)&pTarget->GetLocationOnReference();
        NiPoint3 delta = *targetPos - *pos;
        fHeading = PathHigh::GetZAngleFromVector(delta);
        float fDiff = pAttacker->GetHeading() - fHeading;
        fDiff = (float)fabs(fDiff);
        bTurn = fDiff > 0.1f;
    }
    if (bTurn)
        PathHigh::RotateActor(pAttacker, fHeading, 1);
    else
        CombatController::StopFaceTarget();
}

// GLOBAL PC1.2.1 0x00B37270 XB1.2.1 ? PC1.2 0x00B37270 PC1.1 0x00AF62C0 PC1.0 0x00ADD448 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCombatCastDrainMinimumValue;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00613BB0 XB1.2.1 0x823B89F0 PC1.2 0x00613870 PC1.1 0x00604920 PC1.0 0x006049F0 XB1.0 ?.
bool CombatController::ShouldCastHostile(CombatMagicItem* apCombatMagicItem, bool abNoArea, bool abStrategySelection)
{
    if (!apCombatMagicItem || !apCombatMagicItem->pMagicItem || !GetTarget())
        return false;
    if (!pAttacker->CheckCast((MagicItem*)apCombatMagicItem->pMagicItem, 0, 0, 0))
        return false;
    if (!apCombatMagicItem->pMagicItem->IsHostile())
        return true;
    if (apCombatMagicItem->pMagicItem->HasEffect(MagicSystem::PARALYZE, ActorValue::ACTOR_VALUE_COUNT) && GetTarget()->IsParalyzed())
        return false;
    if (apCombatMagicItem->pMagicItem->HasEffect(MagicSystem::SILENCE, ActorValue::ACTOR_VALUE_COUNT) && GetTarget()->GetActorValue(ActorValue::SILENCE) > 0)
        return false;
    if (GetTarget()->IsSpellTarget(apCombatMagicItem->pMagicItem))
        return false;
    if (abNoArea && apCombatMagicItem->pMagicItem->HasAreaEffect())
        return false;
    if (apCombatMagicItem->pMagicItem->HasTargetEffect())
    {
        if (!abStrategySelection && MagicProjectile::fProjectileTracker >= MagicProjectile::GetProjectileTrackingLimit())
            return false;
        if (pAttacker->IsSwimming())
            return false;
    }
    MagicItem* pItem = apCombatMagicItem->pMagicItem;
    if (pItem)
    {
        for (EffectItemList* plist = pItem; plist; plist = static_cast<EffectItemList*>(plist->m_pkNext))
        {
            EffectItem* pitem = plist->m_item;
            if (pitem && pitem->GetEffectSetting()->IsFlagSetAny(0x1180000) && pitem->IsHostile()
                && pitem->GetEffectSetting()->IsFlagSetAll(6)
                && GetTarget()->GetActorValue((ActorValue::Index)pitem->GetActorValueIndex()) < iCombatCastDrainMinimumValue.uValue.i)
                return false;
        }
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B36F30 XB1.2.1 ? PC1.2 0x00B36F30 PC1.1 0x00AF63B0 PC1.0 0x00ADD538 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCombatStepAdvanceDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061F8F0 XB1.2.1 0x823AB0E0 PC1.2 0x0061F670 PC1.1 0x0060CEB0 PC1.0 0x0060D040 XB1.0 ?.
ANIM_GROUP_ENUM CombatController::SelectAttack(bool abMidAttack, float afDistance, float afReach, bool abTargetAttacking, bool abTargetPostAttack, bool abTargetRecoiling, bool& abDoPowerAttack, bool& abSwitchAttack)
{
    abSwitchAttack = false;
    ANIM_GROUP_ENUM eattack = (ANIM_GROUP_ENUM)0xFF;
    if (GetTarget())
    {
        if (pAttacker->IsNPC() && pAttacker->IsSwimming())
            abDoPowerAttack = false;
        else
        {
            Actor* pActor = pAttacker;
            Actor* pTarget = GetTarget();
            abDoPowerAttack = CombatFormulas::ChoosePowerAttack(pActor->GetCombatStyle(), pActor->GetFatiguePercentage(), abTargetRecoiling, pTarget->IsKnockedOut(), pAttacker->IsOverEncumbered());
        }
        if (eManeuverState == CombatController::ADVANCE)
        {
            afReach = fCombatStepAdvanceDistance.uValue.f + afReach;
            if (Random() % 100 < 2)
                afReach = afReach + 100.0f;
        }
        bool bCanHit = WithinAttackRange(afDistance, afReach, 0);
        if (!abMidAttack)
        {
            if (!abDoPowerAttack)
            {
                if (bCanHit)
                    eattack = (ANIM_GROUP_ENUM)((pAttacker->GetAnimation()->FindNextNoteKey(AGS_LOWER_BODY, NiControllerSequence::pMorphTag, 0) != 0x6C) + 0x14);
            }
            else
            {
                eattack = SelectPowerAttack(afDistance, afReach, abTargetAttacking, abTargetPostAttack, 0);
            }
        }
        else
        {
            if (pAttacker->GetAnimation()->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH)
            {
                if (!abDoPowerAttack)
                {
                    if (bCanHit)
                    {
                        eattack = pAttacker->GetAnimation()->FindNoteKey(AGS_RIGHT_ARM, "a:l", 0) == -1 ? (ANIM_GROUP_ENUM)0x15 : (ANIM_GROUP_ENUM)0x14;
                        abSwitchAttack = true;
                    }
                }
                else
                    eattack = SelectPowerAttack(afDistance, afReach, abTargetAttacking, abTargetPostAttack, 0);
            }
        }
    }
    return eattack;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00615220 XB1.2.1 0x823B07A8 PC1.2 0x00614FA0 PC1.1 0x00605950 PC1.0 0x00605AE0 XB1.0 ?.
bool CombatController::FireInTheHole(CombatMagicItem* apMagicItem)
{
    bool busingRangedMagic = false;
    bool busingBow = false;
    if (apMagicItem)
    {
        if (apMagicItem->pMagicItem->HasTargetEffect())
            busingRangedMagic = true;
    }
    else if (pAttacker && pAttacker->GetCurrentAIProcess() && pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true)
            && pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true)->GetContainerObject())
    {
        if ((UInt8)GetCurrentWeapon()->GetWeaponType() == WEAPON_MARKSMAN_BOW
            || (UInt8)GetCurrentWeapon()->GetWeaponType() == WEAPON_STAFF)
            busingBow = true;
    }
    if (!busingRangedMagic && !busingBow)
        return false;
    if (bAlliesBlockTarget)
    {
        if (bShowVerboseMessages)
            Interface::PrintLine("%.20s is holding off attacking because an ally is in the way!", pAttacker->GetFullName());
        return true;
    }
    MagicItem* puseMagicItem = apMagicItem ? apMagicItem->pMagicItem : (GetCurrentWeapon() ? GetCurrentWeapon()->GetFormEnchanting() : 0);
    if (!puseMagicItem)
    {
        if (!busingBow)
            return false;
        ItemChange* pammoItem = pAttacker->GetCurrentAIProcess()->GetCurrentAmmo(true);
        if (!pammoItem || !pammoItem->GetContainerObject())
            return false;
        TESAmmo* pammo = dynamic_cast<TESAmmo*>(pammoItem->GetContainerObject());
        if (!pammo || !pammo->GetFormEnchanting())
            return false;
        puseMagicItem = pammo->GetFormEnchanting();
    }
    if (puseMagicItem)
    {
    EffectItem* pareaEffect = puseMagicItem->GetCostliestEffect((MagicSystem::Range)3, true);
    if (pareaEffect)
    for (BSSimpleList<Actor*>* plist = &CurrentAllies; plist; )
    {
        Actor* pactor = (Actor*)plist->m_item;
        plist = plist->m_pkNext;
        if (!pactor || pactor == pAttacker)
            continue;
        float fallyDistance = GetDistanceBetweenFacingActors(pactor, GetTarget(), false);
        if (fallyDistance <= pareaEffect->GetArea() * 1.5f)
        {
            if (bShowVerboseMessages)
                Interface::PrintLine("%.20s is holding off using an area spell so that allies don't get hurt!", pAttacker->GetFullName());
            return true;
        }
    }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00620050 XB1.2.1 0x823B3410 PC1.2 0x0061FDD0 PC1.1 0x0060EAA0 PC1.0 0x0060EC30 XB1.0 ?.
Actor* CombatController::CheckActorBetweenActors(Actor* apActorA, Actor* apActorB, Actor* apActorToCheck, bool abInCombatOnly,
    bool abDoDispositionCheck, float afSafeDistance)
{
    Actor* presultActor = 0;
    float fdeltaX;
    float ftargetDistance = GetDistanceBetweenFacingActors(apActorA, apActorB, false);
    float fangleToTarget = GetAngleToTarget(apActorA, apActorB, fdeltaX, ACTOR_SEGMENT_INVIEW_TOP);
    BaseProcess* pProcess;
    if (apActorToCheck && (pProcess = apActorToCheck->GetCurrentAIProcess()) != 0 && apActorToCheck != apActorA && !pProcess->GetProcessLevel()
        && (!abInCombatOnly || apActorToCheck->IsInCombat(true)))
    {
        float fspectatorDistance = GetDistanceBetweenFacingActors(apActorA, apActorToCheck, false);
        if (fspectatorDistance < ftargetDistance)
        {
            float fangleToSpectator = GetAngleToTarget(apActorA, apActorToCheck, fdeltaX, ACTOR_SEGMENT_INVIEW_TOP);
            float fSize = (apActorToCheck->GetBoundMax().x - apActorToCheck->GetBoundMin().x > apActorToCheck->GetBoundMax().y - apActorToCheck->GetBoundMin().y)
                ? apActorToCheck->GetBoundMax().x - apActorToCheck->GetBoundMin().x
                : apActorToCheck->GetBoundMax().y - apActorToCheck->GetBoundMin().y;
            if (fspectatorDistance == 0.0f)
                fspectatorDistance = 0.017453292f;
            else
                fspectatorDistance = atan((2.0f * fSize) / fspectatorDistance);
            float fangle = fabs(fangleToTarget - fangleToSpectator);
            if (fangle <= fspectatorDistance)
            {
                if (apActorToCheck->IsInCombat(true))
                {
                    CombatController* pcc = apActorToCheck->GetCombatController();
                    if (pcc && !pcc->bRangedAllyWantsToShoot)
                        pcc->PleaseMove();
                }
                presultActor = apActorToCheck;
            }
        }
    }
    return presultActor;
}

extern SettingT<GameSettingCollection> sContractedDisease;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061D9B0 XB1.2.1 0x823B19C8 PC1.2 0x0061D730 PC1.1 0x0060E690 PC1.0 0x0060E820 XB1.0 ?.
bool CombatController::MonitorBuff(CombatMagicItem* apCombatMagicItem)
{
    bool bResult = false;
    if (apCombatMagicItem)
    {
        if (((MagicItem*)apCombatMagicItem->pMagicItem)->IsLoaded())
        {
            Actor* pActor = pAttacker;
            if (!pActor->IsSpellTarget(apCombatMagicItem->pMagicItem))
            {
                if (pAttacker->CheckCast((MagicItem*)apCombatMagicItem->pMagicItem, 0, 0, 0))
                {
                    StartBuff(apCombatMagicItem);
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}

// Makes the actor yield: keeps only the current target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061DA10 XB1.2.1 0x823B1BB8 PC1.2 0x0061D790 PC1.1 0x0060E6F0 PC1.0 0x0060E880 XB1.0 ?.
void CombatController::ForceYield()
{
    UInt32 uiCount = 0;
    BSSimpleList<CombatTarget*>* pNode = pTargetList;
    while (pNode)
    {
        if (pNode->GetItem())
            uiCount++;
        pNode = pNode->m_pkNext;
    }
    if (uiCount > 1)
    {
        Actor* ptarget = GetTarget();
        ClearTargetList();
        AddTarget(ptarget, 0, 0, 0.0f, 0.0f);
    }
    if (eManeuverState == CombatController::ACQUIRE && (CombatController*)pAttacker->GetCurrentAIProcess()->GetRunOncePackage() != this)
        pAttacker->GetCurrentAIProcess()->SetRunOncePackage(0);
    SetStrategy(CombatController::YIELD);
    SetManeuverState(ENGAGE);
    HandleYield();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006210D0 XB1.2.1 0x823B1D08 PC1.2 0x00620E50 PC1.1 0x00610670 PC1.0 0x00610800 XB1.0 ?.
void CombatController::ForceFlee(Actor* apFleeFrom, bool abSwimFlee)
{
    if (!abSwimFlee)
    {
        ClearTargetList();
        AddTarget(apFleeFrom, 0, 0, 0.0f, 0.0f);
    }
    if (eManeuverState == CombatController::ACQUIRE && (CombatController*)pAttacker->GetCurrentAIProcess()->GetRunOncePackage() != this)
        pAttacker->GetCurrentAIProcess()->SetRunOncePackage(0);
    SetStrategy(abSwimFlee ? CombatController::SWIM_FLEE : CombatController::FLEE);
    SetManeuverState(ENGAGE);
    CombatController::HandleFlee();
}

// Spreads the circling angles of the allies fighting the same target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006141B0 XB1.2.1 0x823B9668 PC1.2 0x00613E70 PC1.1 0x00604EF0 PC1.0 0x00604FC0 XB1.0 ?.
float CombatController::CalcCombatPosition()
{
    BSSimpleList<Actor*>* pList = &CurrentAllies;
    if (!pList || pList->IsEmpty())
        return 0.0f;
    float fStep = 360.0f / (SInt32)pList->ItemsInList();
    if (fCombatPosition < 0.0f)
    {
        float fAngle = 0.0f;
        BSSimpleList<Actor*>* pNode = pList;
        do
        {
            if (!pNode->GetItem())
                break;
            Actor* pActor = (Actor*)pNode->m_item;
            pNode = pNode->m_pkNext;
            CombatController* pController = pActor->GetCombatController();
            if (pController && pController->GetTarget() == GetTarget())
            {
                SInt32 uiState = pController->eCurrentStrategy;
                if (uiState == 0 || uiState == 1 || uiState == 3)
                {
                    fAngle += fStep;
                    pController->fCombatPosition = fAngle * 0.017453292f;
                }
            }
        } while (pNode);
    }
    return 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006171F0 XB1.2.1 0x823B8828 PC1.2 0x00616F70 PC1.1 0x006047E0 PC1.0 0x006048B0 XB1.0 ?.
void CombatController::CheckDiseaseTransfer(Actor* apTarget)
{
    if (pDiseaseMagic && apTarget && apTarget->IsPc())
    {
        float ftransferChance = MagicFormulas::CalcDiseaseTransferChance(apTarget->GetActorValue(ActorValue::RESIST_DISEASE));
        int idieRoll = Random() % 100;
        if (!(ftransferChance < idieRoll) && !((MagicTarget*)apTarget)->IsSpellTarget(pDiseaseMagic->pMagicItem)
            && apTarget->AddSpell(dynamic_cast<SpellItem*>(pDiseaseMagic->pMagicItem)) && apTarget->IsPc())
        {
            pPlayer->IncMiscStat(PlayerCharacter::MSL_DISEASES_CONTRACTED, 1);
            char szBuffer[0x100];
            sprintf(szBuffer, "%s %s", sContractedDisease.uValue.str, pDiseaseMagic->pMagicItem->GetFullName());
            Interface::ShowText(szBuffer, 0, 1, 3.0f);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00617340 XB1.2.1 0x823B8E50 PC1.2 0x006170C0 PC1.1 0x00607D20 PC1.0 0x00607EB0 XB1.0 ?.
bool CombatController::CastCombatMagic(CombatMagicItem* apMagicItem, MagicTarget* apTarget)
{
    bool bcast = false;
    switch (apMagicItem->pMagicItem->GetSpellType())
    {
    case MagicSystem::POTION:
    {
        AlchemyItem* ppotion = dynamic_cast<AlchemyItem*>(apMagicItem->pMagicItem);
        if (ppotion->IsLoaded())
        {
            pAttacker->DrinkPotion(ppotion, 0, true);
            bcast = true;
            break;
        }
        if (!ppotion->IsLoading())
            ppotion->Preload(0);
        return bcast;
    }
    case MagicSystem::ENCHANTMENT:
    {
        if (!apMagicItem->pEnchantedItem)
            return false;
        TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>((TESBoundObject*)apMagicItem->pEnchantedItem->GetContainerObject());
        if (!pbook || !pbook->GetFormEnchanting())
            return false;
        if (!pbook->GetFormEnchanting()->IsLoaded())
        {
            if (!pbook->GetFormEnchanting()->IsLoading())
                pbook->GetFormEnchanting()->Preload(0);
            return bcast;
        }
        if (FireInTheHole(apMagicItem))
            return false;
        pAttacker->CastScroll(pbook, apTarget);
        bcast = true;
        break;
    }
    case MagicSystem::SPELL:
    case MagicSystem::POWER:
    case MagicSystem::LESSER_POWER:
    {
        if (!((MagicItem*)apMagicItem->pMagicItem)->IsLoaded())
        {
            if (!((MagicItem*)apMagicItem->pMagicItem)->IsLoading())
                ((MagicItem*)apMagicItem->pMagicItem)->Preload(0);
            return bcast;
        }
        if (pAttacker->GetCurrentSpell())
            return false;
        if (!ShouldCastHostile(apMagicItem, false, false))
            return false;
        if (FireInTheHole(apMagicItem))
            return false;
        bcast = pAttacker->CastSpell(apMagicItem->pMagicItem, (MagicTarget*)apTarget, 0);
        if (!bcast)
            return false;
        break;
    }
    default:
        return false;
    }
    bLastSpellRestore = apMagicItem == pRestoreMagic;
    if (bShowVerboseMessages)
    {
        Actor* ptargetActor = dynamic_cast<Actor*>(apTarget);
        const char* pTargetName = ptargetActor ? ptargetActor->GetFullName() : "Self";
        Interface::PrintLine("%.20s casts %s at %.20s", pAttacker->GetFullName(), apMagicItem->pMagicItem->GetFullName(), pTargetName);
    }
    return bcast;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00614190 XB1.2.1 0x823B9640 PC1.2 0x00613E50 PC1.1 0x006029A0 PC1.0 0x00602A40 XB1.0 ?.
SInt32 CombatController::TargetListCompareFn(CombatTarget* apCompare1, CombatTarget* apCompare2)
{
    if ((SInt32)apCompare1->GetPriority() > (SInt32)apCompare2->GetPriority())
        return -1;
    return (SInt32)apCompare1->GetPriority() < (SInt32)apCompare2->GetPriority();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00628E90 XB1.2.1 ? PC1.2 0x00628C50 PC1.1 0x00616CA0 PC1.0 0x00616E50 XB1.0 ?.
float CombatController::GetClampedCombatPosition()
{
    return fCombatPosition < 0.0f ? 0.0f : fCombatPosition;
}

// Highest disposition of the controller's targets toward an actor; 100 for the actor itself.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006144D0 XB1.2.1 0x823BB128 PC1.2 0x00614190 PC1.1 0x00605140 PC1.0 0x00605210 XB1.0 ?.
SInt32 CombatController::GetHighestDispositionToTargets(Actor* apActor, Actor*& ptargetactor)
{
    if (!apActor)
        return 0;
    SInt32 idisp = 0;
    for (BSSimpleList<CombatTarget*>* plist = pTargetList; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        Actor* pcombattarget = plist->m_item->pTargetActor;
        SInt32 idisptemp = 0;
        if (pcombattarget == apActor)
            idisptemp = 100;
        else if (apActor->ShouldHelpInAFight(pcombattarget))
            idisptemp = apActor->GetDisposition(pcombattarget);
        if (idisptemp > idisp)
        {
            idisp = idisptemp;
            ptargetactor = pcombattarget;
        }
    }
    return idisp;
}

// GLOBAL PC1.2.1 0x00B372E8 XB1.2.1 0x82A722B4 PC1.2 0x00B372E8 PC1.1 0x00AF60E0 PC1.0 0x00ADD268 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIMagicTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00619810 XB1.2.1 0x823B1A70 PC1.2 0x00619590 PC1.1 0x0060A520 PC1.0 0x0060A6B0 XB1.0 ?.
void CombatController::HandleRestore()
{
    if (eCurrentStrategy != CombatController::RESTORE)
        return;
    bool bAttacking = TESAnimGroup::IsAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_LEFT_ARM));
    if (pRestoreMagic)
    {
        if (MagicTimer.Check(fTimer, 0) && !bAttacking && CastCombatMagic(pRestoreMagic, 0))
        {
            float fTime = fTimer;
            float fDuration = *fAIMagicTimer.GetFloatPtr();
            MagicTimer.Reset(fTime, fDuration, -1.0f);
            if (pCounterEffectMagic && pCounterEffectMagic == pRestoreMagic)
                pCounterEffectMagic = 0;
            pRestoreMagic = 0;
        }
    }
    else if (!bAttacking && !pAttacker->GetCurrentSpell())
    {
        if (this->eCurrentStrategy != CombatController::NONE)
            fCurrentAttackReach = -1.0f;
        eCurrentStrategy = CombatController::NONE;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00620C30 XB1.2.1 0x823AB478 PC1.2 0x006209B0 PC1.1 0x0060F740 PC1.0 0x0060F8D0 XB1.0 ?.
void CombatController::HandleAttack()
{
    if (eCombatState)
        return;
    bool bmidAttack;
    if (IsMagicStrategy(eCurrentStrategy))
        bmidAttack = pAttacker->GetCurrentSpell() != 0;
    else
        bmidAttack = TESAnimGroup::IsAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    if (IsMagicStrategy(eCurrentStrategy) && !IsRangeStrategy(eCurrentStrategy))
    {
        if (bmidAttack)
            return;
        SetCombatState(DONE);
        return;
    }
    if (IsMeleeStrategy(eCurrentStrategy))
    {
        if (bmidAttack)
        {
            if (pAttacker->GetAnimation()->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH)
            {
                SetCombatState(DONE);
                MeleeDecision(0);
            }
            return;
        }
        SetCombatState(DONE);
        return;
    }
    if (IsRangeStrategy(eCurrentStrategy))
    {
        if (bmidAttack)
        {
            if (pAttacker->GetCurrentAIProcess()->IsCurrentWeaponBow())
            {
                if (pAttacker->GetAnimation()->GetGroupAction(AGS_RIGHT_ARM) != AGA_ATTACK_SWITCH)
                    return;
                if (pAttacker->IsOverEncumbered())
                    return;
                SInt32 iholdChance = GetTarget() ? (GetTarget()->IsMoving() ? 5 : 50) : 0;
                bool bShoot = bShootNow ? !bAlliesBlockTarget : false;
#ifdef VIBLIVION
                if (!bShoot && !DecisionDue(this, DECIDE_SHOOT, fTimer))   // still aiming: no roll this frame
                {
                    pAttacker->GetAnimation()->SkipUpdate(AGS_RIGHT_ARM);
                    return;
                }
#endif
                if (!bShoot && (Random() % 100 >= iholdChance || bAlliesBlockTarget || !bTargetLineOfSight))
                {
                    pAttacker->GetAnimation()->SkipUpdate(AGS_RIGHT_ARM);
                    return;
                }
                bShootNow = 0;
            }
            float fdeltaX = 0.0f;
            Actor* pActor = pAttacker;
            GetAngleToTarget(pActor, GetTarget(), fdeltaX, (ACTOR_SEGMENT_INVIEW)eTargetSegmentInView);
            pActor = pAttacker;
            pActor->SetLooking(pActor->GetAngleX() + fdeltaX);
        }
        else
        {
            SetCombatState(DONE);
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0061CC00 XB1.2.1 0x823AE860 PC1.2 0x0061C980 PC1.1 0x0060D9F0 PC1.0 0x0060DB80 XB1.0 ?.
void CombatController::HandleStandoff()
{
    if (eManeuverState != CombatController::STANDOFF && eManeuverState != CombatController::STANDOFF_BACKUP)
        return;
    bool btimerExpired = fTimer - ManeuverTimer.fStartTime > ManeuverTimer.fTargetTime;
    Actor* pattacker = pAttacker;
    if (this->eManeuverState == CombatController::STANDOFF_BACKUP)
    {
        if (!(GetFacingTargetDistance() >= fStandoffDistance))
        {
            if (!Main::GetSceneIsComplex())
            {
                if ((MovementRestrictions.Location - pAttacker->GetLocationOnReference()).SqrLength() >= fAIUpdateMovementRestrictionsDistance.uValue.f * fAIUpdateMovementRestrictionsDistance.uValue.f)
                    CheckResetMovementRestrictions();
            }
            if (!btimerExpired && CanMove(2))
                return;
            if (!CanMove(2))
                pattacker->GetCombatController()->StopMoving();
            float fmoveCycleDuration = ManeuverTimer.fMinimumTime;
            if (!(fmoveCycleDuration <= pAttacker->GetAnimGroupDuration(ANIM_GROUP_FAST_FORWARD)))
            {
                ManeuverTimer.Reset(fTimer, fmoveCycleDuration, -1.0f);
                SetManeuverState(STANDOFF);
                return;
            }
        }
    }
    else
    {
        btimerExpired = btimerExpired ? true : pattacker->GetCurrentAIProcess()->ProcessStandOff(pattacker, fStandoffDistance, 0x201);
        {
            TESPackage* pcurrpack = pattacker->GetCurrentAIProcess()->GetPackageThatIsRunning();
            if ((pcurrpack ? pcurrpack->GetPackType() : PTYPE_NONE) != PTYPE_COMBAT)
                return;
        }
        if (!btimerExpired && !pattacker->GetCurrentAIProcess()->GetCurrentMovementComplete())
            return;
    }
    if (!pattacker->GetCombatController())
        return;
    pattacker->GetCombatController()->SetProcedure(PROCEDURE_COMBAT);
    pattacker->GetCombatController()->StopMoving();
    pattacker->GetCombatController()->SetManeuverState(ENGAGE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00616980 XB1.2.1 0x823B6C98 PC1.2 0x00616700 PC1.1 0x00607650 PC1.0 0x006077E0 XB1.0 ?.
CombatMagicItem* CombatController::ChooseOffensiveSpell(float& afScore, CombatController::Strategy aeStrategy, bool abNoArea)
{
    CombatMagicItem* presult = 0;
    bool bshouldntCastCurrentMagic = false;
    CombatMagicItem* pcurrentMagic = 0;
    if (pRangedMagic && aeStrategy == CombatController::RANGED_MAGIC)
    {
        if (ShouldCastHostile(pRangedMagic, abNoArea, 1))
        {
            afScore = CombatFormulas::ChooseRangedMagic(pAttacker->GetSpellCost(pRangedMagic->pMagicItem));
            return pRangedMagic;
        }
        pcurrentMagic = pRangedMagic;
        bshouldntCastCurrentMagic = true;
    }
    BSSimpleList<CombatMagicItem*>* plist;
    if (pMeleeMagic && aeStrategy == CombatController::MELEE_MAGIC)
    {
        if (ShouldCastHostile(pMeleeMagic, abNoArea, 1))
        {
            afScore = CombatFormulas::ChooseMeleeMagic(pAttacker->GetSpellCost(pMeleeMagic->pMagicItem));
            return pMeleeMagic;
        }
        pcurrentMagic = pMeleeMagic;
        bshouldntCastCurrentMagic = true;
        plist = pMeleeMagicItems;
    }
    else if (aeStrategy == CombatController::RANGED_MAGIC)
        plist = pRangeMagicItems;
    else if (aeStrategy == CombatController::MELEE_MAGIC)
        plist = this->pMeleeMagicItems;
    else
        return presult;
    if (plist)
    {
        SInt32 iCount = plist->ItemsInList();
        if (iCount == 1)
        {
            presult = plist->m_item;
        }
        else
        {
            if (!iCount)
                return presult;
            SInt32 itryRandom = Random() % (iCount * 2);
            if (itryRandom < iCount)
            {
                if (!itryRandom)
                {
                    presult = ShouldCastHostile(plist->m_item, abNoArea, 1) ? plist->m_item : 0;
                }
                else
                {
                    BSSimpleList<CombatMagicItem*>* pmagicList = plist;
                    for (SInt32 i = 0; i < itryRandom && pmagicList; i++)
                        pmagicList = pmagicList->m_pkNext;
                    if (pmagicList && ShouldCastHostile(pmagicList->m_item, abNoArea, 1))
                        presult = pmagicList->m_item;
                }
            }
            if (!presult)
            {
                BSSimpleList<CombatMagicItem*>* pmagicList = plist;
                while (pmagicList)
                {
                    if (!pmagicList->m_item || ShouldCastHostile(pmagicList->m_item, abNoArea, 1))
                        break;
                    pmagicList = pmagicList->m_pkNext;
                }
                presult = pmagicList ? pmagicList->m_item : 0;
                if (!presult)
                    return presult;
            }
        }
        if (presult == pcurrentMagic && bshouldntCastCurrentMagic)
            presult = 0;
        if (presult)
        {
            float fCost = pAttacker->GetSpellCost(presult->pMagicItem);
            if (aeStrategy == CombatController::RANGED_MAGIC)
                afScore = CombatFormulas::ChooseRangedMagic(fCost);
            else
                afScore = CombatFormulas::ChooseMeleeMagic(fCost);
            if (presult->pMagicItem && !presult->pMagicItem->IsLoadingOrLoaded())
                presult->pMagicItem->Preload(0);
        }
    }
    return presult;
}

extern SettingT<GameSettingCollection> fAIFleeSuccessTimeout;

// Starts or continues fleeing from the target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00620E80 XB1.2.1 0x823B0C78 PC1.2 0x00620C00 PC1.1 0x006103D0 PC1.0 0x00610560 XB1.0 ?.
void CombatController::HandleFlee()
{
    BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
    if (eManeuverState != CombatController::RUN_AWAY)
    {
        if (pAttacker->IsOverEncumbered())
        {
            bForceCombat = 1;
            if (eCurrentStrategy != CombatController::NONE)
                fCurrentAttackReach = -1.0f;
            this->eCurrentStrategy = CombatController::NONE;
            StopMoving();
            if (IsRangeStrategy(GetStrategy()))
            {
                StartRangedAlert();
                return;
            }
            StartMeleeAlert();
            return;
        }
        Actor* plocalAttacker = pAttacker;
        cFleeHitCount = 0;
        SetManeuverState(RUN_AWAY);
        Actor* pVoc = pAttacker;
        pVoc->CombatVocalization(GetTarget(), 2, 0);
        Actor* pFleer = pAttacker;
        pFleer->InitiateFlee(GetTarget(), 1, 1, 0, 0);
        if (!plocalAttacker->IsInCombat(1))
            return;
        FleePackage* ppack = dynamic_cast<FleePackage*>(pAttacker->GetCurrentPackage());
        if (ppack)
        {
            BSSimpleList<CombatTarget*>* plist = pTargetList;
            while (plist && (!plist->IsEmpty()))
            {
                ppack->AddPursuingActor(plist->m_item->pTargetActor);
                plist = plist->m_pkNext;
            }
        }
        if (!pAttacker->IsCreature())
            pAttacker->SetWantWeaponDrawn(0);
    }
    if (pAttacker->GetBlocked())
        pAttacker->SetBlock(0);
    if (eCurrentStrategy == CombatController::SWIM_FLEE && !pAttacker->IsSwimming())
    {
        if (dynamic_cast<FleePackage*>(pAttacker->GetCurrentPackage()))
            pAttacker->GetCurrentAIProcess()->SetRunOncePackage(0);
        if (eCurrentStrategy != CombatController::NONE)
            this->fCurrentAttackReach = -1.0f;
        eCurrentStrategy = CombatController::NONE;
        SetManeuverState(ENGAGE);
    }
    if (pprocess->GetPackageThatIsRunning() == this)
    {
        bForceCombat = 1;
        if (eCurrentStrategy != CombatController::NONE)
            this->fCurrentAttackReach = -1.0f;
        eCurrentStrategy = CombatController::NONE;
        StartAdvance();
        return;
    }
    FleePackage* ppack = dynamic_cast<FleePackage*>(pAttacker->GetCurrentPackage());
    if (!ppack)
        return;
    if (!(ppack->GetFleeTimer() >= fAIFleeSuccessTimeout.uValue.f))
        return;
    pAttacker->GetCurrentAIProcess()->SetRunOncePackage(0);
    pAttacker->StopCombat(0);
}

extern SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00619D40 XB1.2.1 0x823B5E80 PC1.2 0x00619AC0 PC1.1 0x0060B220 PC1.0 0x0060B3B0 XB1.0 ?.
void CombatController::RecalculateTargetPriority(Actor* apActor, bool abCantReachTarget, bool abSort)
{
    CombatTarget* ptarg = 0;
    for (BSSimpleList<CombatTarget*>* pNode = pTargetList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->IsEmpty())
            break;
        ptarg = pNode->m_item;
        if (ptarg->pTargetActor == apActor)
            break;
        ptarg = 0;
    }
    BaseProcess* pAttackerProcess = 0;
    BaseProcess* pTargetProcess = apActor->GetCurrentAIProcess();
    if (pTargetProcess)
    {
    pAttackerProcess = pAttacker->GetCurrentAIProcess();
    if (pTargetProcess->GetProcessLevel() == pAttackerProcess->GetProcessLevel())
    {
        bool bcanmove = true;
        if (!apActor->GetActorValue(ActorValue::SPEED))
            bcanmove = false;
        float fdistance = 0.0f;
        if (ptarg && !ptarg->bHighPriority)
        {
            switch (eCurrentStrategy)
            {
            case CombatController::HANDTOHAND:
            case CombatController::MELEE_WEAPON:
            case CombatController::MELEE_MAGIC:
                if (apActor == GetTarget())
                    fdistance = 100.0f;
                else
                    fdistance = pAttacker->GetDistanceFromReference(apActor, 0);
                break;
            case CombatController::RANGED_WEAPON:
            case CombatController::RANGED_MAGIC:
                if (pAttacker->LineOfSight(0, apActor, 1, 0, 0))
                    fdistance = pAttacker->GetDistanceFromReference(apActor, 0);
                else
                    fdistance = pAttacker->GetDistanceFromReference(apActor, 0) + 150.0f;
                break;
            }
            if (!bcanmove && fdistance > GetCurrentAttackReach())
            {
                ptarg->SetPriority(-1);
            }
            else
            {
                float fpriority = CombatFormulas::GetInitialTargetValue(apActor->GetBaseActorFloatValue(ActorValue::HEALTH), (float)apActor->GetActorValue(ActorValue::HEALTH),
                    (float)(SInt32)pAttacker->GetActorBase(0)->GetHealth(), ptarg->fDamageDone, fdistance);
                ptarg->iPriority = (SInt32)fpriority;
                if ((UInt8)abCantReachTarget)
                {
                    ptarg->bHighPriority = 0;
                    SInt32 iPriority = ptarg->GetPriority();
                    ptarg->SetPriority((SInt32)(iPriority * *fAICombatTargetUnreachablePriorityMult.GetFloatPtr()));
                }
            }
            if (GetTarget() == apActor)
            {
                BSSimpleList<TESObjectREFR*>* ptestlist = g_processManager.IsActorTargetingREFinPackage(apActor, PTYPE_COMBAT, 1);
                if (ptestlist)
                {
                    SInt32 iCount = ptestlist->CountItems();
                    ptestlist->RemoveAll();
                    delete ptestlist;
                    if (iCount > 2)
                    {
                        BSSimpleList<CombatTarget*>* pTargets = pTargetList;
                        if (((BSSimpleList<CombatTarget*>*)pTargets)->CountItems() > 1)
                        {
                            CombatTarget* pSecond = pTargets->m_pkNext->m_item;
                            SInt32 iSecond = pSecond->GetPriority();
                            if ((float)iSecond != -1.0f)
                                pSecond->iPriority += iCombatCurrentTargetBonus.uValue.i;
                        }
                    }
                }
            }
        }
    }
    else
    {
        ptarg->SetPriority((SInt32)ptarg->GetPriority() / 2);
    }
    }
    else
    {
        ptarg->SetPriority(0);
    }
    if ((UInt8)abSort)
        SortTargetPriorities();
}

extern SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle;

// Turns the actor toward the target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061FC30 XB1.2.1 0x823ABFB8 PC1.2 0x0061F9B0 PC1.1 0x0060D2D0 PC1.0 0x0060D460 XB1.0 ?.
void CombatController::FaceTarget()
{
    if (eManeuverState == CombatController::ACQUIRE || eCurrentStrategy == CombatController::FLEE || eCurrentStrategy == CombatController::SWIM_FLEE || eManeuverState == CombatController::RUN_AWAY || eManeuverState == CombatController::STANDOFF || eManeuverState == CombatController::REPOSITION)
    {
        CombatController::StopFaceTarget();
        return;
    }
    if (eManeuverState == CombatController::ADVANCE && eCombatState)
    {
        CombatController::StopFaceTarget();
        return;
    }
    if (!GetTarget() || IsTargetUndetectable())
    {
        CombatController::StopFaceTarget();
        return;
    }
    if (bTurning)
    {
        UpdateFaceTarget();
        return;
    }
    float fdeltaY;
    Actor* pActor = pAttacker;
    float fangledelta = GetAngleToTarget(pActor, GetTarget(), fdeltaY, (ACTOR_SEGMENT_INVIEW)eTargetSegmentInView);
    bool bmidAttack = TESAnimGroup::IsAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    bool bmidPowerAttack = TESAnimGroup::IsPowerAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    if (this->eManeuverState != CombatController::IDLE && this->eManeuverState != CombatController::ENGAGE && this->eCurrentStrategy != CombatController::POST_YIELD && (pAttacker->IsMoving() || bmidPowerAttack))
    {
        float fDegrees = fangledelta * 57.2957763671875f;
        fDegrees = (float)fabs(fDegrees);
        if (fDegrees >= *fAIFaceTargetAnimationAngle.GetFloatPtr() && !IsRangeStrategy((CombatController::Strategy)eCurrentStrategy) && !bmidAttack && !IsStandingOff())
        {
            bTurning = 1;
            return;
        }
        if (IsRangeStrategy((CombatController::Strategy)eCurrentStrategy))
        {
            float fAbs = (float)fabs(fangledelta);
            if (fAbs > 0.0f)
            {
                Actor* pSelf = pAttacker;
                pSelf->SetHeading(pSelf->GetHeading() + fangledelta);
                return;
            }
        }
        GetAttacker()->SetHeading(GetTarget());
        return;
    }
    if (IsRangeStrategy((CombatController::Strategy)eCurrentStrategy))
    {
        Actor* pSelf = pAttacker;
        pSelf->SetHeading(pSelf->GetHeading() + fangledelta);
        return;
    }
    float fDegrees = fangledelta * 57.2957763671875f;
    fDegrees = (float)fabs(fDegrees);
    if (fDegrees >= 10.0f)
        bTurning = 1;
}

extern SettingT<GameSettingCollection> fCombatMinEngageDistance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006218D0 XB1.2.1 0x823AF900 PC1.2 0x00621650 PC1.1 0x006101C0 PC1.0 0x00610350 XB1.0 ?.
void CombatController::HandleClose()
{
    if (eManeuverState != CombatController::CLOSE)
        return;
    UInt16 smoveMode = pAttacker->GetCurrentAIProcess()->GetMoveMode();
    if (!pAttacker->IsMoving())
    {
        SetManeuverState(ENGAGE);
        fLastDistance = -1.0f;
        bTimeUnchangingDistance = 0;
        return;
    }
    float fdistance = GetFacingTargetDistance();
    float freach = GetCurrentAttackReach();
    bool bdistanceChanging = !(this->fLastDistance > 0.0f) || fabs(fdistance - this->fLastDistance) > 3.0f;
    bool bdistanceUnchangedTooLong = false;
    if (!bdistanceChanging && pAttacker->IsMoving())
    {
        if (!this->bTimeUnchangingDistance)
        {
            this->bTimeUnchangingDistance = 1;
            CloseTimer.Reset(fTimer, 1.0f, -1.0f);
        }
        else if (fTimer - CloseTimer.fStartTime > CloseTimer.fTargetTime)
            bdistanceUnchangedTooLong = true;
    }
    if (smoveMode & 2)
    {
        if (fdistance < fCombatMinEngageDistance.uValue.f)
        {
            this->fLastDistance = fdistance;
            AttackDecision();
            return;
        }
        pAttacker->GetCurrentAIProcess()->SetMoveMode(2, false);
    }
    else
    {
        if (!this->bTimeUnchangingDistance && !(fTimer - CloseTimer.fStartTime > CloseTimer.fTargetTime))
            return;
        if (fdistance <= freach)
        {
            SetManeuverState(ENGAGE);
            this->fLastDistance = -1.0f;
            this->bTimeUnchangingDistance = 0;
            return;
        }
        bool bRange;
        if ((WithinAttackRange(fdistance, freach, 0) && !bdistanceUnchangedTooLong)
            || ((bRange = IsRangeStrategy((CombatController::Strategy)eCurrentStrategy)) != 0 && !eCombatState))
        {
            this->fLastDistance = fdistance;
            return;
        }
        this->fLastDistance = -1.0f;
        this->bTimeUnchangingDistance = 0;
        if (bRange)
        {
            if (!CanReachTarget())
            {
                StopMoving();
                StartRangedAlert();
            }
            else
                StartAdvance();
            return;
        }
        else if (!CanReachTarget() && pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::MELEE_ALERT_ALLOWED))
        {
            StopMoving();
            StartMeleeAlert();
            return;
        }
        StartAdvance();
        return;
    }
    SetManeuverState(ENGAGE);
    this->fLastDistance = -1.0f;
    this->bTimeUnchangingDistance = 0;
}

extern SettingT<GameSettingCollection> fArrowOptimalDistance;

// Optimal and maximum ranged distances from the weapon, the chosen spell and the combat style.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006142D0 XB1.2.1 0x823B9A20 PC1.2 0x00613F90 PC1.1 0x006029C0 PC1.0 0x00602A60 XB1.0 ?.
void CombatController::GetRangedDistances(float& afOptimalDistance, float& afMaximumDistance)
{
    afOptimalDistance = 1000.0f;
    afMaximumDistance = 2000.0f;
    float fmagicOpt = afOptimalDistance;
    float fmagicMax = afMaximumDistance;
    float fweaponOpt = afOptimalDistance;
    float fweaponMax = afMaximumDistance;
    BaseProcess* pProcess;
    if (eCurrentStrategy == CombatController::RANGED_WEAPON && pAttacker && (pProcess = pAttacker->GetCurrentAIProcess()) != 0 && pProcess->GetCurrentWeapon(1)
        && pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1)->GetContainerObject())
    {
        EnchantmentItem* pstaffEnchantment = (UInt8)GetCurrentWeapon()->GetWeaponType() == WEAPON_STAFF
            ? GetCurrentWeapon()->GetFormEnchanting() : 0;
        if (pstaffEnchantment)
        {
            EffectSetting* peffect = ((MagicItem*)pstaffEnchantment)->GetAVEffect((MagicSystem::Range)2);
            if (peffect)
                MagicSystem::GetProjectileDistance(peffect->GetProjectileType(), fweaponOpt, fweaponMax);
        }
        else
        {
            fweaponOpt = fArrowOptimalDistance.uValue.f;
            fweaponMax = fArrowMaxDistance.uValue.f;
        }
    }
    if (pRangedMagic && pRangedMagic->pMagicItem)
    {
        EffectSetting* peffect = pRangedMagic->pMagicItem->GetAVEffect((MagicSystem::Range)2);
        if (peffect)
            MagicSystem::GetProjectileDistance(peffect->GetProjectileType(), fmagicOpt, fmagicMax);
    }
    else
    {
        fmagicOpt = fweaponOpt;
        fmagicMax = fweaponMax;
    }
    float fOptimalMult = pAttacker->GetCombatStyle()->GetOptimalRangeMult();
    float fmaxMult = pAttacker->GetCombatStyle()->GetMaximumRangeMult();
    float fOptimal = fweaponOpt < fmagicOpt ? fweaponOpt : fmagicOpt;
    float foptMult = fOptimalMult == 0.0f ? 1.0f : fOptimalMult;
    afOptimalDistance = foptMult * fOptimal;
    float fMax = fweaponMax < fmagicMax ? fweaponMax : fmagicMax;
    float fMult = fmaxMult == 0.0f ? 1.0f : fmaxMult;
    afMaximumDistance = fMult * fMax;
}

// Plays a combat line or creature sound for the actor into the given sound handle slot.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00616530 XB1.2.1 0x823B6500 PC1.2 0x006162B0 PC1.1 0x0060B470 PC1.0 0x0060B600 XB1.0 ?.
void SpeakCombatTopic(TESGameSoundHandle** appHandle, Actor* apActor, Actor* apTarget, UInt32 aiDialogueTopic, bool abInterrupt)
{
    if (!appHandle)
        return;
    if (CombatController::GetCombatantCount() > iMaxHiPerfPCTargetCount.uValue.i && apActor && !(apTarget && apTarget->IsPc()))
    {
        float* pPlayerPos = ((float*)&pPlayer->GetLocationOnReference());
        float* pPos = ((float*)&apActor->GetLocationOnReference());
        NiPoint3 kDelta(pPos[0] - pPlayerPos[0], pPos[1] - pPlayerPos[1], pPos[2] - pPlayerPos[2]);
        float fLenSq = kDelta.SqrLength();
        if (fLenSq > fLowPerfCombatantVoiceDistance.uValue.f * fLowPerfCombatantVoiceDistance.uValue.f)
            return;
    }
    TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, aiDialogueTopic);
    if (!pTopic)
        return;
    if (*appHandle)
    {
        if ((*appHandle)->IsPlaying() && !abInterrupt)
            return;
        TESGameSoundHandle* pHandle = *appHandle;
        if (pHandle == apActor->GetCurrentAIProcess()->GetSoundHandle(ACTOR_SOUND_HANDLE_VOICE))
            apActor->GetCurrentAIProcess()->StopSoundHandle(ACTOR_SOUND_HANDLE_VOICE);
        else if (!pHandle->IsValid())
        {
            if (*appHandle)
                delete *appHandle;
            *appHandle = 0;
        }
    }
    if (apActor->IsCreature())
    {
        TESCreature* pCreature = dynamic_cast<TESCreature*>(apActor->GetObjectReference());
        UInt32 uiType;
        switch (aiDialogueTopic)
        {
        case 1:
            uiType = (apActor->IsDead(false) || apActor->IsDying()) ? 8 : 7;
            break;
        case 2:
        case 5:
            uiType = 7;
            break;
        default:
            return;
        }
        const char* pSound = pCreature->PickCreatureSoundFile((CREATURE_SOUND_TYPE)uiType);
        if (!pSound)
            return;
        BSStringT<char> kSound(pSound);
        apActor->SpeakSoundFunction(kSound.m_data, *appHandle, DE_NEUTRAL, 0, 0, 0, 0, 0, 0);
        return;
    }
    DialogueItem* pItem = pTopic->CreateDialogueItem(apActor, apTarget, pTopic, 0);
    if (!pItem)
        return;
    if (pItem->FirstResponse())
    {
        DialogueResponse* pResponse = pItem->GetCurrentResponse();
        if (pResponse)
        {
            apActor->SpeakSoundFunction(pResponse->GetVoice().String(), *appHandle, pResponse->GetEmotion(),
                pResponse->GetEmotionValue(), pResponse->GetText().Length(), 0, 0, 0, 0);
            pItem->RunResult();
        }
    }
    delete pItem;
}

extern SettingT<GameSettingCollection> fMagicProjectileBaseSpeed;

// Aim angles towards the target for the actor's projectile, or the plain heading offset.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061DDF0 XB1.2.1 0x823B36E0 PC1.2 0x0061DB70 PC1.1 0x0060A6B0 PC1.0 0x0060A840 XB1.0 ?.
float CombatController::GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX, ACTOR_SEGMENT_INVIEW aeTargetSegmentInView)
{
    afDeltaX = 0.0f;
    if (!apAttacker || !apTarget || !apAttacker->GetCombatController())
        return 0.0f;
    bool bSpell = false;
    float fangledelta;
    bool buseLeadingAngle = false;
    float fspeed;
    float fgravity;
    ItemChange* pammoItem = apAttacker->GetCurrentAIProcess()->GetCurrentAmmo(true);
    ItemChange* pstaffItem = apAttacker->GetCurrentAIProcess()->IsCurrentWeaponStaff() ? apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true) : 0;
    if (apAttacker->GetCombatController()->IsRangeStrategy(apAttacker->GetCombatController()->eCurrentStrategy))
    {
        fspeed = 0.0f;
        fgravity = 0.0f;
        buseLeadingAngle = true;
        if (apAttacker->GetCombatController()->eCurrentStrategy == CombatController::RANGED_MAGIC)
        {
            CombatMagicItem* prangedMagic = apAttacker->GetCombatController()->pRangedMagic;
            EffectSetting* ptargetEffect = 0;
            if (prangedMagic)
                ptargetEffect = prangedMagic->pMagicItem->GetAVEffect((MagicSystem::Range)2);
            if (ptargetEffect)
                fgravity = ptargetEffect->GetProjectileSpeed();
            else
                fgravity = 1.0f;
            fspeed = fgravity * *fMagicProjectileBaseSpeed.GetFloatPtr();
            bSpell = true;
            fgravity = 0.0f;
        }
        if (pstaffItem && pstaffItem->GetContainerObject())
        {
            TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(pstaffItem->GetContainerObject());
            EnchantmentItem* penchantment = penchantable ? penchantable->GetFormEnchanting() : 0;
            EffectSetting* ptargetEffect = 0;
            if (penchantment)
                ptargetEffect = ((MagicItem*)penchantment)->GetAVEffect((MagicSystem::Range)2);
            if (ptargetEffect)
                fgravity = ptargetEffect->GetProjectileSpeed();
            else
                fgravity = 1.0f;
            fspeed = fgravity * *fMagicProjectileBaseSpeed.GetFloatPtr();
            fgravity = 0.0f;
        }
        else if (pammoItem && pammoItem->pContainerObj)
        {
            TESAmmo* pammo = dynamic_cast<TESAmmo*>(pammoItem->GetContainerObject());
            fgravity = pammo ? pammo->data.fSpeed : 1.0f;
            fspeed = *fArrowSpeedMult.GetFloatPtr() * fgravity;
            fgravity = ArrowProjectile::GetGravity(apAttacker);
        }
        else if (!bSpell)
            buseLeadingAngle = false;
    }
    if (buseLeadingAngle)
    {
        NiPoint3 delta = GetAngleToProjectedTarget(apAttacker, apTarget, fspeed, fgravity, aeTargetSegmentInView);
        fangledelta = delta.z;
        afDeltaX = delta.x;
    }
    else
    {
        NiPoint3 movedir = apTarget->GetLocationOnReference() - apAttacker->GetLocationOnReference();
        movedir.Unitize();
        float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
        fangledelta = ftargetangle - apAttacker->GetHeading();
        if (fangledelta != 0.0f)
        {
            if (fangledelta < 0.0f)
            {
                if (fangledelta <= -3.1415927410125732f)
                    fangledelta = (float)(fangledelta + 6.2831854820251465f);
            }
            else if (fangledelta > 3.1415927410125732f)
                fangledelta = (float)(6.2831854820251465f - fangledelta);
        }
    }
    return fangledelta;
}

// Heap copy of a path grid point position kept in pOnStationCoordinates.
// Type location src: inferred.
struct CombatRepositionPoint : public NiPoint3
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CombatRepositionPoint(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
};

// Collects the reachable path grid points around the actor and starts the reposition maneuver.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061C6E0 XB1.2.1 0x823AD7F8 PC1.2 0x0061C460 PC1.1 0x0060D4E0 PC1.0 0x0060D670 XB1.0 ?.
bool CombatController::StartOnStation()
{
    bool bAttackerIsPaired = false;
    if (bCanBeOnStation)
    {
    if (!pOnStationCoordinates)
    {
        TESPathGridPoint* pclosestPoint = AStarGrid::GetLowestCostLoadedPoint(pAttacker->GetLocationOnReference(), pAttacker, true, 0);
        if (pclosestPoint)
        {
            Actor* pActor = pAttacker;
            const NiPoint3* pcoord = &pclosestPoint->GetCoord();
            if ((pActor->GetLocationOnReference() - *pcoord).Length() <= 1000.0f)
            {
            Actor* pStationActor = pAttacker;
            if (PathHigh::CheckPathPointReachableFast(pStationActor, pStationActor->GetLocationOnReference(), pclosestPoint->GetCoord()))
            {
                BSSimpleList<TESPathGridPoint*>* plist = new BSSimpleList<TESPathGridPoint*>;
                pclosestPoint->GetConnectedPoints(1000.0f, plist);
                if (plist)
                {
                    if (!plist->IsEmpty())
                        pOnStationCoordinates = new BSSimpleList<NiPoint3*>;
                    for (BSSimpleList<TESPathGridPoint*>* pconnections = plist; pconnections && !pconnections->IsEmpty(); pconnections = pconnections->m_pkNext)
                    {
                        if (pconnections->GetItem() && !pconnections->GetItem()->IsDisabled())
                        {
                            NiPoint3* pCopy = new CombatRepositionPoint(pconnections->GetItem()->GetCoord().x, pconnections->GetItem()->GetCoord().y, pconnections->GetItem()->GetCoord().z);
                            pOnStationCoordinates->AddHead(pCopy);
                        }
                    }
                    plist->RemoveAll();
                    delete plist;
                }
            }
            }
        }
        if (!pOnStationCoordinates && !pAttacker->SwimsOnly())
        {
            bCanBeOnStation = 0;
            return bAttackerIsPaired;
        }
    }
    StopMoving();
    Maneuver eManeuver = ON_STATION;
    SetManeuverState(eManeuver);
    float fDuration = pAttacker->SwimsOnly() ? 5.0f : 3.0f;
    ManeuverTimer.Reset(fTimer, fDuration, -1.0f);
    bAttackerIsPaired = true;
    }
    return bAttackerIsPaired;
}

extern SettingT<GameSettingCollection> iAICombatMinDetection;

// Name src: inferred.
// FUNCTION PC1.2.1 0x006231E0 XB1.2.1 0x823AE228 PC1.2 0x00622F60 PC1.1 0x00611E50 PC1.0 0x00611FE0 XB1.0 ?.
void CombatController::HandleReposition()
{
    if (eManeuverState != CombatController::REPOSITION)
        return;
    if (!pRepositionCoordinate)
    {
        StartAlert();
        return;
    }
    Actor* pattacker = pAttacker;
    BaseProcess* pprocess = pattacker->GetCurrentAIProcess();
    if (AdvanceTimer.Check(fTimer, 0) && (pprocess->GetMoveMode() & 0x100))
        pprocess->SetMoveMode(0x201, true);
    if (!pattacker->IsMoving())
    {
        pAttacker->GetCurrentAIProcess()->SetMoveMode(0x101, true);
        float fDuration = pAttacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)ANIM_GROUP_MOVE_FORWARD) > 0.5f ? pAttacker->GetAnimGroupDuration(ANIM_GROUP_MOVE_FORWARD) : 0.5f;
        AdvanceTimer.Reset(fTimer, fDuration, -1.0f);
    }
    pprocess->MoveActorTowardsGoal(pattacker, *pRepositionCoordinate, pattacker->GetParentCell(), pattacker->GetWorldSpace(), -1.0f);
    bool bpathingFailed = false;
    if (pprocess->GetPathSystem() && ((PathLow*)pprocess->GetPathSystem())->GetPathingFailed())
        bpathingFailed = true;
    pprocess = pattacker->GetCurrentAIProcess();
    PTYPE ecurrentPackage = (PTYPE)-1;
    TESPackage* pcurrpack = pprocess->GetPackageThatIsRunning();
    if (pcurrpack)
        ecurrentPackage = (PTYPE)(SInt8)pcurrpack->GetPackType();
    CombatController* pcontroller = pattacker->GetCombatController();
    if (ecurrentPackage != 12)
    {
        if (!pprocess->GetCurrentMovementComplete())
            pcontroller->SetProcedure(PROCEDURE_COMBAT);
        return;
    }
    {
        NiPoint3* pGoal = pcontroller->pRepositionCoordinate;
        float* pPos = ((float*)&pattacker->GetLocationOnReference());
        NiPoint3 kDiff;
        kDiff.x = pPos[0] - pGoal->x;
        kDiff.y = pPos[1] - pGoal->y;
        kDiff.z = pPos[2] - pGoal->z;
        if (bpathingFailed || kDiff.Length() <= 32.0f)
        {
            pcontroller->SetProcedure(PROCEDURE_COMBAT);
            pcontroller->StartOnStation();
            pcontroller->pRepositionCoordinate = 0;
            return;
        }
    }
    if (IsRangeStrategy((CombatController::Strategy)pcontroller->eCurrentStrategy) && pcontroller->CheckSwitchRangeMelee())
    {
        pcontroller->SetProcedure(PROCEDURE_COMBAT);
        pcontroller->SetManeuverState(ENGAGE);
    }
    if (pattacker->GetBlocked())
        pattacker->SetBlock(0);
    if (pcontroller->CanReachTarget() && pcontroller->iLastDetectionLevel >= iAICombatMinDetection.uValue.i)
    {
        pcontroller->SetProcedure(PROCEDURE_COMBAT);
        pcontroller->SetManeuverState(ENGAGE);
    }
}

extern SettingT<GameSettingCollection> iAIFleeMaxHitCount;

// Reacts to being hit by an attacker: picks it up as a target and updates flee/yield state.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00624C90 XB1.2.1 0x823B2120 PC1.2 0x00624A10 PC1.1 0x00613840 PC1.0 0x006139D0 XB1.0 ?.
void CombatController::TakeHit(Actor* apAttacker, ActiveEffect* apEffect)
{
    if (!bFirstUpdate)
    {
        FirstUpdate();
        this->bFirstUpdate = 1;
    }
    if (apAttacker != GetTarget() && apAttacker != pAttacker)
    {
        Actor* pActor = pAttacker;
        if (!IsActoraCombatTarget(apAttacker))
        {
            SInt32 icombatLevel = AiFormulas::WantsEngageCombat(pActor->GetDisposition(apAttacker), 100, pActor->GetActorValue(ActorValue::AGGRESSION),
                pActor->GetDistanceFromReference(apAttacker, false), true, pActor->IsCreature(), false, 100);
            if (icombatLevel < 0)
                icombatLevel = 0;
            bool bWants = icombatLevel > 0;
            bool bAdd;
            if (pAttacker->IsCreature() && apAttacker->IsCreature())
                bAdd = apAttacker->GetOwner() && apAttacker->GetOwner() != GetAttacker()->GetOwner();
            else
                bAdd = bWants;
            if (bAdd)
            {
                SInt32 ipriority = (SInt32)apAttacker->GetCurrentAIProcess()->GetPotentialThreatDamage(apAttacker, pAttacker);
                AddTarget(apAttacker, ipriority, 0, 0.0f, 0.0f);
            }
        }
        else
            RecalculateTargetPriority(apAttacker, !CanReachTarget(), 1);
    }
    if (apEffect)
        CheckCounterEffects(apEffect);
    if (!pCounterEffectMagic)
        CheckWantRestore();
    UInt32 eManeuver = eManeuverState;
    if (eManeuver == 8)
    {
        if ((SInt8)++cFleeHitCount <= iAIFleeMaxHitCount.uValue.i)
            return;
        BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
        bForceCombat = 1;
        if (pprocess->GetRunOncePackage() && ((TESPackage*)pprocess->GetRunOncePackage())->GetPackType() != 12)
            pprocess->SetRunOncePackage(0);
    }
    else
    {
        UInt32 eState = eCurrentStrategy;
        if (eState == 6 || eState == 5)
        {
            pAttacker->ModifyDispositionTowardActor(apAttacker, fCrimeDispAttack.uValue.f);
            if (this->eCurrentStrategy == CombatController::POST_YIELD && (SInt8)cYieldHitCount > iAIYieldMaxHitCount.uValue.i)
            {
                CombatController::Strategy enewStrategy = SelectStrategy(0, 0);
                if (enewStrategy != CombatController::YIELD)
                {
                    SetStrategy(enewStrategy);
                    SetManeuverState(ENGAGE);
                }
                cYieldHitCount = 0;
            }
            return;
        }
        if ((eManeuver == 14 || eManeuver == 16) && eState == 8)
        {
            bool bRanged = true;
            BaseProcess* pAttackerProcess = apAttacker->GetCurrentAIProcess();
            ItemChange* pweaponItem = pAttackerProcess ? pAttackerProcess->GetCurrentWeapon(true) : 0;
            TESForm* pWeaponForm = pweaponItem ? pweaponItem->GetContainerObject() : 0;
            if (pWeaponForm)
            {
                TESObjectWEAP* pweapon = (TESObjectWEAP*)pWeaponForm;
                UInt8 uiType = pweapon->GetWeaponType();
                if (uiType == 4 || uiType == 5)
                    bRanged = false;
            }
            if ((!apEffect || apEffect->GetEffectItem()->data.iRange == 1) && bRanged && pAttacker->GetCombatController())
            {
                pAttacker->GetCombatController()->SetProcedure(PROCEDURE_COMBAT);
                pAttacker->GetCombatController()->StopMoving();
                pAttacker->GetCombatController()->SetManeuverState(ENGAGE);
                return;
            }
        }
    }
    if (IsRangeStrategy(GetStrategy()))
    {
        if (apAttacker == GetTarget() && !CanReachTarget())
            return;
    }
    SetStrategy(SelectStrategy(0, 0));
    SetManeuverState(ENGAGE);
}

extern SettingT<GameSettingCollection> fAIDodgeWalkChance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006214B0 XB1.2.1 0x823AF320 PC1.2 0x00621230 PC1.1 0x0060FDF0 PC1.0 0x0060FF80 XB1.0 ?.
void CombatController::HandleDodge()
{
    if (eManeuverState != CombatController::DODGE)
        return;
    bool bminimumDodgeTimeElapsed = true;
    if ((&ManeuverTimer)->Check(fTimer, &bminimumDodgeTimeElapsed))
    {
        StopMoving();
        SetManeuverState(ENGAGE);
        if (this->eManeuverState != CombatController::ADVANCE && this->eManeuverState != CombatController::ACQUIRE && this->eManeuverState != CombatController::DISMOUNT && this->eManeuverState != CombatController::RUN_AWAY && this->eManeuverState != CombatController::REPOSITION)
            MovementRestrictions.bReset = true;
        return;
    }
    UInt16 smoveMode = pAttacker->GetCurrentAIProcess()->GetMoveMode();
    if (!pAttacker->IsMoving())
    {
        SetManeuverState(ENGAGE);
        return;
    }
    if (!Main::GetSceneIsComplex())
    {
        float* pPos = ((float*)&pAttacker->GetLocationOnReference());
        NiPoint3 kDelta;
        kDelta.x = MovementRestrictions.Location.x - pPos[0];
        kDelta.y = MovementRestrictions.Location.y - pPos[1];
        kDelta.z = MovementRestrictions.Location.z - pPos[2];
        float fLenSq = kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z;
        if (fLenSq >= fAIUpdateMovementRestrictionsDistance.uValue.f * fAIUpdateMovementRestrictionsDistance.uValue.f)
            CheckResetMovementRestrictions();
    }
    if (GetTarget() && GetTarget()->GetAnimAction() == ANIM_ACTION_ATTACK && eCombatState == CombatController::HOLD)
    {
        eLastCombatState = CombatController::HOLD;
        this->eCombatState = CombatController::DONE;
        AttackDecision();
    }
    if (!CanMove(smoveMode))
    {
        if (bShowVerboseMessages)
            Interface::PrintLine("%.20s has run out of room to dodge.", pAttacker->GetFullName());
        StopMoving();
        SetManeuverState(ENGAGE);
        return;
    }
    float fdistance = GetFacingTargetDistance();
    float freach = GetCurrentAttackReach();
    if (!(smoveMode & 0xC))
    {
    if ((smoveMode & 1) && fdistance <= *fCombatMinEngageDistance.GetFloatPtr() && bminimumDodgeTimeElapsed)
        {
            StopMoving();
            SetManeuverState(ENGAGE);
            return;
        }
    }
    else
    {
        if (fdistance > freach)
        {
            if (!WithinAttackRange(fdistance, freach, 0))
            {
                if (bminimumDodgeTimeElapsed)
                {
                    if (IsRangeStrategy((CombatController::Strategy)eCurrentStrategy))
                    {
                        if (!CanReachTarget())
                        {
                            StopMoving();
                            StartRangedAlert();
                        }
                        else if (eCombatState)
                        {
                            StopMoving();
                            StartAdvance();
                        }
                    }
                    else
                    {
                        StopMoving();
                        StartAdvance();
                    }
                }
            }
            else
                pAttacker->GetCurrentAIProcess()->SetMoveMode(1, true);
        }
        else if (fdistance < *fCombatMinEngageDistance.GetFloatPtr() && (smoveMode & 1))
            pAttacker->GetCurrentAIProcess()->SetMoveMode(1, false);
    }
    if (GetTarget() && GetTarget()->GetAnimAction() == ANIM_ACTION_ATTACK)
    {
        float fdieRoll = Random() % 100;
        if ((pAttacker->GetCurrentAIProcess()->GetMoveMode() & 0x100) && !bBlocking && fdieRoll > *fAIDodgeWalkChance.GetFloatPtr())
            pAttacker->GetCurrentAIProcess()->SetMoveMode(0x200, true);
    }
    else if (pAttacker->GetCurrentAIProcess()->GetMoveMode() & 0x200)
        pAttacker->GetCurrentAIProcess()->SetMoveMode(0x100, true);
    if (Random() / 32767.0f <= fCombatSpeakTauntChance.uValue.f)
    {
        GetAttacker()->CombatVocalization(GetTarget(), 0, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00613E10 XB1.2.1 0x823B9158 PC1.2 0x00613AD0 PC1.1 0x00604B70 PC1.0 0x00604C40 XB1.0 ?.
void CombatController::SpellCast(MagicItem* apMagicItem)
{
    if (!apMagicItem)
        return;
    switch (apMagicItem->GetSpellType())
    {
    case MagicSystem::POTION:
    {
#define DROP_ITEM(slot) \
        if (slot && slot->pMagicItem == apMagicItem) \
        { \
            RemoveMagicItem(slot); \
            slot = 0; \
        }
        DROP_ITEM(pMeleeMagic)
        DROP_ITEM(pRangedMagic)
        CombatMagicItem* psave = pRestoreMagic;
        DROP_ITEM(pRestoreMagic)
        if (pCounterEffectMagic && psave == pCounterEffectMagic && !pRestoreMagic)
            pCounterEffectMagic = 0;
        DROP_ITEM(pCounterEffectMagic)
        DROP_ITEM(pChosenBuffMagic)
        DROP_ITEM(pChosenSummoningMagic)
        DROP_ITEM(pChosenBoundWeaponMagic)
        DROP_ITEM(pChosenBoundArmorMagic)
#undef DROP_ITEM
        return;
    }
    case MagicSystem::ENCHANTMENT:
    {
#define DROP_SCROLL(slot) \
        if (slot && slot->pMagicItem == apMagicItem && slot->pEnchantedItem && dynamic_cast<TESObjectBOOK*>((TESBoundObject*)slot->pEnchantedItem->GetContainerObject())) \
        { \
            RemoveMagicItem(slot); \
            slot = 0; \
        }
        DROP_SCROLL(pMeleeMagic)
        DROP_SCROLL(pRangedMagic)
        CombatMagicItem* psave = pRestoreMagic;
        DROP_SCROLL(pRestoreMagic)
        if (pCounterEffectMagic && psave == pCounterEffectMagic && !pRestoreMagic)
            pCounterEffectMagic = 0;
        DROP_SCROLL(pCounterEffectMagic)
        DROP_SCROLL(pChosenBuffMagic)
        DROP_SCROLL(pChosenSummoningMagic)
        DROP_SCROLL(pChosenBoundWeaponMagic)
        DROP_SCROLL(pChosenBoundArmorMagic)
#undef DROP_SCROLL
        break;
    }
    }
}

extern SettingT<GameSettingCollection> fCombatRangedStandoffTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00623C00 XB1.2.1 0x823AC2C8 PC1.2 0x00623980 PC1.1 0x006127D0 PC1.0 0x00612960 XB1.0 ?.
void CombatController::HandleEngage()
{
    if (eManeuverState != CombatController::ENGAGE || eCurrentStrategy == CombatController::BUFF)
        return;
    float fdistance = GetFacingTargetDistance();
    float freach = GetCurrentAttackReach();
    float foptimal = 0.0f;
    float fmax = 0.0f;
    CombatController::GetRangedDistances(foptimal, fmax);
    if (IsRangeStrategy(GetStrategy()))
        freach = foptimal;
    bool bwithinAttackReach = WithinAttackRange(fdistance, freach, 0);
    if (bwithinAttackReach && IsMeleeStrategy(GetStrategy()) && !bTargetLineOfSight)
    {
        Actor* pAttacker = this->pAttacker;
        if (CombatController::IsTargetWithinStrikeAngle(pAttacker, GetTarget(), 0))
        {
            Actor* pReacher = this->pAttacker;
            bCanReachTarget = CombatController::CanReachTarget(pReacher, GetTarget(), bTargetLineOfSight);
            StartAdvance();
            return;
        }
    }
    if (bBlocking || eCombatState == CombatController::BLOCK)
    {
        CheckStopBlocking();
        return;
    }
    if (CheckSwitchRangeMelee())
        return;
    bool bRanged = IsRangeStrategy((CombatController::Strategy)this->eCurrentStrategy);
    if (bRanged && this->eCombatState == CombatController::ATTACK)
    {
        if (fdistance > fmax)
            bShootNow = 1;
        else
        {
            if (!bTargetLineOfSight && this->eManeuverState != CombatController::DODGE)
                ManeuverDecision();
            return;
        }
    }
    if (fdistance > freach)
    {
        if (bRanged)
        {
            if (bTargetUnreachable)
            {
                CombatController::StartOnStation();
                return;
            }
            if (!bwithinAttackReach)
            {
                if (!(CanReachTarget()))
                {
                    StartRangedAlert();
                }
                else
                {
                    StartAdvance();
                }
                return;
            }
        }
        else if (!bwithinAttackReach || CombatController::IsTargetMovingAway())
        {
            if (CanReachTarget() || !this->pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::MELEE_ALERT_ALLOWED))
                StartAdvance();
            else
                StartMeleeAlert();
            return;
        }
        else if (this->pAttacker->IsOverEncumbered())
            return;
        pAttacker->GetCurrentAIProcess()->SetMoveMode(2, false);
        pAttacker->GetCurrentAIProcess()->SetMoveMode(1, true);
        pAttacker->GetCurrentAIProcess()->SetMoveMode(0x100, true);
        SetManeuverState(CLOSE);
        return;
    }
    if (GetTarget() == (Actor*)pPlayer)
        bHasEngagedPlayer = 1;
    if (GetTarget() && (UInt8)GetTarget()->IsYielding())
    {
        if (!bBlocking)
            return;
        if (this->pAttacker->GetBlocked())
            this->pAttacker->SetBlock(false);
        if (GetCombatState() == BLOCK)
            SetCombatState(DONE);
        return;
    }
    if (IsRangeStrategy((CombatController::Strategy)eCurrentStrategy))
    {
        if (bTargetUnreachable)
        {
            CombatController::StartOnStation();
            return;
        }
        float fstandoffDistance = this->pAttacker->GetCombatStyle()->GetRangedStandoffDistance();
        if (fstandoffDistance > 0.0f && fdistance < fstandoffDistance)
        {
            StartStandoff(GetTarget(), *fCombatRangedStandoffTimer.GetFloatPtr(), fstandoffDistance);
            return;
        }
    }
    ManeuverDecision();
}

extern SettingT<GameSettingCollection> fCombatCollectAlliesTimer;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00624030 XB1.2.1 0x823A6518 PC1.2 0x00623DB0 PC1.1 0x00612BC0 PC1.0 0x00612D50 XB1.0 ?.
void CombatController::UpdatePeriodicItems(bool abReset)
{
    if (!GetAttacker() || !GetTarget())
        return;
    if (LineOfSightTimer.Check(fTimer, 0) || abReset || (SInt8)cUpdateFrame >= 0)
    {
        if ((SInt8)cUpdateFrame < 0)
            cUpdateFrame = 0;
        if (cUpdateFrame == 0)
        {
            Actor* pActor = pAttacker;
            bTargetLineOfSight = pActor->LineOfSight(0, GetTarget(), 0, 0, 0);
        }
        if (cUpdateFrame == 1)
        {
            Actor* pActor = pAttacker;
            bAlliesBlockTarget = GetActorBetweenActors(pActor, GetTarget(), true, false, -1.0f) != 0;
        }
        if (cUpdateFrame == 2)
        {
            if (!abReset && eCurrentStrategy != CombatController::NONE && (eManeuverState == CombatController::ADVANCE || eManeuverState == CombatController::ENGAGE || eCombatState == CombatController::ATTACK))
                cUpdateFrame = 3;
            else
            {
                Actor* pActor = pAttacker;
                bCanReachTarget = CombatController::CanReachTarget(pActor, GetTarget(), bTargetLineOfSight);
            }
        }
        SInt8 cStep = cUpdateFrame;
        if (cStep == 3 || cStep == 4 || cStep == 5 || cStep == 6)
        {
            SInt32 iDone;
            do
            {
                SInt8 cCurrent = cUpdateFrame;
                if (cCurrent >= 7)
                    break;
                iDone = CheckMovementRestrictions(cCurrent - 3);
                cUpdateFrame += iDone;
            } while (iDone > 0);
        }
        if (MovementRestrictions.bReset)
        {
            if (cUpdateFrame == 7)
                MovementRestrictions.bReset = false;
        }
        if (cUpdateFrame == 7)
        {
            bool bUndetected = iLastDetectionLevel < iAICombatMinDetection.Int();
            Actor* pActor = pAttacker;
            this->iLastDetectionLevel = pActor->GetDetectionLevelAgainstActor(0, GetTarget(), bTargetLineOfSight, true, false, 0);
            if (bUndetected && this->iLastDetectionLevel >= iAICombatMinDetection.Int() &&
                (this->eManeuverState == CombatController::MELEE_ALERT || this->eManeuverState == CombatController::RANGED_ALERT || this->eManeuverState == CombatController::ON_STATION || this->eManeuverState == CombatController::REPOSITION))
            {
                TESTopic* pTopic = TESTopic::GetTopic(DT_DETECTION, 1);
                pAttacker->SetDialogueItemTarget((Actor*)pPlayer);
                pAttacker->GetCurrentAIProcess()->ProcessGreet(pAttacker, pTopic, 0, 0, 1);
                SetStrategy(SelectStrategy(0, 0));
                StartAdvance();
            }
        }
        cUpdateFrame++;
        if ((SInt8)cUpdateFrame > 7)
        {
            if (bInitializing)
                this->bInitializing = 0;
            cUpdateFrame = 0xFF;
            float fDuration;
            if (GetTarget()->IsPc())
                fDuration = iCombatantCount <= iMaxHiPerfPCTargetCount.Int() ? *fHiPerfPCTargetLOSTimer.GetFloatPtr()
                                                                               : *fLowPerfPCTargetLOSTimer.GetFloatPtr();
            else
                fDuration = iCombatantCount <= iMaxHiPerfNPCTargetCount.Int() ? *fHiPerfNPCTargetLOSTimer.GetFloatPtr()
                                                                                : *fLowPerfNPCTargetLOSTimer.GetFloatPtr();
            LineOfSightTimer.Reset(fTimer, fDuration, -1.0f);
        }
    }
    if (CollectAlliesTimer.Check(fTimer, 0) || abReset)
    {
        CurrentAllies.RemoveAll();
        iCurrentAllyCount = 0;
        bUseNoAreaSpells = 0;
        SInt32 irangedAllyCount = 0;
        Actor* pActor = pAttacker;
        BSSimpleList<SpectatorEventActor*>* phead = SpectatorEventsRunning.GetActorsOnTeam(pActor, PROCESS_TYPE_HIGH);
        BSSimpleList<SpectatorEventActor*>* plist = phead;
        if (phead)
        {
            do
            {
                SpectatorEventActor* pspectator = phead->m_item;
                phead = phead->m_pkNext;
                if (CheckAddAlly(((Actor*)pspectator->pActor)) && ((Actor*)pspectator->pActor)->GetCombatController())
                {
                    UInt32 uiState = ((Actor*)pspectator->pActor)->GetCombatController()->eCurrentStrategy;
                    if (uiState == 2 || uiState == 4)
                        irangedAllyCount++;
                }
            } while (phead);
            plist->RemoveAll();
            delete plist;
        }
        if (!irangedAllyCount)
            bRangedAllyWantsToShoot = 0;
        float fDuration = fCombatCollectAlliesTimer.Float();
        CollectAlliesTimer.Reset(fTimer, fDuration, -1.0f);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00622820 XB1.2.1 0x823AC8A8 PC1.2 0x006225A0 PC1.1 0x006114B0 PC1.0 0x00611640 XB1.0 ?.
bool CombatController::CheckSwitchRangeMelee()
{
    bool bresult = false;
    bool bswimmingSwitch = false;
    if (!GetTarget())
        return false;
    float fdistance = GetFacingTargetDistance();
    CombatController::Strategy estrategy = CombatController::NONE;
    if (pAttacker->IsCreature() && eCurrentStrategy == CombatController::RANGED_MAGIC && fdistance < pAttacker->GetCombatStyle()->GetSwitchToMeleeDistance() &&
        bHasHandToHandEquip && bNoMeleeWeapon)
    {
        estrategy = CombatController::HANDTOHAND;
        bresult = true;
    }
    else
    {
        if ((IsRangeStrategy(GetStrategy())) && (pAttacker->IsSwimming() || (!pAttacker->IsSwimming() && GetTarget()->IsSwimming())))
            bswimmingSwitch = true;
        if (((IsRangeStrategy(GetStrategy())) && bNoMeleeWeapon && !bswimmingSwitch) || (IsMeleeStrategy(GetStrategy()) && bNoRangedWeapon))
            return false;
        if (bswimmingSwitch ||
            ((IsRangeStrategy(GetStrategy())) && fdistance < pAttacker->GetCombatStyle()->GetSwitchToMeleeDistance() && !bNoMeleeWeapon))
        {
            ItemChange* pmeleeWeapon = 0;
            if (!bNoMeleeWeapon)
            {
                pmeleeWeapon = GetBestWeapon(true);
                if (!pmeleeWeapon)
                    bNoMeleeWeapon = 1;
            }
            bool bUnarmed = false;
            bool bValid = true;
            if (bswimmingSwitch && pAttacker->IsNPC())
            {
                if (!pmeleeWeapon && this->bHasHandToHandEquip)
                {
                    estrategy = CombatController::HANDTOHAND;
                    bUnarmed = true;
                }
            }
            else if (!pmeleeWeapon && !pMeleeMagic)
                bValid = false;
            if (bValid && !bUnarmed)
                estrategy = CombatController::ChooseStrategy(GetAttacker(), pmeleeWeapon, GetTarget(), 0, bForceCombat, pYieldIdle != 0);
            if (!bUnarmed && pmeleeWeapon && estrategy == CombatController::MELEE_WEAPON)
            {
                StartSwitch(dynamic_cast<TESObjectWEAP*>(pmeleeWeapon->GetContainerObject()));
                bTargetUnreachable = !CanReachTarget();
            }
            else if (bUnarmed || !estrategy)
            {
                StartSwitch(0);
                bTargetUnreachable = !CanReachTarget();
            }
            if (pmeleeWeapon)
                delete pmeleeWeapon;
        }
        else if ((this->eCurrentStrategy == CombatController::HANDTOHAND || this->eCurrentStrategy == CombatController::MELEE_WEAPON || this->eCurrentStrategy == CombatController::MELEE_MAGIC)
            && fdistance >= pAttacker->GetCombatStyle()->GetSwitchToRangedDistance() && !bNoRangedWeapon)
        {
            ItemChange* pmeleeWeapon = pAttacker->GetBestWeapon(WEAPON_MARKSMAN_BOW);
            if (!pmeleeWeapon)
            {
                pmeleeWeapon = pAttacker->GetBestWeapon(WEAPON_STAFF);
                if (!pmeleeWeapon)
                    bNoRangedWeapon = 1;
            }
            if (pmeleeWeapon || pRangedMagic)
            {
                estrategy = CombatController::ChooseStrategy(GetAttacker(), pmeleeWeapon, GetTarget(), 0, bForceCombat, pYieldIdle != 0);
                if (pmeleeWeapon)
                {
                    if (estrategy == CombatController::RANGED_WEAPON)
                        StartSwitch(dynamic_cast<TESObjectWEAP*>(pmeleeWeapon->GetContainerObject()));
                    delete pmeleeWeapon;
                }
            }
        }
    }
    if (estrategy != CombatController::NONE && estrategy != eCurrentStrategy)
    {
        if (eCurrentStrategy != CombatController::SWITCH)
            SetStrategy(estrategy);
        if (IsAttackStrategy(eCurrentStrategy))
            SetEngageDistance(GetCurrentAttackReach());
        if (IsAttackStrategy(eCurrentStrategy))
            SetEngageDistance(GetCurrentAttackReach());
        bresult = true;
    }
    return bresult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00622E30 XB1.2.1 0x823ADB30 PC1.2 0x00622BB0 PC1.1 0x00611AB0 PC1.0 0x00611C40 XB1.0 ?.
void CombatController::HandleOnStation()
{
    if (eManeuverState != CombatController::ON_STATION)
        return;
    float fdistance = GetFacingTargetDistance();
    float freach = GetCurrentAttackReach();
    if (bBlocking || eCombatState == CombatController::BLOCK)
    {
        CheckStopBlocking();
        return;
    }
    if (pAttacker->SwimsOnly())
    {
        bTargetUnreachable = !CanReachTarget();
        if (GetTarget() && GetTarget()->IsSwimming() && !bTargetUnreachable && !IsTargetUndetectable())
        {
            SetManeuverState(ENGAGE);
            return;
        }
        if (ManeuverTimer.Check(fTimer, 0))
        {
            GetAttacker()->StopCombat(GetTarget());
        }
        return;
    }
    if (!pAttacker->IsAllowedToSwim() && GetTarget() && !GetTarget()->IsSwimming())
    {
        bTargetUnreachable = !CanReachTarget();
        if (!bTargetUnreachable && !IsTargetUndetectable())
        {
            SetManeuverState(ENGAGE);
            return;
        }
    }
    if (!(WithinAttackRange(fdistance, freach, 0) && !bTargetUnreachable && !IsTargetUndetectable()))
    {
        if (!GetTarget())
            return;
        if (!(ManeuverTimer.Check(fTimer, 0)))
            return;
        if (!this->eCombatState)
            return;
        if ((CanReachTarget() || CheckSwitchRangeMelee()) && !IsTargetUndetectable())
        {
            SetManeuverState(ENGAGE);
            return;
        }
        if (CheckSwitchTarget(true))
        {
            StartAdvance();
            return;
        }
        {
            bool bRanged = IsRangeStrategy(eCurrentStrategy);
            if (bRanged && bTargetLineOfSight && !bProjectileBlocked)
            {
                ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
                return;
            }
            bool brangedCantSee = !bFirstReposition && bRanged && (!bTargetLineOfSight || bProjectileBlocked);
            NiPoint3* ptargetPoint;
            if ((IsMeleeStrategy(this->eCurrentStrategy) && bFirstReposition) || (!brangedCantSee && (bFirstReposition || bRanged)))
            {
                bFirstReposition = false;
                NiPoint3* pclosestPoint = 0;
                float fclosestDistance = FLT_MAX;
                BSSimpleList<NiPoint3*>* plist = pOnStationCoordinates;
                for (; plist && !plist->IsEmpty(); plist = plist->m_pkNext)
                {
                    if (plist->GetItem())
                    {
                        NiPoint3 kDiff = GetTarget()->GetLocationOnReference() - *plist->GetItem();
                        float fDist = kDiff.Length();
                        if (fDist < fclosestDistance)
                        {
                            pclosestPoint = plist->GetItem();
                            fclosestDistance = fDist;
                        }
                    }
                }
                ptargetPoint = pclosestPoint;
            }
            else
            {
                BSSimpleList<NiPoint3*>* plist = pOnStationCoordinates;
                ptargetPoint = 0;
                if (plist->CountItems() > 1)
                {
                    UInt32 irandom = (UInt32)Random() % plist->CountItems();
                    if ((SInt32)irandom > 0)
                        do
                            plist = plist->m_pkNext;
                        while (--irandom);
                    if (plist)
                        ptargetPoint = plist->GetItem();
                }
            }
            if (ptargetPoint)
            {
                NiPoint3 kDelta = pAttacker->GetLocationOnReference() - *ptargetPoint;
                if (kDelta.Length() > 100.0f)
                {
                    StartReposition(ptargetPoint);
                    return;
                }
            }
        }
        ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
        return;
    }
    SetManeuverState(ENGAGE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061CE40 XB1.2.1 0x823AEB38 PC1.2 0x0061CBC0 PC1.1 0x0060DBC0 PC1.0 0x0060DD50 XB1.0 ?.
void CombatController::ManeuverDecision()
{
    if (pAttacker->IsOverEncumbered() || !GetTarget())
        return;
#ifdef VIBLIVION
    if (!DecisionDue(this, DECIDE_MANEUVER, fTimer))
        return;
#endif
    bool btargetAttacking = GetTarget()->GetAnimAction() == ANIM_ACTION_ATTACK;
    Actor* pActor = pAttacker;
    float fdodgeScore = CombatFormulas::ChooseDodge(pActor->GetCombatStyle(), (SInt32)pActor->GetWalkSpeed(),
        pActor->GetFatiguePercentage(), btargetAttacking);
    if (fdodgeScore < 0.0f)
        fdodgeScore = 0.0f;
    if ((IsRangeStrategy(GetStrategy())) && (!bTargetLineOfSight || bAlliesBlockTarget || bProjectileBlocked))
        fdodgeScore += 50.0f;
    if (IsMeleeStrategy(GetStrategy()) && bRangedAllyWantsToShoot)
        fdodgeScore += 25.0f;
    if (eCombatState == CombatController::HOLD)
        fdodgeScore += 10.0f;
    if (IsMeleeStrategy(GetStrategy()) && GetTarget() != (Actor*)pPlayer && !GetTarget()->IsInCombat(true))
        fdodgeScore -= 100.0f;
    if (Random() % 100 <= fdodgeScore)
    {
        bool bdodgerAttacking = pAttacker->GetAnimAction() == ANIM_ACTION_ATTACK;
        float fdistance = GetFacingTargetDistance();
        float freach = GetCurrentAttackReach();
        UInt16 smoveMode = CombatFormulas::SelectDodgeDirection(pAttacker->GetCombatStyle(), bdodgerAttacking, btargetAttacking, fdistance, freach,
            bAlliesBlockTarget || bRangedAllyWantsToShoot, IsRangeStrategy(GetStrategy()), MovementRestrictions.sRestrictedMoves);
        if (!smoveMode || !pAttacker->GetAnimation())
            return;
        UInt32 emove = 3;
        float fmaneuverTime;
        switch (smoveMode & 0xF)
        {
        case 2:
            emove = 4;
            fmaneuverTime = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetDodgeBackwardMinTime(),
                pAttacker->GetCombatStyle()->GetDodgeBackwardMaxTime());
            break;
        case 4:
            emove = 5;
            fmaneuverTime = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetDodgeLeftRightMinTime(),
                pAttacker->GetCombatStyle()->GetDodgeLeftRightMaxTime());
            break;
        case 8:
            emove = 6;
            fmaneuverTime = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetDodgeLeftRightMinTime(),
                pAttacker->GetCombatStyle()->GetDodgeLeftRightMaxTime());
            break;
        default:
            fmaneuverTime = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetDodgeForwardMinTime(),
                pAttacker->GetCombatStyle()->GetDodgeForwardMaxTime());
            break;
        }
        if (TESAnimGroup::GetType(pAttacker->GetAnimGroup((ANIM_GROUP_ENUM)emove, 0, false)) == emove)
        {
            float fmoveCycleDuration = pAttacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)emove);
            if (fmoveCycleDuration > fmaneuverTime)
                fmaneuverTime = fmoveCycleDuration;
            pAttacker->GetCurrentAIProcess()->SetMoveMode(smoveMode, true);
            float fdieRoll = Random() % 100;
            pAttacker->GetCurrentAIProcess()->SetMoveMode(btargetAttacking && fdieRoll > *fAIDodgeWalkChance.GetFloatPtr() ? 0x200 : 0x100, true);
            ManeuverTimer.Reset(fTimer, fmaneuverTime, fmoveCycleDuration);
            SetManeuverState(DODGE);
            return;
        }
        if (bShowVerboseMessages)
        {
            const char* pDir;
            if (smoveMode & 4)
                pDir = "LEFT";
            else if (smoveMode & 8)
                pDir = "RIGHT";
            else if (smoveMode & 1)
                pDir = "FOREWARD";
            else
                pDir = "BACK";
            Interface::PrintLine("%.20s chose to dodge %s but has no corresponding animation", pAttacker->GetFullName(), pDir);
        }
    }
    else if (eManeuverState != CombatController::IDLE)
    {
        float fIdle = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetIdleMinTime(),
            pAttacker->GetCombatStyle()->GetIdleMaxTime());
        ManeuverTimer.Reset(fTimer, fIdle, -1.0f);
        StopMoving();
        SetManeuverState(IDLE);
    }
}

extern SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0061BB60 XB1.2.1 0x823A5420 PC1.2 0x0061B8E0 PC1.1 0x0060C8F0 PC1.0 0x0060CA80 XB1.0 ?.
CombatController::CombatController(Actor* apAttacker, Actor* apTarget, SInt32 aiPriority, bool abHighPriority)
{
    iCombatantCount++;
#ifdef XENON // the audio thread loads the combat sounds ahead of use
    AudioManager* paudio = appMain->GetAudioManager();
    if (paudio)
        paudio->ComposeMessage(PRECACHE_COMBAT_SOUNDS, 0, 0, 0, 0);
#endif
    pMagicSounds = 0;
    this->pAttacker = apAttacker;
    pTargetList = new BSSimpleList<CombatTarget*>();
    SetPackType(PTYPE_COMBAT);
    SetMustReachLocation(true);
    SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation();
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apTarget);
    SetPackageLocation(ploc);
    if (ploc)
        delete ploc;
    PackageTarget* pnew = new PackageTarget();
    SetPackageTarget(pnew);
    this->pPackTarg->SetTargType(PTT_REFERENCE);
    this->pPackTarg->SetTargReference(apTarget);
    if (pnew)
        delete pnew;
    bHasAcquired = 0;
    bBlocking = 0;
    bYielding = 0;
    fTimer = 0.0f;
    fCombatPosition = -1.0f;
    bHasEngagedPlayer = 0;
    bHasHandledPlayerYield = 0;
    bForceCombat = 0;
    cYieldHitCount = 0;
    cFleeHitCount = 0;
    eCurrentAttack = ANIM_GROUP_NONE;
    fLastDistance = -1.0f;
    bTimeUnchangingDistance = 0;
    bFirstUpdate = 0;
    bHasForwardAttacks = 0;
    SetEngageDistance(CombatFormulas::CalcWeaponReach(1.0f));
    pYieldIdle = 0;
    eManeuverState = CombatController::ENGAGE;
    eCurrentStrategy = CombatController::NONE;
    eCombatState = CombatController::DONE;
    eLastCombatState = CombatController::DONE;
    pRangeMagicItems = 0;
    pMeleeMagicItems = 0;
    pRestoreMagicItems = 0;
    pBackupBuffItems = 0;
    pMeleeMagic = 0;
    pRangedMagic = 0;
    pRestoreMagic = 0;
    pCounterEffectMagic = 0;
    pBuffMagic = 0;
    pChosenBuffMagic = 0;
    pChosenBoundWeaponMagic = 0;
    pChosenBoundArmorMagic = 0;
    pChosenSummoningMagic = 0;
    pDiseaseMagic = 0;
    pSummonableWeapon = 0;
    pPoisons = 0;
    eTargetSegmentInView = ACTOR_SEGMENT_INVIEW_NONE;
    BuildMagicLists();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    for (SInt32 j = 0; j < 5; j++)
        fPowerAttackRanges[j] = 0.0f;
#else
    memset(fPowerAttackRanges, 0, sizeof(fPowerAttackRanges));
#endif
    iAdvanceMoveMode = 0x100;
    ManeuverTimer.Reset(0.0f, 0.0f, -1.0f);
    AdvanceTimer.fStartTime = 0.0f;
    AdvanceTimer.fTargetTime = 0.0f;
    AdvanceTimer.fMinimumTime = -1.0f;
    CloseTimer.Reset(0.0f, 0.0f, -1.0f);
    MeleeTimer.Reset(0.0f, 0.0f, -1.0f);
    MagicTimer.Reset(fTimer, 1.0f, -1.0f);
    StaffTimer.fStartTime = 0.0f;
    StaffTimer.fTargetTime = 0.0f;
    StaffTimer.fMinimumTime = -1.0f;
    bCanBeOnStation = 1;
    pOnStationCoordinates = 0;
    pRepositionCoordinate = 0;
    bTargetUnreachable = 0;
    bNoMeleeWeapon = 0;
    bNoRangedWeapon = 0;
    pSwitchWeapon = 0;
    pTakeCoverTarget = 0;
    bHasSwitched = 0;
    MoveAwayPostion = NiPoint3::ZERO;
    bTargetLineOfSight = false;
    bAlliesBlockTarget = 0;
    bRangedAllyWantsToShoot = 0;
    CurrentAllies.RemoveAll();
    iCurrentAllyCount = 0;
    fStandoffDistance = 0.0f;
    bCanReachTarget = false;
    bTurning = 0;
    bShootNow = 0;
    bFirstReposition = false;
    bUseNoAreaSpells = 0;
    fFacingTargetDistance = -1.0f;
    fCurrentAttackReach = -1.0f;
    bProjectileBlocked = false;
    iLastDetectionLevel = 0;
    AddTarget(apTarget, aiPriority, abHighPriority, 0.0f, 0.0f);
    ePROCEDURE_TYPE = PACKAGE_PROCEDURE_COMBAT;
    SInt32 i;
    for (i = 0; i < 2; i++)
    {
        if (CombatInterrupt[i] == 9)
            break;
    }
    BaseProcess* pProcess = this->pAttacker->GetCurrentAIProcess();
    if (i < 2)
        pProcess->SetProcedureIndexRunning(i);
    MovementRestrictions.sRestrictedMoves = 0;
    MovementRestrictions.bHasMoveLeftAnim = 0;
    MovementRestrictions.bHasMoveRightAnim = 0;
    MovementRestrictions.bHasMoveForwardAnim = 0;
    MovementRestrictions.bHasMoveBackwardAnim = 0;
    MovementRestrictions.Location.x = 0.0f;
    MovementRestrictions.Location.y = 0.0f;
    MovementRestrictions.Location.z = 0.0f;
    MovementRestrictions.bInitialized = 0;
    MovementRestrictions.bReset = true;
    bBeingDeleted = false;
    SInt32 iCount = CombatController::iStaggerPeriodicUpdateCounter;
    float ftimeDelay = (iCount % 10) * 0.1f;
    CombatController::iStaggerPeriodicUpdateCounter = iCount + 1;
    InTheWayTimer.Reset(fTimer, ftimeDelay, -1.0f);
    LineOfSightTimer.Reset(fTimer, ftimeDelay, -1.0f);
    MonitorBuffsTimer.Reset(fTimer, ftimeDelay, -1.0f);
    CollectAlliesTimer.Reset(fTimer, ftimeDelay, -1.0f);
    cUpdateFrame = 0xFF;
    bUnableToBuffStandoff = 0;
    bLastSpellRestore = false;
    bHasHandToHandEquip = 0;
    bInitializing = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00622180 XB1.2.1 0x823A8F20 PC1.2 0x00621F00 PC1.1 0x00610E60 PC1.0 0x00610FF0 XB1.0 ?.
void CombatController::CheckAttackStatus()
{
    ItemChange* pweaponItem = GetAttacker()->GetCurrentAIProcess()->GetCurrentWeapon(true);
    if (CheckWantRestore())
        return;
    UInt32 eManeuver = eManeuverState;
    if (eManeuver == CombatController::ACQUIRE)
        return;
    MonitorBuffs();
    if (!pweaponItem && (eCurrentStrategy == CombatController::MELEE_WEAPON || eCurrentStrategy == CombatController::RANGED_WEAPON || eCurrentStrategy == CombatController::NONE))
    {
        if (pSummonableWeapon && pChosenBoundWeaponMagic)
        {
            CombatController::Strategy eoldStrategy = this->eCurrentStrategy;
            SetStrategy(CombatController::YIELD);
            pYieldIdle = pIdleManager->GetIdleToPlay(GetAttacker(), GetTarget());
            SetStrategy(eoldStrategy);
            ItemChange* psummonableWeaponItem = new ItemChange(pSummonableWeapon, 0);
            CombatController::ChooseStrategy(GetAttacker(), psummonableWeaponItem, GetTarget(), 0, bForceCombat, pYieldIdle != 0);
            if (psummonableWeaponItem)
                delete psummonableWeaponItem;
        }
        if (this->eManeuverState == CombatController::ACQUIRE)
            return;
        if (!bHasAcquired && pAttacker->GetUseWeaponShield() &&
            !pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::DO_NOT_ACQUIRE))
        {
            ItemChange* pItem = pAttacker->CreateWeaponAmmoAquireList(POTYPE_WEAP);
            if (pItem)
            {
                TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pItem->GetContainerObject());
                bool bUsable = true;
                if (pweapon && (UInt8)pweapon->GetWeaponType() == WEAPON_STAFF)
                {
                    EnchantmentItem* pench = pweapon->GetFormEnchanting();
                    if (!pench)
                        bUsable = false;
                    else
                    {
                        EffectItemList* pList = pench;
                        double dCharge = pItem->GetItemCharge();
                        if (pList->GetCost(0) > dCharge)
                            bUsable = false;
                    }
                }
                if (bUsable)
                {
                    CombatController::Strategy eoldStrategy = eCurrentStrategy;
                    SetStrategy(CombatController::YIELD);
                    pYieldIdle = pIdleManager->GetIdleToPlay(GetAttacker(), GetTarget());
                    SetStrategy(eoldStrategy);
                    CombatController::Strategy estrategyWithWeapon = CombatController::ChooseStrategy(GetAttacker(), pItem, GetTarget(), 0, bForceCombat, pYieldIdle != 0);
                    delete pItem;
                    if (estrategyWithWeapon != CombatController::MELEE_WEAPON && estrategyWithWeapon != CombatController::RANGED_WEAPON)
                    {
                        SetStrategy(estrategyWithWeapon);
                        pAttacker->ClearProcessAquireList();
                        return;
                    }
                    SetManeuverState(ACQUIRE);
                    if (eCurrentStrategy != CombatController::NONE)
                        this->fCurrentAttackReach = -1.0f;
                    eCurrentStrategy = CombatController::NONE;
                    pAttacker->InitiateFindWeaponorArrow(false, 1);
                    bHasAcquired = 1;
                    return;
                }
            }
            bHasAcquired = 1;
            pAttacker->ClearProcessAquireList();
        }
    }
    switch (eCurrentStrategy)
    {
    case CombatController::HANDTOHAND:
        if (bHasHandToHandEquip && !pAttacker->GetCurrentAIProcess()->GetWeaponDrawn())
        {
            pAttacker->SetWantWeaponDrawn(1);
            return;
        }
        break;
    case CombatController::MELEE_WEAPON:
        if (pweaponItem && !(pweaponItem->GetItemHealth(false) <= 0.0f))
        {
            if (!pAttacker->GetCurrentAIProcess()->GetWeaponDrawn())
            {
                pAttacker->SetWantWeaponDrawn(1);
                return;
            }
            break;
        }
        if (bNoRangedWeapon)
        {
            if (eCurrentStrategy != CombatController::NONE)
                this->fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
            return;
        }
        {
            ItemChange* pfoundWeapon = pAttacker->GetBestWeapon(WEAPON_MARKSMAN_BOW);
            if (!pfoundWeapon)
                pfoundWeapon = pAttacker->GetBestWeapon(WEAPON_STAFF);
            if (pfoundWeapon)
                StartSwitch(dynamic_cast<TESObjectWEAP*>(pfoundWeapon->GetContainerObject()));
            bNoMeleeWeapon = 1;
        }
        return;
    case CombatController::RANGED_WEAPON:
    {
        TESObjectWEAP* pweapon;
        if (pweaponItem && (pweapon = dynamic_cast<TESObjectWEAP*>(pweaponItem->GetContainerObject())) != 0 && !(pweaponItem->GetItemHealth(false) <= 0.0f))
        {
            if ((UInt8)pweapon->GetWeaponType() == WEAPON_MARKSMAN_BOW && !pAttacker->GetCurrentAIProcess()->GetCurrentAmmo(true))
            {
                SetManeuverState(ACQUIRE);
                if (eCurrentStrategy != CombatController::NONE)
                    this->fCurrentAttackReach = -1.0f;
                eCurrentStrategy = CombatController::NONE;
                pAttacker->InitiateFindWeaponorArrow(true, 5);
                return;
            }
            if (!pAttacker->GetCurrentAIProcess()->GetWeaponDrawn())
            {
                pAttacker->SetWantWeaponDrawn(1);
                return;
            }
            if ((UInt8)pweapon->GetWeaponType() != WEAPON_STAFF)
                break;
            EnchantmentItem* pench = pweapon->GetFormEnchanting();
            if (pench)
            {
                double dCharge = pweaponItem->GetItemCharge();
                if (!(static_cast<EffectItemList*>(pench)->GetCost(0) > dCharge))
                    break;
            }
            if (eCurrentStrategy != CombatController::NONE)
                this->fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
            return;
        }
        if (bNoMeleeWeapon)
        {
            if (eCurrentStrategy != CombatController::NONE)
                this->fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
            return;
        }
        ItemChange* pfoundWeapon = GetBestWeapon(true);
        if (pfoundWeapon)
            StartSwitch(dynamic_cast<TESObjectWEAP*>(pfoundWeapon->GetContainerObject()));
        bNoRangedWeapon = 1;
        return;
    }
    case CombatController::MELEE_MAGIC:
        if (pMeleeMagic && !ShouldCastHostile(pMeleeMagic, bUseNoAreaSpells, true))
        {
            if (eCurrentStrategy != CombatController::NONE)
                this->fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
        }
        else if (!pMeleeMagic)
        {
            if (eCurrentStrategy != CombatController::NONE)
                this->fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
        }
        break;
    case CombatController::RANGED_MAGIC:
        if ((pRangedMagic && !ShouldCastHostile(pRangedMagic, bUseNoAreaSpells, true)) || !pRangedMagic)
        {
            if (eCurrentStrategy != CombatController::NONE)
                this->fCurrentAttackReach = -1.0f;
            eCurrentStrategy = CombatController::NONE;
        }
        break;
    case CombatController::RESTORE:
        HandleRestore();
        break;
    case CombatController::BUFF:
        HandleBuff();
        return;
    }
    if (this->eManeuverState != CombatController::REPOSITION)
        AttackDecision();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00623480 XB1.2.1 0x823AFE20 PC1.2 0x00623200 PC1.1 0x006120C0 PC1.0 0x00612250 XB1.0 ?.
void CombatController::HandleAdvance()
{
    if (eManeuverState != CombatController::ADVANCE)
        return;
    Actor* pattacker = pAttacker;
    float fdistance = GetFacingTargetDistance();
    float freach = GetCurrentAttackReach();
    bool btargetMovingAway = CombatController::IsTargetMovingAway();
    BaseProcess* pprocess = pattacker->GetCurrentAIProcess();
    bool btimerExpired = AdvanceTimer.Check(fTimer, 0);
    if (btimerExpired)
    {
        if (pprocess->GetMoveMode() == 0x101)
        {
            pattacker->GetScale();
            iAdvanceMoveMode = 0x201;
            float fDuration = pAttacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)ANIM_GROUP_FAST_FORWARD) > 0.5f ? pAttacker->GetAnimGroupDuration(ANIM_GROUP_FAST_FORWARD) : 0.5f;
            AdvanceTimer.Reset(fTimer, fDuration, -1.0f);
        }
    }
    if (ManeuverTimer.Check(fTimer, 0))
    {
        if (CheckSwitchRangeMelee())
            return;
        ManeuverTimer.Reset(fTimer, 3.0f, -1.0f);
    }
    if (GetTarget() && GetTarget()->IsSwimming() && IsMeleeStrategy(GetStrategy()) && !pattacker->IsSwimming() &&
        !pattacker->FightsInWater())
    {
        if (bShowVerboseMessages)
            Interface::PrintLine("%.20s can't fight in the water, entering combat alert state.", pattacker->GetFullName());
        StartAlert();
        return;
    }
    pprocess->ProcessFollow(pattacker, 0, iAdvanceMoveMode, 1);
    BaseProcess* pProc = pattacker->GetCurrentAIProcess();
    TESPackage* pcurrpack = pProc->GetPackageThatIsRunning();
    if ((pcurrpack ? pcurrpack->GetPackType() : PTYPE_NONE) != PTYPE_COMBAT)
    {
        if (!pProc->GetCurrentMovementComplete())
            pattacker->EndMovement();
        return;
    }
    CombatController* pcontroller = pattacker->GetCombatController();
    if (pProc->GetPathSystem() && pProc->GetPathSystem()->GetPathingFailed())
    {
        if (bShowVerboseMessages)
            Interface::PrintLine("%.20s pathing failed, entering combat alert state.", pattacker->GetFullName());
        bCanReachTarget = false;
        pcontroller->StartAlert();
        return;
    }
    if (pProc->GetCurrentMovementComplete())
    {
        if (btargetMovingAway)
        {
            pattacker->GetCurrentAIProcess()->SetMoveMode(0x101, true);
            pcontroller->SetManeuverState(CLOSE);
            float fDuration = pattacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)ANIM_GROUP_MOVE_FORWARD) > 0.5f ? pattacker->GetAnimGroupDuration(ANIM_GROUP_MOVE_FORWARD) : 0.5f;
            pcontroller->CloseTimer.Reset(fTimer, fDuration, -1.0f);
            pcontroller->SetProcedure(PROCEDURE_COMBAT);
            return;
        }
        pcontroller->SetManeuverState(ENGAGE);
        pcontroller->SetProcedure(PROCEDURE_COMBAT);
        return;
    }
    if (pattacker->GetBlocked())
        pattacker->SetBlock(false);
    if (IsRangeStrategy(pcontroller->GetStrategy()))
    {
        if (pcontroller->eCombatState)
            return;
        pcontroller->SetManeuverState(ENGAGE);
        pcontroller->SetProcedure(PROCEDURE_COMBAT);
        return;
    }
    if (pcontroller->WithinAttackRange(fdistance, freach, 0) && pcontroller->bTargetLineOfSight)
    {
        if (btargetMovingAway)
        {
            pattacker->GetCurrentAIProcess()->SetMoveMode(0x101, true);
            pcontroller->SetManeuverState(CLOSE);
            float fDuration = pattacker->GetAnimGroupDuration((ANIM_GROUP_ENUM)ANIM_GROUP_MOVE_FORWARD) > 0.5f ? pattacker->GetAnimGroupDuration(ANIM_GROUP_MOVE_FORWARD) : 0.5f;
            pcontroller->CloseTimer.Reset(fTimer, fDuration, -1.0f);
        }
        pcontroller->SetManeuverState(ENGAGE);
        pcontroller->SetProcedure(PROCEDURE_COMBAT);
        return;
    }
    if (pcontroller->eCombatState && pcontroller->WithinAttackRange(fdistance, freach + freach, 0) && pcontroller->bTargetLineOfSight &&
        pcontroller->pAttacker->IsNPC() && IsMeleeStrategy(pcontroller->eCurrentStrategy) && pProc->CanAttack())
    {
        if (!CombatController::IsTargetWithinStrikeAngle(pattacker, pcontroller->GetTarget(), 0))
            return;
        TESObjectWEAP* pweapon = (TESObjectWEAP*)pcontroller->GetCurrentWeapon();
        if (!pweapon)
            return;
        UInt8 ucType = (UInt8)pweapon->GetWeaponType();
        if (ucType == 5 || ucType == 4)
            return;
#ifdef VIBLIVION
        if (!DecisionDue(pcontroller, DECIDE_ADVANCE_ATTACK, fTimer))
            return;
#endif
        if (Random() % 100 >= (SInt32)(*fCombatAdvanceNormalAttackChance.GetFloatPtr() * 100.0f))
            return;
        ANIM_GROUP_ENUM eattack = (ANIM_GROUP_ENUM)((pAttacker->GetAnimation()->FindNextNoteKey(AGS_LOWER_BODY, NiControllerSequence::pMorphTag, 0) != 0x6C) + 0x14);
        pcontroller->StartAttack(eattack, 0);
        return;
    }
    if (btimerExpired)
        pcontroller->CheckForwardPowerAttack(fdistance, freach);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00616DB0 XB1.2.1 0x823B7FA0 PC1.2 0x00616B30 PC1.1 0x00607870 PC1.0 0x00607A00 XB1.0 ?.
void CombatController::AddMagicItemToLists(MagicItem* apMagicItem, ItemChange* apEnchantedItem)
{
    if (!apMagicItem)
        return;
    if (apEnchantedItem && apEnchantedItem->GetItemOwnership() == pPlayer->GetActorBase(false))
        return;
    EffectItemList* pEffects = apMagicItem;
    if (pEffects->HasEffect(EffectSetting::USE_ASSOCIATED_CREATURE) && !apMagicItem->CanLoadSpell())
        return;
    if (apMagicItem->GetSpellType() == MagicSystem::POTION && pEffects->CanBePoison())
    {
        if (!pPoisons)
            pPoisons = new BSSimpleList<MagicItem*>;
        pPoisons->AddHead(apMagicItem);
        return;
    }
    CombatMagicItem* pmagicItem = new CombatMagicItem(apMagicItem, apMagicItem->GetSpellType() != MagicSystem::POTION ? apEnchantedItem : 0);
    if (apMagicItem->GetSpellType() == MagicSystem::DISEASE)
    {
        if (pDiseaseMagic)
            delete pDiseaseMagic;
        pDiseaseMagic = pmagicItem;
        return;
    }
    bool bassociatedItem = apMagicItem->HasAssociatedItemEffect();
    if (bassociatedItem)
    {
        if (CheckBuffMagic(pmagicItem, EffectSetting::USE_ASSOCIATED_CREATURE, &pChosenSummoningMagic))
            return;
        if (CheckBuffMagic(pmagicItem, EffectSetting::USE_ASSOCIATED_WEAPON, &pChosenBoundWeaponMagic))
            return;
        if (CheckBuffMagic(pmagicItem, EffectSetting::USE_ASSOCIATED_ARMOR, &pChosenBoundArmorMagic))
            return;
    }
    if (pEffects->IsHostile() && !bassociatedItem)
    {
        if (pEffects->HasTargetEffect())
        {
            if (!pRangeMagicItems)
                this->pRangeMagicItems = new BSSimpleList<CombatMagicItem*>;
            this->pRangeMagicItems->Insert(pmagicItem, MagicItemListCompareFn);
        }
        else if (pEffects->HasTouchEffect())
        {
            if (!pMeleeMagicItems)
                this->pMeleeMagicItems = new BSSimpleList<CombatMagicItem*>;
            this->pMeleeMagicItems->Insert(pmagicItem, MagicItemListCompareFn);
        }
        return;
    }
    if (pEffects->HasTargetEffect() || pEffects->HasTouchEffect() || bassociatedItem)
    {
        delete pmagicItem;
        return;
    }
    if (IsBuffSpell(apMagicItem))
    {
        if (pChosenBuffMagic)
        {
            double dOld = pChosenBuffMagic->pMagicItem->GetCost(0);
            if (!(pmagicItem->pMagicItem->GetCost(0) > dOld))
                return;
            if (pmagicItem->pMagicItem->GetSpellType() == MagicSystem::POTION || pmagicItem->pEnchantedItem)
            {
                if (!pBackupBuffItems)
                    this->pBackupBuffItems = new BSSimpleList<CombatMagicItem*>;
                this->pBackupBuffItems->Insert(pChosenBuffMagic, MagicItemListCompareFn);
            }
            else
            {
                delete pChosenBuffMagic;
            }
        }
        pChosenBuffMagic = pmagicItem;
        return;
    }
    if (!pRestoreMagicItems)
        this->pRestoreMagicItems = new BSSimpleList<CombatMagicItem*>;
    this->pRestoreMagicItems->Insert(pmagicItem, MagicItemListCompareFn);
}

extern SettingT<GameSettingCollection> fRemoteCombatMissedAttack;

// Resolves one round of combat between an actor and its target without animations.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00618590 XB1.2.1 0x823A83C8 PC1.2 0x00618310 PC1.1 0x006096B0 PC1.0 0x00609840 XB1.0 ?.
void CombatController::PerformOneRoundofCombat(Actor* apAttacker)
{
    if (!apAttacker->GetCombatController())
        return;
    Actor* ptarget = apAttacker->GetCombatTarget();
    if (!ptarget || ptarget->IsDead(false))
    {
        apAttacker->StopCombat(ptarget);
        apAttacker->EndInterruptPackage();
        return;
    }
    if (ptarget == (Actor*)pPlayer)
        return;
    float fchance = (100.0f - apAttacker->GetActorValue(ActorValue::LUCK)) / fRemoteCombatMissedAttack.uValue.f;
    int irandom = Random();
    SInt32 iRoll = irandom % 100;
    if (fchance >= iRoll)
        return;
    float farmorpotential = ptarget->GetArmorRating() / 100.0f * (float)ptarget->GetActorValue(ActorValue::RESIST_NORMAL_WEAPONS);
    float fmagicresistance = ptarget->GetActorValue((ActorValue::Index)ActorValue::RESIST_MAGIC) + ptarget->GetActorValue(ActorValue::WILLPOWER) * 0.005f;
    float fweapondamage = 0.0f;
    float fSpellCost = 0.0f;
    if (!apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true))
    {
        float ffatiguedamage = 0.0f;
        CombatFormulas::CalcHandToHandDamage(apAttacker->GetActorValue((ActorValue::Index)ActorValue::HANDTOHAND), apAttacker->GetActorValue(ActorValue::LUCK), apAttacker->GetActorValue(ActorValue::STRENGTH),
            apAttacker->GetFatiguePercentage(), 1, fweapondamage, ffatiguedamage);
    }
    else
    {
        ItemChange* puseWeapon = apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true);
        TESObjectWEAP* pweapon;
        if (puseWeapon && (pweapon = dynamic_cast<TESObjectWEAP*>(puseWeapon->GetContainerObject())) != 0)
        {
            fweapondamage = apAttacker->GetCurrentAIProcess()->GetWeaponScore();
            if (fweapondamage <= 0.0f)
            {
                fweapondamage = CalcWeaponScore(apAttacker, apAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true));
                apAttacker->GetCurrentAIProcess()->SetWeaponScore(fweapondamage);
            }
        }
    }
    float fscore = fweapondamage / 100.0f;
    float fspelldamage = 0.0f;
    float fTouchCost = 0.0f;
    apAttacker->GetCombatController()->pMeleeMagic =
        apAttacker->GetCombatController()->ChooseOffensiveSpell(fSpellCost, CombatController::MELEE_MAGIC, apAttacker->GetCombatController()->bUseNoAreaSpells);
    apAttacker->GetCombatController()->pRangedMagic =
        apAttacker->GetCombatController()->ChooseOffensiveSpell(fTouchCost, CombatController::RANGED_MAGIC, apAttacker->GetCombatController()->bUseNoAreaSpells);
    bool bflag = true;
    ActorValue::Index eattackSkill;
    if (apAttacker->GetCombatController()->pMeleeMagic && !apAttacker->GetCombatController()->pRangedMagic)
        eattackSkill = apAttacker->GetCombatController()->pMeleeMagic->pMagicItem->GetAssociatedSkill();
    else if (!apAttacker->GetCombatController()->pMeleeMagic && apAttacker->GetCombatController()->pRangedMagic)
    {
        eattackSkill = apAttacker->GetCombatController()->pRangedMagic->pMagicItem->GetAssociatedSkill();
        fSpellCost = fTouchCost;
    }
    else if (apAttacker->GetCombatController()->pMeleeMagic && apAttacker->GetCombatController()->pRangedMagic)
    {
        if (fTouchCost > fSpellCost)
        {
            eattackSkill = apAttacker->GetCombatController()->pRangedMagic->pMagicItem->GetAssociatedSkill();
            fSpellCost = fTouchCost;
        }
        else
            eattackSkill = apAttacker->GetCombatController()->pMeleeMagic->pMagicItem->GetAssociatedSkill();
    }
    else
        bflag = false;
    if (bflag)
        fspelldamage = apAttacker->GetActorValue(eattackSkill) * fSpellCost / 100.0f;
    if (fscore - farmorpotential > fspelldamage - fmagicresistance)
        ptarget->DoDamage(fweapondamage, 0.0f, apAttacker);
    else
        ptarget->DoDamage(fSpellCost, 0.0f, apAttacker);
    if (ptarget->IsDead(false))
        apAttacker->GetCombatController()->RemoveTarget(ptarget);
}

extern SettingT<GameSettingCollection> fCombatMaxHoldScore;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006189E0 XB1.2.1 0x823AA698 PC1.2 0x00618760 PC1.1 0x00609A90 PC1.0 0x00609C20 XB1.0 ?.
void CombatController::RangeDecision(bool abJustCheckMagic)
{
    if (eCombatState != CombatController::DONE || !GetTarget())
        return;
#ifdef VIBLIVION
    if (!DecisionDue(this, DECIDE_RANGED, fTimer))
        return;
#endif
    if ((eManeuverState == CombatController::ADVANCE || eManeuverState == CombatController::STANDOFF || eManeuverState == CombatController::REPOSITION || eManeuverState == CombatController::ACQUIRE))
    {
        Actor* pActor = pAttacker;
        if (!CombatController::IsTargetWithinStrikeAngle(pActor, GetTarget(), 0))
            return;
    }
    eCurrentAttack = ANIM_GROUP_NONE;
    float fdistance = GetFacingTargetDistance();
    float fopt = 0.0f;
    float fmax = 0.0f;
    CombatController::GetRangedDistances(fopt, fmax);
    bool bmidAttack = TESAnimGroup::IsAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    bool bfollowThrough = pAttacker->GetAnimation()->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH;
    bool btargetAttacking = GetTarget()->IsAttacking();
    bool btargetRecoiling = GetTarget()->GetAnimAction() == ANIM_ACTION_RECOIL || GetTarget()->GetAnimAction() == ANIM_ACTION_STAGGER;
    bool btargetInCombat = GetTarget()->IsInCombat(true);
    bool btargetBlocking = GetTarget()->GetBlocked();
    TESObjectWEAP* pweapon = GetCurrentWeapon();
    bool bunusableStaff = false;
    bool bmeleeWeapon = false;
    bool bweaponStaff = false;
    if (pweapon)
    {
        ItemChange* pweaponItem = pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true);
        UInt8 ucType = (UInt8)pweapon->GetWeaponType();
        EnchantmentItem* pEnchantment = pweapon->GetFormEnchanting();
        if (ucType == 4 && pEnchantment)
        {
            EffectItemList* pList = pEnchantment;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            double dCharge = pweaponItem->GetItemCharge();
#else
            float dCharge = pweaponItem->GetItemCharge();
#endif
            if (pList->GetCost(0) > dCharge ||
                (GetTarget() && GetTarget()->MagicTarget::IsSpellTarget(pweapon->GetFormEnchanting())))
                bunusableStaff = true;
            bweaponStaff = true;
        }
        else if ((UInt8)pweapon->GetWeaponType() != WEAPON_MARKSMAN_BOW && (UInt8)pweapon->GetWeaponType() != WEAPON_STAFF)
            bmeleeWeapon = true;
    }
    if (!WithinAttackRange(fdistance, fmax, 0))
        return;
    float fattackScore = 0.0f;
    if ((IsRangeStrategy(GetStrategy())) && pweapon && !bmeleeWeapon && !bunusableStaff)
    {
        fattackScore = CombatFormulas::ChooseAttack(GetAttacker()->GetCombatStyle(), CombatController::GetAttackSkill(), GetAttacker()->GetActorValue(ActorValue::LUCK), btargetAttacking, 0,
            btargetRecoiling, GetTarget()->IsKnockedOut(), btargetBlocking);
    }
    float fcastScore = 0.0f;
    if (pRangedMagic && MagicTimer.Check(fTimer, 0) && ShouldCastHostile(pRangedMagic, 0, 0))
    {
        fcastScore = CombatFormulas::ChooseAttack(GetAttacker()->GetCombatStyle(),
            GetAttacker()->GetActorValue(pRangedMagic->pMagicItem->GetAssociatedSkill()),
            GetAttacker()->GetActorValue(ActorValue::LUCK), btargetAttacking, 0, btargetRecoiling, GetTarget()->IsKnockedOut(), 0);
    }
    if (!btargetInCombat && GetTarget() != (Actor*)pPlayer)
    {
        fattackScore += 100.0f;
        if (pRangedMagic && fcastScore > 0.0f)
            fcastScore += 100.0f;
    }
    bool blineOfSight = (fattackScore > 0.0f || fcastScore > 0.0f) ? bTargetLineOfSight : false;
    if (!pAttacker->GetCurrentAIProcess()->CanAttack() || !blineOfSight)
    {
        fattackScore = 0.0f;
        fcastScore = 0.0f;
    }
    if (bweaponStaff && !StaffTimer.Check(fTimer, 0))
        fattackScore = fcastScore;
    if (fcastScore > 0 && fattackScore > 0)
    {
        float fDiff = fabs(fcastScore - fattackScore);
        SInt32 iValueAdd = (SInt32)((SInt32)(fDiff + fDiff) - fDiff);
        if (iValueAdd)
        {
            if (fcastScore > fattackScore)
            {
                fcastScore -= Random() % iValueAdd;
                fattackScore += Random() % iValueAdd;
            }
            else
            {
                fcastScore += Random() % iValueAdd;
                fattackScore -= Random() % iValueAdd;
            }
        }
    }
    float fHold = 100.0f - (fattackScore > fcastScore ? fattackScore : fcastScore);
    if (fHold > fCombatMaxHoldScore.Float())
        fHold = fCombatMaxHoldScore.Float();
    if (this->eManeuverState == CombatController::IDLE || (bmidAttack && !bfollowThrough) || eLastCombatState == CombatController::HOLD)
        fHold = 0.0f;
    SInt32 isum = (SInt32)(fattackScore + fcastScore + fHold);
    if (isum <= 0)
        isum = 100;
    float fdieRoll = Random() % isum;
    if (fattackScore > fdieRoll && fattackScore >= fcastScore)
    {
        if (bBlocking)
        {
            pAttacker->SetBlock(false);
            if (this->eCombatState == CombatController::BLOCK)
            {
                this->eLastCombatState = CombatController::BLOCK;
                eCombatState = CombatController::DONE;
            }
        }
        if (!GetTarget()->Get3D())
            return;
        CheckPoisonWeapon();
        if (!(*fCombatSpeakAttackChance.GetFloatPtr() < Random() / 32767.0f))
            pAttacker->CombatVocalization(GetTarget(), 0, 0);
        StartAttack(ANIM_GROUP_ATTACK_BOW, 0);
        if (!bunusableStaff)
            return;
        float fDuration = *fCombatStaffTimer.GetFloatPtr();
        StaffTimer.Reset(fTimer, fDuration, -1.0f);
        return;
    }
    if (fattackScore + fcastScore > fdieRoll && fcastScore > fattackScore && !bmidAttack)
    {
        if (bBlocking)
        {
            pAttacker->SetBlock(false);
            if (eCombatState == CombatController::BLOCK)
            {
                this->eLastCombatState = CombatController::BLOCK;
                eCombatState = CombatController::DONE;
            }
        }
        if (!CastCombatMagic(pRangedMagic, static_cast<MagicTarget*>(GetTarget())))
            return;
        SetCombatState(ATTACK);
        float fDuration = *fAIMagicTimer.GetFloatPtr();
        MagicTimer.Reset(fTimer, fDuration, -1.0f);
        return;
    }
    if (this->eLastCombatState == CombatController::HOLD)
        return;
    SetCombatState(HOLD);
    float fmeleeTargetTime = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetHoldMinTime(),
        pAttacker->GetCombatStyle()->GetHoldMaxTime());
    MeleeTimer.Reset(fTimer, fmeleeTargetTime, -1.0f);
}

extern SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00620290 XB1.2.1 0x823A9948 PC1.2 0x00620010 PC1.1 0x0060EE50 PC1.0 0x0060EFE0 XB1.0 ?.
#ifdef VIBLIVION
// The combat AI rolls its dice to attack, hold or leap each time it is asked, which is every frame: tuned for 30 frames
// a second, at 144 it attacks nearly five times as often and power attacks back to back. Each decision is made at
// most 30 times a second, as the game was made for, whatever the frame rate.
SettingT<INISettingCollection> bCombatDecisionRate("bCombatDecisionRate:Gameplay", true);

static bool DecisionDue(const void* apController, int aiKind, float afNow)
{
    if (!bCombatDecisionRate.uValue.b)
        return true;
    static std::unordered_map<const void*, float> s_akLast[8];
    std::unordered_map<const void*, float>& rLast = s_akLast[aiKind];
    if (rLast.size() > 2048)
        rLast.clear();
    auto it = rLast.find(apController);
    if (it != rLast.end() && afNow >= it->second && afNow - it->second < 1.0f / 30.0f)
        return false;
    rLast[apController] = afNow;
    return true;
}
#endif

void CombatController::MeleeDecision(bool abJustCheckMagic)
{
    if (eCombatState != CombatController::DONE || !GetTarget())
        return;
#ifdef VIBLIVION
    if (!DecisionDue(this, DECIDE_MELEE, fTimer))
        return;
#endif
    eCurrentAttack = ANIM_GROUP_NONE;
    float fdistance = GetFacingTargetDistance();
    bool bForce = abJustCheckMagic;
    float freach;
    if (bForce)
    {
        Actor* pActor = pAttacker;
        freach = pActor->GetReach() * pActor->GetScale();
    }
    else
        freach = GetCurrentAttackReach();
    bool bmidAttack = TESAnimGroup::IsAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_RIGHT_ARM));
    bool bpostAttack = pAttacker->GetAnimation()->GetGroupAction(AGS_RIGHT_ARM) == AGA_ATTACK_SWITCH;
    bool bfollowThrough = pAttacker->GetAnimAction() == ANIM_ACTION_ATTACK_FOLLOW_THROUGH;
    bool brecoiling = pAttacker->GetAnimAction() == ANIM_ACTION_RECOIL || pAttacker->GetAnimAction() == ANIM_ACTION_STAGGER;
    bool btargetAttacking = GetTarget()->IsAttacking();
    bool btargetPostAttack = GetTarget()->GetAnimAction() == ANIM_ACTION_ATTACK_FOLLOW_THROUGH;
    bool btargetRecoiling = GetTarget()->GetAnimAction() == ANIM_ACTION_RECOIL || GetTarget()->GetAnimAction() == ANIM_ACTION_STAGGER;
    bool btargetInCombat = GetTarget()->IsInCombat(true);
    bool btargetBlocking = GetTarget()->GetBlocked();
    GetCurrentWeapon();
    if (!WithinAttackRange(fdistance, freach, 0))
        return;
    ItemChange* pshieldItem = pAttacker->GetCurrentAIProcess()->GetCurrentShield(true);
    float fattackScore = 0.0f;
    bool bmagicAndHandToHand = bForce && !GetCurrentWeapon();
    if ((!bForce && (GetCurrentWeapon() || GetStrategy() == CombatController::HANDTOHAND)) || bmagicAndHandToHand)
    {
        Actor* pTarget = GetTarget();
        Actor* pActor = pAttacker;
        fattackScore = CombatFormulas::ChooseAttack(pActor->GetCombatStyle(), CombatController::GetAttackSkill(), pActor->GetActorValue(ActorValue::LUCK), btargetAttacking,
            GetStrategy() == CombatController::HANDTOHAND, btargetRecoiling, pTarget->IsKnockedOut(), btargetBlocking);
    }
    float fcastScore = 0.0f;
    if (pMeleeMagic && MagicTimer.Check(fTimer, 0) &&
        ShouldCastHostile(pMeleeMagic, 0, 0))
    {
        Actor* pTarget = GetTarget();
        Actor* pActor = pAttacker;
        fcastScore = CombatFormulas::ChooseAttack(pActor->GetCombatStyle(),
            pActor->GetActorValue(pMeleeMagic->pMagicItem->GetAssociatedSkill()),
            pActor->GetActorValue(ActorValue::LUCK), btargetAttacking, 0, btargetRecoiling, pTarget->IsKnockedOut(), 0);
    }
    if (!btargetInCombat && GetTarget() != (Actor*)pPlayer)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fattackScore += 100.0f;
#else
        fattackScore += 100.0;
#endif
        if (pMeleeMagic && fcastScore > 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fcastScore += 100.0f;
#else
            fcastScore += 100.0;
#endif
    }
    Actor* pActor = pAttacker;
    float fblockScore = CombatFormulas::ChooseBlock(pActor->GetCombatStyle(), pActor->GetActorValue((ActorValue::Index)ActorValue::BLOCK), pActor->GetActorValue(ActorValue::LUCK),
        pshieldItem != 0, btargetAttacking);
    if (bfollowThrough)
        fcastScore = 0.0f;
    if (GetTarget()->IsParalyzed() || GetTarget()->IsKnockedOut() || GetTarget()->IsUnConscious() ||
        GetTarget()->IsSleeping() || GetTarget()->IsRestrained() || !GetTarget()->IsWeaponDrawn())
        fblockScore = 0.0f;
    float fBest;
    bool bcanAttack = ((bmidAttack && fcastScore < fattackScore) || pAttacker->GetCurrentAIProcess()->CanAttack()) && bTargetLineOfSight;
    if (!bcanAttack)
    {
        fattackScore = 0.0f;
        fcastScore = 0.0f;
        if (!bTargetLineOfSight)
            fblockScore = 0.0f;
        fBest = fattackScore;
    }
    else
    {
        if (fcastScore > 0.0f && fattackScore > 0.0f)
        {
            float fDiff = fabs(fcastScore - fattackScore);
            SInt32 iValueAdd = (SInt32)((SInt32)(fDiff + fDiff) - fDiff);
            if (iValueAdd)
            {
                if (fcastScore > fattackScore)
                {
                    fcastScore = fcastScore - (double)(Random() % iValueAdd);
                    fattackScore = Random() % iValueAdd + fattackScore;
                }
                else
                {
                    fcastScore = Random() % iValueAdd + fcastScore;
                    fattackScore = fattackScore - (double)(Random() % iValueAdd);
                }
            }
            fBest = fattackScore < fcastScore ? fcastScore : fattackScore;
        }
        else
            fBest = fcastScore > 0.0f ? fcastScore : fattackScore;
    }
    if ((bmidAttack && !bpostAttack) || eManeuverState == CombatController::ADVANCE || brecoiling)
        fblockScore = 0.0f;
    if (!pAttacker->GetAnimation() || !pAttacker->GetAnimation()->GroupLoaded(0x1B))
        fblockScore = 0.0f;
    if ((!pshieldItem && GetTarget()->GetCurrentAIProcess()->IsCurrentWeaponBow()) || GetTarget()->GetCurrentAIProcess()->IsCurrentWeaponStaff())
        fblockScore = 0.0f;
    if (pshieldItem && fblockScore > 0.0f && pshieldItem->GetItemHealth(false) <= 0.0f)
        fblockScore = 0.0f;
    double dTotal = fBest + fblockScore;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fHold = 100.0f - dTotal > fCombatMaxHoldScore.Float() ? fCombatMaxHoldScore.Float() : 100.0f - dTotal;
#else
    float fHold = 100.0 - dTotal > fCombatMaxHoldScore.Float() ? fCombatMaxHoldScore.Float() : 100.0 - dTotal;
#endif
    if (this->eManeuverState == CombatController::IDLE)
        fHold = 0.0f;
    if (bmidAttack && !bpostAttack)
        fHold = 0.0f;
    if (eLastCombatState == CombatController::HOLD)
        fHold = 0.0f;
    SInt32 isum = (SInt32)(dTotal + fHold);
    if (isum <= 0)
        isum = 100;
    float fdieRoll = Random() % isum;
    if (fdieRoll < fBest && fattackScore >= fcastScore)
    {
        if (bBlocking)
        {
            pAttacker->SetBlock(false);
            if (this->eCombatState == CombatController::BLOCK)
            {
                this->eLastCombatState = CombatController::BLOCK;
                eCombatState = CombatController::DONE;
            }
        }
        bool bdoPowerAttack = false;
        bool bswitchAttack = false;
        ANIM_GROUP_ENUM eattack = SelectAttack(bmidAttack, fdistance, freach, btargetAttacking, btargetPostAttack, btargetRecoiling, bdoPowerAttack, bswitchAttack);
        if (eattack == 0xFF || bAlliesBlockTarget || !GetTarget()->Get3D())
            return;
        CheckPoisonWeapon();
        float fChance = bdoPowerAttack ? *fCombatSpeakPowerAttackChance.GetFloatPtr() : *fCombatSpeakAttackChance.GetFloatPtr();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (Random() / 32767.0f <= fChance)
#else
        if (Random() / 32767.0 <= fChance)
#endif
        {
            Actor* pActor = pAttacker;
            if (bdoPowerAttack)
                pActor->CombatVocalization(GetTarget(), 10, 0);
            else
                pActor->CombatVocalization(GetTarget(), 0, 0);
        }
        StartAttack(eattack, bswitchAttack);
        return;
    }
    if (fBest > fdieRoll && fcastScore > fattackScore && !bmidAttack)
    {
        if (bBlocking)
        {
            pAttacker->SetBlock(false);
            if (eCombatState == CombatController::BLOCK)
            {
                this->eLastCombatState = CombatController::BLOCK;
                eCombatState = CombatController::DONE;
            }
        }
        if (!CastCombatMagic(pMeleeMagic, GetTarget()))
            return;
        MagicTimer.Reset(fTimer, *fAIMagicTimer.GetFloatPtr(), -1.0f);
        return;
    }
    if (fblockScore > 0.0f && dTotal > fdieRoll)
    {
        pAttacker->SetBlock(true);
        SetCombatState(BLOCK);
        return;
    }
    if (this->eLastCombatState == CombatController::HOLD)
        return;
    SetCombatState(HOLD);
    float fmeleeTargetTime = CombatFormulas::GetRandomBetween(pAttacker->GetCombatStyle()->GetHoldMinTime(),
        pAttacker->GetCombatStyle()->GetHoldMaxTime());
    MeleeTimer.Reset(fTimer, fmeleeTargetTime, -1.0f);
}

// Keeps or drops the actor's block depending on the target's attack.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006191B0 XB1.2.1 0x823AB9E0 PC1.2 0x00618F30 PC1.1 0x0060A1D0 PC1.0 0x0060A360 XB1.0 ?.
void CombatController::CheckStopBlocking()
{
    if (pAttacker->GetAnimation() && pAttacker->GetAnimation()->GetCurrentSequence(AGS_LEFT_ARM))
    {
        if (((NiControllerSequence*)pAttacker->GetAnimation()->GetCurrentSequence(AGS_LEFT_ARM))->GetState() != 1)
            return;
    }
    if (!bBlocking && eCombatState != CombatController::BLOCK)
        return;
    if (!GetTarget() || eCurrentStrategy == CombatController::CALMED)
    {
        if (pAttacker->GetBlocked())
            pAttacker->SetBlock(0);
        bBlocking = 0;
        if (GetCombatState() == BLOCK)
            SetCombatState(DONE);
        return;
    }
    {
        bool btargetAttacking = GetTarget()->IsAttacking();
        bool btargetPostAttack = GetTarget()->GetAnimAction() == ANIM_ACTION_ATTACK_FOLLOW_THROUGH;
        bool btargetBlocking = 0;
        if (GetTarget()->GetCombatController())
            btargetBlocking = GetTarget()->GetCombatController()->bBlocking;
        float fdistance = GetFacingTargetDistance();
        float freach = GetCurrentAttackReach();
        UInt8 bTargetUnk4E = GetTarget()->GetCurrentAIProcess()->IsCurrentWeaponBow();
        bool btargetDown = GetTarget()->IsParalyzed() || GetTarget()->IsKnockedOut() || GetTarget()->IsUnConscious()
            || GetTarget()->IsSleeping() || GetTarget()->IsRestrained();
        if (!(fdistance > freach) && !btargetDown && btargetPostAttack == btargetDown && !btargetBlocking)
        {
#ifdef VIBLIVION
            if (pAttacker->GetBlocked() && !DecisionDue(this, DECIDE_STOP_BLOCK, fTimer))
                return;   // keeps blocking until the next roll
#endif
            if (Random() % 100 >= 5 || (btargetAttacking != btargetBlocking && bTargetUnk4E == btargetBlocking))
            {
                if (pAttacker->GetBlocked())
                    return;
            }
        }
    }
    if (pAttacker->GetBlocked())
        pAttacker->SetBlock(0);
    bBlocking = 0;
    if (GetCombatState() == BLOCK)
        SetCombatState(DONE);
}

extern SettingT<GameSettingCollection> fCombatMonitorBuffsTimer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0061D7E0 XB1.2.1 0x823B15F8 PC1.2 0x0061D560 PC1.1 0x0060E4F0 PC1.0 0x0060E680 XB1.0 ?.
void CombatController::HandleBuff()
{
    if (eCurrentStrategy != CombatController::BUFF)
        return;
    float fStandoff = pAttacker->GetCombatStyle()->GetBuffStandoffDistance();
    if (fStandoff > 0 && IsStandingOff())
        return;
    bool bAttacking = TESAnimGroup::IsAttackAction(pAttacker->GetAnimation()->GetGroup(AGS_LEFT_ARM));
    if (pBuffMagic)
    {
        if (!(MagicTimer.Check(fTimer, 0)))
            return;
        if (bAttacking)
            return;
        if (fStandoff > 0 && pBuffMagic != pChosenBoundArmorMagic && pBuffMagic != pChosenBoundWeaponMagic && pBuffMagic != pChosenSummoningMagic && GetFacingTargetDistance() < fStandoff)
        {
            bUnableToBuffStandoff = 1;
        }
        else
        {
            bool bCast = CastCombatMagic(pBuffMagic, 0);
            bUnableToBuffStandoff = 0;
            if (!bCast)
                return;
        }
        CombatTimer* timer = &MonitorBuffsTimer;
        float fTime = fTimer;
        float fDuration = *fCombatMonitorBuffsTimer.GetFloatPtr();
        timer->Reset(fTime, fDuration, -1.0f);
        float fMagicTime = fTimer;
        float fMagicDuration = *fAIMagicTimer.GetFloatPtr();
        MagicTimer.Reset(fMagicTime, fMagicDuration, -1.0f);
        pBuffMagic = 0;
        if (this->eCurrentStrategy != CombatController::NONE)
            fCurrentAttackReach = -1.0f;
        eCurrentStrategy = CombatController::NONE;
        SetManeuverState(ENGAGE);
    }
    else
    {
        if (bAttacking)
            return;
        if (pAttacker->GetCurrentSpell())
            return;
        if (eCurrentStrategy != CombatController::NONE)
            this->fCurrentAttackReach = -1.0f;
        eCurrentStrategy = CombatController::NONE;
        SetManeuverState(ENGAGE);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00624480 XB1.2.1 0x823A62B0 PC1.2 0x00624200 PC1.1 0x00613000 PC1.0 0x00613190 XB1.0 ?.
void CombatController::FirstUpdate()
{
    DeterminePowerAttackDeltas();
    Actor* pActor = pAttacker;
    bCanReachTarget = true;
    bool bHasGroup = false;
    UInt16 usGroup = pActor->GetAnimGroup(ANIM_GROUP_EQUIP, 0, true);
    if (usGroup)
    {
        Animation* pAnim = pActor->GetAnimation();
        AnimSequenceBase* pSequences;
        if (pAnim && pAnim->GetAnimSequenceMap()->GetAt(usGroup, pSequences))
            bHasGroup = true;
    }
    bHasHandToHandEquip = bHasGroup;
    BaseProcess* pProcess;
    if (pAttacker && (pProcess = pAttacker->GetCurrentAIProcess()) != 0 && pProcess->GetCurrentWeapon(true))
    {
        ItemChange* pWeaponChange = pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(true);
        if (pWeaponChange->GetContainerObject())
        {
            TESObjectWEAP* pweapon = (TESObjectWEAP*)pWeaponChange->GetContainerObject();
            UInt8 uiType = pweapon->GetWeaponType();
            if (uiType == 5 || uiType == 4)
            {
                bNoRangedWeapon = 0;
                ItemChange* pchange = GetBestWeapon(true);
                if (pchange)
                    delete pchange;
                else
                    bNoMeleeWeapon = 1;
                UpdatePeriodicItems(0);
                return;
            }
            bNoMeleeWeapon = 0;
            ItemChange* pchange = GetBestWeapon(true);
            if (pchange)
            {
                delete pchange;
                UpdatePeriodicItems(0);
                return;
            }
            bNoRangedWeapon = 1;
            UpdatePeriodicItems(0);
            return;
        }
    }
    bNoMeleeWeapon = 1;
    bNoRangedWeapon = 1;
    UpdatePeriodicItems(0);
}

// Ends blocking once the shield or weapon is gone or the target attacks.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0061C550 XB1.2.1 0x823AB7E8 PC1.2 0x0061C2D0 PC1.1 0x0060D080 PC1.0 0x0060D210 XB1.0 ?.
void CombatController::HandleBlock()
{
    if (eCombatState != CombatController::BLOCK)
        return;
    if (!pAttacker->GetBlocked())
    {
        SetCombatState(DONE);
    }
    ItemChange* pshieldItem = pAttacker->GetCurrentAIProcess()->GetCurrentShield(1);
    ItemChange* pblockingItem = pshieldItem ? pshieldItem : pAttacker->GetCurrentAIProcess()->GetCurrentWeapon(1);
    if (!pblockingItem)
        return;
    bool braiseOrLower = false;
    if (pAttacker->GetAnimation() && pAttacker->GetAnimation()->GetCurrentSequence(AGS_LEFT_ARM)
        && pAttacker->GetAnimation()->GetCurrentSequence(AGS_LEFT_ARM)->GetState() != 1)
        braiseOrLower = true;
    float fcondition = pblockingItem->GetItemHealth(0);
    if (fcondition <= 0.0f && !braiseOrLower)
    {
        pAttacker->SetBlock(0);
        SetCombatState(DONE);
        return;
    }
    bool brecoiling = GetTarget() ? GetTarget()->GetAnimAction() == ANIM_ACTION_RECOIL : false;
    if (brecoiling)
    {
        if (!braiseOrLower)
        {
            pAttacker->SetBlock(0);
            SetCombatState(DONE);
            AttackDecision();
        }
        return;
    }
    if (!braiseOrLower)
        CheckStopBlocking();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00616190 XB1.2.1 0x823B58C8 PC1.2 0x00615F10 PC1.1 0x00606370 PC1.0 0x00606500 XB1.0 ?.
void CombatController::AddTarget(Actor* apTarget, SInt32 iPriority, bool abHighPriority, float afDamageDone, float afDamageTaken)
{
    if (!apTarget)
        return;
    Actor* pActor = pAttacker;
    if (apTarget == pActor)
        return;
    BaseProcess* pProcess = apTarget->GetCurrentAIProcess();
    if (pProcess && pProcess->GetCommandingActor() == pActor)
        return;
    if (!pAttacker->GetActorValue(ActorValue::SPEED))
    {
        float ffudge = pAttacker->GetReach() * 0.25;
        float fdistance = pAttacker->GetDistanceFromReference(apTarget, false);
        if (fdistance > pAttacker->GetReach() + ffudge)
            return;
    }
    if (IsActoraCombatTarget(apTarget))
        return;
    if (apTarget == pPlayer)
    {
        bHasEngagedPlayer = 0;
        bHasHandledPlayerYield = 0;
    }
    CombatTarget* pNewTarg = (CombatTarget*)FormHeap_Allocate(sizeof(CombatTarget));
    pNewTarg->SetPriority((UInt32)iPriority);
    pNewTarg->pTargetActor = apTarget;
    pNewTarg->bHighPriority = abHighPriority;
    pNewTarg->fDamageDone = afDamageDone;
    pNewTarg->fDamagetaken = afDamageTaken;
    pTargetList->Insert(pNewTarg, TargetListCompareFn);
    if (apTarget == pPlayer)
        AddPCTarget();
    pPackLoc->SetLocReference(pTargetList->m_item->pTargetActor);
    pPackTarg->SetTargReference(pTargetList->m_item->pTargetActor);
    if (pAttacker->GetCombatController())
        UpdatePeriodicItems(1);
}

extern SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult;
float CeilF(float afValue);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006150E0 XB1.2.1 0x823AD158 PC1.2 0x00614E60 PC1.1 0x00605820 PC1.0 0x006059B0 XB1.0 ?.
bool CombatController::CheckSwitchTarget(bool abIgnoreCurrentTargetAccess)
{
    if (!abIgnoreCurrentTargetAccess && (!GetTarget() || !GetTarget()->IsSwimming() || pAttacker->IsSwimming() || pAttacker->FightsInWater()) && bCanReachTarget)
        return false;
    BSSimpleList<CombatTarget*>* plist = pTargetList;
    if (!plist)
        return false;
    CombatTarget* pcurrentTarget = plist->m_item;
    if (!pcurrentTarget || !plist->m_pkNext)
        return false;
    SInt32 iadjustedPriority = pcurrentTarget->GetPriority();
    if (!CanReachTarget())
        iadjustedPriority = (SInt32)CeilF(iadjustedPriority * fAICombatUnreachableTargetPriorityMult.uValue.f);
    if (!bTargetLineOfSight)
        iadjustedPriority = (SInt32)CeilF(iadjustedPriority * fAICombatNoTargetLOSPriorityMult.uValue.f);
    Actor* preachableTarget = 0;
    SInt32 imaxPriority = iadjustedPriority;
    for (BSSimpleList<CombatTarget*>* pNode = pTargetList->m_pkNext; pNode; )
    {
        CombatTarget* ptarget = pNode->m_item;
        pNode = pNode->m_pkNext;
        if (ptarget && ptarget->pTargetActor && (SInt32)ptarget->GetPriority() >= imaxPriority && ptarget != pcurrentTarget)
        {
            imaxPriority = ptarget->GetPriority();
            preachableTarget = ptarget->pTargetActor;
        }
    }
    if (!preachableTarget)
        return false;
    pcurrentTarget->SetPriority(iadjustedPriority);
    ChangeTargetPriority(preachableTarget, imaxPriority + 10);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612910 XB1.2.1 ? PC1.2 0x006125D0 PC1.1 0x00601CC0 PC1.0 0x00601D60 XB1.0 ?.
inline void CombatMovementRestrictions::SetCanMove(UInt16 asMoveMode, bool abValue)
{
    if (abValue)
        sRestrictedMoves &= ~asMoveMode;
    else
        sRestrictedMoves |= asMoveMode;
}

// Whether a magic item has any shield, fortify or resist effect.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006126B0 XB1.2.1 0x823B7E90 PC1.2 0x00612360 PC1.1 0x00602810 PC1.0 0x006028B0 XB1.0 ?.
bool CombatController::IsBuffSpell(MagicItem* apItem)
{
    bool bResult = false;
    if (apItem)
        bResult = HasAnyEffectID(apItem, 0x15,
        0x444C4853 /* SHLD */, 0x48535246 /* FRSH */, 0x48534946 /* FISH */,
        0x4853494C /* LISH */, 0x42414F46 /* FOAB */, 0x54414F46 /* FOAT */,
        0x41464F46 /* FOFA */, 0x45484F46 /* FOHE */, 0x4D4D4F46 /* FOMM */,
        0x4B534F46 /* FOSK */, 0x50534F46 /* FOSP */, 0x49445352 /* RSDI */,
        0x49465352 /* RSFI */, 0x52465352 /* RSFR */, 0x414D5352 /* RSMA */,
        0x574E5352 /* RSNW */, 0x41505352 /* RSPA */, 0x4F505352 /* RSPO */,
        0x48535352 /* RSSH */, 0x434C4652 /* RFLC */, 0x50534241 /* ABSP */);
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061DB00 XB1.2.1 0x823B1E60 PC1.2 0x0061D880 PC1.1 0x0060E7C0 PC1.0 0x0060E950 XB1.0 ?.
bool CombatController::StopCombat(Actor* apTarget)
{
    bool bend = false;
    if (apTarget)
    {
        pAttacker->RemoveFleeTarget(apTarget);
        RemoveTarget(apTarget);
        if (!pTargetList || pTargetList->IsEmpty())
            bend = true;
    }
    else
    {
        ClearTargetList();
        bend = true;
    }
    UInt32 uiManeuver = eManeuverState;
    if (uiManeuver == 2 || uiManeuver == 3)
    {
        StopMoving();
        if (eCurrentStrategy != CombatController::NONE)
            fCurrentAttackReach = -1.0f;
        this->eCurrentStrategy = CombatController::NONE;
    }
    else if (uiManeuver == 7)
    {
        {
            BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
            if (pprocess->GetRunOncePackage() && ((TESPackage*)pprocess->GetRunOncePackage())->GetPackType() != 0xC)
                pprocess->SetRunOncePackage(0);
        }
        if (eCurrentStrategy != CombatController::NONE)
            fCurrentAttackReach = -1.0f;
        this->eCurrentStrategy = CombatController::NONE;
    }
    else if (uiManeuver == 4)
    {
        SetManeuverState(ENGAGE);
        SetProcedure(PROCEDURE_COMBAT);
    }
    if (pAttacker->GetBlocked())
        pAttacker->SetBlock(0);
    if (bend)
    {
        SInt32 i;
        for (i = 0; i < 2; i++)
        {
            if (CombatInterrupt[i] == 0x2C)
                break;
        }
        BaseProcess* pprocess = pAttacker->GetCurrentAIProcess();
        if (i < 2)
            pprocess->SetProcedureIndexRunning(i);
        if (pChosenSummoningMagic && pChosenSummoningMagic->pMagicItem && !pAttacker->IsDead(false))
            pAttacker->MagicTarget::Dispel((MagicItem*)pChosenSummoningMagic->pMagicItem, 0, 0);
    }
    else if (GetTarget())
    {
        if (bHasSwitched && (!eCurrentStrategy || eCurrentStrategy == CombatController::MELEE_WEAPON || eCurrentStrategy == CombatController::MELEE_MAGIC))
            bHasSwitched = 0;
        PackageTarget* pPackageTarget = pPackTarg;
        pPackageTarget->SetTargReference(GetTarget());
        if (eCurrentStrategy != CombatController::NONE)
            this->fCurrentAttackReach = -1.0f;
        eCurrentStrategy = CombatController::NONE;
        if (bShowVerboseMessages)
        {
            Actor* pActor = pAttacker;
            Interface::PrintLine("%.20s is now fighting %s!", pActor->GetFullName(), GetTarget()->GetFullName());
        }
    }
    return bend;
}

// Draws the combat debug text of an actor in the left or right column: health, disposition and the state of its
// combat controller (strategy, maneuver, melee state, spells and target info).
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x0061A090 XB1.2.1 ? PC1.2 0x00619E10 PC1.1 0x006065C0 PC1.0 0x00606750 XB1.0 ?.
void CombatController::DisplayAttackerDebugText(Actor* apActor, Actor* apTarget, bool abLeft, SInt32 aiLineHeight, SInt32* apYLeft,
    SInt32* apYRight)
{
    char acBuffer[200];
    char acState[100];
    SInt32 iYLeft = *apYLeft;
    SInt32 iYRight = *apYRight;
    SInt32 iX;
    if (abLeft)
        iX = iDebugTextLeftRightOffset.uValue.i;
    else
        iX = 0x500 - iDebugTextLeftRightOffset.uValue.i;
    float fX = (float)iX;
    SInt32 iColor = (abLeft ? 0 : 1) * 2 + 1;
    SInt32 iY = abLeft ? iYLeft : iYRight;
    const char* apDirections[5];
    apDirections[0] = "NORMAL";
    apDirections[1] = "FORWARD";
    apDirections[2] = "BACK";
    apDirections[3] = "LEFT";
    apDirections[4] = "RIGHT";
    if (apActor->GetDisabled())
    {
        Interface::Print("DISABLED", fX, (float)iY, iColor, -1);
        iY += aiLineHeight;
    }
    else
    {
        if (apActor->IsOverEncumbered())
        {
            Interface::Print("OVER-ENCUMBERED", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
        }
        if (aiLineHeight >= 30)
        {
            sprintf(acBuffer, "HEALTH:%.2f/%d", (double)apActor->GetActorFloatValue(ActorValue::HEALTH), apActor->GetBaseActorValue(ActorValue::HEALTH));
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            sprintf(acBuffer, "FATIGUE:%.2f/%d", (double)apActor->GetActorFloatValue(ActorValue::FATIGUE),
                apActor->GetBaseActorValue(ActorValue::FATIGUE));
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            sprintf(acBuffer, "MAGICKA:%.2f/%d", (double)apActor->GetActorFloatValue(ActorValue::MAGICKA), apActor->GetBaseActorValue(ActorValue::MAGICKA));
        }
        else
            sprintf(acBuffer, "H:%.2f/%d F:%.2f/%d M:%.2f/%d", (double)apActor->GetActorFloatValue(ActorValue::HEALTH),
                apActor->GetBaseActorValue(ActorValue::HEALTH), (double)apActor->GetActorFloatValue(ActorValue::FATIGUE),
                apActor->GetBaseActorValue(ActorValue::FATIGUE), (double)apActor->GetActorFloatValue(ActorValue::MAGICKA),
                apActor->GetBaseActorValue(ActorValue::MAGICKA));
        Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
        iY += aiLineHeight;
        if (apTarget)
        {
            sprintf(acBuffer, "Disposition to Opponent: %d", apActor->GetDisposition(apTarget));
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
        }
        CombatController* pCombat = apActor->GetCombatController();
        if (apActor == pPlayer)
        {
            Interface::Print("Target is PLAYER. No AI info.", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
        }
        else if (pCombat)
        {
            if (pCombat->bInitializing)
            {
                sprintf(acBuffer, "INITIALIZING (%d)", (SInt8)pCombat->cUpdateFrame);
                Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
            if (apTarget)
            {
                sprintf(acBuffer, "Distance: %.2f Position: %.2fdeg", (double)pCombat->GetFacingTargetDistance(),
                pCombat->GetCombatPosition() * 57.2957763671875);
                Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
            UInt32 uiStrategy = pCombat->eCurrentStrategy;
            if (uiStrategy == 2 || uiStrategy == 4)
            {
                float fMax = 0.0f;
                float fOptimal = 0.0f;
                pCombat->GetRangedDistances(fOptimal, fMax);
                sprintf(acBuffer, "Attack Range: %.2f(optimal) %.2f(max)", (double)fOptimal, (double)fMax);
            }
            else
                sprintf(acBuffer, "Attack Reach: %.2f", (double)pCombat->GetCurrentAttackReach());
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            UInt32 uiMelee = pCombat->GetCombatState();
            UInt32 uiManeuver = pCombat->GetManeuverState();
            const char* pName;
            switch (uiStrategy)
            {
            case 0: pName = "HAND TO HAND"; break;
            case 1: pName = "MELEE_WEAPON"; break;
            case 2: pName = "RANGED_WEAPON"; break;
            case 3: pName = "MELEE_MAGIC"; break;
            case 4: pName = "RANGED_MAGIC"; break;
            case 5: pName = "YIELD"; break;
            case 6: pName = "POST_YIELD"; break;
            case 7: pName = "FLEE"; break;
            case 0xC: pName = "SWIM_FLEE"; break;
            case 8: pName = "BUFF"; break;
            case 9: pName = "RESTORE"; break;
            case 0xA: pName = "SWITCH"; break;
            case 0xB: pName = "CALMED"; break;
            case 0xD: pName = "NONE"; break;
            default: pName = "UNKNOWN"; break;
            }
            sprintf(acBuffer, "Strategy: %s", pName);
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            UInt32 uiFlags = (UInt16)apActor->GetCurrentAIProcess()->GetMoveMode();
            acState[0] = 0;
            memset(acState + 1, 0, sizeof(acState) - 1);
            switch (uiManeuver)
            {
            case 2:
            {
                const char* pDir;
                if (uiFlags & 1)
                    pDir = " FORWARD ";
                else if (uiFlags & 2)
                    pDir = " BACKWARD ";
                else if (uiFlags & 4)
                    pDir = " LEFT ";
                else if (uiFlags & 8)
                    pDir = " RIGHT ";
                else
                    pDir = "";
                sprintf(acState, "%s %.2f/%.2f", pDir, (double)(pCombat->fTimer - pCombat->ManeuverTimer.fStartTime),
                    (double)pCombat->ManeuverTimer.fTargetTime);
                break;
            }
            case 1:
            case 0xB:
                sprintf(acState, "%.2f/%.2f", (double)(pCombat->fTimer - pCombat->ManeuverTimer.fStartTime), (double)pCombat->ManeuverTimer.fTargetTime);
                break;
            case 3:
                sprintf(acState, "%.2f/%.2f", (double)(pCombat->fTimer - pCombat->CloseTimer.fStartTime),
                    (double)pCombat->CloseTimer.fTargetTime);
                break;
            case 4:
            {
                sprintf(acState, "%.2f/%.2f pkg radius/tgt val: %d/%d", (double)(pCombat->fTimer - pCombat->AdvanceTimer.fStartTime), (double)pCombat->AdvanceTimer.fTargetTime,
                    pCombat->GetPackageLocation()->GetRadius(), pCombat->GetPackageTarget()->GetTargValue());
                break;
            }
            case 0xE:
            case 0x10:
                sprintf(acState, "range %.2f", (double)pCombat->GetAttacker()->GetCombatStyle()->GetBuffStandoffDistance());
                break;
            default:
                acState[0] = 0;
                break;
            }
            switch (uiManeuver)
            {
            case 0: pName = "ENGAGE"; break;
            case 0xA: pName = "RANGED_ALERT"; break;
            case 0xF: pName = "MELEE_ALERT"; break;
            case 0xB: pName = "ON_STATION"; break;
            case 0xC: pName = "REPOSITION"; break;
            case 1: pName = "IDLE"; break;
            case 2: pName = "DODGE"; break;
            case 3: pName = (uiFlags & 1) ? "CLOSE FORWARD" : "CLOSE BACKWARD"; break;
            case 4: pName = "ADVANCE"; break;
            case 5: pName = "WITHDRAW"; break;
            case 6: pName = "TAKE_COVER"; break;
            case 7: pName = "ACQUIRE"; break;
            case 0xE: pName = "STANDOFF"; break;
            case 0x10: pName = "STANDOFF (backup)"; break;
            case 0xD: pName = "DISARMED"; break;
            case 8: pName = "RUN_AWAY"; break;
            default: pName = "UNKNOWN"; break;
            }
            sprintf(acBuffer, "Maneuver: %s %s", pName, acState);
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            if (pCombat->bTurning)
            {
                Interface::Print("Playing turning animation", fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
            switch (uiMelee)
            {
            case 0:
            {
                const char* pDir;
                switch (pCombat->eCurrentAttack)
                {
                case ANIM_GROUP_ATTACK_LEFT: pDir = "LEFT"; break;
                case ANIM_GROUP_ATTACK_RIGHT: pDir = "RIGHT"; break;
                case ANIM_GROUP_ATTACK_NORMAL_POWER: pDir = "NORMAL POWER"; break;
                case ANIM_GROUP_ATTACK_FORWARD_POWER: pDir = "FORWARD POWER"; break;
                case ANIM_GROUP_ATTACK_BACK_POWER: pDir = "BACK POWER"; break;
                case ANIM_GROUP_ATTACK_LEFT_POWER: pDir = "LEFT POWER"; break;
                case ANIM_GROUP_ATTACK_RIGHT_POWER: pDir = "RIGHT POWER"; break;
                default: pDir = ""; break;
                }
                strcpy(acState, pDir);
                pName = "ATTACK";
                break;
            }
            case 2:
                sprintf(acState, "%.2f/%.2f", (double)(pCombat->fTimer - pCombat->MeleeTimer.fStartTime), (double)pCombat->MeleeTimer.fTargetTime);
                pName = "HOLD";
                break;
            default:
                acState[0] = 0;
                if (uiMelee == 1)
                    pName = "BLOCK";
                else if (uiMelee == 3)
                    pName = "DONE";
                else
                    pName = "UNKNOWN";
                break;
            }
            sprintf(acBuffer, "Melee: %s %s", pName, acState);
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            Interface::Print("Selected Spells", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            CombatController::DisplayMagicDebugText(pCombat->pRangedMagic, "Ranged", abLeft, aiLineHeight, &iY);
            CombatController::DisplayMagicDebugText(pCombat->pMeleeMagic, "Melee", abLeft, aiLineHeight, &iY);
            CombatController::DisplayMagicDebugText(pCombat->pRestoreMagic, "Restoration", abLeft, aiLineHeight, &iY);
            CombatController::DisplayMagicDebugText(pCombat->pChosenBoundArmorMagic, "Bound Armor", abLeft, aiLineHeight, &iY);
            CombatController::DisplayMagicDebugText(pCombat->pChosenBoundWeaponMagic, "Bound Weapon", abLeft, aiLineHeight, &iY);
            CombatController::DisplayMagicDebugText(pCombat->pChosenBuffMagic, "Buff", abLeft, aiLineHeight, &iY);
            CombatController::DisplayMagicDebugText(pCombat->pChosenSummoningMagic, "Summoning", abLeft, aiLineHeight, &iY);
            BSSimpleList<CombatMagicItem*>* pList = pCombat->pRangeMagicItems;
            Interface::Print("Available Spells", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            while (pList && !pList->IsEmpty())
            {
                CombatController::DisplayMagicDebugText(pList->GetItem(), "Ranged", abLeft, aiLineHeight, &iY);
                pList = pList->GetNext();
            }
            pList = pCombat->pMeleeMagicItems;
            while (pList && !pList->IsEmpty())
            {
                CombatController::DisplayMagicDebugText(pList->GetItem(), "Melee", abLeft, aiLineHeight, &iY);
                pList = pList->GetNext();
            }
            pList = pCombat->pRestoreMagicItems;
            while (pList && !pList->IsEmpty())
            {
                CombatController::DisplayMagicDebugText(pList->GetItem(), "Restore", abLeft, aiLineHeight, &iY);
                pList = pList->GetNext();
            }
            pList = pCombat->pBackupBuffItems;
            while (pList && !pList->IsEmpty())
            {
                CombatController::DisplayMagicDebugText(pList->GetItem(), "Backup Buffs", abLeft, aiLineHeight, &iY);
                pList = pList->GetNext();
            }
            if (pCombat->HasForwardPowerAttacks())
            {
                float* pRanges = (float*)pCombat->fPowerAttackRanges;
                for (SInt32 i = 0; i < 5; i++)
                {
                    if (0.0f < pRanges[i])
                    {
                        sprintf(acBuffer, "%s Power Attack Range: %.2f", apDirections[i], (double)pRanges[i]);
                        Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
                        iY += aiLineHeight;
                    }
                }
            }
            if (apTarget)
            {
                Interface::Print(pCombat->bTargetLineOfSight ? "Can see main target" : "Cannot see main target", fX, (float)iY,
                    iColor, -1);
                iY += aiLineHeight;
                if (pCombat->bTargetLineOfSight)
                {
                    switch (pCombat->eTargetSegmentInView)
                    {
                    case ACTOR_SEGMENT_INVIEW_BOTTOM:
                        sprintf(acBuffer, "\tBottom Segment in view");
                        break;
                    case ACTOR_SEGMENT_INVIEW_MIDDLE:
                        sprintf(acBuffer, "\tMiddle Segment in view");
                        break;
                    case ACTOR_SEGMENT_INVIEW_TOP:
                        sprintf(acBuffer, "\tTop Segment in view");
                        break;
                    default:
                        sprintf(acBuffer, "\tNo Segment in view");
                        break;
                    }
                    Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
                    iY += aiLineHeight;
                }
                if (pCombat->bAlliesBlockTarget)
                {
                    Interface::Print("An ally blocks the main target", fX, (float)iY, iColor, -1);
                    iY += aiLineHeight;
                }
                if (pCombat->bProjectileBlocked)
                {
                    Interface::Print("The last arrow hit an obstruction on the way to the target", fX, (float)iY, iColor,
                        -1);
                    iY += aiLineHeight;
                }
                if (!pCombat->CanReachTarget())
                {
                    Interface::Print("Cannot path to target", fX, (float)iY, iColor, -1);
                    iY += aiLineHeight;
                }
                if (pCombat->bUseNoAreaSpells)
                {
                    Interface::Print("Don't use area spells, allies too close", fX, (float)iY, iColor, -1);
                    iY += aiLineHeight;
                }
            }
            if (pCombat->bRangedAllyWantsToShoot)
            {
                sprintf(acBuffer, "In the way: %.2f/%.2f", (double)(pCombat->fTimer - pCombat->InTheWayTimer.fStartTime),
                    (double)pCombat->InTheWayTimer.fTargetTime);
                Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
            UInt16 usRestrictions = pCombat->MovementRestrictions.sRestrictedMoves;
            if (usRestrictions && uiManeuver != 4 && uiManeuver != 7 && uiManeuver != 9 && uiManeuver != 8)
            {
                sprintf(acBuffer, "Movement Restrictions: L:%s R:%s F:%s B:%s", ((usRestrictions & 0x4) ? true : false) ? "N" : "Y",
                    ((usRestrictions & 0x8) ? true : false) ? "N" : "Y", usRestrictions & 1 ? "N" : "Y",
                    ((usRestrictions & 0x2) ? true : false) ? "N" : "Y");
                Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
            if (pCombat->MovementRestrictions.bReset)
            {
                Interface::Print("Reset Movement restrictions", fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
            sprintf(acBuffer, "Detection level on current target: %d (%s)", pCombat->iLastDetectionLevel,
                pCombat->iLastDetectionLevel > 0 ? "" : "UNDETECTED");
            Interface::Print(acBuffer, fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
            if (pCombat->bUnableToBuffStandoff)
            {
                Interface::Print("Unable to buff standoff, don't bother next time", fX, (float)iY, iColor, -1);
                iY += aiLineHeight;
            }
        }
        if (apActor->IsKnockedOut())
        {
            Interface::Print("KNOCKED DOWN/OUT", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
        }
        if (apActor->GetAnimAction() == ANIM_ACTION_RECOIL)
        {
            Interface::Print("RECOILING", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
        }
        if (apActor->IsSurfacing())
        {
            Interface::Print("SURFACING", fX, (float)iY, iColor, -1);
            iY += aiLineHeight;
        }
    }
    if (abLeft)
        iYLeft = iY;
    else
        iYRight = iY;
    *apYLeft = iYLeft;
    *apYRight = iYRight;
}

// GLOBAL PC1.2.1 0x00B372C8 XB1.2.1 0x82A72294 PC1.2 0x00B372C8 PC1.1 0x00AF6598 PC1.0 0x00ADD720 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance;

// Updates one of the four movement restrictions (back, front, left, right): probes the ground at a point one
// bound size away from the actor and sets or clears the matching flag. Returns how many stages it finished.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00614550 XB1.2.1 0x823BB208 PC1.2 0x00614210 PC1.1 0x00602C30 PC1.0 0x00602CD0 XB1.0 ?.
SInt32 CombatController::CheckMovementRestrictions(SInt32 aiStage)
{
    if (!GetAttacker() || !GetAttacker()->GetCurrentAIProcess() || GetAttacker()->GetCurrentAIProcess()->GetProcessLevel())
        return 4;
    CombatMovementRestrictions* pFlags = &MovementRestrictions;
    if (!MovementRestrictions.bInitialized)
    {
        MovementRestrictions.bHasMoveLeftAnim = TESAnimGroup::GetType(GetAttacker()->GetAnimGroup(ANIM_GROUP_MOVE_LEFT, 0, false)) == 5;
        MovementRestrictions.bHasMoveRightAnim = TESAnimGroup::GetType(GetAttacker()->GetAnimGroup(ANIM_GROUP_MOVE_RIGHT, 0, false)) == 6;
        MovementRestrictions.bHasMoveForwardAnim = TESAnimGroup::GetType(GetAttacker()->GetAnimGroup(ANIM_GROUP_MOVE_FORWARD, 0, false)) == 3;
        MovementRestrictions.bHasMoveBackwardAnim = TESAnimGroup::GetType(GetAttacker()->GetAnimGroup(ANIM_GROUP_MOVE_BACK, 0, false)) == 4;
        pFlags->bInitialized = 1;
    }
    if (!MovementRestrictions.bReset && (eManeuverState == CombatController::ADVANCE || eManeuverState == CombatController::ACQUIRE || eManeuverState == CombatController::DISMOUNT || eManeuverState == CombatController::RUN_AWAY))
        return 4;
    if (!MovementRestrictions.bReset && !aiStage)
    {
        NiPoint3 kDelta = (MovementRestrictions.Location - pAttacker->GetLocationOnReference());
        float* pDistance = fAIUpdateMovementRestrictionsDistance.GetFloatPtr();
        if (kDelta.Length() < *pDistance)
            return 4;
    }
    MovementRestrictions.Location = pAttacker->GetLocationOnReference();
    NiMatrix3 kRotate;
    kRotate.MakeZRotation(pAttacker->GetHeading());
    Actor* pActor = pAttacker;
    float fWidth = pActor->GetBoundMax().x - pActor->GetBoundMin().x;
    if (fWidth == 0.0f)
        fWidth = 32.0f;
    pActor = pAttacker;
    float fDepth = pActor->GetBoundMax().y - pActor->GetBoundMin().y;
    if (fDepth == 0.0f)
        fDepth = fWidth;
    float fRatio = fWidth / fDepth;
    if (fRatio > 0.5f && fRatio < 2.0f)
    {
        if (!(fWidth > fDepth))
            fWidth = fDepth;
        fDepth = fWidth;
    }
    if (fWidth > 64.0f)
        fWidth = 64.0f;
    if (fDepth > 64.0f)
        fDepth = 64.0f;
    NiPoint3 kBack;
    NiPoint3 kFront;
    NiPoint3 kLeft;
    NiPoint3 kRight;
    kLeft.x = -fWidth;
    kLeft.y = 0.0f;
    kLeft.z = 0.0f;
    kRight.y = 0.0f;
    kRight.z = 0.0f;
    kFront.x = 0.0f;
    kFront.z = 0.0f;
    kBack.x = 0.0f;
    kRight.x = fWidth;
    kFront.y = fDepth;
    kBack.y = -fDepth;
    kBack.z = 0.0f;
    if (pAttacker->GetCurrentAIProcess()->GetMoveMode() & 2)
        kBack.y -= fDepth;
    if (pAttacker->GetCurrentAIProcess()->GetMoveMode() & 1)
        kBack.y += fDepth;
    if (pAttacker->GetCurrentAIProcess()->GetMoveMode() & 4)
        kBack.x -= fWidth;
    if (pAttacker->GetCurrentAIProcess()->GetMoveMode() & 8)
        kBack.x += fWidth;
    kLeft = kRotate * kLeft + MovementRestrictions.Location;
    kRight = kRotate * kRight + MovementRestrictions.Location;
    kFront = kRotate * kFront + MovementRestrictions.Location;
    kBack = kRotate * kBack + MovementRestrictions.Location;
    if (PathHigh::bAllPointsReachable)
    {
        pFlags->SetCanMove(4, MovementRestrictions.bHasMoveLeftAnim != 0);
        pFlags->SetCanMove(8, MovementRestrictions.bHasMoveRightAnim != 0);
        pFlags->SetCanMove(1, MovementRestrictions.bHasMoveForwardAnim != 0);
        pFlags->SetCanMove(2, MovementRestrictions.bHasMoveBackwardAnim != 0);
        return 4;
    }
    switch (aiStage)
    {
    case 0:
        pFlags->SetCanMove(2, MovementRestrictions.bHasMoveBackwardAnim ? GetAttacker()->IsLocationSafe(kBack) : false);
        return MovementRestrictions.bHasMoveBackwardAnim == 0;
    case 1:
        pFlags->SetCanMove(1, MovementRestrictions.bHasMoveForwardAnim ? GetAttacker()->IsLocationSafe(kFront) : false);
        return MovementRestrictions.bHasMoveForwardAnim == 0;
    case 2:
        pFlags->SetCanMove(4, MovementRestrictions.bHasMoveLeftAnim ? GetAttacker()->IsLocationSafe(kLeft) : false);
        return MovementRestrictions.bHasMoveLeftAnim == 0;
    case 3:
        pFlags->SetCanMove(8, MovementRestrictions.bHasMoveRightAnim ? GetAttacker()->IsLocationSafe(kRight) : false);
        return MovementRestrictions.bHasMoveRightAnim == 0;
    }
    return 4;
}

// Power attack chosen for each approach: standing, forward, backward, left, right.
// GLOBAL PC1.2.1 0x00B14B78 XB1.2.1 ? PC1.2 0x00B14B78 PC1.1 0x00AD54B0 PC1.0 0x00ABFEC0 XB1.0 ?. Name src: inferred
SInt32 g_aiPowerAttackByMovement[5] = { 22, 23, 24, 25, 26 };
extern SettingT<GameSettingCollection> fCombatMinEngageDistance;
NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& matrix);

// Chooses a power attack for the actor: one whose reach covers the distance when rushing in, else one rolled from
// the combat style's power attack chances, or the one matching the actor's movement; returns 0xFF for none.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0061E0F0 XB1.2.1 0x823B4450 PC1.2 0x0061DE70 PC1.1 0x0060A950 PC1.0 0x0060AAE0 XB1.0 ?.
ANIM_GROUP_ENUM CombatController::SelectPowerAttack(float afDistance, float afReach, bool abTargetAttacking, bool abtargetPostAttack, bool abForwardOnly)
{
    bool bSelected = false;
    bool buseInRangeAttacks = false;
    ANIM_GROUP_ENUM echosenAttack = (ANIM_GROUP_ENUM)0xFF;
    SInt32 iwhich = 0xFF;
    SInt32 iinRangeAttackCount = 0;
    if (pAttacker->IsOverEncumbered())
        return ANIM_GROUP_NONE;
    ANIM_GROUP_ENUM einRangeAttacks[5];
    if (bHasForwardAttacks && !WithinAttackRange(afDistance, afReach, 0))
    {
        float frangeMult = pAttacker->GetCombatStyle()->GetRushingAttackDistanceMult();
        const float* pReach = (const float*)fPowerAttackRanges;
        SInt32 i = 0;
        do
        {
            float fattackRange;
            if (*pReach <= 0.0f)
                fattackRange = afReach;
            else
                fattackRange = *pReach;
            fattackRange = fattackRange * frangeMult;
            if (fattackRange >= afDistance)
                einRangeAttacks[iinRangeAttackCount++] = (ANIM_GROUP_ENUM)(i + 0x16);
            ++pReach;
        } while (++i < 5);
        if (!iinRangeAttackCount && abForwardOnly)
            return ANIM_GROUP_NONE;
        for (SInt32 j = iinRangeAttackCount; j < 5; ++j)
            einRangeAttacks[j] = (ANIM_GROUP_ENUM)0xFF;
        if (iinRangeAttackCount == 1)
            iwhich = einRangeAttacks[0];
        else if (iinRangeAttackCount > 1)
        {
            if (pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::USE_PA_PERCENT_CHANCE))
                buseInRangeAttacks = true;
            else
                iwhich = einRangeAttacks[Random() % iinRangeAttackCount];
        }
    }
    if (iwhich == 0xFF)
    {
        if (!pAttacker->GetCombatStyle()->IsFlagSet(TESCombatStyle::USE_PA_PERCENT_CHANCE))
        {
            SInt32 iMove;
            if (afDistance < fCombatMinEngageDistance.uValue.f)
                iMove = 2;
            else if (afReach * 1.25 < afDistance)
                iMove = 1;
            else
            {
                UInt16 usFlags = pAttacker->pCurrentProcess->GetMoveMode();
                if (usFlags & 4)
                    iMove = 3;
                else
                    iMove = ((UInt8)usFlags >> 1) & 4;
            }
            if (WithinAttackRange(afDistance, afReach, 0))
                iwhich = g_aiPowerAttackByMovement[iMove];
        }
        else
        {
            SInt32 iinRangeIndex = 0;
            bool binRangeMatch = false;
            SInt32 idieRoll = Random() % 100;
            if (buseInRangeAttacks && einRangeAttacks[0] == 0x16)
                binRangeMatch = true;
            SInt32 itotal = (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackNormalChance();
            if (idieRoll <= itotal)
            {
                if (!buseInRangeAttacks || binRangeMatch)
                {
                    iwhich = 0x16;
                }
            }
            else if (binRangeMatch)
                iinRangeIndex = 1;
            if (iwhich == 0xFF)
            {
                binRangeMatch = false;
                if (buseInRangeAttacks && einRangeAttacks[iinRangeIndex] == 0x17)
                    binRangeMatch = true;
                itotal += (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackForwardChance();
                if (idieRoll <= itotal)
                {
                    if (!buseInRangeAttacks || binRangeMatch)
                    {
                        iwhich = 0x17;
                    }
                }
                else if (binRangeMatch)
                    ++iinRangeIndex;
            }
            if (iwhich == 0xFF)
            {
                binRangeMatch = false;
                if (buseInRangeAttacks && einRangeAttacks[iinRangeIndex] == 0x18)
                    binRangeMatch = true;
                itotal += (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackBackwardChance();
                if (idieRoll <= itotal)
                {
                    if (!buseInRangeAttacks || binRangeMatch)
                    {
                        iwhich = 0x18;
                    }
                }
                else if (binRangeMatch)
                    ++iinRangeIndex;
            }
            if (iwhich == 0xFF)
            {
                binRangeMatch = false;
                if (buseInRangeAttacks && einRangeAttacks[iinRangeIndex] == 0x19)
                    binRangeMatch = true;
                itotal += (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackLeftChance();
                if (idieRoll <= itotal)
                {
                    if (!buseInRangeAttacks || binRangeMatch)
                    {
                        iwhich = 0x19;
                    }
                }
                else if (binRangeMatch)
                    ++iinRangeIndex;
            }
            if (iwhich == 0xFF)
            {
                binRangeMatch = false;
                if (buseInRangeAttacks && einRangeAttacks[iinRangeIndex] == 0x1A)
                    binRangeMatch = true;
                if (idieRoll <= itotal + (SInt8)pAttacker->GetCombatStyle()->GetPowerAttackRightChance())
                {
                    if (!buseInRangeAttacks || binRangeMatch)
                        iwhich = 0x1A;
                }
            }
        }
    }
    NiPoint3 kOffset = NiPoint3::ZERO;
    if (CombatController::GetPowerAttackDelta(pAttacker, (ANIM_GROUP_ENUM)iwhich, kOffset))
    {
        Actor* pActor = pAttacker;
        NiPoint3 kWorld = kOffset * pActor->Get3D()->GetLocalTransform().m_Rotate;
        ((float*)&pActor->GetLocationOnReference());
        echosenAttack = (ANIM_GROUP_ENUM)iwhich;
        bSelected = true;
    }
    if (bShowVerboseMessages && bSelected)
    {
        const char* pName;
        if (echosenAttack == 0x16)
            pName = "NORMAL";
        else if (echosenAttack == 0x17)
            pName = "FORWARD";
        else if (echosenAttack == 0x18)
            pName = "BACKWARD";
        else if (echosenAttack == 0x19)
            pName = "LEFT";
        else if (echosenAttack == 0x1A)
            pName = "RIGHT";
        else
            pName = "NO";
        Interface::PrintLine("%.20s selects %s power attack!", pAttacker->GetFullName(), pName);
    }
    return echosenAttack;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006128B0 XB1.2.1 0x823BC078 PC1.2 0x00612560 PC1.1 0x006032D0 PC1.0 0x00603370 XB1.0 ?.
void CombatMagicItem::SaveGame()
{
    char cenchantedItem = pEnchantedItem != 0;
    pSaveLoadGame->SaveGameData(&cenchantedItem, 1);
    if (pEnchantedItem)
        pEnchantedItem->SaveGame();
    UInt32 imagicItemID = 0;
    if (pMagicItem)
        imagicItemID = pMagicItem->GetMagicItemFormID();
    pSaveLoadGame->SaveNumericID(&imagicItemID, 4);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00614DB0 XB1.2.1 0x823BC110 PC1.2 0x00614A70 PC1.1 0x00603330 PC1.0 0x006033D0 XB1.0 ?.
void CombatMagicItem::LoadGame()
{
    char cenchantedItem = false;
    pSaveLoadGame->LoadGameData(&cenchantedItem, 1);
    if (cenchantedItem)
    {
        pEnchantedItem = new ItemChange;
        this->pEnchantedItem->LoadGame();
        if (!pEnchantedItem->GetContainerObject())
        {
            delete pEnchantedItem;
            pEnchantedItem = 0;
        }
    }
    UInt32 iselectedSpellID;
    pSaveLoadGame->LoadNumericID(&iselectedSpellID, 4);
    pMagicItem = (MagicItem*)(uintptr_t)iselectedSpellID;
}

// Runs CheckActorBetweenActors for the high-process actor against each ally: the combat controller's allies when it is in
// combat, otherwise the actors on its team in the running spectator events. Returns the last result.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00621170 XB1.2.1 0x823B32B8 PC1.2 0x00620EF0 PC1.1 0x0060FBE0 PC1.0 0x0060FD70 XB1.0 ?.
Actor* CombatController::GetActorBetweenActors(Actor* apActor, Actor* apTarget, bool abInCombatOnly,
    bool abDoDispositionCheck, float afSafeDistance)
{
    if (!apActor)
        return 0;
    if (!apActor->GetCurrentAIProcess() || apActor->GetCurrentAIProcess()->GetProcessLevel())
        return 0;
    Actor* pResult = 0;
    if (apActor->GetCombatController())
    {
        BSSimpleList<Actor*>* pNode = &apActor->GetCombatController()->CurrentAllies;
        while (pNode)
        {
            Actor* pAlly = (Actor*)pNode->m_item;
            pNode = pNode->m_pkNext;
            pResult = CheckActorBetweenActors(apActor, apTarget, pAlly, abInCombatOnly, abDoDispositionCheck, afSafeDistance);
        }
    }
    else
    {
        BSSimpleList<SpectatorEventActor*>* pNode = SpectatorEventsRunning.GetActorsOnTeam(apActor, PROCESS_TYPE_HIGH);
        BSSimpleList<SpectatorEventActor*>* pTeam = pNode;
        if (pTeam)
        {
            while (pNode)
            {
                SpectatorEventActor* pItem = pNode->m_item;
                pNode = pNode->m_pkNext;
                pResult = CheckActorBetweenActors(apActor, apTarget, (Actor*)pItem->pActor, abInCombatOnly, abDoDispositionCheck, afSafeDistance);
            }
            pTeam->RemoveAll();
            delete pTeam;
        }
    }
    return pResult;
}

extern SettingT<GameSettingCollection> fAICombatSlopeDifference;

extern SettingT<GameSettingCollection> fCombatHitConeAngle;

namespace SkillLevel { Value GetSkillLevel(SInt32 value); }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612F50 XB1.2.1 0x823B2E40 PC1.2 0x00612C10 PC1.1 0x00602120 PC1.0 0x006021C0 XB1.0 ?.
float CombatController::GetDistanceBetweenFacingActors(TESObjectREFR* apAttacker, TESObjectREFR* apTarget, bool abMeleeCombat)
{
    if (!apTarget)
        return 0.0f;
    float factorDistance = apAttacker->GetDistanceFromReference(apTarget, false);
    if (factorDistance == 3.402823466e+38F)
        return factorDistance;
    if (apAttacker->IsActor() && apTarget->IsActor())
    {
        bool bbothSwimming = ((Actor*)apAttacker)->IsSwimming() && ((Actor*)apTarget)->IsSwimming();
        NiPoint3 attackerLoc = apAttacker->GetLocationOnReference();
        NiPoint3 targetLoc = apTarget->GetLocationOnReference();
        NiPoint3 toPos2 = targetLoc;
        if (bbothSwimming || (abMeleeCombat && fabs(attackerLoc.z - toPos2.z) >= *fAICombatSlopeDifference.GetFloatPtr()))
        {
            float fattackerMaxZ = apAttacker->GetBoundMax().z + attackerLoc.z;
            float fattackerMinZ = apAttacker->GetBoundMin().z + attackerLoc.z;
            float ftargetMaxZ = apTarget->GetBoundMax().z + targetLoc.z;
            float ftargetMinZ = apTarget->GetBoundMin().z + targetLoc.z;
            if ((fattackerMaxZ <= ftargetMaxZ && fattackerMaxZ >= ftargetMinZ) || (fattackerMinZ <= ftargetMaxZ && fattackerMinZ >= ftargetMinZ))
            {
                attackerLoc.z = 0.0f;
                toPos2.z = 0.0f;
                NiPoint3 distancePoint = attackerLoc - toPos2;
                float fflatDistance = distancePoint.Length();
                factorDistance = fflatDistance;
            }
        }
    }
    return factorDistance - (int)(apAttacker->GetBoundMax().y * apAttacker->GetScale() + apTarget->GetBoundMax().y * apTarget->GetScale());
}

// Checks that a target is in front of an actor and returns its score.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006131D0 XB1.2.1 0x823B31B8 PC1.2 0x00612E90 PC1.1 0x00602370 PC1.0 0x00602410 XB1.0 ?.
bool CombatController::IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, float* afDelta)
{
    bool bresult = false;
    float* from = ((float*)&apAttacker->GetLocationOnReference());
    float* to = ((float*)&apTarget->GetLocationOnReference());
    NiPoint3 movedir(to[0] - from[0], to[1] - from[1], to[2] - from[2]);
    float ftargetAngle = PathHigh::GetZAngleFromVector(movedir);
    float fdelta = apAttacker->GetHeading() - ftargetAngle;
    fdelta = fabs(fdelta);
    fdelta = fdelta * 57.2957763671875f;
    if (fdelta > 180.0f)
    {
        fdelta = fdelta - 360.0f;
        fdelta = fabs(fdelta);
    }
    if (fdelta < fCombatHitConeAngle.uValue.f)
        bresult = true;
    if (afDelta)
        *afDelta = fdelta;
    return bresult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D020 XB1.2.1 ? PC1.2 0x006125C0 PC1.1 F0x006E0950 PC1.0 F0x00668B20 XB1.0 ?.
void CombatTarget::SetPriority(SInt32 aiNewPriority)
{
    iPriority = aiNewPriority;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00617590 XB1.2.1 0x823B9858 PC1.2 0x00617310 PC1.1 0x00605010 PC1.0 0x006050E0 XB1.0 ?.
bool CombatController::CanReachTarget(Actor* apAttacker, Actor* apTarget, bool abLineOfSight)
{
    bool bretval = false;
    if (apAttacker && apTarget)
    {
        if (apAttacker->IsAllowedToFall() && apAttacker->GetCombatController() && abLineOfSight)
            bretval = true;
        else if (PathHigh::CheckForStraightPath(apAttacker, apAttacker->data.Location, apTarget->data.Location))
            bretval = true;
        else
        {
            {
                AStarGrid tempastar;
                if (tempastar.BuildFullPath(apAttacker->data.Location, apTarget->data.Location, apAttacker, false)
                    && tempastar.CheckEndPoints(apAttacker))
                    bretval = true;
            }
            if (!bretval && apTarget != pPlayer
                && LengthCheck((NiPoint3*)&apAttacker->GetLocationOnReference(), apTarget->GetLocationOnReference(), 400.0f) < 0 && abLineOfSight)
                bretval = true;
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
MagicSystem::EffectID* EffectSetting::GetCounterEffects()
{
    return pCounterEffects;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 EffectSetting::GetNumCounterEffects()
{
    return data.iNumCounterEffects;
}
