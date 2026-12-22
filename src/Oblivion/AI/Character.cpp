// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/Character.cpp).
#include "OblivionVersion.h"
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
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiStringExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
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
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/DebugText.h"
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
#include "SDK/FaceGen/FanControls.hpp"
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
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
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
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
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
#include "TESShared/TESRace.h"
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
#include "TESShared/BipedAnim.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B33C80 XB1.2.1 0x82AEF838 PC1.2 0x00B33C80 PC1.1 0x00AEE680 PC1.0 0x00AD7C80 XB1.0 ?. Name src: inferred
BIPOBJECT g_aucSavedBipObjects[16];

extern SettingT<GameSettingCollection> fClothingArmorBase;
extern SettingT<GameSettingCollection> fClothingClassScale;
extern SettingT<GameSettingCollection> fClothingBase;
extern SettingT<GameSettingCollection> fClothingJewelryScale;
extern SettingT<GameSettingCollection> fClothingJewelryBase;

// Out-of-line NiPointer<NiAVObject> destructor body.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E360 XB1.2.1 0x823A5200 PC1.2 0x0060E000 PC1.1 0x005FEEA0 PC1.0 0x005FEF90 XB1.0 ?.
UInt16 Character::GetSaveSize(UInt32 aiFlags)
{
    return Actor::GetSaveSize(aiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E370 XB1.2.1 0x823A5208 PC1.2 0x0060E010 PC1.1 0x005FEEB0 PC1.0 0x005FEFA0 XB1.0 ?.
void Character::SaveGame(UInt32 aiFlags)
{
    Actor::SaveGame(aiFlags);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E380 XB1.2.1 0x823A5210 PC1.2 0x0060E020 PC1.1 0x005FEEC0 PC1.0 0x005FEFB0 XB1.0 ?.
void Character::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    Actor::LoadGame(aiFlags, aiCurrentFlags);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004349A0 XB1.2.1 0x821599E0 PC1.2 0x00434870 PC1.1 0x005168F0 PC1.0 0x00516E80 XB1.0 ?.
BipedAnim* Character::GetBiped()
{
    return pBiped;
}

extern SettingT<GameSettingCollection> fClothingArmorScale;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00611FA0 XB1.2.1 0x823A5010 PC1.2 0x00611C50 PC1.1 0x005FED30 PC1.0 0x005FEE20 XB1.0 ?.
float Character::GetClothingValue()
{
    float afReturnValue = 0.0f;
    dynamic_cast<TESContainer*>((Character*)this);
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
    {
        for (SInt32 i = 0; i < 16; i++)
        {
            ItemChange* pchange = pinventory->GetWornItem((BIPED_OBJECT)i, false);
            if (!pchange)
                continue;
            if (i != 8 && i != 7 && i != 6)
            {
                TESObjectARMO* parmo = dynamic_cast<TESObjectARMO*>(pchange->GetContainerObject());
                TESBoundObject* pForm = pchange->GetContainerObject();
                TESObjectCLOT* pcloth = dynamic_cast<TESObjectCLOT*>(pForm);
                if (parmo)
                    afReturnValue += pchange->GetItemValue() * fClothingArmorScale.uValue.f + fClothingArmorBase.uValue.f;
                else if (pcloth)
                    afReturnValue += pchange->GetItemValue() * fClothingClassScale.uValue.f + fClothingBase.uValue.f;
            }
            else
            {
                TESBoundObject* pForm = pchange->GetContainerObject();
                if (dynamic_cast<TESObjectCLOT*>(pForm))
                    afReturnValue += pchange->GetItemValue() * fClothingJewelryScale.uValue.f + fClothingJewelryBase.uValue.f;
            }
            delete pchange;
        }
    }
    if (afReturnValue > 100.0f)
        afReturnValue = 100.0f;
    return afReturnValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612100 XB1.2.1 0x823A51F0 PC1.2 0x00611DB0 PC1.1 0x005FEE90 PC1.0 0x005FEF80 XB1.0 ?.
float Character::GetTurningSpeed()
{
    return fPathPointTurningSpeed.uValue.f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E350 XB1.2.1 0x823A4EE8 PC1.2 0x0060DFF0 PC1.1 0x005FED20 PC1.0 F0x00613E30 XB1.0 ?.
Creature* Character::GetHorse()
{
    return (Creature*)pHorseRider;
}

// FUNCTION PC1.2.1 0x00612510 XB1.2.1 0x8239F258 PC1.2 0x006121C0 PC1.1 0x00601C60 PC1.0 0x00601D00 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E260 XB1.2.1 0x8239F6B0 PC1.2 0x0060DF00 PC1.1 0x005FDD20 PC1.0 0x005FDE20 XB1.0 ?.
void Character::ResetArmorRating()
{
    fArmorRating = -1.0f;
}

// FUNCTION PC1.2.1 0x00612150 XB1.2.1 0x8239F2B8 PC1.2 0x00611E00 PC1.1 0x00601B90 PC1.0 0x00601C30 XB1.0 ?.
Character::~Character()
{
    if (!GetTemporary())
    {
        Creature* phorse = (Creature*)pHorseRider;
        if (phorse)
        {
            phorse->SetRider(0);
            Character::SetHorse(0);
        }
        Actor* actor = this;
        if (actor->Get3D() && actor->GetHorse())
            GetOffHorseQuick();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        g_bCharacterUnloading3D = true;
#endif
        TESObjectREFR::Set3D(0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        g_bCharacterUnloading3D = false;
#endif
        Character::EndDialogue();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00612220 XB1.2.1 0x8239F368 PC1.2 0x00611ED0 PC1.1 0x005FF040 PC1.0 0x005FF130 XB1.0 ?.
NiAVObject* Character::Get3D()
{
    NiAVObject* p3d = (NiAVObject*)m_spData3D;
    NiNode* node = (NiNode*)p3d;
    if (this != (Character*)pPlayer && node && node->GetAppCulled())
        return 0;
    return node;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060E270 XB1.2.1 0x8239F6C0 PC1.2 0x0060DF10 PC1.1 0x005FDD30 PC1.0 0x005FDE30 XB1.0 ?.
SInt32 Character::GetAttackDamage()
{
    float fhealthDamage = 0.0f;
    float ffatigueDamage = 0.0f;
    CombatFormulas::CalcHandToHandDamage(GetActorValue((ActorValue::Index)ActorValue::HANDTOHAND), GetActorValue(ActorValue::LUCK), GetActorValue(ActorValue::STRENGTH), GetFatiguePercentage(), 0, fhealthDamage, ffatigueDamage);
    return fhealthDamage;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E7C0 XB1.2.1 0x8239F780 PC1.2 0x0060E470 PC1.1 0x005FF270 PC1.0 0x005FF360 XB1.0 ?.
ItemChange* Character::GetBestWeapon(WEAPON_TYPE aetype)
{
    ItemChange* pobject = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    float fvalue = 0.0f;
    if (pinventory)
        pobject = pinventory->GetBestWeapon(GetActorBase(false), fvalue, aetype, 0);
    if (pCurrentProcess)
        this->pCurrentProcess->SetWeaponScore(fvalue);
    if (pobject && this != pPlayer)
    {
        TESBoundObject* object = (TESBoundObject*)pobject->GetContainerObject();
        TESObjectWEAP* pweap = dynamic_cast<TESObjectWEAP*>(object);
        if (pweap && (UInt8)pweap->GetWeaponType() == WEAPON_MARKSMAN_BOW && !pCurrentProcess->GetCurrentAmmo(1))
        {
            ItemChange* pammo = GetBestAmmo();
            if (pammo)
            {
                SInt32 icount = pammo->GetCount();
                if (icount < 0)
                    icount = -icount;
                ExtraDataList* pextra = 0;
                if (pammo->pExtraObjectList)
                    pextra = pammo->pExtraObjectList->m_item;
                TESForm* item = pammo->GetContainerObject();
                EquipObject((TESBoundObject*)item, icount, pextra, 1, 0);
            }
        }
    }
    return pobject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E8A0 XB1.2.1 0x82374EC8 PC1.2 0x0060E550 PC1.1 0x005FDDA0 PC1.0 0x005FDEA0 XB1.0 ?.
ItemChange* Character::GetBestAmmo()
{
    ItemChange* result = 0;
    InventoryChanges* pinventory = m_Extra.GetContainerChanges();
    if (pinventory)
        result = pinventory->GetBestAmmo(GetActorBase(false), false);
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060EAF0 XB1.2.1 0x8239FC70 PC1.2 0x0060E7A0 PC1.1 0x005FDFD0 PC1.0 0x005FE0D0 XB1.0 ?.
void Character::InitiateTresPassPackage(TrespassPackage* apPack)
{
    if (IsInCombat(1) || IsDead(0))
        return;
    if (IsAlarmed())
        return;
    if (IsFleeing(0) || IsTresPassing())
        return;
    if (apPack && apPack->GetNumberActors() >= 1)
        return;
    if (GetSitSleepState() && GetSitSleepState() != SIT_SLEEP_IS_SITTING && GetSitSleepState() != SIT_SLEEP_IS_SLEEPING)
        return;
    pCurrentProcess->SetRunOncePackage(0);
    this->pCurrentProcess->ClearActionHeadTrackTarget();
    if (GetCurrentPackage() && GetCurrentPackage()->IsInterruptPackage())
        Actor::EndInterruptPackage();
    pCurrentProcess->ComputeLastTimeProcessed();
    if (this->pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    PutCreatedPackage(apPack, 0, 0);
    apPack->iNumberActors++;
    pCurrentProcess->SetProcedureIndexRunning(0);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060FBC0 XB1.2.1 0x823A1840 PC1.2 0x0060F870 PC1.1 0x005FE4D0 PC1.0 0x005FE5D0 XB1.0 ?.
float Character::GetCrimeGold()
{
    float famount = m_Extra.GetCrimeGold();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (this == pPlayer && pPlayer->bInSEWorld)
        famount = pPlayer->fCrimeGoldSE;
#endif
    if (famount < 1.0f && famount > 0.0f)
        famount = 1.0f;
    return famount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060FC20 XB1.2.1 0x823A18D0 PC1.2 0x0060F8D0 PC1.1 0x005FE500 PC1.0 0x005FE600 XB1.0 ?.
void Character::ModCrimeGold(float afamount)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles bounty (1.2)
    if (this == pPlayer && pPlayer->bInSEWorld)
    {
        pPlayer->ModSECrimeGold(afamount);
        return;
    }
#endif
    m_Extra.AddtoCrimeGold(afamount);
    if (afamount > 1.0f && this == pPlayer)
    {
        pPlayer->SetInfamy(afamount);
        if (pPlayer->GetMiscStat(PlayerCharacter::MSL_LARGEST_BOUNTY) < pPlayer->GetCrimeGold())
            pPlayer->SetMiscStat(PlayerCharacter::MSL_LARGEST_BOUNTY, pPlayer->GetCrimeGold());
    }
    AddChange(CHANGE_CHARACTER_EXTRA_CRIMEGOLD);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00611B00 XB1.2.1 0x823A4538 PC1.2 0x006117B0 PC1.1 0x006017E0 PC1.0 0x006018D0 XB1.0 ?.
void Character::SetBiped(BipedAnim* apBiped)
{
    if (pBiped)
    {
        if (this->pBiped == apBiped)
            return;
        delete pBiped;
    }
    pBiped = apBiped;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00611B40 XB1.2.1 0x823A4588 PC1.2 0x006117F0 PC1.1 0x005FE9A0 PC1.0 0x005FEAA0 XB1.0 ?.
void Character::OpponentYields(Actor* apOpponent)
{
    if (WouldAcceptYield(apOpponent))
    {
        CombatVocalization(apOpponent, 6, 0);
        if (GetCombatController())
            GetCombatController()->NotifyAlliesOfAcceptedYield(apOpponent);
        StopCombat(apOpponent);
        if (IsActoraGuard() && apOpponent == pPlayer && pPlayer->bBeingChased)
            pPlayer->bBeingChased = false;
    }
    else
        CombatVocalization(apOpponent, 0, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00611BD0 XB1.2.1 0x823A4690 PC1.2 0x00611880 PC1.1 0x005FEA30 PC1.0 0x005FEB30 XB1.0 ?.
bool Character::WouldAcceptYield(Actor* apYieldingOpponent)
{
    if (IsParalyzed() || (apYieldingOpponent == pPlayer && pPlayer->bEscapedfromJail)
        || GetCombatStyle()->IsFlagSet(TESCombatStyle::REJECT_YIELD)
        || AiFormulas::WantsEngageCombat(GetDisposition(apYieldingOpponent), 0, GetActorValue(ActorValue::AGGRESSION), GetDistanceFromReference(apYieldingOpponent),
                        0, 0, 0, 0x64) > 0)
        return false;
    return !HasHostileEffect(apYieldingOpponent);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E320 XB1.2.1 0x823A47F8 PC1.2 0x0060DFC0 PC1.1 0x005FEAF0 PC1.0 0x005FEBF0 XB1.0 ?.
bool Character::IsTresPassing()
{
    bool result = false;
    if (GetParentCell())
        result = GetParentCell()->CheckifTrespassing(this);
    return result;
}

// Whether the character is trespassing or in a package of type 1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00611C80 XB1.2.1 0x823A4818 PC1.2 0x00611930 PC1.1 0x005FEB20 PC1.0 0x005FEC20 XB1.0 ?.
bool Character::IsProcessingTresPassAlarm()
{
    TrespassPackage* ppack = dynamic_cast<TrespassPackage*>(pCurrentProcess->GetPackageThatIsRunning());
    if (ppack
        || (IsRunningRunOnce() && this->pCurrentProcess->GetPackageThatIsRunning()->GetPackType() == 1))
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00611CE0 XB1.2.1 0x823A48C0 PC1.2 0x00611990 PC1.1 0x005FEB70 PC1.0 0x005FEC70 XB1.0 ?.
bool Character::IsFeeding()
{
    TESPackage* ppack = pCurrentProcess->pCurrentPackage;
    if (ppack && ppack->GetPackType() == TESPackage::kType_Feeding)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00611D00 XB1.2.1 0x823A48E8 PC1.2 0x006119B0 PC1.1 0x005FEB90 PC1.0 0x005FEC90 XB1.0 ?.
float Character::GetScale()
{
    float fscale = TESObjectREFR::GetScale();
    TESNPC* pNPC = static_cast<TESNPC*>(GetObjectReference());
    if (pNPC)
    {
        TESRace* race = pNPC->GetFormRace();
        if (pNPC->GetFormRace())
        {
            SInt32 esex = pNPC->GetSex();
            float height = (esex >= 0 && esex < 2) ? race->GetData()->fHeight[esex] : 0.0f;
            fscale = height * fscale;
        }
    }
    return fscale;
}

// Returns no node while the character is hidden; the player's node is always
// returned.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00611D70 XB1.2.1 0x823A4D78 PC1.2 0x00611A20 PC1.1 0x005FEBF0 PC1.0 0x005FECF0 XB1.0 ?.
void Character::InitiateDisMountHorsePackage()
{
    if (!GetSitSleepState())
    {
        Actor* pcreature = GetHorse();
        if (pcreature)
        {
            SetHorse(0);
            pcreature->SetRider(0);
            pcreature->EndInterruptPackage();
        }
        return;
    }
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_DISMOUNT_HORSE);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    ppack->CalculateProcedureType();
    PutCreatedPackage(ppack, 1, 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00611EB0 XB1.2.1 0x823A4EF0 PC1.2 0x00611B60 PC1.1 0x00601AD0 PC1.0 0x00601B70 XB1.0 ?.
void Character::SetHorse(Creature* apHorse)
{
    Actor* phorse = pHorseRider;
    this->pHorseRider = apHorse;
    if (apHorse || !phorse)
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 attach without checking the cell's 3D.
    if (GetParentCell())
#else
    if (GetParentCell() && GetParentCell()->Get3D())
#endif
    {
        GetParentCell()->AttachReference3DToQuad(this);
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 attach without checking the cell's 3D.
    if (phorse->GetParentCell())
#else
    if (phorse->GetParentCell() && phorse->GetParentCell()->Get3D())
#endif
    {
        phorse->GetParentCell()->AttachReference3DToQuad(this);
        return;
    }
    if (Get3D() && Get3D()->GetParent())
    {
        Get3D()->GetParent()->DetachChild(Get3D());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612110 XB1.2.1 0x823A5218 PC1.2 0x00611DC0 PC1.1 0x005FEED0 PC1.0 0x005FEFC0 XB1.0 ?.
void Character::Revert(UInt32 aiFlags)
{
    Actor::Revert(aiFlags);
    if (pSaveLoadGame->GetRevertBefore())
        fArmorRating = -1.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E390 XB1.2.1 0x823A5290 PC1.2 0x0060E030 PC1.1 0x005FEF10 PC1.0 0x005FF000 XB1.0 ?.
void Character::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    if (pCurrentProcess && GetActorValue(ActorValue::VAMPIRISM))
        this->pCurrentProcess->Set3DUpdateFlag(1);
    Actor::InitLoadGame(aiFlags, aiOldFlags);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060E3D0 XB1.2.1 0x823A5300 PC1.2 0x0060E070 PC1.1 0x005FEF50 PC1.0 0x005FF040 XB1.0 ?.
TESSkill* Character::GetHighestSkill()
{
    SInt32 icurrent = 0;
    TESSkill* pskill = 0;
    for (SInt32 inum = 12; inum <= 33; inum++)
    {
        SInt32 ivalue = GetActorBase(false)->GetActorValue((ActorValue::Index)inum);
        if (ivalue > icurrent)
        {
            pskill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)inum));
            icurrent = ivalue;
        }
    }
    return pskill;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E430 XB1.2.1 0x823A53A0 PC1.2 0x0060E0D0 PC1.1 0x005FEFB0 PC1.0 0x005FF0A0 XB1.0 ?.
void Character::Set3D(NiAVObject* apObject)
{
    if (Get3D() && GetHorse())
        GetOffHorseQuick();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_bCharacterUnloading3D = true;
#endif
    TESObjectREFR::Set3D(apObject);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_bCharacterUnloading3D = false;
#endif
}

// Spectating distances.
// GLOBAL PC1.2.1 0x00B36B08 XB1.2.1 ? PC1.2 0x00B36B08 PC1.1 0x00AF5CB8 PC1.0 0x00ADCFE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIExteriorSpectatorDetection;

// GLOBAL PC1.2.1 0x00B36B18 XB1.2.1 ? PC1.2 0x00B36B18 PC1.1 0x00AF5C54 PC1.0 0x00ADD088 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIInteriorSpectatorDetection;

// GLOBAL PC1.2.1 0x00B36B20 XB1.2.1 ? PC1.2 0x00B36B20 PC1.1 0x00AF5F5C PC1.0 0x00ADCDA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIInteriorSpectatorDistance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E8D0 XB1.2.1 0x8239F8E8 PC1.2 0x0060E580 PC1.1 0x005FDDD0 PC1.0 0x005FDED0 XB1.0 ?.
void Character::InitiateSpectator(SpectatorEvent* pEvent)
{
    FleePackage* pflee = dynamic_cast<FleePackage*>(GetCurrentPackage());
    if (pflee)
        return;
    if (IsInCombat(true))
        return;
    if (IsinDialogue() && GetCurrentTarget() == pPlayer)
        return;
    if (GetSitSleepState() && GetSitSleepState() != SIT_SLEEP_IS_SITTING && GetSitSleepState() != SIT_SLEEP_IS_SLEEPING)
        return;
    if (GetCurrentPackage() && GetCurrentPackage()->GetSkipFalloutBehavior())
        return;
    if (IsSleeping())
        InitiateGetUpPackage();
    pCurrentProcess->SetRunOncePackage(0);
    this->pCurrentProcess->ClearActionHeadTrackTarget();
    if (!pEvent)
        return;
    SpectatorPackage* pPackage = (SpectatorPackage*)pEvent->pSpecPackage;
    pCurrentProcess->ComputeLastTimeProcessed();
    NiPoint3 loc = pPackage->GetEventCenter();
    float fdistancepoint = GetDistanceFromPoint(loc);
    float maxDistance;
    TESObjectCELL* pcell = GetParentCell();
    if (pcell && pcell->GetInterior())
    {
        fAIInteriorSpectatorDistance.GetFloatPtr();
        maxDistance = *fAIInteriorSpectatorDetection.GetFloatPtr();
    }
    else
        maxDistance = fAIExteriorSpectatorDetection.uValue.f;
    if (fdistancepoint >= maxDistance * 2.0f)
    {
        if (IsAlarmed())
            Actor::EndInterruptPackage();
        return;
    }
    if (GetCurrentAIProcess() && GetCurrentAIProcess()->GetPackageThatIsRunning() && this->pCurrentProcess->GetPackageThatIsRunning()->IsInterruptPackage())
        Actor::EndInterruptPackage();
    if (pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(this->pCurrentProcess->pCurrentPackage, this->pCurrentProcess->iCurrentProcedureIndex, this->pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    PutCreatedPackage(pPackage, 0, 0);
}

// Light armor mastery bonus and the armor rating cap.
// GLOBAL PC1.2.1 0x00B37258 XB1.2.1 ? PC1.2 0x00B37258 PC1.1 0x00AF64C0 PC1.0 0x00ADD648 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult;

// GLOBAL PC1.2.1 0x00B37260 XB1.2.1 ? PC1.2 0x00B37260 PC1.1 0x00AF65C8 PC1.0 0x00ADD750 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum;

// GLOBAL PC1.2.1 0x00B37D20 XB1.2.1 ? PC1.2 0x00B37D20 PC1.1 0x00AF6E88 PC1.0 0x00ADDFD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMaxArmorRating;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060E580 XB1.2.1 0x8239F3A0 PC1.2 0x0060E230 PC1.1 0x005FF060 PC1.0 0x005FF150 XB1.0 ?.
float Character::GetArmorRating()
{
    TESObjectARMO* parmorFound[16];
    SInt32 countedCount = 0;
    parmorFound[0] = 0;
    float fheavyArmorRating;
    float flightArmorRating;
    if (fArmorRating < 0.0f)
    {
        this->fArmorRating = 0.0f;
        flightArmorRating = 0.0f;
        fheavyArmorRating = 0.0f;
        InventoryChanges* pinventory = m_Extra.GetContainerChanges();
        if (pinventory)
        {
            for (SInt32 slot = 0; slot < 16; slot++)
            {
                if (slot == 13)
                {
                    if (!GetCurrentAIProcess())
                        continue;
                    ItemChange* pchange = this->pCurrentProcess->GetCurrentShield(1);
                    if (!pchange)
                        continue;
                    TESBoundObject* type = pchange->GetContainerObject();
                    TESObjectARMO* parmo = dynamic_cast<TESObjectARMO*>(type);
                    if (!parmo)
                        continue;
                    if (!parmo->GetArmorWeight())
                        flightArmorRating += pchange->GetModifiedArmorRating(this);
                    else
                        fheavyArmorRating += pchange->GetModifiedArmorRating(this);
                }
                else
                {
                    ItemChange* pchange = pinventory->GetWornItem((BIPED_OBJECT)slot, false);
                    if (!pchange)
                        continue;
                    TESBoundObject* type = pchange->GetContainerObject();
                    TESObjectARMO* parmo = dynamic_cast<TESObjectARMO*>(type);
                    if (parmo)
                    {
                        bool balreadyCounted = false;
                        if (countedCount)
                        {
                            for (SInt32 i = 0; i < countedCount; i++)
                            {
                                if (balreadyCounted)
                                    break;
                                balreadyCounted = parmorFound[i] == parmo;
                            }
                        }
                        if (!balreadyCounted)
                        {
                            if (!parmo->GetArmorWeight())
                                flightArmorRating += pchange->GetModifiedArmorRating(this);
                            else
                                fheavyArmorRating += pchange->GetModifiedArmorRating(this);
                            parmorFound[countedCount++] = parmo;
                        }
                    }
                    delete pchange;
                }
            }
        }
        this->fArmorRating = fheavyArmorRating + flightArmorRating;
    }
    float ftempArmorRating = this->fArmorRating;
    if (GetSkillLevel(ActorValue::LIGHTARMOR) == SkillLevel::MASTER && !GetWornArmorSum((ENUM_ARMOR_WEIGHT)true) && GetWornArmorSum((ENUM_ARMOR_WEIGHT)false) >= iPerkLightArmorMasterMinSum.uValue.i)
        ftempArmorRating = fPerkLightArmorMasterRatingMult.uValue.f * ftempArmorRating;
    float ftotal = Actor::GetArmorRating() + ftempArmorRating;
    float result;
    if (fMaxArmorRating.uValue.f > 0.0f)
        result = ftotal < fMaxArmorRating.uValue.f ? ftotal : fMaxArmorRating.uValue.f;
    else
        result = ftotal;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060EC60 XB1.2.1 0x8239FF00 PC1.2 0x0060E910 PC1.1 0x005FF350 PC1.0 0x005FF440 XB1.0 ?.
void Character::InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apfurniture, FurnitureMark* aMarker, UInt8 auiIndex)
{
    if (IsInCombat(true))
        return;
    if (GetCurrentPackage() && GetCurrentPackage()->GetSkipFalloutBehavior())
        return;
    pCurrentProcess->SetRunOncePackage(0);
    BaseProcess* pProcess = pCurrentProcess;
    pProcess->ClearActionHeadTrackTarget();
    TESPackage* pTempPack = (pProcess = pCurrentProcess)->pCurrentPackage;
    if (GetCurrentPackage() && GetCurrentPackage()->IsInterruptPackage())
        EndDialogue();
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_VAMPIRE_FEED);
    ppack->PackData.iPackFlags |= 6;
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(this);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_FEED;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apTarget);
    ppack->GetPackageTarget()->SetTargValue(0);
    if (pTempPack)
    {
        if (pTempPack->GetForceUnequipArmor())
            ppack->PackData.iPackFlags |= 0x100000;
        else
            ppack->PackData.iPackFlags &= ~0x100000;
        ppack->SetForceUnequipWeapon(pTempPack->GetForceUnequipWeapon());
    }
    pCurrentProcess->ComputeLastTimeProcessed();
    if (pCurrentProcess->pCurrentPackage)
        m_Extra.SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    pCurrentProcess->SetFurniture(apfurniture, auiIndex, aMarker);
    PutCreatedPackage(ppack, 0, 1);
    apTarget->InitiateDoNothingPackage();
}

// Who received the current trespass alarm.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060EEE0 XB1.2.1 0x823A0330 PC1.2 0x0060EB90 PC1.1 0x005FE150 PC1.0 0x005FE250 XB1.0 ?.
bool Character::InitiateDialogue(Actor* apTarget, bool bflag, TESTopic* pTopic)
{
    if (GetCurrentProccesType() || apTarget->GetCurrentProccesType())
        return false;
    TESPackage* pTempPack = GetCurrentAIProcess()->pCurrentPackage;
    Conversation* pConversation = 0;
    if (!apTarget)
        return false;
    if (apTarget->GetSitSleepState() && apTarget->GetSitSleepState() != SIT_SLEEP_IS_SITTING && apTarget->GetSitSleepState() != SIT_SLEEP_IS_SLEEPING)
        return false;
    if (apTarget != pPlayer)
        pConversation = new Conversation(this, apTarget, pTopic, 0);
    StopCurrentDialogue();
    StopCombat(0);
    this->pCurrentProcess->SetRunOncePackage(0);
    if (GetActorValue(ActorValue::INVISIBILITY) > 0)
        MagicTarget::Dispel(MagicSystem::INVISIBILITY, (MagicCaster*)0);
    if (apTarget == pPlayer)
    {
    }
    else if (pConversation->FirstItem())
    {
    }
    else
        return false;
    if (pCurrentProcess->pCurrentPackage)
        GetExtra()->SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(),
            pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
    pCurrentProcess->ClearActionHeadTrackTarget();
    pCurrentProcess->SetDialogHeadTrackTarget(apTarget);
    apTarget->GetCurrentAIProcess()->ClearActionHeadTrackTarget();
    apTarget->GetCurrentAIProcess()->SetDialogHeadTrackTarget(this);
    DialoguePackage* ppack = new DialoguePackage(pConversation, this, apTarget);
    ppack->ptopic = (TESTopic*)pTopic;
    if (pTempPack)
    {
        ppack->SetSkipFalloutBehavior(pTempPack->GetSkipFalloutBehavior());
        ppack->SetHorseFlag(pTempPack->GetHorseFlag());
        ppack->SetForceUnequipArmor(pTempPack->GetForceUnequipArmor());
        ppack->SetAllowsSwim(pTempPack->GetForceUnequipWeapon());
    }
    ppack->SetPackType(PTYPE_DIALOGUE);
    ppack->SetMustReachLocation(true);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apTarget);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_DIALOGUE;
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apTarget);
    if (pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
        ppack->GetPackageTarget()->SetTargValue(200);
    else
        ppack->GetPackageTarget()->SetTargValue(90);
    pCurrentProcess->ComputeLastTimeProcessed();
    PutCreatedPackage(ppack, false, true);
    if (bflag)
        pCurrentProcess->iCurrentProcedureIndex++;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00610930 XB1.2.1 0x823A2C28 PC1.2 0x006105E0 PC1.1 0x00600AF0 PC1.0 0x00600BE0 XB1.0 ?.
void Character::AttackAlarm(TESObjectREFR* apRef, bool bModdispthis)
{
    Actor* ptargactor = dynamic_cast<Actor*>(apRef);
    if (!GetRace()->GetPlayable() && !IsActoraGuard())
        return;
    if (!pPlayer->IsPlayerCharacterInCombat(false) && ptargactor == pPlayer && pPlayer->GetisInJail())
        return;
    if (IsTresPassing())
        return;
    if (!ptargactor->IsNPC())
        return;
    if (!ptargactor->GetRace()->GetPlayable())
        return;
    if (ptargactor->IsActoraGuard())
        return;
    if (IsInCombatantFaction() && ptargactor && ptargactor->IsInCombatantFaction())
        return;
    if (ptargactor->IsActoraGuard())
        return;
    if (ptargactor && ptargactor != pPlayer && ptargactor->GetActorValue(ActorValue::SNEAK) == 100 && ptargactor->IsSneaking())
        return;
    Crime* pcrime = new Crime(TESPackage::CRIME_TYPE_ATTACK, this, (Actor*)apRef, 0, 0, 0);
    if (pcrime->GetCriminal() == pPlayer)
        pPlayer->IncNumCrimes(TESPackage::CRIME_TYPE_ATTACK, 1);
    BSSimpleList<TESObjectREFR*>* pTemp = g_processManager.SendCrimetoHighList(pcrime);
    if (!pTemp && IsActoraGuard())
    {
        pTemp = new BSSimpleList<TESObjectREFR*>;
        pTemp->AddHead(this);
    }
    BSSimpleList<TESObjectREFR*>* pRefList = pTemp;
    if (pRefList)
    {
        bool bcontinue = false;
        for (; pTemp; pTemp = pTemp->m_pkNext)
        {
            Actor* pactor = (Actor*)pTemp->m_item;
            if (!pactor)
                break;
            if ((((pactor->GetFormFlags() >> 11) & 1) ? true : false) && pactor->IsInCombat(true))
                continue;
            if (!IsPartofEvilFaction() || pactor->IsPartofEvilFaction())
            {
                bool bpers = false;
                if (pactor == pcrime->GetCrimeTarget() || pcrime->GetCrimeTarget()->GetOwner() == pactor)
                    bpers = true;
                if (bModdispthis || !pactor->IsActoraGuard())
                {
                    float dispostionmod = (float)pcrime->GetDispositionModforCrime(pactor, bpers);
                    pactor->ModifyDispositionTowardActor(pcrime->GetCriminal(), dispostionmod);
                }
                if (!pactor->IsActoraGuard() && !pcrime->DoesActorCareAboutCrime(pactor->GetDisposition(pcrime->GetCriminal()), pactor))
                {
                    Script::SetCrimeVictim(GetObjectReference());
                    pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                    TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 0xB);
                    pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                    Script::SetCrimeVictim(0);
                    bcontinue = true;
                }
                else
                {
                    if (!IsPartofEvilFaction())
                    {
                        Script::SetCrimeVictim(GetObjectReference());
                        pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                        TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 8);
                        if (pcrime->GetCriminal() && pactor->GetShouldAttackActor(pcrime->GetCriminal()))
                            pactor->StartCombat(pcrime->GetCriminal(), 0, 0, 0, 0, 1);
                        else
                            pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                        pcrime->AddtoActorKnowList(this);
                        Script::SetCrimeVictim(0);
                    }
                    pactor->InitiateAlarm(pcrime, 0, 1, 0);
                    bcontinue = false;
                }
            }
            if (!bcontinue)
                continue;
            if (this == pactor && (pactor == apRef || pactor->GetCurrentPackage() && pactor->GetCurrentPackage()->GetSkipFalloutBehavior()))
                continue;
            if (apRef->GetDistanceFromReference(pactor, 0) <= *fAIExteriorSpectatorDetection.GetFloatPtr())
            {
                BSSimpleList<SpectatorEvent*>* phead = SpectatorEventsRunning.IsEventinSpectatorList(PTYPE_COMBAT, (Actor*)apRef);
                if (phead)
                {
                    BSSimpleList<SpectatorEvent*>* peventlist = phead;
                    do
                    {
                        SpectatorEvent* pevent = peventlist->m_item;
                        if (!pevent)
                            break;
                        peventlist = peventlist->m_pkNext;
                        if (pevent->GetActorCount() && !pevent->IsActorInEvent(pactor, 0))
                            pactor->InitiateSpectator(pevent);
                    } while (peventlist);
                }
                phead->RemoveAll();
                delete phead;
            }
        }
        if (!pcrime->GetRefCount())
        {
            delete pcrime;
            char string[300];
            sprintf(string, "%s attacking %s no one cared", GetFullName(), apRef->GetFullName());
            Interface::PrintLine(string);
        }
        else
            g_processManager.AddtoGlobalCrimeList(pcrime);
    }
    else
    {
        delete pcrime;
        char string[300];
        sprintf(string, "%s got away with attacking %s", GetFullName(), apRef->GetFullName());
        Interface::PrintLine(string);
    }
    if (pRefList)
    {
        pRefList->RemoveAll();
        delete pRefList;
    }
    delete pTemp;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00610EB0 XB1.2.1 0x823A33A8 PC1.2 0x00610B60 PC1.1 0x00601030 PC1.0 0x00601120 XB1.0 ?.
void Character::MurderAlarm(TESObjectREFR* apRef)
{
    char string[0x12C];
    char buffer2[0x12C];
    Actor* ptargactor = dynamic_cast<Actor*>(apRef);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: non-playable guards also react
    if (!GetRace()->GetPlayable() && !IsActoraGuard())
#else
    if (!GetRace()->GetPlayable())
#endif
        return;
    if (!pPlayer->IsPlayerCharacterInCombat(false) && ptargactor == pPlayer && pPlayer->GetisInJail())
        return;
    if (ptargactor->IsTresPassing())
        return;
    if (!ptargactor->IsNPC())
        return;
    if (!ptargactor->GetRace()->GetPlayable())
        return;
    if (ptargactor->IsActoraGuard())
        return;
    if (IsInCombatantFaction() && ptargactor->IsInCombatantFaction())
        return;
    if (ptargactor != pPlayer && ptargactor->GetActorValue(ActorValue::SNEAK) == 100 && ptargactor->IsSneaking())
        return;
    Crime* pcrime = new Crime(TESPackage::CRIME_TYPE_MURDER, this, (Actor*)apRef, 0, 0, 0);
    BSSimpleList<TESObjectREFR*>* pTemp = g_processManager.SendCrimetoHighList(pcrime);
    BSSimpleList<TESObjectREFR*>* pRefList = pTemp;
    if (pcrime && pcrime->GetCriminal()->IsNpc() && !pcrime->bgoldadded)
    {
        if (GetActorValue(ActorValue::RESPONSIBILITY) >= 100 || GetClass()->IsGuard())
        {
            TESActorBase* pactorbase = GetActorBase(true);
            if (pactorbase->GetFactionList()->IsEmpty())
                pactorbase = GetActorBase(false);
            TESNPC* pNpc = dynamic_cast<TESNPC*>(pactorbase);
            float fcrimegold = pcrime->GetCrimeGoldAmount();
            fcrimegold *= pNpc->GetFactionCrimeGoldMod();
            pcrime->GetCriminal()->ModCrimeGold(fcrimegold);
            pcrime->bgoldadded = true;
        }
    }
    if (pRefList)
    {
        for (; pTemp; pTemp = pTemp->m_pkNext)
        {
            if (!pTemp->GetItem())
                break;
            Actor* pactor = (Actor*)pTemp->GetItem();
            bool bpers = false;
            if (pactor == pcrime->GetCrimeTarget() || pcrime->GetCrimeTarget()->GetOwner() == pactor)
                bpers = true;
            if (IsPartofEvilFaction() && !pactor->IsPartofEvilFaction())
                continue;
            float dispostionmod = (float)pcrime->GetDispositionModforCrime(pactor, bpers);
            pactor->ModifyDispositionTowardActor(pcrime->GetCriminal(), dispostionmod);
            if (!pactor->IsDead(false) && pcrime->DoesActorCareAboutCrime(pactor->GetDisposition(pcrime->GetCriminal()), pactor))
            {
                if (!IsPartofEvilFaction())
                {
                    Script::SetCrimeVictim(GetObjectReference());
                    pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                    TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 9);
                    pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                    pcrime->AddtoActorKnowList(this);
                    Script::SetCrimeVictim(0);
                }
                pactor->InitiateAlarm(pcrime, 0, 1, 0);
            }
            else
            {
                Script::SetCrimeVictim(GetObjectReference());
                pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 0xC);
                if (pcrime->GetCriminal() && pactor->GetShouldAttackActor(pcrime->GetCriminal()))
                    pactor->StartCombat(pcrime->GetCriminal(), 0, 0, 0, 0, 1);
                else
                    pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                Script::SetCrimeVictim(0);
            }
            sprintf(string, "%s been Murdered by %s and sent to  %s ", ptargactor->GetFullName(), GetFullName(), pactor->GetFullName());
            SendProgramFlowMessage(string);
        }
        pRefList->RemoveAll();
        delete pRefList;
        if (!pcrime->GetRefCount())
        {
            delete pcrime;
            sprintf(string, "%s  murdering %s no one cared", GetFullName(), apRef->GetFullName());
            Interface::PrintLine(string);
        }
        else
            g_processManager.AddtoGlobalCrimeList(pcrime);
    }
    else
    {
        delete pcrime;
        sprintf(buffer2, "%s got away with murdering %s", GetFullName(), apRef->GetFullName());
        Interface::PrintLine(buffer2);
    }
    delete pTemp;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006113B0 XB1.2.1 0x823A3A80 PC1.2 0x00611060 PC1.1 0x006014F0 PC1.0 0x006015E0 XB1.0 ?.
SInt32 Character::TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwnership, SInt32 aiCrime)
{
    char string[300];
    if (!GetRace()->GetPlayable())
        return -1;
    Crime* pcrime;
    if (aiCrime == -1)
        pcrime = new Crime(TESPackage::CRIME_TYPE_TRESPASS, apRef, this, 0, 0, apOwnership);
    else
        pcrime = g_processManager.GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE_TRESPASS, aiCrime);
    if (!pcrime)
        return -1;
    BSSimpleList<TESObjectREFR*>* pRefList;
    BSSimpleList<TESObjectREFR*>* pTemp;
    Crime* pprevcrime;
    if (this != pPlayer && GetActorValue(ActorValue::SNEAK) == 100 && IsSneaking())
    {
        pprevcrime = g_processManager.GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE_TRESPASS, aiCrime);
        if (pprevcrime != pcrime)
            delete pcrime;
        else
            delete pprevcrime;
        return -1;
    }
    pRefList = g_processManager.SendCrimetoHighList(pcrime);
    if (!pRefList)
    {
        pprevcrime = g_processManager.GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE_TRESPASS, aiCrime);
        if (pprevcrime != pcrime)
            delete pcrime;
        else
            delete pprevcrime;
        return -1;
    }
    BSSimpleList<TESObjectREFR*>* pIter;
    for (pTemp = pRefList; pTemp; pTemp = pIter)
    {
        Actor* pactor = (Actor*)pTemp->m_item;
        if (!pactor)
            break;
        bool bpers = false;
        if (pactor == pcrime->GetCrimeTarget() || pcrime->GetCrimeTarget()->GetOwner() == pactor)
            bpers = true;
        if (apRef->IsPartofEvilFaction() && !pactor->IsPartofEvilFaction())
        {
            pIter = pTemp->m_pkNext;
            continue;
        }
        float dispostionmod = (float)pcrime->GetDispositionModforCrime(pactor, bpers);
        if (!pactor->IsActoraGuard())
            pactor->ModifyDispositionTowardActor(pcrime->GetCriminal(), dispostionmod);
        if (pcrime->DoesActorCareAboutCrime(pactor->GetDisposition(this), pactor))
        {
            pactor->InitiateAlarm(pcrime, 0, 1, 0);
            if (!IsPartofEvilFaction())
                pcrime->AddtoActorKnowList(this);
        }
        else
        {
            Script::SetCrimeVictim(apOwnership);
            pactor->SetDialogueItemTarget(pcrime->GetCriminal());
            TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 0xF);
            if (pcrime->GetCriminal() && pactor->GetShouldAttackActor(pcrime->GetCriminal()))
                pactor->StartCombat(pcrime->GetCriminal(), 0, 0, 0, 0, 1);
            else
                pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
            Script::SetCrimeVictim(0);
        }
        sprintf(string, "alarm Trespass sent to  %s ", pactor->GetFullName());
        Interface::PrintLine(string);
        pIter = pTemp->m_pkNext;
    }
    pRefList->RemoveAll();
    delete pRefList;
    if (pcrime->GetRefCount())
    {
        g_processManager.AddtoGlobalCrimeList(pcrime);
        delete pTemp;
        return pcrime->GetCrimeNumber();
    }
    {
        pprevcrime = g_processManager.GetCrimeinGlobalCrimeList(TESPackage::CRIME_TYPE_TRESPASS, aiCrime);
        if (pprevcrime != pcrime)
            delete pcrime;
        else
            delete pprevcrime;
        return -1;
    }
}

// Bounty for stealing a horse.
// GLOBAL PC1.2.1 0x00B376B0 XB1.2.1 ? PC1.2 0x00B376B0 PC1.1 0x00AF6A2C PC1.0 0x00ADE1F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldStealHorse;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060FD20 XB1.2.1 0x823A1A38 PC1.2 0x0060F9D0 PC1.1 0x005FFF40 PC1.0 0x00600030 XB1.0 ?.
void Character::StealHorseAlarm(TESObjectREFR* apRef)
{
    char string[0x12C];
    if (this == pPlayer)
    {
        if (apRef->GetExtra()->GetCrimeGold() <= 0.0f)
        {
            pPlayer->IncNumCrimes(TESPackage::CRIME_TYPE_STEAL_HORSE, 1);
            apRef->GetExtra()->AddtoCrimeGold((float)iCrimeGoldStealHorse.uValue.i);
            apRef->AddChange(CHANGE_OBJECT_EXTRA_OWNER);
        }
    }
    else if (GetActorValue(ActorValue::SNEAK) == 100 && IsSneaking())
        return;
    TESForm* apowner = apRef->GetOwner();
    Crime* pcrime = new Crime(TESPackage::CRIME_TYPE_STEAL_HORSE, apRef, this, 0, 0, apowner);
    BSSimpleList<TESObjectREFR*>* pTemp = g_processManager.SendCrimetoHighList(pcrime);
    BSSimpleList<TESObjectREFR*>* pRefList = pTemp;
    if (pRefList)
    {
        while (pTemp)
        {
            Actor* pactor = (Actor*)pTemp->m_item;
            if (!pactor)
                break;
            bool bpers = false;
            if (pactor == pcrime->GetCrimeTarget() || pcrime->GetCrimeTarget()->GetOwner() == pactor)
                bpers = true;
            if (!apRef->IsPartofEvilFaction() || pactor->IsPartofEvilFaction())
            {
                float dispostionmod = (float)pcrime->GetDispositionModforCrime(pactor, bpers);
                pactor->ModifyDispositionTowardActor(pcrime->GetCriminal(), dispostionmod);
                if (pcrime->DoesActorCareAboutCrime(pactor->GetDisposition(this), pactor))
                {
                    if (!IsPartofEvilFaction())
                    {
                        Script::SetCrimeVictim(apowner);
                        pcrime->AddtoActorKnowList(this);
                        pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                        TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 3);
                        pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                        Script::SetCrimeVictim(0);
                    }
                    pactor->InitiateAlarm(pcrime, 0, 1, 0);
                }
                else
                {
                    Script::SetCrimeVictim(apowner);
                    pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                    TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 0xE);
                    pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                    Script::SetCrimeVictim(0);
                }
            }
            pTemp = pTemp->m_pkNext;
        }
        pRefList->RemoveAll();
        delete pRefList;
        if (!pcrime->GetRefCount())
            delete pcrime;
        else
        {
            g_processManager.AddtoGlobalCrimeList(pcrime);
            Actor* pcriminal = pcrime->GetCriminal();
            TESNPC* pnpc = dynamic_cast<TESNPC*>(apowner);
            if (pcriminal == pPlayer)
            {
                if (!pnpc)
                {
                    TESFaction* pfac = dynamic_cast<TESFaction*>(apowner);
                    if (pfac && pPlayer->GetActorBase(false)->GetFactionRank(pfac, true) != -1)
                    {
                        pfac->SetPCSteal(true);
                        pfac->AddChange(CHANGE_FACTION_FLAGS);
                    }
                }
                else
                    pnpc->SetPCFactionFlags(PC_FACTIONFLAG_STEAL);
            }
        }
    }
    else
    {
        delete pcrime;
        sprintf(string, "%s got away with stealing horse", GetFullName());
        Interface::PrintLine(string);
    }
    delete pTemp;
}

// Scales the item weight into the noise of a theft.
// GLOBAL PC1.2.1 0x00B36C98 XB1.2.1 ? PC1.2 0x00B36C98 PC1.1 0x00AF5A20 PC1.0 0x00ADCB50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult;

// Theft message word.
// GLOBAL PC1.2.1 0x00B38EA8 XB1.2.1 ? PC1.2 0x00B38EA8 PC1.1 0x00AF8000 PC1.0 0x00ADF368 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGotAwayWithStealing;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006100B0 XB1.2.1 0x823A1FC0 PC1.2 0x0060FD60 PC1.1 0x006002D0 PC1.0 0x006003C0 XB1.0 ?.
void Character::StealAlarm(TESObjectREFR* apRef, TESBoundObject* apObj, SInt32 ainumb, SInt32 aiTotal, TESForm* apowner)
{
    char string[0x12C];
    if (this == pPlayer)
        pPlayer->IncNumCrimes(TESPackage::CRIME_TYPE_STEAL, ainumb);
    else if (GetActorValue(ActorValue::SNEAK) == 100)
        return;
    Actor* ptargactor = dynamic_cast<Actor*>(apRef);
    TESForm* powner = apowner;
    if (!apowner && ptargactor)
        powner = ptargactor->GetOwner();
    if (!GetRace()->GetPlayable())
        return;
    Crime* pcrime;
    if (apObj)
        pcrime = new Crime(TESPackage::CRIME_TYPE_STEAL, apRef, this, apObj, ainumb, apowner);
    else
        pcrime = new Crime(TESPackage::CRIME_TYPE_STEAL, apRef, this, 0, aiTotal, apowner);
    float fweight = TESWeightForm::GetFormWeight(apObj);
    fweight = fObjectWeightPickupDetectionMult.uValue.f * fweight;
    pCurrentProcess->SetDetectionModifier(fweight);
    BSSimpleList<TESObjectREFR*>* pTemp = g_processManager.SendCrimetoHighList(pcrime);
    BSSimpleList<TESObjectREFR*>* pRefList = pTemp;
    if (pRefList)
    {
        while (pTemp)
        {
            if (!pTemp->GetItem())
                break;
            Actor* pactor = (Actor*)pTemp->GetItem();
            bool bpers = false;
            if (pactor == pcrime->GetCrimeTarget() || pcrime->GetCrimeTarget()->IsAnOwner(pactor, true))
                bpers = true;
            if ((!apRef->IsPartofEvilFaction() || pactor->IsPartofEvilFaction()) && !pactor->IsTresPassing())
            {
                float dispostionmod = (float)pcrime->GetDispositionModforCrime(pactor, bpers);
                pactor->ModifyDispositionTowardActor(pcrime->GetCriminal(), dispostionmod);
                if (pcrime->DoesActorCareAboutCrime(pactor->GetDisposition(this), pactor))
                {
                    if (!IsPartofEvilFaction())
                    {
                        Script::SetCrimeVictim(powner);
                        pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                        TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 3);
                        pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                        pcrime->AddtoActorKnowList(this);
                        Script::SetCrimeVictim(0);
                    }
                    Script::SetActionFlag(pcrime->GetCriminal(), pactor->GetExtra(), 0x10000);
                    Script::SetActionFlag(pcrime->GetCrimeTarget(), pactor->GetExtra(), 0x400000);
                    pactor->InitiateAlarm(pcrime, 0, 1, 0);
                }
                else
                {
                    Script::SetCrimeVictim(powner);
                    pactor->SetDialogueItemTarget(pcrime->GetCriminal());
                    TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 0xE);
                    if (pcrime->GetCriminal() && pactor->GetShouldAttackActor(pcrime->GetCriminal()))
                        pactor->StartCombat(pcrime->GetCriminal(), 0, 0, 0, 0, 1);
                    else
                        pactor->GetCurrentAIProcess()->ProcessGreet(pactor, pTopic, 0, 0, 1);
                    Script::SetCrimeVictim(0);
                }
            }
            pTemp = pTemp->m_pkNext;
        }
        pRefList->RemoveAll();
        delete pRefList;
        if (!pcrime->GetRefCount())
        {
            delete pcrime;
        }
        else
        {
            g_processManager.AddtoGlobalCrimeList(pcrime);
            Actor* pcriminal = pcrime->GetCriminal();
            TESNPC* pnpc = dynamic_cast<TESNPC*>(apowner);
            if (pcriminal == pPlayer)
            {
                if (!pnpc)
                {
                    TESFaction* pfac = dynamic_cast<TESFaction*>(apowner);
                    if (pfac && pPlayer->GetActorBase(false)->GetFactionRank(pfac, true) != -1)
                    {
                        pfac->SetPCSteal(true);
                        pfac->AddChange(CHANGE_FACTION_FLAGS);
                    }
                }
                else
                    pnpc->SetPCFactionFlags(PC_FACTIONFLAG_STEAL);
            }
        }
    }
    else
    {
        delete pcrime;
        if (apObj)
            sprintf(string, "%s %s %s", GetFullName(), sGotAwayWithStealing.String(), apObj->GetObjectTypeName());
        else
            string[0] = 0;
        Interface::PrintLine(string);
    }
    delete pTemp;
}

extern SettingT<GameSettingCollection> sOk;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00610540 XB1.2.1 0x823A25B8 PC1.2 0x006101F0 PC1.1 0x00600740 PC1.0 0x00600830 XB1.0 ?.
void Character::PickpocketAlarm(TESObjectREFR* apRef, TESBoundObject* apObj, SInt32 ainumb)
{
    char buffer[0x12C];
    Actor* character = dynamic_cast<Actor*>(apRef);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (!character->IsActoraGuard())
    {
        if (!character->GetRace()->GetPlayable())
            return;
        if (character->IsTresPassing())
            return;
        if (!character->IsNPC())
            return;
        if (!character->GetRace()->GetPlayable())
            return;
    }
#else // 1.2 change: guards skip the checks, and the first race check moved from the thief to the target.
    if (!GetRace()->GetPlayable())
        return;
    if (character->IsTresPassing())
        return;
    if (!character->IsNPC())
        return;
    if (!character->GetRace()->GetPlayable())
        return;
#endif
    if (this != pPlayer && GetActorValue(ActorValue::SNEAK) == 100 && IsSneaking())
        return;
    Crime* pcrime = new Crime(TESPackage::CRIME_TYPE_PICKPOCKET, apRef, this, apObj, ainumb, 0);
    bool bpers = false;
    if (apRef == pcrime->GetCrimeTarget() || pcrime->GetCrimeTarget()->GetOwner() == apRef)
        bpers = true;
    Actor* ptargactor = (Actor*)apRef;
    DetectionState* pdetect = ptargactor->GetCurrentAIProcess()->GetDetectionState(pcrime->GetCriminal());
    if (!pdetect)
        ptargactor->GetCurrentAIProcess()->InsertIntoDetectionArray(ptargactor, DETECTION_SEEN);
    else
        pdetect->eDetectionLevel = DETECTION_SEEN;
    if (IsPartofEvilFaction() && !apRef->IsPartofEvilFaction())
    {
        sprintf(buffer, "%s  tried to pickpocket %s and %s did not care", pPlayer->GetFullName(), (pcrime->GetCrimeTarget())->GetFullName(), apRef->GetFullName());
        Interface::CreateMessageMenu(buffer, 0, 1, sOk.uValue.str, (const char*)0);
    }
    else
    {
        float dispostionmod = (float)pcrime->GetDispositionModforCrime(ptargactor, bpers);
        ptargactor->ModifyDispositionTowardActor(pcrime->GetCriminal(), dispostionmod);
        TESNPC* pnpc = dynamic_cast<TESNPC*>(static_cast<TESBoundObject*>(apRef->GetObjectReference()));
        if (this == pPlayer && pnpc)
            pnpc->SetPCFactionFlags(PC_FACTIONFLAG_STEAL);
        if (pcrime->DoesActorCareAboutCrime(ptargactor->GetDisposition(pcrime->GetCriminal()), ptargactor))
        {
            character->GetCurrentAIProcess()->SetPickpocketed(1);
            if (!IsInCombatantFaction())
            {
                Script::SetCrimeVictim(character->GetObjectReference());
                pcrime->AddtoActorKnowList(this);
                ptargactor->SetDialogueItemTarget(pcrime->GetCriminal());
                TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 7);
                ptargactor->GetCurrentAIProcess()->ProcessGreet(ptargactor, pTopic, 0, 0, 1);
                Script::SetCrimeVictim(0);
            }
            ptargactor->InitiateAlarm(pcrime, 0, 1, 0);
        }
        else
        {
            Script::SetCrimeVictim(character->GetObjectReference());
            ptargactor->SetDialogueItemTarget(pcrime->GetCriminal());
            TESTopic* pTopic = TESTopic::GetTopic(DT_COMBAT, 0xD);
            if (pcrime->GetCriminal() && ptargactor->GetShouldAttackActor(pcrime->GetCriminal()))
                ptargactor->StartCombat(pcrime->GetCriminal(), 0, 0, 0, 0, 1);
            else
                ptargactor->GetCurrentAIProcess()->ProcessGreet(ptargactor, pTopic, 0, 0, 1);
            Script::SetCrimeVictim(0);
        }
    }
    if (!pcrime->GetRefCount())
    {
        delete pcrime;
        return;
    }
    g_processManager.AddtoGlobalCrimeList(pcrime);
    Actor* pcriminal = pcrime->GetCriminal();
    TESActorBase* pactorbase = ptargactor->GetActorBase(true);
    if (pactorbase->GetFactionList()->IsEmpty())
        pactorbase = ptargactor->GetActorBase(false);
    TESNPC* baseNPC = dynamic_cast<TESNPC*>(pactorbase);
    if (pcriminal == pPlayer)
        baseNPC->SetPCFactionFlags(PC_FACTIONFLAG_STEAL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006116D0 XB1.2.1 0x823A3E40 PC1.2 0x00611380 PC1.1 0x005FE5A0 PC1.0 0x005FE6A0 XB1.0 ?.
void Character::EndDialogue()
{
    if (!pCurrentProcess || pSaveLoadGame->GetLoading())
        return;
    TESPackage* package = this->pCurrentProcess->pCurrentPackage;
    if (!package || package->GetPackType() != 0x12)
    {
        TESObjectREFR* pdialogHeadTarget = pCurrentProcess->GetCurrentHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE_DIALOG);
        pCurrentProcess->ClearDialogHeadTrackTarget();
        pCurrentProcess->SetDefaultHeadTrackTarget(pdialogHeadTarget);
        fUpdateTargetTimer = 1.0f;
        return;
    }
    DialoguePackage* pdpack = dynamic_cast<DialoguePackage*>(package);
    if (!pdpack)
        return;
    if (pdpack->phandle)
        pdpack->DeleteSoundHandle();
    Actor* pconact = pdpack->GetActorStartedConversation();
    Actor* ptaract = pdpack->GetTargetOfConversation();
    g_processManager.LipBackgroundManager.CancelLipFile(pconact);
    g_processManager.LipBackgroundManager.CancelLipFile(ptaract);
    if (pconact)
        pconact->GetCurrentAIProcess()->ClearDialogHeadTrackTarget();
    if (ptaract)
        ptaract->GetCurrentAIProcess()->ClearDialogHeadTrackTarget();
    if (pconact && ptaract)
    {
        pconact->GetCurrentAIProcess()->SetDefaultHeadTrackTarget(ptaract);
        ptaract->GetCurrentAIProcess()->SetDefaultHeadTrackTarget(pconact);
        pconact->fUpdateTargetTimer = 1.0f;
        ptaract->fUpdateTargetTimer = 1.0f;
        pconact->GetCurrentAIProcess()->SetLipFileFailed(0);
        ptaract->GetCurrentAIProcess()->SetLipFileFailed(0);
    }
    Animation* panim = pconact->GetAnimation();
    if (panim)
        panim->SpecialIdleFree(1, 0);
    panim = ptaract->GetAnimation();
    if (panim)
        panim->SpecialIdleFree(1, 0);
    if (pconact->GetCurrentAIProcess())
        pconact->GetCurrentAIProcess()->SetLastSpeakingEmotion(DE_NEUTRAL);
    if (ptaract->GetCurrentAIProcess())
        ptaract->GetCurrentAIProcess()->SetLastSpeakingEmotion(DE_NEUTRAL);
    ptaract->GetCurrentPackage();
    pconact->GetCurrentPackage();
    pconact->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
    if (pconact->GetExtra()->GetPackageExtra())
    {
        pconact->GetCurrentAIProcess()->pCurrentPackage = pconact->GetExtra()->GetPackageExtra();
        AddChangeFlagsForPackage(pconact->GetCurrentAIProcess()->pCurrentPackage);
        pconact->GetCurrentAIProcess()->iCurrentProcedureIndex = pconact->GetExtra()->GetPackageExtraIndex();
        pconact->GetCurrentAIProcess()->SetTarget(this->m_Extra.GetPackageExtraTarget());
        pconact->SetActionComplete(m_Extra.GetPackageExtraComplete());
        pconact->GetCurrentAIProcess()->SetTargetActivated(m_Extra.GetPackageExtraActivate());
        pconact->GetExtra()->RemovePackageExtra();
        if (!pDataHandler->GetClearingData())
            pconact->GetCurrentAIProcess()->CheckforNewPackage(pconact, 1);
    }
    else
    {
        pconact->GetCurrentAIProcess()->pCurrentPackage = 0;
        pconact->GetCurrentAIProcess()->iCurrentProcedureIndex = 0;
        pconact->GetCurrentAIProcess()->SetTarget(0);
        pconact->SetActionComplete(0);
        pconact->GetCurrentAIProcess()->SetTargetActivated(0);
        if (!pDataHandler->GetClearingData())
            pconact->GetCurrentAIProcess()->CheckforNewPackage(pconact, 1);
    }
    if (ptaract->IsinDialogue())
    {
        ptaract->RemoveChange(CHANGE_ACTOR_NONSAVED_PACKAGE | CHANGE_ACTOR_INTERRUPT_PACKAGE);
        if (ptaract->GetExtra()->GetPackageExtra())
        {
            ptaract->GetCurrentAIProcess()->pCurrentPackage = ptaract->GetExtra()->GetPackageExtra();
            AddChangeFlagsForPackage(ptaract->GetCurrentAIProcess()->pCurrentPackage);
            ptaract->GetCurrentAIProcess()->iCurrentProcedureIndex = ptaract->GetExtra()->GetPackageExtraIndex();
            ptaract->GetCurrentAIProcess()->SetTarget(ptaract->GetExtra()->GetPackageExtraTarget());
            ptaract->SetActionComplete(m_Extra.GetPackageExtraComplete());
            ptaract->GetCurrentAIProcess()->SetTargetActivated(m_Extra.GetPackageExtraActivate());
            ptaract->GetExtra()->RemovePackageExtra();
        }
        else if (ptaract->GetCurrentAIProcess())
        {
            ptaract->GetCurrentAIProcess()->pCurrentPackage = 0;
            ptaract->GetCurrentAIProcess()->iCurrentProcedureIndex = 0;
            ptaract->GetCurrentAIProcess()->SetTarget(0);
            ptaract->SetActionComplete(0);
            ptaract->GetCurrentAIProcess()->SetTargetActivated(0);
        }
        if (ptaract->GetCurrentAIProcess() && !pDataHandler->GetClearingData())
            ptaract->GetCurrentAIProcess()->CheckforNewPackage(ptaract, 1);
    }
    if (pSaveLoadGame->GetLoading())
        pSaveLoadGame->DeleteForm(pdpack);
    else
        delete pdpack;
}

// GLOBAL PC1.2.1 0x00B36A70 XB1.2.1 0x82A71A3C PC1.2 0x00B36A70 PC1.1 0x00AF5D50 PC1.0 0x00ADCC30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberGuardsCrimeResponse;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0060F250 XB1.2.1 0x823A0830 PC1.2 0x0060EF00 PC1.1 0x005FF5C0 PC1.0 0x005FF6B0 XB1.0 ?.
void Character::InitiateAlarm(Crime* apCrime, SInt32 aiProcedureIndex, bool abSendAlarm, Actor* apActor)
{
    if (pCurrentProcess && pCurrentProcess->pCurrentPackage && pCurrentProcess->pCurrentPackage->GetPackType() == 0xF)
        return;
    if (apCrime)
    {
        switch (apCrime->GetCrimeType())
        {
        case TESPackage::CRIME_TYPE_ATTACK:
            Script::SetActionFlag(apCrime->GetCriminal(), GetExtra(), 0x80000);
            Script::SetActionFlag(apCrime->GetCrimeTarget(), GetExtra(), 0x2000000);
            break;
        case TESPackage::CRIME_TYPE_MURDER:
            Script::SetActionFlag(apCrime->GetCriminal(), GetExtra(), 0x100000);
            Script::SetActionFlag(apCrime->GetCrimeTarget(), GetExtra(), 0x4000000);
            break;
        case TESPackage::CRIME_TYPE_STEAL:
            Script::SetActionFlag(apCrime->GetCriminal(), GetExtra(), 0x10000);
            Script::SetActionFlag(apCrime->GetCrimeTarget(), GetExtra(), 0x400000);
            break;
        case TESPackage::CRIME_TYPE_TRESPASS:
            Script::SetActionFlag(apCrime->GetCriminal(), GetExtra(), 0x40000);
            Script::SetActionFlag(apCrime->GetCrimeTarget(), GetExtra(), 0x1000000);
            break;
        case TESPackage::CRIME_TYPE_STEAL_HORSE:
            Script::SetActionFlag(apCrime->GetCriminal(), GetExtra(), 0x200000);
            Script::SetActionFlag(apCrime->GetCrimeTarget(), GetExtra(), 0x8000000);
            break;
        case TESPackage::CRIME_TYPE_PICKPOCKET:
            Script::SetActionFlag(apCrime->GetCriminal(), GetExtra(), 0x20000);
            Script::SetActionFlag(apCrime->GetCrimeTarget(), GetExtra(), 0x800000);
            break;
        }
    }
    if (GetHorse() && !this->pCurrentProcess->GetSitSleepState())
    {
        GetHorse()->SetRider(0);
        SetHorse(0);
    }
    if (IsActoraGuard())
    {
        if (apCrime && !apActor)
            apActor = apCrime->GetCriminal();
        BSSimpleList<TESObjectREFR*>* plistchase = g_processManager.IsActorTargetingREFinPackage(apActor, PTYPE_ALARM, 0);
        if (!plistchase)
            apActor->GetCurrentAIProcess()->SetNumberGuardsArresting(0);
        else
        {
            apActor->GetCurrentAIProcess()->SetNumberGuardsArresting(plistchase->ItemsInList());
        }
        if ((SInt32)apActor->GetCurrentAIProcess()->GetNumberGuardsArresting() >= iNumberGuardsCrimeResponse.uValue.i)
        {
            if (apCrime && apCrime->GetCriminal()->IsNpc() && !apCrime->bgoldadded
                && (GetActorValue(ActorValue::RESPONSIBILITY) >= 100 || GetClass()->IsGuard()))
            {
                TESActorBase* pactorbase = GetActorBase(true);
                if (pactorbase->GetFactionList()->IsEmpty())
                    pactorbase = GetActorBase(false);
                TESNPC* pNpc = dynamic_cast<TESNPC*>(pactorbase);
                float fcrimegold = apCrime->GetCrimeGoldAmount();
                fcrimegold = pNpc->GetFactionCrimeGoldMod() * fcrimegold;
                apCrime->GetCriminal()->ModCrimeGold(fcrimegold);
                apCrime->bgoldadded = true;
            }
            return;
        }
        if (apActor == pPlayer && pPlayer->bBeingChased)
        {
            if (apCrime && apCrime->GetCriminal()->IsNpc() && !apCrime->bgoldadded
                && (GetActorValue(ActorValue::RESPONSIBILITY) >= 100 || GetClass()->IsGuard()))
            {
                TESActorBase* pactorbase = GetActorBase(true);
                if (pactorbase->GetFactionList()->IsEmpty())
                    pactorbase = GetActorBase(false);
                TESNPC* pNpc = dynamic_cast<TESNPC*>(pactorbase);
                float fcrimegold = apCrime->GetCrimeGoldAmount();
                fcrimegold = pNpc->GetFactionCrimeGoldMod() * fcrimegold;
                apCrime->GetCriminal()->ModCrimeGold(fcrimegold);
                apCrime->bgoldadded = true;
                apCrime->bguardrespond = true;
            }
            pCurrentProcess->EnterCombat(this, apActor, 0, 0, 0, 0, 0, 0, 0, 1);
            return;
        }
        apActor->GetCurrentAIProcess()->ModNumberGuardsArresting(1);
    }
    if (GetSitSleepState() == SIT_SLEEP_IS_SLEEPING)
        InitiateGetUpPackage();
    AlarmPackage* palarm = 0;
    TESPackage* pPack = GetPackageSetAsPcurrent();
    if (pPack && pPack->IsInterruptPackage())
        pPack = m_Extra.GetPackageExtra();
    if (IsInCombat(false) || IsDead(false) || IsFleeing(0)
        || (pPack && pPack->GetDefensive() && apCrime && apCrime->GetCrimeTarget() != pCurrentProcess->GetTarget()))
    {
        if ((UInt8)abSendAlarm)
        {
            if (apCrime && apCrime->pcriminal->IsNpc() && !apCrime->bgoldadded
                && (GetActorValue(ActorValue::RESPONSIBILITY) >= 100 || GetClass()->IsGuard()))
            {
                TESActorBase* pactorbase = GetActorBase(true);
                if (pactorbase->GetFactionList()->IsEmpty())
                    pactorbase = GetActorBase(false);
                TESNPC* pNpc = dynamic_cast<TESNPC*>(pactorbase);
                float fcrimegold = apCrime->GetCrimeGoldAmount();
                fcrimegold = pNpc->GetFactionCrimeGoldMod() * fcrimegold;
                apCrime->GetCriminal()->ModCrimeGold(fcrimegold);
                apCrime->bgoldadded = true;
            }
            if (!IsDead(false) && !apCrime->GetReportedflag())
                pCurrentProcess->CallforHelp(this, apCrime->GetCriminal(), apCrime);
            return;
        }
    }
    pCurrentProcess->SetRunOncePackage(0);
    if (GetCurrentPackage())
    {
        if (GetCurrentPackage()->GetPackType() == 0xF)
            palarm = (AlarmPackage*)GetCurrentPackage();
        else if (GetCurrentPackage()->IsInterruptPackage())
            Actor::EndInterruptPackage();
    }
    if (apCrime)
    {
        if (apCrime && apCrime->pcriminal->IsNpc() && !apCrime->bgoldadded
            && (GetActorValue(ActorValue::RESPONSIBILITY) >= 100 || GetClass()->IsGuard()))
        {
            TESActorBase* pactorbase = GetActorBase(true);
            if (pactorbase->GetFactionList()->IsEmpty())
                pactorbase = GetActorBase(false);
            TESNPC* pNpc = dynamic_cast<TESNPC*>(pactorbase);
            float fcrimegold = apCrime->GetCrimeGoldAmount();
            fcrimegold = pNpc->GetFactionCrimeGoldMod() * fcrimegold;
            apCrime->GetCriminal()->ModCrimeGold(fcrimegold);
            apCrime->bgoldadded = true;
        }
        if (GetClass()->IsGuard())
        {
            apCrime->bguardrespond = true;
            if (apCrime->GetCriminal() == pPlayer && pPlayer->GetisInJail())
            {
                pPlayer->SetEscaped(1);
                pCurrentProcess->EnterCombat(this, pPlayer, 0, 0, 0, 0, 0, 0, 0, 1);
                return;
            }
            if (apCrime->GetCriminal()->IsNpc() && apCrime->pcriminal != pPlayer && !apCrime->GetCriminal()->IsInCombat(true)
                && apCrime->pcriminal->GetRefPersists())
            {
                Actor* pCrim = apCrime->GetCriminal();
                if (!pCrim->IsFleeing(0))
                    pCrim->InitiateFlee(this, 0, 1, 0, 0);
                FleePackage* ppack = dynamic_cast<FleePackage*>(pCrim->GetCurrentPackage());
                if (ppack)
                    ppack->AddPursuingActor(this);
            }
        }
    }
    if (!palarm)
    {
        TESPackage* pTempPack = GetCurrentAIProcess()->pCurrentPackage;
        AlarmPackage* newPackage = new AlarmPackage(apCrime);
        newPackage->SetPackType(PTYPE_ALARM);
        if (pTempPack)
        {
            bool bHorse = pTempPack->GetHorseFlag();
            if (bHorse)
                newPackage->PackData.iPackFlags |= 0x800000;
            else
                newPackage->PackData.iPackFlags &= ~0x800000;
            bool bArmor = pTempPack->GetForceUnequipArmor();
            if (bArmor)
                newPackage->PackData.iPackFlags |= 0x100000;
            else
                newPackage->PackData.iPackFlags &= ~0x100000;
            newPackage->SetForceUnequipWeapon(pTempPack->GetForceUnequipWeapon());
        }
        newPackage->SetMustComplete(true);
        newPackage->SetMustReachLocation(true);
        PackageLocation* ploc = new PackageLocation;
        ploc->SetLocType(PLT_REFERENCE);
        if (apCrime)
            ploc->SetLocReference(apCrime->GetCriminal());
        else
            ploc->SetLocReference(apActor);
        newPackage->SetPackageLocation(ploc);
        delete ploc;
        PackageTarget* pnew = new PackageTarget;
        newPackage->SetPackageTarget(pnew);
        delete pnew;
        newPackage->ePROCEDURE_TYPE = PACKAGE_PROCEDURE_ALARM;
        newPackage->GetPackageTarget()->SetTargType(PTT_REFERENCE);
        if (apCrime)
            newPackage->GetPackageTarget()->SetTargReference(apCrime->GetCriminal());
        else
            newPackage->GetPackageTarget()->SetTargReference(apActor);
        pCurrentProcess->ComputeLastTimeProcessed();
        if (pCurrentProcess->pCurrentPackage)
            this->m_Extra.SetPackageExtra(pCurrentProcess->pCurrentPackage, pCurrentProcess->iCurrentProcedureIndex, pCurrentProcess->GetTarget(), pCurrentProcess->GetCurrentActionComplete(), pCurrentProcess->IsTargetActivated());
        PutCreatedPackage(newPackage, 0, 1);
        if (apCrime)
            apCrime->AddtoActorKnowList(this);
        pCurrentProcess->SetProcedureIndexRunning(aiProcedureIndex);
    }
    else if (apCrime && palarm->pPackTarg->GetTargReference() == apCrime->GetCriminal() && !palarm->IsCrimeInList(apCrime))
        palarm->AddCrime(apCrime);
}

// Named after their game setting strings.
// GLOBAL PC1.2.1 0x00B36840 XB1.2.1 ? PC1.2 0x00B36840 PC1.1 0x00AF5A18 PC1.0 0x00ADCC48 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDispBase;

// GLOBAL PC1.2.1 0x00B36848 XB1.2.1 ? PC1.2 0x00B36848 PC1.1 0x00AF5E00 PC1.0 0x00ADCDE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDispMult;

// GLOBAL PC1.2.1 0x00B36850 XB1.2.1 ? PC1.2 0x00B36850 PC1.1 0x00AF5D40 PC1.0 0x00ADCEE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightAggrBase;

// GLOBAL PC1.2.1 0x00B36858 XB1.2.1 ? PC1.2 0x00B36858 PC1.1 0x00AF5980 PC1.0 0x00ADD050 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightAggrMult;

// GLOBAL PC1.2.1 0x00B36860 XB1.2.1 ? PC1.2 0x00B36860 PC1.1 0x00AF5E50 PC1.0 0x00ADCD50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDistanceBase;

// GLOBAL PC1.2.1 0x00B36868 XB1.2.1 ? PC1.2 0x00B36868 PC1.1 0x00AF5ABC PC1.0 0x00ADCCE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightDistanceMult;

// GLOBAL PC1.2.1 0x00B36870 XB1.2.1 ? PC1.2 0x00B36870 PC1.1 0x00AF5D38 PC1.0 0x00ADCC10 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightFriendDispBase;

// GLOBAL PC1.2.1 0x00B36878 XB1.2.1 ? PC1.2 0x00B36878 PC1.1 0x00AF5DA8 PC1.0 0x00ADCF50 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFightFriendDispMult;

// GLOBAL PC1.2.1 0x00B36A58 XB1.2.1 ? PC1.2 0x00B36A58 PC1.1 0x00AF5EA0 PC1.0 0x00ADD048 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fCrimeAlarmRespMult;

// Whether a value scaled by fCrimeAlarmRespMult exceeds a threshold.
namespace AiFormulas { bool ComputeShouldSendAlarm(SInt32 aiThreshold, SInt32 aiValue); }
namespace AiFormulas { SInt32 WantsEngageCombat(SInt32 disposition, SInt32 aiDispTowardTargetCombatant, SInt32 value, float distance, bool abTargetInCombat, bool abCreature, bool abIsACrime, SInt32 aiResponsibility); }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0060E2E0 XB1.2.1 0x823A02B8 PC1.2 0x0060DF80 PC1.1 0x005FE120 PC1.0 0x005FE220 XB1.0 ?.
void Character::ApplyVampirismEffect(float afAmount)
{
    TESNPC* pnpc = dynamic_cast<TESNPC*>(static_cast<TESBoundObject*>(GetObjectReference()));
    pnpc->SetVampirismEffect(afAmount);
}

// FUNCTION PC1.2.1 0x0060E4F0 XB1.2.1 0x8239F1D8 PC1.2 0x0060E190 PC1.1 0x005FF000 PC1.0 0x005FF0F0 XB1.0 ?.
Character::Character()
{
    SetFormType(ACHR_ID);
    pBiped = 0;
    fArmorRating = -1.0f;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0060E540 XB1.2.1 ? PC1.2 0x0060E1F0 PC1.1 0x005FDCE0 PC1.0 0x005FDDE0 XB1.0 ?.
Character::Character(bool abadd)
    : Actor(abadd)
{
    SetFormType(ACHR_ID);
    pBiped = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00612240 XB1.2.1 0x823A4990 PC1.2 0x00611EF0 PC1.1 0x00601820 PC1.0 0x00601910 XB1.0 ?.
void Character::InitiateMountHorsePackage(Creature* apHorse)
{
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    MagicCaster* caster = 0;
    MagicTarget::Dispel(MagicSystem::BOUND_AXE, caster);
    MagicTarget::Dispel(MagicSystem::BOUND_BOW, caster);
    MagicTarget::Dispel(MagicSystem::BOUND_DAGGER, caster);
    MagicTarget::Dispel(MagicSystem::BOUND_MACE, caster);
    MagicTarget::Dispel(MagicSystem::BOUND_SWORD, caster);
#endif
    SetHorse(apHorse);
    if (pCurrentProcess && pCurrentProcess->GetAnimAction() == ANIM_ACTION_BLOCK)
        Actor::SetBlock(0);
    SetWantWeaponDrawn(0);
    apHorse->SetRider(this);
    TESPackage* ppack = new TESPackage;
    ppack->SetPackType(PTYPE_MOUNT_HORSE);
    ppack->SetMustReachLocation(false);
    ppack->SetMustComplete(true);
    PackageLocation* ploc = new PackageLocation;
    ploc->SetLocType(PLT_REFERENCE);
    ploc->SetLocReference(apHorse);
    ppack->SetPackageLocation(ploc);
    delete ploc;
    PackageTarget* pnew = new PackageTarget;
    ppack->SetPackageTarget(pnew);
    delete pnew;
    ppack->CalculateProcedureType();
    ppack->GetPackageTarget()->SetTargType(PTT_REFERENCE);
    ppack->GetPackageTarget()->SetTargReference(apHorse);
    if ((SInt32)this->pCurrentProcess->GetProcessLevel() < PROCESS_TYPE_MIDDLE_LOW)
        PutCreatedPackage(ppack, true, true);
    else
        PutCreatedPackage(ppack, false, true);
    NiPoint3* ridePos = (NiPoint3*)pCurrentProcess->GetFurnitureMarker();
    if (ridePos)
        *ridePos = apHorse->GetEntryPoint();
    apHorse->SetScale(GetScale());
    if (!apHorse->IsAnOwner(this, true) && apHorse->GetOwner())
        StealHorseAlarm(apHorse);
    if (this == pPlayer || GetSitSleepState() != SIT_SLEEP_WAITING_FOR_SIT_ANIM)
        return;
    if (apHorse->GetAnimAction() == ANIM_ACTION_WAIT_FOR_SPECIAL_IDLE)
    {
        UInt32 igroup = apHorse->GetCollisionFilter().GetGroup();
        NiNode* pav = (NiNode*)Get3D();
        bhkCharacterController* pcon = GetCharController();
        pcon->SetCollisionGroup(igroup);
        bhkWorld::SetGroup(pav, igroup, true, false);
    }
    pCurrentProcess->AddToProcedureIndexRunning(this, 1);
}

void RecursivelyRemoveAllDecals(NiAVObject* apObject);
extern SettingT<GameSettingCollection> sHandToHandIcon;



// Name prefix of the torch node.

// GLOBAL PC1.2.1 0x00B06608 XB1.2.1 ? PC1.2 0x00B06608 PC1.1 0x00AEE890 PC1.0 0x00AD7E90 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bLoadHelmetsInBackground;

// Slot numbers of the race body parts.


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00478350 XB1.2.1 ? PC1.2 0x00478170 PC1.1 0x00470F60 PC1.0 0x00471000 XB1.0 ?.
extern void (NiGeometry::* const g_pfnNiGeometrySetSkinInstance)(NiSkinInstance*);
void (NiGeometry::* const g_pfnNiGeometrySetSkinInstance)(NiSkinInstance*) = &NiGeometry::SetSkinInstance;

// Names of the biped slots.

UInt32 GetNewCollisionSystemGroup();

// FUNCTION PC1.2.1 0x00477FF0 XB1.2.1 ? PC1.2 0x00477E60 PC1.1 0x00471430 PC1.0 0x004714D0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,NiObject *,bool>;


class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// FUNCTION PC1.2.1 0x00478010 XB1.2.1 0x821A7B10 PC1.2 0x00477E80 PC1.1 0x00471450 PC1.0 0x004714F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00478C40 XB1.2.1 0x821A7B78 PC1.2 0x00478A80 PC1.1 0x00471990 PC1.0 0x00471A50 XB1.0 ?.

// FUNCTION PC1.2.1 0x00478040 XB1.2.1 0x821A7C40 PC1.2 0x00477EB0 PC1.1 0x00471490 PC1.0 0x00471530 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, NiObject *, bool >;

// FUNCTION PC1.2.1 0x00477FD0 XB1.2.1 ? PC1.2 0x00477E40 PC1.1 0x00471410 PC1.0 0x004714B0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B06608 XB1.2.1 ? PC1.2 0x00B06608 PC1.1 0x00AEE890 PC1.0 0x00AD7E90 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bLoadHelmetsInBackground;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Script::SetCrimeVictim(TESForm* a)
{
    pCrimeVictim = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESPackage::GetDefensive()
{
    return ((PackData.iPackFlags >> 22) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 TrespassPackage::GetNumberActors()
{
    return iNumberActors;
}
