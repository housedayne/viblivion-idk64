// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptFunctions.cpp).
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#ifdef XENON
#include "TESShared/Settings/XSettingsFile.h"
#include "Oblivion/Misc/XGamerProfile.h"
#endif
#include "BSShader/GethitShader.h"
#include "Oblivion/Interface/Interface.h"
#include "Repro.h"
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkAvoidBox.h"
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
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/HDRShader.h"
#include "BSShader/MapShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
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
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/BSFogProperty.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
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
#include "TESShared/ExtraDataObjects.h"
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
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestStage.h"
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
#include <stdio.h>
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSShared/BSFurnitureMarker.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "Oblivion/Pathfinding/PathLow.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESForm.h"
#include "BSShader/BlurShader.h"
#include "TESShared/TESScriptShared.h"
#include "Oblivion/Misc/Main.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSShared/BSArchive.h"
#include "BSShader/BSShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/ShadowSceneLight.h"


extern float fDisposition;
extern float fInCell;
extern float fInFaction;
extern float fIsPlayableRace;
extern TESObjectREFR* pDispositionActor;
extern TESForm* pDispositionTarget;
extern TESObjectCELL* pInCell;
extern TESObjectREFR* pInCellRef;
extern TESFaction* pFaction;
extern TESObjectREFR* pInFactionRef;
extern TESObjectREFR* pIsPlayableRaceRef;




// Moves a reference to a marker plus an offset.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00512540 XB1.2.1 0x8225AF80 PC1.2 0x00512690 PC1.1 0x00505D30 PC1.0 0x00506150 XB1.0 ?.
void Script::MoveToFunctionBase(TESObjectREFR* apMoveRef, TESObjectREFR* apTargetRef, float afX, float afY, float afZ)
{
    if (apMoveRef == pPlayer && pPlayer->IsDead(false))
        return;
    if (!apMoveRef)
        return;
    if (!apTargetRef)
        return;
    if (apMoveRef->IsActor())
        g_processManager.StopCombatandAlarmonActor((Actor*)apMoveRef, 0);
    TESObjectCELL* pCell = apTargetRef->GetParentCell();
    TESWorldSpace* pWorld = apTargetRef->GetWorldSpace();
    NiPoint3 rotation = apTargetRef->GetData()->Angle;
    NiPoint3 position = apTargetRef->GetLocationOnReference();
    position.x += afX;
    position.y += afY;
    position.z += afZ;
    if (apMoveRef == pPlayer)
    {
        if (pExteriorCellLoader)
            pExteriorCellLoader->CancelAllCellLoads();
        if (pDistantLODLoader)
            pDistantLODLoader->CancelAllCellLoads();
        if (!pCell && pWorld)
        {
            SInt32 icellx = FastFloatToInt(position.x) >> 12;
            SInt32 icelly = FastFloatToInt(position.y) >> 12;
            pCell = pWorld->GetCellFromCellCoord(icellx, icelly);
            if (!pCell)
            {
                pCell = pWorld->LoadCell(icellx, icelly);
                if (!pCell)
                    pCell = pDataHandler->NewCell(0, icellx, icelly, pWorld);
            }
            pPlayer->bForceQuestTargetUpdate = 1;
        }
        if (pCell)
        {
            MenuConsole* menu = MenuConsole::Instance(true);
            if (menu->IsVisible())
            {
                menu->ToggleVisible();
                InterfaceManager::Instance(false, true)->PopFromEnterStack(3, 0);
            }
            rotation.x = 0.0f;
            rotation.y = 0.0f;
            pPlayer->PositionPlayer(position, rotation, pCell, 1);
            apMoveRef->MoveHavok(0);
            pPlayer->bForceQuestTargetUpdate = 1;
        }
    }
    else
    {
        apMoveRef->SetLocationOnReference(position);
        apMoveRef->MoveHavok(0);
        if (apMoveRef->IsMobileObject())
        {
            bhkCharacterController* pcon = ((MobileObject*)apMoveRef)->GetCharController();
            if (pcon)
                pcon->SetPosition(position);
        }
        if (pCell && tes->IsCellLoaded(pCell, false))
        {
            apMoveRef->SetAngleOnReferenceZ(rotation.z);
            apMoveRef->SetAngleOnReferenceX(0.0f);
        }
        else if (apMoveRef != pPlayer)
        {
            apMoveRef->SetAngleOnReferenceX(FLT_MAX);
        }
        TESObjectREFR::MoveRefToNewSpace(apMoveRef, pCell, pWorld);
        {
            Actor* pactor = dynamic_cast<Actor*>(apMoveRef);
            if (pactor)
            {
                if (pactor->GetCurrentAIProcess())
                {
                    pactor->GetCurrentAIProcess()->ComputeLastTimeProcessed();
                    Character* pcharacter = (Character*)pactor;
                    pcharacter->EvaluatePackage();
                    pactor->GetCurrentAIProcess()->ClearPathSystem(pactor);
                }
                else
                    Warning("Actor being moved is Disabled he has no process");
            }
        }
    }
    pPlayer->CheckForQuestTargetUpdate(apMoveRef);
}

// INIT PC1.2.1 0x009E3A20 XB1.2.1 0x829E5330 PC1.2 0x009E3740 PC1.1 0x009AF2B0 PC1.0 0x009A31B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1C0D0 XB1.2.1 0x82A196A8 PC1.2 0x00A1BDF0 PC1.1 0x009F20E0 PC1.0 0x009E0A60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09EF0 XB1.2.1 ? PC1.2 0x00B09EF0 PC1.1 0x00AF400C PC1.0 0x00ADB97C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> ScriptCompiler::sBetaCommentFile("sBetaCommentFileName:General", "");

extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<GameSettingCollection> sSkillIncreased;
extern SettingT<GameSettingCollection> sMeditate;
extern SettingT<GameSettingCollection> sYour;
extern SettingT<INISettingCollection> bAllowScriptedAutosave;

// Whether a menu mode is active. Defined in ActorProcessControl.cpp.

// Used item state of the idle being picked. Names unknown.

// References queued for script processing.

// GLOBAL PC1.2.1 0x00B09E28 XB1.2.1 ? PC1.2 0x00B09E28 PC1.1 0x00AF3F84 PC1.0 0x00ADB8F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fQuestScriptDelayTime;


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507650 XB1.2.1 0x82248FD8 PC1.2 0x005077A0 PC1.1 0x004F6C20 PC1.0 0x004F7110 XB1.0 ?.
bool Script::ActivateFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTargRef = 0;
    SInt32 iNormalActivate = 0;
    if (pPlayer == apRefObject)
    {
        Warning("Never have the player character activate something in a script very Bad");
        return false;
    }
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargRef, &iNormalActivate))
        return false;
    if (apRefObject)
    {
        if (!pTargRef)
        {
            pTargRef = apRefObject->GetActionRef();
            if (!pTargRef)
                return true;
        }
        if (!pTargRef->GetDisabled())
        {
            if (!iNormalActivate)
            {
                apRefObject->ClearAction(OBJECT_ACTION_USE_DEFAULT);
                apRefObject->ClearAction(OBJECT_ACTION_ACTIVATE);
                apRefObject->Activate(pTargRef, 0, 0, 1);
                apRefObject->SetAction(OBJECT_ACTION_ACTIVATE);
                apRefObject->SetAction(OBJECT_ACTION_USE_DEFAULT);
            }
            else
                apRefObject->Activate(pTargRef, 0, 0, 1);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507AE0 XB1.2.1 0x82249F08 PC1.2 0x00507C30 PC1.1 0x004F74B0 PC1.0 0x004F79A0 XB1.0 ?.
bool Script::SetActiveWeather(SCRIPT_FUNCTION_ARGS)
{
    TESWeather* pNewWeather = 0;
    SInt32 ioverride = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pNewWeather, &ioverride))
        return false;
    Sky* psky = Sky::GetInstance();
    if (psky->GetCurrentWeather())
    {
        if (ioverride)
            psky->pOverrideWeather = pNewWeather;
        else
        {
            psky->pDefaultWeather = pNewWeather;
            pPlayer->SetOccupiedRegion(0);
        }
        if (!m_bSystemOutput)
            psky->SetAcceleration(true);
    }
    else
        psky->ForceWeather(pNewWeather, ioverride != 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501120 XB1.2.1 0x8224C560 PC1.2 0x00501270 PC1.1 0x004F7F50 PC1.0 0x004F8440 XB1.0 ?.
bool Script::ToggleActorAI(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        pActor->bProcessMe = !pActor->bProcessMe;
        if (m_bSystemOutput)
            Interface::PrintLine("%s processing is  %s", pActor->GetFullName(), pActor->bProcessMe ? "On" : "Off");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005083C0 XB1.2.1 0x8224D340 PC1.2 0x00508510 PC1.1 0x004F8580 PC1.0 0x004F8A70 XB1.0 ?.
bool Script::CenterOnCellFunction(SCRIPT_FUNCTION_ARGS)
{
    char cellName[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, cellName))
        return false;
    MenuConsole* pConsole = MenuConsole::Instance(true);
    if (pConsole->IsVisible())
    {
        pConsole->ToggleVisible();
        InterfaceManager::Instance(false, true)->PopFromEnterStack(3, 0);
    }
    if (!pPlayer->CenterOnCell(cellName, 0))
        Repro::OnCommandFailure(apScript);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00508700 XB1.2.1 0x8224DB98 PC1.2 0x00508850 PC1.1 0x00503D00 PC1.0 0x00504170 XB1.0 ?.
bool Script::KillAllActorsFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pKiller = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pKiller))
        return false;
    for (BSSimpleList<MobileObject*>* pmobList = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH)->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
    {
        if (pmobList->IsEmpty())
            break;
        MobileObject* pMobile = pmobList->m_item;
        Actor* pactor = dynamic_cast<Actor*>(pMobile);
        if (pactor)
            pactor->Kill(pKiller, 0.0f);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005087C0 XB1.2.1 0x8224E628 PC1.2 0x00508910 PC1.1 0x004F8B90 PC1.0 0x004F9080 XB1.0 ?.
bool Script::SetFogDepthFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iminDepth = 0;
    SInt32 imaxDepth = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iminDepth, &imaxDepth))
        return false;
    BSFogProperty* pbsfog = (BSFogProperty*)tes->GetSky()->GetAtmosphere()->GetFog();
    if (pbsfog)
    {
        tes->GetSky()->GetAtmosphere()->UpdateFogDistance(iminDepth == 0 && imaxDepth == 0);
        pbsfog->SetDistance((float)iminDepth, (float)imaxDepth);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00510A90 XB1.2.1 0x82250238 PC1.2 0x00510BE0 PC1.1 0x00504690 PC1.0 0x00504B00 XB1.0 ?.
bool Script::IsAnimPlayingFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (!apRefObject)
        return true;
    if (apRefObject->GetAnimation())
    {
        Animation* panim = apRefObject->GetAnimation();
        for (SInt32 n = 0; n < 5; ++n)
        {
            if (panim->GetCurrentSequence((ANIM_GROUP_SECTION)n))
                afReturnValue = 1.0;
        }
    }
    else
    {
        NiNode* obj3D = (NiNode*)apRefObject->Get3D();
        if (obj3D)
        {
            NiNode* pobj = obj3D->IsNode();
            if (pobj && pobj->GetArrayCount() > 0 && pobj->m_kChildren.m_pBase[0]
                && pobj->GetAt(0)->GetControllers())
            {
                NiControllerManager* pmanager = NiDynamicCast(NiControllerManager,
                    pobj->GetAt(0)->GetControllers());
                if (pmanager)
                {
                    for (SInt32 n = 0; n < pmanager->GetSequenceCount(); ++n)
                    {
                        NiControllerSequence* pseq = pmanager->m_kSequenceArray.GetAt(n);
                        if (pseq && pseq->GetState())
                            afReturnValue = 1.0;
                    }
                }
            }
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("IsAnimPlaying -> %1.0f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005023D0 XB1.2.1 0x82253F18 PC1.2 0x00502520 PC1.1 0x004FAA20 PC1.0 0x004FAF10 XB1.0 ?.
bool Script::SaveGame(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iflag = 0;
    char szFilename[0x104];
    char pfilename[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pfilename, &iflag))
        return false;
    lstrcpyA(szFilename, "");
    char* pext = strchr(pfilename, '.');
    if (pext)
    {
        *pext = 0;
        lstrcatA(szFilename, pfilename);
        lstrcatA(szFilename, ".ess");
        *pext = '.';
    }
    else
    {
        lstrcatA(szFilename, pfilename);
    }
    if (pSaveLoadGame->SaveGame(0, szFilename, iflag != 0))
        Interface::PrintLine("Game Saved");
    else
    {
        Interface::PrintLine("You cannot save right now");
        Repro::OnCommandFailure(apScript);
    }
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsRigidBodyRTTI(const NiObject* apObject)
{
    for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->GetBaseRTTI())
    {
        if (pRTTI == &bhkRigidBody::ms_RTTI)
            return true;
    }
    return false;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkRigidBody::SetMass(float afMass)
{
    hkRigidBody* pBody = **this;
    if (pBody)
        pBody->setMass(afMass);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00511FA0 XB1.2.1 0x82259788 PC1.2 0x005120F0 PC1.1 0x005057F0 PC1.0 0x00505C10 XB1.0 ?.
bool Script::PickIdleFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor && pactor->GetCurrentAIProcess())
    {
        BaseProcess* pProcess = pactor->GetCurrentAIProcess();
        TESIdleForm* pidle = pIdleManager->GetIdleToPlay(pactor, pProcess->GetTarget());
        if (pidle)
        {
            Animation* panim = pactor->GetAnimation();
            if (panim)
            {
                bool bplaying = false;
                if (!panim->SpecialIdleDonePlaying())
                    bplaying = true;
                AnimIdle* pCurrent = panim->pAnimIdleQueued;
                if (pCurrent && pCurrent->GetIdleForm() == pidle)
                    return true;
                if (bplaying)
                {
                    AnimIdle* pState = panim->pAnimIdle;
                    if (!pState)
                        return true;
                    if (pState->GetType() == 3)
                    {
                        BSAnimGroupSequence* pSeq = pState->GetSequence();
                        if (!pSeq || pSeq->GetCycleType())
                            return true;
                    }
                }
                panim->SpecialIdleAuto(pidle, pactor, pidle->GetIdleAnimGroupSection(), AnimIdle::PLAY_TYPE_AUTO_EXCLUSIVE);
                if (m_bSystemOutput)
                {
                    UInt32 uiID = pidle->GetFormID();
                    Interface::PrintLine("Picked Idle '%s' (%08X) file: %s", pidle->GetFormEditorID(), uiID, pidle->GetModel());
                }
            }
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505120 XB1.2.1 0x8225B5E8 PC1.2 0x00505270 PC1.1 0x004FE750 PC1.0 0x004FEC40 XB1.0 ?.
bool Script::AddFaceAnimNoteFunction(SCRIPT_FUNCTION_ARGS)
{
    char note[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, note))
        return false;
    if (apRefObject)
    {
        BSFaceGenAnimationData* panimdata = apRefObject->GetFaceAnimationData(0);
        if (panimdata)
            panimdata->AddAnimationDataFromNote(note);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005129E0 XB1.2.1 0x8225B888 PC1.2 0x00512B30 PC1.1 0x005061C0 PC1.0 0x005065E0 XB1.0 ?.
bool Script::SelectPlayerSpellFunction(SCRIPT_FUNCTION_ARGS)
{
    TESForm* pparamForm = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pparamForm))
        return false;
    if (pparamForm)
    {
        SpellItem* pspell = dynamic_cast<SpellItem*>(pparamForm);
        TESObjectBOOK* pbook = dynamic_cast<TESObjectBOOK*>(pparamForm);
        if (!pbook)
            pPlayer->SetSelectedSpell(pspell);
        else
            pPlayer->SetSelectedScroll(pbook);
        if (m_bSystemOutput)
            Interface::PrintLine("Player Spell set to %s", !pspell ? "NONE" : pspell->GetFullName());
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B780 XB1.2.1 0x8225B9C0 PC1.2 0x0050B8D0 PC1.1 0x004FE980 PC1.0 0x004FEE70 XB1.0 ?.
bool Script::SetEssentialFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0;
    TESActorBase* pactorbase = 0;
    SInt32 iIsEssential = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactorbase, &iIsEssential))
        return false;
    if (pactorbase)
        pactorbase->SetEssential(iIsEssential > 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00512FA0 XB1.2.1 0x82260C40 PC1.2 0x005130F0 PC1.1 0x00506590 PC1.0 0x005069B0 XB1.0 ?.
bool Script::StopMagicEffect(SCRIPT_FUNCTION_ARGS)
{
    EffectSetting* peffectSetting = 0;
    float ftime = -1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &peffectSetting, &ftime))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer;
    if (peffectSetting && peffectSetting->cModel.Length() > 0)
        g_processManager.FinishMagicModelHitEffect(apRefObject, (char*)peffectSetting->GetModel());
    if (m_bSystemOutput)
    {
        if (apRefObject->GetFullName())
            Interface::PrintLine("Visual effect has been removed from %s", apRefObject->GetFullName());
        else
            Interface::PrintLine("Visual effect has been removed from reference");
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00513090 XB1.2.1 0x82260D90 PC1.2 0x005131E0 PC1.1 0x00506670 PC1.0 0x00506A90 XB1.0 ?.
bool Script::PreloadMagicEffect(SCRIPT_FUNCTION_ARGS)
{
    EffectSetting* peffectSetting = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &peffectSetting))
        return false;
    if (peffectSetting && peffectSetting->cModel.Length() > 0)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (!pModelLoader->FindModel(peffectSetting->GetModel()) && !pModelLoader->IsFileQueued(peffectSetting->GetModel()))
            pModelLoader->PrecacheModel(peffectSetting->GetModel(), true, 0x80);
#else
        if (!pModelLoader->FindModel(peffectSetting->GetModel()))
            NiPointer<QueuedModel> spFile = pModelLoader->QueueModel(peffectSetting->GetModel(), IO_TASK_PRIORITY_VERY_LOW, 0, NiBSLODNode::LOD_MULT_NONE, 0, true, 0);
#endif
    }
    return true;
}

// Sets the mass of the rigid body of a collision object.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00513160 XB1.2.1 0x82262458 PC1.2 0x005132B0 PC1.1 0x00506730 PC1.0 0x00506B50 XB1.0 ?.
void SetRBMass(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    bhkWorldObject* pWorldObject = apCollision->GetWorldObject();
    if (!pWorldObject)
        return;
    bhkRigidBody* prb = IsRigidBodyRTTI(pWorldObject) ? (bhkRigidBody*)pWorldObject : 0;
    if (!prb)
        return;
    prb->SetMass(arData.uDataA[0].f);
    hkRigidMotion* pm = prb->GetStoredDynamicMotion();
    if (pm)
        pm->setMass(arData.uDataA[0].f);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005131F0 XB1.2.1 0x822624F0 PC1.2 0x00513340 PC1.1 0x005067A0 PC1.0 0x00506BC0 XB1.0 ?.
bool Script::SetRigidBodyMass(SCRIPT_FUNCTION_ARGS)
{
    float fMass;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fMass))
        return false;
    if (!apRefObject)
        return false;
    bhkWorld::ObjectRecData recData;
    recData.uDataA[0].f = fMass;
    recData.pWorld = 0;
    recData.eAction = bhkWorld::OA_TOTAL;
    recData.bRecurse = true;
    bhkWorld::DoObjects(apRefObject->Get3D(), recData, SetRBMass);
    return true;
}

// Root node of the grass.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507320 XB1.2.1 0x82248398 PC1.2 0x00507470 PC1.1 0x004F6600 PC1.0 0x004F6AF0 XB1.0 ?.
bool Script::AddItemFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pItem = 0;
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pItem, &iCount))
        return false;
    if (apRefObject)
    {
        TESContainer tempcont;
        TESLevItem* plevitem = dynamic_cast<TESLevItem*>(pItem);
        if (plevitem)
            plevitem->CalculateCurrentFormList(pPlayer->GetLevel(), iCount, &tempcont);
        else if (pItem && iCount)
            tempcont.AddObject(pItem, iCount, false);
        else
            Warning("AddItem in script '%s' failed to generate an item.", apScript->GetFormEditorID());
        tempcont.AddContainerToReference(apRefObject);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507800 XB1.2.1 0x822497E8 PC1.2 0x00507950 PC1.1 0x005033F0 PC1.0 0x00503860 XB1.0 ?.
bool Script::ToggleMapMarkersFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iTurnOn = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iTurnOn))
        return false;
    TESWorldSpace* pworld = pPlayer->GetWorldSpace();
    if (!pworld || !*pworld->GetWorldMapTextureName())
    {
        NiPoint3 xwordpos = NiPoint3::ZERO;
        pworld = pDataHandler->FindEntryPoint(pPlayer->GetParentCell(), xwordpos, 0);
    }
    if (pworld)
    {
        BSSimpleList<TESObjectREFR*>* pmap_marker_list = pworld->BuildMapMarkerList();
        BSSimpleList<TESObjectREFR*>* xelem = pmap_marker_list;
        while (xelem && xelem->GetItem())
        {
            xelem->m_item->GetMapMarkerData()->SetVisible(iTurnOn > 0);
            xelem->GetItem()->GetMapMarkerData()->SetTravelLoc(iTurnOn > 0);
            xelem->m_item->AddChange(0x400);
                    xelem = xelem->m_pkNext;
        }
        pmap_marker_list->RemoveAll();
        delete pmap_marker_list;
    }
    Interface::PrintLine("All map markers %s", iTurnOn > 0 ? "shown." : "hidden.");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050EC90 XB1.2.1 0x82249B30 PC1.2 0x0050EDE0 PC1.1 0x00503520 PC1.0 0x00503990 XB1.0 ?.
bool Script::ToggleGrassFunction(SCRIPT_FUNCTION_ARGS)
{
    NiAVObject* pgnode = TESTerrainLODManager::GetGrassNode();
    if (!pgnode)
        return true;
    bool bgrassoff = !pgnode->GetAppCulled();
    pgnode->SetAppCulled(bgrassoff);
    bUpdateShaderGrass = !bgrassoff;
    if (bgrassoff)
    {
        TallGrassShaderProperty::ClearStaticMaps();
    }
    else
    {
        NiCamera* pcam = Main::spWorldRoot->GetCamera();
        if (pcam)
            TESTerrainLODManager::UpdateGrass(pcam->GetWorldTranslate(), NiPoint3::ZERO, 0.0f);
    }
    Interface::PrintLine("Grass Display %s", bgrassoff ? "Disabled." : "Enabled.");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00510480 XB1.2.1 0x8224E720 PC1.2 0x005105D0 PC1.1 0x005040C0 PC1.0 0x00504530 XB1.0 ?.
bool Script::SetClipDistFunction(SCRIPT_FUNCTION_ARGS)
{
    float fdist = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fdist))
        return false;
    bool bupdate = false;
    if (fdist <= 0.0f)
    {
        bupdate = true;
        fdist = 163840.0f;
    }
    else if (fdist > 163840.0f)
    {
        fdist = 163840.0f;
    }
    NiCamera* pcam = Main::spWorldRoot->GetCamera();
    if (pcam)
    {
        NiFrustum kfrustum = pcam->GetViewFrustum();
        if (fdist != kfrustum.m_fFar)
        {
            kfrustum.m_fFar = fdist;
            pcam->SetMaxFarNearRatio(fdist / kfrustum.m_fNear);
            pcam->SetViewFrustum(kfrustum);
            tes->GetSky()->GetAtmosphere()->UpdateFogDistance(bupdate);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502500 XB1.2.1 0x82254030 PC1.2 0x00502650 PC1.1 0x004FAB50 PC1.0 0x004FB040 XB1.0 ?.
bool Script::LoadGame(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iflag = 0;
    char szFilename[0x104];
    char pfilename[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pfilename, &iflag))
        return false;
    lstrcpyA(szFilename, "");
    char* pext = strchr(pfilename, '.');
    if (pext)
    {
        *pext = 0;
        lstrcatA(szFilename, pfilename);
        lstrcatA(szFilename, ".ess");
        *pext = '.';
    }
    else
    {
        lstrcatA(szFilename, pfilename);
    }
    bool btemp = false;
    if (iflag)
        btemp = true;
    if (pSaveLoadGame->LoadGame(0, szFilename, btemp))
        Interface::PrintLine("Game Loaded");
    else
    {
        Interface::PrintLine("File not found.");
        Repro::OnCommandFailure(apScript);
    }
    return true;
}

// All AI processing is off.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500C60 XB1.2.1 0x82249700 PC1.2 0x00500DB0 PC1.1 0x004F71D0 PC1.0 0x004F76C0 XB1.0 ?.
bool Script::PurgeCellBuffers(SCRIPT_FUNCTION_ARGS)
{
    tes->ClearAllCells(1, 0);
    tes->CleanUpUnusedTextures(false);
    appMain->CleanUpMemory(true);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501180 XB1.2.1 0x8224C618 PC1.2 0x005012D0 PC1.1 0x004F7FB0 PC1.0 0x004F84A0 XB1.0 ?.
bool Script::IsActorsAIOff(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        if (!pActor->bProcessMe)
            afReturnValue = 1.0;
        else
            afReturnValue = 0.0;
        if (m_bSystemOutput)
            Interface::PrintLine("%s processing is  %s", pActor->GetFullName(), pActor->bProcessMe ? "On" : "Off");
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005011F0 XB1.2.1 0x8224C6E0 PC1.2 0x00501340 PC1.1 0x004F8030 PC1.0 0x004F8520 XB1.0 ?.
bool Script::ToggleAI(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    if (!pActor)
        pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        pActor->bProcessMe = !pActor->bProcessMe;
        if (m_bSystemOutput)
            Interface::PrintLine("%s processing is  %s", pActor->GetFullName(), pActor->bProcessMe ? "On" : "Off");
    }
    else
    {
        g_processManager.bRunScheduals = !g_processManager.bRunScheduals;
        if (m_bSystemOutput)
            Interface::PrintLine("All AI Processing is  %s", g_processManager.bRunScheduals ? "On" : "Off");
        if (!g_processManager.bRunScheduals)
            g_processManager.TurnOffMovementinHigh();
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501960 XB1.2.1 0x8224DAD0 PC1.2 0x00501AB0 PC1.1 0x004F8A60 PC1.0 0x004F8F50 XB1.0 ?.
bool Script::KillActorFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pKiller = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pKiller))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
        pActor->Kill(pKiller, 0.0f);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501C40 XB1.2.1 0x82250158 PC1.2 0x00501D90 PC1.1 0x004F98F0 PC1.0 0x004F9DE0 XB1.0 ?.
bool Script::LoopGroupFunction(SCRIPT_FUNCTION_ARGS)
{
    ANIM_GROUP_ENUM eAnimGroup;
    SInt32 iLoops = 0;
    SInt32 iFlags = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &eAnimGroup, &iLoops, &iFlags))
        return false;
    if (apRefObject && apRefObject->GetAnimation())
    {
        apRefObject->GetAnimation()->PlayGroup(eAnimGroup, (ACTION_FLAGS)iFlags, iLoops);
        apRefObject->SetAltered(true);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005022F0 XB1.2.1 0x822531B0 PC1.2 0x00502440 PC1.1 0x004FA6A0 PC1.0 0x004FAB90 XB1.0 ?.
bool Script::ScriptEffectStartFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apScriptLocals && apScriptLocals->m_pScriptEffectData && apScriptLocals->m_pScriptEffectData->m_bScriptEffectStart)
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502320 XB1.2.1 0x822531F0 PC1.2 0x00502470 PC1.1 0x004FA6D0 PC1.0 0x004FABC0 XB1.0 ?.
bool Script::ScriptEffectFinishFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apScriptLocals && apScriptLocals->m_pScriptEffectData && apScriptLocals->m_pScriptEffectData->m_bScriptEffectFinish)
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502350 XB1.2.1 0x82253270 PC1.2 0x005024A0 PC1.1 0x004FA730 PC1.0 0x004FAC20 XB1.0 ?.
bool Script::ScriptEffectElapsedTimeFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apScriptLocals && apScriptLocals->m_pScriptEffectData)
        afReturnValue = apScriptLocals->m_pScriptEffectData->m_fSecondsElapsed;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502B00 XB1.2.1 0x82255960 PC1.2 0x00502C50 PC1.1 0x004FB8D0 PC1.0 0x004FBDC0 XB1.0 ?.
bool Script::GetTalkedToPC(SCRIPT_FUNCTION_ARGS)
{
    return GetTalkedToPCConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005049B0 XB1.2.1 0x82259A88 PC1.2 0x00504B00 PC1.1 0x004FDDC0 PC1.0 0x004FE2B0 XB1.0 ?.
bool Script::GetCurrentAIPackageFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return GetCurrentAIPackageConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504D00 XB1.2.1 0x8225A478 PC1.2 0x00504E50 PC1.1 0x004FE120 PC1.0 0x004FE610 XB1.0 ?.
bool Script::ModCrimeGold(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        SInt32 icount = 0;
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &icount))
            return false;
        pactor->ModCrimeGold(icount);
        if (m_bSystemOutput)
            Interface::PrintLine("Actor Crime Gold modified to %.02f ", pactor->GetCrimeGold());
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504E90 XB1.2.1 0x8225A990 PC1.2 0x00504FE0 PC1.1 0x004FE460 PC1.0 0x004FE950 XB1.0 ?.
bool Script::GetCurrentAIProcedureFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return Script::GetCurrentAIProcedureConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505DB0 XB1.2.1 0x8225FEA8 PC1.2 0x00505F00 PC1.1 0x00501150 PC1.0 0x00501640 XB1.0 ?.
bool Script::GetArmorRatingUpperFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetArmorRatingUpperConditionFunction(apRefObject, 0, 0, afReturnValue);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506DE0 XB1.2.1 0x822635D8 PC1.2 0x00506F30 PC1.1 - PC1.0 - XB1.0 -.
bool Script::SetActorsAIFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject->IsActor())
    {
        SInt32 iComplex;
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &iComplex))
            return false;
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
        {
            if (!iComplex)
                pActor->bProcessMe = 0;
            else
                pActor->bProcessMe = 1;
            if (m_bSystemOutput)
                Interface::PrintLine("%s processing is  %s", pActor->GetFullName(), pActor->bProcessMe ? "On" : "Off");
        }
    }
    return true;
}
#endif


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005003F0 XB1.2.1 0x82248318 PC1.2 0x00500540 PC1.1 0x004F65A0 PC1.0 0x004F6A90 XB1.0 ?.
bool Script::GetDistanceFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTargRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargRef))
        return false;
    return GetDistanceConditionFunction(apRefObject, pTargRef, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500570 XB1.2.1 0x82248BA8 PC1.2 0x005006C0 PC1.1 0x004F6990 PC1.0 0x004F6E80 XB1.0 ?.
bool Script::GetOwnershipFunction(SCRIPT_FUNCTION_ARGS)
{
    double* pResult = &afReturnValue;
    *pResult = 0.0;
    TESForm* powner = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &powner))
        return false;
    if (!powner)
        powner = pPlayer->GetObjectReference();
    GetOwnershipConditionFunction(apRefObject, powner, 0, *pResult);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005005F0 XB1.2.1 0x82248D80 PC1.2 0x00500740 PC1.1 0x004F6A90 PC1.0 0x004F6F80 XB1.0 ?.
bool Script::DropMeFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && apContainer)
    {
#ifdef VIBLIVION_OBSE
        OBSEHooks::InvalidateInventoryRefs(apContainer, apRefObject->GetObjectReference());
#endif
        apContainer->RemoveItem(apRefObject->GetObjectReference(), 0, 1, 0, 1, 0, 0, 0, 1, 0);
        pPlayer->CheckForQuestTargetUpdate(apRefObject);
        return false;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500650 XB1.2.1 0x82248E28 PC1.2 0x005007A0 PC1.1 0x004F6AF0 PC1.0 0x004F6FE0 XB1.0 ?.
bool Script::DropItemFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject*pItem = 0;
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pItem, &iCount))
        return false;
#ifdef VIBLIVION_OBSE
    if (apRefObject)
        OBSEHooks::InvalidateInventoryRefs(apRefObject, pItem);
#endif
    if (apRefObject)
        apRefObject->RemoveItem((TESBoundObject*)pItem, 0, iCount, 0, 1, 0, 0, 0, 1, 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500D90 XB1.2.1 0x82249FF0 PC1.2 0x00500EE0 PC1.1 0x004F7570 PC1.0 0x004F7A60 XB1.0 ?.
bool Script::ForceWeather(SCRIPT_FUNCTION_ARGS)
{
    TESWeather* pNewWeather = 0;
    SInt32 ioverride = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pNewWeather, &ioverride))
        return false;
    Sky::GetInstance()->ForceWeather(pNewWeather, ioverride != 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501340 XB1.2.1 0x8224C958 PC1.2 0x00501490 PC1.1 0x004F81C0 PC1.0 0x004F86B0 XB1.0 ?.
bool Script::SetAllVisible(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ival = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ival))
        return false;
    Actor::bAllPointsVisible = ival != 0;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501390 XB1.2.1 0x8224C9D8 PC1.2 0x005014E0 PC1.1 0x004F8210 PC1.0 0x004F8700 XB1.0 ?.
bool Script::SetNoAvoidance(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ival = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ival))
        return false;
    bhkAvoidBox::bNoAvoidance = ival != 0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501CF0 XB1.2.1 0x822503F8 PC1.2 0x00501E40 PC1.1 0x004F9990 PC1.0 0x004F9E80 XB1.0 ?.
bool Script::SkipAnimFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->GetAnimation())
        apRefObject->GetAnimation()->SkipUpdate(AGS_WHOLE_BODY);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501D30 XB1.2.1 0x82250900 PC1.2 0x00501E80 PC1.1 0x004F99C0 PC1.0 0x004F9EB0 XB1.0 ?.
bool Script::StopCombatFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor && pActor->IsInCombat(true))
            pActor->StopCombat(0);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502810 XB1.2.1 0x822553D0 PC1.2 0x00502960 PC1.1 0x004FB4B0 PC1.0 0x004FB9A0 XB1.0 ?.
bool Script::GetDetected(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTargActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    return GetDetectedConditionFunction(apRefObject, pTargActor, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005028F0 XB1.2.1 0x82255580 PC1.2 0x00502A40 PC1.1 0x004FB5F0 PC1.0 0x004FBAE0 XB1.0 ?.
bool Script::ResetHealthFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->IsActor())
    {
        float currentvalue = ((Actor*)apRefObject)->GetActorFloatValue(ActorValue::HEALTH);
        float fadd = ((Actor*)apRefObject)->GetBaseActorValue(ActorValue::HEALTH) - currentvalue;
        ((Actor*)apRefObject)->GameModActorValue(ActorValue::HEALTH, fadd, 0);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502D30 XB1.2.1 0x82255C48 PC1.2 0x00502E80 PC1.1 0x004FBB00 PC1.0 0x004FBFF0 XB1.0 ?.
bool Script::StartQuestFunction(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    if (pQuest)
        pQuest->SetEnabled(true);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502D80 XB1.2.1 0x82255CE0 PC1.2 0x00502ED0 PC1.1 0x004FBB50 PC1.0 0x004FC040 XB1.0 ?.
bool Script::StopQuestFunction(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    if (pQuest)
        pQuest->SetEnabled(false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502DD0 XB1.2.1 0x82255D78 PC1.2 0x00502F20 PC1.1 0x004FBBA0 PC1.0 0x004FC090 XB1.0 ?.
bool Script::CompleteQuestFunction(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    if (pQuest)
        pQuest->SetCompleted(true);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503010 XB1.2.1 0x82256040 PC1.2 0x00503160 PC1.1 0x004FBDE0 PC1.0 0x004FC2D0 XB1.0 ?.
bool Script::GetShouldAttack(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactor))
        return false;
    return GetShouldAttackConditionFunction(apRefObject, pactor, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005031A0 XB1.2.1 0x82256250 PC1.2 0x005032F0 PC1.1 0x004FBF70 PC1.0 0x004FC460 XB1.0 ?.
bool Script::SetCellPublicFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectCELL* pCell = 0;
    SInt32 iFlag = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pCell, &iFlag))
        return false;
    if (pCell)
        pCell->SetPublic(iFlag > 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005032D0 XB1.2.1 0x82256428 PC1.2 0x00503420 PC1.1 0x004FC0A0 PC1.0 0x004FC590 XB1.0 ?.
bool Script::SetChargenValue(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    if (ivalue)
    {
        pPlayer->SetInChargen(true);
        return true;
    }
    pPlayer->SetInChargen(false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503810 XB1.2.1 0x82256EF0 PC1.2 0x00503960 PC1.1 0x004FC5F0 PC1.0 0x004FCAE0 XB1.0 ?.
bool Script::SetFactionReaction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pFaction = 0;
    TESFaction* pFactionTarget = 0;
    SInt32 iReaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pFaction, &pFactionTarget, &iReaction))
        return false;
    afReturnValue = 0.0;
    if (pFactionTarget && pFaction)
        pFaction->SetFactionReaction(pFactionTarget, iReaction);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005038A0 XB1.2.1 0x82256FB0 PC1.2 0x005039F0 PC1.1 0x004FC680 PC1.0 0x004FCB70 XB1.0 ?.
bool Script::ModFactionReaction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pFaction = 0;
    TESFaction* pFactionTarget = 0;
    SInt32 iReaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pFaction, &pFactionTarget, &iReaction))
        return false;
    afReturnValue = 0.0;
    if (pFactionTarget && pFaction)
        pFaction->ModFactionReaction(pFactionTarget, iReaction);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503990 XB1.2.1 0x822570F0 PC1.2 0x00503AE0 PC1.1 0x004FC770 PC1.0 0x004FCC60 XB1.0 ?.
bool Script::GetDisposition(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactor))
        return false;
    return GetDispositionConditionFunction(apRefObject, pactor, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503A50 XB1.2.1 0x822571B8 PC1.2 0x00503BA0 PC1.1 0x004FC830 PC1.0 0x004FCD20 XB1.0 ?.
bool Script::ModDisposition(SCRIPT_FUNCTION_ARGS)
{
    Actor* ptarget = 0;
    SInt32 iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ptarget, &iValue))
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (!pactor || !ptarget)
        return false;
    pactor->ModifyDispositionTowardActor(ptarget, (float)iValue);
    return GetDispositionConditionFunction(apRefObject, ptarget, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503B60 XB1.2.1 0x82257B18 PC1.2 0x00503CB0 PC1.1 0x004FCBF0 PC1.0 0x004FD0E0 XB1.0 ?.
bool Script::AddTopicFunction(SCRIPT_FUNCTION_ARGS)
{
    TESTopic* ptopic = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ptopic))
        return false;
    pPlayer->AddTopic(ptopic, 1, false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504B00 XB1.2.1 0x8225A1C0 PC1.2 0x00504C50 PC1.1 0x004FDF10 PC1.0 0x004FE400 XB1.0 ?.
bool Script::UnlockFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    SInt32 iUnlockAsOwner = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iUnlockAsOwner))
        return false;
    REFR_LOCK* pLock = apRefObject->GetLock();
    if (pLock)
    {
        pLock->cFlags &= ~1;
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 flag the lock change directly
        apRefObject->AddChange(0x40);
#else
        apRefObject->AddLockChange();
#endif
        if (iUnlockAsOwner > 0)
        {
            DoorTeleportData* ptel = apRefObject->GetTeleport();
            if (ptel)
                ptel->SetConnectedCellsPublic(apRefObject, true);
        }
        apRefObject->SetAltered(true);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Unlocked %s ", apRefObject->GetFullName());
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504C60 XB1.2.1 0x8225A3B8 PC1.2 0x00504DB0 PC1.1 0x004FE080 PC1.0 0x004FE570 XB1.0 ?.
bool Script::GetCrimeFunction(SCRIPT_FUNCTION_ARGS)
{
    double* pResult = &afReturnValue;
    *pResult = 0.0;
    SInt32 iCrime = -1;
    Actor*pCriminal = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pCriminal, &iCrime))
        return false;
    if (apRefObject)
        return GetCrimeConditionFunction(apRefObject, pCriminal, (void*)(uintptr_t)iCrime, *pResult);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00504DB0 XB1.2.1 0x8225A7B8 PC1.2 0x00504F00 PC1.1 0x004FE310 PC1.0 0x004FE800 XB1.0 ?.
bool Script::PayFineThiefFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        pActor->ModCrimeGold(pActor->GetCrimeGold() * -1.0f);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504F70 XB1.2.1 0x8225AD88 PC1.2 0x005050C0 PC1.1 0x004FE5A0 PC1.0 0x004FEA90 XB1.0 ?.
bool Script::AddFlamesFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->Get3D())
    {
        NiNode* pnode = (NiNode*)apRefObject->Get3D();
        NiNode* pav = 0;
        if (pnode)
            pav = pnode->IsNode();
        afReturnValue = TESObjectREFR::AddFlames(pav);
        if (afReturnValue != 0.0)
        {
            pav->UpdateProperties();
            pav->UpdateEffects();
            pav->Update(0.0f, true);
        }
        if (m_bSystemOutput)
            Interface::PrintLine("AddFlames >> %0.2f", afReturnValue);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505020 XB1.2.1 0x8225AE90 PC1.2 0x00505170 PC1.1 0x004FE650 PC1.0 0x004FEB40 XB1.0 ?.
bool Script::RemoveFlamesFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->Get3D())
    {
        NiNode* pav = (NiNode*)apRefObject->Get3D();
        if (pav)
            afReturnValue = TESObjectREFR::RemoveFlames(pav->IsNode());
        if (m_bSystemOutput)
            Interface::PrintLine("RemoveFlames >> %0.2f", afReturnValue);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005050B0 XB1.2.1 0x8225B550 PC1.2 0x00505200 PC1.1 0x004FE6E0 PC1.0 0x004FEBD0 XB1.0 ?.
bool Script::GetIsCurrentPackageFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    if (apRefObject && pPackage)
        return GetIsCurrentPackageConditionFunction(apRefObject, pPackage, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505250 XB1.2.1 0x8225B7A0 PC1.2 0x005053A0 PC1.1 0x004FE900 PC1.0 0x004FEDF0 XB1.0 ?.
bool Script::SetCombatStyleFunction(SCRIPT_FUNCTION_ARGS)
{
    TESCombatStyle* pcombatStyle = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcombatStyle))
        return false;
    if (apRefObject)
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        if (pactor)
            pactor->SetCombatStyle(pcombatStyle);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005052D0 XB1.2.1 0x8225BAA0 PC1.2 0x00505420 PC1.1 0x004FEA10 PC1.0 0x004FEF00 XB1.0 ?.
bool Script::SetQuestObjectFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESObject* pobject = 0;
    SInt32 iIsQuestObject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pobject, &iIsQuestObject))
        return false;
    if (pobject)
        pobject->SetQuestObject(iIsQuestObject > 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005053D0 XB1.2.1 0x8225BC00 PC1.2 0x00505520 PC1.1 0x004FEB10 PC1.0 0x004FF000 XB1.0 ?.
bool Script::IsActorDetected(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        afReturnValue = g_processManager.IsActorDetected(pactor);
        if (m_bSystemOutput)
        {
            if (afReturnValue != 0.0)
                Interface::PrintLine(" %s is detected", pactor->GetFullName());
            else
                Interface::PrintLine(" %s is not detected", pactor->GetFullName());
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505A30 XB1.2.1 0x8225E098 PC1.2 0x00505B80 PC1.1 0x00500090 PC1.0 0x00500580 XB1.0 ?.
bool Script::SetGhostFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
        pactor->SetGhost(ivalue > 0);
    if (m_bSystemOutput)
        Interface::PrintLine("SetGhost >> %d", ivalue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505AC0 XB1.2.1 0x8225E7B0 PC1.2 0x00505C10 PC1.1 0x005001D0 PC1.0 0x005006C0 XB1.0 ?.
bool Script::SetUnconsciousFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    if (apRefObject)
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        if (pactor)
        {
            if (iCount)
            {
                pactor->SetUnConscious(true);
                pactor->EndMovement();
                return true;
            }
            pactor->SetUnConscious(false);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505C80 XB1.2.1 0x8225EFF8 PC1.2 0x00505DD0 PC1.1 0x005007A0 PC1.0 0x00500C90 XB1.0 ?.
bool Script::ModBarterGoldFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    if (m_bSystemOutput)
        Interface::PrintLine("Actor Barter Gold is  %d ", pactor->GetBarterGoldBase());
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505E60 XB1.2.1 0x822600F8 PC1.2 0x00505FB0 PC1.1 0x00501320 PC1.0 0x00501810 XB1.0 ?.
bool Script::SetCellOwnershipFunction(SCRIPT_FUNCTION_ARGS)
{
    TESForm* powner = 0;
    TESObjectCELL* pcell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell, &powner))
        return false;
    if (!powner)
        powner = pPlayer->GetObjectReference();
    if (pcell)
        pcell->SetCellOwnership(powner);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506310 XB1.2.1 0x822611D0 PC1.2 0x00506460 PC1.1 0x00501980 PC1.0 0x00501E70 XB1.0 ?.
bool Script::GetPCMiscStat(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    GetPCMiscStatConditionFunction(apRefObject, (void*)(uintptr_t)ivalue, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506750 XB1.2.1 0x82262598 PC1.2 0x005068A0 PC1.1 0x00502860 PC1.0 0x00502D50 XB1.0 ?.
bool Script::SetIgnoreFriendlyHitsFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iindex = -1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iindex))
        return false;
    if (iindex != -1)
    {
        apRefObject->SetIgnoreFriendlyHits(iindex != 0);
        apRefObject->AddChange(1);
    }
    return true;
}

// AI detection stats printing toggle and its argument.

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool Script_PlayerAddSpell(SpellItem* apSpell)
{
    return pPlayer->AddSpell(apSpell);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507740 XB1.2.1 0x82249150 PC1.2 0x00507890 PC1.1 0x00503350 PC1.0 0x005037C0 XB1.0 ?.
bool Script::PlayerSpellBook(SCRIPT_FUNCTION_ARGS)
{
    BSSimpleList<SpellItem*>* plist = pDataHandler->GetSpellItemList();
    SInt32 icount = 0;
    if (plist)
    {
        do
        {
            if (!plist->ItemsInList())
                break;
            if (plist->GetItem() && (((SpellItem*)plist->m_item)->GetSpellType() == MagicSystem::SPELL
                    || ((SpellItem*)plist->m_item)->GetSpellType() == MagicSystem::POWER || ((SpellItem*)plist->m_item)->GetSpellType() == MagicSystem::LESSER_POWER)
                && Script_PlayerAddSpell((SpellItem*)plist->m_item))
                icount++;
            plist = plist->m_pkNext;
        } while (plist);
    }
    Interface::PrintLine("%d spells added to Player Character", icount);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507960 XB1.2.1 0x82249C20 PC1.2 0x00507AB0 PC1.1 0x004F7330 PC1.0 0x004F7820 XB1.0 ?.
bool Script::TestAllCellsFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 itestValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &itestValue))
        return false;
    if (!itestValue)
        itestValue = -1;
    tes->TestAllCells(itestValue, 0);
    bool bRunning = tes->bRunningCellTests || tes->CellTestRunning2();
    Interface::PrintLine("TestAllCells %s", bRunning ? "running" : "stopped");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500F70 XB1.2.1 0x8224BA80 PC1.2 0x005010C0 PC1.1 0x004F7A10 PC1.0 0x004F7F00 XB1.0 ?.
bool Script::ToggleDetectionStats(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pactor = 0;
    g_processManager.bShowDetectionStats = !g_processManager.bShowDetectionStats;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactor))
        return false;
    g_processManager.pStatdetect = (Actor*)pactor;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Detection stats printing is  %s", g_processManager.bShowDetectionStats ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501040 XB1.2.1 0x8224C0F8 PC1.2 0x00501190 PC1.1 0x004F7E70 PC1.0 0x004F8360 XB1.0 ?.
bool Script::RunMemoryPass(SCRIPT_FUNCTION_ARGS)
{
    SInt32 istartingPass = 0;
    SInt32 iendingPass = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &istartingPass, &iendingPass))
        return false;
    if (iendingPass < istartingPass)
        iendingPass = istartingPass;
    for (SInt32 i = istartingPass; i < iendingPass + 1; i++)
    {
        if (g_memoryHeapCallback)
            g_memoryHeapCallback(0, 0, i);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005016D0 XB1.2.1 0x8224D770 PC1.2 0x00501820 PC1.1 0x004F87E0 PC1.0 0x004F8CD0 XB1.0 ?.
bool Script::SetActorValueFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    SInt32 iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex, &iValue))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
        pActor->SetActorValue((ActorValue::Index)iActorValueIndex, iValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501760 XB1.2.1 0x8224D830 PC1.2 0x005018B0 PC1.1 0x004F8870 PC1.0 0x004F8D60 XB1.0 ?.
bool Script::SetSizeFunction(SCRIPT_FUNCTION_ARGS)
{
    float fvalue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fvalue))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        bhkCharacterController* pcon = pActor->GetCharController();
        if (pcon)
            pcon->SetRadius(fvalue);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005017E0 XB1.2.1 0x8224D8E8 PC1.2 0x00501930 PC1.1 0x004F88F0 PC1.0 0x004F8DE0 XB1.0 ?.
bool Script::ModActorValueFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    SInt32 iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex, &iValue))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        if (m_bSystemOutput)
        {
            pActor->GameModActorValue((ActorValue::Index)iActorValueIndex, iValue, 0);
            return true;
        }
        pActor->ScriptModActorValue((ActorValue::Index)iActorValueIndex, iValue, 0);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501E40 XB1.2.1 0x82250BE0 PC1.2 0x00501F90 PC1.1 0x004F9BB0 PC1.0 0x004FA0A0 XB1.0 ?.
bool Script::ModScaleFunction(SCRIPT_FUNCTION_ARGS)
{
    float fScale = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fScale))
        return false;
    if (apRefObject)
    {
        fScale += apRefObject->GetScale();
        if (fScale > 2.0f)
            fScale = 2.0f;
        else if (fScale < 0.5f)
            fScale = 0.5f;
        apRefObject->SetScale(fScale);
        apRefObject->SetAltered(true);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00510B90 XB1.2.1 0x82250F50 PC1.2 0x00510CE0 PC1.1 0x005047A0 PC1.0 0x00504C10 XB1.0 ?.
bool Script::RemoveSpellFunction(SCRIPT_FUNCTION_ARGS)
{
    SpellItem* pSpellItem = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;
    if (!apRefObject)
        return true;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor)
        return true;
    if (pActor->RemoveSpell(pSpellItem))
    {
        afReturnValue = 1.0;
        Interface::PrintLine("Spell '%s' removed from %s", pSpellItem->GetFullName(), pActor->GetFullName());
        return true;
    }
    Interface::PrintLine("Spell '%s' not found in %s", pSpellItem->GetFullName(), pActor->GetFullName());
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502210 XB1.2.1 0x822529F8 PC1.2 0x00502360 PC1.1 0x004FA220 PC1.0 0x004FA710 XB1.0 ?.
bool Script::ShowFunction(SCRIPT_FUNCTION_ARGS)
{
    float fValue = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fValue))
        return false;
    Interface::PrintLine("Value = %0.4f", fValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A050 XB1.2.1 0x82252FE0 PC1.2 0x0050A1A0 PC1.1 0x004FA540 PC1.0 0x004FAA30 XB1.0 ?.
bool Script::Show1stPersonFunction(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer->Is3rdPerson())
    {
        if (pPlayer->Get3D(false)->GetAppCulled())
        {
            pPlayer->b3rdPerson = false;
            if (m_bSystemOutput)
                Interface::PrintLine("Normal 1st person mode.");
        }
        else if (!pPlayer->Get3D(true)->GetAppCulled())
        {
            pPlayer->Get3D(true)->SetAppCulled(true);
            if (m_bSystemOutput)
                Interface::PrintLine("Normal 3rd person mode.");
        }
        else
        {
            pPlayer->Get3D(true)->SetAppCulled(false);
            if (m_bSystemOutput)
                Interface::PrintLine("Showing 1st and 3rd person models.");
        }
    }
    else
    {
        pPlayer->b3rdPerson = true;
        if (m_bSystemOutput)
            Interface::PrintLine("Showing 1st person model in 3rd person camera.");
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A150 XB1.2.1 0x822532A0 PC1.2 0x0050A2A0 PC1.1 0x004FA760 PC1.0 0x004FAC50 XB1.0 ?.
bool Script::EnableFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        if (apRefObject->GetEnableStateParent())
        {
            if (apScript && apScript->GetFormID())
            {
                Warning("Enable is being called on reference %08X %s in script %08X %s even though it has an enable state parent.  This is not valid behavior and will be ignored.",
                    (apRefObject->GetFormID()), apRefObject->GetFormEditorIDLength() ? apRefObject->GetFormEditorID() : apRefObject->GetFullName(), (apScript->GetFormID()), apScript->GetFormEditorID());
                return true;
            }
            Warning("Enable is being called on reference %08X %s in a results script even though it has an enable state parent.  This is not valid behavior and will be ignored.",
                (apRefObject->GetFormID()), apRefObject->GetFormEditorIDLength() ? apRefObject->GetFormEditorID() : apRefObject->GetFullName(), (apScript->GetFormID()), apScript->GetFormEditorID());
            return true;
        }
        RemovePendingDisabledReference(apRefObject);
        if (apRefObject->GetDisabled())
            apRefObject->Enable();
    }
    apScriptLocals->m_cFlags &= ~1;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A240 XB1.2.1 0x82253338 PC1.2 0x0050A390 PC1.1 0x004FA840 PC1.0 0x004FAD30 XB1.0 ?.
bool Script::DisableFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && !apRefObject->GetDisabled() && !apRefObject->GetTemporary())
    {
        if (apRefObject->GetEnableStateParent())
        {
            if (apScript && apScript->GetFormID())
            {
                Warning("Disable is being called on reference %08X %s in script %08X %s even though it has an enable state parent.  This is not valid behavior and will be ignored.",
                    (apRefObject->GetFormID()), apRefObject->GetFormEditorIDLength() ? apRefObject->GetFormEditorID() : apRefObject->GetFullName(), (apScript->GetFormID()), apScript->GetFormEditorID());
                return true;
            }
            Warning("Disable is being called on reference %08X %s in a results script even though it has an enable state parent.  This is not valid behavior and will be ignored.",
                (apRefObject->GetFormID()), apRefObject->GetFormEditorIDLength() ? apRefObject->GetFormEditorID() : apRefObject->GetFullName(), (apScript->GetFormID()), apScript->GetFormEditorID());
            return true;
        }
        AddPendingDisabledReference(apRefObject);
    }
    apScriptLocals->m_cFlags |= 1;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050AAA0 XB1.2.1 0x82255638 PC1.2 0x0050ABF0 PC1.1 0x004FB650 PC1.0 0x004FBB40 XB1.0 ?.
bool Script::DuplicateNPCStatsFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pactor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactor))
        return false;
    if (apRefObject && apRefObject->IsActor() && pactor)
    {
        TESNPC* pNpc = dynamic_cast<TESNPC*>(apRefObject->GetObjectReference());
        TESNPC* pNpccopy = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
        if (pNpc && pNpccopy)
        {
            pNpc->pCl = pNpccopy->GetClass();
            pNpc->SetLevel(pNpccopy->GetLevel());
            pNpc->InitValues(false);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050AC40 XB1.2.1 0x82256C68 PC1.2 0x0050AD90 PC1.1 0x00505280 PC1.0 0x005056A0 XB1.0 ?.
bool Script::ModFactionRank(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pFaction = 0;
    SInt32 iModify = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pFaction, &iModify))
        return false;
    afReturnValue = 0.0;
    Actor* pact = dynamic_cast<Actor*>(apRefObject);
    if (pact)
    {
        TESActorBase* pactorbase = pact->GetActorBase(true);
        if (pactorbase->GetFactionList()->IsEmpty())
            pactorbase = pact->GetActorBase(false);
        if (pactorbase && pFaction)
            pactorbase->ModFactionRank(pFaction, iModify, pact == pPlayer);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00511800 XB1.2.1 0x82256DA8 PC1.2 0x00511950 PC1.1 0x00505350 PC1.0 0x00505770 XB1.0 ?.
bool Script::GetFactionReaction(SCRIPT_FUNCTION_ARGS)
{
    double* pResult = &afReturnValue;
    *pResult = 0.0;
    TESFaction* pfaction = 0;
    TESFaction* pfactionTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &pfactionTarget))
        return false;
    if (pfaction && pfactionTarget)
        *pResult = pfaction->GetFactionReaction(pfactionTarget);
    if (m_bSystemOutput)
        Interface::PrintLine("%.20s reaction to %.20s is %.1f", pfaction->GetFullName(), pfactionTarget->GetFullName(), *pResult);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504A10 XB1.2.1 0x8225A060 PC1.2 0x00504B60 PC1.1 0x004FDE20 PC1.0 0x004FE310 XB1.0 ?.
bool Script::LockFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    SInt32 iCount = 0;
    SInt32 iLockAsOwner = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount, &iLockAsOwner))
        return false;
    if (apRefObject->GetAction(OBJECT_ACTION_OPEN_DOOR))
        apRefObject->SetDoorOpenState(false, true);
    REFR_LOCK* pLock = apRefObject->GetLock();
    if (!pLock)
        pLock = apRefObject->AddLock();
    if (iCount)
        pLock->cBaseLevel = iCount;
    pLock->cFlags |= 1;
    apRefObject->AddLockChange();
    if (iLockAsOwner > 0)
    {
        DoorTeleportData* ptel = apRefObject->GetTeleport();
        if (ptel)
            ptel->SetConnectedCellsPublic(apRefObject, false);
    }
    apRefObject->SetAltered(true);
    if (m_bSystemOutput)
        Interface::PrintLine("Locked %s with lock level %d", apRefObject->GetFullName(), iCount);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00512870 XB1.2.1 0x8225B390 PC1.2 0x005129C0 PC1.1 0x00506050 PC1.0 0x00506470 XB1.0 ?.
bool Script::MoveToFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTargRef = 0;
    float fX = 0.0f;
    float fY = 0.0f;
    float fZ = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargRef, &fX, &fY, &fZ))
        return false;
    if (pTargRef)
    {
        Script::MoveToFunctionBase(apRefObject, pTargRef, fX, fY, fZ);
        if (apRefObject == pPlayer)
        {
            Repro::OnPlayerMoved(apScript);
            return false;
        }
    }
    else
        Repro::OnCommandFailure(apScript);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00512910 XB1.2.1 0x8225B448 PC1.2 0x00512A60 PC1.1 0x005060F0 PC1.0 0x00506510 XB1.0 ?.
bool Script::MoveToQuestTargetFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iTargetNumber = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iTargetNumber))
        return false;
    TESObjectREFR* pTargRef = 0;
    if (pPlayer->GetActiveQuest())
    {
        BSSimpleList<TESQuestTarget*>* pTargetList = pPlayer->GetCurrentTargetList();
        if (!pTargetList)
            Interface::PrintLine("No current targets");
        for (SInt32 iTargetCount = 0; pTargetList && pTargetList->GetItem() && iTargetCount < iTargetNumber; iTargetCount++)
        {
            TESQuestTarget* pTarget = pTargetList->GetItem();
            pTargetList = pTargetList->GetNext();
            pTargRef = pTarget->GetReference(true);
        }
    }
    else
        Interface::PrintLine("No active quest");
    if (pTargRef)
        Script::MoveToFunctionBase(pPlayer, pTargRef, 0.0f, 0.0f, 0.0f);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C430 XB1.2.1 0x8225D9B0 PC1.2 0x0050C580 PC1.1 0x004FFBD0 PC1.0 0x005000C0 XB1.0 ?.
bool Script::SetDoorDefaultOpenFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    if (apRefObject)
    {
        bool bopenByDefault = apRefObject->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        if (ivalue)
            apRefObject->ClearAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        else
            apRefObject->SetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        bool bnewOpenByDefault = apRefObject->GetAction(OBJECT_ACTION_OPEN_BY_DEFAULT);
        apRefObject->RemoveChange(0x1000000);
        apRefObject->GetExtra()->ClearSavedMovementDataAttachedAnimation();
        apRefObject->GetExtra()->RemoveLastFinishedSequence();
        if (bopenByDefault != bnewOpenByDefault)
        {
            if (pSaveLoadGame->GetChangeFlags(apRefObject, 0) & 0x40000)
                apRefObject->RemoveChange(0x40000);
            else
                apRefObject->AddChange(0x40000);
        }
        apRefObject->RemoveChange(0x80000);
        if (apRefObject->GetOriginalDoorOpenByDefaultState(false))
        {
            if (!bnewOpenByDefault)
                apRefObject->AddChange(0x80000);
        }
        else if (bnewOpenByDefault)
            apRefObject->AddChange(0x80000);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("SetDoorDefaultOpen >> %0.2f", ivalue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C560 XB1.2.1 0x8225DB50 PC1.2 0x0050C6B0 PC1.1 0x004FFD00 PC1.0 0x005001F0 XB1.0 ?.
bool Script::SetDoorOpenStateFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    if (apRefObject)
    {
        if (ivalue)
        {
            if (apRefObject->GetDoorOpenState() > DOOR_OPENING)
                apRefObject->Activate(0, 0, 0, 1);
            apRefObject->SetLastFinishedSequence("Open");
            apRefObject->GetExtra()->ClearSavedMovementDataAttachedAnimation();
            return true;
        }
        if (apRefObject->GetDoorOpenState() < DOOR_CLOSED)
            apRefObject->Activate(0, 0, 0, 1);
        apRefObject->SetLastFinishedSequence("Close");
        apRefObject->GetExtra()->ClearSavedMovementDataAttachedAnimation();
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C620 XB1.2.1 0x8225DEC0 PC1.2 0x0050C770 PC1.1 0x004FFF20 PC1.0 0x00500410 XB1.0 ?.
bool Script::VampireFeedFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    if (apRefObject)
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        if (pTarget && pTarget->IsSleeping())
        {
            pactor->InitiateVampireFeedPackage(pTarget, (TESObjectREFR*)pTarget->GetCurrentAIProcess()->GetCurrentFurniture(), pTarget->GetCurrentAIProcess()->GetFurnitureMarker(), pTarget->GetCurrentAIProcess()->GetCurrentFurnitureIndex());
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C790 XB1.2.1 0x8225E9D0 PC1.2 0x0050C8E0 PC1.1 0x00500330 PC1.0 0x00500820 XB1.0 ?.
bool Script::ForceFleeFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pref = 0;
    TESObjectCELL*pcell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell, &pref))
        return false;
    if (apRefObject == pPlayer || !apRefObject)
        return true;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (!pactor || !pactor->GetCurrentAIProcess())
        return true;
    CombatController* pcombat = pactor->GetCombatController();
    if (pcombat)
    {
        pcombat->ForceFlee(pcombat->GetTarget(), 0);
        FleePackage* pFlee = dynamic_cast<FleePackage*>(pactor->GetCurrentAIProcess()->GetPackageThatIsRunning());
        if (pFlee)
        {
            PackageLocation* ploc = pFlee->GetPackageLocation();
            if (pref)
            {
                ploc->SetLocReference(pref);
                pFlee->bevaluatepoint = 0;
            }
            else if (pcell)
            {
                ploc->SetLocType(PLT_CELL);
                ploc->SetLocCell((TESObjectCELL*)pcell);
                pFlee->bevaluatepoint = 0;
            }
        }
    }
    else
        pactor->InitiateFlee(0, false, 0, (TESObjectCELL*)pcell, pref);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C8D0 XB1.2.1 0x8225EB88 PC1.2 0x0050CA20 PC1.1 0x00500470 PC1.0 0x00500960 XB1.0 ?.
bool Script::ForceTakeCoverFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = 0;
    SInt32 iduration = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactor, &iduration))
        return false;
    if (apRefObject != pPlayer && apRefObject)
    {
        Actor* ptarget = dynamic_cast<Actor*>(apRefObject);
        CombatController* pcombat;
        if (ptarget && ptarget->GetCurrentAIProcess() && (pcombat = ptarget->GetCombatController()) != 0)
            pcombat->ForceTakeCover(pactor, (float)iduration);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050CBC0 XB1.2.1 0x8225F0C8 PC1.2 0x0050CD10 PC1.1 0x00500830 PC1.0 0x00500D20 XB1.0 ?.
bool Script::SetBarterGoldFunction(SCRIPT_FUNCTION_ARGS)
{
    UInt32 iCount = 0;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        TESNPC* pnpc = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
        if (pnpc)
        {
            if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                    apContainer, apScript, apScriptLocals, &iCount))
                return false;
            pnpc->SetBarterGold(iCount);
        }
        if (m_bSystemOutput)
            Interface::PrintLine(" Actor's base barter gold is  %d ", pnpc->actorData.usBartergold);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050CC80 XB1.2.1 0x8225F200 PC1.2 0x0050CDD0 PC1.1 0x00500910 PC1.0 0x00500E00 XB1.0 ?.
bool Script::SetInvestmentGoldFunction(SCRIPT_FUNCTION_ARGS)
{
    UInt32 iCount = 0;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &iCount))
            return false;
        pactor->GetExtra()->SetInvestmentGold(iCount);
        pactor->AddChange(CHANGE_ACTOR_EXTRA_INVESTMENTGOLD);
        if (m_bSystemOutput)
            Interface::PrintLine(" Actor's base investment gold is  %d ", pactor->GetExtra()->GetInvestmentGold());
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050D5E0 XB1.2.1 0x822604F0 PC1.2 0x0050D730 PC1.1 0x005014A0 PC1.0 0x00501990 XB1.0 ?.
bool Script::SetPackageDurationFunction(SCRIPT_FUNCTION_ARGS)
{
    float fvalue = 0.0f;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fvalue))
        return false;
    if (pActor)
    {
        if (pActor->GetCurrentAIProcess())
            pActor->GetCurrentAIProcess()->SetPackageEndTimerValue(fvalue);
        if (m_bSystemOutput)
            Interface::PrintLine("Package duration is set to  %.02f ", fvalue);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005061B0 XB1.2.1 0x82260B60 PC1.2 0x00506300 PC1.1 0x005016F0 PC1.0 0x00501BE0 XB1.0 ?.
bool Script::StopMagicShader(SCRIPT_FUNCTION_ARGS)
{
    TESEffectShader* pshader = 0;
    float ftime = -1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pshader, &ftime))
        return false;
    TESObjectREFR* pRef = apRefObject;
    if (!pRef)
        pRef = pPlayer;
    g_processManager.FinishMagicShaderHitEffect(pRef, pshader);
    if (pRef->GetFullName())
        Interface::PrintLine("Shader effect has been removed from %s", pRef->GetFullName());
    else
        Interface::PrintLine("Shader effect has been removed from reference");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050D680 XB1.2.1 0x82260EC0 PC1.2 0x0050D7D0 PC1.1 0x005017A0 PC1.0 0x00501C90 XB1.0 ?.
bool Script::SetActorAlpha(SCRIPT_FUNCTION_ARGS)
{
    float fpercent = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fpercent))
        return false;
    TESObjectREFR* pRef = apRefObject;
    if (!pRef)
        pRef = pPlayer;
    if (pRef->IsActor() && ((Actor*)pRef)->GetCurrentAIProcess())
    {
        float fAlpha = 0.0f > fpercent ? 0.0f : fpercent;
        fpercent = 1.0f < fAlpha ? 1.0f : fAlpha;
        ((Actor*)pRef)->GetCurrentAIProcess()->SetAlphaMult(fpercent);
        ((Actor*)pRef)->UpdateAlpha();
    }
    return true;
}

// Whether two flags are equal.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool Script_SameFlag(const bool& abA, bool abB)
{
    return abA == abB;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050D7B0 XB1.2.1 0x82261310 PC1.2 0x0050D900 PC1.1 0x00501A80 PC1.0 0x00501F70 XB1.0 ?.
bool Script::SetNoRumorsFunction(SCRIPT_FUNCTION_ARGS)
{
    // Type location src: inferred.
    struct RumorsLocals
    {
        SInt32 ibool;  // Name src: OR PDB
        bool stored;  // Name src: OR PDB
    } locals;
    locals.ibool = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &locals.ibool))
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        bool bnorumors = false;
        locals.stored = bnorumors;
        if (locals.ibool)
        {
            bnorumors = true;
            locals.stored = bnorumors;
        }
        if (Script_SameFlag(bnorumors, pactor->GetActorBase(false)->GetNoRumors()))
        {
            pactor->GetExtra()->ClearRumorsExtra();
            return true;
        }
        pactor->GetExtra()->SetNoRumors(locals.stored);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506810 XB1.2.1 0x822626D8 PC1.2 0x00506960 PC1.1 0x00502930 PC1.0 0x00502E20 XB1.0 ?.
bool Script::SetItemValueFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    TESObject* pItem;
    if (apRefObject && (pItem = (TESObject*)apRefObject->GetObjectReference()) != 0)
    {
        TESValueForm* pvalue = dynamic_cast<TESValueForm*>(pItem);
        if (pvalue)
        {
            pvalue->SetFormValue(iCount);
            if (m_bSystemOutput)
                Interface::PrintLine("%s has been set to a VALUE of %i", apRefObject->GetFullName(), iCount);
        }
    }
    return true;
}

// Debug color set by a console command.
// GLOBAL PC1.2.1 0x00B2C728 XB1.2.1 ? PC1.2 0x00B275B8 PC1.1 0x00AE7644 PC1.0 0x00AD202C XB1.0 ?. Name src: inferred
NiColorA g_kShadowLightSlot21(1.0f, 0.0f, 0.0f, 0.0f);

// Name src: EXE.
// FUNCTION PC1.2.1 0x00508980 XB1.2.1 0x8224E990 PC1.2 0x00508AD0 PC1.1 0x004F8D40 PC1.0 0x004F9230 XB1.0 ?.
bool Script::SetSTBBColorConstantsFunction(SCRIPT_FUNCTION_ARGS)
{
    float fR;
    float fG;
    float fB;
    float fA;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fR, &fG, &fB, &fA))
        return false;
    g_kShadowLightSlot21 = NiColorA(fR, fG, fB, fA);
    return true;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005084A0 XB1.2.1 0x8224D400 PC1.2 0x005085F0 PC1.1 0x00503BD0 PC1.0 0x00504040 XB1.0 ?.
bool Script::CenterOnExteriorFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ix = 0;
    SInt32 iy = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ix, &iy))
        return false;
    TESWorldSpace* pworld = tes->GetWorldSpace();
    if (!pworld)
    {
        pworld = (TESWorldSpace*)pDataHandler->GetWorldSpaceList()->m_item;
        if (!pworld)
            return false;
    }
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelAllCellLoads();
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    TESObjectCELL* pcell = pworld->GetCellFromCellCoord(ix, iy);
    if (!pcell)
    {
        pcell = pworld->LoadCell(ix, iy);
        if (!pcell)
            pcell = pDataHandler->NewCell(0, ix, iy, pworld);
    }
    if (pcell)
    {
        MenuConsole* pConsole = MenuConsole::Instance(true);
        if (pConsole->IsVisible())
        {
            pConsole->ToggleVisible();
            InterfaceManager::Instance(false, true)->PopFromEnterStack(3, 0);
        }
        pPlayer->CenterOnCell(0, pcell);
    }
    pPlayer->bForceQuestTargetUpdate = 1;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005085D0 XB1.2.1 0x8224D580 PC1.2 0x00508720 PC1.1 0x004F8650 PC1.0 0x004F8B40 XB1.0 ?.
bool Script::CenterOnWorldFunction(SCRIPT_FUNCTION_ARGS)
{
    TESWorldSpace* pworld = NULL;
    SInt32 ix = 0;
    SInt32 iy = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pworld, &ix, &iy))
        return false;
    if (!pworld)
        return false;
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelAllCellLoads();
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    TESObjectCELL* pcell = pworld->GetCellFromCellCoord(ix, iy);
    if (!pcell)
    {
        pcell = pworld->LoadCell(ix, iy);
        if (!pcell)
            pcell = pDataHandler->NewCell(0, ix, iy, pworld);
    }
    if (pcell)
    {
        MenuConsole* pConsole = MenuConsole::Instance(true);
        if (pConsole->IsVisible())
        {
            pConsole->ToggleVisible();
            InterfaceManager::Instance(false, true)->PopFromEnterStack(3, 0);
        }
        pPlayer->CenterOnCell(0, pcell);
    }
    pPlayer->bForceQuestTargetUpdate = 1;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508A20 XB1.2.1 0x8224EB80 PC1.2 0x00508B70 PC1.1 0x004F8DE0 PC1.0 0x004F92D0 XB1.0 ?.
bool Script::ForceCloseFile(SCRIPT_FUNCTION_ARGS)
{
    char pfilename[0x200];
    pfilename[0] = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pfilename))
        return false;
    if (pfilename[0])
    {
        TESFile* pfile = pDataHandler->GetListFile(pfilename);
        if (pfile)
        {
            pDataHandler->SetClearingData(1);
            pfile->CloseTES();
            pDataHandler->SetClearingData(0);
            if (m_bSystemOutput)
                Interface::PrintLine("Closed file '%s'.", pfilename);
        }
        else if (m_bSystemOutput)
            Interface::PrintLine("ERR: Could not find file '%s'.", pfilename);
    }
    else if (m_bSystemOutput)
        Interface::PrintLine("ERR: No Filename.");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508B80 XB1.2.1 0x8224ED08 PC1.2 0x00508CD0 PC1.1 0x004F8F20 PC1.0 0x004F9410 XB1.0 ?.
bool Script::HairTint(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iR = 0;
    SInt32 iG = 0;
    SInt32 iB = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iR, &iG, &iB))
        return false;
    BSShaderLightingProperty::pHairTint = NiColorA(iR * 0.00390625f, iG * 0.00390625f, iB * 0.00390625f, 1.0f);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508FC0 XB1.2.1 0x8224F730 PC1.2 0x00509110 PC1.1 0x004F93D0 PC1.0 0x004F98C0 XB1.0 ?.
bool Script::SetPosFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    float fPos = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis, &fPos))
        return false;
    if (apRefObject)
    {
        NiPoint3 pos = apRefObject->GetLocationOnReference();
        switch (cAxis)
        {
        case 'X':
            pos.x = fPos;
            break;
        case 'Y':
            pos.y = fPos;
            break;
        case 'Z':
            pos.z = fPos;
            break;
        }
        apRefObject->SetLocationOnReference(pos);
        MobileObject* pmob = dynamic_cast<MobileObject*>(apRefObject);
        if (pmob)
        {
            bhkCharacterController* pcon = pmob->GetCharController();
            if (pcon && pcon->getState() != 4)
            {
                pcon->SetPosition(pos);
            }
        }
        NiNode* obj3D = (NiNode*)apRefObject->Get3D();
        if (obj3D)
        {
            obj3D->SetTranslate(pos);
            bhkNiCollisionObject::ResetSim(obj3D, 1);
            obj3D->Update(0.0f, false);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509110 XB1.2.1 0x8224FA58 PC1.2 0x00509260 PC1.1 0x004F9640 PC1.0 0x004F9B30 XB1.0 ?.
bool Script::SetAngleFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    float fDegrees = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis, &fDegrees))
        return false;
    if (apRefObject)
    {
        float fAngle = fDegrees * 0.017453292519943295f;
        switch (cAxis)
        {
        case 'X':
            apRefObject->SetAngleOnReferenceX(fAngle);
            break;
        case 'Y':
            apRefObject->SetAngleOnReferenceY(fAngle);
            break;
        case 'Z':
            apRefObject->SetAngleOnReferenceZ(fAngle);
            break;
        }
        NiNode* obj3D = (NiNode*)apRefObject->Get3D();
        if (obj3D)
        {
            obj3D->SetRotate(apRefObject->GetOrientation());
            bhkNiCollisionObject::ResetSim(obj3D, 1);
            if (!apRefObject->GetAnimation())
                obj3D->Update(0.0f, false);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005093B0 XB1.2.1 0x82250AC8 PC1.2 0x00509500 PC1.1 0x004F9AD0 PC1.0 0x004F9FC0 XB1.0 ?.
bool Script::SetScaleFunction(SCRIPT_FUNCTION_ARGS)
{
    float fScale = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fScale))
        return false;
    if (apRefObject)
    {
        if (fScale > 2.0f)
            fScale = 2.0f;
        else if (fScale < 0.5f)
            fScale = 0.5f;
        apRefObject->SetScale(fScale);
        MobileObject* pmob = dynamic_cast<MobileObject*>(apRefObject);
        if (pmob)
        {
            bhkCharacterController* pcon = pmob->GetCharController();
            if (pcon)
                pcon->fScale = apRefObject->GetScale();
        }
        apRefObject->SetAltered(true);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509610 XB1.2.1 0x82251668 PC1.2 0x00509760 PC1.1 0x004FA040 PC1.0 0x004FA530 XB1.0 ?.
bool Script::StreamMusicFunction(SCRIPT_FUNCTION_ARGS)
{
    char fileName[0x200];
    AudioManager* pAudioManager = appMain->GetAudioManager();
    if (!pAudioManager || !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, fileName))
        return true;
    if (!strcmp(fileName, "random"))
        pAudioManager->MediaQueue(Random() % 4, 0, 1.0f);
    else if (!strcmp(fileName, "explore"))
        pAudioManager->MediaQueue(0, 0, 1.0f);
    else if (!strcmp(fileName, "public"))
        pAudioManager->MediaQueue(1, 0, 1.0f);
    else if (!strcmp(fileName, "dungeon"))
        pAudioManager->MediaQueue(2, 0, 1.0f);
    else if (!strcmp(fileName, "battle"))
        pAudioManager->MediaQueue(4, 0, 1.0f);
    else
    {
        pAudioManager->MediaOpen(0, (char*)fileName, 0);
        pAudioManager->MediaPlay();
    }
    return true;
}

// Glare parameters of the sun damage.
// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508860 XB1.2.1 0x8224E838 PC1.2 0x005089B0 PC1.1 0x004F8C30 PC1.0 0x004F9120 XB1.0 ?.
bool Script::SetImageSpaceGlowParamFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ibluriteration = 0;
    float fblurradius = 0.0f;
    float falphaaddinterior = 0.0f;
    float falphaaddexterior = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ibluriteration, &fblurradius, &falphaaddinterior, &falphaaddexterior))
        return false;
    SInt32 istage = 0;
    if (ibluriteration > 0)
        istage = 2;
    else if (ibluriteration < 0)
    {
        istage = 1;
        ibluriteration = -ibluriteration;
    }
    if (BSShaderManager::bHDR)
    {
        BlurShader::iBlendType = (BlurShader::eBlendType)istage;
        if (g_bHDRPassSelect)
        {
            HDRShader::fBlurRadiusInterior = fblurradius;
            HDRShader::iBlurPassesInterior = ibluriteration;
            HDRShader::fBrightClampInterior = falphaaddinterior;
            HDRShader::fBrightScaleInterior = falphaaddexterior;
        }
        else
        {
            HDRShader::fBlurRadius = fblurradius;
            HDRShader::iBlurPasses = ibluriteration;
            HDRShader::fBrightClamp = falphaaddinterior;
            HDRShader::fBrightScale = falphaaddexterior;
        }
    }
    else
        BSShaderManager::SetImageSpaceGlowParam(istage, ibluriteration, fblurradius, falphaaddinterior, falphaaddexterior, Renderer::iIniBlurTexSize.uValue.u);
    return true;
}

// Cell node types shown.
// Message shown when a map marker is added.
// GLOBAL PC1.2.1 0x00B394E0 XB1.2.1 ? PC1.2 0x00B394E0 PC1.1 0x00AF7800 PC1.0 0x00ADEA08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMapMarkerAdded;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A8A0 XB1.2.1 0x82254780 PC1.2 0x0050A9F0 PC1.1 0x004FB130 PC1.0 0x004FB620 XB1.0 ?.
bool Script::ToggleCellNode(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iindex = (UInt32)-1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iindex))
        return false;
    if (iindex == (UInt32)-1)
        return true;
    const char* pnodename;
    switch (iindex)
    {
    case 0:
        pnodename = "Actor";
        break;
    case 1:
        pnodename = "Marker";
        break;
    case 2:
        pnodename = "Land Quad";
        break;
    case 3:
        pnodename = "Water Quad";
        break;
    case 4:
        pnodename = "Static Quad";
        break;
    case 5:
        pnodename = "Active Quad";
        break;
    default:
        Interface::PrintLine("Invalid node index. (0-5).");
        return true;
    }
    bool bShown = (TESObjectCELL::iNodeCullFlags & (1 << iindex)) != 0;
    tes->ShowCellNode(iindex, bShown, 0);
    Interface::PrintLine("Cell %s nodes now %s.", pnodename, bShown ? "DISPLAYED" : "CULLED");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050AD00 XB1.2.1 0x82257320 PC1.2 0x0050AE50 PC1.1 0x004FC940 PC1.0 0x004FCE30 XB1.0 ?.
bool Script::ShowMap(SCRIPT_FUNCTION_ARGS)
{
    bool bmarker_added = false;
    TESObjectREFR* pmarker = NULL;
    SInt32 iEnableFastTravel = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pmarker, &iEnableFastTravel))
        return false;
    if (pmarker && pmarker->GetMapMarkerData())
    {
        if (!pmarker->GetMapMarkerData()->GetVisible())
            bmarker_added = true;
#ifdef VIBLIVION_OBSE
        if (bmarker_added)
            OBSEHooks::MapMarkerAdd(pmarker);
#endif
        pmarker->GetMapMarkerData()->SetVisible(true);
        pmarker->AddChange(CHANGE_MAPMARKER_EXTRA_FLAGS);
        if (iEnableFastTravel)
        {
            if (!pmarker->GetMapMarkerData()->GetTravelLoc())
                bmarker_added = true;
            pmarker->GetMapMarkerData()->SetTravelLoc(true);
        }
        if (bmarker_added)
            Interface::ShowNotify(sMapMarkerAdded.uValue.str, -1.0f, 0, 0);
    }
    afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050AE10 XB1.2.1 0x82257478 PC1.2 0x0050AF60 PC1.1 0x004FCA50 PC1.0 0x004FCF40 XB1.0 ?.
bool Script::StartConversation(SCRIPT_FUNCTION_ARGS)
{
    TESForm* pTargetForm = NULL;
    TESTopic* ptopic = NULL;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargetForm, &ptopic))
        return false;
    Actor* pSpeaker = dynamic_cast<Character*>(apRefObject);
    Actor* ptarget = dynamic_cast<Character*>((Actor*)pTargetForm);
    if (!pSpeaker || !ptarget)
        return true;
    bool bSpeakerFlag = pSpeaker->GetDisabled();
    if (bSpeakerFlag)
        return true;
    bool bTargetFlag = ptarget->GetDisabled();
    if (bTargetFlag)
        return true;
    if (pSpeaker->GetSitSleepState() != SIT_SLEEP_IS_SLEEPING
        && pSpeaker->InitiateDialogue((Actor*)pTargetForm, false, ptopic)
        && ptarget != pPlayer && pSpeaker != ptarget)
    {
        if (ptarget->GetCurrentAIProcess()->pCurrentPackage && !ptarget->GetCurrentAIProcess()->pCurrentPackage->GetIsCreated())
        {
            BaseProcess* pProcess = ptarget->GetCurrentAIProcess();
            ptarget->GetExtra()->SetPackageExtra(pProcess->pCurrentPackage, pProcess->iCurrentProcedureIndex, pProcess->GetTarget(),
                pProcess->GetCurrentActionComplete(), pProcess->IsTargetActivated());
        }
        ptarget->PutCreatedPackage(pSpeaker->GetCurrentPackage(), false, true);
        ptarget->GetCurrentAIProcess()->AddToProcedureIndexRunning((Actor*)pTargetForm, 1);
    }
    return true;
}

// Console print callback.
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Message box callback.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005003E0 XB1.2.1 0x82248048 PC1.2 0x00500530 PC1.1 0x004F6520 PC1.0 0x004F6A10 XB1.0 ?.
void Script::HandleMessageMenu()
{
    Script::m_cButtonValue = Interface::GetMessageMenuResult();
}

// Prints a line to the console.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050AA10 XB1.2.1 ? PC1.2 0x0050AB60 PC1.1 0x004FB2A0 PC1.0 0x004FB790 XB1.0 ?.
void Interface::Print(const char* apText, SInt32 aiLevel)
{
    Interface::PrintLine(apText);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005087A0 XB1.2.1 ? PC1.2 0x005088F0 PC1.1 0x004F8B70 PC1.0 0x004F9060 XB1.0 ?.
bool Script::ToggleShadowVolumesFunction(SCRIPT_FUNCTION_ARGS)
{
    BSShaderManager::bVisibleShadowVolumes = BSShaderManager::bVisibleShadowVolumes != true;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005072B0 XB1.2.1 ? PC1.2 0x00507400 PC1.1 0x004F6530 PC1.0 0x004F6A20 XB1.0 ?.
bool Script::GetButtonPressedFunction(SCRIPT_FUNCTION_ARGS)
{
    UInt32 iRequester;
    bool bFound = false;
    if (apRefObject)
    {
        bool bFlag = (apRefObject->GetFormFlags() >> 14) & 1;
        if (!bFlag)
        {
            iRequester = apRefObject->GetFormID();
            bFound = true;
        }
    }
    if (!bFound && apScript)
    {
        iRequester = apScript->GetFormID();
        bFound = true;
    }
    if (bFound)
    {
    if (Script::m_cButtonValue > -1 && iRequester == Script::m_iButtonOwner)
    {
        afReturnValue = Script::m_cButtonValue;
        Script::m_cButtonValue = -1;
        Script::m_iButtonOwner = 0;
    }
    else
        afReturnValue = -1.0;
    return true;
    }
    return false;
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005070E0 XB1.2.1 ? PC1.2 0x00507230 PC1.1 0x004F63D0 PC1.0 0x004F68C0 XB1.0 ?.
float GetHDRBlurRadius()
{
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fBlurRadiusInterior;
    else
        fValue = HDRShader::fBlurRadius;
    return fValue;
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507110 XB1.2.1 ? PC1.2 0x00507260 PC1.1 0x004F63F0 PC1.0 0x004F68E0 XB1.0 ?.
float GetHDREyeAdaptSpeed()
{
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fEyeAdaptSpeedInterior;
    else
        fValue = HDRShader::fEyeAdaptSpeed;
    return fValue;
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507140 XB1.2.1 ? PC1.2 0x00507290 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float GetHDREmissiveMult()
{
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fEmissiveHDRMultInterior;
    else
        fValue = HDRShader::fEmissiveHDRMult;
    return fValue;
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507170 XB1.2.1 ? PC1.2 0x005072C0 PC1.1 0x004F6410 PC1.0 0x004F6900 XB1.0 ?.
float GetHDRUpperLUMClamp()
{
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fUpperLUMClampInterior;
    else
        fValue = HDRShader::fUpperLUMClamp;
    return fValue;
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005071A0 XB1.2.1 ? PC1.2 0x005072F0 PC1.1 0x004F6430 PC1.0 0x004F6920 XB1.0 ?.
float GetHDRTargetLUM()
{
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fTargetLUMInterior;
    else
        fValue = HDRShader::fTargetLUM;
    return fValue;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B0C0 XB1.2.1 0x82257E98 PC1.2 0x0050B210 PC1.1 0x004FCE40 PC1.0 0x004FD330 XB1.0 ?.
bool Script::SetHDRParamFunction(SCRIPT_FUNCTION_ARGS)
{
    float feyeAdaptSpeed = 0.0f;
    float femissiveHDRMult = 0.0f;
    float ftreeDimmer = 0.0f;
    float fgrassDimmer = 0.0f;
    float fupperLUMClamp = 0.0f;
    float ftargetLUM = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &feyeAdaptSpeed, &femissiveHDRMult, &ftreeDimmer, &fgrassDimmer, &fupperLUMClamp, &ftargetLUM))
        return false;
    feyeAdaptSpeed = max(0.0f, min(1.0f, feyeAdaptSpeed));
    BSShaderManager::fTreeDimmer = ftreeDimmer;
    BSShaderManager::fGrassDimmer = fgrassDimmer;
    if (g_bHDRPassSelect)
    {
        HDRShader::fEyeAdaptSpeedInterior = feyeAdaptSpeed;
        HDRShader::fEmissiveHDRMultInterior = (float)fabs(femissiveHDRMult);
        HDRShader::fUpperLUMClampInterior = fupperLUMClamp;
        HDRShader::fTargetLUMInterior = ftargetLUM;
    }
    else
    {
        HDRShader::fEyeAdaptSpeed = feyeAdaptSpeed;
        HDRShader::fEmissiveHDRMult = (float)fabs(femissiveHDRMult);
        HDRShader::fUpperLUMClamp = fupperLUMClamp;
        HDRShader::fTargetLUM = ftargetLUM;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506990 XB1.2.1 0x82262D50 PC1.2 0x00506AE0 PC1.1 0x00502D00 PC1.0 0x005031F0 XB1.0 ?.
bool Script::ToggleFogOfWar(SCRIPT_FUNCTION_ARGS)
{
    MapMenu::bFogOfWarEnabled = !MapMenu::bFogOfWarEnabled;
    if (m_bSystemOutput)
        Interface::PrintLine("Fog of war - %s.", !MapMenu::bFogOfWarEnabled ? "DISABLED" : "ENABLED");
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0050AA20 XB1.2.1 0x82254A88 PC1.2 0x0050AB70 PC1.1 0x004FB2B0 PC1.0 0x004FB7A0 XB1.0 ?.
bool Script::RefreshShadersFunction(SCRIPT_FUNCTION_ARGS)
{
#ifdef XENON
    // The Xbox reloads without routing the shader log to the console.
    ReloadAllShaders();
#else
    void (*pOld)(const char*, ...) = g_pfnShaderLog;
    g_pfnShaderLog = (void (*)(const char*, ...))(void (*)(const char*, SInt32))Interface::Print;
    ReloadAllShaders();
    g_pfnShaderLog = pOld;
#endif
    return true;
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507060 XB1.2.1 ? PC1.2 0x005071B0 PC1.1 0x004F6390 PC1.0 0x004F6880 XB1.0 ?.
float GetHDRBrightClamp()
{
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fBrightClampInterior;
    else
        fValue = HDRShader::fBrightClamp;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: fBrightMult
    float fResult = fValue / HDRShader::fBrightMult;
    return fResult;
#else
    return fValue;
#endif
}

// Glare parameter getter.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005070A0 XB1.2.1 ? PC1.2 0x005071F0 PC1.1 0x004F63B0 PC1.0 0x004F68A0 XB1.0 ?.
float GetHDRBrightScale()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: fBrightMult
    return (g_bHDRPassSelect ? HDRShader::fBrightScaleInterior : HDRShader::fBrightScale) * HDRShader::fBrightMult;
#else
    float fValue;
    if (g_bHDRPassSelect)
        fValue = HDRShader::fBrightScaleInterior;
    else
        fValue = HDRShader::fBrightScale;
    return fValue;
#endif
}

// Whether the cell borders are shown.
// GLOBAL PC1.2.1 0x00B361FC XB1.2.1 ? PC1.2 0x00B361FC PC1.1 0x00AF4034 PC1.0 0x00ADB9A4 XB1.0 ?. Name src: inferred
bool g_bShowLandBorders;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507C60 XB1.2.1 0x8224B548 PC1.2 0x00507DB0 PC1.1 0x004F77B0 PC1.0 0x004F7CA0 XB1.0 ?.
bool Script::ToggleBordersFunction(SCRIPT_FUNCTION_ARGS)
{
    g_bShowLandBorders ^= 1;
    if (!tes->GetInterior())
        tes->ShowLandBorders(g_bShowLandBorders);
    if (m_bSystemOutput)
        Interface::PrintLine("Borders -> %s", g_bShowLandBorders ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A120 XB1.2.1 ? PC1.2 0x0050A270 PC1.1 0x004FA700 PC1.0 0x004FABF0 XB1.0 ?.
bool Script::ScriptEffectUpdateFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apScript && &apScript->m_header && apScript->m_header.bIsMagicEffectScript)
        afReturnValue = 1.0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050AF90 XB1.2.1 0x82257AB0 PC1.2 0x0050B0E0 PC1.1 0x004FCBB0 PC1.0 0x004FD0A0 XB1.0 ?.
bool Script::EvaluatePackageFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (!pactor)
        return true;
    UInt32 uiFlags = pactor->GetFormFlags();
    bool bFlag11 = (uiFlags >> 11) & 1;
    if (bFlag11)
        return true;
    bool bFlag5 = (uiFlags >> 5) & 1;
    if (bFlag5)
        return true;
    ((Character*)pactor)->EvaluatePackage();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506530 XB1.2.1 0x82261638 PC1.2 0x00506680 PC1.1 0x00501C60 PC1.0 0x00502150 XB1.0 ?.
bool Script::IsInDangerousWaterFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = IsInDangerousWaterConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("Actor is in lava >> %0.2f", afReturnValue);
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050D860 XB1.2.1 0x82261720 PC1.2 0x0050D9B0 PC1.1 0x00501CE0 PC1.0 0x005021D0 XB1.0 ?.
bool Script::ToggleWaterSystem(SCRIPT_FUNCTION_ARGS)
{
    if (TESWaterSystem::GetWaterEnabled())
    {
        Interface::PrintLine("Water System Off");
        ((TESWaterSystem*)tes->GetWaterSystem())->DisableLODWater();
        return ((TESWaterSystem*)tes->GetWaterSystem())->DisableWaterSystem(true);
    }
    Interface::PrintLine("Water System On");
    ((TESWaterSystem*)tes->GetWaterSystem())->CreateWadingWaterGeometry();
    return ((TESWaterSystem*)tes->GetWaterSystem())->EnableWaterSystem();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C160 XB1.2.1 0x8225D3D8 PC1.2 0x0050C2B0 PC1.1 0x004FF7E0 PC1.0 0x004FFCD0 XB1.0 ?.
bool Script::GetContainerFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    UInt32 iid = 0;
    if (apRefObject && apContainer)
    {
        iid = apContainer->GetFormID();
        Script::PutNumericIDInDouble(iid, afReturnValue);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetContainer >>(%08x)", iid);
    return true;
}

// GLOBAL PC1.2.1 0x00B02E0C XB1.2.1 0x82A6FCB4 PC1.2 0x00B02E0C PC1.1 0x00AEAB80 PC1.0 0x00AD5270 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugText;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005081F0 XB1.2.1 0x8224C080 PC1.2 0x00508340 PC1.1 0x00503660 PC1.0 0x00503AD0 XB1.0 ?.
bool Script::SetDebugTextFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iWhichText = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iWhichText))
        return false;
    iDebugText.uValue.i = iWhichText;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050AA40 XB1.2.1 0x822554E8 PC1.2 0x0050AB90 PC1.1 0x004FB590 PC1.0 0x004FBA80 XB1.0 ?.
bool Script::SetShowQuestItemsFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 icount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &icount))
        return false;
    pPlayer->bShowQuestItemsInInventory = icount > 0;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BAC0 XB1.2.1 0x8225C010 PC1.2 0x0050BC10 PC1.1 0x004FEE50 PC1.0 0x004FF340 XB1.0 ?.
bool Script::SetPlayerSleepHours(SCRIPT_FUNCTION_ARGS)
{
    SInt32 inumber = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &inumber))
        return false;
    (pPlayer)->SetSleeping(inumber, true);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BB20 XB1.2.1 0x8225C0C8 PC1.2 0x0050BC70 PC1.1 0x004FEED0 PC1.0 0x004FF3C0 XB1.0 ?.
bool Script::ModAmountStolenSoldFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 inumber = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &inumber))
        return false;
    pPlayer->ModAmountStolenSold(inumber);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C230 XB1.2.1 0x8225D4C8 PC1.2 0x0050C380 PC1.1 0x004FF8B0 PC1.0 0x004FFDA0 XB1.0 ?.
bool Script::GetForceRun(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor && pActor->GetForceRun())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetForceRun >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C330 XB1.2.1 0x8225D658 PC1.2 0x0050C480 PC1.1 0x004FF9B0 PC1.0 0x004FFEA0 XB1.0 ?.
bool Script::GetForceSneak(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor && pActor->GetForceSneak())
        afReturnValue = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("GetForceSneak >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050D460 XB1.2.1 0x8225FE10 PC1.2 0x0050D5B0 PC1.1 0x005010F0 PC1.0 0x005015E0 XB1.0 ?.
bool Script::SetCanPCFastTravelFunction(SCRIPT_FUNCTION_ARGS)
{
    UInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    pPlayer->SetCanFastTravel(iCount != 0);
    return true;
}

// Raises a float to an integer power.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// VS2003 has pow(int, int) (double result of _Pow_int<int>); VS2005 dropped that overload and the base became a float.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x005031F0 PC1.0 0x005036E0 XB1.0 ?.
float PowInt(SInt32 aiBase, SInt32 aiExponent)
{
    return pow(aiBase, aiExponent);
}
#else
// Name src: inferred.
// FUNCTION PC1.2.1 0x00507010 XB1.2.1 ? PC1.2 0x00507160 PC1.1 - PC1.0 - XB1.0 -.
float PowInt(float afBase, SInt32 aiExponent)
{
    UInt32 uiCount = aiExponent < 0 ? -aiExponent : aiExponent;
    float fResult = 1.0f;
    for (;;)
    {
        if (uiCount & 1)
            fResult *= afBase;
        if ((uiCount >>= 1) == 0)
            break;
        afBase *= afBase;
    }
    return aiExponent < 0 ? 1.0f / fResult : fResult;
}
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509D10 XB1.2.1 0x82252950 PC1.2 0x00509E60 PC1.1 0x00504EA0 PC1.0 0x00505310 XB1.0 ?.
bool Script::ShowQuestsFunction(SCRIPT_FUNCTION_ARGS)
{
    BSSimpleList<TESQuest*>* pList = pDataHandler->GetQuestList();
    if (pList)
    {
        do
        {
            TESQuest* pQuest = static_cast<TESQuest*>(pList->m_item);
            if (!pQuest)
                break;
            pList = pList->m_pkNext;
            Interface::PrintLine("%s (%s) -- Stage %d", pQuest->GetFormEditorID(),
                pQuest->GetEnabled() ? "On" : "Off", pQuest->GetCurrentStage());
        } while (pList);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A9A0 XB1.2.1 0x822548F8 PC1.2 0x0050AAF0 PC1.1 0x004FB230 PC1.0 0x004FB720 XB1.0 ?.
bool Script::ToggleTrees(SCRIPT_FUNCTION_ARGS)
{
    UInt32 uiShown = BSTreeManager::AreTreesVisible() ? 1 : 0;
    BSTreeManager::SetTreesVisible(!(UInt8)uiShown);
    Interface::PrintLine("All trees are now %s.", BSTreeManager::AreTreesVisible() ? "NOT CULLED" : "CULLED");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B6A0 XB1.2.1 0x8225AC98 PC1.2 0x0050B7F0 PC1.1 0x004FE500 PC1.0 0x004FE9F0 XB1.0 ?.
bool Script::RemoveScriptPackageFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        TESPackage* pPackage = pActor->GetPackageSetAsPcurrent();
        if (pPackage)
            Script::SetActionFlag(pPackage, pActor->GetExtra(), 0x400);
        pActor->GetCurrentAIProcess()->pCurrentPackage = 0;
        pActor->GetCurrentAIProcess()->CheckforNewPackage(pActor, true);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BF80 XB1.2.1 0x8225D120 PC1.2 0x0050C0D0 PC1.1 0x004FF5F0 PC1.0 0x004FFAE0 XB1.0 ?.
bool Script::GetActionRefFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    UInt32 iid = 0;
    if (apRefObject && apRefObject->GetActionRef())
    {
        iid = apRefObject->GetActionRef()->GetFormID();
        Script::PutNumericIDInDouble(iid, afReturnValue);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetActionRef >> (%08x)", iid);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C1C0 XB1.2.1 0x8225D440 PC1.2 0x0050C310 PC1.1 0x004FF840 PC1.0 0x004FFD30 XB1.0 ?.
bool Script::GetParentRefFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    UInt32 iid = 0;
    if (apRefObject && apRefObject->GetEnableStateParent())
    {
        iid = apRefObject->GetEnableStateParent()->GetFormID();
        Script::PutNumericIDInDouble(iid, afReturnValue);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetParentRef >> (%08x)", iid);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050CFB0 XB1.2.1 0x8225F680 PC1.2 0x0050D100 PC1.1 0x00500BC0 PC1.0 0x005010B0 XB1.0 ?.
bool Script::ResetFallDamageTimerFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor && pactor->GetCharController())
    {
        bhkCharacterController* pController = pactor->GetCharController();
        float fTimer = pController->fDamageTime;
        pController->fDamageTime = 0.0f;
        if (m_bSystemOutput)
            Interface::PrintLine(" Actor's fall timer is %.02f ", fTimer);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050D740 XB1.2.1 0x82261128 PC1.2 0x0050D890 PC1.1 0x00501910 PC1.0 0x00501E00 XB1.0 ?.
bool Script::ModPCMiscStat(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    SInt32 iamount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue, &iamount))
        return false;
    pPlayer->IncMiscStat((PlayerCharacter::MISC_STAT_LIST)ivalue, iamount);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050E9D0 XB1.2.1 0x822632A0 PC1.2 0x0050EB20 PC1.1 0x00503090 PC1.0 0x00503580 XB1.0 ?.
bool Script::SetSceneIsComplex(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iComplex;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iComplex))
        return false;
    if (iComplex)
    {
        Main::SetSceneIsComplex(true);
        bhkAvoidBox::bNoAvoidance = true;
    }
    else
    {
        Main::SetSceneIsComplex(false);
        bhkAvoidBox::bNoAvoidance = false;
    }
    return true;
}

// Whether the sky is hidden.
// GLOBAL PC1.2.1 0x00B361FD XB1.2.1 ? PC1.2 0x00B361FD PC1.1 0x00AF4035 PC1.0 0x00ADB9A5 XB1.0 ?. Name src: inferred
bool g_bSkyHidden;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507470 XB1.2.1 0x82248A10 PC1.2 0x005075C0 PC1.1 0x004F6860 PC1.0 0x004F6D50 XB1.0 ?.
bool Script::DuplicateAllItemsFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pMoveToContainer = NULL;
    SInt32 iownership = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pMoveToContainer, &iownership))
        return false;
    if (apRefObject && apRefObject->GetExtra())
    {
        InventoryChanges* pinventory = apRefObject->GetExtra()->GetContainerChanges();
        if (pinventory)
            pinventory->DuplicateAllItems(apRefObject, pMoveToContainer);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507CB0 XB1.2.1 0x8224B678 PC1.2 0x00507E00 PC1.1 0x004F7860 PC1.0 0x004F7D50 XB1.0 ?.
bool Script::ToggleSkyFunction(SCRIPT_FUNCTION_ARGS)
{
    g_bSkyHidden ^= 1;
    if (tes)
    {
        if (g_bSkyHidden)
            tes->GetSky()->SetMode(Sky::SM_NONE);
        else
        {
            if (tes->GetInterior())
            {
                if (tes->GetInterior()->GetFakeExterior())
                    tes->GetSky()->SetMode(Sky::SM_FAKEEXTERIOR);
                else
                    tes->GetSky()->SetMode(Sky::SM_INTERIOR);
            }
            else
                tes->GetSky()->SetMode(Sky::SM_FULL);
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Sky -> %s", g_bSkyHidden ? "Off" : "On");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507DC0 XB1.2.1 0x8224B910 PC1.2 0x00507F10 PC1.1 0x004F7970 PC1.0 0x004F7E60 XB1.0 ?.
bool Script::ToggleLeavesFunction(SCRIPT_FUNCTION_ARGS)
{
    UInt32 uiShown = BSTreeManager::AreLeavesVisible() ? 1 : 0;
    BSTreeManager::SetLeavesVisible(!(UInt8)uiShown);
    if (m_bSystemOutput)
        Interface::PrintLine("Leaves -> %s", BSTreeManager::AreLeavesVisible() ? "On" : "Off");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508340 XB1.2.1 0x8224CB10 PC1.2 0x00508490 PC1.1 0x004F8270 PC1.0 0x004F8760 XB1.0 ?.
bool Script::ShowHeadTrackTarget(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        TESObjectREFR* pref = pActor->GetExtra()->GetHeadTrackTargetExtra();
        if (m_bSystemOutput)
        {
            if (pref)
                Interface::PrintLine("%s set to look at %s", pActor->GetFullName(), pref->GetFullName());
            else
                Interface::PrintLine("%s set to not look at anyone", pActor->GetFullName());
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502CB0 XB1.2.1 0x82255B90 PC1.2 0x00502E00 PC1.1 0x004FBA80 PC1.0 0x004FBF70 XB1.0 ?.
bool Script::SetStageFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESQuest* pQuest = NULL;
    SInt32 iIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest, &iIndex))
        return false;
    if (pQuest && pQuest->SetStageDone(iIndex))
        afReturnValue = 1.0;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BFF0 XB1.2.1 0x8225D1C0 PC1.2 0x0050C140 PC1.1 0x004FF660 PC1.0 0x004FFB50 XB1.0 ?.
bool Script::GetSelfFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    UInt32 iid = 0;
    if (apRefObject && (apRefObject->GetRefPersists()
            || !TESContainer::ContainerCanHoldType(apRefObject->GetObjectReference()->GetFormType())))
    {
        iid = apRefObject->GetFormID();
        Script::PutNumericIDInDouble(iid, afReturnValue);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetSelf >> (%08x)", iid);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C070 XB1.2.1 0x8225D260 PC1.2 0x0050C1C0 PC1.1 0x004FF6E0 PC1.0 0x004FFBD0 XB1.0 ?.
bool Script::GetCombatTargetFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    UInt32 iid = 0;
    if (pActor)
    {
        Actor*pTarget = pActor->GetCombatTarget();
        if (pTarget)
        {
            iid = pTarget->GetFormID();
            Script::PutNumericIDInDouble(iid, afReturnValue);
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetCombatTarget >> (%08x)", iid);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C0F0 XB1.2.1 0x8225D310 PC1.2 0x0050C240 PC1.1 0x004FF760 PC1.0 0x004FFC50 XB1.0 ?.
bool Script::GetPackageTargetFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    UInt32 iid = 0;
    if (pActor)
    {
        TESObjectREFR*pTarget = pActor->GetCurrentPackageTarget();
        if (pTarget)
        {
            iid = pTarget->GetFormID();
            Script::PutNumericIDInDouble(iid, afReturnValue);
        }
    }
    if (m_bSystemOutput)
        Interface::PrintLine("GetPackageTarget >> (%08x)", iid);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C980 XB1.2.1 0x8225EC90 PC1.2 0x0050CAD0 PC1.1 0x00500520 PC1.0 0x00500A10 XB1.0 ?.
bool Script::ModFameFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    pPlayer->iPCFame = pPlayer->GetFame() + iCount;
    if (m_bSystemOutput)
        Interface::PrintLine("Player Fame is %d ", pPlayer->GetFame());
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050D3E0 XB1.2.1 0x8225FD50 PC1.2 0x0050D530 PC1.1 0x00501060 PC1.0 0x00501550 XB1.0 ?.
bool Script::ModPCAttributeFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    SInt32 iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex, &iValue))
        return false;
    if (ActorValue::IsAttribute((ActorValue::Index)iActorValueIndex))
    {
        SInt32 iattributeValue = pPlayer->GetBaseActorValue((ActorValue::Index)iActorValueIndex);
        pPlayer->PlayerCharacter::SetActorValue((ActorValue::Index)iActorValueIndex, iValue + iattributeValue);
    }
    return true;
}

// Whether the collision is off.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00507C00 XB1.2.1 0x8224B3D8 PC1.2 0x00507D50 PC1.1 0x004F76B0 PC1.0 0x004F7BA0 XB1.0 ?.
bool Script::ToggleCharControllerShapeFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return true;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (!pactor)
        return true;
    bhkCharacterController* pcon = pactor->GetCharController();
    if (!pcon)
        return true;
    SHAPE_TYPES etype = pcon->eShapeType;
    if (etype == ST_CAPSULE)
        etype = ST_CONVEX;
    else if (etype == ST_CONVEX)
        etype = ST_CAPSULE;
    pcon->SetShapeType(etype);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500E60 XB1.2.1 ? PC1.2 0x00500FB0 PC1.1 0x004F7710 PC1.0 0x004F7C00 XB1.0 ?.
bool Script::SaveWorldFunction(SCRIPT_FUNCTION_ARGS)
{
    char pfileName[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pfileName))
        return false;
    tes->SaveWorld(pfileName);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507D30 XB1.2.1 0x8224B7C8 PC1.2 0x00507E80 PC1.1 0x004F78E0 PC1.0 0x004F7DD0 XB1.0 ?.
bool Script::ToggleCollisionFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        bool bOff = !apRefObject->GetNoCollision();
        apRefObject->SetNoCollision(bOff);
        if (m_bSystemOutput)
            Interface::PrintLine("Ref '%s' Collision -> %s", apRefObject->GetFullName(), bOff ? "Off" : "On");
    }
    else
    {
        tes->ToggleCollision();
        if (m_bSystemOutput)
            Interface::PrintLine("Collision -> %s", TES::QCollisionDisableFlag() ? "Off" : "On");
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00510150 XB1.2.1 0x8224DC98 PC1.2 0x005102A0 PC1.1 0x00503DA0 PC1.0 0x00504210 XB1.0 ?.
bool Script::ResurrectActorFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    SInt32 iGetupResurect = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iGetupResurect))
        return false;
    if (pActor)
        pActor->Resurrect(true, pActor->m_spData3D != 0, iGetupResurect == 1);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050C290 XB1.2.1 0x8225D568 PC1.2 0x0050C3E0 PC1.1 0x004FF910 PC1.0 0x004FFE00 XB1.0 ?.
bool Script::SetForceRun(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor)
        return true;
    afReturnValue = 1.0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    SInt32 iForce = ivalue;
    pActor->SetForceRun(iForce != 0);
    if (m_bSystemOutput)
        Interface::PrintLine("SetForceRun >> %0.2f", iForce);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050C390 XB1.2.1 0x8225D6F8 PC1.2 0x0050C4E0 PC1.1 0x004FFA10 PC1.0 0x004FFF00 XB1.0 ?.
bool Script::SetForceSneak(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor)
        return true;
    afReturnValue = 1.0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    SInt32 iForce = ivalue;
    pActor->SetForceSneak(iForce != 0);
    if (m_bSystemOutput)
        Interface::PrintLine("SetForceSneak >> %0.2f", iForce);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050CB20 XB1.2.1 0x8225EEF0 PC1.2 0x0050CC70 PC1.1 0x005006D0 PC1.0 0x00500BC0 XB1.0 ?.
bool Script::SetInfamyFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    pPlayer->ModInfamy(iCount - pPlayer->GetInfamy());
    if (m_bSystemOutput)
        Interface::PrintLine("Player infamy is %d ", pPlayer->GetInfamy());
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050E950 XB1.2.1 0x82262DC8 PC1.2 0x0050EAA0 PC1.1 0x00502D40 PC1.0 0x00503230 XB1.0 ?.
bool Script::SetGamma(SCRIPT_FUNCTION_ARGS)
{
    float fgamma = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fgamma))
        return false;
    Renderer::SetGamma(fgamma);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507A30 XB1.2.1 0x82249D68 PC1.2 0x00507B80 PC1.1 0x004F7400 PC1.0 0x004F78F0 XB1.0 ?.
bool Script::ReloadCurrentClimate(SCRIPT_FUNCTION_ARGS)
{
    TESClimate* pClimate = Sky::GetInstance()->GetCurrentClimate();
    TESFile* pfile = pClimate->GetFile(-1);
    if (pfile)
    {
        TESFile* pParent = pfile->GetThreadSafeFile();
        pParent->OpenTES(NiFile::READ_ONLY, false);
        pParent->FindForm(pClimate);
        pClimate->ClearData();
        pClimate->Load(pParent);
        Sky::GetInstance()->SetCurrentClimate(pClimate, true);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507A90 XB1.2.1 0x82249E40 PC1.2 0x00507BE0 PC1.1 0x004F7460 PC1.0 0x004F7950 XB1.0 ?.
bool Script::ReloadCurrentWeather(SCRIPT_FUNCTION_ARGS)
{
    TESWeather* pWeather = Sky::GetInstance()->GetCurrentWeather();
    TESFile* pfile = pWeather->GetFile(-1);
    if (pfile)
    {
        TESFile* pParent = pfile->GetThreadSafeFile();
        pParent->OpenTES(NiFile::READ_ONLY, false);
        pParent->FindForm(pWeather);
        pWeather->ClearData();
        pWeather->Load(pParent);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509220 XB1.2.1 0x8224FBB0 PC1.2 0x00509370 PC1.1 0x004F9740 PC1.0 0x004F9C30 XB1.0 ?.
bool Script::SetAtStartFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return true;
    NiNode* obj3D = (NiNode*)apRefObject->Get3D();
    if (!obj3D)
        return true;
    NiMatrix3 rotMatrix = NiMatrix3::IDENTITY;
    apRefObject->SetStartingPosition(NiPoint3::ZERO);
    NiMatrix3 tmp;
    tmp.MakeXRotation(apRefObject->GetStartingAngle().x);
    rotMatrix = tmp * rotMatrix;
    tmp.MakeYRotation(apRefObject->GetStartingAngle().y);
    rotMatrix = tmp * rotMatrix;
    tmp.MakeZRotation(apRefObject->GetStartingAngle().z);
    rotMatrix = tmp * rotMatrix;
    obj3D->SetTranslate(apRefObject->GetStartingLocation());
    obj3D->SetRotate(rotMatrix);
    if (!apRefObject->GetAnimation())
        obj3D->Update(0.0f, false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501EF0 XB1.2.1 0x82250CC8 PC1.2 0x00502040 PC1.1 0x004F9C60 PC1.0 0x004FA150 XB1.0 ?.
bool Script::GetLOSFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTarget = NULL;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    return GetLOSConditionFunction(apRefObject, pTarget, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A340 XB1.2.1 0x82253DF8 PC1.2 0x0050A490 PC1.1 0x004FA990 PC1.0 0x004FAE80 XB1.0 ?.
bool Script::DeleteFullCopyFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        UInt32 refID = apRefObject->GetFormID();
        TESDataHandler* dataHandler = pDataHandler;
        if (dataHandler->IsFormIDCreated(refID))
        {
            UInt32 baseRefID = apRefObject->GetObjectReference()->GetFormID();
            dataHandler = pDataHandler;
            if (dataHandler->IsFormIDCreated(baseRefID))
            {
                TESForm* pBase = apRefObject->GetObjectReference();
                delete apRefObject;
                pDataHandler->ReleaseForm(pBase);
                delete pBase;
                return false;
            }
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B590 XB1.2.1 0x8225A6D0 PC1.2 0x0050B6E0 PC1.1 0x004FE280 PC1.0 0x004FE770 XB1.0 ?.
bool Script::PayFine(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        if (pactor == pPlayer)
        {
            Tile* pdialogue = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
            if (pdialogue)
            {
                DialogMenu* pmenu = dynamic_cast<DialogMenu*>(pdialogue->GetMenu());
                if (pmenu)
                    pmenu->bPayfine = true;
            }
            pPlayer->PayFine(false);
            return true;
        }
        pactor->PayFine();
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B620 XB1.2.1 0x8225A868 PC1.2 0x0050B770 PC1.1 0x004FE380 PC1.0 0x004FE870 XB1.0 ?.
bool Script::GoToJail(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor && pactor == pPlayer)
    {
        Tile* pdialogue = (Tile*)Tile::GetMenuByClass(Interface::eDialogMenu);
        if (pdialogue)
        {
            DialogMenu* pmenu = dynamic_cast<DialogMenu*>(pdialogue->GetMenu());
            if (pmenu)
                pmenu->bJailTime = true;
        }
        pPlayer->GoToJail(false);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005065B0 XB1.2.1 0x82261F80 PC1.2 0x00506700 PC1.1 0x005025A0 PC1.0 0x00502A90 XB1.0 ?.
bool Script::ModifyWaterShaderDeepColor(SCRIPT_FUNCTION_ARGS)
{
    SInt32 r;
    SInt32 g;
    SInt32 b;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &r, &g, &b))
        return false;
    if (r >= 0 && g >= 0 && b >= 0 && r <= 255 && g <= 255 && b <= 255)
        WaterShader::pDeepColor = NiColorA(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506680 XB1.2.1 0x822620C8 PC1.2 0x005067D0 PC1.1 0x00502680 PC1.0 0x00502B70 XB1.0 ?.
bool Script::ModifyWaterShaderReflectionColor(SCRIPT_FUNCTION_ARGS)
{
    SInt32 r;
    SInt32 g;
    SInt32 b;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &r, &g, &b))
        return false;
    if (r >= 0 && g >= 0 && b >= 0 && r <= 255 && g <= 255 && b <= 255)
        WaterShader::pReflectionColor = NiColorA(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005071D0 XB1.2.1 0x82247C30 PC1.2 0x00507320 PC1.1 0x004F6450 PC1.0 0x004F6940 XB1.0 ?.
bool Script::EssentailDeathReloadFunction(SCRIPT_FUNCTION_ARGS)
{
    char pMessage[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pMessage))
        return false;
    if (pSaveLoadGame->GetMostRecentSaveGame())
        Interface::CreateMessageMenu(pMessage, PlayerCharacter::ForceReload, 1, sOk.uValue.str, (const char*)0);
    else
        Interface::CreateMessageMenu(pMessage, ResetGameCallback, 1, sOk.uValue.str, (const char*)0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050E250 XB1.2.1 0x82262210 PC1.2 0x0050E3A0 PC1.1 0x00502760 PC1.0 0x00502C50 XB1.0 ?.
bool Script::ModifyWaterShaderShallowColor(SCRIPT_FUNCTION_ARGS)
{
    SInt32 r;
    SInt32 g;
    SInt32 b;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &r, &g, &b))
        return false;
    if (r >= 0 && g >= 0 && b >= 0 && r <= 255 && g <= 255 && b <= 255)
        WaterShader::pShallowColor = NiColorA(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
    return true;
}

// Object types that cast shadows.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005074F0 XB1.2.1 0x82248AC8 PC1.2 0x00507640 PC1.1 0x004F68E0 PC1.0 0x004F6DD0 XB1.0 ?.
bool Script::RemoveAllItemsFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pMoveToContainer = NULL;
    SInt32 iownership = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pMoveToContainer, &iownership))
        return false;
    bool bowner = false;
    if (iownership)
        bowner = true;
    if (apRefObject && apRefObject->GetExtra())
    {
        InventoryChanges* pinventory = apRefObject->GetExtra()->GetContainerChanges();
        if (pinventory)
        {
            pinventory->RemoveAllItems(apRefObject, pMoveToContainer, false, bowner, 0);
            pPlayer->CheckForQuestTargetUpdate(apRefObject);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500C90 XB1.2.1 0x82249758 PC1.2 0x00500DE0 PC1.1 0x004F7200 PC1.0 0x004F76F0 XB1.0 ?.
bool Script::RevertWorld(SCRIPT_FUNCTION_ARGS)
{
    UInt32 iflags = pSaveLoadGame->GetChangeFlags(pPlayer, 0);
    pSaveLoadGame->SetLoading(true);
    pSaveLoadGame->RevertCurrentChanges(false);
    pSaveLoadGame->PerformDeferredDeletions();
    pSaveLoadGame->SetLoading(false);
    pSaveLoadGame->PerformDeferredInitActorPackages();
    g_processManager.InitPackageLocations();
    pDataHandler->UpdateAutoCalcNPCs();
    pPlayer->RestoreInitialState(iflags);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050E600 XB1.2.1 0x82262BD0 PC1.2 0x0050E750 PC1.1 0x00506890 PC1.0 0x00506CB0 XB1.0 ?.
bool Script::CompleteAllQuestStages(SCRIPT_FUNCTION_ARGS)
{
    bool bwason = Script::GetProcessScripts();
    Script::SetProcessScripts(false);
    for (BSSimpleList<TESQuest*>* plist = pDataHandler->GetQuestList(); plist; plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        TESQuest* pquest = (TESQuest*)plist->m_item;
        for (BSSimpleList<TESQuestStage*>* pstagelist = pquest->GetStageList(); pstagelist; pstagelist = pstagelist->m_pkNext)
        {
            if (pstagelist->IsEmpty())
                break;
            pstagelist->m_item->SetDone(pquest);
        }
    }
    Script::SetProcessScripts(bwason);
    if (m_bSystemOutput)
        Interface::PrintLine("All Quest Stages Completed.", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506B80 XB1.2.1 0x822630A8 PC1.2 0x00506CD0 PC1.1 0x00502F50 PC1.0 0x00503440 XB1.0 ?.
bool Script::ToggleCastShadows(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iWhichType = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iWhichType))
        return false;
    if (iWhichType >= 0 && iWhichType <= 6)
    {
        UInt32 uiFlags = BSShaderManager::uiObjectTypeShadowMask;
        UInt32 uiMask = 1 << iWhichType;
        if (uiFlags & uiMask)
            uiFlags &= ~uiMask;
        else
            uiFlags |= uiMask;
        BSShaderManager::uiObjectTypeShadowMask = uiFlags;
        if (m_bSystemOutput)
        {
            const char* ptypetotext[7];
            ptypetotext[0] = "Undetermined";
            ptypetotext[1] = "Architecture";
            ptypetotext[2] = "Furniture";
            ptypetotext[3] = "Actors";
            ptypetotext[4] = "Items";
            ptypetotext[5] = "Misc";
            ptypetotext[6] = "Other";
            const char* pName = ptypetotext[iWhichType];
            Interface::PrintLine("Shadows %s: %s", pName, (uiFlags & uiMask) ? "On" : "Off");
        }
    }
    else if (m_bSystemOutput)
        Interface::PrintLine("Shadow object type must be [0,6]");
    return true;
}

// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODLandINI;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00508240 XB1.2.1 0x8224C450 PC1.2 0x00508390 PC1.1 0x00503B10 PC1.0 0x00503F80 XB1.0 ?.
bool Script::ToggleLODLandFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bDisplay = !BSShaderManager::bDisplayLODLand;
    BSShaderManager::bDisplayLODLand = bDisplay;
    bDisplayLODLandINI.uValue.b = bDisplay;
    tes->GetWorldSpace()->GetTerrainLODManager();
    if (!TESTerrainLODManager::IsLandLODEnabled())
    {
        Interface::PrintLine("LOD land is now being displayed.");
        tes->GetWorldSpace()->GetTerrainLODManager();
        TESTerrainLODManager::SetLandLODEnabled(true);
    }
    else
    {
        Interface::PrintLine("LOD land is now disabled.");
        tes->GetWorldSpace()->GetTerrainLODManager();
        TESTerrainLODManager::SetLandLODEnabled(false);
    }
    tes->GetWorldSpace()->GetTerrainLODManager();
    TESTerrainLODManager::UpdateLODTerrain(pPlayer->GetLocationOnReference(), false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501890 XB1.2.1 0x8224D9C8 PC1.2 0x005019E0 PC1.1 0x004F8990 PC1.0 0x004F8E80 XB1.0 ?.
bool Script::ForceActorValueFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    SInt32 iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex, &iValue))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        float fmodValue = iValue - pActor->GetActorFloatValue((ActorValue::Index)iActorValueIndex);
        if (m_bSystemOutput)
            pActor->GameModActorValue((ActorValue::Index)iActorValueIndex, fmodValue, 0);
        else
            pActor->ScriptModActorValue((ActorValue::Index)iActorValueIndex, fmodValue, 0);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005022D0 XB1.2.1 0x82253158 PC1.2 0x00502420 PC1.1 0x004FA680 PC1.0 0x004FAB70 XB1.0 ?.
bool Script::GameModeFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = Interface::GetMenuMode() ? 0 : 1;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502B20 XB1.2.1 0x82255978 PC1.2 0x00502C70 PC1.1 0x004FB8F0 PC1.0 0x004FBDE0 XB1.0 ?.
bool Script::GetTalkedToPCParam(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    return GetTalkedToPCConditionFunction(0, pTarget, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503BC0 XB1.2.1 0x82257B98 PC1.2 0x00503D10 PC1.1 0x004FCC50 PC1.0 0x004FD140 XB1.0 ?.
bool Script::SetAlertFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iIsAlert = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iIsAlert))
        return false;
    if (apRefObject)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
            pActor->SetAlert(iIsAlert > 0);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005046E0 XB1.2.1 0x82259508 PC1.2 0x00504830 PC1.1 0x004FDAF0 PC1.0 0x004FDFE0 XB1.0 ?.
bool Script::OnTriggerActorFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTriggerRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTriggerRef))
        return false;
    afReturnValue = 0.0;
    if (apRefObject && apScriptLocals &&
            apScriptLocals->CheckActionFlag(pTriggerRef, 0x20000000))
        afReturnValue = 1.0;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B700 XB1.2.1 0x8225B6D8 PC1.2 0x0050B850 PC1.1 0x004FE860 PC1.0 0x004FED50 XB1.0 ?.
bool Script::WakeUpPCFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iHours = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iHours))
        return false;
    if ((pPlayer)->IsSleeping())
    {
        if (iHours < 0)
            iHours = 0;
        (pPlayer)->SetSleeping(iHours, true);
        if (!iHours)
            Interface::CloseSleepMenu();
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BD80 XB1.2.1 0x8225CB90 PC1.2 0x0050BED0 PC1.1 0x004FF200 PC1.0 0x004FF6F0 XB1.0 ?.
bool Script::SetPCFactionMurderFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (ivalue)
        pfaction->SetPCMurderChanged(true);
    else
        pfaction->SetPCMurderChanged(false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BE00 XB1.2.1 0x8225CCD8 PC1.2 0x0050BF50 PC1.1 0x004FF2F0 PC1.0 0x004FF7E0 XB1.0 ?.
bool Script::SetPCFactionStealFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (ivalue)
        pfaction->SetPCStealChanged(true);
    else
        pfaction->SetPCStealChanged(false);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050BE80 XB1.2.1 0x8225CE20 PC1.2 0x0050BFD0 PC1.1 0x004FF3E0 PC1.0 0x004FF8D0 XB1.0 ?.
bool Script::SetPCFactionAttackFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (ivalue)
        pfaction->SetPCAttackChanged(true);
    else
        pfaction->SetPCAttackChanged(false);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0050BF00 XB1.2.1 0x8225CF68 PC1.2 0x0050C050 PC1.1 0x004FF4D0 PC1.0 0x004FF9C0 XB1.0 ?.
bool Script::SetPCFactionSubmitAuthorityFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    TESFaction* faction = pfaction;
    if (ivalue)
    {
        TESFaction* c = faction;
        faction->SetPCSubmitAuthority(true);
        c->AddChange(CHANGE_FACTION_FLAGS);
    }
    else
    {
        TESFaction* b = faction;
        faction->SetPCSubmitAuthority(false);
        b->AddChange(CHANGE_FACTION_FLAGS);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505810 XB1.2.1 0x8225DC48 PC1.2 0x00505960 PC1.1 0x004FFDC0 PC1.0 0x005002B0 XB1.0 ?.
bool Script::ShowClassMenu(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer)
    {
        TESClass* pclass = pPlayer->GetClass();
        if (!pclass->IsPlayable())
            pclass = pPlayer->CalculateClassCharGen();
        Interface::CreateClassMenu(pclass);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505B70 XB1.2.1 0x8225E8C8 PC1.2 0x00505CC0 PC1.1 0x00500280 PC1.0 0x00500770 XB1.0 ?.
bool Script::SetRestrainedFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    if (apRefObject)
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        if (pactor)
        {
            if (iCount)
            {
                pactor->SetRestrained(true);
                pactor->EndMovement();
            }
            else
                pactor->SetRestrained(false);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506920 XB1.2.1 0x82262CC8 PC1.2 0x00506A70 PC1.1 0x00502C90 PC1.0 0x00503180 XB1.0 ?.
bool Script::FlushPersistantActors(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    g_processManager.FlushNonPersistentActors(iCount);
    if (m_bSystemOutput)
        Interface::PrintLine("Deleted all non persistent actors in high process.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506C80 XB1.2.1 ? PC1.2 0x00506DD0 PC1.1 0x00503050 PC1.0 0x00503540 XB1.0 ?.
bool Script::ShowSubSpaces(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer->GetInterior())
        pPlayer->GetParentCell()->DrawSubSpaces();
    else
        pPlayer->GetWorldSpace()->DrawSubSpaces();
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050EA30 XB1.2.1 0x82263508 PC1.2 0x0050EB80 PC1.1 - PC1.0 - XB1.0 -.
bool Script::SetPlayerInSEFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iComplex;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iComplex))
        return false;
    pPlayer->bInSEWorld = iComplex ? true : false;
    if (m_bSystemOutput)
        Interface::PrintLine("The player %s in the SE world",
            pPlayer->bInSEWorld ? "is" : "is not");
    return true;
}
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050E5A0 XB1.2.1 0x82262B00 PC1.2 0x0050E6F0 PC1.1 0x00506830 PC1.0 0x00506C50 XB1.0 ?.
bool Script::StartAllQuests(SCRIPT_FUNCTION_ARGS)
{
    for (BSSimpleList<TESQuest*>* plist = pDataHandler->GetQuestList(); plist;
            plist = plist->m_pkNext)
    {
        if (plist->IsEmpty())
            break;
        static_cast<TESQuest*>(plist->m_item)->SetEnabled(true);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("All Quests Enabled.", afReturnValue);
    return true;
}

extern bool g_bPendingFirstFrame;

bool BSShaderAccumulator::bRequestRenderPassesScenegraph;

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EB080 XB1.2.1 ? PC1.2 0x007FA290 PC1.1 0x00891110 PC1.0 0x00890E80 XB1.0 ?.
void StartGethitEffect(float afValue)
{
    if (g_bGethitEnabled)
    {
        float fValue = (afValue - 1.0f) * 0.1f + 1.0f;
        g_fGethitIntensity = (g_fGethitIntensity > afValue * g_fGethitHitIntensity) ? g_fGethitIntensity : afValue * g_fGethitHitIntensity;
        g_afGethitBlurParams[3] = fValue;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        g_afGethitDoubleVis[3] = fValue;
#endif
    }
}

// GLOBAL PC1.2.1 0x00B42CDC XB1.2.1 ? PC1.2 0x00B9E814 PC1.1 0x00B691A8 PC1.0 0x00B4F528 XB1.0 ?. Name src: FNV PDB
bool BSShaderAccumulator::bShowRefractionDebugTexture;





// Opens the spellmaking menu.

// Name src: inferred.
// FUNCTION PC1.2.1 0x007C02E0 XB1.2.1 0x826D1148 PC1.2 0x007CEE90 PC1.1 0x0086FE60 PC1.0 0x0086FC50 XB1.0 ?.
void ReleaseHDRLumTexture()
{
    if (g_spHDRLuminanceTexture)
    {
        BSShaderManager::pTextureManager->ReturnRenderedTexture(g_spHDRLuminanceTexture);
        g_spHDRLuminanceTexture = 0;
    }
}


// Menus shown.
// GLOBAL PC1.2.1 0x00B09F58 XB1.2.1 ? PC1.2 0x00B09F58 PC1.1 0x00ACB028 PC1.0 0x00AB5A28 XB1.0 ?. Name src: inferred
bool bMenusOn = true;


extern TESObjectREFR* pIsPlayableRaceRef;

extern float fIsPlayableRace;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050D4C0 XB1.2.1 0x8225FEC0 PC1.2 0x0050D610 PC1.1 0x00501170 PC1.0 0x00501660 XB1.0 ?.
bool Script::PlayBinkFunction(SCRIPT_FUNCTION_ARGS)
{
    char fileName[0x200];
    SInt32 iinterruptable = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, fileName, &iinterruptable))
        return false;
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager)
    {
        paudioManager->Mute();
        paudioManager->MediaPause();
    }
    bool brestore = BSShaderManager::bOcclusionQuery;
    BSShaderManager::bOcclusionQuery = false;
    appMain->Swap();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the IO manager replaced the background loader.
    BackgroundTaskManager::Get()->SetPaused(true);
    MoviePlayer::Play(fileName, iinterruptable != 0, false, false, false, true, false);
    BackgroundTaskManager::Get()->SetPaused(false);
#else
    pIOManager->Pause();
    MoviePlayer::Play(fileName, iinterruptable != 0, false, false, false, true, false);
    pIOManager->Resume();
#endif
    BSShaderManager::bOcclusionQuery = brestore;
    if (paudioManager)
    {
        paudioManager->UnMute();
        paudioManager->MediaUnPause();
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B02E1C XB1.2.1 ? PC1.2 0x00B02E1C PC1.1 0x00AEAB54 PC1.0 0x00AD5244 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;

// Prints a reference's name and form ID on the debug screen and targets it.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00513E90 XB1.2.1 0x8224D270 PC1.2 0x005140F0 PC1.1 0x00509390 PC1.0 0x00509810 XB1.0 ?.
bool Script::PickRefByIDFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pPickRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPickRef))
        return false;
    if (pPickRef && TESObjectREFR::IsReferenceFormType((ENUM_FORM_ID)pPickRef->GetFormType()))
    {
        BSStringT<char> message;
        message.SPrintF("\"%s\" (%08x)", pPickRef->GetFullName(), pPickRef->GetFormID());
        DebugText::Instance(true)->Print(message.m_data, 640.0f,
            (float)(iDebugTextTopBottomOffset.uValue.i + 0x14), 2, -1, -1.0f, 0);
        Interface::SetTargetREFR(pPickRef);
    }
    return true;
}

// Console commands (opcodes 0x100 to 0x182) and script commands (0x1000 to 0x1170).

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005006E0 XB1.2.1 0x82248EE8 PC1.2 0x00500830 PC1.1 0x004F6B80 PC1.0 0x004F7070 XB1.0 ?.
bool Script::IsActionRefFunction(SCRIPT_FUNCTION_ARGS)
{
    double* pResult = &afReturnValue;
    *pResult = 0.0;
    TESObjectREFR* pTargRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargRef))
        return false;
    if (apRefObject && pTargRef && pTargRef == apRefObject->GetActionRef())
        *pResult = 1.0;
    if (m_bSystemOutput)
        Interface::PrintLine("IsActionRef >> %0.2f", *pResult);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500770 XB1.2.1 0x82249120 PC1.2 0x005008C0 PC1.1 0x004F6D10 PC1.0 0x004F7200 XB1.0 ?.
bool Script::ToggleCombatStatsFunction(SCRIPT_FUNCTION_ARGS)
{
    Interface::PrintLine("Command removed. Use TDT and switch to COMBAT INFO page.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500780 XB1.2.1 0x82249268 PC1.2 0x005008D0 PC1.1 0x004F6D20 PC1.0 0x004F7210 XB1.0 ?.
bool Script::ShowWhoDetectsPlayer(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.PrintLists(true);
    Interface::PrintLine("Detection list printed");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005007A0 XB1.2.1 0x82249298 PC1.2 0x005008F0 PC1.1 0x004F6D40 PC1.0 0x004F7230 XB1.0 ?.
bool Script::PrintAILists(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.PrintLists(false);
    Interface::PrintLine("Ai Lists Printed");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005007C0 XB1.2.1 ? PC1.2 0x00500910 PC1.1 0x004F6D60 PC1.0 0x004F7250 XB1.0 ?.
bool Script::PrintNPCDialog(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.PrintActorsInDialog();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005007D0 XB1.2.1 0x822492C8 PC1.2 0x00500920 PC1.1 0x004F6D70 PC1.0 0x004F7260 XB1.0 ?.
bool Script::ToggleDialogSubtitle(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iFlag = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iFlag))
        return false;
    g_processManager.bShowSubtitle = iFlag != 0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500820 XB1.2.1 0x82249350 PC1.2 0x00500970 PC1.1 0x004F6DC0 PC1.0 0x004F72B0 XB1.0 ?.
bool Script::ShowRenderPasses(SCRIPT_FUNCTION_ARGS)
{
    g_bPendingFirstFrame = true;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500830 XB1.2.1 0x82249368 PC1.2 0x00500980 PC1.1 0x004F6DD0 PC1.0 0x004F72C0 XB1.0 ?.
bool Script::FreezeRendererAccumulation(SCRIPT_FUNCTION_ARGS)
{
    BSShaderAccumulator::bFreezeGeometryBatch = BSShaderAccumulator::bFreezeGeometryBatch ? false : true;
    Interface::PrintLine("Renderer Accumulation : %s", BSShaderAccumulator::bFreezeGeometryBatch ? "frozen" : "active");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500860 XB1.2.1 0x822493C8 PC1.2 0x005009B0 PC1.1 0x004F6E00 PC1.0 0x004F72F0 XB1.0 ?.
bool Script::ToggleOcclusion(SCRIPT_FUNCTION_ARGS)
{
    BSShaderManager::bOcclusionQuery = BSShaderManager::bOcclusionQuery ? false : true;
    Interface::PrintLine("Occlusion Query : %s", BSShaderManager::bOcclusionQuery ? "on" : "off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500D10 XB1.2.1 0x82249A70 PC1.2 0x00500E60 PC1.1 0x004F72B0 PC1.0 0x004F77A0 XB1.0 ?.
bool Script::ToggleGodModeFunction(SCRIPT_FUNCTION_ARGS)
{
    PlayerCharacter::SetGodMode(!PlayerCharacter::IsGodMode());
    Interface::PrintLine("God Mode %s", PlayerCharacter::IsGodMode() ? "enabled." : "disabled.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500D50 XB1.2.1 0x82249AD0 PC1.2 0x00500EA0 PC1.1 0x004F72F0 PC1.0 0x004F77E0 XB1.0 ?.
bool Script::ToggleScriptsFunction(SCRIPT_FUNCTION_ARGS)
{
    Script::SetProcessScripts(!Script::GetProcessScripts());
    Interface::PrintLine("Script processing %s", Script::GetProcessScripts() ? "enabled." : "disabled.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500E00 XB1.2.1 0x8224B250 PC1.2 0x00500F50 PC1.1 0x004F7620 PC1.0 0x004F7B10 XB1.0 ?.
bool Script::ToggleFullHelp(SCRIPT_FUNCTION_ARGS)
{
    Interface::ToggleFullHelp();
    Interface::PrintLine("Toggle Full Help %s", Interface::GetFullHelp() ? "shown." : "hidden.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500E30 XB1.2.1 0x8224B360 PC1.2 0x00500F80 PC1.1 0x004F7680 PC1.0 0x004F7B70 XB1.0 ?.
bool Script::ToggleCollisionGeometryFunction(SCRIPT_FUNCTION_ARGS)
{
    tes->ToggleCollisionGeometry();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500E40 XB1.2.1 0x8224B390 PC1.2 0x00500F90 PC1.1 0x004F7690 PC1.0 0x004F7B80 XB1.0 ?.
bool Script::ToggleMaterialGeometryFunction(SCRIPT_FUNCTION_ARGS)
{
    bhkShape::bMaterialColor = true;
    tes->ToggleCollisionGeometry();
    bhkShape::bMaterialColor = false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500F10 XB1.2.1 0x8224B5D8 PC1.2 0x00501060 PC1.1 0x004F7800 PC1.0 0x004F7CF0 XB1.0 ?.
bool Script::ToggleMenusFunction(SCRIPT_FUNCTION_ARGS)
{
    bMenusOn ^= 1;
    Interface::SetMenuSystemVisible(bMenusOn);
    if (m_bSystemOutput)
        Interface::PrintLine("Menus -> %s", bMenusOn ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500F60 XB1.2.1 0x8224B650 PC1.2 0x005010B0 PC1.1 0x004F7850 PC1.0 0x004F7D40 XB1.0 ?.
bool Script::ToggleSafeZoneFunction(SCRIPT_FUNCTION_ARGS)
{
    Interface::ToggleSafeZone(2);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501000 XB1.2.1 0x8224BFD8 PC1.2 0x00501150 PC1.1 0x004F7E30 PC1.0 0x004F8320 XB1.0 ?.
bool Script::ToggleDebugTextFunction(SCRIPT_FUNCTION_ARGS)
{
    Interface::ToggleDebugTextVisible();
    if (m_bSystemOutput)
        Interface::PrintLine("Debug Text -> %s", Interface::IsDebugTextVisible() ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005010E0 XB1.2.1 0x8224C4E8 PC1.2 0x00501230 PC1.1 0x004F7F10 PC1.0 0x004F8400 XB1.0 ?.
bool Script::ToggleAiDetection(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.bRunDetection = !g_processManager.bRunDetection;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Detection is  %s", g_processManager.bRunDetection ? "On" : "Off");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005012F0 XB1.2.1 0x8224C8D8 PC1.2 0x00501440 PC1.1 0x004F8170 PC1.0 0x004F8660 XB1.0 ?.
bool Script::SetAllReachable(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ival = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ival))
        return false;
    PathHigh::bAllPointsReachable = ival != 0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005013E0 XB1.2.1 0x8224CA58 PC1.2 0x00501530 PC1.1 0x004F8260 PC1.0 0x004F8750 XB1.0 ?.
bool Script::ToggleFlyCam(SCRIPT_FUNCTION_ARGS)
{
    pPlayer->ToggleFlyCam();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005013F0 XB1.2.1 0x8224CBF0 PC1.2 0x00501540 PC1.1 0x004F82F0 PC1.0 0x004F87E0 XB1.0 ?.
bool Script::ToggleHighProcess(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.bProcessHigh = !g_processManager.bProcessHigh;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Processing for actors in high is  %s", g_processManager.bProcessHigh ? "On" : "Off");
    if (!g_processManager.bProcessHigh)
        g_processManager.TurnOffMovementinHigh();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501440 XB1.2.1 0x8224CC80 PC1.2 0x00501590 PC1.1 0x004F8340 PC1.0 0x004F8830 XB1.0 ?.
bool Script::ToggleLowProcess(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.bProcessLow = !g_processManager.bProcessLow;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Processing for actors in Low is  %s", g_processManager.bProcessLow ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501480 XB1.2.1 0x8224CCF8 PC1.2 0x005015D0 PC1.1 0x004F8380 PC1.0 0x004F8870 XB1.0 ?.
bool Script::ToggleMiddleLowProcess(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.bProcessMLow = !g_processManager.bProcessMLow;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Processing for actors in Middle Low is  %s", g_processManager.bProcessMLow ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005014C0 XB1.2.1 0x8224CD70 PC1.2 0x00501610 PC1.1 0x004F83C0 PC1.0 0x004F88B0 XB1.0 ?.
bool Script::ToggleMiddleHighProcess(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.bProcessMHigh = !g_processManager.bProcessMHigh;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Processing for actors in Middle High is  %s", g_processManager.bProcessMHigh ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501500 XB1.2.1 0x8224CDE8 PC1.2 0x00501650 PC1.1 0x004F8400 PC1.0 0x004F88F0 XB1.0 ?.
bool Script::ToggleAISchedules(SCRIPT_FUNCTION_ARGS)
{
    g_processManager.bProcessSche = !g_processManager.bProcessSche;
    if (m_bSystemOutput)
        Interface::PrintLine("AI Processing of Actor's Editor Schedules is  %s", g_processManager.bProcessSche ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501650 XB1.2.1 0x8224D228 PC1.2 0x005017A0 PC1.1 0x004F8560 PC1.0 0x004F8A50 XB1.0 ?.
bool Script::TogglePathgridFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPathGrid::ToggleDrawnGrids();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501660 XB1.2.1 ? PC1.2 0x005017B0 PC1.1 0x004F8570 PC1.0 0x004F8A60 XB1.0 ?.
bool Script::TogglePathlinesFunction(SCRIPT_FUNCTION_ARGS)
{
    PathHigh::ToggleHighPathLines();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501670 XB1.2.1 0x8224D6F0 PC1.2 0x005017C0 PC1.1 0x004F8780 PC1.0 0x004F8C70 XB1.0 ?.
bool Script::GetActorValueFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex))
        return false;
    return GetActorValueConditionFunction(apRefObject, (void*)(uintptr_t)iActorValueIndex, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005019E0 XB1.2.1 0x8224DD78 PC1.2 0x00501B30 PC1.1 0x004F8AD0 PC1.0 0x004F8FC0 XB1.0 ?.
bool Script::GetFatiguePercentageFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetFatiguePercentageConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501A00 XB1.2.1 0x8224DD90 PC1.2 0x00501B50 PC1.1 0x004F8AF0 PC1.0 0x004F8FE0 XB1.0 ?.
bool Script::GetBaseActorValueFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex))
        return false;
    return GetBaseActorValueConditionFunction(apRefObject, (void*)(uintptr_t)iActorValueIndex, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501A60 XB1.2.1 ? PC1.2 0x00501BB0 PC1.1 0x004F8B50 PC1.0 0x004F9040 XB1.0 ?.
bool Script::ToggleGrassUpdateFunction(SCRIPT_FUNCTION_ARGS)
{
    bUpdateShaderGrass = !bUpdateShaderGrass;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501A80 XB1.2.1 0x8224F008 PC1.2 0x00501BD0 PC1.1 0x004F8FD0 PC1.0 0x004F94C0 XB1.0 ?.
bool Script::GetPosFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    return GetPosConditionFunction(apRefObject, (void*)(uintptr_t)(SInt32)cAxis, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501AE0 XB1.2.1 0x8224F8D8 PC1.2 0x00501C30 PC1.1 0x004F9520 PC1.0 0x004F9A10 XB1.0 ?.
bool Script::GetStartingPosFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    return GetStartingPosConditionFunction(apRefObject, (void*)(uintptr_t)(SInt32)cAxis, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501B40 XB1.2.1 0x8224F958 PC1.2 0x00501C90 PC1.1 0x004F9580 PC1.0 0x004F9A70 XB1.0 ?.
bool Script::GetAngleFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    return GetAngleConditionFunction(apRefObject, (void*)(uintptr_t)(SInt32)cAxis, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501BA0 XB1.2.1 0x8224F9D8 PC1.2 0x00501CF0 PC1.1 0x004F95E0 PC1.0 0x004F9AD0 XB1.0 ?.
bool Script::GetStartingAngleFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    return GetStartingAngleConditionFunction(apRefObject, (void*)(uintptr_t)(SInt32)cAxis, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501C00 XB1.2.1 0x8224FDB0 PC1.2 0x00501D50 PC1.1 0x004F98B0 PC1.0 0x004F9DA0 XB1.0 ?.
bool Script::GetCurrentTimeFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetCurrentTimeConditionFunction(0, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501C20 XB1.2.1 0x8224FDC8 PC1.2 0x00501D70 PC1.1 0x004F98D0 PC1.0 0x004F9DC0 XB1.0 ?.
bool Script::GetSecondsPassedFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetSecondsPassedConditionFunction(0, apScript, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501E20 XB1.2.1 0x82250AB0 PC1.2 0x00501F70 PC1.1 0x004F9AB0 PC1.0 0x004F9FA0 XB1.0 ?.
bool Script::GetScaleFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetScaleConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502630 XB1.2.1 0x82255188 PC1.2 0x00502780 PC1.1 0x004FB2D0 PC1.0 0x004FB7C0 XB1.0 ?.
bool Script::GetDisease(SCRIPT_FUNCTION_ARGS)
{
    return GetDiseaseConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502650 XB1.2.1 0x822551D8 PC1.2 0x005027A0 PC1.1 0x004FB2F0 PC1.0 0x004FB7E0 XB1.0 ?.
bool Script::GetVampire(SCRIPT_FUNCTION_ARGS)
{
    return GetVampireConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502670 XB1.2.1 0x822551F0 PC1.2 0x005027C0 PC1.1 0x004FB310 PC1.0 0x004FB800 XB1.0 ?.
bool Script::GetClothingValue(SCRIPT_FUNCTION_ARGS)
{
    return GetClothingValueConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502690 XB1.2.1 0x82255208 PC1.2 0x005027E0 PC1.1 0x004FB330 PC1.0 0x004FB820 XB1.0 ?.
bool Script::SameFaction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTargActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    return SameFactionConditionFunction(apRefObject, pTargActor, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005026F0 XB1.2.1 0x82255288 PC1.2 0x00502840 PC1.1 0x004FB390 PC1.0 0x004FB880 XB1.0 ?.
bool Script::SameRace(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTargActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    return SameRaceConditionFunction(apRefObject, pTargActor, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502750 XB1.2.1 0x82255308 PC1.2 0x005028A0 PC1.1 0x004FB3F0 PC1.0 0x004FB8E0 XB1.0 ?.
bool Script::SameSex(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTargActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    return SameSexConditionFunction(apRefObject, pTargActor, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502870 XB1.2.1 0x82255450 PC1.2 0x005029C0 PC1.1 0x004FB510 PC1.0 0x004FBA00 XB1.0 ?.
bool Script::GetDead(SCRIPT_FUNCTION_ARGS)
{
    return GetDeadConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502890 XB1.2.1 0x82255468 PC1.2 0x005029E0 PC1.1 0x004FB530 PC1.0 0x004FBA20 XB1.0 ?.
bool Script::GetItemCount(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pObject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pObject))
        return false;
    return GetItemCountConditionFunction(apRefObject, pObject, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502960 XB1.2.1 0x82255780 PC1.2 0x00502AB0 PC1.1 0x004FB730 PC1.0 0x004FBC20 XB1.0 ?.
bool Script::GetEquippedFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject*pObject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pObject))
        return false;
    return GetEquippedConditionFunction(apRefObject, pObject, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005029C0 XB1.2.1 0x82255800 PC1.2 0x00502B10 PC1.1 0x004FB790 PC1.0 0x004FBC80 XB1.0 ?.
bool Script::GetGold(SCRIPT_FUNCTION_ARGS)
{
    return GetGoldConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005029E0 XB1.2.1 0x82255818 PC1.2 0x00502B30 PC1.1 0x004FB7B0 PC1.0 0x004FBCA0 XB1.0 ?.
bool Script::GetSleeping(SCRIPT_FUNCTION_ARGS)
{
    return GetSleepingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502A00 XB1.2.1 0x82255830 PC1.2 0x00502B50 PC1.1 0x004FB7D0 PC1.0 0x004FBCC0 XB1.0 ?.
bool Script::GetSitting(SCRIPT_FUNCTION_ARGS)
{
    return GetSittingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502A20 XB1.2.1 0x82255848 PC1.2 0x00502B70 PC1.1 0x004FB7F0 PC1.0 0x004FBCE0 XB1.0 ?.
bool Script::GetFurnitureMarkerID(SCRIPT_FUNCTION_ARGS)
{
    return GetFurnitureMarkerIDConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502A40 XB1.2.1 0x82255860 PC1.2 0x00502B90 PC1.1 0x004FB810 PC1.0 0x004FBD00 XB1.0 ?.
bool Script::IsCurrentFurnitureRef(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pref = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pref))
        return false;
    return IsCurrentFurnitureRefConditionFunction(apRefObject, pref, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502AA0 XB1.2.1 0x822558E0 PC1.2 0x00502BF0 PC1.1 0x004FB870 PC1.0 0x004FBD60 XB1.0 ?.
bool Script::IsCurrentFurnitureObj(SCRIPT_FUNCTION_ARGS)
{
    TESFurniture* pfurniture = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfurniture))
        return false;
    return IsCurrentFurnitureObjConditionFunction(apRefObject, pfurniture, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502B80 XB1.2.1 0x82255A00 PC1.2 0x00502CD0 PC1.1 0x004FB950 PC1.0 0x004FBE40 XB1.0 ?.
bool Script::GetQuestRunning(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    return GetQuestRunningConditionFunction(apRefObject, pQuest, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502BE0 XB1.2.1 0x82255A80 PC1.2 0x00502D30 PC1.1 0x004FB9B0 PC1.0 0x004FBEA0 XB1.0 ?.
bool Script::GetStage(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    return GetStageConditionFunction(apRefObject, pQuest, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502E90 XB1.2.1 0x82255EA0 PC1.2 0x00502FE0 PC1.1 0x004FBC60 PC1.0 0x004FC150 XB1.0 ?.
bool Script::GetAlarmed(SCRIPT_FUNCTION_ARGS)
{
    return GetAlarmedConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502EB0 XB1.2.1 0x82255EB8 PC1.2 0x00503000 PC1.1 0x004FBC80 PC1.0 0x004FC170 XB1.0 ?.
bool Script::GetIsPleasant(SCRIPT_FUNCTION_ARGS)
{
    return GetIsPleasantConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502ED0 XB1.2.1 0x82255ED0 PC1.2 0x00503020 PC1.1 0x004FBCA0 PC1.0 0x004FC190 XB1.0 ?.
bool Script::GetIsCloudy(SCRIPT_FUNCTION_ARGS)
{
    return GetIsCloudyConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502EF0 XB1.2.1 0x82255EE8 PC1.2 0x00503040 PC1.1 0x004FBCC0 PC1.0 0x004FC1B0 XB1.0 ?.
bool Script::GetIsRaining(SCRIPT_FUNCTION_ARGS)
{
    return GetIsRainingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502F10 XB1.2.1 0x82255F00 PC1.2 0x00503060 PC1.1 0x004FBCE0 PC1.0 0x004FC1D0 XB1.0 ?.
bool Script::GetIsSnowing(SCRIPT_FUNCTION_ARGS)
{
    return GetIsSnowingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502F30 XB1.2.1 0x82255F18 PC1.2 0x00503080 PC1.1 0x004FBD00 PC1.0 0x004FC1F0 XB1.0 ?.
bool Script::GetWindSpeedFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetWindSpeedConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502F50 XB1.2.1 0x82255F30 PC1.2 0x005030A0 PC1.1 0x004FBD20 PC1.0 0x004FC210 XB1.0 ?.
bool Script::GetWeatherPercentFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetWeatherPercentConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502F70 XB1.2.1 0x82255F90 PC1.2 0x005030C0 PC1.1 0x004FBD40 PC1.0 0x004FC230 XB1.0 ?.
bool Script::GetIsCurrentWeatherFunction(SCRIPT_FUNCTION_ARGS)
{
    TESWeather*pWeather = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pWeather))
        return false;
    return GetIsCurrentWeatherConditionFunction(apRefObject, pWeather, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502FD0 XB1.2.1 0x82256010 PC1.2 0x00503120 PC1.1 0x004FBDA0 PC1.0 0x004FC290 XB1.0 ?.
bool Script::GetAttacked(SCRIPT_FUNCTION_ARGS)
{
    return GetAttackedConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502FF0 XB1.2.1 0x82256028 PC1.2 0x00503140 PC1.1 0x004FBDC0 PC1.0 0x004FC2B0 XB1.0 ?.
bool Script::GetIsCreature(SCRIPT_FUNCTION_ARGS)
{
    return GetIsCreatureConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503070 XB1.2.1 0x822560C0 PC1.2 0x005031C0 PC1.1 0x004FBE40 PC1.0 0x004FC330 XB1.0 ?.
bool Script::GetInCell(SCRIPT_FUNCTION_ARGS)
{
    TESObjectCELL* pcell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell))
        return false;
    return GetInCellConditionFunction(apRefObject, pcell, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503140 XB1.2.1 0x822561D0 PC1.2 0x00503290 PC1.1 0x004FBF10 PC1.0 0x004FC400 XB1.0 ?.
bool Script::GetInWorldspace(SCRIPT_FUNCTION_ARGS)
{
    TESWorldSpace* pworld = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pworld))
        return false;
    return GetInWorldspaceConditionFunction(apRefObject, pworld, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503210 XB1.2.1 0x82256328 PC1.2 0x00503360 PC1.1 0x004FBFE0 PC1.0 0x004FC4D0 XB1.0 ?.
bool Script::GetInSameCell(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* ptargetref = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ptargetref))
        return false;
    return GetInSameCellConditionFunction(apRefObject, ptargetref, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503270 XB1.2.1 0x822563A8 PC1.2 0x005033C0 PC1.1 0x004FC040 PC1.0 0x004FC530 XB1.0 ?.
bool Script::GetIsClass(SCRIPT_FUNCTION_ARGS)
{
    TESClass* pclass = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pclass))
        return false;
    return GetIsClassConditionFunction(apRefObject, pclass, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503330 XB1.2.1 0x822564B0 PC1.2 0x00503480 PC1.1 0x004FC110 PC1.0 0x004FC600 XB1.0 ?.
bool Script::GetIsRace(SCRIPT_FUNCTION_ARGS)
{
    TESRace* prace = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &prace))
        return false;
    return GetIsRaceConditionFunction(apRefObject, prace, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005033F0 XB1.2.1 0x822565A8 PC1.2 0x00503540 PC1.1 0x004FC1D0 PC1.0 0x004FC6C0 XB1.0 ?.
bool Script::GetIsPlayableRace(SCRIPT_FUNCTION_ARGS)
{
    return GetIsPlayableRaceConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503410 XB1.2.1 0x822565C0 PC1.2 0x00503560 PC1.1 0x004FC1F0 PC1.0 0x004FC6E0 XB1.0 ?.
bool Script::GetInFaction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    return GetInFactionConditionFunction(apRefObject, pfaction, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005035F0 XB1.2.1 0x82256878 PC1.2 0x00503740 PC1.1 0x004FC3D0 PC1.0 0x004FC8C0 XB1.0 ?.
bool Script::GetIsID(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pobject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pobject))
        return false;
    return GetIsIDConditionFunction(apRefObject, pobject, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503650 XB1.2.1 0x822568F8 PC1.2 0x005037A0 PC1.1 0x004FC430 PC1.0 0x004FC920 XB1.0 ?.
bool Script::GetIsUsedItem(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pobject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pobject))
        return false;
    return GetIsUsedItemConditionFunction(apRefObject, pobject, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00503710 XB1.2.1 0x822569F0 PC1.2 0x00503860 PC1.1 0x004FC4F0 PC1.0 0x004FC9E0 XB1.0 ?.
bool Script::GetUsedItemLevelFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetUsedItemLevelConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00503730 XB1.2.1 0x82256A50 PC1.2 0x00503880 PC1.1 0x004FC510 PC1.0 0x004FCA00 XB1.0 ?.
bool Script::GetUsedItemActivateFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetUsedItemActivateConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503750 XB1.2.1 0x82256A68 PC1.2 0x005038A0 PC1.1 0x004FC530 PC1.0 0x004FCA20 XB1.0 ?.
bool Script::GetIsRef(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pobjRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pobjRef))
        return false;
    return GetIsRefConditionFunction(apRefObject, pobjRef, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005037B0 XB1.2.1 0x82256AE8 PC1.2 0x00503900 PC1.1 0x004FC590 PC1.0 0x004FCA80 XB1.0 ?.
bool Script::GetFactionRank(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    return GetFactionRankConditionFunction(apRefObject, pfaction, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503930 XB1.2.1 0x82257070 PC1.2 0x00503A80 PC1.1 0x004FC710 PC1.0 0x004FCC00 XB1.0 ?.
bool Script::GetGlobalValue(SCRIPT_FUNCTION_ARGS)
{
    TESGlobal* pglobal = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pglobal))
        return false;
    return GetGlobalValueConditionFunction(apRefObject, pglobal, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005039F0 XB1.2.1 0x82257170 PC1.2 0x00503B40 PC1.1 0x004FC7D0 PC1.0 0x004FCCC0 XB1.0 ?.
bool Script::GetRandomPercent(SCRIPT_FUNCTION_ARGS)
{
    return GetRandomPercentConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00503A10 XB1.2.1 0x82257188 PC1.2 0x00503B60 PC1.1 0x004FC7F0 PC1.0 0x004FCCE0 XB1.0 ?.
bool Script::GetLevel(SCRIPT_FUNCTION_ARGS)
{
    return GetLevelConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00503A30 XB1.2.1 0x822571A0 PC1.2 0x00503B80 PC1.1 0x004FC810 PC1.0 0x004FCD00 XB1.0 ?.
bool Script::GetArmorRating(SCRIPT_FUNCTION_ARGS)
{
    return GetArmorRatingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503B00 XB1.2.1 0x822572A0 PC1.2 0x00503C50 PC1.1 0x004FC8E0 PC1.0 0x004FCDD0 XB1.0 ?.
bool Script::GetDeadCount(SCRIPT_FUNCTION_ARGS)
{
    TESActorBase* pactorbase = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactorbase))
        return false;
    return GetDeadCountConditionFunction(apRefObject, pactorbase, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504800 XB1.2.1 0x822596B8 PC1.2 0x00504950 PC1.1 0x004FDC10 PC1.0 0x004FE100 XB1.0 ?.
bool Script::GetPlayerControlsDisabledFunction(SCRIPT_FUNCTION_ARGS)
{
    GetPlayerControlsDisabledConditionFunction(0, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005051D0 XB1.2.1 0x8225B690 PC1.2 0x00505320 PC1.1 0x004FE800 PC1.0 0x004FECF0 XB1.0 ?.
bool Script::GetDayOfWeekFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetDayOfWeekConditionFunction(0, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005051F0 XB1.2.1 0x8225B6A8 PC1.2 0x00505340 PC1.1 0x004FE820 PC1.0 0x004FED10 XB1.0 ?.
bool Script::IsPCInJailFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsPCInJailConditionFunction(0, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505210 XB1.2.1 0x8225B6C0 PC1.2 0x00505360 PC1.1 0x004FE840 PC1.0 0x004FED30 XB1.0 ?.
bool Script::IsPCSleepingFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsPCSleepingConditionFunction(0, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505230 XB1.2.1 0x8225B788 PC1.2 0x00505380 PC1.1 0x004FE8E0 PC1.0 0x004FEDD0 XB1.0 ?.
bool Script::IsPCAMurdererFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsPCAMurdererConditionFunction(0, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505350 XB1.2.1 0x8225BB60 PC1.2 0x005054A0 PC1.1 0x004FEA90 PC1.0 0x004FEF80 XB1.0 ?.
bool Script::GetDetectionLevelFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    return GetDetectionLevelConditionFunction(apRefObject, pTarget, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505460 XB1.2.1 0x8225C090 PC1.2 0x005055B0 PC1.1 0x004FEEB0 PC1.0 0x004FF3A0 XB1.0 ?.
bool Script::GetAmountStolenSoldFunction(SCRIPT_FUNCTION_ARGS)
{
    GetAmountStolenSoldConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505480 XB1.2.1 0x8225C868 PC1.2 0x005055D0 PC1.1 0x004FEF30 PC1.0 0x004FF420 XB1.0 ?.
bool Script::GetPCExpelledFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    GetPCExpelledConditionFunction(apRefObject, pfaction, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505660 XB1.2.1 0x8225D030 PC1.2 0x005057B0 PC1.1 0x004FF560 PC1.0 0x004FFA50 XB1.0 ?.
bool Script::GetDestroyedFunction(SCRIPT_FUNCTION_ARGS)
{
    GetDestroyedConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505710 XB1.2.1 0x8225D820 PC1.2 0x00505860 PC1.1 0x004FFAD0 PC1.0 0x004FFFC0 XB1.0 ?.
bool Script::HasMagicEffectFunction(SCRIPT_FUNCTION_ARGS)
{
    EffectSetting*peffectSetting = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &peffectSetting))
        return false;
    return HasMagicEffectConditionFunction(apRefObject, peffectSetting, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505770 XB1.2.1 0x8225D8A0 PC1.2 0x005058C0 PC1.1 0x004FFB30 PC1.0 0x00500020 XB1.0 ?.
bool Script::IsSpellTargetFunction(SCRIPT_FUNCTION_ARGS)
{
    MagicItem*pmagicItem = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pmagicItem))
        return false;
    return IsSpellTargetConditionFunction(apRefObject, pmagicItem, 0, afReturnValue);
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x005058D0 XB1.2.1 0x8225DD80 PC1.2 0x00505A20 PC1.1 0x004FFE80 PC1.0 0x00500370 XB1.0 ?.
bool Script::GetIsPlayerBirthsignFunction(SCRIPT_FUNCTION_ARGS)
{
    BirthSign*psign = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &psign))
        return false;
    return GetIsPlayerBirthsignConditionFunction(apRefObject, psign, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505930 XB1.2.1 0x8225DE00 PC1.2 0x00505A80 PC1.1 0x004FFEE0 PC1.0 0x005003D0 XB1.0 ?.
bool Script::GetPersuasionNumberFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetPersuasionNumberConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505950 XB1.2.1 0x8225DE60 PC1.2 0x00505AA0 PC1.1 0x004FFF00 PC1.0 0x005003F0 XB1.0 ?.
bool Script::GetTotalPersuasionNumberFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetTotalPersuasionNumberConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00505970 XB1.2.1 0x8225DFD0 PC1.2 0x00505AC0 PC1.1 0x004FFFD0 PC1.0 0x005004C0 XB1.0 ?.
bool Script::HasVampireFedFunction(SCRIPT_FUNCTION_ARGS)
{
    return HasVampireFedConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505990 XB1.2.1 0x8225DFE8 PC1.2 0x00505AE0 PC1.1 0x004FFFF0 PC1.0 0x005004E0 XB1.0 ?.
bool Script::GetIsClassDefaultFunction(SCRIPT_FUNCTION_ARGS)
{
    TESClass*pclass = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pclass))
        return false;
    return GetIsClassDefaultConditionFunction(apRefObject, pclass, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005059F0 XB1.2.1 0x8225E068 PC1.2 0x00505B40 PC1.1 0x00500050 PC1.0 0x00500540 XB1.0 ?.
bool Script::GetIsMyClassDefaultFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetIsMyClassDefaultConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505A10 XB1.2.1 0x8225E080 PC1.2 0x00505B60 PC1.1 0x00500070 PC1.0 0x00500560 XB1.0 ?.
bool Script::GetGhostFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetGhostConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505B50 XB1.2.1 0x8225E8B0 PC1.2 0x00505CA0 PC1.1 0x00500260 PC1.0 0x00500750 XB1.0 ?.
bool Script::GetUnconsciousFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetUnconsciousConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505C00 XB1.2.1 0x8225E9B8 PC1.2 0x00505D50 PC1.1 0x00500310 PC1.0 0x00500800 XB1.0 ?.
bool Script::GetRestrainedFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetRestrainedConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505C20 XB1.2.1 0x8225EE10 PC1.2 0x00505D70 PC1.1 0x00500630 PC1.0 0x00500B20 XB1.0 ?.
bool Script::GetFameFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetFameConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505C40 XB1.2.1 0x8225EFC8 PC1.2 0x00505D90 PC1.1 0x00500760 PC1.0 0x00500C50 XB1.0 ?.
bool Script::GetInfamyFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetInfamyConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505C60 XB1.2.1 0x8225EFE0 PC1.2 0x00505DB0 PC1.1 0x00500780 PC1.0 0x00500C70 XB1.0 ?.
bool Script::GetOffersServiceNowFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetOffersServiceConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505D10 XB1.2.1 0x8225F1E8 PC1.2 0x00505E60 PC1.1 0x005008F0 PC1.0 0x00500DE0 XB1.0 ?.
bool Script::GetBarterGoldFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetBarterGoldConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505D30 XB1.2.1 0x8225F720 PC1.2 0x00505E80 PC1.1 0x00500C30 PC1.0 0x00501120 XB1.0 ?.
bool Script::IsXBoxFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsXboxConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00505D50 XB1.2.1 0x8225F770 PC1.2 0x00505EA0 PC1.1 0x00500C50 PC1.0 0x00501140 XB1.0 ?.
bool Script::GetInvestmentGoldFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetInvestmentGoldConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505D70 XB1.2.1 0x8225F788 PC1.2 0x00505EC0 PC1.1 0x00500C70 PC1.0 0x00501160 XB1.0 ?.
bool Script::IsActorUsingATorchFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsActorUsingATorchConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505D90 XB1.2.1 0x8225F7A0 PC1.2 0x00505EE0 PC1.1 0x00500C90 PC1.0 0x00501180 XB1.0 ?.
bool Script::IsTimePassingFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsTimePassingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505EE0 XB1.2.1 0x822601D0 PC1.2 0x00506030 PC1.1 0x005013A0 PC1.0 0x00501890 XB1.0 ?.
bool Script::IsHorseStolenFunction(SCRIPT_FUNCTION_ARGS)
{
    IsHorseStolenConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505F00 XB1.2.1 0x82260208 PC1.2 0x00506050 PC1.1 0x005013C0 PC1.0 0x005018B0 XB1.0 ?.
bool Script::GetPlayerHasLastRiddenHorseFunction(SCRIPT_FUNCTION_ARGS)
{
    GetPlayerHasLastRiddenHorseConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505F20 XB1.2.1 0x822603C0 PC1.2 0x00506070 PC1.1 0x005013E0 PC1.0 0x005018D0 XB1.0 ?.
bool Script::IsSneakingFunction(SCRIPT_FUNCTION_ARGS)
{
    IsSneakingConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505F40 XB1.2.1 0x822603F8 PC1.2 0x00506090 PC1.1 0x00501400 PC1.0 0x005018F0 XB1.0 ?.
bool Script::IsRunningFunction(SCRIPT_FUNCTION_ARGS)
{
    IsRunningConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505F60 XB1.2.1 0x82260430 PC1.2 0x005060B0 PC1.1 0x00501420 PC1.0 0x00501910 XB1.0 ?.
bool Script::GetFriendHitFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor*pactor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pactor))
        return false;
    GetFriendHitConditionFunction(apRefObject, pactor, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505FC0 XB1.2.1 0x822604B8 PC1.2 0x00506110 PC1.1 0x00501480 PC1.0 0x00501970 XB1.0 ?.
bool Script::IsInCombatFunction(SCRIPT_FUNCTION_ARGS)
{
    IsInCombatConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005062F0 XB1.2.1 0x822610F0 PC1.2 0x00506440 PC1.1 0x005018F0 PC1.0 0x00501DE0 XB1.0 ?.
bool Script::IsInInteriorFunction(SCRIPT_FUNCTION_ARGS)
{
    IsInInteriorConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506370 XB1.2.1 0x82261258 PC1.2 0x005064C0 PC1.1 0x005019E0 PC1.0 0x00501ED0 XB1.0 ?.
bool Script::IsActorEvilFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsActorEvilConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506390 XB1.2.1 0x82261270 PC1.2 0x005064E0 PC1.1 0x00501A00 PC1.0 0x00501EF0 XB1.0 ?.
bool Script::IsActorVictimFunction(SCRIPT_FUNCTION_ARGS)
{
    return IsActorVictimConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005063B0 XB1.2.1 0x82261288 PC1.2 0x00506500 PC1.1 0x00501A20 PC1.0 0x00501F10 XB1.0 ?.
bool Script::GetIdleDoneOnceFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetIdleDoneOnceConditionFunction(apRefObject, 0, 0, afReturnValue);
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506DC0 XB1.2.1 0x822635C0 PC1.2 0x00506F10 PC1.1 - PC1.0 - XB1.0 -.
bool Script::GetPlayerInSEFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetPlayerInSEWorldConditionFunction(apRefObject, 0, 0, afReturnValue);
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507620 XB1.2.1 0x82248D28 PC1.2 0x00507770 PC1.1 - PC1.0 - XB1.0 -.
bool Script::ClearOwnershipFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        apRefObject->GetExtra()->RemoveOwnership();
        apRefObject->AddChange(0x80);
    }
    return true;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005077E0 XB1.2.1 0x822496C0 PC1.2 0x00507930 PC1.1 0x004F71B0 PC1.0 0x004F76A0 XB1.0 ?.
bool Script::QuitGame(SCRIPT_FUNCTION_ARGS)
{
    Interface::PrintLine("Bye.");
    appMain->bQuitGame = 1;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502270 XB1.2.1 0x822530D0 PC1.2 0x005023C0 PC1.1 0x004FA620 PC1.0 0x004FAB10 XB1.0 ?.
bool Script::MenuModeFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iMenuModeType = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iMenuModeType))
        return false;
    return GetMenuModeConditionFunction(0, (void*)(uintptr_t)iMenuModeType, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502370 XB1.2.1 0x82253408 PC1.2 0x005024C0 PC1.1 0x004FA930 PC1.0 0x004FAE20 XB1.0 ?.
bool Script::GetDisabledFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetDisabledConditionFunction(apRefObject, apScriptLocals, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00502390 XB1.2.1 0x82253420 PC1.2 0x005024E0 PC1.1 0x004FA950 PC1.0 0x004FAE40 XB1.0 ?.
bool Script::GetLockedFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetLockedConditionFunction(apRefObject, apScriptLocals, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005023B0 XB1.2.1 0x82253438 PC1.2 0x00502500 PC1.1 0x004FA970 PC1.0 0x004FAE60 XB1.0 ?.
bool Script::GetLockLevelFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetLockLevelConditionFunction(apRefObject, apScriptLocals, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005027B0 XB1.2.1 0x82255388 PC1.2 0x00502900 PC1.1 0x004FB450 PC1.0 0x004FB940 XB1.0 ?.
bool Script::SameFactionAsPC(SCRIPT_FUNCTION_ARGS)
{
    PlayerCharacter* player = pPlayer;
    return SameFactionConditionFunction(apRefObject, player, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005027D0 XB1.2.1 0x822553A0 PC1.2 0x00502920 PC1.1 0x004FB470 PC1.0 0x004FB960 XB1.0 ?.
bool Script::SameRaceAsPC(SCRIPT_FUNCTION_ARGS)
{
    PlayerCharacter* player = pPlayer;
    return SameRaceConditionFunction(apRefObject, player, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005027F0 XB1.2.1 0x822553B8 PC1.2 0x00502940 PC1.1 0x004FB490 PC1.0 0x004FB980 XB1.0 ?.
bool Script::SameSexAsPC(SCRIPT_FUNCTION_ARGS)
{
    PlayerCharacter* player = pPlayer;
    return SameSexConditionFunction(apRefObject, player, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502C40 XB1.2.1 0x82255B00 PC1.2 0x00502D90 PC1.1 0x004FBA10 PC1.0 0x004FBF00 XB1.0 ?.
bool Script::GetStageDone(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    SInt32 iIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest, &iIndex))
        return false;
    return GetStageDoneConditionFunction(apRefObject, pQuest, (void*)(uintptr_t)iIndex, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502E20 XB1.2.1 0x82255E10 PC1.2 0x00502F70 PC1.1 0x004FBBF0 PC1.0 0x004FC0E0 XB1.0 ?.
bool Script::GetFactionRankDifference(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    Actor* pactor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &pactor))
        return false;
    return GetFactionRankDifferenceConditionFunction(apRefObject, pfaction, pactor, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005030D0 XB1.2.1 0x82256140 PC1.2 0x00503220 PC1.1 0x004FBEA0 PC1.0 0x004FC390 XB1.0 ?.
bool Script::GetInCellParam(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pref = 0;
    TESObjectCELL* pcell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell, &pref))
        return false;
    return GetInCellConditionFunction(apRefObject, pcell, pref, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503390 XB1.2.1 0x82256530 PC1.2 0x005034E0 PC1.1 0x004FC170 PC1.0 0x004FC660 XB1.0 ?.
bool Script::GetIsSex(SCRIPT_FUNCTION_ARGS)
{
    SEX esex;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &esex))
        return false;
    return GetIsSexConditionFunction(apRefObject, (void*)esex, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503470 XB1.2.1 0x82256640 PC1.2 0x005035C0 PC1.1 0x004FC250 PC1.0 0x004FC740 XB1.0 ?.
bool Script::GetPCIsClass(SCRIPT_FUNCTION_ARGS)
{
    TESClass* pclass = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pclass))
        return false;
    return GetIsClassConditionFunction(pPlayer, pclass, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005034D0 XB1.2.1 0x822566D0 PC1.2 0x00503620 PC1.1 0x004FC2B0 PC1.0 0x004FC7A0 XB1.0 ?.
bool Script::GetPCIsRace(SCRIPT_FUNCTION_ARGS)
{
    TESRace* prace = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &prace))
        return false;
    return GetIsRaceConditionFunction(pPlayer, prace, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503530 XB1.2.1 0x82256760 PC1.2 0x00503680 PC1.1 0x004FC310 PC1.0 0x004FC800 XB1.0 ?.
bool Script::GetPCIsSex(SCRIPT_FUNCTION_ARGS)
{
    SEX esex;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &esex))
        return false;
    return GetIsSexConditionFunction(pPlayer, (void*)esex, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503590 XB1.2.1 0x822567E8 PC1.2 0x005036E0 PC1.1 0x004FC370 PC1.0 0x004FC860 XB1.0 ?.
bool Script::GetPCInFaction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    return GetInFactionConditionFunction(pPlayer, pfaction, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005036B0 XB1.2.1 0x82256978 PC1.2 0x00503800 PC1.1 0x004FC490 PC1.0 0x004FC980 XB1.0 ?.
bool Script::GetIsUsedItemType(SCRIPT_FUNCTION_ARGS)
{
    UInt8 formtype;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &formtype))
        return false;
    return GetIsUsedItemTypeConditionFunction(apRefObject, (void*)formtype, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504890 XB1.2.1 0x82259920 PC1.2 0x005049E0 PC1.1 0x004FDCA0 PC1.0 0x004FE190 XB1.0 ?.
bool Script::IsWeaponOutFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsWeaponOutConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005048B0 XB1.2.1 0x82259948 PC1.2 0x00504A00 PC1.1 0x004FDCC0 PC1.0 0x004FE1B0 XB1.0 ?.
bool Script::IsTorchOutFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsTorchOutConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005048D0 XB1.2.1 0x82259970 PC1.2 0x00504A20 PC1.1 0x004FDCE0 PC1.0 0x004FE1D0 XB1.0 ?.
bool Script::IsShieldOutFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsShieldOutConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x005048F0 XB1.2.1 0x82259998 PC1.2 0x00504A40 PC1.1 0x004FDD00 PC1.0 0x004FE1F0 XB1.0 ?.
bool Script::IsYieldingFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsYieldingConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504910 XB1.2.1 0x822599C0 PC1.2 0x00504A60 PC1.1 0x004FDD20 PC1.0 0x004FE210 XB1.0 ?.
bool Script::IsFacingUpFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsFacingUpConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504930 XB1.2.1 0x822599E8 PC1.2 0x00504A80 PC1.1 0x004FDD40 PC1.0 0x004FE230 XB1.0 ?.
bool Script::IsLeftUpFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsLeftUpConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504950 XB1.2.1 0x82259A10 PC1.2 0x00504AA0 PC1.1 0x004FDD60 PC1.0 0x004FE250 XB1.0 ?.
bool Script::GetKnockedStateFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return GetKnockedStateConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504970 XB1.2.1 0x82259A38 PC1.2 0x00504AC0 PC1.1 0x004FDD80 PC1.0 0x004FE270 XB1.0 ?.
bool Script::GetWeaponAnimTypeFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return GetWeaponAnimTypeConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00504990 XB1.2.1 0x82259A60 PC1.2 0x00504AE0 PC1.1 0x004FDDA0 PC1.0 0x004FE290 XB1.0 ?.
bool Script::GetWeaponSkillTypeFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return GetWeaponSkillTypeConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005049D0 XB1.2.1 0x82259AB0 PC1.2 0x00504B20 PC1.1 0x004FDDE0 PC1.0 0x004FE2D0 XB1.0 ?.
bool Script::IsWaitingFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsWaitingConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005049F0 XB1.2.1 0x82259AD8 PC1.2 0x00504B40 PC1.1 0x004FDE00 PC1.0 0x004FE2F0 XB1.0 ?.
bool Script::IsIdlePlayingFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsIdlePlayingConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504CE0 XB1.2.1 ? PC1.2 0x00504E30 PC1.1 0x004FE100 PC1.0 0x004FE5F0 XB1.0 ?.
bool Script::GetCrimeGold(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    return GetCrimeGoldConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504E10 XB1.2.1 ? PC1.2 0x00504F60 PC1.1 0x004FE360 PC1.0 0x004FE850 XB1.0 ?.
bool Script::IsGuard(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    return IsGuardConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504E30 XB1.2.1 ? PC1.2 0x00504F80 PC1.1 0x004FE400 PC1.0 0x004FE8F0 XB1.0 ?.
bool Script::GetCanPayCrimeGold(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    return CanPayCrimeGoldConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504E50 XB1.2.1 ? PC1.2 0x00504FA0 PC1.1 0x004FE420 PC1.0 0x004FE910 XB1.0 ?.
bool Script::IsTalkingFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    return IsTalkingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504E70 XB1.2.1 ? PC1.2 0x00504FC0 PC1.1 0x004FE440 PC1.0 0x004FE930 XB1.0 ?.
bool Script::GetWalkSpeedFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    return GetWalkSpeedConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504EB0 XB1.2.1 0x8225A9B8 PC1.2 0x00505000 PC1.1 0x004FE480 PC1.0 0x004FE970 XB1.0 ?.
bool Script::GetTrespassWarningLevelFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return GetTrespassWarningLevelConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504ED0 XB1.2.1 0x8225A9E0 PC1.2 0x00505020 PC1.1 0x004FE4A0 PC1.0 0x004FE990 XB1.0 ?.
bool Script::IsTrespassingFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsTrespassingConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504EF0 XB1.2.1 0x8225AA08 PC1.2 0x00505040 PC1.1 0x004FE4C0 PC1.0 0x004FE9B0 XB1.0 ?.
bool Script::IsInMyOwnedCellFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsInMyOwnedCellConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504F10 XB1.2.1 0x8225AA30 PC1.2 0x00505060 PC1.1 0x004FE4E0 PC1.0 0x004FE9D0 XB1.0 ?.
bool Script::IsContinuingPackagePCNearFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return IsContinuingPackagePCNearConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504F30 XB1.2.1 0x8225AD38 PC1.2 0x00505080 PC1.1 0x004FE560 PC1.0 0x004FEA50 XB1.0 ?.
bool Script::CanHaveFlamesFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return CanHaveFlamesConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504F50 XB1.2.1 0x8225AD60 PC1.2 0x005050A0 PC1.1 0x004FE580 PC1.0 0x004FEA70 XB1.0 ?.
bool Script::HasFlamesFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return HasFlamesConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505090 XB1.2.1 0x8225AF58 PC1.2 0x005051E0 PC1.1 0x004FE6C0 PC1.0 0x004FEBB0 XB1.0 ?.
bool Script::GetOpenStateFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        return GetOpenStateConditionFunction(apRefObject, 0, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005053B0 XB1.2.1 ? PC1.2 0x00505500 PC1.1 0x004FEAF0 PC1.0 0x004FEFE0 XB1.0 ?.
bool Script::IsSwimming(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    return IsSwimmingConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005056F0 XB1.2.1 0x8225D7E8 PC1.2 0x00505840 PC1.1 0x004FFAB0 PC1.0 0x004FFFA0 XB1.0 ?.
bool Script::AdvanceLevelFunction(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer)
        LevelUpMenu::Create();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505850 XB1.2.1 0x8225DCA0 PC1.2 0x005059A0 PC1.1 0x004FFE00 PC1.0 0x005002F0 XB1.0 ?.
bool Script::ShowRaceMenu(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer)
        Interface::CreateRaceSexMenu();
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00505870 XB1.2.1 0x8225DCD8 PC1.2 0x005059C0 PC1.1 0x004FFE20 PC1.0 0x00500310 XB1.0 ?.
bool Script::ShowBirthSignMenuFunction(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer)
        Interface::CreateBirthSignMenu();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505890 XB1.2.1 0x8225DD10 PC1.2 0x005059E0 PC1.1 0x004FFE40 PC1.0 0x00500330 XB1.0 ?.
bool Script::ShowSpellmakingMenu(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer)
        SpellMakingMenu::Create();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005058B0 XB1.2.1 0x8225DD48 PC1.2 0x00505A00 PC1.1 0x004FFE60 PC1.0 0x00500350 XB1.0 ?.
bool Script::ShowEnchantmentMenu(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer)
        EnchantmentMenu::Create();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505DD0 XB1.2.1 0x82260048 PC1.2 0x00505F20 PC1.1 0x00501290 PC1.0 0x00501780 XB1.0 ?.
bool Script::GetCellOwnershipFunction(SCRIPT_FUNCTION_ARGS)
{
    double* pResult = &afReturnValue;
    *pResult = 0.0;
    TESObjectCELL* pcell = 0;
    TESForm* powner = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell, &powner))
        return false;
    if (!powner)
        powner = pPlayer->GetObjectReference();
    GetCellOwnershipConditionFunction(apRefObject, pcell, powner, *pResult);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005062B0 XB1.2.1 0x82261080 PC1.2 0x00506400 PC1.1 0x005018B0 PC1.0 0x00501DA0 XB1.0 ?.
bool Script::EnableLinkedPathPointsFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        TESPathGrid::EnableLinkedPointsAll(apRefObject, true);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005062D0 XB1.2.1 0x822610B8 PC1.2 0x00506420 PC1.1 0x005018D0 PC1.0 0x00501DC0 XB1.0 ?.
bool Script::DisableLinkedPathPointsFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
        TESPathGrid::EnableLinkedPointsAll(apRefObject, false);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x005064A0 XB1.2.1 0x822614C8 PC1.2 0x005065F0 PC1.1 0x00501BD0 PC1.0 0x005020C0 XB1.0 ?.
bool Script::RefreshTopicListFunction(SCRIPT_FUNCTION_ARGS)
{
    DialogMenu::RefreshTopicList();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506AD0 XB1.2.1 0x82262F98 PC1.2 0x00506C20 PC1.1 0x00502EA0 PC1.0 0x00503390 XB1.0 ?.
bool Script::ClearAdaptedLight(SCRIPT_FUNCTION_ARGS)
{
    if (BSShaderManager::bHDR)
        ReleaseHDRLumTexture();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506AF0 XB1.2.1 0x82262FD0 PC1.2 0x00506C40 PC1.1 0x00502EC0 PC1.0 0x005033B0 XB1.0 ?.
bool Script::SendCrimeAlarmFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pSender = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSender))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pSender && pActor)
        pSender->TrespassAlarm(pActor, pActor->GetObjectReference(), -1);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506CC0 XB1.2.1 0x82263330 PC1.2 0x00506E10 PC1.1 0x005030F0 PC1.0 0x005035E0 XB1.0 ?.
bool Script::IsEssentialFunction(SCRIPT_FUNCTION_ARGS)
{
    IsEssentialConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("IsEssential >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506D00 XB1.2.1 0x82263398 PC1.2 0x00506E50 PC1.1 0x00503130 PC1.0 0x00503620 XB1.0 ?.
bool Script::IsActorFunction(SCRIPT_FUNCTION_ARGS)
{
    IsActorConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("IsActor >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506D40 XB1.2.1 0x82263428 PC1.2 0x00506E90 PC1.1 0x00503170 PC1.0 0x00503660 XB1.0 ?.
bool Script::IsPlayerMovingIntoNewSpaceFunction(SCRIPT_FUNCTION_ARGS)
{
    IsPlayerMovingIntoNewSpaceConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("Player is moving to new area >> %0.2f", afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506D80 XB1.2.1 0x822634A0 PC1.2 0x00506ED0 PC1.1 0x005031B0 PC1.0 0x005036A0 XB1.0 ?.
bool Script::GetTimeDeadFunction(SCRIPT_FUNCTION_ARGS)
{
    GetTimeDeadConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("time dead >> %0.2f", afReturnValue);
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506E90 XB1.2.1 0x822636F8 PC1.2 0x00506FE0 PC1.1 - PC1.0 - XB1.0 -.
bool Script::ClearFaceGenModelData(SCRIPT_FUNCTION_ARGS)
{
    Interface::PrintLine("Clearing Facegen Model Data");
    tes->ClearAllCells(1, 0);
    tes->CleanUpUnusedTextures(false);
    appMain->CleanUpMemory(true);
    BSFaceGenManager::UnloadAllCachedModelMeshData();
    return true;
}
#endif

// The INI settings. Declared as raw storage: INISettingCollection is abstract in our headers.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00513B60 XB1.2.1 0x82249670 PC1.2 0x00513DC0 PC1.1 0x00509100 PC1.0 0x00509580 XB1.0 ?.
bool Script::SaveIniFiles(SCRIPT_FUNCTION_ARGS)
{
#ifdef XENON
    AllIniFiles.OutputIniFiles();
#else
    INISettingCollection* pINI = &SettingT<INISettingCollection>::stCollection;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    ((SettingCollection<Setting>*)pINI)->WriteSettingsToFile(pINI->pSettingFile);
#else
    strcpy(pINI->pSettingFile, pINI->pSettingFile);
    if (pINI->Open(true))
    {
        pINI->WriteSettings();
        pINI->Close();
    }
#endif
#endif
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005075A0 XB1.2.1 0x82248C60 PC1.2 0x005076F0 PC1.1 0x004F6A10 PC1.0 0x004F6F00 XB1.0 ?.
bool Script::SetOwnershipFunction(SCRIPT_FUNCTION_ARGS)
{
    TESForm* powner = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &powner))
        return false;
    if (!powner)
        powner = pPlayer->GetObjectReference();
    if (apRefObject)
    {
        apRefObject->GetExtra()->SetOwnership(powner);
        apRefObject->AddChange(0x80);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507930 XB1.2.1 0x82249A10 PC1.2 0x00507A80 PC1.1 0x004F7280 PC1.0 0x004F7770 XB1.0 ?.
bool Script::ToggleVerboseFunction(SCRIPT_FUNCTION_ARGS)
{
    CombatController::SetShowVerboseMessages(CombatController::GetShowVerboseMessages() ? false : true);
    Interface::PrintLine("Verbose messages %s", CombatController::GetShowVerboseMessages() ? "shown." : "hidden.");
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00513BB0 XB1.2.1 ? PC1.2 0x00513E10 PC1.1 0x00509120 PC1.0 0x005095A0 XB1.0 ?.
bool Script::RefreshINIFunction(SCRIPT_FUNCTION_ARGS)
{
    if (pAppININame)
    {
        char piniPath[0x104];
        strcpy(piniPath, BSUtilities::pPersonalPath);
        strcat(piniPath, pAppININame);
        ((SettingCollection<Setting>*)(&SettingT<INISettingCollection>::stCollection))->ReadSettingsFromFile(piniPath);
    }
    Interface::PrintLine("The in-game settings have been refreshed from the Oblivion.ini file.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507A00 XB1.2.1 0x82249D08 PC1.2 0x00507B50 PC1.1 0x004F73D0 PC1.0 0x004F78C0 XB1.0 ?.
bool Script::ToggleEmotionsFunction(SCRIPT_FUNCTION_ARGS)
{
    BSFaceGenManager::SetUseEmotions(BSFaceGenManager::GetUseEmotions() ? false : true);
    Interface::PrintLine("NPC Facial Emotions %s", BSFaceGenManager::GetUseEmotions() ? "Enabled." : "Disabled.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507B90 XB1.2.1 0x8224A090 PC1.2 0x00507CE0 PC1.1 0x004F75E0 PC1.0 0x004F7AD0 XB1.0 ?.
bool Script::ReleaseWeatherOverride(SCRIPT_FUNCTION_ARGS)
{
    Sky::GetInstance()->pOverrideWeather = 0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507BA0 XB1.2.1 0x8224B1F0 PC1.2 0x00507CF0 PC1.1 0x004F75F0 PC1.0 0x004F7AE0 XB1.0 ?.
bool Script::ToggleConversationStatsFunction(SCRIPT_FUNCTION_ARGS)
{
    TESTopic::SetShowConversationStats(TESTopic::GetShowConversationStats() ? false : true);
    Interface::PrintLine("Conversation stats %s", TESTopic::GetShowConversationStats() ? "shown." : "hidden.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507BD0 XB1.2.1 0x8224B300 PC1.2 0x00507D20 PC1.1 0x004F7650 PC1.0 0x004F7B40 XB1.0 ?.
bool Script::ToggleMagicStatsFunction(SCRIPT_FUNCTION_ARGS)
{
    MagicSystem::SetShowMagicStats(MagicSystem::GetShowMagicStats() ? false : true);
    Interface::PrintLine("Magic stats %s", MagicSystem::GetShowMagicStats() ? "shown." : "hidden.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005081B0 XB1.2.1 0x8224BF68 PC1.2 0x00508300 PC1.1 0x004F7DF0 PC1.0 0x004F82E0 XB1.0 ?.
bool Script::ToggleLiteBriteFunction(SCRIPT_FUNCTION_ARGS)
{
    BSShaderManager::bLiteBrite = BSShaderManager::bLiteBrite ? false : true;
    if (m_bSystemOutput)
        Interface::PrintLine("Lite Brite -> %s", BSShaderManager::bLiteBrite ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00508300 XB1.2.1 0x8224C860 PC1.2 0x00508450 PC1.1 0x004F8130 PC1.0 0x004F8620 XB1.0 ?.
bool Script::ToggleCombatAI(SCRIPT_FUNCTION_ARGS)
{
    bool bOn = CombatController::ToggleCombatAI();
    if (m_bSystemOutput)
        Interface::PrintLine("All Combat AI processing is %s", bOn ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00508180 XB1.2.1 0x8224BF08 PC1.2 0x005082D0 PC1.1 0x004F7DC0 PC1.0 0x004F82B0 XB1.0 ?.
bool Script::ToggleRefractionDebug(SCRIPT_FUNCTION_ARGS)
{
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2)
        BSShaderAccumulator::bShowRefractionDebugTexture = !BSShaderAccumulator::bShowRefractionDebugTexture;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050A3E0 XB1.2.1 0x82254148 PC1.2 0x0050A530 PC1.1 0x004FAC80 PC1.0 0x004FB170 XB1.0 ?.
bool Script::Autosave(SCRIPT_FUNCTION_ARGS)
{
    if (bAllowScriptedAutosave.uValue.b)
        pSaveLoadGame->Autosave();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00511720 XB1.2.1 0x82254988 PC1.2 0x00511870 PC1.1 0x005050A0 PC1.0 0x00505510 XB1.0 ?.
bool Script::SetCameraFOV(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iFOV = -1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iFOV))
        return false;
    if (iFOV >= 160)
        iFOV = 160;
    else if (iFOV == 0)
        iFOV = 75;
    float ffov;
    if (iFOV > 0)
        ffov = iFOV;
    else
        ffov = 1.0f / -iFOV;
    Main::spWorldRoot->SetCameraFOV(ffov, false);
    BSShaderManager::SetFOV(ffov);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504820 XB1.2.1 0x822596F0 PC1.2 0x00504970 PC1.1 0x004FDC30 PC1.0 0x004FE120 XB1.0 ?.
bool Script::GetHeadingAngleFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    if (apRefObject && pTarget)
        return GetHeadingAngleConditionFunction(apRefObject, pTarget, 0, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050BAA0 XB1.2.1 0x8225BFE8 PC1.2 0x0050BBF0 PC1.1 0x004FEE30 PC1.0 0x004FF320 XB1.0 ?.
bool Script::GetPlayerSleepHours(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = (SInt32)pPlayer->GetSleepingHours();
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005054E0 XB1.2.1 0x8225CB08 PC1.2 0x00505630 PC1.1 0x004FF1A0 PC1.0 0x004FF690 XB1.0 ?.
bool Script::GetPCFactionMurderFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    GetPCFactionMurderConditionFunction(apRefObject, pfaction, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505540 XB1.2.1 0x8225CC50 PC1.2 0x00505690 PC1.1 0x004FF290 PC1.0 0x004FF780 XB1.0 ?.
bool Script::GetPCFactionStealFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    GetPCFactionStealConditionFunction(apRefObject, pfaction, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005055A0 XB1.2.1 0x8225CD98 PC1.2 0x005056F0 PC1.1 0x004FF380 PC1.0 0x004FF870 XB1.0 ?.
bool Script::GetPCFactionAttackFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    GetPCFactionAttackConditionFunction(apRefObject, pfaction, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505600 XB1.2.1 0x8225CEE0 PC1.2 0x00505750 PC1.1 0x004FF470 PC1.0 0x004FF960 XB1.0 ?.
bool Script::GetPCFactionSubmitAuthorityFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    GetPCFactionSubmitAuthorityConditionFunction(apRefObject, pfaction, 0, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00505680 XB1.2.1 0x8225D068 PC1.2 0x005057D0 PC1.1 0x004FF580 PC1.0 0x004FFA70 XB1.0 ?.
bool Script::SetDestroyedFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    if (apRefObject)
    {
        if (ivalue)
        {
            apRefObject->SetDestroyed(true);
            return true;
        }
        apRefObject->SetDestroyed(false);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005057D0 XB1.2.1 0x8225D920 PC1.2 0x00505920 PC1.1 0x004FFB90 PC1.0 0x00500080 XB1.0 ?.
bool Script::GetDoorDefaultOpenFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!GetDoorDefaultOpenConditionFunction(apRefObject, 0, 0, afReturnValue))
        return false;
    if (m_bSystemOutput)
        Interface::PrintLine("GetDoorDefaultOpen >> %0.2f", afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050CA10 XB1.2.1 0x8225ED60 PC1.2 0x0050CB60 PC1.1 0x005005B0 PC1.0 0x00500AA0 XB1.0 ?.
bool Script::SetFameFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    pPlayer->iPCFame = iCount;
    if (m_bSystemOutput)
        Interface::PrintLine("Player Fame is %d ", pPlayer->GetFame());
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050CA90 XB1.2.1 0x8225EE28 PC1.2 0x0050CBE0 PC1.1 0x00500650 PC1.0 0x00500B40 XB1.0 ?.
bool Script::ModInfamyFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCount))
        return false;
    (pPlayer)->ModInfamy(iCount);
    if (m_bSystemOutput)
        Interface::PrintLine("Player infamy is %d ", pPlayer->GetInfamy());
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506260 XB1.2.1 0x82260FB8 PC1.2 0x005063B0 PC1.1 0x00501860 PC1.0 0x00501D50 XB1.0 ?.
bool Script::ResetCellFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectCELL* pcell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell))
        return false;
    if (pcell)
        pcell->SetDetachTime(-1);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005063D0 XB1.2.1 0x822612A0 PC1.2 0x00506520 PC1.1 0x00501A40 PC1.0 0x00501F30 XB1.0 ?.
bool Script::GetNoRumorsFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = GetNoRumorsConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("GetNoRumors >> %0.2f", afReturnValue);
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506410 XB1.2.1 0x822613F0 PC1.2 0x00506560 PC1.1 0x00501B40 PC1.0 0x00502030 XB1.0 ?.
bool Script::GetWhichServiceFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = GetWhichServiceConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("GetWhichSerivce >> %0.2f", afReturnValue);
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506450 XB1.2.1 0x82261450 PC1.2 0x005065A0 PC1.1 0x00501B80 PC1.0 0x00502070 XB1.0 ?.
bool Script::TriggerHitShaderFunction(SCRIPT_FUNCTION_ARGS)
{
    float fstrength = 1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fstrength))
        return false;
    StartGethitEffect(fstrength);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005064B0 XB1.2.1 0x82261558 PC1.2 0x00506600 PC1.1 0x00501BE0 PC1.0 0x005020D0 XB1.0 ?.
bool Script::IsActorRidingHorseFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = IsActorRidingHorseConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("Is actor riding horse >> %0.2f", afReturnValue);
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005064F0 XB1.2.1 0x822615C8 PC1.2 0x00506640 PC1.1 0x00501C20 PC1.0 0x00502110 XB1.0 ?.
bool Script::IsPlayersLastRiddenHorseFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = IsPlayersLastRiddenHorseConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("Actor players last ridden horse >> %0.2f", afReturnValue);
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00506570 XB1.2.1 0x822616A8 PC1.2 0x005066C0 PC1.1 0x00501CA0 PC1.0 0x00502190 XB1.0 ?.
bool Script::IsTurnInArrestFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = IsTurnInArrestConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("Actor turning in >> %0.2f", afReturnValue);
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050D8C0 XB1.2.1 0x822617E8 PC1.2 0x0050DA10 PC1.1 0x00501D40 PC1.0 0x00502230 XB1.0 ?.
bool Script::ToggleWaterRadius(SCRIPT_FUNCTION_ARGS)
{
    if (TESWaterSystem::GetWaterEnabled())
        TESWaterSystem::bDisplayWaterSoundPlacement = true;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050E320 XB1.2.1 0x82262358 PC1.2 0x0050E470 PC1.1 0x00502840 PC1.0 0x00502D30 XB1.0 ?.
bool Script::Reset3DStateFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        apRefObject->ResetAttachedAnimation();
        apRefObject->GetExtra()->RemoveSavedMovementData();
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005067C0 XB1.2.1 0x82262650 PC1.2 0x00506910 PC1.1 0x005028D0 PC1.0 0x00502DC0 XB1.0 ?.
bool Script::GetIgnoreFriendlyHitsFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bretval = GetIgnoreFriendlyHitsConditionFunction(apRefObject, 0, 0, afReturnValue);
    if (m_bSystemOutput)
        Interface::PrintLine("%s", afReturnValue != 0.0 ? "Actor ignores friendly hits" : "Actor counts friendly hits");
    return bretval;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005068C0 XB1.2.1 0x82262A88 PC1.2 0x00506A10 PC1.1 0x00502C30 PC1.0 0x00503120 XB1.0 ?.
bool Script::RunCellTest(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ioptions = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ioptions))
        return false;
    tes->RunCellTest(ioptions);
    return true;
}

// Whether the scene is drawn as wireframe.
// GLOBAL PC1.2.1 0x00B361FE XB1.2.1 ? PC1.2 0x00B361FE PC1.1 0x00AF4036 PC1.0 0x00ADB9A6 XB1.0 ?. Name src: inferred
bool g_bWireframe;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050FCA0 XB1.2.1 0x8224B9B0 PC1.2 0x0050FDF0 PC1.1 0x005035E0 PC1.0 0x00503A50 XB1.0 ?.
bool Script::ToggleWireframeFunction(SCRIPT_FUNCTION_ARGS)
{
    g_bWireframe ^= 1;
    NiNode* pRoot = Main::spWorldRoot;
    NiAVObject* pScene = pRoot->GetAt(1);
    NiWireframeProperty* pWireframe = (NiWireframeProperty*)pScene->GetProperty(NiProperty::WIREFRAME);
    bool bOn = g_bWireframe;
    if (pWireframe)
    {
        if (bOn)
            pWireframe->SetWireframe(true);
        else
            pWireframe->SetWireframe(false);
    }
    if (m_bSystemOutput)
        Interface::PrintLine("Wireframe -> %s", bOn ? "On" : "Off");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00503C40 XB1.2.1 0x82257C70 PC1.2 0x00503D90 PC1.1 0x004FCCD0 PC1.0 0x004FD1C0 XB1.0 ?.
bool Script::GetAlertFunction(SCRIPT_FUNCTION_ARGS)
{
    return GetAlertConditionFunction(apRefObject, 0, 0, afReturnValue);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050AFD0 XB1.2.1 0x82257C88 PC1.2 0x0050B120 PC1.1 0x004FCCF0 PC1.0 0x004FD1E0 XB1.0 ?.
bool Script::LookFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    if (apRefObject && pTarget)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor && pActor->GetCurrentAIProcess())
        {
            pActor->GetCurrentAIProcess()->SetScriptHeadTrackTarget(pTarget);
            pActor->GetExtra()->SetHeadTrackTargetExtra(pTarget);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503C60 XB1.2.1 0x82257DF0 PC1.2 0x00503DB0 PC1.1 0x004FCDD0 PC1.0 0x004FD2C0 XB1.0 ?.
bool Script::SetSkyParamFunction(SCRIPT_FUNCTION_ARGS)
{
    float fsunlightDimmer = 0.0f;
    float fLUMRamp = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fsunlightDimmer, &fLUMRamp))
        return false;
    fsunlightDimmer = fabs(fsunlightDimmer);
    BSShaderManager::fSunlightDimmer = fsunlightDimmer;
    fLUMRamp = fabs(fLUMRamp);
    SkyShader::pLUMRamp[0] = fLUMRamp;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503D10 XB1.2.1 0x82258698 PC1.2 0x00503E60 PC1.1 0x004FD110 PC1.0 0x004FD600 XB1.0 ?.
bool Script::OnAddFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pContainer = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pContainer))
        return false;
    CheckFlagFunction(0x1, apRefObject, pContainer, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503D90 XB1.2.1 0x82258740 PC1.2 0x00503EE0 PC1.1 0x004FD190 PC1.0 0x004FD680 XB1.0 ?.
bool Script::OnSellFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pSeller = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSeller))
        return false;
    CheckFlagFunction(0x4000, apRefObject, pSeller, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503E10 XB1.2.1 0x822587E8 PC1.2 0x00503F60 PC1.1 0x004FD210 PC1.0 0x004FD700 XB1.0 ?.
bool Script::ActorOnEquipFunction(SCRIPT_FUNCTION_ARGS)
{
    TESBoundObject* pObject = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pObject))
        return false;
    CheckFlagFunction(0x2, apRefObject, pObject, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503E90 XB1.2.1 0x82258890 PC1.2 0x00503FE0 PC1.1 0x004FD290 PC1.0 0x004FD780 XB1.0 ?.
bool Script::OnUnequipFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pContainer = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pContainer))
        return false;
    CheckFlagFunction(0x8, apRefObject, pContainer, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503F10 XB1.2.1 0x82258938 PC1.2 0x00504060 PC1.1 0x004FD310 PC1.0 0x004FD800 XB1.0 ?.
bool Script::OnDropFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pContainer = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pContainer))
        return false;
    CheckFlagFunction(0x4, apRefObject, pContainer, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00503F90 XB1.2.1 0x822589E0 PC1.2 0x005040E0 PC1.1 0x004FD390 PC1.0 0x004FD880 XB1.0 ?.
bool Script::OnActivateFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor*pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    if (apRefObject)
    {
        if (apRefObject->GetAction(OBJECT_ACTION_ACTIVATE))
            afReturnValue = 1.0;
        apRefObject->SetAction(OBJECT_ACTION_USE_DEFAULT);
        apRefObject->SetAction(OBJECT_ACTION_ACTIVATE);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504050 XB1.2.1 0x82258B00 PC1.2 0x005041A0 PC1.1 0x004FD450 PC1.0 0x004FD940 XB1.0 ?.
bool Script::OnHitFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    CheckFlagFunction(0x80, apRefObject, pActor, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005040D0 XB1.2.1 0x82258BA8 PC1.2 0x00504220 PC1.1 0x004FD4D0 PC1.0 0x004FD9C0 XB1.0 ?.
bool Script::OnHitWithFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pWeapon = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pWeapon))
        return false;
    CheckFlagFunction(0x100, apRefObject, pWeapon, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504150 XB1.2.1 0x82258C50 PC1.2 0x005042A0 PC1.1 0x004FD550 PC1.0 0x004FDA40 XB1.0 ?.
bool Script::OnDeathFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    CheckFlagFunction(0x10, apRefObject, pActor, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005041D0 XB1.2.1 0x82258CF8 PC1.2 0x00504320 PC1.1 0x004FD5D0 PC1.0 0x004FDAC0 XB1.0 ?.
bool Script::OnStartCombatFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    CheckFlagFunction(0x8000, apRefObject, pActor, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504250 XB1.2.1 0x82258DA0 PC1.2 0x005043A0 PC1.1 0x004FD650 PC1.0 0x004FDB40 XB1.0 ?.
bool Script::OnMurderFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    CheckFlagFunction(0x20, apRefObject, pActor, apScriptLocals, afReturnValue);
    return true;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x005042D0 XB1.2.1 0x82258E48 PC1.2 0x00504420 PC1.1 0x004FD6D0 PC1.0 0x004FDBC0 XB1.0 ?.
bool Script::OnKnockoutFunction(SCRIPT_FUNCTION_ARGS)
{
    CheckFlagFunction(0x40, apRefObject, 0, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504310 XB1.2.1 0x82258ED0 PC1.2 0x00504460 PC1.1 0x004FD710 PC1.0 0x004FDC00 XB1.0 ?.
bool Script::OnAlarmFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCrime = 0;
    Actor* pPerp = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCrime, &pPerp))
        return false;
    UInt32 uiFlag = 0x10000;
    switch (iCrime)
    {
    case 2:
        uiFlag = 0x20000;
        break;
    case 3:
        uiFlag = 0x40000;
        break;
    case 4:
        uiFlag = 0x80000;
        break;
    case 5:
        uiFlag = 0x100000;
        break;
    case 6:
        uiFlag = 0x200000;
        break;
    }
    CheckFlagFunction(uiFlag, apRefObject, pPerp, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005043E0 XB1.2.1 0x822590B0 PC1.2 0x00504530 PC1.1 0x004FD7F0 PC1.0 0x004FDCE0 XB1.0 ?.
bool Script::OnPackageStartFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    CheckFlagFunction(0x200, apRefObject, pPackage, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504460 XB1.2.1 0x82259158 PC1.2 0x005045B0 PC1.1 0x004FD870 PC1.0 0x004FDD60 XB1.0 ?.
bool Script::OnPackageEndFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    CheckFlagFunction(0x400, apRefObject, pPackage, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005044E0 XB1.2.1 0x82259200 PC1.2 0x00504630 PC1.1 0x004FD8F0 PC1.0 0x004FDDE0 XB1.0 ?.
bool Script::OnPackageChangeFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    CheckFlagFunction(0x800, apRefObject, pPackage, apScriptLocals, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00504560 XB1.2.1 0x822592A8 PC1.2 0x005046B0 PC1.1 0x004FD970 PC1.0 0x004FDE60 XB1.0 ?.
bool Script::OnLoadFunction(SCRIPT_FUNCTION_ARGS)
{
    CheckFlagFunction(0x1000, apRefObject, 0, apScriptLocals, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005045A0 XB1.2.1 0x82259330 PC1.2 0x005046F0 PC1.1 0x004FD9B0 PC1.0 0x004FDEA0 XB1.0 ?.
bool Script::OnResetFunction(SCRIPT_FUNCTION_ARGS)
{
    CheckFlagFunction(0x80000000, apRefObject, 0, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005045E0 XB1.2.1 0x822593B8 PC1.2 0x00504730 PC1.1 0x004FD9F0 PC1.0 0x004FDEE0 XB1.0 ?.
bool Script::OnMagicEffectHitFunction(SCRIPT_FUNCTION_ARGS)
{
    EffectSetting* peffectSetting = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &peffectSetting))
        return false;
    CheckFlagFunction(0x2000, apRefObject, peffectSetting, apScriptLocals, afReturnValue);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504660 XB1.2.1 0x82259460 PC1.2 0x005047B0 PC1.1 0x004FDA70 PC1.0 0x004FDF60 XB1.0 ?.
bool Script::OnTriggerFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pTriggerRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTriggerRef))
        return false;
    CheckFlagFunction(0x10000000, apRefObject, pTriggerRef, apScriptLocals, afReturnValue);
    return true;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504760 XB1.2.1 0x822595B0 PC1.2 0x005048B0 PC1.1 0x004FDB70 PC1.0 0x004FE060 XB1.0 ?.
bool Script::OnTriggerMobFunction(SCRIPT_FUNCTION_ARGS)
{
    TESForm* pTriggerRef = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTriggerRef))
        return false;
    CheckFlagFunction(0x40000000, apRefObject, pTriggerRef, apScriptLocals, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005047E0 XB1.2.1 0x82259658 PC1.2 0x00504930 PC1.1 0x004FDBF0 PC1.0 0x004FE0E0 XB1.0 ?.
bool Script::EnablePlayerControlsFunction(SCRIPT_FUNCTION_ARGS)
{
    pPlayer->SetControlsDisabled(false);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005047F0 XB1.2.1 0x82259688 PC1.2 0x00504940 PC1.1 0x004FDC00 PC1.0 0x004FE0F0 XB1.0 ?.
bool Script::DisablePlayerControlsFunction(SCRIPT_FUNCTION_ARGS)
{
    pPlayer->SetControlsDisabled(true);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050C6E0 XB1.2.1 0x8225E6B8 PC1.2 0x0050C830 PC1.1 0x00500120 PC1.0 0x00500610 XB1.0 ?.
bool Script::SetClassFunction(SCRIPT_FUNCTION_ARGS)
{
    TESClass* pClass = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pClass))
        return false;
    if (apRefObject)
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        if (pactor && pClass)
        {
            TESNPC* pNpc = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
            if (pNpc)
            {
                pNpc->pCl = pClass;
                pNpc->InitValues(false);
            }
        }
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Script::CheckFlagFunction(uintptr_t aiFlag, TESObjectREFR* apRefObject, TESForm* apActionForm, ScriptLocals* apScriptLocals, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(apActionForm, aiFlag))
        afReturnValue = 1.0;
}

// Execute handler of the AddAchievement command; empty on PC, the Xbox queues the achievement.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 0x822623A0 PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool Script::AddAchievement(SCRIPT_FUNCTION_ARGS)
{
#ifdef XENON
    UInt32 uiAchievement = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &uiAchievement))
        return false;
    XGamerProfile* pProfile = XGamerProfile::Instance();
    if (uiAchievement)
        pProfile->QueueAchievement(uiAchievement);
#endif
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00503CE0 XB1.2.1 ? PC1.2 0x00503E30 PC1.1 0x004FD0E0 PC1.0 0x004FD5D0 XB1.0 ?.
bool Script::ToggleHDRDebugFunction(SCRIPT_FUNCTION_ARGS)
{
    if (BSShaderManager::bHDR)
    {
        HDRShader::bShowDebugTextures = HDRShader::bShowDebugTextures ? false : true;
        return true;
    }
    g_bBlurP20Debug = !g_bBlurP20Debug;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501D80 XB1.2.1 0x82250998 PC1.2 0x00501ED0 PC1.1 0x004F9A10 PC1.0 0x004F9F00 XB1.0 ?.
bool Script::StopCombatAlarmOnActorFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
        {
            g_processManager.StopCombatandAlarmonActor(pActor, 0);
            pActor->StopCombat(0);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501DD0 XB1.2.1 0x82250A20 PC1.2 0x00501F20 PC1.1 0x004F9A60 PC1.0 0x004F9F50 XB1.0 ?.
bool Script::YieldFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor && pActor->GetCombatController())
            pActor->GetCombatController()->ForceYield();
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B070 XB1.2.1 0x82257D68 PC1.2 0x0050B1C0 PC1.1 0x004FCD80 PC1.0 0x004FD270 XB1.0 ?.
bool Script::StopLookFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
        {
            pActor->GetExtra()->SetHeadTrackTargetExtra(0);
            if (pActor->GetCurrentAIProcess())
                pActor->GetCurrentAIProcess()->ClearScriptHeadTrackTarget();
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504010 XB1.2.1 0x82258AA8 PC1.2 0x00504160 PC1.1 0x004FD410 PC1.0 0x004FD900 XB1.0 ?.
bool Script::OnYieldFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pActor = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pActor))
        return false;
    return true;
}

// Month name settings.
// GLOBAL PC1.2.1 0x00B06FA4 XB1.2.1 ? PC1.2 0x00B06FA4 PC1.1 0x00AC870C PC1.0 0x00AB310C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pGSMonth[12];

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050AB80 XB1.2.1 0x82256B68 PC1.2 0x0050ACD0 PC1.1 0x005051C0 PC1.0 0x005055E0 XB1.0 ?.
bool Script::SetFactionRank(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pFaction = 0;
    SInt32 iRank = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pFaction, &iRank))
        return false;
    afReturnValue = 0.0;
    Actor* pact = dynamic_cast<Actor*>(apRefObject);
    if (pact)
    {
        TESActorBase* pactorbase = pact->GetActorBase(true);
        if (pactorbase->GetFactionList()->IsEmpty())
            pactorbase = pact->GetActorBase(false);
        if (pactorbase && pFaction)
            pactorbase->TESActorBaseData::SetFactionRank(pFaction, iRank);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B3E0 XB1.2.1 0x82258FE0 PC1.2 0x0050B530 PC1.1 0x00505750 PC1.0 0x00505B70 XB1.0 ?.
bool Script::OnAlarmVictimFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iCrime = 0;
    Actor* pVictim = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCrime, &pVictim))
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: integer pow overload
    UInt32 uiFlag = (UInt32)pow(4194304L, iCrime + 1);
#else
    UInt32 uiFlag = (UInt32)pow(4194304.0f, iCrime + 1);
#endif
    CheckFlagFunction(uiFlag, apRefObject, pVictim, apScriptLocals, afReturnValue);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005120A0 XB1.2.1 0x82259D70 PC1.2 0x005121F0 PC1.1 0x005058F0 PC1.0 0x00505D10 XB1.0 ?.
bool Script::ShowQuestLogFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iShowCompleted = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iShowCompleted))
        return false;
    BSSimpleList<TESQuestStageItem*> questLog;
    TESQuest::GetQuestLog(&questLog, 0, iShowCompleted != 0, 0);
    for (BSSimpleList<TESQuestStageItem*>* pList = &questLog; pList && pList->GetItem(); )
    {
        TESQuestStageItem* pItem = pList->m_item;
        TESQuest* pOwner = pItem->GetOwner();
        pList = pList->m_pkNext;
        char message[0x104];
        memset(message, 0, MAX_PATH);
        const char* pcText = pItem->GetLogEntry(pOwner);
        _mbsnbcpy((unsigned char*)message, (const unsigned char*)pcText, 0x103);
        Date* pLogDate = pItem->GetLogDate();
        Interface::PrintLine("------------------------------------------------");
        Setting* pMonth = pGSMonth[pLogDate->GetMonth()];
        const char* pcMonth = pMonth ? pMonth->String() : 0;
        Interface::PrintLine("%d of %s, %d", pLogDate->GetDay(), pcMonth, pLogDate->GetYear());
        Interface::PrintLine("%s", pItem->GetOwner()->GetFullName());
        Interface::PrintLine("%s", message);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00512220 XB1.2.1 0x82259EF0 PC1.2 0x00512370 PC1.1 0x00505A50 PC1.0 0x00505E70 XB1.0 ?.
bool Script::ShowFullQuestLogFunction(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    BSSimpleList<TESQuestStageItem*> questLog;
    TESQuest::GetQuestLog(&questLog, pQuest, false, 0);
    for (BSSimpleList<TESQuestStageItem*>* pList = &questLog; pList && pList->GetItem(); )
    {
        TESQuestStageItem* pItem = pList->m_item;
        TESQuest* pQuest = pItem->GetOwner();
        pList = pList->m_pkNext;
        char message[0x104];
        memset(message, 0, MAX_PATH);
        const char* pcText = pItem->GetLogEntry(pQuest);
        _mbsnbcpy((unsigned char*)message, (const unsigned char*)pcText, 0x103);
        Date* pLogDate = pItem->GetLogDate();
        Interface::PrintLine("------------------------------------------------");
        Setting* pMonth = pGSMonth[pLogDate->GetMonth()];
        const char* pcMonth = pMonth ? pMonth->String() : 0;
        Interface::PrintLine("%d of %s, %d", pLogDate->GetDay(), pcMonth, pLogDate->GetYear());
        Interface::PrintLine("%s", pItem->GetOwner()->GetFullName());
        Interface::PrintLine("%s", message);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00504BB0 XB1.2.1 0x8225A2D8 PC1.2 0x00504D00 PC1.1 0x004FDFC0 PC1.0 0x004FE4B0 XB1.0 ?.
bool Script::GetCrimeKnownFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    SInt32 iCrime = 0;
    Actor* pCriminal = 0;
    Actor* pVictim = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iCrime, &pCriminal, &pVictim))
        return false;
    if (g_processManager.IsCrimeinGlobalCrimeList(pVictim, pCriminal, dynamic_cast<Actor*>(apRefObject), (TESPackage::CRIME_TYPE)iCrime, 0, -1))
        afReturnValue = 1.0;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509490 XB1.2.1 0x82251498 PC1.2 0x005095E0 PC1.1 0x00504890 PC1.0 0x00504D00 XB1.0 ?.
bool Script::PlaySoundFunction(SCRIPT_FUNCTION_ARGS)
{
    TESSound* pSound = 0;
    AudioManager* pAudioManager = appMain->GetAudioManager();
    if (pAudioManager && ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSound))
    {
        TESGameSoundHandle* pSoundHandle = pAudioManager->GetSoundHandle(pSound->GetFormID(), 0x101, 0);
        if (pSoundHandle)
        {
            pSoundHandle->Play(false);
            delete pSoundHandle;
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B4A0 XB1.2.1 0x8225A588 PC1.2 0x0050B5F0 PC1.1 0x004FE1D0 PC1.0 0x004FE6C0 XB1.0 ?.
bool Script::SetCrimeGold(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        SInt32 icount = 0;
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &icount))
            return false;
        float fgold = pactor->GetCrimeGold();
        float famount = icount - fgold;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // Shivering Isles (1.2)
        if (pactor == pPlayer && pPlayer->bInSEWorld)
            pPlayer->ModSECrimeGold(famount);
        else
#endif
            pactor->GetExtra()->AddtoCrimeGold(famount);
        if (m_bSystemOutput)
            Interface::PrintLine("Actor Crime Gold modified to %.02f ", pactor->GetCrimeGold());
    }
    return true;
}

// Setting map of the game settings collection.
#define g_kGameSettingMap (SettingT<GameSettingCollection>::stCollection.SettingsA)

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00513FC0 XB1.2.1 0x8224DE10 PC1.2 0x00514220 PC1.1 0x005094A0 PC1.0 0x00509920 XB1.0 ?.
bool Script::GetGameSettingFunction(SCRIPT_FUNCTION_ARGS)
{
    char settingName[0x200];
    afReturnValue = 0.0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, settingName))
        return false;
    {
        Setting* pSetting = 0;
        g_kGameSettingMap.GetAt(settingName, pSetting);
        if (pSetting)
        {
            switch (pSetting->DataType())
            {
            case Setting::ST_INT:
                afReturnValue = pSetting->uValue.i;
                Interface::PrintLine("GameSetting %s >> %i", pSetting->pKey, pSetting->uValue.i);
                break;
            case Setting::ST_FLOAT:
                afReturnValue = pSetting->uValue.f;
                Interface::PrintLine("GameSetting %s >> %.2f", pSetting->pKey, pSetting->uValue.f);
                break;
            case Setting::ST_STRING:
                Interface::PrintLine("GameSetting %s >> '%s'", pSetting->pKey, pSetting->uValue.str);
                break;
            default:
                Interface::PrintLine("GameSetting %s >> UNKNOWN TYPE", pSetting->pKey);
                break;
            }
        }
        else
            Interface::PrintLine("GameSetting %s >> NOT FOUND", settingName, pSetting);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00514100 XB1.2.1 0x8224DF60 PC1.2 0x00514360 PC1.1 0x00509610 PC1.0 0x00509A90 XB1.0 ?.
bool Script::SetGameSettingFunction(SCRIPT_FUNCTION_ARGS)
{
    char settingValue[0x200];
    char settingName[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, settingName, settingValue))
        return false;
    {
        Setting* pSetting = 0;
        g_kGameSettingMap.GetAt(settingName, pSetting);
        if (pSetting)
        {
            switch (pSetting->DataType())
            {
            case Setting::ST_INT:
                pSetting->uValue.i = atoi(settingValue);
                break;
            case Setting::ST_FLOAT:
                pSetting->uValue.f = (float)atof(settingValue);
                break;
            case Setting::ST_STRING:
                pSetting->operator=(settingValue);
                break;
            default:
                Interface::PrintLine("GameSetting %s >> UNKNOWN TYPE", settingName);
                break;
            }
        }
        else
            Interface::PrintLine("GameSetting %s >> NOT FOUND", settingName);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00510580 XB1.2.1 0x8224EC48 PC1.2 0x005106D0 PC1.1 0x005041A0 PC1.0 0x00504610 XB1.0 ?.
bool Script::AddDecal(SCRIPT_FUNCTION_ARGS)
{
    TESObjectCELL* pcell;
    if (apRefObject)
        pcell = apRefObject->GetParentCell();
    else if (tes->GetInterior())
        pcell = tes->GetCurrentCell();
    else
        pcell = pPlayer->GetParentCell();
    NiCamera* pcamera = Main::spWorldRoot->GetCamera();
    pcell->AddDecal(pcamera->GetWorldLocation(), pcamera->GetWorldDirection(),
        "Effects\\blooddecal.dds", apRefObject, -1, 0);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00512AE0 XB1.2.1 0x82260240 PC1.2 0x00512C30 PC1.1 0x00508740 PC1.0 0x00508BC0 XB1.0 ?.
bool Script::SetCellFullNameFunction(SCRIPT_FUNCTION_ARGS)
{
    char pMessage[0x200];
    TESObjectCELL* pcell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pcell, pMessage))
        return false;
    if (pcell)
    {
        pcell->SetFullName(pMessage);
        pcell->AddChange(CHANGE_CELL_FULLNAME);
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00512BB0 XB1.2.1 0x822602F0 PC1.2 0x00512D00 PC1.1 0x005087F0 PC1.0 0x00508C70 XB1.0 ?.
bool Script::SetActorFullNameFunction(SCRIPT_FUNCTION_ARGS)
{
    char pMessage[0x200];
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pMessage))
        return false;
    if (pactor)
    {
        pactor->GetActorBase(false)->SetFullName(pMessage);
        pactor->GetActorBase(false)->TESForm::AddChange(0x80);
    }
    return true;
}

// Refreshes the inventory menus.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00500450 XB1.2.1 0x82248870 PC1.2 0x005005A0 PC1.1 0x004F6740 PC1.0 0x004F6C30 XB1.0 ?.
bool Script::RemoveMeFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* pContainer = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pContainer))
    {
        if (!apRefObject || !apContainer)
            return true;
#ifdef VIBLIVION_OBSE
        OBSEHooks::InvalidateInventoryRefs(apContainer, apRefObject->GetObjectReference());
#endif
        Actor* pactor = dynamic_cast<Actor*>(apContainer);
        ExtraDataList* pextra = 0;
        if (pactor && pactor->WearingObject(apRefObject->GetObjectReference()))
        {
            TESActorBase* pBase = pactor->GetActorBase(false);
            InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(apContainer, pBase ? (TESContainer*)pBase : 0);
            if (pinventory)
                pextra = pinventory->WearingObject(apRefObject->GetObjectReference(), false);
        }
        apContainer->RemoveItem(apRefObject->GetObjectReference(), pextra, 1, 0, 0, pContainer, 0, 0, 1, 0);
        pPlayer->CheckForQuestTargetUpdate(apRefObject);
        if (apContainer == pPlayer)
            Interface::UpdateInventory(0);
    }
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B810 XB1.2.1 0x8225BCD0 PC1.2 0x0050B960 PC1.1 0x004FEBB0 PC1.0 0x004FF0A0 XB1.0 ?.
bool Script::WaitFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor || !pPackage)
        return true;
    if (pActor->GetPackageSetAsPcurrent() != pPackage && pActor->GetExtra()->GetPackageExtra() != pPackage)
    {
        Warning("Package %s is not  %s current package", pPackage->GetFormEditorID(), pActor->GetFullName());
        return true;
    }
    if (pPackage->GetPackType() == 2)
    {
        pPackage->SetWaiting(true);
        pActor->GetCurrentAIProcess()->SetProcedureIndexRunning(2);
        return true;
    }
    if (pPackage->GetPackType() != 7 && pPackage->GetPackType() != 1)
    {
        Warning("Package %s is not a follow or an escort. ", pPackage->GetFormEditorID());
        return true;
    }
    pPackage->SetWaiting(true);
    return true;
}

// GLOBAL PC1.2.1 0x00B36A80 XB1.2.1 0x82A71A4C PC1.2 0x00B36A80 PC1.1 0x00AF5E68 PC1.0 0x00ADCCD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

// Message shown when too many actors follow the player.
// GLOBAL PC1.2.1 0x00B394E8 XB1.2.1 ? PC1.2 0x00B394E8 PC1.1 0x00AF8440 PC1.0 0x00ADF2C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoMoreFollowers;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508C30 XB1.2.1 0x8224F088 PC1.2 0x00508D80 PC1.1 0x004F9030 PC1.0 0x004F9520 XB1.0 ?.
bool Script::PositionWorldFunction(SCRIPT_FUNCTION_ARGS)
{
    TESWorldSpace* pWorld;
    float fZ;
    float fY;
    float fX;
    float fDegrees;
    fX = 0.0f;
    fY = 0.0f;
    fZ = 0.0f;
    fDegrees = 0.0f;
    pWorld = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fX, &fY, &fZ, &fDegrees, &pWorld))
        return false;
    if (apRefObject == pPlayer && pPlayer->IsDead(false))
        return true;
    NiPoint3 position;
    position.x = fX;
    position.y = fY;
    position.z = fZ;
    NiPoint3 rotation;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = fDegrees;
    SInt32 icellx = FastFloatToInt(position.x) >> 12;
    SInt32 icelly = FastFloatToInt(position.y) >> 12;
    TESObjectCELL* pCell = pWorld->GetCellFromCellCoord(icellx, icelly);
    if (apRefObject == pPlayer)
    {
        if (pExteriorCellLoader)
            pExteriorCellLoader->CancelAllCellLoads();
        if (pDistantLODLoader)
            pDistantLODLoader->CancelAllCellLoads();
        if (pCell || (pCell = pWorld->LoadCell(icellx, icelly)) != 0)
            pPlayer->PositionPlayer(position, rotation, pCell, 1);
    }
    else
    {
        apRefObject->SetLocationOnReference(position);
        if (pCell && tes->IsCellLoaded(pCell, false))
        {
            apRefObject->SetAngleOnReferenceZ(rotation.z);
            apRefObject->SetAngleOnReferenceX(0.0f);
        }
        else if (apRefObject != pPlayer)
            apRefObject->SetAngleOnReferenceX(FLT_MAX);
        TESObjectREFR::MoveRefToNewSpace(apRefObject, pCell, pWorld);
    }
    pPlayer->CheckForQuestTargetUpdate(apRefObject);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00508E20 XB1.2.1 0x8224F310 PC1.2 0x00508F70 PC1.1 0x004F9230 PC1.0 0x004F9720 XB1.0 ?.
bool Script::PositionCellFunction(SCRIPT_FUNCTION_ARGS)
{
    float fX = 0.0f;
    float fY = 0.0f;
    float fZ = 0.0f;
    float fDegrees = 0.0f;
    TESObjectCELL* pCell = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fX, &fY, &fZ, &fDegrees, &pCell))
        return false;
    NiPoint3 position;
    position.x = fX;
    position.y = fY;
    position.z = fZ;
    NiPoint3 rotation;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = fDegrees;
    if (pCell == apRefObject->GetParentCell())
        return true;
    if (apRefObject == pPlayer)
    {
        if (pCell)
            pPlayer->PositionPlayer(position, rotation, pCell, 1);
    }
    else
    {
        apRefObject->SetLocationOnReference(position);
        if (pCell && tes->IsCellLoaded(pCell, false))
        {
            apRefObject->SetAngleOnReferenceZ(rotation.z);
            apRefObject->SetAngleOnReferenceX(0.0f);
        }
        else if (apRefObject != pPlayer)
            apRefObject->SetAngleOnReferenceX(FLT_MAX);
        TESObjectREFR::MoveRefToNewSpace(apRefObject, pCell, 0);
    }
    pPlayer->CheckForQuestTargetUpdate(apRefObject);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509520 XB1.2.1 0x82251560 PC1.2 0x00509670 PC1.1 0x004F9F80 PC1.0 0x004FA470 XB1.0 ?.
bool Script::PlaySound3DFunction(SCRIPT_FUNCTION_ARGS)
{
    TESSound* pSound = 0;
    AudioManager* pAudioManager = appMain->GetAudioManager();
    if (!pAudioManager)
        return true;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSound))
        return true;
    TESGameSoundHandle* pSoundHandle = pAudioManager->GetSoundHandle(pSound->GetFormID(), 0x102, 0);
    if (!pSoundHandle || !apRefObject)
        return true;
    NiPoint3 loc = apRefObject->GetLocationOnReference();
    pSoundHandle->SetPosition(loc.x, loc.y, loc.z);
    pAudioManager->RegisterMovingSound(pSoundHandle->GetID(), apRefObject);
    pSoundHandle->Play(false);
    delete pSoundHandle;
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005123A0 XB1.2.1 0x8225AA58 PC1.2 0x005124F0 PC1.1 0x00505BB0 PC1.0 0x00505FD0 XB1.0 ?.
bool Script::AddScriptPackageFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor || !pPackage || pActor->IsinDialogue() || !pActor->GetCurrentAIProcess())
        return true;
    if (pActor->GetCurrentAIProcess()->pCurrentPackage)
        Script::SetActionFlag(pActor->GetCurrentAIProcess()->pCurrentPackage, pActor->GetExtra(), 0x800);
    Script::SetActionFlag(pPackage, pActor->GetExtra(), 0x200);
    if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
        pPackage->CalculateProcedureType();
    pActor->SetPackageStartLocation(pActor->GetWorldSpace(), pActor->GetParentCell(), pActor->GetLocationOnReference(), pActor->GetData()->Angle.z);
    pPackage->SetScriptPackage(true);
    pActor->PutCreatedPackage(pPackage, false, false);
    if (pActor->GetCurrentAIProcess() && pActor->GetCurrentAIProcess()->GetProcessLevel())
    {
        pActor->GetCurrentAIProcess()->SetLastTimeProcessed(appCalendar.GetHour() - 1.0f);
        if (pActor->GetCurrentAIProcess()->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
        {
            g_processManager.RemoveReference(pActor, (PROCESS_TYPE)pActor->GetCurrentAIProcess()->GetProcessLevel());
            g_processManager.AddReference(pActor, (PROCESS_TYPE)pActor->GetCurrentAIProcess()->GetProcessLevel(), 0, 0, 0);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050B920 XB1.2.1 0x8225BE18 PC1.2 0x0050BA70 PC1.1 0x004FECC0 PC1.0 0x004FF1B0 XB1.0 ?.
bool Script::StopWaitingFunction(SCRIPT_FUNCTION_ARGS)
{
    TESPackage* pPackage = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pPackage))
        return false;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor || !pPackage)
        return true;
    if (pActor->GetPackageSetAsPcurrent() != pPackage && pActor->GetExtra()->GetPackageExtra() != pPackage)
    {
        Warning("Package %s is not  %s current package", pPackage->GetFormEditorID(), pActor->GetFullName());
        return true;
    }
    if (pPackage->GetPackType() == 2)
    {
        pPackage->SetWaiting(false);
        pActor->GetCurrentAIProcess()->SetProcedureIndexRunning(3);
        return true;
    }
    if (pPackage->GetPackType() != 7 && pPackage->GetPackType() != 1)
    {
        Warning("Package %s is not a follow or an escort. ", pPackage->GetFormEditorID());
        return true;
    }
    Actor* ptarget = dynamic_cast<Actor*>(pActor->GetCurrentAIProcess()->GetTarget());
    if (ptarget == pPlayer
        && !pPlayer->IsPlayerFollower(pActor)
        && pPlayer->GetNumberOfFollowers() > iNumberActorsAllowedToFollowPlayer.uValue.i)
    {
        Interface::ShowText(sNoMoreFollowers.uValue.str, 0, 1, -1.0f);
        return true;
    }
    pPackage->SetWaiting(false);
    return true;
}

// GLOBAL PC1.2.1 0x00B0A548 XB1.2.1 ? PC1.2 0x00B0A548 PC1.1 0x00ACB610 PC1.0 0x00AB6010 XB1.0 ?. Name src: inferred
PARAM_TYPE_INFO g_akScriptParamTypes[38] = {
    { 0, false, false },
    { 1, true, false },
    { 2, true, false },
    { 3, false, true },
    { 4, false, true },
    { 5, false, false },
    { 6, false, true },
    { 7, false, true },
    { 8, false, false },
    { 9, false, true },
    { 10, false, false },
    { 11, false, true },
    { 12, false, true },
    { 13, false, true },
    { 14, false, true },
    { 15, false, true },
    { 16, false, true },
    { 17, false, true },
    { 18, false, false },
    { 19, false, true },
    { 20, false, true },
    { 21, false, true },
    { 22, false, false },
    { 23, true, false },
    { 24, false, true },
    { 25, false, true },
    { 26, false, true },
    { 27, false, true },
    { 28, false, false },
    { 29, false, true },
    { 30, false, true },
    { 31, false, true },
    { 32, false, true },
    { 33, false, false },
    { 34, false, true },
    { 35, false, true },
    { 36, false, true },
    { 37, false, true },
};

// Block type commands.
// GLOBAL PC1.2.1 0x00B0A2C8 XB1.2.1 ? PC1.2 0x00B0A2C8 PC1.1 0x00ACB390 PC1.0 0x00AB5D90 XB1.0 ?. Name src: OR PDB
SCRIPT_FUNCTION flow[16] = {
    { "Begin", "", FLOW_BEGIN, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "End", "", FLOW_END, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Short", "int", FLOW_SHORT, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Long", "", FLOW_LONG, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Float", "", FLOW_FLOAT, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Set", "", FLOW_SET, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "If", "", FLOW_IF, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Else", "", FLOW_ELSE, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "ElseIf", "", FLOW_ELSEIF, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "EndIf", "", FLOW_ENDIF, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "While_DEPRECATED", "", FLOW_WHILE, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "EndWhile_DEPRECATED", "", FLOW_ENDWHILE, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { ".", "", FLOW_REFERENCE_FUNCTION, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "ScriptName", "scn", FLOW_SCRIPTNAME, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Return", "", FLOW_RETURN, 0, false, 0, 0, 0, 0, 0, 0, false, false },
    { "Reference", "ref", FLOW_REF, 0, false, 0, 0, 0, 0, 0, 0, false, false },
};

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
CExpression::~CExpression()
{
}

// Texts of the expression errors.

// Compiles the script text and runs it on the reference.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005009E0 XB1.2.1 0x82249510 PC1.2 0x00500B30 PC1.1 0x004F6F60 PC1.0 0x004F7450 XB1.0 ?.
bool Script::OutputMemStats(SCRIPT_FUNCTION_ARGS)
{
    char input[0x200];
    strcpy(input, "OutputMemStats");
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, input))
        strcpy(input, "OutputMemStats");
    Interface::PrintLine("This function only works in MEM_DEBUG");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005069D0 XB1.2.1 0x82262E70 PC1.2 0x00506B20 PC1.1 0x00502DC0 PC1.0 0x005032B0 XB1.0 ?.
bool Script::WasteMemory(SCRIPT_FUNCTION_ARGS)
{
    float fmbytes = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &fmbytes))
        return false;
    if (fmbytes > 0.0f)
    {
        UInt32 uiBytes = (UInt32)(fmbytes * 1048576.0f);
        Interface::PrintLine("Free memory [was]: %.3f MB", (float)g_formHeap.GetAvailablePhysicalMemory() * 9.5367431640625e-07f);
        g_formHeap.DoHeapAllocation(uiBytes);
    }
    Interface::PrintLine("Free memory [is]: %.3f MB", (float)g_formHeap.GetAvailablePhysicalMemory() * 9.5367431640625e-07f);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00501540 XB1.2.1 0x8224D068 PC1.2 0x00501690 PC1.1 0x004F8440 PC1.0 0x004F8930 XB1.0 ?.
bool Script::HelpFunction(SCRIPT_FUNCTION_ARGS)
{
    Interface::PrintLine("----CONSOLE COMMANDS--------------------");
    for (UInt32 i = 0; i < CONSOLE_COMMAND_COUNT - 0x100; i++)
    {
        SCRIPT_FUNCTION* pFunction = &scriptConsole[i];
        const char* pHelp = pFunction->pHelpString;
        if (pHelp && strlen(pHelp))
        {
            const char* pShort = pFunction->pShortName;
            if (pShort && strlen(pShort))
                Interface::PrintLine("%s (%s) -> %s", pFunction->pFunctionName, pShort, pHelp);
            else
                Interface::PrintLine("%s -> %s", pFunction->pFunctionName, pHelp);
        }
    }
    Interface::PrintLine("----SCRIPT FUNCTIONS--------------------");
    for (UInt32 i = 0; i < SCRIPT_FUNCTION_COUNT; i++)
    {
        SCRIPT_FUNCTION* pFunction = &scriptFunctions[i];
        const char* pHelp = pFunction->pHelpString;
        if (pHelp && strlen(pHelp))
        {
            const char* pShort = pFunction->pShortName;
            if (pShort && strlen(pShort))
                Interface::PrintLine("%s (%s) -> %s", pFunction->pFunctionName, pShort, pHelp);
            else
                Interface::PrintLine("%s -> %s", pFunction->pFunctionName, pHelp);
        }
    }
    return true;
}

// Script command Cast: casts the spell from the reference at the target.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00501F50 XB1.2.1 0x82251088 PC1.2 0x005020A0 PC1.1 0x004F9CC0 PC1.0 0x004FA1B0 XB1.0 ?.
bool Script::CastFunction(SCRIPT_FUNCTION_ARGS)
{
    MagicItem* pSpell = 0;
    TESObjectREFR* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSpell, &pTarget))
        return false;
    MagicCaster* pCaster;
    if (!apRefObject || !(pCaster = apRefObject->GetMagicCaster()) || !pSpell)
        return true;
    if (pSpell->GetSpellType() == MagicSystem::DISEASE || pSpell->GetSpellType() == MagicSystem::ABILITY)
        return true;
    pCaster->InterruptCast();
    MagicTarget* pMagicTarget = pTarget ? pTarget->GetMagicTarget() : 0;
    Actor* pact = dynamic_cast<Actor*>(apRefObject);
    if (pact)
    {
        if (pSpell->HasTargetEffect())
        {
            pact->InitiateCastTargetSpellPackage(pSpell, pTarget, 0);
            return true;
        }
        if (pSpell->HasTouchEffect())
        {
            pact->InitiateCastTouchSpellPackage(pSpell, pTarget);
            return true;
        }
        TESObjectCELL* pparentCell = apRefObject->GetParentCell();
        TESObjectCELL* pparentCellTarg = pTarget->GetParentCell();
        if (pparentCell && pparentCellTarg && tes->IsCellLoaded(pparentCell, true) && tes->IsCellLoaded(pparentCellTarg, false))
            pCaster->CastSpell(pSpell, pMagicTarget, 0);
    }
    else
    {
        TESObjectCELL* pparentCell = apRefObject->GetParentCell();
        TESObjectCELL* pparentCellTarg = pTarget->GetParentCell();
        if (pparentCell && pparentCellTarg && tes->IsCellLoaded(pparentCell, true) && tes->IsCellLoaded(pparentCellTarg, false))
            pCaster->CastSpell(pSpell, pMagicTarget, 0);
    }
    return true;
}

// Dispels a spell from the actor and checks its effects against the script.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00502140 XB1.2.1 0x822512E0 PC1.2 0x00502290 PC1.1 0x004F9EB0 PC1.0 0x004FA3A0 XB1.0 ?.
bool Script::DispelFunction(SCRIPT_FUNCTION_ARGS)
{
    MagicItem* pSpell = 0;
    TESObjectREFR* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSpell, &pTarget))
        return false;
    if (apRefObject)
    {
        Actor* pact = dynamic_cast<Actor*>(apRefObject);
        if (pact)
        {
            pact->Dispel(pSpell, 0, 0);
            if (pSpell->HasScript(apScript))
                return false;
        }
    }
    return true;
}

// Knockback force of a hit on an actor.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500890 XB1.2.1 0x82249428 PC1.2 0x005009E0 PC1.1 0x004F6E30 PC1.0 0x004F7320 XB1.0 ?.
bool Script::OutputMemContexts(SCRIPT_FUNCTION_ARGS)
{
    char input[0x200];
    strcpy(input, "OutputMemContexts.xls");
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, input))
        strcpy(input, "OutputMemContexts.xls");
    if (!strstr(input, ".xls"))
        strcat(input, ".xls");
    Interface::PrintLine("This function only works in MEM_DEBUG");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050EAB0 XB1.2.1 0x82263780 PC1.2 0x0050EC00 PC1.1 - PC1.0 - XB1.0 ?.
bool Script::PushActorAwayFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* preftarget = 0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &preftarget, &ivalue))
        return false;
    if (apRefObject->IsActor() && preftarget->IsActor())
    {
        Actor* ptarget = (Actor*)preftarget;
        float fpushAwaySpeed = CombatFormulas::GetKnockbackSpeed(ptarget->GetActorValue((ActorValue::Index)ActorValue::AGILITY), ptarget->GetActorValue(ActorValue::LUCK), ptarget->GetFatiguePercentage(), ivalue);
        BaseProcess* pbp = ptarget->GetCurrentAIProcess();
        if (pbp && !pbp->GetProcessLevel())
        {
            MiddleHighProcess* pMHProcess = (MiddleHighProcess*)pbp;
            pMHProcess->KnockExplosion(ptarget, apRefObject->GetLocationOnReference(), fpushAwaySpeed);
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00500AE0 XB1.2.1 0x82249588 PC1.2 0x00500C30 PC1.1 0x004F7040 PC1.0 0x004F7530 XB1.0 ?.
bool Script::OutputArchiveProfile(SCRIPT_FUNCTION_ARGS)
{
    char input[0x200];
    strcpy(input, "ArchiveProfile.txt");
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, input))
        strcpy(input, "ArchiveProfile.txt");
    if (!strstr(input, ".txt"))
        strcat(input, ".txt");
    if (CheckFileOverride(input))
    {
        Interface::PrintLine("Outputting Archive profile to file %s", input);
        return true;
    }
    Interface::PrintLine("Archive profiling is not enabled");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00514230 XB1.2.1 0x8224E050 PC1.2 0x00514490 PC1.1 0x00509780 PC1.0 0x00509C00 XB1.0 ?.
bool Script::GetINISettingFunction(SCRIPT_FUNCTION_ARGS)
{
    char settingName[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, settingName))
        return false;
    Setting* pSetting = NULL;
    (&SettingT<INISettingCollection>::stCollection)->Get(settingName, pSetting);
    if (pSetting)
    {
        switch (pSetting->DataType())
        {
        case Setting::ST_INT:
            Interface::PrintLine("INISetting %s >> %i", settingName, *pSetting->GetIntPtr());
            break;
        case Setting::ST_FLOAT:
            Interface::PrintLine("INISetting %s >> %.2f", settingName, *pSetting->GetFloatPtr());
            break;
        case Setting::ST_STRING:
            Interface::PrintLine("INISetting %s >> '%s'", settingName, pSetting->uValue.str);
            break;
        case Setting::ST_BINARY:
            Interface::PrintLine("INISetting %s >> %i", settingName, pSetting->UChar() != 0);
            break;
        default:
            Interface::PrintLine("INISetting %s >> UNKNOWN TYPE", settingName);
            break;
        }
    }
    else
        Interface::PrintLine("INISetting %s >> NOT FOUND", settingName);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005143C0 XB1.2.1 0x8224E180 PC1.2 0x00514620 PC1.1 0x00509960 PC1.0 0x00509DE0 XB1.0 ?.
bool Script::SetINISettingFunction(SCRIPT_FUNCTION_ARGS)
{
    char settingName[0x200];
    char settingValue[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, settingName, settingValue))
        return false;
    Setting* pSetting = NULL;
    (&SettingT<INISettingCollection>::stCollection)->Get(settingName, pSetting);
    if (pSetting)
    {
        switch (pSetting->DataType())
        {
        case Setting::ST_BINARY:
        case Setting::ST_INT:
            pSetting->uValue.i = atoi(settingValue);
            break;
        case Setting::ST_FLOAT:
            pSetting->uValue.f = (float)atof(settingValue);
            break;
        case Setting::ST_STRING:
            pSetting->operator=(settingValue);
            break;
        default:
            Interface::PrintLine("INISetting %s >> UNKNOWN TYPE", settingName);
            break;
        }
    }
    else
        Interface::PrintLine("INISetting %s >> NOT FOUND", settingName);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507E60 XB1.2.1 0x8224BB48 PC1.2 0x00507FB0 PC1.1 0x004F7AA0 PC1.0 0x004F7F90 XB1.0 ?.
bool Script::SetActorRefractionFunction(SCRIPT_FUNCTION_ARGS)
{
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2)
    {
        float famount = 0.0f;
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &famount))
            return false;
        TESObjectREFR* pRef = apRefObject;
        if (!pRef)
            pRef = pPlayer;
        famount = max(min(famount, 10.0f), 0.0f);
        bool bEnable = famount > 0.0f;
        Actor* pactor = dynamic_cast<Actor*>(pRef);
        if (pactor)
            pactor->SetRefraction(bEnable, famount);
        else
        {
            NiNode* pNode = (NiNode*)pRef->Get3D();
            if (pNode)
            {
                BSShaderPPLightingProperty::SetRefractionRecurse(pNode, false, 0.0f, 0, 0.0f);
                BSShaderPPLightingProperty::SetRefractionRecurse(pNode, false, 0.0f, 1, 0.0f);
                BSShaderPPLightingProperty::SetRefractionRecurse(pNode, bEnable, famount, 0, 0.0f);
            }
        }
        if (m_bSystemOutput)
            Interface::PrintLine("%s refraction has been set to %f", pRef->GetFullName(), famount);
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00507FF0 XB1.2.1 0x8224BD30 PC1.2 0x00508140 PC1.1 0x004F7C30 PC1.0 0x004F8120 XB1.0 ?.
bool Script::SetTargetRefractionFire(SCRIPT_FUNCTION_ARGS)
{
    if (BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2)
    {
        float fPower = 0.0f;
        SInt32 iPeriod = 0;
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &fPower, &iPeriod))
            return false;
        TESObjectREFR* pRef = apRefObject;
        if (pRef && !dynamic_cast<Actor*>(pRef))
        {
            fPower = max(min(fPower, 10.0f), 0.0f);
            bool bEnable = fPower > 0.0f;
            NiNode* pNode = (NiNode*)pRef->Get3D();
            if (pNode)
            {
                BSShaderPPLightingProperty::SetRefractionRecurse(pNode, false, 0.0f, 0, 0.0f);
                BSShaderPPLightingProperty::SetRefractionRecurse(pNode, false, 0.0f, 1, 0.0f);
                BSShaderPPLightingProperty::SetRefractionRecurse(pNode, bEnable, fPower, 1, (float)iPeriod);
                if (m_bSystemOutput)
                    Interface::PrintLine("%s refraction fire has been set to %f, period of %d",
                        pRef->GetFullName(), fPower, iPeriod);
            }
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00514500 XB1.2.1 0x8224EA48 PC1.2 0x00514760 PC1.1 0x00509AE0 PC1.0 0x00509F60 XB1.0 ?.
bool Script::SetTreeMipmapBias(SCRIPT_FUNCTION_ARGS)
{
    float flodtrees = BSShaderManager::fLODTreeMipMapLODBias;
    float floadedtrees = BSShaderManager::fLocalTreeMipMapLODBias;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &floadedtrees, &flodtrees))
        return false;
    float fOldLOD = BSShaderManager::fLODTreeMipMapLODBias;
    float fOldLocal = BSShaderManager::fLocalTreeMipMapLODBias;
    BSStringT<char> temp;
    temp.SPrintF("Old values:   [ Local Trees: %f | LOD Trees: %f ]", fOldLocal, fOldLOD);
    Interface::PrintLine(temp);
    BSShaderManager::fLODTreeMipMapLODBias = flodtrees;
    BSShaderManager::fLocalTreeMipMapLODBias = floadedtrees;
    temp.SPrintF("New values:   [ Local Trees: %f | LOD Trees: %f ]", floadedtrees, flodtrees);
    Interface::PrintLine(temp);
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00510620 XB1.2.1 0x8224EE30 PC1.2 0x00510770 PC1.1 0x00504250 PC1.0 0x005046C0 XB1.0 ?.
bool Script::RotateFunction(SCRIPT_FUNCTION_ARGS)
{
    char cAxis;
    SInt32 iSpeed = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &cAxis, &iSpeed))
        return false;
    if (apRefObject)
    {
        NiNode* obj3D = (NiNode*)apRefObject->Get3D();
        if (obj3D)
        {
            float fAngle = 0.0f;
            switch (cAxis)
            {
            case 'X':
                fAngle = apRefObject->GetData()->Angle.x;
                break;
            case 'Y':
                fAngle = apRefObject->GetData()->Angle.y;
                break;
            case 'Z':
                fAngle = apRefObject->GetData()->Angle.z;
                break;
            }
            fAngle = fAngle + iSpeed * 0.017453292519943295f * appTimer.GetSeconds();
            while (fAngle >= 6.283185307179586f)
                fAngle -= 6.283185307179586f;
            while (fAngle < 0.0f)
                fAngle += 6.283185307179586f;
            switch (cAxis)
            {
            case 'X':
                apRefObject->SetAngleOnReferenceX(fAngle);
                break;
            case 'Y':
                apRefObject->SetAngleOnReferenceY(fAngle);
                break;
            case 'Z':
                apRefObject->SetAngleOnReferenceZ(fAngle);
                break;
            }
            obj3D->SetRotate(apRefObject->GetOrientation());
            if (!apRefObject->GetAnimation())
                obj3D->Update(0.0f, false);
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00505FE0 XB1.2.1 0x822605E0 PC1.2 0x00506130 PC1.1 0x00501540 PC1.0 0x00501A30 XB1.0 ?.
bool Script::PlayMagicShader(SCRIPT_FUNCTION_ARGS)
{
    TESEffectShader* pshader = 0;
    float ftime = -1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pshader, &ftime))
        return false;
    TESObjectREFR* pRef = apRefObject;
    if (!pRef)
        pRef = pPlayer;
    TESObjectCELL* pcell = pRef->GetParentCell();
    if (!tes->IsCellLoaded(pcell, false))
        return true;
    if (!pRef->Get3D())
        return true;
    MagicHitEffect*peffect = new MagicShaderHitEffect(pRef, pshader, ftime);
    if (peffect->Init())
    {
        g_processManager.AddTempEffect(peffect);
        if (m_bSystemOutput)
        {
            if (pRef->GetFullName())
                Interface::PrintLine("Shader effect has been applied to %s", pRef->GetFullName());
            else
                Interface::PrintLine("Shader effect has been applied to reference");
        }
    }
    else
    {
        delete peffect;
        if (m_bSystemOutput)
        {
            if (pRef->GetFullName())
                Interface::PrintLine("Shader effect initialization failed for %s", pRef->GetFullName());
            else
                Interface::PrintLine("Shader effect initialization failed for reference");
        }
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00509B30 XB1.2.1 0x822526B0 PC1.2 0x00509C80 PC1.1 0x00504CB0 PC1.0 0x00505120 XB1.0 ?.
bool Script::ShowQuestVarsFunction(SCRIPT_FUNCTION_ARGS)
{
    TESQuest* pQuest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    if (pQuest)
    {
        Script* ownerScript = pQuest->GetFormScript();
        if (ownerScript)
        {
            ScriptLocals* ownerLocals = pQuest->GetScriptLocals();
            BSSimpleList<ScriptVariable*>* pList = &ownerScript->listVariables;
            if (ownerScript->listVariables.m_pkNext || pList->m_item)
            {
                while (ownerLocals && pList)
                {
                    ScriptVariable* pVar = static_cast<ScriptVariable*>(pList->m_item);
                    if (!pVar)
                        break;
                    pList = pList->m_pkNext;
                    if (ownerLocals->IsReferenceVariable(pVar->data.uiID))
                    {
                        UInt32 iid = 0;
                        double fval = ownerLocals->GetVariable(pVar->data.uiID, 0);
                        Script::GetNumericIDFromDouble(iid, fval);
                        Interface::PrintLine("%s->%s = (%08X)", ownerScript->GetFormEditorID(),
                            pVar->cName.String(), iid);
                    }
                    else
                    {
                        if (pVar->data.bIsInteger)
                        {
                            Interface::PrintLine("%s->%s = %d", ownerScript->GetFormEditorID(),
                                pVar->cName.String(), (SInt32)ownerLocals->GetVariable(pVar->data.uiID, 0));
                        }
                        else
                        {
                            Interface::PrintLine("%s->%s = %0.4f", ownerScript->GetFormEditorID(),
                                pVar->cName.String(), ownerLocals->GetVariable(pVar->data.uiID, 0));
                        }
                    }
                }
            }
            else
                Interface::PrintLine("No script variables on quest %s", pQuest->GetFormEditorID());
        }
        Interface::PrintLine("--- Quest state -----------------------------");
        Interface::PrintLine("Running?       %s", pQuest->GetEnabled() ? "Yes" : "No");
        Interface::PrintLine("Current stage: %d", pQuest->GetCurrentStage());
        Interface::PrintLine("Priority:      %d", pQuest->GetData()->ucPriority);
    }
    return true;
}

template <> NiTPointerMap<TESObjectCELL*, bool>::~NiTPointerMap();

// Oblivion gate script command: sends the player's entry gate back to its origin.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00515D20 XB1.2.1 0x8225C148 PC1.2 0x00515F80 PC1.1 0x0050B140 PC1.0 0x0050B5C0 XB1.0 ?.
bool Script::CloseCurrentOblivionGate(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iskipreset = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iskipreset))
        return false;
    if (pPlayer->IsDead(false))
        return true;
    {
        TESObjectREFR* pentrygate = pPlayer->GetOblivionEntryGate();
        if (pentrygate)
        {
            TESWorldSpace* poblivionworld = NULL;
            TESObjectCELL* poblivioncell = NULL;
            DoorTeleportData* ptel = pentrygate->GetTeleport();
            if (ptel)
            {
                poblivionworld = ptel->GetTeleportWorldSpace();
                if (!poblivionworld && ptel->GetTeleportCell() && ptel->GetTeleportCell()->GetInterior())
                    poblivioncell = ptel->GetTeleportCell();
            }
            NiTPointerMap<TESObjectCELL*, bool> resetcells(0x25);
            if (poblivionworld)
                poblivionworld->RunOblivionPurge();
            else if (poblivioncell)
                poblivioncell->RunOblivionPurge(&resetcells);
            resetcells.RemoveAll();
            pPlayer->ReturnToOblivionEntryPoint();
            if (!iskipreset)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
                UInt8 boldchanges = pSaveLoadGame->m_bAllowChanges;
#else
                UInt8 boldchanges = TLS_BYTE(0x185);
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
                pSaveLoadGame->m_bAllowChanges = 0;
#else
                TLS_BYTE(0x185) = 0;
#endif
                if (poblivionworld)
                    poblivionworld->ResetWorld();
                else if (poblivioncell)
                    poblivioncell->ResetCell(&resetcells);
                resetcells.RemoveAll();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
                pSaveLoadGame->m_bAllowChanges = boldchanges;
#else
                TLS_BYTE(0x185) = boldchanges;
#endif
            }
            TESObjectDOOR::DestroyOblivionGate(pentrygate, false);
            pPlayer->IncMiscStat(PlayerCharacter::MSL_OBLIVION_GATES_SHUT, 1);
            return false;
        }
    }
    return true;
}

// Oblivion gate script command: resets the gate's destination.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005160D0 XB1.2.1 0x8225C680 PC1.2 0x00516330 PC1.1 0x0050B4E0 PC1.0 0x0050B960 XB1.0 ?.
bool Script::CloseOblivionGate(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return true;
    SInt32 iskipreset = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iskipreset))
        return false;
    TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(static_cast<TESBoundObject*>(apRefObject->GetObjectReference()));
    if (!pdoor || !pdoor->IsOblivionGate())
        return true;
    TESWorldSpace* poblivionworld = NULL;
    TESObjectCELL* poblivioncell = NULL;
    DoorTeleportData* ptel = apRefObject->GetTeleport();
    if (ptel)
    {
        poblivionworld = ptel->GetTeleportWorldSpace();
        if (!poblivionworld && ptel->GetTeleportCell() && ptel->GetTeleportCell()->GetInterior())
            poblivioncell = ptel->GetTeleportCell();
    }
    bool bmoveplayer = false;
    NiTPointerMap<TESObjectCELL*, bool> resetcells(0x25);
    if (poblivionworld)
        bmoveplayer = poblivionworld->RunOblivionPurge();
    else if (poblivioncell)
        bmoveplayer = poblivioncell->RunOblivionPurge(&resetcells);
    resetcells.RemoveAll();
    if (!iskipreset)
    {
        if (bmoveplayer)
            pPlayer->ReturnToOblivionEntryPoint();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        UInt8 ucOld = pSaveLoadGame->m_bAllowChanges;
#else
        UInt8 ucOld = TLS_BYTE(0x185);
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        pSaveLoadGame->m_bAllowChanges = 0;
#else
        TLS_BYTE(0x185) = 0;
#endif
        if (poblivionworld)
            poblivionworld->ResetWorld();
        else if (poblivioncell)
            poblivioncell->ResetCell(&resetcells);
        resetcells.RemoveAll();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        pSaveLoadGame->m_bAllowChanges = ucOld;
#else
        TLS_BYTE(0x185) = ucOld;
#endif
    }
    TESObjectDOOR::DestroyOblivionGate(apRefObject, true);
    if (bmoveplayer)
        return false;
    return true;
}

// Oblivion gate script command: resets the gate's destination without playing it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00515EF0 XB1.2.1 0x8225C3E8 PC1.2 0x00516150 PC1.1 0x0050B310 PC1.0 0x0050B790 XB1.0 ?.
bool Script::ForceCloseOblivionGate(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject)
        return true;
    SInt32 iskipreset = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iskipreset))
        return false;
    TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(static_cast<TESBoundObject*>(apRefObject->GetObjectReference()));
    if (!pdoor || !pdoor->IsOblivionGate())
        return true;
    TESWorldSpace* poblivionworld = NULL;
    TESObjectCELL* poblivioncell = NULL;
    DoorTeleportData* ptel = apRefObject->GetTeleport();
    if (ptel)
    {
        poblivionworld = ptel->GetTeleportWorldSpace();
        if (!poblivionworld && ptel->GetTeleportCell() && ptel->GetTeleportCell()->GetInterior())
            poblivioncell = ptel->GetTeleportCell();
    }
    bool bmoveplayer = false;
    NiTPointerMap<TESObjectCELL*, bool> resetcells(0x25);
    if (poblivionworld)
        bmoveplayer = poblivionworld->RunOblivionPurge();
    else if (poblivioncell)
        bmoveplayer = poblivioncell->RunOblivionPurge(&resetcells);
    resetcells.RemoveAll();
    if (!iskipreset)
    {
        if (bmoveplayer)
            pPlayer->ReturnToOblivionEntryPoint();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        UInt8 ucOld = pSaveLoadGame->m_bAllowChanges;
#else
        UInt8 ucOld = TLS_BYTE(0x185);
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        pSaveLoadGame->m_bAllowChanges = 0;
#else
        TLS_BYTE(0x185) = 0;
#endif
        if (poblivionworld)
            poblivionworld->ResetWorld();
        else if (poblivioncell)
            poblivioncell->ResetCell(&resetcells);
        resetcells.RemoveAll();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: flag in the save manager, not per thread
        pSaveLoadGame->m_bAllowChanges = ucOld;
#else
        TLS_BYTE(0x185) = ucOld;
#endif
    }
    TESObjectDOOR::DestroyOblivionGate(apRefObject, false);
    if (bmoveplayer)
        return false;
    return true;
}

// Equips an item on an actor and tells the player.
// GLOBAL PC1.2.1 0x00B382B8 XB1.2.1 ? PC1.2 0x00B382B8 PC1.1 0x00AF7BD8 PC1.0 0x00ADF290 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEquipItemOnPlayer;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005162B0 XB1.2.1 0x8225E170 PC1.2 0x00516510 PC1.1 0x0050B6B0 PC1.0 0x0050BB30 XB1.0 ?.
bool Script::EquipItemFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pItem = NULL;
    SInt32 iFlag = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pItem, &iFlag))
        return false;
    if (apRefObject)
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        bool abforce = false;
        if (iFlag > 0)
            abforce = true;
        if (pItem)
        {
            if (pactor)
            {
                InventoryChanges* pinventory = pactor->GetExtra()->GetContainerChanges();
                bool bEquip = true;
                if (pinventory)
                {
                    ItemChange* pchange = pinventory->GetObjectInList((TESBoundObject*)pItem, true, 0);
                    if (pchange)
                    {
                        BSSimpleList<ExtraDataList*>* plist = pchange->GetExtraDataList();
                        while (plist && plist->GetItem())
                        {
                            ExtraDataList* pextra = plist->GetItem();
                            if (pextra && pextra->GetWorn(false))
                            {
                                pextra->SetCanNotWear(abforce);
                                bEquip = false;
                                break;
                            }
                            plist = plist->GetNext();
                        }
                    }
                }
                if (bEquip)
                {
                    pactor->EquipObject((TESBoundObject*)pItem, 1, NULL, 1, abforce);
                    if (pactor == pPlayer)
                    {
                        BSStringT<char> kMsg;
                        kMsg.SPrintF("%s %s.", TESFullName::GetFullName(pItem), sEquipItemOnPlayer.uValue.str);
                        Interface::ShowText(kMsg.m_data, 0, 1, -1.0f);
                        pPlayer->CheckShieldTorch((TESBoundObject*)pItem, 0);
                        pPlayer->UpdatePlayer3d();
                        pPlayer->GetCurrentAIProcess()->RefreshMagicShaderEffects(pPlayer, true, false, false);
                        Interface::UpdateInventory(0);
                    }
                }
            }
        }
        else
            Warning("EquipItem in script '%s' failed to generate an item.", apScript->GetFormEditorID());
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B382C0 XB1.2.1 ? PC1.2 0x00B382C0 PC1.1 0x00AF7FB8 PC1.0 0x00ADF040 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sUnequipItemOnPlayer;

// Unequips an item from an actor and tells the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005164C0 XB1.2.1 0x8225E398 PC1.2 0x00516720 PC1.1 0x0050B8C0 PC1.0 0x0050BD40 XB1.0 ?.
bool Script::UnEquipItemFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject*pItem = NULL;
    SInt32 iFlag = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pItem, &iFlag))
        return false;
    if (!apRefObject)
        return true;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    bool abforce = false;
    if (iFlag > 0)
        abforce = true;
    if (pItem)
    {
        if (!pactor)
            return true;
        TESActorBase* pBase = pactor->GetActorBase(0);
        InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(apRefObject, pBase ? static_cast<TESContainer*>(pBase) : NULL);
        if (!pinventory)
            return true;
        ExtraDataList* pWorn = pinventory->WearingObject((TESBoundObject*)pItem, false);
        if (!pWorn)
            return true;
        pWorn->SetCanNotWear(false);
        pactor->UnEquipObject((TESBoundObject*)pItem, 1, pWorn, false, abforce, false);
        if (pactor == pPlayer)
        {
            BSStringT<char> kMsg;
            kMsg.SPrintF("%s %s.", TESFullName::GetFullName(pItem), sUnequipItemOnPlayer.uValue.str);
            Interface::ShowText(kMsg.m_data, 0, 1, -1.0f);
            pPlayer->CheckShieldTorch((TESBoundObject*)pItem, 0);
            pPlayer->UpdatePlayer3d();
            pPlayer->GetCurrentAIProcess()->RefreshMagicShaderEffects(pPlayer, true, false, false);
            Interface::UpdateInventory(0);
        }
        return true;
    }
    TESActorBase* pBase = pactor->GetActorBase(0);
    InventoryChanges* pinventory = InventoryChanges::GetInventoryChanges(apRefObject, pBase ? static_cast<TESContainer*>(pBase) : NULL);
    if (!pinventory)
        return true;
    ItemChange* pitem = pinventory->GetInventoryItem((TESBoundObject*)pItem, 0);
    if (!pitem)
        return true;
    if (pitem->GetExtraDataList())
    {
        if (pitem->GetExtraDataList()->GetItem())
            pitem->GetExtraDataList()->GetItem()->SetCanNotWear(abforce);
        else
        {
            ExtraDataList* pextra = new ExtraDataList();
            pextra->SetCanNotWear(abforce);
            pitem->GetExtraDataList()->AddHead(pextra);
        }
    }
    else
    {
        pitem->pExtraObjectList = new BSSimpleList<ExtraDataList*>();
        ExtraDataList* pextra = new ExtraDataList();
        pextra->SetCanNotWear(abforce);
        pitem->GetExtraDataList()->AddHead(pextra);
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B36798 XB1.2.1 ? PC1.2 0x00B36798 PC1.1 0x00AF59B0 PC1.0 0x00ADCBC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iSpeakSoundLipDistance;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00511570 XB1.2.1 0x82253B58 PC1.2 0x005116C0 PC1.1 0x00504F00 PC1.0 0x00505370 XB1.0 ?.
bool Script::CreateFullCopyFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    if (!apRefObject || !apRefObject->IsActor())
        return true;
    TESActorBase* prefbase = ((Actor*)apRefObject)->GetActorBase(false);
    TESForm* pcopyform = prefbase ? TESDataHandler::CreateFormOfType(prefbase->cFormType) : 0;
    TESActorBase* pcopybase = dynamic_cast<TESActorBase*>(pcopyform);
    if (!pcopybase)
        return true;
    pcopybase->Copy(prefbase);
    if (apRefObject == pPlayer)
    {
        pcopybase->SetHealth(pPlayer->GetBaseActorValue(ActorValue::HEALTH));
        pcopybase->TESActorBaseData::SetFatigue(pPlayer->GetBaseActorValue(ActorValue::FATIGUE));
        pcopybase->TESActorBaseData::SetSpellPoints(pPlayer->GetBaseActorValue(ActorValue::MAGICKA));
    }
    Actor* pcopyactor = (Actor*)pDataHandler->CreateReferenceAtLocation(pcopybase, apRefObject->GetLocationOnReference(),
        apRefObject->GetAngleOnReference(), apRefObject->GetParentCell(), apRefObject->GetWorldSpace(), 0);
    if (pcopyactor)
    {
        UInt32 iid = pcopyactor->GetFormID();
        Script::PutNumericIDInDouble(iid, afReturnValue);
        pDataHandler->AddFormToDataHandler(pcopybase);
        pSaveLoadGame->AddCreatedBaseObject(pcopybase);
        InventoryChanges* pcopychanges = apRefObject->GetExtra()->GetContainerChanges();
        if (pcopychanges)
            pcopychanges->DuplicateAllItems(apRefObject, pcopyactor);
        InventoryChanges* pinventory = pcopyactor->GetExtra()->GetContainerChanges();
        if (!pinventory)
            return true;
        ItemChange* pchange = pinventory->GetWornItem(BO_WEAPON, false);
        if (!pchange)
            return true;
        if (!pcopyactor->GetCurrentAIProcess() || pcopyactor->GetCurrentAIProcess()->GetCurrentWeapon(true))
            return true;
        pcopyactor->GetCurrentAIProcess()->SetCurrentWeapon(pchange, (NiNode*)pcopyactor->Get3D());
        return true;
    }
    delete pcopybase;
    return true;
}

// Says a topic to a target: actors speak through their process, other references play the voice directly.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00511AB0 XB1.2.1 0x822578F0 PC1.2 0x00511C00 PC1.1 0x005055F0 PC1.0 0x00505A10 XB1.0 ?.
bool Script::SayToFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    Actor* ptarget = 0;
    TESTopic* ptopic = 0;
    SInt32 isubtitle = 0;
    bool bforcesub = false;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ptarget, &ptopic, &isubtitle))
        return false;
    if (isubtitle > 0)
        bforcesub = true;
    SInt32 iSavedDistance = iSpeakSoundLipDistance.uValue.i;
    iSpeakSoundLipDistance.uValue.i = 0x7FFFFFFF;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor && ptarget)
    {
        if (pactor->GetCurrentAIProcess())
        {
            pactor->GetCurrentAIProcess()->ClearScriptHeadTrackTarget();
            pactor->GetCurrentAIProcess()->SetActionHeadTrackTarget(ptarget);
            pactor->SetDialogueItemTarget(ptarget);
            pactor->GetCurrentAIProcess()->ProcessGreet(pactor, ptopic, bforcesub, 0, 0);
            HighProcess* pHigh = dynamic_cast<HighProcess*>(pactor->GetCurrentAIProcess());
            if (pHigh)
                afReturnValue = pHigh->GetSoundDelay();
        }
    }
    else if (apRefObject)
        apRefObject->VoiceSoundFunction(ptopic, ptarget, false, false, 1);
    iSpeakSoundLipDistance.uValue.i = iSavedDistance;
    return true;
}

// Sex names ("Male", "Female").

// Toggles the sex of an NPC (the player by default) and rebuilds its 3D.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00515920 XB1.2.1 0x82254EF0 PC1.2 0x00515B80 PC1.1 0x0050AD70 PC1.0 0x0050B1F0 XB1.0 ?.
bool Script::SexChange(SCRIPT_FUNCTION_ARGS)
{
    Actor* pactor = pPlayer;
    if (apRefObject && apRefObject->IsActor() && apRefObject->GetObjectReference()->GetFormType() == NPC__ID)
        pactor = (Actor*)apRefObject;
    if (!pactor || !pactor->IsNpc())
        return true;
    TESNPC* pnpc = (TESNPC*)pactor->GetObjectReference();
    SInt32 esex = 0;
    NiAVObject* pobj = pactor->Get3D();
    NiNode* proot = 0;
    if (pobj)
        proot = pobj->IsNode();
    if (!pactor->GetSex())
        esex = 1;
    pnpc->TESActorBaseData::SetFlag(1, esex == 1);
    if (proot)
    {
        NiAVObject* premove = (NiAVObject*)pactor->GetFaceNodeSkinned(0);
        if (premove)
        {
            if (premove->GetParent())
                premove->GetParent()->DetachChild(premove);
        }
        premove = (NiAVObject*)pactor->GetFaceNodeBiped(0);
        if (premove)
        {
            if (premove->GetParent())
                premove->GetParent()->DetachChild(premove);
        }
    }
    pnpc->ClearHead();
    pactor->GetCurrentAIProcess()->ClearFaceAnimationData();
    pactor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    pactor->GetCurrentAIProcess()->Update3dModel(pactor);
    BSStringT<char> message;
    message.SPrintF("\"%s\" (%08x) is now %s", pactor->GetFullName(), pactor->GetFormID(), sexName[esex]);
    Interface::PrintLine(message.m_data);
    return true;
}

extern SettingT<GameSettingCollection> iSpeakSoundLipDistance;

// Says a topic: actors speak through their process, other references voice it through a temporary reference
// of the given actor base.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005118D0 XB1.2.1 0x82257690 PC1.2 0x00511A20 PC1.1 0x00505420 PC1.0 0x00505840 XB1.0 ?.
bool Script::SayFunction(SCRIPT_FUNCTION_ARGS)
{
    afReturnValue = 0.0;
    TESTopic* ptopic = 0;
    SInt32 isubtitle = 0;
    TESNPC* pNpc = 0;
    SInt32 iPCHead = 0;
    SInt32 iAlwaysPlay = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ptopic, &isubtitle, &pNpc, &iPCHead, &iAlwaysPlay))
        return false;
    bool bforcesub = false;
    bool bplayerhead = false;
    bool balwaysplay = false;
    if (iPCHead)
        bplayerhead = true;
    if (isubtitle > 0)
        bforcesub = true;
    if (iAlwaysPlay > 0)
        balwaysplay = true;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    SInt32 iSavedDistance = iSpeakSoundLipDistance.uValue.i;
    iSpeakSoundLipDistance.uValue.i = 0x7FFFFFFF;
    if (pactor && ptopic)
    {
        if (pactor->GetCurrentAIProcess())
        {
            TESObjectREFR* pcurrentScriptTarget = (TESObjectREFR*)pactor->GetCurrentAIProcess()->GetCurrentHeadTrackTarget(BaseProcess::HEAD_TRACK_TYPE_SCRIPT);
            pactor->GetCurrentAIProcess()->ClearScriptHeadTrackTarget();
            pactor->GetCurrentAIProcess()->SetActionHeadTrackTarget(pcurrentScriptTarget);
            pactor->GetCurrentAIProcess()->ProcessGreet(pactor, ptopic, bforcesub, 0, 0);
            HighProcess* pHigh = dynamic_cast<HighProcess*>(pactor->GetCurrentAIProcess());
            if (pHigh)
                afReturnValue = pHigh->GetSoundDelay();
        }
    }
    else if (apRefObject && pNpc)
    {
        TESObjectREFR* ptempactor = TESObjectREFR::CreateReference(0x32, true);
        ptempactor->SetObjectReference(pNpc);
        afReturnValue = apRefObject->VoiceSoundFunction(ptopic, (Actor*)ptempactor, bplayerhead, balwaysplay, 1);
        if (ptempactor)
            delete ptempactor;
    }
    iSpeakSoundLipDistance.uValue.i = iSavedDistance;
    return true;
}

extern SettingT<GameSettingCollection> sAddItemtoSpellList;

// Makes an actor speak a sound file with an emotion type and value.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00513C90 XB1.2.1 0x8224CE60 PC1.2 0x00513EF0 PC1.1 0x005091B0 PC1.0 0x00509630 XB1.0 ?.
bool Script::SpeakSoundFunction(SCRIPT_FUNCTION_ARGS)
{
    char input[0x400];
    BSStringT<char> filename;
    SInt32 iemotion = 0;
    SInt32 iemotionValue = 50;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, input, &iemotion, &iemotionValue))
        return false;
    strlen(input);
    if (!apRefObject)
        return false;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (!pactor || !pactor->GetCurrentAIProcess() || pactor->GetCurrentProccesType())
        return false;
    if (iemotion < 0 || iemotion >= 7)
        iemotion = 0;
    if (iemotionValue < 0)
        iemotionValue = 0;
    else if (iemotionValue > 100)
        iemotionValue = 100;
    filename.SPrintF("%s", input);
    TESGameSoundHandle* phandle;
    float fdelay = pactor->SpeakSoundFunction(filename.m_data, phandle, (DIALOGUE_EMOTION)iemotion, iemotionValue, 0, 0, 0, 0, 1);
    pactor->GetCurrentAIProcess()->SetGreetingFlag(1);
    pactor->GetCurrentAIProcess()->SetSoundDelay(fdelay);
    if (m_bSystemOutput)
        Interface::PrintLine("The NPC will speak the sound now.");
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00514950 XB1.2.1 0x82250D48 PC1.2 0x00514BB0 PC1.1 0x00509F10 PC1.0 0x0050A390 XB1.0 ?.
bool Script::AddSpellFunction(SCRIPT_FUNCTION_ARGS)
{
    SpellItem* pSpellItem = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;
    if (!apRefObject)
        return true;
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (!pActor)
        return true;
    const char* pSpellName;
    if (pActor->AddSpell(pSpellItem))
    {
        afReturnValue = 1.0;
        pSpellName = pSpellItem->GetFullName();
        Interface::PrintLine("Spell '%s' added to %s", pSpellName, pActor->GetFullName());
        if (pActor != pPlayer)
            return true;
        BSStringT<char> kMessage;
        const char* pAdded = sAddItemtoSpellList.uValue.str;
        kMessage.SPrintF("%s %s", pSpellItem->GetFullName(), pAdded);
        BSStringT<char> xicon;
        EffectItem* pEffect = pSpellItem->GetCostliestEffect((MagicSystem::Range)3, false);
        xicon.SPrintF("%s\\%s", "Icons", pEffect->GetEffectSetting()->GetTextureName());
        Interface::ShowNotify(kMessage.m_data, 2.0f, xicon.m_data, 0);
        return true;
    }
    Interface::PrintLine("Spell '%s' not added to %s", pSpellItem->GetFullName(), pActor->GetFullName());
    return true;
}

// GLOBAL PC1.2.1 0x00A32048 XB1.2.1 0x82082DBC PC1.2 0x00A32070 PC1.1 0x00A0BE80 PC1.0 0x009FB12C XB1.0 ?. Name src: inferred
extern const float g_fFloatMax;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00513600 XB1.2.1 0x82248070 PC1.2 0x00513860 PC1.1 0x00508C00 PC1.0 0x00509080 XB1.0 ?.
bool Script::MessageFunction(SCRIPT_FUNCTION_ARGS)
{
    char pMessage[0x200];
    double dValues[10];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pMessage))
        return false;
    SInt16 sVarCount = *(SInt16*)(apCompiledParams + auiOffset);
    auiOffset += 2;
    memset(dValues, 0, sizeof(dValues));
    for (SInt16 n = 0; n < sVarCount; n++)
    {
        dValues[n] = 0.0;
        if (!GetValue(dValues[n], apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, true))
            return false;
    }
    BSStringT<char> kMessage;
    kMessage.SPrintF(pMessage, dValues[0], dValues[1], dValues[2], dValues[3], dValues[4], dValues[5], dValues[6], dValues[7],
        dValues[8], dValues[9]);
    SInt32 iTimer = *(SInt32*)(apCompiledParams + auiOffset);
    auiOffset += 4;
    if (!iTimer)
        iTimer = 10;
    if (kMessage.Length())
        Interface::ShowText(kMessage.m_data, 0, 1, (float)iTimer);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050BB70 XB1.2.1 0x8225C8F0 PC1.2 0x0050BCC0 PC1.1 0x004FEF90 PC1.0 0x004FF480 XB1.0 ?.
bool Script::SetPCExpelledFunction(SCRIPT_FUNCTION_ARGS)
{
    TESFaction* pfaction = 0;
    SInt32 ivalue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (ivalue)
    {
        pfaction->SetPCExpelled(true);
        TESObjectCELL* pcell = pPlayer->GetParentCell();
        if (pcell && pcell->GetOwner() == pfaction)
        {
            g_processManager.StopCombatandAlarmonActor(pPlayer, 0);
            bool boldlock = AStarWorld::GetIgnoringLocks();
            AStarWorld::SetIgnoringLocks(true);
            bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
            AStarWorld::SetIgnoreMinimalUse(true);
            TESWorldSpace* ptamriel = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(0x3C));
            PathLow temppath;
            NiPoint3 kPos;
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 store FLT_MAX as an immediate
            kPos.x = 3.4028235e38f;
            kPos.y = 3.4028235e38f;
            kPos.z = 3.4028235e38f;
#else
            kPos.x = g_fFloatMax;
            kPos.y = g_fFloatMax;
            kPos.z = g_fFloatMax;
#endif
            temppath.BuildLowPathForActor(pPlayer, kPos, 0, ptamriel);
            AStarWorld::SetIgnoringLocks(boldlock);
            AStarWorld::SetIgnoreMinimalUse(boldminuse);
            TESObjectREFR* pdoor = temppath.FindWorldSpaceDoor(0, false);
            if (pdoor)
            {
                DoorTeleportData* ptel = (DoorTeleportData*)pdoor->GetTeleport();
                if (ptel && ptel->GetLinkedDoor())
                {
                    TESObjectREFR* pinsidedoor = ptel->GetLinkedDoor();
                    TESObjectDOOR* pbasedoor = dynamic_cast<TESObjectDOOR*>(pinsidedoor->GetObjectReference());
                    if (pbasedoor)
                        pbasedoor->HandlePlayerTeleport(pinsidedoor);
                }
            }
        }
    }
    else
    {
        pfaction->SetPCExpelled(false);
    }
    return true;
}

float FLerp(float afFromMin, float afToMin, float afMin, float afMax, float afValue);

// Sets the refraction of an actor (0-10), keeping the invisibility and chameleon effects in charge of the alpha.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 push the invisible-player refraction from a single-ref float, not an immediate.
static float fPlayerInvisibleRefraction = 0.5f;
#endif
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050E340 XB1.2.1 0x822627C8 PC1.2 0x0050E490 PC1.1 0x005029E0 PC1.0 0x00502ED0 XB1.0 ?.
bool Script::SetTargetRefraction(SCRIPT_FUNCTION_ARGS)
{
    float famount = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &famount))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer;
    famount = max(min(famount, 10.0f), 0.0f);
    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (pActor)
    {
        if (pActor->GetCurrentAIProcess())
        {
            pActor->GetCurrentAIProcess()->SetScriptRefractionPower(famount);
            bool bRefract = BSShaderManager::bImageSpaceEffects && BSShaderManager::bUseRefractionShader && BSShaderManager::eShaderLevel >= 2;
            if (bRefract)
            {
                float fInvisibility = pActor->GetActorFloatValue(ActorValue::INVISIBILITY);
                float fChameleon = NiMin(1.0f, NiMax(0.0f, pActor->GetActorFloatValue(ActorValue::CHAMELEON)));
                if (fInvisibility > 0.0f && pActor == pPlayer)
                {
                    pActor->SetAlpha(1.0f);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    pActor->SetRefraction(true, fPlayerInvisibleRefraction);
#else
                    pActor->SetRefraction(true, 0.5f);
#endif
                }
                else if (fChameleon > 0.0f)
                {
                    pActor->SetAlpha(1.0f);
                    float fRefraction = FLerp(MagicSystem::GetChameleonMinRefraction(), MagicSystem::GetChameleonMaxRefraction(),
                        0.0f, 1.0f, 1.0f - fChameleon / 100.0f);
                    pActor->SetRefraction(true, fRefraction);
                }
                else if (famount > 0.0f)
                {
                    pActor->SetRefraction(true, famount);
                }
                else
                {
                    pActor->SetRefraction(false, 0.0f);
                    pActor->UpdateAlpha();
                }
            }
            if (m_bSystemOutput)
                Interface::PrintLine("%s refraction has been set to %f", apRefObject->GetFullName(), (double)famount);
        }
    }
    return true;
}

// Sets the level of an actor's base form, optionally as an offset from the player's level with a minimum and maximum,
// then rebuilds the leveled inventory and, for NPCs, the derived values.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050CD30 XB1.2.1 0x8225F308 PC1.2 0x0050CE80 PC1.1 0x005009B0 PC1.0 0x00500EA0 XB1.0 ?.
bool Script::SetLevelFunction(SCRIPT_FUNCTION_ARGS)
{
    UInt32 iLevel = 0;
    UInt32 iLevelToPlayer = 0;
    SInt32 iMin = -1;
    SInt32 iMax = -1;
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        TESActorBase* pBase = pactor->GetActorBase(false);
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, &iLevel, &iLevelToPlayer, &iMin, &iMax))
            return false;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1: no selected spell/scroll save
        MagicItem* pspell = 0;
        TESObjectBOOK* pscroll = 0;
        if (pactor == pPlayer)
        {
            pspell = pPlayer->GetSelectedSpell();
            pscroll = pPlayer->GetSelectedScroll();
            pPlayer->SetSelectedSpell(0);
            pPlayer->SetSelectedScroll(0);
        }
#endif
        pBase->SetLevel((SInt16)iLevel);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1: no selected spell/scroll save
        if (pactor == pPlayer)
        {
            if (pspell)
                pPlayer->SetSelectedSpell(pspell);
            if (pscroll)
                pPlayer->SetSelectedScroll(pscroll);
        }
#endif
        if (iLevelToPlayer)
        {
            pBase->SetMatchesPCLevel(true);
        }
        if (pactor == pPlayer)
            return true;
        if (iMin != -1)
        {
            pBase->SetCalcLevelMin((UInt16)iMin);
            pBase->SetMatchesPCLevel(true);
        }
        if (iMax != -1)
        {
            pBase->SetCalcLevelMax((UInt16)iMax);
            pBase->SetMatchesPCLevel(true);
        }
        TESContainer* pcont = pactor->HasContainer();
        InventoryChanges* pchanges = InventoryChanges::GetInventoryChanges(pactor, pactor->GetActorBase(false));
        if (pcont && pchanges)
        {
            pchanges->RemoveAllObjectsWorn(false);
            pchanges->RemoveDefaultLeveledItems();
            pchanges->InitLeveledItems();
            TESNPC* pnpc = dynamic_cast<TESNPC*>(pBase);
            TESCreature* pcreature = dynamic_cast<TESCreature*>(pBase);
            if (pnpc)
                pnpc->InitDefaultWorn(pactor, true, true, false, true);
            else if (pcreature)
                pcreature->InitDefaultWorn(pactor, true, true, 1);
        }
        if (pactor->IsNPC())
        {
            TESNPC* pnpc = dynamic_cast<TESNPC*>(pactor->GetObjectReference());
            if (pnpc)
                pnpc->InitValues(false);
        }
    }
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#endif

// Sets the shader render mode and debug render flags from a code string.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005101E0 XB1.2.1 0x8224E288 PC1.2 0x00510330 PC1.1 0x00503E30 PC1.0 0x005042A0 XB1.0 ?.
bool Script::SetLightingPassesFunction(SCRIPT_FUNCTION_ARGS)
{
    char input[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, input))
        return false;
    UInt16 passes = 0;
    if (input[0] == '1')
    {
        passes = 1;
        BSShaderManager::SetRenderMode(0);
        if (strlen(input) == 1)
        {
            passes = BSShaderManager::eShaderLevel >= 2 ? 0x20 : 0;
            passes |= 0xF;
        }
    }
    else if (input[0] == '2')
    {
        passes = 1;
        BSShaderManager::SetRenderMode(1);
    }
    else if (input[0] == '3')
    {
        passes = 1;
        BSShaderManager::SetRenderMode(2);
    }
    else if (input[0] == '4')
    {
        passes = 1;
        BSShaderManager::SetRenderMode(3);
        if (strlen(input) == 1)
        {
            passes = BSShaderManager::eShaderLevel >= 2 ? 0x20 : 0;
            passes |= 0xF;
        }
    }
    else if (input[0] == '5')
    {
        passes = 1;
        BSShaderManager::SetRenderMode(4);
    }
    else if (!_strnicmp("sh", input, 2))
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        SetShadowPassEnabled(!GetShadowPassEnabled());
#else
        if (!BSShaderManager::GetShadows())
            BSShaderManager::iEnabledPasses |= 0x10;
        else
            BSShaderManager::iEnabledPasses &= ~0x10;
#endif
        passes = (UInt16)BSShaderManager::iEnabledPasses;
        if (!(passes & 0x80))
            passes |= 0x80;
        else
            passes &= ~0x80;
    }
    else if (!_strnicmp("sc", input, 2))
    {
        BSShaderManager::bLightScissor = BSShaderManager::bLightScissor ? false : true;
        passes = (UInt16)BSShaderManager::iEnabledPasses;
    }
    else if (!_strnicmp("psh", input, 2))
    {
        if ((BSShaderManager::iEnabledPasses & 0x20) <= 0)
        {
            Renderer::SetDoCanopyShadowPass(true);
            tes->GetGridCellA()->RecreateCanopyShadowMaskTexture();
            BSShaderManager::iEnabledPasses = (UInt16)BSShaderManager::iEnabledPasses | 0x20;
        }
        else
        {
            Renderer::SetDoCanopyShadowPass(false);
            SetGlobalCanopyShadowMaskTexture(0);
            BSShaderManager::iEnabledPasses = (UInt16)(BSShaderManager::iEnabledPasses & 0xFFDF);
        }
        return true;
    }
    else if (input[0] == 't')
        BSShaderManager::iMaxLandTextures = atoi(input + 1);

    if (input[1] == '1')
        passes |= 2;
    if (input[2] == '1')
        passes |= 4;
    if (input[3] == '1')
        passes |= 8;
    if (BSShaderManager::eShaderLevel >= 2 && input[4] != '0')
        passes |= 0x20;
    BSShaderManager::iEnabledPasses = passes;
    return true;
}

// Plays an animation group on a reference: through the actor animation data for actors, otherwise by activating
// (or blending into) the group's sequence on the controller manager of its 3D.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005107A0 XB1.2.1 0x8224FDE0 PC1.2 0x005108F0 PC1.1 0x005043D0 PC1.0 0x00504840 XB1.0 ?.
bool Script::PlayGroupFunction(SCRIPT_FUNCTION_ARGS)
{
    ANIM_GROUP_ENUM eAnimGroup;
    SInt32 iFlags = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &eAnimGroup, &iFlags))
        return false;
    if (!apRefObject)
        return true;
    apRefObject->AddChange(0x2000000);
    if (apRefObject->GetAnimation() && apRefObject->IsActor())
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        apRefObject->GetAnimation()->PlayGroup(pactor->GetAnimGroup(eAnimGroup, 0, false), (ACTION_FLAGS)iFlags, -1);
        if (eAnimGroup)
            pactor->SetAnimAction(ANIM_ACTION_FORCE_SCRIPT_ANIM, apRefObject->GetAnimation()->GetCurrentSequence(AGS_LOWER_BODY));
        else if (pactor->GetAnimAction() == ANIM_ACTION_FORCE_SCRIPT_ANIM)
            pactor->SetAnimAction(ANIM_ACTION_NONE, 0);
    }
    else if (eAnimGroup != ANIM_GROUP_NONE)
    {
        NiNode* obj3D = (NiNode*)apRefObject->Get3D();
        NiNode* pobj;
        if (obj3D && (pobj = obj3D->IsNode()) && pobj->GetAt(0) && pobj->GetAt(0)->GetControllers())
        {
            NiControllerManager* pmanager = NiDynamicCast(NiControllerManager, pobj->GetAt(0)->GetControllers());
            if (!pmanager)
                pmanager = NiDynamicCast(NiControllerManager, pobj->GetControllers());
            if (pmanager)
            {
                NiControllerSequence* pSequence = pmanager->GetSequenceByName(animGroupInfo[eAnimGroup].pName);
                if (pSequence)
                {
                    for (UInt32 n = 0; n < pmanager->m_kSequenceArray.m_usSize; n++)
                    {
                        NiControllerSequence* pdisableSeq = pmanager->m_kSequenceArray.m_pBase[n];
                        if (_stricmp(pdisableSeq->GetName(), animGroupInfo[0].pName))
                            pdisableSeq->Deactivate(0.0f, false);
                    }
                    if (iFlags)
                        pmanager->BlendFromPose(pSequence, 0.0f, (float)(iFlags * 0.1f), 0, 0);
                    else
                        pmanager->ActivateSequence(pSequence, 0, false, 1.0f, 0.0f, 0);
                    pSequence->SetOffset(-NI_INFINITY);
                    pmanager->m_uFlags |= 8;
                }
                else
                    Warning("PlayGroup Error: Sequence '%s' not found for '%s' (%08X).", animGroupInfo[eAnimGroup].pName,
                        apRefObject->GetFullName(), apRefObject->GetFormID());
            }
            else
                Warning("PlayGroup Error: No NiControllerManager found for '%s' (%08X).", apRefObject->GetFullName(),
        apRefObject->GetFormID());
        }
        else
            Warning("PlayGroup Error: No 3d or controllers found for '%s' (%08X).", apRefObject->GetFullName(),
    apRefObject->GetFormID());
    }
    apRefObject->SetAltered(true);
    return true;
}

extern SettingT<GameSettingCollection> iCombatHighPriorityModifier;
// Starts combat between the reference and a target actor at a priority above its current first target: guards
// raise the alarm instead, and an actor in conversation refuses unless the target is the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00514660 XB1.2.1 0x82250468 PC1.2 0x005148C0 PC1.1 0x00509C30 PC1.0 0x0050A0B0 XB1.0 ?.
bool Script::StartCombatFunction(SCRIPT_FUNCTION_ARGS)
{
    Actor* pTarget = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    if (!apRefObject)
        return true;
    Actor* pAttacker = dynamic_cast<Actor*>(apRefObject);
    if (!pAttacker || pAttacker->IsDead(false) || !pTarget || pTarget->IsDead(false) || !pAttacker->GetCurrentAIProcess() || !pTarget->GetCurrentAIProcess())
        return true;
    if (pAttacker->IsinDialogue())
    {
        if (pTarget != pPlayer)
        {
            Warning("  %s is in conversation so will not go into combat. Do not put startcombat in the dialogue results",
                pAttacker->GetFullName());
            return true;
        }
    }
    if (pTarget == pPlayer && pPlayer->IsSleepingorResting())
    {
        pPlayer->SetSleeping(0, true);
        g_processManager.RemoveActorFromTempChangeList(pAttacker);
    }
    bool bagressor = false;
    if (!pAttacker->IsActoraGuard())
        bagressor = true;
    SInt32 ipriority = iCombatHighPriorityModifier.uValue.i;
    if (pAttacker->GetCombatController())
    {
        BSSimpleList<CombatTarget*>* plist = pAttacker->GetCombatController()->pTargetList;
        if (plist && plist->GetItem())
            ipriority = plist->GetItem()->GetPriority() + 0x14;
    }
    if ((!pAttacker->IsInCombat(true)
            || (pAttacker->GetCombatController() && !pAttacker->GetCombatController()->IsActoraCombatTarget(pTarget)))
        && pAttacker->GetCurrentAIProcess())
        pAttacker->GetCurrentAIProcess()->EnterCombat(pAttacker, pTarget, 1, false, 0, bagressor, 0, 1, 0, 1);
    if (pAttacker->GetCombatController())
    {
        BSSimpleList<CombatTarget*>* plist = pAttacker->GetCombatController()->pTargetList;
        if (((BSSimpleList<CombatTarget*>*)plist)->CountItems() == 1)
        {
            CombatTarget* pFirst = plist->m_item;
            if (pFirst->pTargetActor == pTarget && !pFirst->bHighPriority)
            {
                pFirst->SetPriority(ipriority);
                plist->m_item->bHighPriority = 1;
            }
        }
        else
        {
            for (; plist; plist = plist->m_pkNext)
            {
                CombatTarget* ptarget = plist->m_item;
                if (ptarget && ptarget->pTargetActor == pTarget)
                {
                    if (ptarget->GetPriority() != ipriority)
                    {
                        ptarget->SetPriority(ipriority);
                        CombatController* pController = pAttacker->GetCombatController();
                        pController->pTargetList->Sort(CombatController::TargetListCompareFn);
                    }
                    break;
                }
            }
        }
    }
    if (!bagressor)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: set regardless of target
        pPlayer->bBeingChased = true;
#else
        if (pTarget == pPlayer)
            pPlayer->bBeingChased = true;
#endif
        pAttacker->GetCurrentAIProcess()->GuardCallforHelp(pAttacker, pTarget);
    }
    if (pAttacker->GetCombatController())
    {
        pAttacker->FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('LMHC'), 1);
        if (!pAttacker->GetCurrentAIProcess()->GetCurrentPackageSpell())
            pAttacker->FindASpellToUse(POTYPE_SPELL_SELF, (MagicSystem::EffectID)('IVNI'), 1);
        if (pAttacker->GetCurrentAIProcess()->GetCurrentPackageSpell())
            static_cast<MagicCaster*>(pAttacker)->CastSpell((MagicItem*)pAttacker->GetCurrentAIProcess()->GetCurrentPackageSpell(),
                static_cast<MagicTarget*>(pAttacker), 0);
    }
    return true;
}

// Plays the visuals of a magic effect on a reference: as a hit effect on its 3D, or as a standalone effect in its cell
// facing its heading when it has no 3D.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00512CA0 XB1.2.1 0x822607C0 PC1.2 0x00512DF0 PC1.1 0x005062C0 PC1.0 0x005066E0 XB1.0 ?.
bool Script::PlayMagicEffect(SCRIPT_FUNCTION_ARGS)
{
    EffectSetting* peffectSetting = 0;
    float ftime = -1.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &peffectSetting, &ftime))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer;
    TESObjectCELL* pcell = apRefObject->GetParentCell();
    if (!tes->IsCellLoaded(pcell, false))
        return true;
    if (!apRefObject->Get3D())
    {
        NiPoint3 rotation = apRefObject->GetData()->Angle;
        NiPoint3 location = apRefObject->GetLocationOnReference();
        float fAngle = -rotation.z;
        NiPoint3 direction(-sin(fAngle), cos(fAngle), 0.0f);
        SInt32 quad = apRefObject->GetParentCell()->GetQuadForRef(apRefObject);
        NiNode* pparentnode = apRefObject->GetParentCell()->QuadNodeChild(quad, TESObjectCELL::QNC_ACTIVE);
        BSTempEffectParticle* pSpray = new BSTempEffectParticle(apRefObject->GetParentCell(), 1.0f, pparentnode,
            peffectSetting->GetModel(), direction, location, 1.0f, 0);
        pSpray->PlaySequence("SpecialIdle_HitEffect");
        g_processManager.AddTempEffect((BSTempEffect*)pSpray);
        if (m_bSystemOutput)
        {
            if (apRefObject->GetFullName())
                Interface::PrintLine("Visual effect has been applied to %s", apRefObject->GetFullName());
            else
                Interface::PrintLine("Visual effect has been applied to reference");
        }
        return true;
    }
    else
    {
        MagicModelHitEffect* pHit;
        if (peffectSetting && peffectSetting->TESModel::GetModelLength() > 0
            && (pHit = new MagicModelHitEffect(apRefObject, peffectSetting->GetModel(), ftime)) != 0)
        {
            if (!pHit->Init())
            {
                delete pHit;
            }
            else
            {
                g_processManager.AddTempEffect(pHit);
                if (m_bSystemOutput)
                {
                    if (apRefObject->GetFullName())
                        Interface::PrintLine("Visual effect has been applied to %s", apRefObject->GetFullName());
                    else
                        Interface::PrintLine("Visual effect has been applied to reference");
                }
                return true;
            }
        }
    }
    if (m_bSystemOutput)
    {
        if (apRefObject->GetFullName())
            Interface::PrintLine("Visual effect initialization failed for %s", apRefObject->GetFullName());
        else
            Interface::PrintLine("Visual effect initialization failed for reference");
    }
    return true;
}

extern SettingT<GameSettingCollection> sPlural;
// GLOBAL PC1.2.1 0x00A379B4 XB1.2.1 0x82A7A844 PC1.2 0x00A37A3C PC1.1 0x00A06898 PC1.0 0x009F5B50 XB1.0 ?. Name src: inferred
extern const float g_fTwo;
// Removes a count of an item (a levelled item resolves to the one held) from the reference. An actor loses at most
// what it has, takes the worn item off first (dispelling its enchantment), and the player is told; otherwise the
// process of an actor that wore it is updated.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00513810 XB1.2.1 0x822484B8 PC1.2 0x00513A70 PC1.1 0x00508DF0 PC1.0 0x00509270 XB1.0 ?.
bool Script::RemoveItemFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pItem = 0;
    SInt32 iCount = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pItem, &iCount))
        return false;
#ifdef VIBLIVION_OBSE
    if (apRefObject)
        OBSEHooks::InvalidateInventoryRefs(apRefObject, pItem);
#endif
    if (apRefObject)
    {
    TESLevItem* pleveled = dynamic_cast<TESLevItem*>(pItem);
    if (pleveled)
    {
        InventoryChanges* pchanges = apRefObject->GetExtra()->GetContainerChanges();
        if (pchanges)
            pItem = pchanges->GetLeveledCalculatedBaseObject(pleveled);
    }
    Actor* pactor = dynamic_cast<Actor*>(apRefObject);
    if (pactor)
    {
        double iActualCount = iCount;
        GetItemCountConditionFunction(apRefObject, pItem, 0, iActualCount);
        if (iActualCount < iCount)
            iCount = (SInt32)iActualCount;
        ExtraDataList* pextra = 0;
        if (pactor->WearingObject((TESBoundObject*)pItem))
        {
            TESActorBase* pBase = pactor->GetActorBase(0);
            InventoryChanges* pchanges = InventoryChanges::GetInventoryChanges(apRefObject, pBase ? static_cast<TESContainer*>(pBase) : NULL);
            if (pchanges)
            {
                pextra = pchanges->WearingObject((TESBoundObject*)pItem, false);
                if (pextra)
                    pextra->SetCanNotWear(false);
            }
        }
        if (iCount > 0)
        {
        bool bworn = pactor->WearingObject((TESBoundObject*)pItem);
        if (bworn)
            pactor->MagicTarget::Dispel((TESBoundObject*)pItem, true);
        pactor->RemoveItem((TESBoundObject*)pItem, pextra, iCount, 0, 0, 0, 0, 0, 1, 0);
        if (pactor == pPlayer)
        {
            BSStringT<char> pstring;
            if (iCount > 1)
                pstring.SPrintF("%i %s%s %s", iCount, TESFullName::GetFullName(pItem), sPlural.uValue.str,
                    sRemoveItemfromInventory.uValue.str);
            else
                pstring.SPrintF("%s %s", TESFullName::GetFullName(pItem), sRemoveItemfromInventory.uValue.str);
            char icon[0x104];
            sprintf(icon, "%s\\%s", "Icons", TESTexture::GetTextureName(pItem, pPlayer));
            Interface::ShowNotify(pstring.m_data, 2.0f, (const char*)icon, (const char*)pPlayer->GetPickUpSoundName((TESBoundObject*)pItem, 0, 0));
            Interface::UpdateInventory(0);
        }
        else if (bworn && pactor->GetCurrentAIProcess() && pactor->Get3D())
        {
            pactor->GetCurrentAIProcess()->ProcessRemoveWorn(pactor, 0);
        }
        }
    }
    else
        apRefObject->RemoveItem((TESBoundObject*)pItem, 0, iCount, 0, 0, 0, 0, 0, 1, 0);
    }
    return true;
}

typedef bool (*ScriptExecuteFn)(SCRIPT_FUNCTION_ARGS);

extern SettingT<GameSettingCollection> sDone;
// Shows a message box with a formatted message and up to ten buttons ("Done" when none), remembering the calling
// reference (or script) for the button result.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00513280 XB1.2.1 0x82247CD0 PC1.2 0x005134E0 PC1.1 0x005088D0 PC1.0 0x00508D50 XB1.0 ?.
bool Script::MessageBoxFunction(SCRIPT_FUNCTION_ARGS)
{
    char pMessage[0x200];
    double dValues[10];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pMessage))
        return false;
    SInt16 sVarCount = *(SInt16*)(apCompiledParams + auiOffset);
    auiOffset += 2;
    memset(dValues, 0, sizeof(dValues));
    for (SInt16 n = 0; n < sVarCount; n++)
    {
        dValues[n] = 0.0;
        if (!GetValue(dValues[n], apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, true))
            return false;
    }
    BSStringT<char> kMessage;
    kMessage.SPrintF(pMessage, dValues[0], dValues[1], dValues[2], dValues[3], dValues[4], dValues[5], dValues[6], dValues[7],
        dValues[8], dValues[9]);
    SInt16 sButtonCount = *(SInt16*)(apCompiledParams + auiOffset);
    auiOffset += 2;
    BSStringT<char> cButtons[10];
    for (SInt16 n = 0; n < sButtonCount; n++)
    {
        if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                apContainer, apScript, apScriptLocals, pMessage))
            return false;
        cButtons[n].Set(pMessage, 0);
    }
    if (sButtonCount < 1)
        cButtons[0].Set(sDone.uValue.str, 0);
    if (apRefObject && !apRefObject->GetTemporary())
        Script::m_iButtonOwner = apRefObject->GetFormID();
    else if (apScript)
        Script::m_iButtonOwner = apScript->GetFormID();
    else
        return false;
    Script::m_cButtonValue = -1;
    Interface::CreateMessageMenu(kMessage.m_data, Script::HandleMessageMenu, 0, cButtons[0].m_data, cButtons[1].m_data, cButtons[2].m_data,
        cButtons[3].m_data, cButtons[4].m_data, cButtons[5].m_data, cButtons[6].m_data, cButtons[7].m_data,
        cButtons[8].m_data, cButtons[9].m_data, (const char*)0);
    return true;
}

// Advances a player skill a number of times as if trained: the skill uses, base value, advance counts, specialization
// and attribute uses; then tells the player (with the level-up hint once ten major skill advances are due), shows
// the new mastery level and refreshes the power attacks of combat skills.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050D020 XB1.2.1 0x8225F7B8 PC1.2 0x0050D170 PC1.1 0x00500CB0 PC1.0 0x005011A0 XB1.0 ?.
bool Script::ModPCSkillFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iActorValueIndex = 0;
    SInt32 iValue = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iActorValueIndex, &iValue))
        return false;
    TESSkill* apSkill = pDataHandler->GetSkill(ActorValue::ToArrayIndex(ActorValue::SKILL, (ActorValue::Index)iActorValueIndex));
    if (!apSkill)
        return true;
#ifdef VIBLIVION_OBSE
    if (iValue)
        OBSEHooks::ScriptedSkillUp(apSkill->GetIndex(), iValue);  // OBSE's OnScriptedSkillUp event
#endif
    SInt32 eoldlevel = pPlayer->GetSkillLevel(apSkill->GetIndex());
    SInt32 iOldAdvances = pPlayer->iSkillAdvanceCount;
    SkillLevel::Value ecurrentlevel = (SkillLevel::Value)eoldlevel;
    for (; iValue; iValue--)
    {
        float fskillUsage = pPlayer->GetSkillUsage(apSkill->GetIndex());
        pPlayer->SetSkillUsage(apSkill->GetData()->eIndex, fskillUsage - pPlayer->GetSkillAdvancementUses(apSkill));
        UInt32 uiAV = apSkill->GetData()->eIndex;
        pPlayer->PlayerCharacter::SetActorValue((ActorValue::Index)uiAV, (SInt32)(pPlayer->GetBaseActorValue((ActorValue::Index)uiAV) + 1));
        ecurrentlevel = (SkillLevel::Value)pPlayer->GetSkillLevel(apSkill->GetIndex());
        pPlayer->fSkillLevels[apSkill->GetData()->eIndex - 0xC]++;
        pPlayer->AdvanceSpecializationUses(apSkill->GetData()->eSpecialization);
        pPlayer->AdvanceAttributeSkillCount((ActorValue::Index)apSkill->GetData()->eAttribute);
        if (pPlayer->GetClass()->IsMajorSkill((ActorValue::Index)apSkill->GetData()->eIndex))
            pPlayer->iSkillAdvanceCount++;
    }
    HUDMainMenu* phudMainMenu = 0;
    Tile* phudMainTile = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (phudMainTile)
        phudMainMenu = dynamic_cast<HUDMainMenu*>(phudMainTile->GetMenu());
    char acMessage[500];
    if (iOldAdvances != pPlayer->iSkillAdvanceCount && pPlayer->iSkillAdvanceCount >= 10 && !phudMainMenu->IsLevelUpIconVisible())
    {
        const char* pSkillName = apSkill->GetSkillName();
        sprintf(acMessage, "%s %s %s.  %s", sYour.String(), pSkillName, sSkillIncreased.String(), sMeditate.String());
        Interface::ShowText(acMessage, 0, 1, 4.0f);
        AudioManager* pAudio = appMain->GetAudioManager();
        if (pAudio)
        {
            TESGameSoundHandle* pSound = pAudio->GetSoundHandleByEditorName("UIStatsSkillUp", 0x121, true);
            pSound->Play(false);
            if (pSound)
                delete pSound;
        }
        pPlayer->bReadyToLevelUp = true;
    }
    else
    {
        sprintf(acMessage, "%s %s %s.", sYour.String(), apSkill->GetSkillName(), sSkillIncreased.String());
        AudioManager* pAudio = appMain->GetAudioManager();
        if (pAudio)
        {
            TESGameSoundHandle* pSound = pAudio->GetSoundHandleByEditorName("UIStatsSkillUp", 0x121, true);
            pSound->Play(false);
            if (pSound)
                delete pSound;
        }
        Interface::ShowText(acMessage, 0, 1, -1.0f);
    }
    if (ecurrentlevel != eoldlevel)
    {
        Interface::CreateMessageMenu(apSkill->GetLevelText(ecurrentlevel), 0, 1, sOk.uValue.str, (const char*)0);
        UInt32 uiAV = apSkill->GetData()->eIndex;
        if (uiAV == 0xE || uiAV - 0x10 <= 1)
        {
            Animation* panim = pPlayer->GetAnimation(false);
            panim->FreePowerAttacks();
            panim->LoadPowerAttacks(pPlayer, 0);
            panim = pPlayer->GetAnimation(true);
            panim->FreePowerAttacks();
            panim->LoadPowerAttacks(pPlayer, 0);
        }
    }
    Interface::UpdateLevelProgression();
    return true;
}

// Console command BetaComment: appends a tab-separated line to the beta comment file with the current time, the
// selected reference's plugin and its last write time, the save name, the reference's base form, cell (with grid
// coordinates for exterior cells) and position, and the quoted comment.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050A400 XB1.2.1 0x82254188 PC1.2 0x0050A550 PC1.1 0x004FACA0 PC1.0 0x004FB190 XB1.0 ?.
bool Script::ExportBetaComment(SCRIPT_FUNCTION_ARGS)
{
    char pstring[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, pstring))
        return false;
    if (!*ScriptCompiler::sBetaCommentFile.uValue.str)
        return false;
    HANDLE fileHandle = CreateFileA(ScriptCompiler::sBetaCommentFile.uValue.str, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return false;
    SetFilePointer(fileHandle, 0, 0, FILE_END);
    DWORD bytesWritten;
    SYSTEMTIME fileTime;
    SYSTEMTIME currentTime;
    char buffer[0x1000];
    GetLocalTime(&currentTime);
    sprintf(buffer, "%d/%d/%d (%02d:%02d)\t", currentTime.wMonth, currentTime.wDay, currentTime.wYear, currentTime.wHour, currentTime.wMinute);
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    if (apRefObject && apRefObject->GetFile(-1))
    {
        sprintf(buffer, "%s\t", apRefObject->GetFile(-1)->GetFilename());
        WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
        apRefObject->GetFile(-1)->GetLastWriteTime(&fileTime);
        sprintf(buffer, "%d/%d/%d (%02d:%02d)\t", fileTime.wMonth, fileTime.wDay, fileTime.wYear,
            fileTime.wHour, fileTime.wMinute);
        WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    }
    else
    {
        sprintf(buffer, "\t\t");
        WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    }
    sprintf(buffer, "%s\t", computerName);
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    sprintf(buffer, "%s\t", apRefObject->GetObjectReference()->GetFormEditorID());
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    TESObjectCELL* pCell = apRefObject->GetParentCell();
    if (!pCell->GetInterior())
        sprintf(buffer, "%s (%d,%d)\t", pCell->GetFormEditorID(), pCell->GetDataX(), pCell->GetDataY());
    else
        sprintf(buffer, "%s\t", pCell->GetFormEditorID());
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    sprintf(buffer, "%.0f\t", ((NiPoint3*)&apRefObject->GetLocationOnReference())->x);
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    sprintf(buffer, "%.0f\t", ((NiPoint3*)&apRefObject->GetLocationOnReference())->y);
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    sprintf(buffer, "%.0f\t", ((NiPoint3*)&apRefObject->GetLocationOnReference())->z);
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    sprintf(buffer, "\"%s\"\t", pstring);
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    sprintf(buffer, "\r\n");
    WriteFile(fileHandle, buffer, strlen(buffer), &bytesWritten, 0);
    CloseHandle(fileHandle);
    Interface::PrintLine("BetaComment added");
    return true;
}

// Console command DUMPTEXTUREPALETTE: prints the texture memory in use and every source texture in the palette that
// is referenced outside the palette, sorted by file name ("f"), size ("s") or reference count ("c"), with warnings
// forced on while it prints.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007C6A20 XB1.2.1 ? PC1.2 F0x007D5500 PC1.1 F0x008655B0 PC1.0 F0x00506FE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00515330 XB1.2.1 0x82254AB0 PC1.2 0x00515590 PC1.1 0x0050A790 PC1.0 0x0050AC10 XB1.0 ?.
bool Script::DumpTexturePalette(SCRIPT_FUNCTION_ARGS)
{
    char acSort[0x200];
    SInt32 iSort;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, acSort))
        acSort[0] = 0;
    switch (acSort[0])
    {
    case 'c':
        iSort = 3;
        break;
    case 'f':
        iSort = 1;
        break;
    case 's':
        iSort = 2;
        break;
    default:
        iSort = 0;
        break;
    }
    bool bWarnings = MessageHandler::QDisableWarningMessageBox();
    MessageHandler::SetDisableWarningMessageBox(true);
    Warning("<<< DUMPTEXTUREPALETTE results");
    char acSize[0x100];
    UInt32 uiMemory = g_sourceTextureMemory + g_uiDepthStencilMemory;
    acSize[0] = 0;
    if (uiMemory >= 0x100000)
        sprintf(acSize, "%.2f Mb", (float)uiMemory * (1.0f / 1048576.0f));
    else if (uiMemory >= 0x400)
        sprintf(acSize, "%.2f Kb", (float)uiMemory * (1.0f / 1024.0f));
    else
        sprintf(acSize, "%i b", uiMemory);
    Warning("Textures in Palette : %d : %s", spTexturePalette->pHash->GetCount(), acSize);
    NiPointer<NiTexture> spTexture;
    void* pMapPos = spTexturePalette->pHash->GetFirstPos();
    NiTPointerList<NiPointer<NiSourceTexture> > kSorted;
    while (pMapPos)
    {
        const char* pKey;
        spTexturePalette->pHash->GetNext(pMapPos, pKey, spTexture);
        // Skip textures nothing but the palette (and this loop) holds.
        if (!spTexture)
            continue;
        NiTexture* pTexture = spTexture;
        UInt32 uiRefCount = pTexture->GetRefCount();
        if (!uiRefCount || uiRefCount == 2)
            continue;
        NiPointer<NiSourceTexture> spSource = pTexture->IsKindOf(&NiSourceTexture::ms_RTTI) ? (NiSourceTexture*)pTexture : 0;
        UInt32 uiSize = ((NiDX9SourceTextureData*)spSource->GetRendererData())->m_uiMemorySize;
        NiTPointerList<NiPointer<NiSourceTexture> >::NiTListIterator kPos = kSorted.GetHeadPos();
        NiPointer<NiSourceTexture> spOther;
        NiTPointerList<NiPointer<NiSourceTexture> >::NiTListIterator kInsert = 0;
        if (iSort > 0)
        {
            while (kPos)
            {
                NiTPointerList<NiPointer<NiSourceTexture> >::NiTListIterator kCurrent = kPos;
                spOther = kSorted.GetNext(kPos);
                if (!spOther)
                    continue;
                if (iSort == 1)
                {
                    if (strcmp(spSource->m_pcPlatformFilename, spOther->m_pcPlatformFilename) > 0)
                        continue;
                }
                else if (iSort == 2)
                {
                    if (uiSize > ((NiDX9SourceTextureData*)spOther->GetRendererData())->m_uiMemorySize)
                        continue;
                }
                else if (!(iSort == 3))
                {
                    continue;
                }
                else
                {
                    if (spSource->GetRefCount() > spOther->GetRefCount())
                        continue;
                }
                kInsert = kCurrent;
                break;
            }
        }
        if (kInsert)
            kSorted.InsertBefore(kInsert, spSource);
        else
            kSorted.AddTail(spSource);
    }
    NiTPointerList<NiPointer<NiSourceTexture> >::NiTListIterator kPos = kSorted.GetHeadPos();
    NiPointer<NiSourceTexture> spEntry;
    while (kPos)
    {
        spEntry = kSorted.GetNext(kPos);
        if (!spEntry)
            continue;
        char acEntrySize[0x100];
        acEntrySize[0] = 0;
        float fSize = (float)((NiDX9SourceTextureData*)spEntry->GetRendererData())->m_uiMemorySize;
        if (fSize >= 1024.0f)
        {
            fSize = (float)(fSize * (1.0f / 1024.0f));
            if (fSize >= 1024.0f)
                sprintf(acEntrySize, "%.2f Mb", fSize * (1.0f / 1024.0f));
            else
                sprintf(acEntrySize, "%.2f Kb", fSize);
        }
        else
            sprintf(acEntrySize, "%.2f b", fSize);
        switch (iSort)
        {
        case 2:
            Warning("  s %s : c %i : f %s", acEntrySize, spEntry->GetRefCount() - 3, spEntry->GetPlatformSpecificFilename());
            break;
        case 3:
            Warning("  c %i : s %s : f %s", spEntry->GetRefCount() - 3, acEntrySize, spEntry->GetPlatformSpecificFilename());
            break;
        default:
            Warning("  f %s : c %i : s %s", spEntry->GetPlatformSpecificFilename(), spEntry->GetRefCount() - 3, acEntrySize);
            break;
        }
    }
    kSorted.RemoveAll();
    Warning(">>> DUMPTEXTUREPALETTE results");
    MessageHandler::SetDisableWarningMessageBox(bWarnings);
    return true;
}

// Console command that finds the full path from the player to the selected reference across load doors and prints
// each leg (the distance walked in each cell or worldspace and the door taken, with its lock, disabled and minimal-use
// flags), then the total distance and the estimated travel time, and draws a line to the first leg's end for 30
// seconds. The argument sets the three pathing debug flags for the search.
// FUNCTION PC1.2.1 F0x007C16B0 XB1.2.1 ? PC1.2 F0x007D5470 PC1.1 F0x006A0450 PC1.0 F0x006CD4C0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00510E60 XB1.2.1 0x82251A30 PC1.2 0x00510FB0 PC1.1 0x0050A100 PC1.0 0x0050A580 XB1.0 ?.
bool Script::CalcLowPathToPointFunction(SCRIPT_FUNCTION_ARGS)
{
    SInt32 iignorelocks = 0;
    SInt32 iallowdisabled = 0;
    SInt32 iignoreminuse = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &iignorelocks, &iallowdisabled, &iignoreminuse))
        return false;
    bool boldlocks = AStarWorld::GetIgnoringLocks();
    bool bolddisabled = AStarWorld::GetAllowDisabledDoors();
    bool boldminuse = AStarWorld::GetIgnoreMinimalUse();
    AStarWorld::SetIgnoringLocks(iignorelocks != 0);
    AStarWorld::SetAllowDisabledDoors(iallowdisabled != 0);
    AStarWorld::SetIgnoreMinimalUse(iignoreminuse != 0);
    if (apRefObject && pPlayer)
    {
        BSSimpleList<TESObjectREFR*> doorlist;
        if (AStarWorld::BuildFullPath((TESForm*)pPlayer->GetSpace(), pPlayer->GetLocationOnReference(),
                (TESForm*)apRefObject->GetSpace(), apRefObject->GetLocationOnReference(), &doorlist, pPlayer))
        {
            float ftotaldist = 0.0f;
            NiPoint3 lastcoord = NiPoint3::ZERO;
            NiPoint3 firstcoord = pPlayer->GetLocationOnReference();
            TESForm* plastspace = (TESForm*)pPlayer->GetSpace();
            if (!doorlist.IsEmpty())
            {
                lastcoord = doorlist.m_item->GetLocationOnReference();
                BSSimpleList<TESObjectREFR*>* plist = &doorlist;
                do
                {
                    TESObjectREFR* pdoor = plist->m_item;
                    if (!pdoor)
                        continue;
                    DoorTeleportData* ptel = pdoor->GetTeleport();
                    TESForm* ptelspace = (TESForm*)ptel->GetLinkedDoor()->GetSpace();
                    const NiPoint3* pDoorPos = (NiPoint3*)&pdoor->GetLocationOnReference();
                    float fdist = (*pDoorPos - firstcoord).Length();
                    ftotaldist += fdist;
                    BSStringT<char> flagtext;
                    if (pdoor->GetLock() && pdoor->GetLock()->IsLocked())
                        flagtext.operator+=("-Locked");
                    if (pdoor->GetDisabled() || ptel->GetLinkedDoor()->GetDisabled())
                        flagtext.operator+=("-Disabled");
                    if (((TESObjectDOOR*)pdoor->GetObjectReference())->IsMinimalUse()
                        || ((TESObjectDOOR*)ptel->GetLinkedDoor()->GetObjectReference())->IsMinimalUse())
                        flagtext.operator+=("-MinUse");
                    char spacetype[0x104];
                    char spacetext[0x104];
                    if (plastspace->GetFormType() == WRLD_ID)
                        _snprintf(spacetype, 0x104, "worldspace");
                    else if (plastspace->GetFormType() == CELL_ID)
                        _snprintf(spacetype, 0x104, "interior cell");
                    else
                        _snprintf(spacetype, 0x104, "UNKNOWN");
                    _snprintf(spacetext, 0x104, "%s '%s' (%08X)", spacetype, plastspace->GetFormEditorID(), plastspace->GetFormID());
                    Interface::PrintLine("- Travel %.0f units in %s.", fdist, spacetext);
                    if (flagtext.m_data)
                        Interface::PrintLine("- Activate Door '%s' (%08X). (%s)", pdoor->GetFormEditorID(), pdoor->GetFormID(),
                            flagtext.m_data);
                    else
                        Interface::PrintLine("- Activate Door '%s' (%08X).", pdoor->GetFormEditorID(), pdoor->GetFormID());
                    plastspace = ptelspace;
                    firstcoord = ptel->GetTeleportPosition();
                } while ((plist = plist->m_pkNext) != 0);
            }
            else
                lastcoord = apRefObject->GetLocationOnReference();
            float fdist = (apRefObject->GetLocationOnReference() - firstcoord).Length();
            char acSpaceType[0x104];
            char acSpace[0x104];
            if (plastspace->GetFormType() == WRLD_ID)
                _snprintf(acSpaceType, 0x104, "worldspace");
            else if (plastspace->GetFormType() == CELL_ID)
                _snprintf(acSpaceType, 0x104, "interior cell");
            else
                _snprintf(acSpaceType, 0x104, "UNKNOWN");
            _snprintf(acSpace, 0x104, "%s '%s' (%08X)", acSpaceType, plastspace->GetFormEditorID(), plastspace->GetFormID());
            Interface::PrintLine("- Travel %.0f units in %s.", fdist, acSpace);
            Interface::PrintLine("- Walk to coord (%.0f, %.0f, %.0f).", apRefObject->GetLocationOnReference().x,
                apRefObject->GetLocationOnReference().y, apRefObject->GetLocationOnReference().z);
            ftotaldist = fdist + ftotaldist;
            TESGlobal* ptimescale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
            float ftime = (float)(ftotaldist / pPlayer->GetCurrentSpeed());
            ftime = ftime / 3600.0f;
            float fScale = ptimescale->GetValue();
            Interface::PrintLine("--Total distance: %.0f units.", ftotaldist);
            Interface::PrintLine("--Estimated Travel Time: %.2f game hours.", (float)(ftime * fScale));
            NiColorA kEndColor(1.0f, 0.0f, 1.0f, 0.0f);
            NiColorA kStartColor(1.0f, 0.0f, 1.0f, 0.0f);
            NiAVObject* pLine = MakeLine(pPlayer->GetLocationOnReference(), kStartColor, lastcoord, kEndColor);
            pLine->AttachProperty(TESPathGrid::GetVertexColorProperty());
            tes->AddTempDebugObject(pLine, 30.0f);
        }
        else
            Interface::PrintLine("No Path found.");
        doorlist.RemoveAll();
    }
    AStarWorld::SetIgnoringLocks(boldlocks);
    AStarWorld::SetAllowDisabledDoors(bolddisabled);
    AStarWorld::SetIgnoreMinimalUse(boldminuse);
    return true;
}

// Console command that places copies of a form around the reference: at a distance in front of, behind, left or right
// of it (by the reference's 3D rotation), then spread over a ring of eight points around that spot, each dropped back
// along a pick ray by the form's bound size when the ray hits something. A leveled creature spawns its current list.
// Returns the form ID of the last reference placed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00514B50 XB1.2.1 0x82253450 PC1.2 0x00514DB0 PC1.1 0x00507CD0 PC1.0 0x00508150 XB1.0 ?.
bool Script::PlaceAtMeFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObject* pItem = 0;
    SInt32 iCount = 1;
    SInt32 iDistance = 0;
    SInt32 iDirection = 0;
    afReturnValue = 0.0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &pItem, &iCount, &iDistance, &iDirection))
        return false;
    TESObjectREFR* pplacedref = 0;
    if (!apRefObject)
        return true;
    NiPoint3 rotation = apRefObject->GetData()->Angle;
    NiPoint3 pos = apRefObject->GetLocationOnReference();
    NiMatrix3 rotMatrix;
    if (iDistance)
    {
        if (NiNode* obj3D = (NiNode*)apRefObject->Get3D())
        {
            rotMatrix = obj3D->GetLocalTransform().m_Rotate;
            pos = obj3D->GetLocalTransform().m_Translate;
            NiPoint3 kDir(0.0f, 0.0f, 0.0f);
            switch (iDirection)
            {
            case 2:
            case 3:
                kDir.x = rotMatrix.GetEntry(0, 0);
                kDir.y = rotMatrix.GetEntry(1, 0);
                kDir.z = rotMatrix.GetEntry(2, 0);
                break;
            default:
                kDir.x = rotMatrix.GetEntry(0, 1);
                kDir.y = rotMatrix.GetEntry(1, 1);
                kDir.z = rotMatrix.GetEntry(2, 1);
                break;
            }
            kDir *= (float)iDistance;
            switch (iDirection)
            {
            case 1:
            case 2:
                pos -= kDir;
                break;
            default:
                pos += kDir;
                break;
            }
        }
    }
    // The spot itself, then eight points on a ring around it starting at a random angle.
    NiPoint3 pointArray[9];
    pointArray[0] = pos;
    float ang = (float)(Random() * 0.78539819 / 32767.0);
    float fRingOffset = 0.0f;
    float fRingZ = (float)(fRingOffset * 100.0);
    double dX = pos.x;
    double dY = pos.y;
    for (SInt32 i = 1; i < 9; i++)
    {
        float fSin = NiSin(ang);
        float fCos = NiCos(ang);
        float fOffX = (float)(fCos * 100.0);
        float fOffY = (float)(fSin * 100.0);
        fOffX = (float)(fOffX + dX);
        fOffY = (float)(fOffY + dY);
        pointArray[i] = NiPoint3(fOffX, fOffY, fRingZ + pos.z);
        ang = (float)(ang + 0.78539819);
    }
    if (pItem->GetFormType() == LVLC_ID)
    {
        TESLevCreature* plevcrea = (TESLevCreature*)pItem;
        TESContainer tempcont;
        plevcrea->CalculateCurrentFormList(pPlayer->GetLevel(), iCount, &tempcont);
        if (g_formHeap.IsMemoryLow(0))
            plevcrea->TryToFindExistingObjectsForContainer(&tempcont);
        for (BSSimpleList<ContainerObject*>* pcontlist = tempcont.GetObjectList(); pcontlist; pcontlist = pcontlist->m_pkNext)
        {
            if (pcontlist->IsEmpty())
                break;
            ContainerObject* pCO = pcontlist->m_item;
            if (!pCO || !pCO->pObj)
                continue;
            while (pCO->i_count > 0)
            {
                pplacedref = pDataHandler->CreateReferenceAtLocation(pCO->pObj, pos, rotation,
                    apRefObject->GetParentCell(), apRefObject->GetWorldSpace(), 0);
                if (pplacedref)
                {
                    pplacedref->SetTemplateActorBase(plevcrea->GetTemplateActorBase());
                    pplacedref->SetLeveledCreature(true);
                }
                pCO->i_count--;
            }
        }
    }
    else
    {
        SInt32 index = 0;
        for (SInt32 i = 0; i < iCount; i++)
        {
            bhkPickData pd;
            pd.m_filterInfo = 0x3001B;
            NiPoint3 from = apRefObject->GetLocationOnReference();
            from.z = from.z + 64.0;
            NiPoint3 to = pointArray[index];
            to.z = to.z + 64.0;
            hkVector4 kFrom;
            kFrom(0) = NI2HK(from.x);
            kFrom(1) = NI2HK(from.y);
            kFrom(2) = NI2HK(from.z);
            pd.m_from = kFrom;
            pd.SetLength(hkVector4Zero);
            hkVector4 kTo;
            kTo(0) = NI2HK(to.x);
            kTo(1) = NI2HK(to.y);
            kTo(2) = NI2HK(to.z);
            pd.m_to = kTo;
            if (from != to)
                tes->Pick(pd);
            if (pd.m_rootCollidable)
            {
                NiPoint3 delta = to - from;
                delta.Unitize();
                float fBound = TESModel::GetModelBoundSize(pItem);
                NiPoint3 moveVec;
                moveVec.x = delta.x * fBound;
                moveVec.y = delta.y * fBound;
                moveVec.z = fBound * delta.z;
                pos.x = to.x - moveVec.x;
                pos.y = to.y - moveVec.y;
                pos.z = to.z - moveVec.z;
            }
            else
                pos = to;
            pos.z = apRefObject->GetLocationOnReference().z;
            pplacedref = pDataHandler->CreateReferenceAtLocation((TESBoundObject*)pItem, pos, rotation, apRefObject->GetParentCell(),
                apRefObject->GetWorldSpace(), 0);
            if (!pplacedref)
                return false;
            if (++index == 9)
                index = 0;
        }
    }
    if (pplacedref)
    {
        UInt32 iid = pplacedref->GetFormID();
        Script::PutNumericIDInDouble(iid, afReturnValue);
    }
    return true;
}

class WaterShaderHeightMap;
// Whether the water debug values override the water settings.

// Console command that sets a water shader value by name (or lists them with "help", or turns the override off with
// "off"). Each value has a range; the wave values only apply to the height map shader and refresh it when they change.
// Values out of range are ignored, except the detail blend, which is always reported.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050D8E0 XB1.2.1 0x82261810 PC1.2 0x0050DA30 PC1.1 0x00501D60 PC1.0 0x00502250 XB1.0 ?.
bool Script::ModifyWaterShader(SCRIPT_FUNCTION_ARGS)
{
    float value = 0.0f;
    char input[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
            apScriptLocals, input, &value))
        return false;
    if (!_stricmp(input, "velocity"))
    {
        if (value >= 0.0f && value <= 100.0f && g_pkWaterShaderHeightMap && WaterShaderHeightMap::fWindVelocity != value)
        {
            WaterShaderHeightMap::fWindVelocity = value;
            g_pkWaterShaderHeightMap->InitializeUtilityBuffers();
            Interface::PrintLine("set water velocity to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "direction"))
    {
        if (value >= 0.0f && value <= 360.0f && g_pkWaterShaderHeightMap && WaterShaderHeightMap::fWindDirection != value)
        {
            WaterShaderHeightMap::fWindDirection = value;
            g_pkWaterShaderHeightMap->InitializeUtilityBuffers();
            Interface::PrintLine("set water direction to %d", (SInt32)value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "amplitude"))
    {
        if (value >= 0.0f && value <= 1000.0f && g_pkWaterShaderHeightMap && WaterShaderHeightMap::fAmplitude != value)
        {
            WaterShaderHeightMap::fAmplitude = value;
            g_pkWaterShaderHeightMap->InitializeUtilityBuffers();
            Interface::PrintLine("set water amplitude to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "frequency"))
    {
        if (value >= 0.0f && value <= 10.0f && g_pkWaterShaderHeightMap && WaterShaderHeightMap::fFrequency != value)
        {
            WaterShaderHeightMap::fFrequency = value;
            g_pkWaterShaderHeightMap->InitializeUtilityBuffers();
            Interface::PrintLine("set water frequency to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "reflectivity"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShader::pVarAmounts.g = value;
            Interface::PrintLine("set water reflectivity amount to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "fresnel"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShader::fFresnelAmount = value;
            Interface::PrintLine("set fresnel term to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "opacity"))
    {
        if (value >= 0.0f && value <= 100.0f)
        {
            WaterShader::pVarAmounts.b = (float)(value / 100.0f);
            Interface::PrintLine("set water opacity to %d", (SInt32)value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "blend"))
    {
        if (value >= 0.0f && value <= 100.0f)
            WaterShader::pVarAmounts.a = (float)(value / 100.0f);
        Interface::PrintLine("set detail texture blend to %d", (SInt32)value);
        TESWaterSystem::bForceWaterSettings = true;
    }
    else if (!_stricmp(input, "scrollx"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            g_afWaterScrollRate[0] = value;
            Interface::PrintLine("set scroll X speed to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "scrolly"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            g_afWaterScrollRate[1] = value;
            Interface::PrintLine("set scroll Y speed to %f", value);
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "help"))
    {
        Interface::PrintLine("velocity ( 0.0 - 100.0 )");
        Interface::PrintLine("direction ( 0 - 360 )");
        Interface::PrintLine("amplitude ( 0.0 - 1000.0 )");
        Interface::PrintLine("frequency ( 0.0 - 10.0 )");
        Interface::PrintLine("reflectivity ( 0.0 - 1.0 )");
        Interface::PrintLine("fresnel ( 0.0 - 1.0 )");
        Interface::PrintLine("opacity ( 0 - 100 )");
        Interface::PrintLine("blend ( 0 - 100 )");
        Interface::PrintLine("scrollx ( 0.0 - 1.0 )");
        Interface::PrintLine("scrolly ( 0.0 - 1.0 )");
    }
    else if (!_stricmp(input, "off"))
    {
        TESWaterSystem::bForceWaterSettings = false;
    }
    else if (!_stricmp(input, "displaceforce"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::WadingVariables.r = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "displacevelocity"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::WadingVariables.g = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "displacefalloff"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::WadingVariables.b = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "displacedampener"))
    {
        if (value >= 0.0f && value <= 20.0f)
        {
            WaterShaderDisplacement::fDamp = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "rainforce"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::RainVariables.r = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "rainvelocity"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::RainVariables.g = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "rainfalloff"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::RainVariables.b = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    else if (!_stricmp(input, "rainsize"))
    {
        if (value >= 0.0f && value <= 1.0f)
        {
            WaterShaderDisplacement::RainVariables.a = value;
            TESWaterSystem::bForceWaterSettings = true;
        }
    }
    return true;
}

// Console command that drops a small copy of the local map around the player into the world for 30 seconds: one
// 17x17 tile per loaded grid square, textured by the cell's map texture and shaded by the land height when the
// argument is set, with a red arrow marking the player's position and heading.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050EF90 XB1.2.1 0x8224A370 PC1.2 0x0050F0E0 PC1.1 0x00506E60 PC1.0 0x005072E0 XB1.0 ?.
bool Script::TestLocalMap(SCRIPT_FUNCTION_ARGS)
{
    SInt32 ifog = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
            apContainer, apScript, apScriptLocals, &ifog))
        return false;
    NiNode* pnode = new NiNode(0);
    NiPoint3 playerpos = pPlayer->GetLocationOnReference();
    SInt32 imapsize = (SInt32)uGridsToLoad.uValue.u;
    SInt32 imaparraysize = imapsize * imapsize;
    SInt32 iMapExtent = imapsize << 6;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    playerpos.z = playerpos.z + 10.0f;
#else
    playerpos.z = playerpos.z + 10.0;
#endif
    float fpossize = ((SeenData*)0)->GetSeenPosSize();
    for (SInt32 itri = 0; itri < imaparraysize; itri++)
    {
        NiPoint3 kNormal;
        kNormal.x = 0.0f;
        kNormal.y = 0.0f;
        kNormal.z = 1.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        double dHalfExtent = iMapExtent * 0.5f;
#else
        double dHalfExtent = iMapExtent * 0.5;
#endif
        float fTileZ = 0.0f;
        SInt32 iColumn = itri % uGridsToLoad.uValue.u;
        SInt32 iRow = itri / uGridsToLoad.uValue.u;
        NiPointer<NiTexture> spmaptex;
        NiPoint3 kOrigin = NiPoint3::ZERO;
        if (pPlayer->GetInterior())
        {
            if (TESObjectCELL* pseencell = pPlayer->GetParentCell())
            {
                NiPoint3 kRotated = playerpos;
                pseencell->AdjustCoordForNorthRotation(playerpos, kRotated, true);
                SInt32 icellx = ((FastFloatToInt(kRotated.x) - 0x800) >> 12) - (imapsize >> 1) + iColumn;
                SInt32 icelly = ((FastFloatToInt(kRotated.y) - 0x800) >> 12) - (imapsize >> 1) + iRow;
                kOrigin = NiPoint3((float)((icellx << 12) + 0x800), (float)((icelly << 12) + 0x800), 0.0f);
                pseencell->GetIntSeenSection(icellx, icelly, false);
                spmaptex = pseencell->GetInteriorLocalMapTexture(icellx, icelly);
            }
        }
        else
        {
            SInt32 icellx = (FastFloatToInt(playerpos.x) >> 12) - (imapsize >> 1) + iColumn;
            SInt32 icelly = (FastFloatToInt(playerpos.y) >> 12) - (imapsize >> 1) + iRow;
            TESWorldSpace* pworld = pPlayer->GetWorldSpace();
            kOrigin = NiPoint3((float)(icellx << 12), (float)(icelly << 12), 0.0f);
            TESObjectCELL* pseencell = pworld ? pworld->GetCellFromCellCoord(icellx, icelly) : 0;
            if (pseencell)
            {
                pseencell->GetSeenData();
                spmaptex = pseencell->GetExteriorLocalMapTexture();
            }
        }
        UInt32 uiVerts = 0x121;
        UInt32 uiIndices = 0x600;
        NiPoint3* pverts = new NiPoint3[uiVerts];
        NiPoint3* pnorm = new NiPoint3[uiVerts];
        NiPoint2* ptex = new NiPoint2[uiVerts];
        NiColorA* pcolor = new NiColorA[uiVerts];
        UInt16* ptrilist = new UInt16[uiIndices];
        for (SInt32 y = 0; y < 0x11; y++)
        {
            SInt32 index = y * 0x11;
            for (SInt32 x = 0; x < 0x11; x++)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pverts[index++] = NiPoint3((float)(x * 4 - 32.0f), (float)(y * 4 - 32.0f), fTileZ);
#else
                pverts[index++] = NiPoint3((float)(x * 4 - 32.0), (float)(y * 4 - 32.0), fTileZ);
#endif
        }
        for (SInt32 iV = 0; iV < 0x11; iV++)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            float fV = (float)(1.0f - (float)iV / 17.0f);
#else
            float fV = (float)(1.0 - (float)iV / 17.0f);
#endif
            SInt32 index = iV * 0x11;
            for (SInt32 iU = 0; iU < 0x11; iU++, index++)
            {
                pnorm[index] = kNormal;
                ptex[index] = NiPoint2((float)iU / 17.0f, fV);
                if (ifog)
                {
                    NiPoint3 worldcoord;
                    worldcoord.x = (float)iU * fpossize;
                    worldcoord.y = fpossize * (float)iV;
                    worldcoord.x = worldcoord.x + kOrigin.x;
                    worldcoord.y = kOrigin.y + worldcoord.y;
                    worldcoord.z = (float)(kOrigin.z + 0.0);
                    float fseenval = TESObjectCELL::GetSeenValue(worldcoord);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    fseenval = fseenval * 0.25f;
#else
                    fseenval = fseenval * 0.25;
#endif
                    pcolor[index] = NiColorA(fseenval, fseenval, fseenval, 0.0f);
                }
                else
                    pcolor[index] = NiColorA::WHITE;
            }
        }
        // Two triangles per quad, the diagonal alternating like a checkerboard.
        UInt32 uiIndex = 0;
        for (SInt32 iV = 0; iV < 0x10; iV++)
        {
            SInt32 iRowParity = iV % 2;
            UInt16 usRow = (UInt16)iV * 0x11;
            UInt16 usNextRow = ((UInt16)iV + 1) * 0x11;
            for (SInt32 iU = 0; iU < 0x10; iU++)
            {
                if (iU % 2 != iRowParity)
                {
                    ptrilist[uiIndex++] = usNextRow + (UInt16)iU;
                    ptrilist[uiIndex++] = (UInt16)iU + usRow;
                    ptrilist[uiIndex++] = (UInt16)iU + usRow + 1;
                    ptrilist[uiIndex++] = (UInt16)iU + usRow + 1;
                    ptrilist[uiIndex++] = usNextRow + (UInt16)iU + 1;
                    ptrilist[uiIndex++] = usNextRow + (UInt16)iU;
                }
                else
                {
                    ptrilist[uiIndex++] = usNextRow + (UInt16)iU + 1;
                    ptrilist[uiIndex++] = usNextRow + (UInt16)iU;
                    ptrilist[uiIndex++] = (UInt16)iU + usRow;
                    ptrilist[uiIndex++] = (UInt16)iU + usRow;
                    ptrilist[uiIndex++] = (UInt16)iU + usRow + 1;
                    ptrilist[uiIndex++] = usNextRow + (UInt16)iU + 1;
                }
            }
        }
        NiTriShape* ptri = new NiTriShape(0x121, pverts, pnorm, pcolor, ptex, 1,
            NiGeometryData::NBT_METHOD_NONE, 0x200, ptrilist);
        pnode->AttachChild(ptri, true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        ptri->m_kLocal.m_Translate.x = (float)((iColumn << 6) + 32.0f - dHalfExtent);
        ptri->m_kLocal.m_Translate.y = (float)((iRow << 6) + 32.0f - dHalfExtent);
#else
        ptri->m_kLocal.m_Translate.x = (float)((iColumn << 6) + 32.0 - dHalfExtent);
        ptri->m_kLocal.m_Translate.y = (float)((iRow << 6) + 32.0 - dHalfExtent);
#endif
        ptri->m_kLocal.m_Translate.z = fTileZ;
        if (spmaptex)
        {
            NiTexturingProperty* ptexprop = new NiTexturingProperty;
            ptexprop->SetBaseTexture(spmaptex);
            ptexprop->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            ptexprop->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
            ptri->AttachProperty(ptexprop);
            spmaptex = 0;
        }
    }
    // The player arrow, placed at the player's offset from the centre cell and turned to the player's heading.
    NiPoint3 playerloc = pPlayer->GetLocationOnReference();
    NiPoint3 kCentre;
    if (pPlayer->GetInterior())
    {
        NiPoint3 playerintloc;
        pPlayer->GetParentCell()->AdjustCoordForNorthRotation(pPlayer->GetLocationOnReference(), playerintloc, true);
        SInt32 x = FastFloatToInt(playerintloc.x);
        SInt32 y = FastFloatToInt(playerintloc.y);
        kCentre = NiPoint3((float)((((x - 0x800) >> 12) + 1) * 4096), (float)((((y - 0x800) >> 12) + 1) * 4096), 0.0f);
        playerloc = playerintloc;
    }
    else
    {
        SInt32 x = FastFloatToInt(pPlayer->GetLocationOnReference().x);
        SInt32 y = FastFloatToInt(pPlayer->GetLocationOnReference().y);
        kCentre = NiPoint3((float)((x >> 12) * 4096 + 0x800), (float)((y >> 12) * 4096 + 0x800), 0.0f);
    }
    NiPoint3 playeroffset;
    playeroffset.x = playerloc.x - kCentre.x;
    playeroffset.y = playerloc.y - kCentre.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    playeroffset.x = (float)(playeroffset.x * 0.015625f);
    playeroffset.y = (float)(playeroffset.y * 0.015625f);
#else
    playeroffset.x = (float)(playeroffset.x * 0.015625);
    playeroffset.y = (float)(playeroffset.y * 0.015625);
#endif
    playeroffset.z = 0.0f;
    NiColorA kRed(1.0f, 0.0f, 0.0f, 0.0f);
    NiPoint3 kTip;
    kTip.x = 0.0f;
    kTip.y = 1.5f;
    kTip.z = 1.0f;
    NiPoint3 kRight;
    kRight.x = 0.5f;
    kRight.y = -0.5f;
    kRight.z = 1.0f;
    NiPoint3 kLeft;
    kLeft.x = -0.5f;
    kLeft.y = -0.5f;
    kLeft.z = 1.0f;
    NiAVObject* pArrow = MakeTriangle(kTip, kRight, kLeft, &kRed);
    pArrow->SetTranslate(playeroffset);
    NiMatrix3 markrot = NiMatrix3::IDENTITY;
    markrot.MakeZRotation(pPlayer->GetParentCell()->GetNorthRotation() + pPlayer->GetData()->Angle.z);
    pArrow->SetRotate(markrot);
    pnode->AttachChild(pArrow, true);
    pnode->AttachProperty(TESPathGrid::GetVertexColorProperty());
    pnode->SetTranslate(playerpos);
    pnode->Update(0.0f, true);
    pnode->UpdateProperties();
    tes->AddTempDebugObject(pnode, 30.0f);
    return true;
}

// Whether leaves are drawn this frame.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00506FD0 XB1.2.1 ? PC1.2 0x00507120 PC1.1 0x004F6350 PC1.0 0x004F6840 XB1.0 ?.
bool AreLeavesShown()
{
    return BSTreeManager::bEnableTrees.uValue.b && BSTreeManager::GetInstance(true)->bShowTrees && BSTreeManager::GetInstance(true)->bShowLeaves;
}

// Declarations of code that stayed in its original file.

extern TESObjectREFR* pInFactionRef;
extern TESFaction* pFaction;
extern float fInFaction;
extern TESObjectREFR* pInCellRef;
extern TESObjectCELL* pInCell;
extern float fInCell;
extern TESObjectREFR* pDispositionActor;
extern TESForm* pDispositionTarget;
extern float fDisposition;
extern TESObjectREFR* pIsPlayableRaceRef;
extern float fIsPlayableRace;

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;

// GLOBAL PC1.2.1 0x00A2FAA0 XB1.2.1 0x82082D88 PC1.2 0x00A2FAA0 PC1.1 0x009FC6D4 PC1.0 0x009EB534 XB1.0 ?. Name src: inferred
extern const double g_dHalf;

class NiAVObject;
class TESObjectREFR;

// GLOBAL PC1.2.1 0x00B43074 XB1.2.1 ? PC1.2 0x00B9EBB4 PC1.1 0x00B69021 PC1.0 0x00B4F369 XB1.0 ?. Name src: inferred
extern bool g_bHDRPassSelect;
// HDR parameter pairs (normal, alternate) printed by PrintHDRParamFunction.


// Copies the low dword of a reference variable's value (its form ID).

// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// GLOBAL PC1.2.1 0x00B0AF48 XB1.2.1 ? PC1.2 0x00B0AF48 PC1.1 0x00ACC008 PC1.0 0x00AB6A08 XB1.0 ?. Name src: inferred
extern SCRIPT_FUNCTION g_akBlockTypeFunctions[];

typedef bool (*ScriptCompileFunction)(UInt32 auiParamCount, SCRIPT_PARAMETER* apParams, SCRIPT_LINE* apLine,
    ScriptCompileData* apData);

// Builds a box of the given extents in a colour.

// GLOBAL PC1.2.1 0x00B06530 XB1.2.1 0x82A70264 PC1.2 0x00B06530 PC1.1 0x00AEE620 PC1.0 0x00AD7BD8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fAnimationMult;
#include "TESShared/BSTimer.h"
#include "TESShared/TESTerrainLODManager.h"
#include "BSShared/BSUtilities.h"
#include "TESShared/Expression.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
// GLOBAL PC1.2.1 0x00B3BD00 XB1.2.1 0x82AF34FC PC1.2 0x00B3BD00 PC1.1 0x00AFE438 PC1.0 0x00AE4C60 XB1.0 ?. Name src: inferred
extern ProcessLists g_processManager;

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Prints the current HDR parameters to the console; the pass switch selects the second value of each pair
// (pass counts at +0x38/+0x3C of the block).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050B210 XB1.2.1 0x82258000 PC1.2 0x0050B360 PC1.1 0x004FCF80 PC1.0 0x004FD470 XB1.0 ?.
bool Script::PrintHDRParamFunction(SCRIPT_FUNCTION_ARGS)
{
    Interface::PrintLine("Current HDR Params:");
    Interface::PrintLine("SISG:");
    float fBlurRadius = g_bHDRPassSelect ? HDRShader::fBlurRadiusInterior : HDRShader::fBlurRadius;
    Interface::PrintLine("    iNumBlurpasses: %d fBlurRadius: %f", g_bHDRPassSelect ? HDRShader::iBlurPassesInterior : HDRShader::iBlurPasses, (double)fBlurRadius);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 // 1.0/1.1: raw values, no fBrightMult
    Interface::PrintLine("    fBrightClamp: %f fBrightScale: %f",
        (double)(g_bHDRPassSelect ? HDRShader::fBrightClampInterior : HDRShader::fBrightClamp),
        (double)(g_bHDRPassSelect ? HDRShader::fBrightScaleInterior : HDRShader::fBrightScale));
#else
    Interface::PrintLine("    fBrightClamp: %f fBrightScale: %f", (double)GetHDRBrightClamp(), (double)GetHDRBrightScale());
#endif
    Interface::PrintLine("SSP:");
    Interface::PrintLine("    fSunlightDimmer: %f Lum Ramp: %f", (double)BSShaderManager::fSunlightDimmer, (double)SkyShader::pLUMRamp[0]);
    Interface::PrintLine("SHP:");
    float fEmissive = g_bHDRPassSelect ? HDRShader::fEmissiveHDRMultInterior : HDRShader::fEmissiveHDRMult;
    float fEyeAdapt = g_bHDRPassSelect ? HDRShader::fEyeAdaptSpeedInterior : HDRShader::fEyeAdaptSpeed;
    Interface::PrintLine("    fEyeAdaptSpeed: %f fEmissiveHDRMult: %f", (double)fEyeAdapt, (double)fEmissive);
    Interface::PrintLine("    fTreeDimmer: %f fGrassDimmer: %f", (double)BSShaderManager::fTreeDimmer, (double)BSShaderManager::fGrassDimmer);
    float fTarget = g_bHDRPassSelect ? HDRShader::fTargetLUMInterior : HDRShader::fTargetLUM;
    float fUpper = g_bHDRPassSelect ? HDRShader::fUpperLUMClampInterior : HDRShader::fUpperLUMClamp;
    Interface::PrintLine("    fUpperLUMClamp: %f fTargetLUM: %f", (double)fUpper, (double)fTarget);
    return true;
}

// Regenerates the local map textures of the loaded exterior grid or of the interior cell around the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050E6A0 XB1.2.1 ? PC1.2 0x0050E7F0 PC1.1 0x00506930 PC1.0 0x00506D50 XB1.0 ?.
bool Script::OutputLocalMapPictures(SCRIPT_FUNCTION_ARGS)
{
    bool bset = false;
    if (!MapShader::spMapBackgroundTexture)
    {
        {
            MapShader::spMapBackgroundTexture = BSShaderManager::GetTexture("Data\\Textures\\Menus\\Map\\local\\MapPaper01.dds", 1, 0);
        }
        bset = true;
    }
    if (!tes->GetInterior())
    {
        for (UInt32 i = 0; i < uGridsToLoad.UInt(); i++)
        {
            for (UInt32 j = 0; j < uGridsToLoad.UInt(); j++)
            {
                GridCell* pgridcell = tes->GetGridCell(i, j);
                if (!pgridcell || !pgridcell->pCell)
                    continue;
                NiPointer<BSRenderedTexture> sppic = pgridcell->pCell->TakeExteriorLocalMapPicture();
                bool bdestroy = NiSourceTexture::GetDestroyAppDataFlag();
                NiSourceTexture::SetDestroyAppDataFlag(false);
                pgridcell->pCell->WriteExteriorLocalMapTextureToFile(sppic);
                NiSourceTexture::SetDestroyAppDataFlag(bdestroy);
            }
        }
    }
    else
    {
        NiPoint3 playerloc = pPlayer->GetLocationOnReference();
        for (UInt32 k = 0; k < uGridsToLoad.UInt() * uGridsToLoad.UInt(); k++)
        {
            UInt32 y = k / uGridsToLoad.uValue.u;
            UInt32 x = k % uGridsToLoad.uValue.u;
            NiPoint3 playerintloc;
            tes->GetInterior()->AdjustCoordForNorthRotation(playerloc, playerintloc, true);
            SInt32 iintsectionx = (FastFloatToInt(playerintloc.x) - 0x800) >> 12;
            SInt32 iintsectiony = (FastFloatToInt(playerintloc.y) - 0x800) >> 12;
            SInt32 isectx = iintsectionx - (uGridsToLoad.uValue.u >> 1) + x;
            SInt32 isecty = iintsectiony - (uGridsToLoad.uValue.u >> 1) + y;
            NiPointer<BSRenderedTexture> sppic = tes->GetInterior()->TakeInteriorLocalMapPicture(isectx, isecty);
            bool bdestroy = NiSourceTexture::GetDestroyAppDataFlag();
            NiSourceTexture::SetDestroyAppDataFlag(false);
            tes->GetInterior()->WriteInteriorLocalMapTextureToFile(sppic, isectx, isecty);
            NiSourceTexture::SetDestroyAppDataFlag(bdestroy);
        }
    }
    if (bset && MapShader::spMapBackgroundTexture)
        MapShader::spMapBackgroundTexture = 0;
    return true;
}

// GLOBAL PC1.2.1 0x00B14998 XB1.2.1 ? PC1.2 0x00B14998 PC1.1 0x00AD52D0 PC1.0 0x00ABFCE0 XB1.0 ?. Name src: inferred
const char* g_apszProcessLevelNames[4] = { "High", "Middle High", "Middle Low", "Low" };
// GLOBAL PC1.2.1 0x00B14C80 XB1.2.1 ? PC1.2 0x00B14C80 PC1.1 0x00AD5578 PC1.0 0x00ABFF88 XB1.0 ?. Name src: inferred
extern const char* g_apszAnimActionNames[13];
// GLOBAL PC1.2.1 0x00B09EF8 XB1.2.1 ? PC1.2 0x00B09EF8 PC1.1 0x00ACAFC8 PC1.0 0x00AB59C8 XB1.0 ?. Name src: inferred
const char* g_apszLifeStateNames[6] = { "Alive", "Dying", "Dead", "Unconscious", "Reanimate", "Restrained" };
// GLOBAL PC1.2.1 0x00B09F10 XB1.2.1 ? PC1.2 0x00B09F10 PC1.1 0x00ACAFE0 PC1.0 0x00AB59E0 XB1.0 ?. Name src: inferred
const char* g_apszSitSleepStateNames[11] = { "Normal", "Load sit idle", "Want to sit", "Waiting for sit anim", "Sitting", "Want to stand", "Loading sleep idle", "Want to sleep", "Waiting for sleep anim", "Sleeping", "Want to wake" };
// GLOBAL PC1.2.1 0x00B09F3C XB1.2.1 ? PC1.2 0x00B09F3C PC1.1 0x00ACB00C PC1.0 0x00AB5A0C XB1.0 ?. Name src: inferred
const char* g_apszKnockStateNames[7] = { "Normal", "Explode", "Explode Lead In", "Knocked Out", "Knock Out Lead In", "Queued", "Getting Up" };
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00509D70 XB1.2.1 0x82252A80 PC1.2 0x00509EC0 PC1.1 0x004FA280 PC1.0 0x004FA770 XB1.0 ?.
bool Script::ShowAnimFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject && apRefObject->GetAnimation() && apRefObject->IsActor())
    {
        Actor* pactor = dynamic_cast<Actor*>(apRefObject);
        if (pactor)
        {
            Interface::PrintLine("--- Actor Variables -----------------------------");
            if (pactor->GetCurrentProccesType() != (UInt32)-1)
                Interface::PrintLine("Process Level: %s", g_apszProcessLevelNames[pactor->GetCurrentProccesType()]);
            BaseProcess* pProcess = pactor->GetCurrentAIProcess();
            Interface::PrintLine("Wants Weapon Drawn %d, Weapon Drawn %d", pProcess->GetWantWeaponDrawn(), pProcess->GetWeaponDrawn());
            if (pactor->GetAnimAction() != ANIM_ACTION_NONE)
                Interface::PrintLine("Animation Action: %s", g_apszAnimActionNames[pactor->GetAnimAction()]);
            Interface::PrintLine("Life State: %s", g_apszLifeStateNames[pactor->GetLifeState()]);
            Interface::PrintLine("Sit/Sleep State: %s", g_apszSitSleepStateNames[pactor->GetCurrentAIProcess()->GetSitSleepState()]);
            Interface::PrintLine("Knock State: %s", g_apszKnockStateNames[pactor->GetCurrentAIProcess()->GetKnockState()]);
            Interface::PrintLine("Has RagDoll: %s", pactor->HasRagDoll() ? "Yes" : "No");
            if (pactor->IsInCombat(true))
                Interface::PrintLine("In Combat with \"%s\" (%08x)", pactor->GetCombatTarget()->GetFullName(),
                    pactor->GetCombatTarget()->GetFormID());
            if (pactor->GetCurrentPackageTarget())
                Interface::PrintLine("Current package target \"%s\" (%08x)", pactor->GetCurrentPackageTarget()->GetFullName(),
                    pactor->GetCurrentPackageTarget()->GetFormID());
        }
        Animation* panim = apRefObject->GetAnimation();
        if (panim)
        {
            Interface::PrintLine("--- Animation -------------------------------");
            Interface::PrintLine("Anims Loading: %d", panim->GetAnimsLoadingCount());
            for (ANIM_GROUP_SECTION esection = (ANIM_GROUP_SECTION)0; esection < 5; esection = (ANIM_GROUP_SECTION)(esection + 1))
            {
                if (!panim->GetCurrentSequence(esection))
                    continue;
                UInt16 sanimGroup = panim->GetGroup(esection);
                Interface::PrintLine("%s -> %s/%s/%s", animGroupSectionNames[esection], animMoveInfo[TESAnimGroup::GetMove(sanimGroup)],
                    animWeaponInfo[TESAnimGroup::GetWeapon(sanimGroup)], animGroupInfo[TESAnimGroup::GetType(sanimGroup)].pName);
            }
            AnimIdle* pIdle = (AnimIdle*)panim->pAnimIdle;
            if (pIdle)
                Interface::PrintLine("IdleAnim: %s", ((TESForm*)pIdle->GetIdleForm())->GetFormEditorID());
            AnimIdle* pQueued = (AnimIdle*)panim->pAnimIdleQueued;
            if (pQueued)
                Interface::PrintLine("IdleAnim Queued: %s", ((TESForm*)pQueued->GetIdleForm())->GetFormEditorID());
        }
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
// Builds a high path from the player to a reference and shows it as a debug line node under the object root,
// replacing the previous one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00510C70 XB1.2.1 0x822518B0 PC1.2 0x00510DC0 PC1.1 0x00507B00 PC1.0 0x00507F80 XB1.0 ?.
bool Script::CalcPathToPointFunction(SCRIPT_FUNCTION_ARGS)
{
    // GLOBAL PC1.2.1 0x00B36200 XB1.2.1 ? PC1.2 0x00B36200 PC1.1 0x00AF4038 PC1.0 0x00ADB9A8 XB1.0 ?. Name src: inferred
    static NiNode* g_pWaypointDebugNode;
    if (!apRefObject || !pPlayer)
        return true;
    AStarGrid astar;
    bool bsuccess = astar.BuildFullPath(pPlayer->GetLocationOnReference(), apRefObject->GetLocationOnReference(),
        pPlayer, false);
    WaypointList waypoints;
    astar.BuildWaypointList(&waypoints, pPlayer);
    if (g_pWaypointDebugNode)
        tes->GetRoot()->DetachChild(g_pWaypointDebugNode);
    g_pWaypointDebugNode = waypoints.DrawWaypointList();
    if (g_pWaypointDebugNode)
    {
        NiVertexColorProperty* pprop = new NiVertexColorProperty;
        pprop->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
        pprop->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
        g_pWaypointDebugNode->AttachProperty(pprop);
        tes->GetRoot()->AttachChild(g_pWaypointDebugNode, false);
        tes->GetRoot()->UpdateProperties();
        NiNode* ppathnode = tes->GetRoot();
        ppathnode->Update(0.0f, true);
    }
    if (Script::m_bSystemOutput)
        Interface::PrintLine("High Path Build: %s", bsuccess ? "SUCCESS" : "FAILURE");
    return true;
}

// Shows the reference's axes for 20 seconds: six yellow line ends at +/- the 3D bound radius (half, at most 10)
// around its position.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00511C10 XB1.2.1 0x82258208 PC1.2 0x00511D60 PC1.1 0x00508340 PC1.0 0x005087C0 XB1.0 ?.
bool Script::ShowPivotFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        float fsize = 10.0f;
        if (apRefObject->Get3D())
        {
            float frad = (float)(apRefObject->Get3D()->GetWorldBound().GetRadius() * 0.5f);
            if (frad < 10.0f)
                fsize = frad;
        }
        NiPoint3* vertex = new NiPoint3[6];
        NiColorA* color = new NiColorA[6];
        UInt8* flag = new UInt8[6];
        flag[0] = 1;
        flag[1] = 0;
        flag[2] = 1;
        flag[3] = 0;
        flag[4] = 1;
        flag[5] = 0;
        color[0] = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
        color[1] = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
        color[2] = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
        color[3] = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
        color[4] = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
        color[5] = NiColorA(1.0f, 1.0f, 0.0f, 1.0f);
        vertex[0] = NiPoint3(-fsize, 0.0f, 0.0f);
        vertex[1] = NiPoint3(fsize, 0.0f, 0.0f);
        vertex[2] = NiPoint3(0.0f, -fsize, 0.0f);
        vertex[3] = NiPoint3(0.0f, fsize, 0.0f);
        vertex[4] = NiPoint3(0.0f, 0.0f, -fsize);
        vertex[5] = NiPoint3(0.0f, 0.0f, fsize);
        NiLines* plines = new NiLines(6, vertex, color, 0, 1, NiGeometryData::NBT_METHOD_NONE, flag);
        plines->AttachProperty(TESPathGrid::GetVertexColorProperty());
        plines->SetTranslate(apRefObject->GetLocationOnReference());
        tes->AddTempDebugObject(plines, 20.0f);
    }
    return true;
}

// ShowVars: prints the script variables of the reference (or of its scripted inventory items); with no reference or
// none of them scripted, prints the global variables instead.
// Name src: EXE.
// FUNCTION PC1.2.1 0x005097A0 XB1.2.1 0x82252190 PC1.2 0x005098F0 PC1.1 0x00504920 PC1.0 0x00504D90 XB1.0 ?.
bool ShowVarsFunction(SCRIPT_FUNCTION_ARGS)
{
    bool bShowGlobals = true;
    if (apRefObject)
    {
        if (apRefObject->GetScriptPointer())
        {
            Script* pScript = apRefObject->GetScriptPointer();
            ScriptLocals* pLocals = apRefObject->GetScriptVariables();
            if (pScript->GetVariableList()->IsEmpty())
                Interface::PrintLine("No variables in script %s", pScript->GetFormEditorID());
            else if (pLocals)
            {
                BSSimpleList<ScriptVariable*>* pNode = pScript->GetVariableList();
                ScriptVariable* pVar;
                do
                {
                    if (!pNode)
                        break;
                    if (!pNode->GetItem())
                        break;
                    pVar = pNode->m_item;
                    pNode = pNode->m_pkNext;
                    if (pLocals->IsReferenceVariable(pVar->data.uiID))
                    {
                        UInt32 uiFormID = 0;
                        double dValue = pLocals->GetVariable(pVar->data.uiID, 0);
                        Script::GetNumericIDFromDouble(uiFormID, dValue);
                        Interface::PrintLine("%s->%s = (%08X)", pScript->GetFormEditorID(), pVar->cName.String(), uiFormID);
                    }
                    else if (pVar->data.bIsInteger)
                        Interface::PrintLine("%s->%s = %d", pScript->GetFormEditorID(), pVar->cName.String(), (SInt32)pLocals->GetVariable(pVar->data.uiID, 0));
                    else
                        Interface::PrintLine("%s->%s = %0.4f", pScript->GetFormEditorID(), pVar->cName.String(), pLocals->GetVariable(pVar->data.uiID, 0));
                } while (pVar);
            }
            bShowGlobals = false;
        }
        TESContainer* pContainer = apRefObject->HasContainer();
        if (pContainer)
        {
            InventoryChanges* pChanges = InventoryChanges::GetInventoryChanges(apRefObject, pContainer);
            SInt32 iCount = pChanges->GetCount();
            for (SInt32 i = 0; i < iCount; i++)
            {
                ItemChange* pItem = pChanges->GetItembyIndex(i);
                if (!pItem || !pItem->GetScript())
                    continue;
                Script* pScript = pItem->GetScript();
                ScriptLocals* pLocals = pItem->GetScriptLocals();
                if (pScript->GetVariableList()->IsEmpty())
                    Interface::PrintLine("No variables in script %s", pScript->GetFormEditorID());
                else if (pLocals)
                {
                    BSSimpleList<ScriptVariable*>* pNode = pScript->GetVariableList();
                    ScriptVariable* pVar;
                    do
                    {
                        if (!pNode)
                            break;
                        pVar = pNode->m_item;
                        if (!pVar)
                            break;
                        pNode = pNode->m_pkNext;
                        if (pVar->data.bIsInteger)
                            Interface::PrintLine("%s->%s = %d", pScript->GetFormEditorID(), pVar->cName.String(), (SInt32)pLocals->GetVariable(pVar->data.uiID, 0));
                        else
                            Interface::PrintLine("%s->%s = %0.4f", pScript->GetFormEditorID(), pVar->cName.String(), pLocals->GetVariable(pVar->data.uiID, 0));
                    } while (pVar);
                }
                bShowGlobals = false;
            }
        }
        if (!bShowGlobals)
            return true;
    }
    BSSimpleList<TESGlobal*>* pGlobals = pDataHandler->GetGlobalList();
    if (pGlobals && (!pGlobals->IsEmpty()))
    {
        Interface::PrintLine("--- Global Variables -----------------------------");
        for (; pGlobals; pGlobals = pGlobals->m_pkNext)
        {
            TESGlobal* pGlobal = pGlobals->m_item;
            if (!pGlobal)
                continue;
            switch (pGlobal->GetType())
            {
            case 's':
                Interface::PrintLine("%s = %d", pGlobal->GetFormEditorID(), (SInt32)(SInt16)(SInt32)pGlobal->GetValue());
                break;
            case 'l':
                Interface::PrintLine("%s = %d", pGlobal->GetFormEditorID(), (SInt32)pGlobal->GetValue());
                break;
            case 'f':
                Interface::PrintLine("%s = %0.4f", pGlobal->GetFormEditorID(), (double)pGlobal->GetValue());
                break;
            }
        }
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00515AF0 XB1.2.1 0x82259B00 PC1.2 0x00515D50 PC1.1 0x0050AF20 PC1.0 0x0050B3A0 XB1.0 ?.
bool Script::ShowQuestTargetsFunction(SCRIPT_FUNCTION_ARGS)
{
    if (pPlayer->GetActiveQuest())
    {
        Interface::PrintLine("Active quest: %s", pPlayer->GetActiveQuest()->GetFormEditorID());
        BSSimpleList<TESQuestTarget*>* pTargetList = pPlayer->GetCurrentTargetList();
        if (!pTargetList)
            Interface::PrintLine("No current targets");
        else
        {
            UInt32 iTargetCount = pTargetList->ItemsInList();
            Interface::PrintLine("%d current targets", iTargetCount);
        }
        UInt32 uiIndex = 1;
        while (pTargetList)
        {
            if (!pTargetList->GetItem())
                break;
            TESQuestTarget* pItem = pTargetList->m_item;
            pTargetList = pTargetList->m_pkNext;
            BSStringT<char> cRefName;
            BSStringT<char> cDoorName;
            cDoorName.Set("Same cell/exterior", 0);
            TESObjectREFR* porigtargref = pItem->GetReference(false);
            TESObjectREFR* ptargref = pItem->GetReference(true);
            if (ptargref && porigtargref)
            {
                if (ptargref == porigtargref)
                    cRefName.SPrintF("%s (%08X)", porigtargref->GetFormEditorID(), porigtargref->GetFormID());
                else
                    cRefName.SPrintF("%s (%08X) (carrying %s (%08X))", ptargref->GetFormEditorID(), ptargref->GetFormID(),
                                 porigtargref->GetFormEditorID(), porigtargref->GetFormID());
            }
            if (pItem->GetClosestLoadDoor())
                cDoorName.SPrintF("%s (%08X)", pItem->GetClosestLoadDoor()->GetFormEditorID(), pItem->GetClosestLoadDoor()->GetFormID());
            Interface::PrintLine("Target %d:  Reference: %s, load door: %s", uiIndex++, cRefName.m_data, cDoorName.m_data);
        }
    }
    else
        Interface::PrintLine("No active quest");
    return true;
}

// Builds the debug geometry of the seen data of the current interior cell, or of every loaded exterior cell,
// and shows it for 30 seconds.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050ED50 XB1.2.1 0x8224A0C0 PC1.2 0x0050EEA0 PC1.1 0x00506C50 PC1.0 0x005070D0 XB1.0 ?.
bool Script::TestSeenData(SCRIPT_FUNCTION_ARGS)
{
    NiNode* pnode = new NiNode(0);
    pnode->AttachProperty(TESPathGrid::GetVertexColorProperty());
    TESObjectCELL* pcell = pPlayer->GetParentCell();
    if (pcell->GetInterior())
    {
        SeenData* pdata = pcell->GetSeenData();
        if (pdata)
        {
            NiPoint3 coord;
            float fZ = pPlayer->GetLocationOnReference().z;
            coord.x = 0.0f;
            coord.y = 0.0f;
            coord.z = fZ;
            pdata->DrawSeenData(pnode, coord, 1);
            float frot = (float)(pcell->GetNorthRotation() * -1.0f);
            if (frot != 0.0f)
            {
                NiMatrix3 rot = NiMatrix3::IDENTITY;
                rot.MakeZRotation(frot);
                pnode->SetRotate(rot);
            }
        }
    }
    else
    {
        for (SInt32 x = 0; x < uGridsToLoad.UInt(); x++)
        {
            for (SInt32 y = 0; y < uGridsToLoad.UInt(); y++)
            {
                TESObjectCELL* pGridCell = tes->GetGridCell(x, y)->pCell;
                if (!pGridCell)
                    continue;
                SeenData* pdata = pGridCell->GetSeenData();
                if (!pdata)
                    continue;
                pdata->DrawSeenData(pnode, NiPoint3((float)(pGridCell->GetDataX() << 12), (float)(pGridCell->GetDataY() << 12), pPlayer->GetLocationOnReference().z), 1);
            }
        }
    }
    pnode->Update(0.0f, true);
    pnode->UpdateProperties();
    tes->AddTempDebugObject(pnode, 30.0f);
    return true;
}

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).

extern SettingT<INISettingCollection> bPrecipitation;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Prints the viewer strings of the first child of a reference's 3D and of its collision object to the console.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0050FF70 XB1.2.1 0x8224C1D8 PC1.2 0x005100C0 PC1.1 0x00503930 PC1.0 0x00503DA0 XB1.0 ?.
bool Script::ShowViewerStringsFunction(SCRIPT_FUNCTION_ARGS)
{
    if (!apRefObject || !apRefObject->Get3D())
    {
        Interface::PrintLine("Must supply a valid reference to show viewer string.");
        return true;
    }
    NiAVObject* pobj = apRefObject->Get3D();
    NiViewerStringsArray* strings = new NiViewerStringsArray;
    if (pobj && pobj->IsNode())
    {
        NiNode* pnode = (NiNode*)pobj;
        pobj = 0;
        for (SInt32 i = 0; i < pnode->GetArrayCount() && !pobj; i++)
            pobj = pnode->GetAt(i);
    }
    if (!pobj)
    {
        Interface::PrintLine("Node with no children supplied as reference...");
        return true;
    }
    pobj->GetViewerStrings(strings);
    for (UInt32 i = 0; i < strings->m_usSize; i++)
        Interface::PrintLine(strings->m_pBase[i]);
    strings->RemoveAll();
    NiCollisionObject* pcol = pobj->GetCollisionObject();
    if (pcol)
    {
        bhkCollisionObject* phkcol = pcol->IsKindOf(&bhkCollisionObject::ms_RTTI) ? (bhkCollisionObject*)pcol : 0;
        if (phkcol)
        {
            phkcol->GetWorldObject()->GetViewerStrings(strings);
            for (UInt32 i = 0; i < strings->m_usSize; i++)
                Interface::PrintLine(strings->m_pBase[i]);
            strings->RemoveAll();
        }
    }
    delete strings;
    return true;
}

// Opens the scene graph debug window for a reference, the player or the world.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0050FD10 XB1.2.1 ? PC1.2 0x0050FE60 PC1.1 0x005036B0 PC1.0 0x00503B20 XB1.0 ?.
bool Script::ShowScenegraphFunction(SCRIPT_FUNCTION_ARGS)
{
    TESObjectREFR* apRef = apRefObject;
    if (g_pkCaptureTarget)
        delete (NiTreeCtrl*)g_pkCaptureTarget;
    g_pDebugTreeHook = (void*)HandleTreeCommand;
    if (apRef && apRef->Get3D())
    {
        const char* pName = apRef->GetFullName();
        if (apRef == pPlayer)
        {
            g_pkCaptureTarget = new NiTreeCtrl((HINSTANCE__*)appMain->GetInstance(), (UInt32)(uintptr_t)appMain->GetWindow(),
                apRef->Get3D(), pPlayer->Is3rdPerson() ? "Player 3rd Person" : "Player 1st Person",
                0x80000000, 0x80000000, 800, 600);
            const char* pTitle = pPlayer->Is3rdPerson() ? "Player 1st Person" : "Player 3rd Person";
            bool bThird = pPlayer->Is3rdPerson();
            ((NiTreeCtrl*)g_pkCaptureTarget)->SetRoot(pPlayer->Get3D(bThird), pTitle);
            if (pPlayer->spInventoryPC)
                ((NiTreeCtrl*)g_pkCaptureTarget)->SetRoot(pPlayer->spInventoryPC, "Player Inventory Menu");
        }
        else
            g_pkCaptureTarget = new NiTreeCtrl((HINSTANCE__*)appMain->GetInstance(), (UInt32)(uintptr_t)appMain->GetWindow(),
                apRef->Get3D(), pName, 0x80000000, 0x80000000, 800, 600);
    }
    else
    {
        g_pkCaptureTarget = new NiTreeCtrl((HINSTANCE__*)appMain->GetInstance(), (UInt32)(uintptr_t)appMain->GetWindow(),
            (NiAVObject*)Main::spWorldRoot, "Oblivion World Scene Graph", 0x80000000, 0x80000000, 800, 600);
        ((NiTreeCtrl*)g_pkCaptureTarget)->SetRoot((NiAVObject*)(SceneGraph*)Main::spMenuRoot, "Oblivion Interface Scene Graph");
        ((NiTreeCtrl*)g_pkCaptureTarget)->SetRoot((NiAVObject*)(SceneGraph*)Main::sp3DMenuRoot, "Oblivion Interface 3D Object Scene Graph");
    }
    return true;
}

// Block types (Begin GameMode, OnAdd, ...), laid out like script functions.
// GLOBAL PC1.2.1 0x00B0AF48 XB1.2.1 ? PC1.2 0x00B0AF48 PC1.1 0x00ACC008 PC1.0 0x00AB6A08 XB1.0 ?. Name src: inferred
extern SCRIPT_FUNCTION g_akBlockTypeFunctions[];


// GLOBAL PC1.2.1 0x00A379B4 XB1.2.1 0x82A7A844 PC1.2 0x00A37A3C PC1.1 0x00A06898 PC1.0 0x009F5B50 XB1.0 ?.
extern const float g_fTwo;

// Output offset of the jump of the open begin block, 0 when none is open.

// Debug node of the last built high path.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void SCRIPT_HEADER::Endian()
{
}

// Script command table data; parameter list names unknown.
// GLOBAL PC1.2.1 0x00B0A11C XB1.2.1 ? PC1.2 0x00B0A11C PC1.1 0x00ACB740 PC1.0 0x00AB6140 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Char[1] = {
    { "String", SCRIPT_PARAM_CHAR, false },
};

// GLOBAL PC1.2.1 0x00B0A678 XB1.2.1 ? PC1.2 0x00B0A678 PC1.1 0x00ACB74C PC1.0 0x00AB614C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Char_OptInt[2] = {
    { "String", SCRIPT_PARAM_CHAR, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0A690 XB1.2.1 ? PC1.2 0x00B0A690 PC1.1 0x00ACB764 PC1.0 0x00AB6164 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptChar[1] = {
    { "String", SCRIPT_PARAM_CHAR, true },
};

// GLOBAL PC1.2.1 0x00B0A69C XB1.2.1 ? PC1.2 0x00B0A69C PC1.1 0x00ACB770 PC1.0 0x00AB6170 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoChars[2] = {
    { "String", SCRIPT_PARAM_CHAR, false },
    { "String", SCRIPT_PARAM_CHAR, false },
};

// GLOBAL PC1.2.1 0x00B0A6B4 XB1.2.1 ? PC1.2 0x00B0A6B4 PC1.1 0x00ACB788 PC1.0 0x00AB6188 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Char_OptFloat[2] = {
    { "String", SCRIPT_PARAM_CHAR, false },
    { "Float(optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0A6CC XB1.2.1 ? PC1.2 0x00B0A6CC PC1.1 0x00ACB7A0 PC1.0 0x00AB61A0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Int[1] = {
    { "Integer", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A6D8 XB1.2.1 ? PC1.2 0x00B0A6D8 PC1.1 0x00ACB7AC PC1.0 0x00AB61AC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptInt[1] = {
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0A6E4 XB1.2.1 ? PC1.2 0x00B0A6E4 PC1.1 0x00ACB7B8 PC1.0 0x00AB61B8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoInts[2] = {
    { "Integer", SCRIPT_PARAM_INT, false },
    { "Integer", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A6FC XB1.2.1 ? PC1.2 0x00B0A6FC PC1.1 0x00ACB7D0 PC1.0 0x00AB61D0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_ThreeInts[3] = {
    { "Integer", SCRIPT_PARAM_INT, false },
    { "Integer", SCRIPT_PARAM_INT, false },
    { "Integer", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A720 XB1.2.1 ? PC1.2 0x00B0A720 PC1.1 0x00ACB7F4 PC1.0 0x00AB61F4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Int_2[1] = {
    { "Integer", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A738 XB1.2.1 ? PC1.2 0x00B0A738 PC1.1 0x00ACB80C PC1.0 0x00AB620C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Int_ThreeFloats[4] = {
    { "Integer", SCRIPT_PARAM_INT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
};

// GLOBAL PC1.2.1 0x00B0A768 XB1.2.1 ? PC1.2 0x00B0A768 PC1.1 0x00ACB83C PC1.0 0x00AB623C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Float[1] = {
    { "Float", SCRIPT_PARAM_FLOAT, false },
};

// GLOBAL PC1.2.1 0x00B0A774 XB1.2.1 ? PC1.2 0x00B0A774 PC1.1 0x00ACB848 PC1.0 0x00AB6248 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptFloat[1] = {
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0A780 XB1.2.1 ? PC1.2 0x00B0A780 PC1.1 0x00ACB854 PC1.0 0x00AB6254 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoOptFloats[2] = {
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0A798 XB1.2.1 ? PC1.2 0x00B0A798 PC1.1 0x00ACB860 PC1.0 0x00AB6260 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_FourOptFloats[4] = {
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0A7C8 XB1.2.1 ? PC1.2 0x00B0A7C8 PC1.1 0x00ACB89C PC1.0 0x00AB629C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_InventoryObject[1] = {
    { "ObjectID", SCRIPT_PARAM_INVENTORY_OBJECT, false },
};

// GLOBAL PC1.2.1 0x00B0A7D4 XB1.2.1 ? PC1.2 0x00B0A7D4 PC1.1 0x00ACB8A8 PC1.0 0x00AB62A8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Object[1] = {
    { "ObjectID", SCRIPT_PARAM_OBJECT, false },
};

// GLOBAL PC1.2.1 0x00B0A7E0 XB1.2.1 ? PC1.2 0x00B0A7E0 PC1.1 0x00ACB8B4 PC1.0 0x00AB62B4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptObject[1] = {
    { "ObjectID", SCRIPT_PARAM_OBJECT, true },
};
// GLOBAL PC1.2.1 0x00B0A7EC XB1.2.1 ? PC1.2 0x00B0A7EC PC1.1 0x00ACB8C0 PC1.0 0x00AB62C0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Objectref[1] = {
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, false },
};

// GLOBAL PC1.2.1 0x00B0A7F8 XB1.2.1 ? PC1.2 0x00B0A7F8 PC1.1 0x00ACB8CC PC1.0 0x00AB62CC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptObjectref[1] = {
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, true },
};
// GLOBAL PC1.2.1 0x00B0A804 XB1.2.1 ? PC1.2 0x00B0A804 PC1.1 0x00ACB8D8 PC1.0 0x00AB62D8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptObjectref_OptInt[2] = {
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, true },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0A81C XB1.2.1 ? PC1.2 0x00B0A81C PC1.1 0x00ACB8F0 PC1.0 0x00AB62F0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Objectref_ThreeOptFloats[4] = {
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, false },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
    { "Float (Optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0A84C XB1.2.1 ? PC1.2 0x00B0A84C PC1.1 0x00ACB920 PC1.0 0x00AB6320 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Furniture[1] = {
    { "Furniture", SCRIPT_PARAM_FURNITURE, false },
};

// GLOBAL PC1.2.1 0x00B0A858 XB1.2.1 ? PC1.2 0x00B0A858 PC1.1 0x00ACB92C PC1.0 0x00AB632C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_InventoryObject_Int[2] = {
    { "ObjectID", SCRIPT_PARAM_INVENTORY_OBJECT, false },
    { "Count", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A870 XB1.2.1 ? PC1.2 0x00B0A870 PC1.1 0x00ACB944 PC1.0 0x00AB6344 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_InventoryObject_OptInt[2] = {
    { "ObjectID", SCRIPT_PARAM_INVENTORY_OBJECT, false },
    { "Flag", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0A888 XB1.2.1 ? PC1.2 0x00B0A888 PC1.1 0x00ACB95C PC1.0 0x00AB635C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Object_ThreeOptInts[4] = {
    { "ObjectID", SCRIPT_PARAM_OBJECT, false },
    { "Count", SCRIPT_PARAM_INT, true },
    { "Distance", SCRIPT_PARAM_INT, true },
    { "Direction", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0A8B8 XB1.2.1 ? PC1.2 0x00B0A8B8 PC1.1 0x00ACB98C PC1.0 0x00AB638C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Axis[1] = {
    { "Axis", SCRIPT_PARAM_AXIS, false },
};

// GLOBAL PC1.2.1 0x00B0A8C4 XB1.2.1 ? PC1.2 0x00B0A8C4 PC1.1 0x00ACB998 PC1.0 0x00AB6398 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Axis_Int[2] = {
    { "Axis", SCRIPT_PARAM_AXIS, false },
    { "Speed", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A8DC XB1.2.1 ? PC1.2 0x00B0A8DC PC1.1 0x00ACB9B0 PC1.0 0x00AB63B0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Axis_Float[2] = {
    { "Axis", SCRIPT_PARAM_AXIS, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
};

// GLOBAL PC1.2.1 0x00B0A8F4 XB1.2.1 ? PC1.2 0x00B0A8F4 PC1.1 0x00ACB9C8 PC1.0 0x00AB63C8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_ActorValue[1] = {
    { "Actor Value", SCRIPT_PARAM_ACTOR_VALUE, false },
};

// GLOBAL PC1.2.1 0x00B0A900 XB1.2.1 ? PC1.2 0x00B0A900 PC1.1 0x00ACB9D4 PC1.0 0x00AB63D4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_ActorValue_Int[2] = {
    { "Actor Value", SCRIPT_PARAM_ACTOR_VALUE, false },
    { "Amount", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A918 XB1.2.1 ? PC1.2 0x00B0A918 PC1.1 0x00ACB9EC PC1.0 0x00AB63EC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_AnimGroup_Int[2] = {
    { "Animation Group", SCRIPT_PARAM_ANIM_GROUP, false },
    { "Flags", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A930 XB1.2.1 ? PC1.2 0x00B0A930 PC1.1 0x00ACBA04 PC1.0 0x00AB6404 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_AnimGroup_TwoInts[3] = {
    { "Animation Group", SCRIPT_PARAM_ANIM_GROUP, false },
    { "Integer", SCRIPT_PARAM_INT, false },
    { "Flags", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A954 XB1.2.1 ? PC1.2 0x00B0A954 PC1.1 0x00ACBA28 PC1.0 0x00AB6428 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Actor[1] = {
    { "Actor", SCRIPT_PARAM_ACTOR, false },
};

// GLOBAL PC1.2.1 0x00B0A978 XB1.2.1 ? PC1.2 0x00B0A978 PC1.1 0x00ACBA4C PC1.0 0x00AB644C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Actor_OptTopic[2] = {
    { "Actor", SCRIPT_PARAM_ACTOR, false },
    { "Topic", SCRIPT_PARAM_TOPIC, true },
};

// GLOBAL PC1.2.1 0x00B0A990 XB1.2.1 ? PC1.2 0x00B0A990 PC1.1 0x00ACBA64 PC1.0 0x00AB6464 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Actor_Int[2] = {
    { "Actor", SCRIPT_PARAM_ACTOR, false },
    { "Value", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0A9A8 XB1.2.1 ? PC1.2 0x00B0A9A8 PC1.1 0x00ACBA7C PC1.0 0x00AB647C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_SpellItem[1] = {
    { "Spell Item", SCRIPT_PARAM_SPELL_ITEM, false },
};

// GLOBAL PC1.2.1 0x00B0A9B4 XB1.2.1 ? PC1.2 0x00B0A9B4 PC1.1 0x00ACBA88 PC1.0 0x00AB6488 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_MagicItem_Objectref[2] = {
    { "Magic Item", SCRIPT_PARAM_MAGIC_ITEM, false },
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, false },
};

// GLOBAL PC1.2.1 0x00B0A9CC XB1.2.1 ? PC1.2 0x00B0A9CC PC1.1 0x00ACBAA0 PC1.0 0x00AB64A0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_MagicItem[1] = {
    { "Magic Item", SCRIPT_PARAM_MAGIC_ITEM, false },
};

// GLOBAL PC1.2.1 0x00B0A9D8 XB1.2.1 ? PC1.2 0x00B0A9D8 PC1.1 0x00ACBAAC PC1.0 0x00AB64AC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Topic[1] = {
    { "Topic", SCRIPT_PARAM_TOPIC, false },
};

// GLOBAL PC1.2.1 0x00B0A9E4 XB1.2.1 ? PC1.2 0x00B0A9E4 PC1.1 0x00ACBAB8 PC1.0 0x00AB64B8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Sound[1] = {
    { "Sound", SCRIPT_PARAM_SOUND, false },
};

// GLOBAL PC1.2.1 0x00B0AA08 XB1.2.1 ? PC1.2 0x00B0AA08 PC1.1 0x00ACBADC PC1.0 0x00AB64DC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Objectref_ScriptVar[2] = {
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, false },
    { "Variable Name", SCRIPT_PARAM_SCRIPT_VAR, false },
};

// GLOBAL PC1.2.1 0x00B0AA20 XB1.2.1 ? PC1.2 0x00B0AA20 PC1.1 0x00ACBAF4 PC1.0 0x00AB64F4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Quest[1] = {
    { "Quest", SCRIPT_PARAM_QUEST, false },
};

// GLOBAL PC1.2.1 0x00B0AA2C XB1.2.1 ? PC1.2 0x00B0AA2C PC1.1 0x00ACBB00 PC1.0 0x00AB6500 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Quest_Stage[2] = {
    { "Quest", SCRIPT_PARAM_QUEST, false },
    { "Stage", SCRIPT_PARAM_STAGE, false },
};

// GLOBAL PC1.2.1 0x00B0AA44 XB1.2.1 ? PC1.2 0x00B0AA44 PC1.1 0x00ACBB18 PC1.0 0x00AB6518 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Cell[1] = {
    { "Cell", SCRIPT_PARAM_CELL, false },
};

// GLOBAL PC1.2.1 0x00B0AA50 XB1.2.1 ? PC1.2 0x00B0AA50 PC1.1 0x00ACBB24 PC1.0 0x00AB6524 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Cell_Objectref[2] = {
    { "Cell", SCRIPT_PARAM_CELL, false },
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, false },
};

// GLOBAL PC1.2.1 0x00B0AA68 XB1.2.1 ? PC1.2 0x00B0AA68 PC1.1 0x00ACBB3C PC1.0 0x00AB653C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Cell_Int[2] = {
    { "Cell", SCRIPT_PARAM_CELL, false },
    { "Flag", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0AA80 XB1.2.1 ? PC1.2 0x00B0AA80 PC1.1 0x00ACBB54 PC1.0 0x00AB6554 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Class[1] = {
    { "Class", SCRIPT_PARAM_CLASS, false },
};

// GLOBAL PC1.2.1 0x00B0AA8C XB1.2.1 ? PC1.2 0x00B0AA8C PC1.1 0x00ACBB60 PC1.0 0x00AB6560 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Birth[1] = {
    { "Birthsign", SCRIPT_PARAM_BIRTH, false },
};

// GLOBAL PC1.2.1 0x00B0AA98 XB1.2.1 ? PC1.2 0x00B0AA98 PC1.1 0x00ACBB6C PC1.0 0x00AB656C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Faction[1] = {
    { "Faction", SCRIPT_PARAM_FACTION, false },
};

// GLOBAL PC1.2.1 0x00B0AAA4 XB1.2.1 ? PC1.2 0x00B0AAA4 PC1.1 0x00ACBB78 PC1.0 0x00AB6578 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Faction_Int[2] = {
    { "Faction", SCRIPT_PARAM_FACTION, false },
    { "Value", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0AABC XB1.2.1 ? PC1.2 0x00B0AABC PC1.1 0x00ACBB90 PC1.0 0x00AB6590 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Faction_Actor[2] = {
    { "Faction", SCRIPT_PARAM_FACTION, false },
    { "Actor", SCRIPT_PARAM_ACTOR, false },
};

// GLOBAL PC1.2.1 0x00B0AAD4 XB1.2.1 ? PC1.2 0x00B0AAD4 PC1.1 0x00ACBBA8 PC1.0 0x00AB65A8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoFactions[2] = {
    { "Faction", SCRIPT_PARAM_FACTION, false },
    { "Faction", SCRIPT_PARAM_FACTION, false },
};

// GLOBAL PC1.2.1 0x00B0AAEC XB1.2.1 ? PC1.2 0x00B0AAEC PC1.1 0x00ACBBC0 PC1.0 0x00AB65C0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoFactions_Int[3] = {
    { "Faction", SCRIPT_PARAM_FACTION, false },
    { "Faction", SCRIPT_PARAM_FACTION, false },
    { "Value", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0AB10 XB1.2.1 ? PC1.2 0x00B0AB10 PC1.1 0x00ACBBE4 PC1.0 0x00AB65E4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Global[1] = {
    { "Global", SCRIPT_PARAM_GLOBAL, false },
};

// GLOBAL PC1.2.1 0x00B0AB1C XB1.2.1 ? PC1.2 0x00B0AB1C PC1.1 0x00ACBBF0 PC1.0 0x00AB65F0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Race[1] = {
    { "Race", SCRIPT_PARAM_RACE, false },
};

// GLOBAL PC1.2.1 0x00B0AB28 XB1.2.1 ? PC1.2 0x00B0AB28 PC1.1 0x00ACBBFC PC1.0 0x00AB65FC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Sex[1] = {
    { "Sex", SCRIPT_PARAM_SEX, false },
};

// GLOBAL PC1.2.1 0x00B0AB34 XB1.2.1 ? PC1.2 0x00B0AB34 PC1.1 0x00ACBC08 PC1.0 0x00AB6608 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Quest_ScriptVar[2] = {
    { "Quest", SCRIPT_PARAM_QUEST, false },
    { "Variable Name", SCRIPT_PARAM_SCRIPT_VAR, false },
};

// GLOBAL PC1.2.1 0x00B0AB4C XB1.2.1 ? PC1.2 0x00B0AB4C PC1.1 0x00ACBC20 PC1.0 0x00AB6620 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_MapMarker_OptInt[2] = {
    { "Map Marker", SCRIPT_PARAM_MAP_MARKER, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AB64 XB1.2.1 ? PC1.2 0x00B0AB64 PC1.1 0x00ACBC38 PC1.0 0x00AB6638 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_ActorBase[1] = {
    { "Actor Base", SCRIPT_PARAM_ACTOR_BASE, false },
};

// GLOBAL PC1.2.1 0x00B0AB70 XB1.2.1 ? PC1.2 0x00B0AB70 PC1.1 0x00ACBC44 PC1.0 0x00AB6644 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_ActorBase_OptInt[2] = {
    { "Actor Base", SCRIPT_PARAM_ACTOR_BASE, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AB88 XB1.2.1 ? PC1.2 0x00B0AB88 PC1.1 0x00ACBC5C PC1.0 0x00AB665C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Object_Int[2] = {
    { "Object", SCRIPT_PARAM_OBJECT, false },
    { "Integer", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0ABA0 XB1.2.1 ? PC1.2 0x00B0ABA0 PC1.1 0x00ACBC74 PC1.0 0x00AB6674 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptContainerRef[1] = {
    { "Container (optional)", SCRIPT_PARAM_CONTAINER_REF, true },
};

// GLOBAL PC1.2.1 0x00B0ABAC XB1.2.1 ? PC1.2 0x00B0ABAC PC1.1 0x00ACBC80 PC1.0 0x00AB6680 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptActor[1] = {
    { "Actor (optional)", SCRIPT_PARAM_ACTOR, true },
};

// GLOBAL PC1.2.1 0x00B0ABB8 XB1.2.1 ? PC1.2 0x00B0ABB8 PC1.1 0x00ACBC8C PC1.0 0x00AB668C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Char_TwoOptInts[3] = {
    { "Filename", SCRIPT_PARAM_CHAR, false },
    { "Emotion", SCRIPT_PARAM_INT, true },
    { "EmotionValue", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0ABDC XB1.2.1 ? PC1.2 0x00B0ABDC PC1.1 0x00ACBCB0 PC1.0 0x00AB66B0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_CrimeType_OptActor[2] = {
    { "Crime Type", SCRIPT_PARAM_CRIME_TYPE, false },
    { "Actor (optional)", SCRIPT_PARAM_ACTOR, true },
};
// GLOBAL PC1.2.1 0x00B0ABF4 XB1.2.1 ? PC1.2 0x00B0ABF4 PC1.1 0x00ACBCC8 PC1.0 0x00AB66C8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_CrimeType_TwoActors[3] = {
    { "Crime Type", SCRIPT_PARAM_CRIME_TYPE, false },
    { "Criminal", SCRIPT_PARAM_ACTOR, false },
    { "Victim", SCRIPT_PARAM_ACTOR, false },
};

// GLOBAL PC1.2.1 0x00B0AC18 XB1.2.1 ? PC1.2 0x00B0AC18 PC1.1 0x00ACBCEC PC1.0 0x00AB66EC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_FourFloats_World[5] = {
    { "X", SCRIPT_PARAM_FLOAT, false },
    { "Y", SCRIPT_PARAM_FLOAT, false },
    { "Z", SCRIPT_PARAM_FLOAT, false },
    { "Rotation", SCRIPT_PARAM_FLOAT, false },
    { "Worldspace", SCRIPT_PARAM_WORLD, false },
};

// GLOBAL PC1.2.1 0x00B0AC54 XB1.2.1 ? PC1.2 0x00B0AC54 PC1.1 0x00ACBD28 PC1.0 0x00AB6728 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_FourFloats_Cell[5] = {
    { "X", SCRIPT_PARAM_FLOAT, false },
    { "Y", SCRIPT_PARAM_FLOAT, false },
    { "Z", SCRIPT_PARAM_FLOAT, false },
    { "Rotation", SCRIPT_PARAM_FLOAT, false },
    { "Interior Cell", SCRIPT_PARAM_CELL, false },
};

// GLOBAL PC1.2.1 0x00B0AC90 XB1.2.1 ? PC1.2 0x00B0AC90 PC1.1 0x00ACBD64 PC1.0 0x00AB6764 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Actor_OptCrimeType[2] = {
    { "Actor", SCRIPT_PARAM_ACTOR, false },
    { "Crime Type (optional)", SCRIPT_PARAM_CRIME_TYPE, true },
};

// GLOBAL PC1.2.1 0x00B0ACA8 XB1.2.1 ? PC1.2 0x00B0ACA8 PC1.1 0x00ACBD7C PC1.0 0x00AB677C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_World_TwoInts[3] = {
    { "WorldSpace", SCRIPT_PARAM_WORLD, false },
    { "Cell X", SCRIPT_PARAM_INT, false },
    { "Cell Y", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0ACCC XB1.2.1 ? PC1.2 0x00B0ACCC PC1.1 0x00ACBDA0 PC1.0 0x00AB67A0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Package[1] = {
    { "Package", SCRIPT_PARAM_PACKAGE, false },
};

// GLOBAL PC1.2.1 0x00B0ACD8 XB1.2.1 ? PC1.2 0x00B0ACD8 PC1.1 0x00ACBDAC PC1.0 0x00AB67AC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptCombatStyle[1] = {
    { "Combat Style (optional)", SCRIPT_PARAM_COMBAT_STYLE, true },
};

// GLOBAL PC1.2.1 0x00B0ACE4 XB1.2.1 ? PC1.2 0x00B0ACE4 PC1.1 0x00ACBDB8 PC1.0 0x00AB67B8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptMagicEffect[1] = {
    { "Magic Effect (optional)", SCRIPT_PARAM_MAGIC_EFFECT, true },
};
// GLOBAL PC1.2.1 0x00B0ACF0 XB1.2.1 ? PC1.2 0x00B0ACF0 PC1.1 0x00ACBDC4 PC1.0 0x00AB67C4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_MagicEffect[1] = {
    { "Magic Effect", SCRIPT_PARAM_MAGIC_EFFECT, false },
};

// GLOBAL PC1.2.1 0x00B0ACFC XB1.2.1 ? PC1.2 0x00B0ACFC PC1.1 0x00ACBDD0 PC1.0 0x00AB67D0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptContainerRef_OptInt[2] = {
    { "Container (optional)", SCRIPT_PARAM_CONTAINER_REF, true },
    { "Ownership Added (optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AD14 XB1.2.1 ? PC1.2 0x00B0AD14 PC1.1 0x00ACBDE8 PC1.0 0x00AB67E8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptCell_OptObjectref[2] = {
    { "Cell (optional)", SCRIPT_PARAM_CELL, true },
    { "ObjectReferenceID (optional)", SCRIPT_PARAM_OBJECTREF, true },
};

// GLOBAL PC1.2.1 0x00B0AD2C XB1.2.1 ? PC1.2 0x00B0AD2C PC1.1 0x00ACBE00 PC1.0 0x00AB6800 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_FormType[1] = {
    { "Form Type", SCRIPT_PARAM_FORM_TYPE, false },
};

// GLOBAL PC1.2.1 0x00B0AD38 XB1.2.1 ? PC1.2 0x00B0AD38 PC1.1 0x00ACBE0C PC1.0 0x00AB680C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Weather[1] = {
    { "Weather ID", SCRIPT_PARAM_WEATHER, false },
};

// GLOBAL PC1.2.1 0x00B0AD44 XB1.2.1 ? PC1.2 0x00B0AD44 PC1.1 0x00ACBE18 PC1.0 0x00AB6818 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Weather_OptInt[2] = {
    { "Weather ID", SCRIPT_PARAM_WEATHER, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AD5C XB1.2.1 ? PC1.2 0x00B0AD5C PC1.1 0x00ACBE30 PC1.0 0x00AB6830 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Topic_OptInt_OptNpc_TwoOptInts[5] = {
    { "Topic", SCRIPT_PARAM_TOPIC, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
    { "NPC (Optional)", SCRIPT_PARAM_NPC, true },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AD98 XB1.2.1 ? PC1.2 0x00B0AD98 PC1.1 0x00ACBE6C PC1.0 0x00AB686C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Actor_Topic_OptInt[3] = {
    { "Actor", SCRIPT_PARAM_ACTOR, false },
    { "Topic", SCRIPT_PARAM_TOPIC, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0ADBC XB1.2.1 ? PC1.2 0x00B0ADBC PC1.1 0x00ACBE90 PC1.0 0x00AB6890 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_OptOwner[1] = {
    { "Owner(optional)", SCRIPT_PARAM_OWNER, true },
};

// GLOBAL PC1.2.1 0x00B0ADC8 XB1.2.1 ? PC1.2 0x00B0ADC8 PC1.1 0x00ACBE9C PC1.0 0x00AB689C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Cell_OptOwner[2] = {
    { "Cell", SCRIPT_PARAM_CELL, false },
    { "Owner(optional)", SCRIPT_PARAM_OWNER, true },
};

// GLOBAL PC1.2.1 0x00B0ADE0 XB1.2.1 ? PC1.2 0x00B0ADE0 PC1.1 0x00ACBEB4 PC1.0 0x00AB68B4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Cell_Char[2] = {
    { "Cell", SCRIPT_PARAM_CELL, false },
    { "String", SCRIPT_PARAM_CHAR, false },
};

// GLOBAL PC1.2.1 0x00B0ADF8 XB1.2.1 ? PC1.2 0x00B0ADF8 PC1.1 0x00ACBECC PC1.0 0x00AB68CC XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_MagicEffect_OptFloat[2] = {
    { "Magic Effect", SCRIPT_PARAM_MAGIC_EFFECT, false },
    { "Time(optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0AE10 XB1.2.1 ? PC1.2 0x00B0AE10 PC1.1 0x00ACBEE4 PC1.0 0x00AB68E4 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_ShaderEffect_OptFloat[2] = {
    { "Effect Shader ID", SCRIPT_PARAM_SHADER_EFFECT, false },
    { "Time(optional)", SCRIPT_PARAM_FLOAT, true },
};

// GLOBAL PC1.2.1 0x00B0AE58 XB1.2.1 ? PC1.2 0x00B0AE58 PC1.1 0x00ACBF2C PC1.0 0x00AB692C XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoFloats[2] = {
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
};

// GLOBAL PC1.2.1 0x00B0AE70 XB1.2.1 ? PC1.2 0x00B0AE70 PC1.1 0x00ACBF44 PC1.0 0x00AB6944 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Float_Int[2] = {
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Int", SCRIPT_PARAM_INT, false },
};

// GLOBAL PC1.2.1 0x00B0AE88 XB1.2.1 ? PC1.2 0x00B0AE88 PC1.1 0x00ACBF60 PC1.0 0x00AB6960 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_SixFloats[6] = {
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
    { "Float", SCRIPT_PARAM_FLOAT, false },
};

// GLOBAL PC1.2.1 0x00B0AED0 XB1.2.1 ? PC1.2 0x00B0AED0 PC1.1 0x00ACBFA8 PC1.0 0x00AB69A8 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_TwoOptInts[2] = {
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AEE8 XB1.2.1 ? PC1.2 0x00B0AEE8 PC1.1 0x00ACBFC0 PC1.0 0x00AB69C0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Int_ThreeOptInts[4] = {
    { "Integer", SCRIPT_PARAM_INT, false },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
    { "Integer (Optional)", SCRIPT_PARAM_INT, true },
};

// GLOBAL PC1.2.1 0x00B0AF18 XB1.2.1 ? PC1.2 0x00B0AF18 PC1.1 0x00ACBFF0 PC1.0 0x00AB69F0 XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_World[1] = {
    { "WorldSpace", SCRIPT_PARAM_WORLD, false },
};

// GLOBAL PC1.2.1 0x00B0AF30 XB1.2.1 ? PC1.2 0x00B0AF30 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static SCRIPT_PARAMETER g_akParams_Objectref_Int[2] = {
    { "ObjectReferenceID", SCRIPT_PARAM_OBJECTREF, false },
    { "Integer", SCRIPT_PARAM_INT, false },
};

// Script block types (Begin GameMode, OnAdd, ...), laid out like script functions.
// GLOBAL PC1.2.1 0x00B0AF48 XB1.2.1 ? PC1.2 0x00B0AF48 PC1.1 0x00ACC008 PC1.0 0x00AB6A08 XB1.0 ?. Name src: inferred
SCRIPT_FUNCTION g_akBlockTypeFunctions[31] = {
    { "GameMode", "", (SCRIPT_OUTPUT)0x0, "", false, 0, 0, 0, &Script::GameModeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "MenuMode", "", (SCRIPT_OUTPUT)0x1, "", false, 0, 1, g_akParams_OptInt, &Script::MenuModeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnActivate", "", (SCRIPT_OUTPUT)0x2, "", true, 0, 1, g_akParams_OptActor, &Script::OnActivateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnAdd", "", (SCRIPT_OUTPUT)0x3, "", true, 0, 1, g_akParams_OptContainerRef, &Script::OnAddFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnEquip", "", (SCRIPT_OUTPUT)0x4, "", true, 0, 1, g_akParams_OptContainerRef, &Script::ActorOnEquipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnUnequip", "", (SCRIPT_OUTPUT)0x5, "", true, 0, 1, g_akParams_OptContainerRef, &Script::OnUnequipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnDrop", "", (SCRIPT_OUTPUT)0x6, "", true, 0, 1, g_akParams_OptContainerRef, &Script::OnDropFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnYield_unused", "", (SCRIPT_OUTPUT)0x7, "", true, 0, 1, g_akParams_OptActor, &Script::OnYieldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnHit", "", (SCRIPT_OUTPUT)0x8, "", true, 0, 1, g_akParams_OptActor, &Script::OnHitFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnHitWith", "", (SCRIPT_OUTPUT)0x9, "", true, 0, 1, g_akParams_OptObject, &Script::OnHitWithFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnDeath", "", (SCRIPT_OUTPUT)0xA, "", true, 0, 1, g_akParams_OptActor, &Script::OnDeathFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnMurder", "", (SCRIPT_OUTPUT)0xB, "", true, 0, 1, g_akParams_OptActor, &Script::OnMurderFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnKnockout", "", (SCRIPT_OUTPUT)0xC, "", true, 0, 0, 0, &Script::OnKnockoutFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnAlarm", "", (SCRIPT_OUTPUT)0xD, "", true, 0, 2, g_akParams_CrimeType_OptActor, &Script::OnAlarmFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnAlarmVictim", "", (SCRIPT_OUTPUT)0xE, "", true, 0, 2, g_akParams_CrimeType_OptActor, &Script::OnAlarmVictimFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnPackageStart", "", (SCRIPT_OUTPUT)0xF, "", true, 0, 1, g_akParams_Package, &Script::OnPackageStartFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnPackageDone", "OnPackageEnd", FLOW_BEGIN, "", true, 0, 1, g_akParams_Package, &Script::OnPackageEndFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ScriptEffectStart", "", (SCRIPT_OUTPUT)0x11, "", true, 0, 0, 0, &Script::ScriptEffectStartFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ScriptEffectFinish", "", FLOW_SHORT, "", true, 0, 0, 0, &Script::ScriptEffectFinishFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ScriptEffectUpdate", "", FLOW_LONG, "", true, 0, 0, 0, &Script::ScriptEffectUpdateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnPackageChange", "", FLOW_FLOAT, "", true, 0, 1, g_akParams_Package, &Script::OnPackageChangeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnLoad", "", FLOW_SET, "", true, 0, 0, 0, &Script::OnLoadFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnMagicEffectHit", "", FLOW_IF, "", true, 0, 1, g_akParams_OptMagicEffect, &Script::OnMagicEffectHitFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnSell", "", FLOW_ELSE, "", true, 0, 1, g_akParams_OptActor, &Script::OnSellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnTrigger", "", FLOW_ELSEIF, "", true, 0, 1, g_akParams_OptObjectref, &Script::OnTriggerFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnStartCombat", "", FLOW_ENDIF, "", true, 0, 1, g_akParams_OptActor, &Script::OnStartCombatFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnTriggerActor", "", FLOW_WHILE, "", true, 0, 1, g_akParams_OptObjectref, &Script::OnTriggerActorFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnTriggerMob", "", FLOW_ENDWHILE, "", true, 0, 1, g_akParams_OptObjectref, &Script::OnTriggerMobFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnActorEquip", "", FLOW_REFERENCE_FUNCTION, "", true, 0, 1, g_akParams_Object, &Script::ActorOnEquipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnActorUnequip", "", FLOW_SCRIPTNAME, "", true, 0, 1, g_akParams_Object, &Script::OnUnequipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OnReset", "", FLOW_RETURN, "", true, 0, 0, 0, &Script::OnResetFunction, &ScriptCompiler::StandardCompile, 0, false, false },
};

// Script functions by opcode - 0x1000; the last entry ends the table.
// GLOBAL PC1.2.1 0x00B0C8C0 XB1.2.1 ? PC1.2 0x00B0C8C0 PC1.1 0x00ACD958 PC1.0 0x00AB8380 XB1.0 ?. Name src: OR PDB
SCRIPT_FUNCTION scriptFunctions[370] = {
    { "MessageBox", "", FUNCTION_MESSAGE_BOX, "", false, 0, 1, g_akParams_Char, &Script::MessageBoxFunction, &ScriptCompiler::MessageBoxCompile, 0, false, false },
    { "GetDistance", "", FUNCTION_GET_DISTANCE, "", true, 0, 1, g_akParams_Objectref, &Script::GetDistanceFunction, &ScriptCompiler::StandardCompile, &Script::GetDistanceConditionFunction, false, false },
    { "AddItem", "", FUNCTION_ADD_ITEM, "", true, 0, 2, g_akParams_InventoryObject_Int, &Script::AddItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetEssential", "", FUNCTION_SET_ESSENTIAL, "", false, 0, 2, g_akParams_ActorBase_OptInt, &Script::SetEssentialFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Rotate", "", FUNCTION_ROTATE, "", true, 0, 2, g_akParams_Axis_Int, &Script::RotateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetLocked", "", FUNCTION_GET_LOCKED, "", true, 0, 0, 0, &Script::GetLockedFunction, &ScriptCompiler::StandardCompile, &Script::GetLockedConditionFunction, false, false },
    { "GetPos", "", FUNCTION_GET_POS, "", true, 0, 1, g_akParams_Axis, &Script::GetPosFunction, &ScriptCompiler::StandardCompile, &Script::GetPosConditionFunction, false, false },
    { "SetPos", "", FUNCTION_SET_POS, "", true, 0, 2, g_akParams_Axis_Float, &Script::SetPosFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetAngle", "", FUNCTION_GET_ANGLE, "", true, 0, 1, g_akParams_Axis, &Script::GetAngleFunction, &ScriptCompiler::StandardCompile, &Script::GetAngleConditionFunction, false, false },
    { "SetAngle", "", FUNCTION_SET_ANGLE, "", true, 0, 2, g_akParams_Axis_Float, &Script::SetAngleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetStartingPos", "", FUNCTION_GET_STARTING_POS, "", true, 0, 1, g_akParams_Axis, &Script::GetStartingPosFunction, &ScriptCompiler::StandardCompile, &Script::GetStartingPosConditionFunction, false, false },
    { "GetStartingAngle", "", FUNCTION_GET_STARTING_ANGLE, "", true, 0, 1, g_akParams_Axis, &Script::GetStartingAngleFunction, &ScriptCompiler::StandardCompile, &Script::GetStartingAngleConditionFunction, false, false },
    { "GetSecondsPassed", "", FUNCTION_GET_SECONDS_PASSED, "", false, 0, 0, 0, &Script::GetSecondsPassedFunction, &ScriptCompiler::StandardCompile, &Script::GetSecondsPassedConditionFunction, false, false },
    { "Activate", "", FUNCTION_ACTIVATE, "", true, 0, 2, g_akParams_OptObjectref_OptInt, &Script::ActivateFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetActorValue", "GetAV", FUNCTION_GET_ACTOR_VALUE, "Get an actor value. [player.getav luck]", true, 0, 1, g_akParams_ActorValue, &Script::GetActorValueFunction, &ScriptCompiler::StandardCompile, &Script::GetActorValueConditionFunction, false, false },
    { "SetActorValue", "SetAV", FUNCTION_SET_ACTOR_VALUE, "Set an actor value. [player.setav luck, 75]", true, 0, 2, g_akParams_ActorValue_Int, &Script::SetActorValueFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModActorValue", "ModAV", FUNCTION_MOD_ACTOR_VALUE, "Modify an actor value. [player.modav luck, -10]", true, 0, 2, g_akParams_ActorValue_Int, &Script::ModActorValueFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetAtStart", "", FUNCTION_SET_AT_START, "", true, 0, 0, 0, &Script::SetAtStartFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCurrentTime", "", FUNCTION_GET_CURRENT_TIME, "", false, 0, 0, 0, &Script::GetCurrentTimeFunction, &ScriptCompiler::StandardCompile, &Script::GetCurrentTimeConditionFunction, false, false },
    { "PlayGroup", "", FUNCTION_PLAY_GROUP, "IE: PlayGroup SEQNAME 1", true, 0, 2, g_akParams_AnimGroup_Int, &Script::PlayGroupFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "LoopGroup", "", FUNCTION_LOOP_GROUP, "", true, 0, 3, g_akParams_AnimGroup_TwoInts, &Script::LoopGroupFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SkipAnim", "", FUNCTION_SKIP_ANIM, "", true, 0, 0, 0, &Script::SkipAnimFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StartCombat", "", FUNCTION_START_COMBAT, "", true, 0, 1, g_akParams_Actor, &Script::StartCombatFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopCombat", "", FUNCTION_STOP_COMBAT, "", true, 0, 0, 0, &Script::StopCombatFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetScale", "", FUNCTION_GET_SCALE, "", true, 0, 0, 0, &Script::GetScaleFunction, &ScriptCompiler::StandardCompile, &Script::GetScaleConditionFunction, false, false },
    { "UnusedFunction1", "", FUNCTION_UNUSED_1, "", true, 0, 0, 0, 0, &ScriptCompiler::StandardCompile, 0, false, false },
    { "UnusedFunction2", "", FUNCTION_UNUSED_2, "", true, 0, 0, 0, 0, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetLineOfSight", "GetLOS", FUNCTION_GET_LINE_OF_SIGHT, "", true, 0, 1, g_akParams_Objectref, &Script::GetLOSFunction, &ScriptCompiler::StandardCompile, (bool (*)(CONDITION_FUNCTION_ARGS))&Script::GetLOSConditionFunction, false, false },
    { "AddSpell", "", FUNCTION_ADD_SPELL, "", true, 0, 1, g_akParams_SpellItem, &Script::AddSpellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RemoveSpell", "", FUNCTION_REMOVE_SPELL, "", true, 0, 1, g_akParams_SpellItem, &Script::RemoveSpellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Cast", "", FUNCTION_CAST, "", true, 0, 2, g_akParams_MagicItem_Objectref, &Script::CastFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetButtonPressed", "", FUNCTION_GET_BUTTON_PRESSED, "", false, 0, 0, 0, &Script::GetButtonPressedFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetInSameCell", "", FUNCTION_GET_IN_SAME_CELL, "", true, 0, 1, g_akParams_Objectref, &Script::GetInSameCell, &ScriptCompiler::StandardCompile, &Script::GetInSameCellConditionFunction, false, false },
    { "Enable", "", FUNCTION_ENABLE, "", true, 0, 0, 0, &Script::EnableFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Disable", "", FUNCTION_DISABLE, "", true, 0, 0, 0, &Script::DisableFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDisabled", "", FUNCTION_GET_DISABLED, "", true, 0, 0, 0, &Script::GetDisabledFunction, &ScriptCompiler::StandardCompile, &Script::GetDisabledConditionFunction, false, false },
    { "MenuMode", "", FUNCTION_MENU_MODE, "", false, 0, 1, g_akParams_OptInt, &Script::MenuModeFunction, &ScriptCompiler::StandardCompile, &Script::GetMenuModeConditionFunction, false, false },
    { "PlaceAtMe", "", FUNCTION_PLACE_AT_ME, "", true, 0, 4, g_akParams_Object_ThreeOptInts, &Script::PlaceAtMeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlaySound", "", FUNCTION_PLAY_SOUND, "", false, 0, 1, g_akParams_Sound, &Script::PlaySoundFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDisease", "", FUNCTION_GET_DISEASE, "", true, 0, 0, 0, &Script::GetDisease, &ScriptCompiler::StandardCompile, &Script::GetDiseaseConditionFunction, false, false },
    { "GetVampire", "", FUNCTION_GET_VAMPIRE, "", true, 0, 0, 0, &Script::GetVampire, &ScriptCompiler::StandardCompile, &Script::GetVampireConditionFunction, false, false },
    { "GetClothingValue", "", FUNCTION_GET_CLOTHING_VALUE, "", true, 0, 0, 0, &Script::GetClothingValue, &ScriptCompiler::StandardCompile, &Script::GetClothingValueConditionFunction, false, false },
    { "SameFaction", "", FUNCTION_SAME_FACTION, "", true, 0, 1, g_akParams_Actor, &Script::SameFaction, &ScriptCompiler::StandardCompile, &Script::SameFactionConditionFunction, false, false },
    { "SameRace", "", FUNCTION_SAME_RACE, "", true, 0, 1, g_akParams_Actor, &Script::SameRace, &ScriptCompiler::StandardCompile, &Script::SameRaceConditionFunction, false, false },
    { "SameSex", "", FUNCTION_SAME_SEX, "", true, 0, 1, g_akParams_Actor, &Script::SameSex, &ScriptCompiler::StandardCompile, &Script::SameSexConditionFunction, false, false },
    { "GetDetected", "", FUNCTION_GET_DETECTED, "", true, 0, 1, g_akParams_Actor, &Script::GetDetected, &ScriptCompiler::StandardCompile, &Script::GetDetectedConditionFunction, false, false },
    { "GetDead", "", FUNCTION_GET_DEAD, "", true, 0, 0, 0, &Script::GetDead, &ScriptCompiler::StandardCompile, &Script::GetDeadConditionFunction, false, false },
    { "GetItemCount", "", FUNCTION_GET_ITEM_COUNT, "", true, 0, 1, g_akParams_InventoryObject, &Script::GetItemCount, &ScriptCompiler::StandardCompile, &Script::GetItemCountConditionFunction, false, false },
    { "GetGold", "", FUNCTION_GET_GOLD, "", true, 0, 0, 0, &Script::GetGold, &ScriptCompiler::StandardCompile, &Script::GetGoldConditionFunction, false, false },
    { "GetSleeping", "", FUNCTION_GET_SLEEPING, "", true, 0, 0, 0, &Script::GetSleeping, &ScriptCompiler::StandardCompile, &Script::GetSleepingConditionFunction, false, false },
    { "GetTalkedToPC", "", FUNCTION_GET_TALKED_TO_PC, "", true, 0, 0, 0, &Script::GetTalkedToPC, &ScriptCompiler::StandardCompile, &Script::GetTalkedToPCConditionFunction, false, false },
    { "Say", "", FUNCTION_SAY, "", true, 0, 5, g_akParams_Topic_OptInt_OptNpc_TwoOptInts, &Script::SayFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SayTo", "", FUNCTION_SAY_TO, "", true, 0, 3, g_akParams_Actor_Topic_OptInt, &Script::SayToFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetScriptVariable", "", FUNCTION_GET_SCRIPT_VAR, "", false, 0, 2, g_akParams_Objectref_ScriptVar, 0, &ScriptCompiler::StandardCompile, &Script::GetScriptVariableConditionFunction, false, false },
    { "StartQuest", "", FUNCTION_START_QUEST, "", false, 0, 1, g_akParams_Quest, &Script::StartQuestFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopQuest", "", FUNCTION_STOP_QUEST, "", false, 0, 1, g_akParams_Quest, &Script::StopQuestFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetQuestRunning", "GetQR", FUNCTION_GET_QUEST_RUNNING, "", false, 0, 1, g_akParams_Quest, &Script::GetQuestRunning, &ScriptCompiler::StandardCompile, &Script::GetQuestRunningConditionFunction, false, false },
    { "SetStage", "", FUNCTION_SET_STAGE, "", false, 0, 2, g_akParams_Quest_Stage, &Script::SetStageFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetStage", "", FUNCTION_GET_STAGE, "", false, 0, 1, g_akParams_Quest, &Script::GetStage, &ScriptCompiler::StandardCompile, &Script::GetStageConditionFunction, false, false },
    { "GetStageDone", "", FUNCTION_GET_STAGE_DONE, "", false, 0, 2, g_akParams_Quest_Stage, &Script::GetStageDone, &ScriptCompiler::StandardCompile, &Script::GetStageDoneConditionFunction, false, false },
    { "GetFactionRankDifference", "", FUNCTION_GET_FACTION_RANK_DIFFERENCE, "", true, 0, 2, g_akParams_Faction_Actor, &Script::GetFactionRankDifference, &ScriptCompiler::StandardCompile, &Script::GetFactionRankDifferenceConditionFunction, false, false },
    { "GetAlarmed", "", FUNCTION_GET_ALARMED, "", true, 0, 0, 0, &Script::GetAlarmed, &ScriptCompiler::StandardCompile, &Script::GetAlarmedConditionFunction, false, false },
    { "IsRaining", "", FUNCTION_IS_RAINING, "", false, 0, 0, 0, &Script::GetIsRaining, &ScriptCompiler::StandardCompile, &Script::GetIsRainingConditionFunction, false, false },
    { "GetAttacked", "", FUNCTION_GET_ATTACKED, "", true, 0, 0, 0, &Script::GetAttacked, &ScriptCompiler::StandardCompile, &Script::GetAttackedConditionFunction, false, false },
    { "GetIsCreature", "", FUNCTION_GET_IS_CREATURE, "", true, 0, 0, 0, &Script::GetIsCreature, &ScriptCompiler::StandardCompile, &Script::GetIsCreatureConditionFunction, false, false },
    { "GetLockLevel", "", FUNCTION_GET_LOCK_LEVEL, "", true, 0, 0, 0, &Script::GetLockLevelFunction, &ScriptCompiler::StandardCompile, &Script::GetLockLevelConditionFunction, false, false },
    { "GetShouldAttack", "", FUNCTION_GET_SHOULD_ATTACK, "", true, 0, 1, g_akParams_Actor, &Script::GetShouldAttack, &ScriptCompiler::StandardCompile, &Script::GetShouldAttackConditionFunction, false, false },
    { "GetInCell", "", FUNCTION_GET_IN_CELL, "", true, 0, 1, g_akParams_Cell, &Script::GetInCell, &ScriptCompiler::StandardCompile, &Script::GetInCellConditionFunction, false, false },
    { "GetIsClass", "", FUNCTION_GET_IS_CLASS, "", true, 0, 1, g_akParams_Class, &Script::GetIsClass, &ScriptCompiler::StandardCompile, &Script::GetIsClassConditionFunction, true, false },
    { "GetIsRace", "", FUNCTION_GET_IS_RACE, "", true, 0, 1, g_akParams_Race, &Script::GetIsRace, &ScriptCompiler::StandardCompile, &Script::GetIsRaceConditionFunction, true, false },
    { "GetIsSex", "", FUNCTION_GET_IS_SEX, "", true, 0, 1, g_akParams_Sex, &Script::GetIsSex, &ScriptCompiler::StandardCompile, &Script::GetIsSexConditionFunction, true, false },
    { "GetInFaction", "", FUNCTION_GET_IN_FACTION, "", true, 0, 1, g_akParams_Faction, &Script::GetInFaction, &ScriptCompiler::StandardCompile, &Script::GetInFactionConditionFunction, true, false },
    { "GetIsID", "", FUNCTION_GET_IS_ID, "", true, 0, 1, g_akParams_Object, &Script::GetIsID, &ScriptCompiler::StandardCompile, &Script::GetIsIDConditionFunction, true, false },
    { "GetFactionRank", "", FUNCTION_GET_FACTION_RANK, "", true, 0, 1, g_akParams_Faction, &Script::GetFactionRank, &ScriptCompiler::StandardCompile, &Script::GetFactionRankConditionFunction, true, false },
    { "GetGlobalValue", "", FUNCTION_GET_GLOBAL_VALUE, "", false, 0, 1, g_akParams_Global, &Script::GetGlobalValue, &ScriptCompiler::StandardCompile, &Script::GetGlobalValueConditionFunction, false, false },
    { "IsSnowing", "", FUNCTION_IS_SNOWING, "", false, 0, 0, 0, &Script::GetIsSnowing, &ScriptCompiler::StandardCompile, &Script::GetIsSnowingConditionFunction, false, false },
    { "GetDisposition", "", FUNCTION_GET_DISPOSITION, "", true, 0, 1, g_akParams_Actor, &Script::GetDisposition, &ScriptCompiler::StandardCompile, &Script::GetDispositionConditionFunction, false, false },
    { "GetRandomPercent", "", FUNCTION_GET_RANDOMPERCENT, "", false, 0, 0, 0, &Script::GetRandomPercent, &ScriptCompiler::StandardCompile, &Script::GetRandomPercentConditionFunction, false, false },
    { "StreamMusic", "", FUNCTION_STREAM_MUSIC, "", false, 0, 1, g_akParams_Char, &Script::StreamMusicFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetQuestVariable", "", FUNCTION_GET_QUEST_VAR, "", false, 0, 2, g_akParams_Quest_ScriptVar, 0, &ScriptCompiler::StandardCompile, &Script::GetScriptVariableConditionFunction, false, false },
    { "GetLevel", "", FUNCTION_GET_LEVEL, "", true, 0, 0, 0, &Script::GetLevel, &ScriptCompiler::StandardCompile, &Script::GetLevelConditionFunction, false, false },
    { "GetArmorRating", "", FUNCTION_GET_ARMOR_RATING, "", true, 0, 0, 0, &Script::GetArmorRating, &ScriptCompiler::StandardCompile, &Script::GetArmorRatingConditionFunction, false, false },
    { "RemoveItem", "", FUNCTION_REMOVE_ITEM, "", true, 0, 2, g_akParams_InventoryObject_Int, &Script::RemoveItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModDisposition", "", FUNCTION_MOD_DISPOSITION, "", true, 0, 2, g_akParams_Actor_Int, &Script::ModDisposition, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDeadCount", "", FUNCTION_GET_DEAD_COUNT, "", false, 0, 1, g_akParams_ActorBase, &Script::GetDeadCount, &ScriptCompiler::StandardCompile, &Script::GetDeadCountConditionFunction, false, false },
    { "ShowMap", "", FUNCTION_SHOW_MAP, "", false, 0, 2, g_akParams_MapMarker_OptInt, &Script::ShowMap, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StartConversation", "", FUNCTION_START_CONVERSATION, "Start a conversation [Bob.StartConversation Joe, SecretTopic]", true, 0, 2, g_akParams_Actor_OptTopic, &Script::StartConversation, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Drop", "", FUNCTION_DROP, "", true, 0, 2, g_akParams_InventoryObject_Int, &Script::DropItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "AddTopic", "", FUNCTION_ADD_TOPIC, "", false, 0, 1, g_akParams_Topic, &Script::AddTopicFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Message", "", FUNCTION_MESSAGE, "", false, 0, 1, g_akParams_Char, &Script::MessageFunction, &ScriptCompiler::MessageCompile, 0, false, false },
    { "SetAlert", "", FUNCTION_SET_ALERT, "", true, 0, 1, g_akParams_Int, &Script::SetAlertFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetIsAlerted", "", FUNCTION_GET_ALERT, "", true, 0, 0, 0, &Script::GetAlertFunction, &ScriptCompiler::StandardCompile, &Script::GetAlertConditionFunction, false, false },
    { "Look", "", FUNCTION_LOOK, "", true, 0, 1, g_akParams_Objectref, &Script::LookFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopLook", "", FUNCTION_STOP_LOOK, "", true, 0, 0, 0, &Script::StopLookFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "EvaluatePackage", "evp", FUNCTION_EVALUATE_PACKAGE, "", true, 0, 0, 0, &Script::EvaluatePackageFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Yield", "", FUNCTION_YIELD, "", true, 0, 0, 0, &Script::YieldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "EnablePlayerControls", "", FUNCTION_ENABLE_PLAYER_CONTROLS, "", false, 0, 0, 0, &Script::EnablePlayerControlsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DisablePlayerControls", "", FUNCTION_DISABLE_PLAYER_CONTROLS, "", false, 0, 0, 0, &Script::DisablePlayerControlsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPlayerControlsDisabled", "", FUNCTION_GET_PLAYER_CONTROLS_DISABLED, "", false, 0, 0, 0, &Script::GetPlayerControlsDisabledFunction, &ScriptCompiler::StandardCompile, &Script::GetPlayerControlsDisabledConditionFunction, false, false },
    { "GetHeadingAngle", "", FUNCTION_GET_HEADING_ANGLE, "", true, 0, 1, g_akParams_Objectref, &Script::GetHeadingAngleFunction, &ScriptCompiler::StandardCompile, &Script::GetHeadingAngleConditionFunction, false, false },
    { "PickIdle", "", FUNCTION_PICK_IDLE, "", true, 0, 0, 0, &Script::PickIdleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsWeaponOut", "", FUNCTION_IS_WEAPON_OUT, "", true, 0, 0, 0, &Script::IsWeaponOutFunction, &ScriptCompiler::StandardCompile, &Script::IsWeaponOutConditionFunction, false, false },
    { "IsTorchOut", "", FUNCTION_IS_TORCH_OUT, "", true, 0, 0, 0, &Script::IsTorchOutFunction, &ScriptCompiler::StandardCompile, &Script::IsTorchOutConditionFunction, false, false },
    { "IsShieldOut", "", FUNCTION_IS_SHIELD_OUT, "", true, 0, 0, 0, &Script::IsShieldOutFunction, &ScriptCompiler::StandardCompile, &Script::IsShieldOutConditionFunction, false, false },
    { "IsYielding", "", FUNCTION_IS_YIELDING, "", true, 0, 0, 0, &Script::IsYieldingFunction, &ScriptCompiler::StandardCompile, &Script::IsYieldingConditionFunction, false, false },
    { "IsActionRef", "", FUNCTION_IS_ACTION_REF, "", true, 0, 1, g_akParams_Objectref, &Script::IsActionRefFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsFacingUp", "", FUNCTION_IS_FACING_UP, "", true, 0, 0, 0, &Script::IsFacingUpFunction, &ScriptCompiler::StandardCompile, &Script::IsFacingUpConditionFunction, false, false },
    { "GetKnockedState", "", FUNCTION_GET_KNOCKED_STATE, "", true, 0, 0, 0, &Script::GetKnockedStateFunction, &ScriptCompiler::StandardCompile, &Script::GetKnockedStateConditionFunction, false, false },
    { "GetWeaponAnimType", "", FUNCTION_GET_WEAPON_ANIM_TYPE, "", true, 0, 0, 0, &Script::GetWeaponAnimTypeFunction, &ScriptCompiler::StandardCompile, &Script::GetWeaponAnimTypeConditionFunction, false, false },
    { "GetWeaponSkillType", "", FUNCTION_GET_WEAPON_SKILL_TYPE, "", true, 0, 0, 0, &Script::GetWeaponSkillTypeFunction, &ScriptCompiler::StandardCompile, &Script::GetWeaponSkillTypeConditionFunction, false, false },
    { "GetCurrentAIPackage", "", FUNCTION_GET_CURRENT_AI_PACKAGE, "", true, 0, 0, 0, &Script::GetCurrentAIPackageFunction, &ScriptCompiler::StandardCompile, &Script::GetCurrentAIPackageConditionFunction, false, false },
    { "IsWaiting", "", FUNCTION_IS_WAITING, "", true, 0, 0, 0, &Script::IsWaitingFunction, &ScriptCompiler::StandardCompile, &Script::IsWaitingConditionFunction, false, false },
    { "IsIdlePlaying", "", FUNCTION_IS_IDLE_PLAYING, "", true, 0, 0, 0, &Script::IsIdlePlayingFunction, &ScriptCompiler::StandardCompile, &Script::IsIdlePlayingConditionFunction, false, false },
    { "CompleteQuest", "", FUNCTION_COMPLETE_QUEST, "", false, 0, 1, g_akParams_Quest, &Script::CompleteQuestFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Lock", "", FUNCTION_LOCK, "", true, 0, 2, g_akParams_TwoOptInts, &Script::LockFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "UnLock", "", FUNCTION_UNLOCK, "", true, 0, 1, g_akParams_OptInt, &Script::UnlockFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCrimeGold", "", FUNCTION_GET_CRIME_GOLD, "", true, 0, 0, 0, &Script::GetCrimeGold, &ScriptCompiler::StandardCompile, &Script::GetCrimeGoldConditionFunction, false, false },
    { "SetCrimeGold", "", FUNCTION_SET_CRIME_GOLD, "", true, 0, 1, g_akParams_Int, &Script::SetCrimeGold, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModCrimeGold", "", FUNCTION_MOD_CRIME_GOLD, "", true, 0, 1, g_akParams_Int, &Script::ModCrimeGold, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCrimeKnown", "", FUNCTION_GET_CRIME_KNOWN, "", true, 0, 3, g_akParams_CrimeType_TwoActors, &Script::GetCrimeKnownFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PositionWorld", "PosWorld", FUNCTION_POSITION_WORLD, "", true, 0, 5, g_akParams_FourFloats_World, &Script::PositionWorldFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "PositionCell", "PosCell", FUNCTION_POSITION_CELL, "", true, 0, 5, g_akParams_FourFloats_Cell, &Script::PositionCellFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetCrime", "", FUNCTION_GET_CRIME, "", true, 0, 2, g_akParams_Actor_OptCrimeType, &Script::GetCrimeFunction, &ScriptCompiler::StandardCompile, &Script::GetCrimeConditionFunction, false, false },
    { "PayFine", "", FUNCTION_PAY_FINE, "", true, 0, 0, 0, &Script::PayFine, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PayFineThief", "", FUNCTION_PAY_FINE_THIEF, "", true, 0, 0, 0, &Script::PayFineThiefFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsGuard", "", FUNCTION_IS_GUARD, "", true, 0, 0, 0, &Script::IsGuard, &ScriptCompiler::StandardCompile, &Script::IsGuardConditionFunction, true, false },
    { "GoToJail", "", FUNCTION_GO_TO_JAIL, "", true, 0, 0, 0, &Script::GoToJail, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CanPayCrimeGold", "", FUNCTION_GET_CAN_PAY_CRIME_GOLD, "", true, 0, 0, 0, &Script::GetCanPayCrimeGold, &ScriptCompiler::StandardCompile, &Script::CanPayCrimeGoldConditionFunction, false, false },
    { "GetFatiguePercentage", "GetFatigue", FUNCTION_GET_FATIGUE_PERCENT, "", true, 0, 0, 0, &Script::GetFatiguePercentageFunction, &ScriptCompiler::StandardCompile, &Script::GetFatiguePercentageConditionFunction, false, false },
    { "GetPCIsClass", "", FUNCTION_GET_PC_IS_CLASS, "", false, 0, 1, g_akParams_Class, &Script::GetPCIsClass, &ScriptCompiler::StandardCompile, &Script::GetPCIsClassConditionFunction, false, false },
    { "GetPCIsRace", "", FUNCTION_GET_PC_IS_RACE, "", false, 0, 1, g_akParams_Race, &Script::GetPCIsRace, &ScriptCompiler::StandardCompile, &Script::GetPCIsRaceConditionFunction, false, false },
    { "GetPCIsSex", "", FUNCTION_GET_PC_IS_SEX, "", false, 0, 1, g_akParams_Sex, &Script::GetPCIsSex, &ScriptCompiler::StandardCompile, &Script::GetPCIsSexConditionFunction, false, false },
    { "GetPCInFaction", "", FUNCTION_GET_PC_IN_FACTION, "", false, 0, 1, g_akParams_Faction, &Script::GetPCInFaction, &ScriptCompiler::StandardCompile, &Script::GetPCInFactionConditionFunction, false, false },
    { "SameFactionAsPC", "", FUNCTION_SAME_FACTION_PC, "", true, 0, 0, 0, &Script::SameFactionAsPC, &ScriptCompiler::StandardCompile, &Script::SameFactionAsPCConditionFunction, false, false },
    { "SameRaceAsPC", "", FUNCTION_SAME_RACE_PC, "", true, 0, 0, 0, &Script::SameRaceAsPC, &ScriptCompiler::StandardCompile, &Script::SameRaceAsPCConditionFunction, false, false },
    { "SameSexAsPC", "", FUNCTION_SAME_SEX_PC, "", true, 0, 0, 0, &Script::SameSexAsPC, &ScriptCompiler::StandardCompile, &Script::SameSexAsPCConditionFunction, false, false },
    { "GetIsReference", "", FUNCTION_GET_IS_REF, "", true, 0, 1, g_akParams_Objectref, &Script::GetIsRef, &ScriptCompiler::StandardCompile, &Script::GetIsRefConditionFunction, true, false },
    { "SetFactionRank", "", FUNCTION_SET_FACTION_RANK, "", true, 0, 2, g_akParams_Faction_Int, &Script::SetFactionRank, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModFactionRank", "", FUNCTION_MOD_FACTION_RANK, "", true, 0, 2, g_akParams_Faction_Int, &Script::ModFactionRank, &ScriptCompiler::StandardCompile, 0, false, false },
    { "KillActor", "kill", FUNCTION_KILL_ACTOR, "", true, 0, 1, g_akParams_OptActor, &Script::KillActorFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ResurrectActor", "resurrect", FUNCTION_RESURRECT_ACTOR, "", true, 0, 1, g_akParams_OptInt, &Script::ResurrectActorFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsTalking", "", FUNCTION_IS_TALKING, "", true, 0, 0, 0, &Script::IsTalkingFunction, &ScriptCompiler::StandardCompile, &Script::IsTalkingConditionFunction, false, false },
    { "GetWalkSpeed", "GetWalk", FUNCTION_GET_WALK_SPEED, "", true, 0, 0, 0, &Script::GetWalkSpeedFunction, &ScriptCompiler::StandardCompile, &Script::GetWalkSpeedConditionFunction, false, false },
    { "GetCurrentAIProcedure", "", FUNCTION_GET_CURRENT_AI_PROCEDURE, "", true, 0, 0, 0, &Script::GetCurrentAIProcedureFunction, &ScriptCompiler::StandardCompile, &Script::GetCurrentAIProcedureConditionFunction, false, false },
    { "GetTrespassWarningLevel", "", FUNCTION_GET_TRESPASS_WARNING_LEVEL, "", true, 0, 0, 0, &Script::GetTrespassWarningLevelFunction, &ScriptCompiler::StandardCompile, &Script::GetTrespassWarningLevelConditionFunction, false, false },
    { "IsTrespassing", "", FUNCTION_IS_TRESPASSING, "", true, 0, 0, 0, &Script::IsTrespassingFunction, &ScriptCompiler::StandardCompile, &Script::IsTrespassingConditionFunction, false, false },
    { "IsInMyOwnedCell", "", FUNCTION_IS_IN_MY_OWNED_CELL, "", true, 0, 0, 0, &Script::IsInMyOwnedCellFunction, &ScriptCompiler::StandardCompile, &Script::IsInMyOwnedCellConditionFunction, false, false },
    { "GetWindSpeed", "", FUNCTION_GET_WIND_SPEED, "", false, 0, 0, 0, &Script::GetWindSpeedFunction, &ScriptCompiler::StandardCompile, &Script::GetWindSpeedConditionFunction, false, false },
    { "GetCurrentWeatherPercent", "getweatherpct", FUNCTION_GET_WEATHER_PCT, "", false, 0, 0, 0, &Script::GetWeatherPercentFunction, &ScriptCompiler::StandardCompile, &Script::GetWeatherPercentConditionFunction, false, false },
    { "GetIsCurrentWeather", "getweather", FUNCTION_GET_WEATHER, "", false, 0, 1, g_akParams_Weather, &Script::GetIsCurrentWeatherFunction, &ScriptCompiler::StandardCompile, &Script::GetIsCurrentWeatherConditionFunction, false, false },
    { "IsContinuingPackagePCNear", "", FUNCTION_IS_CONTINUING_PACKAGE_PCNEAR, "", true, 0, 0, 0, &Script::IsContinuingPackagePCNearFunction, &ScriptCompiler::StandardCompile, &Script::IsContinuingPackagePCNearConditionFunction, false, false },
    { "AddScriptPackage", "", FUNCTION_ADD_SCRIPT_PACKAGE, "", true, 0, 1, g_akParams_Package, &Script::AddScriptPackageFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RemoveScriptPackage", "", FUNCTION_REMOVE_SCRIPT_PACKAGE, "", true, 0, 0, 0, &Script::RemoveScriptPackageFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CanHaveFlames", "", FUNCTION_CAN_HAVE_FLAMES, "", true, 0, 0, 0, &Script::CanHaveFlamesFunction, &ScriptCompiler::StandardCompile, &Script::CanHaveFlamesConditionFunction, false, false },
    { "HasFlames", "", FUNCTION_HAS_FLAMES, "", true, 0, 0, 0, &Script::HasFlamesFunction, &ScriptCompiler::StandardCompile, &Script::HasFlamesConditionFunction, false, false },
    { "AddFlames", "", FUNCTION_ADD_FLAMES, "", true, 0, 0, 0, &Script::AddFlamesFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RemoveFlames", "", FUNCTION_REMOVE_FLAMES, "", true, 0, 0, 0, &Script::RemoveFlamesFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetOpenState", "", FUNCTION_GET_OPEN_STATE, "", true, 0, 0, 0, &Script::GetOpenStateFunction, &ScriptCompiler::StandardCompile, &Script::GetOpenStateConditionFunction, false, false },
    { "MoveToMarker", "MoveTo", FUNCTION_MOVE_TO_MARKER, "", true, 0, 4, g_akParams_Objectref_ThreeOptFloats, &Script::MoveToFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetSitting", "", FUNCTION_GET_SITTING, "", true, 0, 0, 0, &Script::GetSitting, &ScriptCompiler::StandardCompile, &Script::GetSittingConditionFunction, false, false },
    { "GetFurnitureMarkerID", "", FUNCTION_GET_FURNITURE_MARKER_ID, "", true, 0, 0, 0, &Script::GetFurnitureMarkerID, &ScriptCompiler::StandardCompile, &Script::GetFurnitureMarkerIDConditionFunction, false, false },
    { "GetIsCurrentPackage", "", FUNCTION_GET_IS_CURRENT_PACKAGE, "", true, 0, 1, g_akParams_Package, &Script::GetIsCurrentPackageFunction, &ScriptCompiler::StandardCompile, &Script::GetIsCurrentPackageConditionFunction, false, false },
    { "IsCurrentFurnitureRef", "", FUNCTION_IS_CURRENT_FURNITURE_REF, "", true, 0, 1, g_akParams_Objectref, &Script::IsCurrentFurnitureRef, &ScriptCompiler::StandardCompile, &Script::IsCurrentFurnitureRefConditionFunction, false, false },
    { "IsCurrentFurnitureObj", "", FUNCTION_IS_CURRENT_FURNITURE_OBJ, "", true, 0, 1, g_akParams_Furniture, &Script::IsCurrentFurnitureObj, &ScriptCompiler::StandardCompile, &Script::IsCurrentFurnitureObjConditionFunction, false, false },
    { "SetSize", "CSize", FUNCTION_SETSIZE, "Shrink/Grow an actor. [player.shrink 0.0 or radius]", true, 0, 1, g_akParams_Float, &Script::SetSizeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RemoveMe", "", FUNCTION_REMOVE_ME, "", true, 0, 1, g_akParams_OptContainerRef, &Script::RemoveMeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DropMe", "", FUNCTION_DROP_ME, "", true, 0, 0, 0, &Script::DropMeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetFactionReaction", "", FUNCTION_GET_FACTION_REACTION, "", false, 0, 2, g_akParams_TwoFactions, &Script::GetFactionReaction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetFactionReaction", "", FUNCTION_SET_FACTION_REACTION, "", false, 0, 3, g_akParams_TwoFactions_Int, &Script::SetFactionReaction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModFactionReaction", "", FUNCTION_MOD_FACTION_REACTION, "", false, 0, 3, g_akParams_TwoFactions_Int, &Script::ModFactionReaction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDayOfWeek", "", FUNCTION_GET_DAY_OF_WEEK, "", false, 0, 0, 0, &Script::GetDayOfWeekFunction, &ScriptCompiler::StandardCompile, &Script::GetDayOfWeekConditionFunction, false, false },
    { "IsPlayerInJail", "", FUNCTION_IS_PC_IN_JAIL, "", false, 0, 0, 0, &Script::IsPCInJailFunction, &ScriptCompiler::StandardCompile, &Script::IsPCInJailConditionFunction, false, false },
    { "GetTalkedToPCParam", "", FUNCTION_GET_TALKED_TO_PC_PARAM, "", false, 0, 1, g_akParams_Actor, &Script::GetTalkedToPCParam, &ScriptCompiler::StandardCompile, &Script::GetTalkedToPCConditionFunction, false, false },
    { "RemoveAllItems", "", FUNCTION_REMOVE_ALL_ITEMS, "", true, 0, 2, g_akParams_OptContainerRef_OptInt, &Script::RemoveAllItemsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "WakeUpPC", "", FUNCTION_WAKE_UP_PC, "", false, 0, 1, g_akParams_OptInt, &Script::WakeUpPCFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsPCSleeping", "", FUNCTION_IS_PC_SLEEPING, "", false, 0, 0, 0, &Script::IsPCSleepingFunction, &ScriptCompiler::StandardCompile, &Script::IsPCSleepingConditionFunction, false, false },
    { "IsPCAMurderer", "", FUNCTION_IS_PC_A_MURDERER, "", false, 0, 0, 0, &Script::IsPCAMurdererFunction, &ScriptCompiler::StandardCompile, &Script::IsPCAMurdererConditionFunction, false, false },
    { "SetCombatStyle", "setcs", FUNCTION_SET_COMBAT_STYLE, "", true, 0, 1, g_akParams_OptCombatStyle, &Script::SetCombatStyleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlaySound3D", "", FUNCTION_PLAY_SOUND3D, "", false, 0, 1, g_akParams_Sound, &Script::PlaySound3DFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SelectPlayerSpell", "spspell", FUNCTION_SELECT_PLAYER_SPELL, "", false, 0, 1, g_akParams_SpellItem, &Script::SelectPlayerSpellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDetectionLevel", "", FUNCTION_GET_DETECTION_LEVEL, "", true, 0, 1, g_akParams_Actor, &Script::GetDetectionLevelFunction, &ScriptCompiler::StandardCompile, &Script::GetDetectionLevelConditionFunction, false, false },
    { "IsActorDetected", "", FUNCTION_IS_ACTOR_DETECTED, "", true, 0, 0, 0, &Script::IsActorDetected, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetEquipped", "", FUNCTION_GET_EQUIPPED, "", true, 0, 1, g_akParams_InventoryObject, &Script::GetEquippedFunction, &ScriptCompiler::StandardCompile, &Script::GetEquippedConditionFunction, false, false },
    { "Wait", "", FUNCTION_WAIT, "", true, 0, 1, g_akParams_Package, &Script::WaitFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopWaiting", "", FUNCTION_STOP_WAITING, "", true, 0, 1, g_akParams_Package, &Script::StopWaitingFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsSwimming", "", FUNCTION_IS_SWIMMING, "", true, 0, 0, 0, &Script::IsSwimming, &ScriptCompiler::StandardCompile, &Script::IsSwimmingConditionFunction, false, false },
    { "ScriptEffectElapsedSeconds", "", FUNCTION_SCRIPT_EFFECT_ELAPSED_SECONDS, "", false, 0, 0, 0, &Script::ScriptEffectElapsedTimeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetCellPublicFlag", "setpublic", FUNCTION_SET_CELL_PUBLIC, "Set public flag on cell. [setpublic MyCell 1]", false, 0, 2, g_akParams_Cell_Int, &Script::SetCellPublicFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCSleepHours", "", FUNCTION_GET_PC_SLEEP_HOURS, "", false, 0, 0, 0, &Script::GetPlayerSleepHours, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetPCSleepHours", "", FUNCTION_SET_PC_SLEEP_HOURS, "", false, 0, 1, g_akParams_Int, &Script::SetPlayerSleepHours, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetAmountSoldStolen", "", FUNCTION_GET_AMOUNT_SOLD_STOLEN, "", false, 0, 0, 0, &Script::GetAmountStolenSoldFunction, &ScriptCompiler::StandardCompile, &Script::GetAmountStolenSoldConditionFunction, false, false },
    { "ModAmountSoldStolen", "", FUNCTION_MOD_AMOUNT_SOLD_STOLEN, "", false, 0, 1, g_akParams_Int, &Script::ModAmountStolenSoldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CloseCurrentOblivionGate", "", FUNCTION_CLOSE_CURRENT_OBLIVION_GATE, "", false, 0, 1, g_akParams_OptInt, &Script::CloseCurrentOblivionGate, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetPCExpelled", "", FUNCTION_GET_PC_EXPELLED, "", false, 0, 1, g_akParams_Faction, &Script::GetPCExpelledFunction, &ScriptCompiler::StandardCompile, &Script::GetPCExpelledConditionFunction, false, false },
    { "SetPCExpelled", "", FUNCTION_SET_PC_EXPELLED, "", false, 0, 2, g_akParams_Faction_Int, &Script::SetPCExpelledFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCFactionMurder", "", FUNCTION_GET_PC_FACTION_MURDER, "", false, 0, 1, g_akParams_Faction, &Script::GetPCFactionMurderFunction, &ScriptCompiler::StandardCompile, &Script::GetPCFactionMurderConditionFunction, false, false },
    { "SetPCFactionMurder", "", FUNCTION_SET_PC_FACTION_MURDER, "", false, 0, 2, g_akParams_Faction_Int, &Script::SetPCFactionMurderFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCFactionSteal", "", FUNCTION_GET_PC_FACTION_STEAL, "", false, 0, 1, g_akParams_Faction, &Script::GetPCFactionStealFunction, &ScriptCompiler::StandardCompile, &Script::GetPCFactionStealConditionFunction, false, false },
    { "SetPCFactionSteal", "", FUNCTION_SET_PC_FACTION_STEAL, "", false, 0, 2, g_akParams_Faction_Int, &Script::SetPCFactionStealFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCFactionAttack", "", FUNCTION_GET_PC_FACTION_ATTACK, "", false, 0, 1, g_akParams_Faction, &Script::GetPCFactionAttackFunction, &ScriptCompiler::StandardCompile, &Script::GetPCFactionAttackConditionFunction, false, false },
    { "SetPCFactionAttack", "", FUNCTION_SET_PC_FACTION_ATTACK, "", false, 0, 2, g_akParams_Faction_Int, &Script::SetPCFactionAttackFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCFactionSubmitAuthority", "", FUNCTION_GET_PC_FACTION_SUBMIT_AUTHORITY, "", false, 0, 1, g_akParams_Faction, &Script::GetPCFactionSubmitAuthorityFunction, &ScriptCompiler::StandardCompile, &Script::GetPCFactionSubmitAuthorityConditionFunction, false, false },
    { "SetPCFactionSubmitAuthority", "", FUNCTION_SET_PC_FACTION_SUBMIT_AUTHORITY, "", false, 0, 2, g_akParams_Faction_Int, &Script::SetPCFactionSubmitAuthorityFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDestroyed", "", FUNCTION_GET_DESTROYED, "", true, 0, 0, 0, &Script::GetDestroyedFunction, &ScriptCompiler::StandardCompile, &Script::GetDestroyedConditionFunction, false, false },
    { "SetDestroyed", "", FUNCTION_SET_DESTROYED, "", true, 0, 1, g_akParams_Int, &Script::SetDestroyedFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetActionRef", "getAR", FUNCTION_GET_ACTION_REF, "", true, 0, 0, 0, &Script::GetActionRefFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetSelf", "this", FUNCTION_GET_SELF, "", true, 0, 0, 0, &Script::GetSelfFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetContainer", "", FUNCTION_GET_CONTAINER, "", true, 0, 0, 0, &Script::GetContainerFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetForceRun", "", FUNCTION_GET_FORCE_RUN, "", true, 0, 0, 0, &Script::GetForceRun, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetForceRun", "", FUNCTION_SET_FORCE_RUN, "", true, 0, 1, g_akParams_Int, &Script::SetForceRun, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetForceSneak", "", FUNCTION_GET_FORCE_SNEAK, "", true, 0, 0, 0, &Script::GetForceSneak, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetForceSneak", "", FUNCTION_SET_FORCE_SNEAK, "", true, 0, 1, g_akParams_Int, &Script::SetForceSneak, &ScriptCompiler::StandardCompile, 0, false, false },
    { "AdvancePCSkill", "AdvSkill", FUNCTION_ADVANCE_SKILL, "", false, 0, 2, g_akParams_ActorValue_Int, &Script::ModPCSkillFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "AdvancePCLevel", "AdvLevel", FUNCTION_ADVANCE_LEVEL, "", false, 0, 0, 0, &Script::AdvanceLevelFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "HasMagicEffect", "", FUNCTION_HAS_MAGIC_EFFECT, "", true, 0, 1, g_akParams_MagicEffect, &Script::HasMagicEffectFunction, &ScriptCompiler::StandardCompile, &Script::HasMagicEffectConditionFunction, false, false },
    { "GetDoorDefaultOpen", "", FUNCTION_GET_DOOR_DEFAULT_OPEN, "Returns 1 if this door is open by default.", true, 0, 0, 0, &Script::GetDoorDefaultOpenFunction, &ScriptCompiler::StandardCompile, &Script::GetDoorDefaultOpenConditionFunction, false, false },
    { "SetDoorDefaultOpen", "", FUNCTION_SET_DOOR_DEFAULT_OPEN, "A value of 1 will make the door open by default.", true, 0, 1, g_akParams_Int, &Script::SetDoorDefaultOpenFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowClassMenu", "", FUNCTION_SHOW_CLASS_MENU, "", false, 0, 0, 0, &Script::ShowClassMenu, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowRaceMenu", "", FUNCTION_SHOW_RACE_MENU, "", false, 0, 0, 0, &Script::ShowRaceMenu, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowBirthSignMenu", "", FUNCTION_SHOW_BIRTHSIGN_MENU, "", false, 0, 0, 0, &Script::ShowBirthSignMenuFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowNameMenu", "", FUNCTION_SHOW_NAME_MENU, "", false, 0, 0, 0, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetOpenState", "", FUNCTION_SET_OPEN_STATE, "A value of 1 will make the door open.", true, 0, 1, g_akParams_Int, &Script::SetDoorOpenStateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CloseOblivionGate", "", FUNCTION_CLOSE_OBLIVION_GATE, "", true, 0, 1, g_akParams_OptInt, &Script::ForceCloseOblivionGate, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsSpellTarget", "", FUNCTION_IS_SPELL_TARGET, "", true, 0, 1, g_akParams_MagicItem, &Script::IsSpellTargetFunction, &ScriptCompiler::StandardCompile, &Script::IsSpellTargetConditionFunction, false, false },
    { "GetIsPlayerBirthsign", "GetPBS", FUNCTION_GET_PLAYER_BIRTHSIGN, "", false, 0, 1, g_akParams_Birth, &Script::GetIsPlayerBirthsignFunction, &ScriptCompiler::StandardCompile, &Script::GetIsPlayerBirthsignConditionFunction, false, false },
    { "GetPersuasionNumber", "", FUNCTION_GET_PERSUASSION_NUMBER, "", false, 0, 0, 0, &Script::GetPersuasionNumberFunction, &ScriptCompiler::StandardCompile, &Script::GetPersuasionNumberConditionFunction, false, false },
    { "VampireFeed", "", FUNCTION_VAMPIRE_FEED, "", true, 0, 1, g_akParams_Actor, &Script::VampireFeedFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "HasVampireFed", "", FUNCTION_HAS_VAMPIRE_FED, "", true, 0, 0, 0, &Script::HasVampireFedFunction, &ScriptCompiler::StandardCompile, &Script::HasVampireFedConditionFunction, false, false },
    { "GetIsClassDefault", "", FUNCTION_GET_IS_DEFAULT_CLASS, "", false, 0, 1, g_akParams_Class, &Script::GetIsClassDefaultFunction, &ScriptCompiler::StandardCompile, &Script::GetIsClassDefaultConditionFunction, false, false },
    { "GetClassDefaultMatch", "", FUNCTION_GET_IS_MYCLASS_DEFAULT, "", false, 0, 0, 0, &Script::GetIsMyClassDefaultFunction, &ScriptCompiler::StandardCompile, &Script::GetIsMyClassDefaultConditionFunction, false, false },
    { "GetInCellParam", "", FUNCTION_GET_IN_CELL_PARAM, "", false, 0, 2, g_akParams_Cell_Objectref, &Script::GetInCellParam, &ScriptCompiler::StandardCompile, &Script::GetInCellConditionFunction, false, false },
    { "SetInChargen", "", FUNCTION_SET_IN_CHARGEN, "A value of 1 will be in chargen.", false, 0, 1, g_akParams_Int, &Script::SetChargenValue, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCombatTarget", "", FUNCTION_GET_COMBAT_TARGET, "", true, 0, 0, 0, &Script::GetCombatTargetFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPackageTarget", "", FUNCTION_GET_PACKAGE_TARGET, "", true, 0, 0, 0, &Script::GetPackageTargetFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowSpellMaking", "", FUNCTION_SHOW_SPELLMAKING_MENU, "", false, 0, 0, 0, &Script::ShowSpellmakingMenu, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowEnchantment", "", FUNCTION_SHOW_ENCHANTMENT_MENU, "", false, 0, 0, 0, &Script::ShowEnchantmentMenu, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetGhost", "", FUNCTION_SET_GHOST, "A value of 1 will make the NPC act as a 'ghost'.", true, 0, 1, g_akParams_Int, &Script::SetGhostFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetIsGhost", "", FUNCTION_GET_GHOST, "Returns 1 if the actor is acting as a 'ghost'.", true, 0, 0, 0, &Script::GetGhostFunction, &ScriptCompiler::StandardCompile, &Script::GetGhostConditionFunction, false, false },
    { "EquipItem", "EquipObject", FUNCTION_EQUIP_OBJECT, "", true, 0, 2, g_akParams_InventoryObject_OptInt, &Script::EquipItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "UnequipItem", "UnEquipObject", FUNCTION_UNEQUIP_OBJECT, "", true, 0, 2, g_akParams_InventoryObject_OptInt, &Script::UnEquipItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetClass", "", FUNCTION_SET_CLASS, "", true, 0, 1, g_akParams_Class, &Script::SetClassFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetUnconscious", "", FUNCTION_SET_UNCONSCIOUS, "A value of 1 will be unconscious.", false, 0, 1, g_akParams_Int, &Script::SetUnconsciousFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetUnconscious", "", FUNCTION_GET_UNCONSCIOUS, "Returns 1 if is unconscious.", true, 0, 0, 0, &Script::GetUnconsciousFunction, &ScriptCompiler::StandardCompile, &Script::GetUnconsciousConditionFunction, false, false },
    { "SetRestrained", "", FUNCTION_SET_RESTRAINED, "A value of 1 will be restrained.", false, 0, 1, g_akParams_Int, &Script::SetRestrainedFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetRestrained", "", FUNCTION_GET_RESTRAINED, "Returns 1 if is restrained.", true, 0, 0, 0, &Script::GetRestrainedFunction, &ScriptCompiler::StandardCompile, &Script::GetRestrainedConditionFunction, false, false },
    { "ForceFlee", "Flee", FUNCTION_FORCE_FLEE, "Forces a actor to flee if destination or cell is passed in uses them", true, 0, 2, g_akParams_OptCell_OptObjectref, &Script::ForceFleeFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetIsUsedItem", "", FUNCTION_GET_IS_USED_ITEM, "", false, 0, 1, g_akParams_Object, &Script::GetIsUsedItem, &ScriptCompiler::StandardCompile, &Script::GetIsUsedItemConditionFunction, false, false },
    { "GetIsUsedItemType", "", FUNCTION_GET_IS_USED_ITEM_TYPE, "", false, 0, 1, g_akParams_FormType, &Script::GetIsUsedItemType, &ScriptCompiler::StandardCompile, &Script::GetIsUsedItemTypeConditionFunction, false, false },
    { "ModPCFame", "", FUNCTION_MOD_FAME, "modifies the fame of player", false, 0, 1, g_akParams_Int, &Script::ModFameFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCFame", "", FUNCTION_GET_FAME, "returns the player's fame", false, 0, 0, 0, &Script::GetFameFunction, &ScriptCompiler::StandardCompile, &Script::GetFameConditionFunction, false, false },
    { "ModPCInfamy", "", FUNCTION_MOD_INFAMY, "modifies the player's infamy", false, 0, 1, g_akParams_Int, &Script::ModInfamyFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCInfamy", "", FUNCTION_GET_INFAMY, "returns the player's infamy", false, 0, 0, 0, &Script::GetInfamyFunction, &ScriptCompiler::StandardCompile, &Script::GetInfamyConditionFunction, false, false },
    { "SetPCFame", "", FUNCTION_SET_FAME, "set the player's fame to param", false, 0, 1, g_akParams_Int, &Script::SetFameFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetPCInfamy", "", FUNCTION_SET_INFAMY, "set the player's infamy to param", false, 0, 1, g_akParams_Int, &Script::SetInfamyFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetIsPlayableRace", "", FUNCTION_GET_IS_PLAYABLE_RACE, "", true, 0, 0, 0, &Script::GetIsPlayableRace, &ScriptCompiler::StandardCompile, &Script::GetIsPlayableRaceConditionFunction, true, false },
    { "GetOffersServicesNow", "", FUNCTION_GET_OFFERS_SERVICES_NOW, "", true, 0, 0, 0, &Script::GetOffersServiceNowFunction, &ScriptCompiler::StandardCompile, &Script::GetOffersServiceConditionFunction, false, false },
    { "GetGameSetting", "GetGS", FUNCTION_GET_GAMESETTING, "", false, 0, 1, g_akParams_Char, &Script::GetGameSettingFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopCombatAlarmOnActor", "SCAOnActor", FUNCTION_STOP_COMBAT_ALARM_AGAINST_ACTOR, "", true, 0, 0, 0, &Script::StopCombatAlarmOnActorFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetUsedItemLevel", "", FUNCTION_GET_USED_ITEM_LEVEL, "", false, 0, 0, 0, &Script::GetUsedItemLevelFunction, &ScriptCompiler::StandardCompile, &Script::GetUsedItemLevelConditionFunction, false, false },
    { "GetUsedItemActivate", "", FUNCTION_GET_USED_ITEM_ACTIVATE, "", false, 0, 0, 0, &Script::GetUsedItemActivateFunction, &ScriptCompiler::StandardCompile, &Script::GetUsedItemActivateConditionFunction, false, false },
    { "SetWeather", "sw", FUNCTION_SET_WEATHER, "Sets the active weather to the specified type", false, 0, 2, g_akParams_Weather_OptInt, &Script::SetActiveWeather, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ForceTakeCover", "TakeCover", FUNCTION_FORCE_TAKE_COVER, "Forces a actor to move away from the target actor for a period of time", true, 0, 2, g_akParams_Actor_Int, &Script::ForceTakeCoverFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "ModBarterGold", "", FUNCTION_MOD_BARTER_GOLD, "", true, 0, 1, g_akParams_Int, &Script::ModBarterGoldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetBarterGold", "", FUNCTION_SET_BARTER_GOLD, "", true, 0, 1, g_akParams_Int, &Script::SetBarterGoldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetBarterGold", "", FUNCTION_GET_BARTER_GOLD, "", true, 0, 0, 0, &Script::GetBarterGoldFunction, &ScriptCompiler::StandardCompile, &Script::GetBarterGoldConditionFunction, false, false },
    { "IsTimePassing", "", FUNCTION_IS_TIME_PASSING, "", false, 0, 0, 0, &Script::IsTimePassingFunction, &ScriptCompiler::StandardCompile, &Script::IsTimePassingConditionFunction, false, false },
    { "IsPleasant", "", FUNCTION_IS_PLEASANT, "", false, 0, 0, 0, &Script::GetIsPleasant, &ScriptCompiler::StandardCompile, &Script::GetIsPleasantConditionFunction, false, false },
    { "IsCloudy", "", FUNCTION_IS_CLOUDY, "", false, 0, 0, 0, &Script::GetIsCloudy, &ScriptCompiler::StandardCompile, &Script::GetIsCloudyConditionFunction, false, false },
    { "TrapUpdate", "", FUNCTION_TRAP_UPDATE, "", false, 0, 0, 0, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetQuestObject", "", FUNCTION_SET_QUEST_OBJECT, "", false, 0, 2, g_akParams_Object_Int, &Script::SetQuestObjectFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ForceActorValue", "ForceAV", FUNCTION_FORCE_ACTOR_VALUE, "Does modav XXX (value - getav XXX). [player.forceav luck 25]", true, 0, 2, g_akParams_ActorValue_Int, &Script::ForceActorValueFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModPCSkill", "ModPCS", FUNCTION_MOD_PLAYER_SKILL, "Modify the Players Skill. [modpcs Blunt, 10]", false, 0, 2, g_akParams_ActorValue_Int, &Script::ModPCSkillFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModPCAttribute", "ModPCA", FUNCTION_MOD_PLAYER_ATTRIBUTE, "Modify an actor value. [modpca luck, 10]", false, 0, 2, g_akParams_ActorValue_Int, &Script::ModPCAttributeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "EnableFastTravel", "EnableFast", FUNCTION_SET_PLAYER_FAST_TRAVEL, "", false, 0, 1, g_akParams_Int, &Script::SetCanPCFastTravelFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetArmorRatingUpperBody", "", FUNCTION_GET_UPPER_ARMOR_RATING, "", true, 0, 0, 0, &Script::GetArmorRatingUpperFunction, &ScriptCompiler::StandardCompile, &Script::GetArmorRatingUpperConditionFunction, false, false },
    { "GetParentRef", "", FUNCTION_GET_PARENT_REF, "", true, 0, 0, 0, &Script::GetParentRefFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlayBink", "", FUNCTION_PLAY_BINK, "", false, 0, 2, g_akParams_Char_OptInt, &Script::PlayBinkFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetBaseActorValue", "GetBaseAV", FUNCTION_GET_BASE_ACTOR_VALUE, "Get a base actor value. [player.getbaseav luck]", true, 0, 1, g_akParams_ActorValue, &Script::GetBaseActorValueFunction, &ScriptCompiler::StandardCompile, &Script::GetBaseActorValueConditionFunction, false, false },
    { "IsOwner", "", FUNCTION_GET_OWNERSHIP, "get the ownership of the ref", true, 0, 1, g_akParams_OptOwner, &Script::GetOwnershipFunction, &ScriptCompiler::StandardCompile, &Script::GetOwnershipConditionFunction, false, false },
    { "SetOwnership", "", FUNCTION_SET_OWNERSHIP, "", true, 0, 1, g_akParams_OptOwner, &Script::SetOwnershipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsCellOwner", "", FUNCTION_SETCELLOWNERSHIP, "get the ownership of the ref", true, 0, 2, g_akParams_Cell_OptOwner, &Script::GetCellOwnershipFunction, &ScriptCompiler::StandardCompile, &Script::GetCellOwnershipConditionFunction, false, false },
    { "SetCellOwnership", "", FUNCTION_ISCELLOWNERSHIP, "", false, 0, 2, g_akParams_Cell_OptOwner, &Script::SetCellOwnershipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsHorseStolen", "", FUNCTION_ISHORSE_STOLEN, "", true, 0, 0, 0, &Script::IsHorseStolenFunction, &ScriptCompiler::StandardCompile, &Script::IsHorseStolenConditionFunction, false, false },
    { "SetCellFullName", "", FUNCTION_SET_CELL_FULLNAME, "", false, 0, 2, g_akParams_Cell_Char, &Script::SetCellFullNameFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetActorFullName", "", FUNCTION_SET_ACTOR_FULLNAME, "", true, 0, 1, g_akParams_Char, &Script::SetActorFullNameFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsLeftUp", "", FUNCTION_IS_LEFT_UP, "", true, 0, 0, 0, &Script::IsLeftUpFunction, &ScriptCompiler::StandardCompile, &Script::IsLeftUpConditionFunction, false, false },
    { "IsSneaking", "", FUNCTION_IS_SNEAKING, "", true, 0, 0, 0, &Script::IsSneakingFunction, &ScriptCompiler::StandardCompile, &Script::IsSneakingConditionFunction, false, false },
    { "IsRunning", "", FUNCTION_IS_RUNNING, "", true, 0, 0, 0, &Script::IsRunningFunction, &ScriptCompiler::StandardCompile, &Script::IsRunningConditionFunction, false, false },
    { "GetFriendHit", "", FUNCTION_FRIEND_NUMBER_HIT, "", true, 0, 1, g_akParams_Actor, &Script::GetFriendHitFunction, &ScriptCompiler::StandardCompile, &Script::GetFriendHitConditionFunction, false, false },
    { "IsInCombat", "", FUNCTION_IS_IN_COMBAT, "", true, 0, 0, 0, &Script::IsInCombatFunction, &ScriptCompiler::StandardCompile, &Script::IsInCombatConditionFunction, false, false },
    { "SetPackDuration", "SPDur", FUNCTION_SET_PACKAGE_DURATION, "", true, 0, 1, g_akParams_Float, &Script::SetPackageDurationFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlayMagicShaderVisuals", "PMS", FUNCTION_PLAY_MAGIC_SHADER, "", true, 0, 2, g_akParams_ShaderEffect_OptFloat, &Script::PlayMagicShader, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlayMagicEffectVisuals", "PME", FUNCTION_PLAY_MAGIC_EFFECT, "", true, 0, 2, g_akParams_MagicEffect_OptFloat, &Script::PlayMagicEffect, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopMagicShaderVisuals", "SMS", FUNCTION_STOP_MAGIC_SHADER, "", true, 0, 1, g_akParams_ShaderEffect_OptFloat, &Script::StopMagicShader, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopMagicEffectVisuals", "SME", FUNCTION_STOP_MAGIC_EFFECT, "", true, 0, 1, g_akParams_MagicEffect_OptFloat, &Script::StopMagicEffect, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ResetInterior", "", FUNCTION_RESET_CELL, "", false, 0, 1, g_akParams_Cell, &Script::ResetCellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsAnimPlaying", "", FUNCTION_IS_ANIM_PLAYING, "", true, 0, 0, 0, &Script::IsAnimPlayingFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetActorAlpha", "SAA", FUNCTION_SET_ACTOR_ALPHA, "", true, 0, 1, g_akParams_Float, &Script::SetActorAlpha, &ScriptCompiler::StandardCompile, 0, false, false },
    { "EnableLinkedPathPoints", "", FUNCTION_ENABLE_LINKED_PATHPOINTS, "", true, 0, 0, 0, &Script::EnableLinkedPathPointsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DisableLinkedPathPoints", "", FUNCTION_DISABLE_LINKED_PATHPOINTS, "", true, 0, 0, 0, &Script::DisableLinkedPathPointsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsInInterior", "", FUNCTION_GET_INTERIOR, "", true, 0, 0, 0, &Script::IsInInteriorFunction, &ScriptCompiler::StandardCompile, &Script::IsInInteriorConditionFunction, false, false },
    { "ForceWeather", "fw", FUNCTION_FORCE_WEATHER, "Forces the active weather to the specified type, without transition.", false, 0, 2, g_akParams_Weather_OptInt, &Script::ForceWeather, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleActorsAI", "", FUNCTION_TOGGLE_ACTORS_AI, "", true, 0, 0, 0, &Script::ToggleActorAI, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsActorsAIOff", "", FUNCTION_IS_ACTORS_AI_OFF, "", true, 0, 0, 0, &Script::IsActorsAIOff, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetInvestmentGold", "", FUNCTION_SET_INVESTMENT_GOLD, "", true, 0, 1, g_akParams_Int, &Script::SetInvestmentGoldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetInvestmentGold", "", FUNCTION_GET_INVESTMENT_GOLD, "", true, 0, 0, 0, &Script::GetInvestmentGoldFunction, &ScriptCompiler::StandardCompile, &Script::GetInvestmentGoldConditionFunction, false, false },
    { "IsActorUsingATorch", "", FUNCTION_IS_USING_TORCH, "", true, 0, 0, 0, &Script::IsActorUsingATorchFunction, &ScriptCompiler::StandardCompile, &Script::IsActorUsingATorchConditionFunction, false, false },
    { "SetLevel", "", FUNCTION_SET_LEVEL, "", true, 0, 4, g_akParams_Int_ThreeOptInts, &Script::SetLevelFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ResetFallDamageTimer", "", FUNCTION_RESET_FALL_DAMAGE_TIMER, "", true, 0, 0, 0, &Script::ResetFallDamageTimerFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsXBox", "", FUNCTION_IS_XBOX, "", false, 0, 0, 0, &Script::IsXBoxFunction, &ScriptCompiler::StandardCompile, &Script::IsXboxConditionFunction, false, false },
    { "GetInWorldspace", "", FUNCTION_GET_IN_WORLDSPACE, "", true, 0, 1, g_akParams_World, &Script::GetInWorldspace, &ScriptCompiler::StandardCompile, &Script::GetInWorldspaceConditionFunction, false, false },
    { "ModPCMiscStat", "ModPCMS", FUNCTION_MOD_PLAYER_MISC_STAT, "", false, 0, 2, g_akParams_TwoInts, &Script::ModPCMiscStat, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPCMiscStat", "GetPCMS", FUNCTION_GET_PLAYER_MISC_STAT, "", false, 0, 1, g_akParams_Int, &Script::GetPCMiscStat, &ScriptCompiler::StandardCompile, &Script::GetPCMiscStatConditionFunction, false, false },
    { "IsActorEvil", "", FUNCTION_GET_EVIL_FACTION, "", true, 0, 0, 0, &Script::IsActorEvilFunction, &ScriptCompiler::StandardCompile, &Script::IsActorEvilConditionFunction, false, false },
    { "IsActorAVictim", "", FUNCTION_IS_CRIME_VICTIM, "", true, 0, 0, 0, &Script::IsActorVictimFunction, &ScriptCompiler::StandardCompile, &Script::IsActorVictimConditionFunction, false, false },
    { "GetTotalPersuasionNumber", "", FUNCTION_GET_TOTAL_PERSUASSION_CHANGE, "", false, 0, 0, 0, &Script::GetTotalPersuasionNumberFunction, &ScriptCompiler::StandardCompile, &Script::GetTotalPersuasionNumberConditionFunction, false, false },
    { "SetScale", "", FUNCTION_SET_SCALE, "Set the scale of an object", true, 0, 1, g_akParams_Float, &Script::SetScaleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModScale", "", FUNCTION_MOD_SCALE, "Modify the scale of an object", true, 0, 1, g_akParams_Float, &Script::ModScaleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetIdleDoneOnce", "", FUNCTION_GET_IDLE_DONE_IN_PROCEDURE, "", false, 0, 0, 0, &Script::GetIdleDoneOnceFunction, &ScriptCompiler::StandardCompile, &Script::GetIdleDoneOnceConditionFunction, false, false },
    { "KillAllActors", "killall", FUNCTION_KILL_ALL_ACTORS, "", false, 0, 1, g_akParams_OptActor, &Script::KillAllActorsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetNoRumors", "", FUNCTION_GET_NO_RUMORS, "", true, 0, 0, 0, &Script::GetNoRumorsFunction, &ScriptCompiler::StandardCompile, &Script::GetNoRumorsConditionFunction, false, false },
    { "SetNoRumors", "", FUNCTION_SET_NO_RUMORS, "", true, 0, 1, g_akParams_Int, &Script::SetNoRumorsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Dispel", "", FUNCTION_DISPEL, "", true, 0, 1, g_akParams_MagicItem, &Script::DispelFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "WhichServiceMenu", "", FUNCTION_WHICH_SERVICE_MENU, "", false, 0, 0, 0, &Script::GetWhichServiceFunction, &ScriptCompiler::StandardCompile, &Script::GetWhichServiceConditionFunction, false, false },
    { "TriggerHitShader", "ths", FUNCTION_TRIGGER_HIT_SHADER, "", false, 0, 1, g_akParams_OptFloat, &Script::TriggerHitShaderFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RefreshTopicList", "", FUNCTION_REFRESH_TOPIC_LIST, "", false, 0, 0, 0, &Script::RefreshTopicListFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Reset3DState", "", FUNCTION_RESET3DSTATE, "", false, 0, 0, 0, &Script::Reset3DStateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsRidingHorse", "", FUNCTION_IS_RIDING_HORSE, "", true, 0, 0, 0, &Script::IsActorRidingHorseFunction, &ScriptCompiler::StandardCompile, &Script::IsActorRidingHorseConditionFunction, false, false },
    { "DispelAllSpells", "", FUNCTION_DISPEL_ALL_SPELLS, "", true, 0, 0, 0, &Script::DispelAllSpellsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsTurnArrest", "", FUNCTION_TURN_IN_ARREST, "", false, 0, 0, 0, &Script::IsTurnInArrestFunction, &ScriptCompiler::StandardCompile, &Script::IsTurnInArrestConditionFunction, false, false },
    { "AddAchievement", "", FUNCTION_ADD_ACHIEVEMENT, "", false, 0, 1, g_akParams_Int, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DuplicateAllItems", "", FUNCTION_DUPLICATE_CONTAINER_ITEMS, "", true, 0, 2, g_akParams_OptContainerRef_OptInt, &Script::DuplicateAllItemsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsInDangerousWater", "", FUNCTION_IS_IN_LAVA, "", true, 0, 0, 0, &Script::IsInDangerousWaterFunction, &ScriptCompiler::StandardCompile, &Script::IsInDangerousWaterConditionFunction, false, false },
    { "EssentialDeathReload", "", FUNCTION_ESSENTIAL_DEATH_RELOAD, "", false, 0, 1, g_akParams_Char, &Script::EssentailDeathReloadFunction, &ScriptCompiler::MessageBoxCompile, 0, false, false },
    { "SetShowQuestItems", "", FUNCTION_SHOW_QUEST_ITEMS, "", false, 0, 1, g_akParams_Int, &Script::SetShowQuestItemsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DuplicateNPCStats", "", FUNCTION_DUPLICATE_NPC_STATS, "", true, 0, 1, g_akParams_OptActor, &Script::DuplicateNPCStatsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ResetHealth", "", FUNCTION_RESET_HEALTH, "", true, 0, 0, 0, &Script::ResetHealthFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetIgnoreFriendlyHits", "sifh", FUNCTION_SET_IGNORE_FRIENDLY_HITS, "Set whether an actor should ignore friendly hits (0-no, 1-yes)", true, 0, 1, g_akParams_Int, &Script::SetIgnoreFriendlyHitsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetIgnoreFriendlyHits", "gifh", FUNCTION_GET_IGNORE_FRIENDLY_HITS, "See if an actor is ignoring friendly hits", true, 0, 0, 0, &Script::GetIgnoreFriendlyHitsFunction, &ScriptCompiler::StandardCompile, &Script::GetIgnoreFriendlyHitsConditionFunction, false, false },
    { "IsPlayersLastRiddenHorse", "", FUNCTION_IS_PLAYERS_LAST_RIDDEN_HORSE, "", true, 0, 0, 0, &Script::IsPlayersLastRiddenHorseFunction, &ScriptCompiler::StandardCompile, &Script::IsPlayersLastRiddenHorseConditionFunction, false, false },
    { "SetActorRefraction", "sar", FUNCTION_SETREFRACTION, "", true, 0, 1, g_akParams_Float, &Script::SetTargetRefraction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetItemValue", "", FUNCTION_SET_ITEM_VALUE, "", true, 0, 1, g_akParams_Int, &Script::SetItemValueFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetRigidBodyMass", "", FUNCTION_SET_RIGID_BODY_MASS, "", false, 0, 1, g_akParams_Float, &Script::SetRigidBodyMass, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowViewerStrings", "svs", FUNCTION_SHOW_VIEWER_STRINGS, "", true, 0, 0, 0, &Script::ShowViewerStringsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ReleaseWeatherOverride", "rwo", FUNCTION_RELEASE_WEATHER_OVERRIDE, "", false, 0, 0, 0, &Script::ReleaseWeatherOverride, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetAllReachable", "", FUNCTION_SET_ALL_REACHABLE, "", false, 0, 1, g_akParams_Int, &Script::SetAllReachable, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetAllVisible", "", FUNCTION_SET_ALL_VISIBLE, "", false, 0, 1, g_akParams_Int, &Script::SetAllVisible, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetNoAvoidance", "", FUNCTION_SET_NO_AVOIDANCE, "", false, 0, 1, g_akParams_Int, &Script::SetNoAvoidance, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SendTrespassAlarm", "", FUNCTION_SEND_TRESPASS_CRIME_ALARM, "", true, 0, 1, g_akParams_Actor, &Script::SendCrimeAlarmFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetSceneIsComplex", "", FUNCTION_SET_SCENE_IS_COMPLEX, "", false, 0, 1, g_akParams_Int, &Script::SetSceneIsComplex, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Autosave", "", FUNCTION_AUTOSAVE, "", false, 0, 0, 0, &Script::Autosave, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StartMasterFileSeekData", "", FUNCTION_START_MASTER_FILE_SEEK_DATA, "", false, 0, 0, 0, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DumpMasterFileSeekData", "", FUNCTION_DUMP_MASTER_FILE_SEEK_DATA, "", false, 0, 0, 0, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsActor", "", FUNCTION_IS_ACTOR, "", true, 0, 0, 0, &Script::IsActorFunction, &ScriptCompiler::StandardCompile, &Script::IsActorConditionFunction, false, false },
    { "IsEssential", "", FUNCTION_IS_ESSENTIAL, "", true, 0, 0, 0, &Script::IsEssentialFunction, &ScriptCompiler::StandardCompile, &Script::IsEssentialConditionFunction, false, false },
    { "PreloadMagicEffect", "", FUNCTION_PRELOAD_MAGIC_EFFECT, "", true, 0, 1, g_akParams_MagicEffect, &Script::PreloadMagicEffect, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowDialogSubtitles", "", FUNCTION_SHOW_DIALOG_SUBTITLES_ALWAYS, "", false, 0, 1, g_akParams_OptInt, &Script::ToggleDialogSubtitle, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ForceCloseOblivionGate", "", FUNCTION_FORCE_CLOSE_OBLIVION_GATE, "", false, 0, 1, g_akParams_OptInt, &Script::CloseOblivionGate, &ScriptCompiler::StandardCompile, 0, false, true },
    { "IsPlayerMovingIntoNewSpace", "", FUNCTION_IS_PLAYER_MOVINGINTO_NEW_SPACE, "", false, 0, 0, 0, &Script::IsPlayerMovingIntoNewSpaceFunction, &ScriptCompiler::StandardCompile, &Script::IsPlayerMovingIntoNewSpaceConditionFunction, false, false },
    { "CreateFullActorCopy", "", FUNCTION_CREATE_FULL_COPY, "", true, 0, 0, 0, &Script::CreateFullCopyFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "DeleteFullActorCopy", "", FUNCTION_DELETE_FULL_COPY, "", true, 0, 0, 0, &Script::DeleteFullCopyFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetTimeDead", "", FUNCTION_GET_TIME_DEAD, "", true, 0, 0, 0, &Script::GetTimeDeadFunction, &ScriptCompiler::StandardCompile, &Script::GetTimeDeadConditionFunction, false, false },
    { "GetPlayerHasLastRiddenHorse", "", FUNCTION_GET_PLAYER_HAS_LASTHORSERIDDEN, "", false, 0, 0, 0, &Script::GetPlayerHasLastRiddenHorseFunction, &ScriptCompiler::StandardCompile, &Script::GetPlayerHasLastRiddenHorseConditionFunction, false, false },
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.0: a console command (0x157)
    { "PurgeCellBuffers", "pcb", FUNCTION_PURGECELLBUFFERS, "Forcibly unloads all unattached cells in cell buffers.", false, 0, 0, 0, &Script::PurgeCellBuffers, &ScriptCompiler::StandardCompile, 0, false, false },
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    { "SetPlayerInSEWorld", "SPInSE", FUNCTION_TOGGLE_PLAYER_IN_SE_WORLD, "", false, 0, 1, g_akParams_Int, &Script::SetPlayerInSEFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPlayerInSEWorld", "gpInSE", FUNCTION_GET_PLAYER_IN_SE_WORLD, "", false, 0, 0, 0, &Script::GetPlayerInSEFunction, &ScriptCompiler::StandardCompile, &Script::GetPlayerInSEWorldConditionFunction, false, false },
    { "PushActorAway", "", FUNCTION_PUSH_ACTOR_AWAY, "", true, 0, 2, g_akParams_Objectref_Int, &Script::PushActorAwayFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetActorsAI", "", FUNCTION_SET_ACTORS_AI, "", true, 0, 1, g_akParams_Int, &Script::SetActorsAIFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ClearOwnership", "", FUNCTION_CLEAR_OWNERSHIP, "", true, 0, 0, 0, &Script::ClearOwnershipFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ADD NEW FUNCTIONS BEFORE THIS ONE!!!", "", FUNCTION_SELECT_ARCHETYPE, 0, false, 0, 0, 0, 0, 0, 0, false, false },
#else
    // 1.0 ends the table before PurgeCellBuffers, 1.1 after it.
#if OBLIVION_VERSION < OBLIVION_1_1_425
    { "ADD NEW FUNCTIONS BEFORE THIS ONE!!!", "", FUNCTION_PURGECELLBUFFERS, 0, false, 0, 0, 0, 0, 0, 0, false, false },
#else
    { "ADD NEW FUNCTIONS BEFORE THIS ONE!!!", "", FUNCTION_TOGGLE_PLAYER_IN_SE_WORLD, 0, false, 0, 0, 0, 0, 0, 0, false, false },
#endif
#endif
};

#define CONSOLE_OP_SHIFT (OBLIVION_VERSION < OBLIVION_1_1_425)
// Console commands by opcode - 0x100.
// GLOBAL PC1.2.1 0x00B0B420 XB1.2.1 ? PC1.2 0x00B0B420 PC1.1 0x00ACC4E0 PC1.0 0x00AB6EE0 XB1.0 ?. Name src: OR PDB
SCRIPT_FUNCTION scriptConsole[270] = {
    { "Show", "TST", FUNCTION_SHOW, "Show global scripts and variables.", false, 0, 1, g_akParams_Float, &Script::ShowFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowVars", "SV", FUNCTION_SHOW_VARS, "Show variables on object. [player->sv]", true, 0, 0, 0, &ShowVarsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowQuestVars", "SQV", FUNCTION_SHOW_QUEST_VARS, "Show quest variables. [svq QuestID]", false, 0, 1, g_akParams_Quest, &Script::ShowQuestVarsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowQuests", "SQ", FUNCTION_SHOW_QUESTS, "List quests.", false, 0, 0, 0, &Script::ShowQuestsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCombatStats", "TCS", FUNCTION_TOGGLE_COMBAT_STATS, "", false, 0, 0, 0, &Script::ToggleCombatStatsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleSafeZone", "TSZ", FUNCTION_TOGGLE_SAFE_ZONE, "Display the television 85%% safe zone.", false, 0, 0, 0, &Script::ToggleSafeZoneFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleAI", "TAI", FUNCTION_TOGGLE_AI, "", false, 0, 1, g_akParams_OptActor, &Script::ToggleAI, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCollisionGeometry", "TCG", FUNCTION_TOGGLE_CG, "Show collision geometry.", false, 0, 0, 0, &Script::ToggleCollisionGeometryFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleMaterialGeometry", "TMG", FUNCTION_TOGGLE_MG, "Show material geometry.", false, 0, 0, 0, &Script::ToggleMaterialGeometryFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleBorders", "TB", FUNCTION_TOGGLE_BORDERS, "Show border lines for each cell.", false, 0, 0, 0, &Script::ToggleBordersFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleSky", "TS", FUNCTION_TOGGLE_SKY, "", false, 0, 0, 0, &Script::ToggleSkyFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleLeaves", "TLV", FUNCTION_TOGGLE_LEAVES, "", false, 0, 0, 0, &Script::ToggleLeavesFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleWireframe", "TWF", FUNCTION_TOGGLE_WIREFRAME, "Show the world as wireframe.", false, 0, 0, 0, &Script::ToggleWireframeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCollision", "TCL", FUNCTION_TOGGLE_COLLISION, "", false, 0, 0, 0, &Script::ToggleCollisionFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleDebugText", "TDT", FUNCTION_TOGGLE_DEBUG_TEXT, "Show debug numbers on the screen.", false, 0, 0, 0, &Script::ToggleDebugTextFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleMenus", "TM", FUNCTION_TOGGLE_MENUS, "Hide all the menus. Used for taking screen shots.", false, 0, 0, 0, &Script::ToggleMenusFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowScenegraph", "SSG", FUNCTION_SHOW_SCENEGRAPH, "Create a window with the full game scene graph.", false, 0, 0, 0, &Script::ShowScenegraphFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleMagicStats", "TMS", FUNCTION_TOGGLE_MAGIC_STATS, "", false, 0, 0, 0, &Script::ToggleMagicStatsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowAnim", "SA", FUNCTION_SHOW_ANIM, "Show Animation and Actor status.", true, 0, 0, 0, &Script::ShowAnimFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Show1stPerson", "S1ST", FUNCTION_SHOW_1ST_PERSON, "Show the 1st person Model from the 3rd person camera. If in 3rd person mode it will show both.", false, 0, 0, 0, &Script::Show1stPersonFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Help", "", FUNCTION_HELP, "Show this help.", false, 0, 0, 0, &Script::HelpFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "TogglePathGrid", "TPG", FUNCTION_TOGGLE_PATHGRID, "Toggle blocked display.", false, 0, 0, 0, &Script::TogglePathgridFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "TogglePathLine", "TPL", FUNCTION_TOGGLE_PATHLINE, "Toggle path display.", false, 0, 0, 0, &Script::TogglePathlinesFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PickRefByID", "PRID", FUNCTION_PICK_REF_BY_ID, "Select a reference by id for the console.", false, 0, 1, g_akParams_Objectref, &Script::PickRefByIDFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetLightingPasses", "SLP", FUNCTION_LIGHTING_PASSES, "4 (0/1) values. amb|diff|tex|spec ex: 1010", false, 0, 1, g_akParams_Char, &Script::SetLightingPassesFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleLODLand", "TLL", FUNCTION_TOGGLE_LOD_LAND, "", false, 0, 0, 0, &Script::ToggleLODLandFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleGrassUpdate", "TGU", FUNCTION_TOGGLE_GRASS_UPDATE, "", false, 0, 0, 0, &Script::ToggleGrassUpdateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CenterOnCell", "COC", FUNCTION_CENTER_ON_CELL, "", false, 0, 1, g_akParams_Char, &Script::CenterOnCellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetGameSetting", "SetGS", FUNCTION_SET_GAMESETTING, "", false, 0, 2, g_akParams_TwoChars, &Script::SetGameSettingFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetINISetting", "SetINI", FUNCTION_SET_INISETTING, "\"setting:category\" value", false, 0, 2, g_akParams_TwoChars, &Script::SetINISettingFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetINISetting", "GetINI", FUNCTION_GET_INISETTING, "\"setting:category\"", false, 0, 1, g_akParams_Char, &Script::GetINISettingFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CenterOnExterior", "COE", FUNCTION_CENTER_ON_EXTERIOR, "", false, 0, 2, g_akParams_TwoInts, &Script::CenterOnExteriorFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CalcPathToPoint", "P2P", FUNCTION_CALC_PATH_TO_POINT, "", true, 0, 0, 0, &Script::CalcPathToPointFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CalcLowPathToPoint", "LP2P", FUNCTION_CALC_LOWPATH_TO_POINT, "ignore locks, allow disabled doors, ignore min use", true, 0, 3, g_akParams_ThreeInts, &Script::CalcLowPathToPointFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetFog", "", FUNCTION_SET_FOG_DEPTH, "2 floats, start and end depths", false, 0, 2, g_akParams_TwoInts, &Script::SetFogDepthFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetClipDist", "", FUNCTION_SET_CLIP_DIST, "float, new clip distance", false, 0, 1, g_akParams_Float, &Script::SetClipDistFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleShadowVolumes", "TSV", FUNCTION_TOGGLE_SHADOW_VOLUMES, "", false, 0, 0, 0, &Script::ToggleShadowVolumesFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetImageSpaceGlow", "SISG", FUNCTION_SET_IMAGE_SPACE_GLOW, "", false, 0, 4, g_akParams_Int_ThreeFloats, &Script::SetImageSpaceGlowParamFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleDetection", "TDETECT", FUNTION_TOGGLE_DETECTION, "", false, 0, 0, 0, &Script::ToggleAiDetection, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleHighProcess", "THIGHPROCESS", FUNCTION_TOGGLE_HIGHPROCESS, "", false, 0, 0, 0, &Script::ToggleHighProcess, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleLowProcess", "TLOWPROCESS", FUNCTION_TOGGLE_LOWPROCESS, "", false, 0, 0, 0, &Script::ToggleLowProcess, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleMiddleLowProcess", "TMLOWPROCESS", FUNCTION_TOGGLE_MIDDLELOWPROCESS, "", false, 0, 0, 0, &Script::ToggleMiddleLowProcess, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleMiddleHighProcess", "TMHIGHPROCESS", FUNCTION_TOGGLE_MIDDLEHIGHPROCESS, "", false, 0, 0, 0, &Script::ToggleMiddleHighProcess, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleAiSchedules", "TAIS", FUNCTION_TOGGLE_AISCHEDULES, "", false, 0, 0, 0, &Script::ToggleAISchedules, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SpeakSound", "", FUNCTION_SPEAK_SOUND, "", true, 0, 3, g_akParams_Char_TwoOptInts, &Script::SpeakSoundFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "BetaComment", "BC", FUNCTION_BETA_COMMENT, "Add comment to [General] 'sBetaCommentFile' file.\n  NOTE: select object first.\n  [bc \"This rock is too high.\"]", false, 0, 1, g_akParams_Char, &Script::ExportBetaComment, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCellNode", "TCN", FUNCTION_TOGGLE_CELL_NODE, "Toggle 3D for a Cell child node: 0-Actor, 1-Marker, 2-Land, 3-Water, 4-Static, 5-Active", false, 0, 1, g_akParams_Int, &Script::ToggleCellNode, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleTrees", "TT", FUNCTION_TOGGLE_TREES, "Turn trees on/off", false, 0, 0, 0, &Script::ToggleTrees, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetCameraFOV", "FOV", FUNCTION_CAMERA_FOV, "Change the camera's field of view (in deg): default 75", false, 0, 1, g_akParams_Int, &Script::SetCameraFOV, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Verbose", "VERBOSE", FUNCTION_TOGGLE_VERBOSE, "Toggle verbose combat/AI messages", false, 0, 0, 0, &Script::ToggleVerboseFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleGodMode", "TGM", FUNCTION_TOGGLE_GOD_MODE, "Toggle God mode", false, 0, 0, 0, &Script::ToggleGodModeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RefreshShaders", "REFRESHSHADERS", FUNCTION_RELOAD_SHADERS, "Reload HLSL shaders from disk", false, 0, 0, 0, &Script::RefreshShadersFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleScripts", "TSCR", FUNCTION_TOGGLE_SCRIPTS, "Turn Script processing on/off", false, 0, 0, 0, &Script::ToggleScriptsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SexChange", "", FUNCTION_SEX_CHANGE, "Selected npc male become female or female becomes male.", false, 0, 0, 0, &Script::SexChange, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleConversations", "TCONV", FUNCTION_TOGGLE_CONVERSATION_STATS, "Toggle conversation stats", false, 0, 0, 0, &Script::ToggleConversationStatsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleFullHelp", "TFH", FUNCTION_TOGGLE_FULL_HELP, "Toggle Full Help", false, 0, 0, 0, &Script::ToggleFullHelp, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowQuestLog", "SQL", FUNCTION_SHOW_QUEST_LOG, "Show Quest Log", false, 0, 1, g_akParams_OptInt, &Script::ShowQuestLogFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowFullQuestLog", "SFQL", FUNCTION_SHOW_FULL_QUEST_LOG, "Show all log entries for a single quest", false, 0, 1, g_akParams_Quest, &Script::ShowFullQuestLogFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DumpTexturePalette", "DTP", FUNCTION_DUMP_TEXTURE_PALETTE, "Dump texture palette contents to warning file\n param is sort type   f-filename, s-size, c-count)", false, 0, 1, g_akParams_OptChar, &Script::DumpTexturePalette, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CenterOnWorld", "COW", FUNCTION_CENTER_ON_WORLD, "[COW worldname -10 5]", false, 0, 3, g_akParams_World_TwoInts, &Script::CenterOnWorldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleGrass", "TG", FUNCTION_TOGGLE_GRASS, "Toggle grass display.", false, 0, 0, 0, &Script::ToggleGrassFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "AddFaceAnimNote", "AFAN", FUNCTION_ADD_FACE_ANIM_NOTE, "", true, 0, 1, g_akParams_Char, &Script::AddFaceAnimNoteFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RefreshINI", "REFINI", FUNCTION_REFRESH_INI, "Refresh INI settings from file.", false, 0, 0, 0, &Script::RefreshINIFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleEmotions", "temo", FUNCTION_TOGGLE_EMOTIONS, "Toggle NPC facial emotions.", false, 0, 0, 0, &Script::ToggleEmotionsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "AddDecal", "", FUNCTION_ADD_DECAL, "", false, 0, 0, 0, &Script::AddDecal, &ScriptCompiler::StandardCompile, 0, false, false },
    { "TestCode", "", FUNCTION_TESTCODE, "", false, 0, 0, 0, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleMapMarkers", "tmm", FUNCTION_TOGGLE_MAP_MARKERS, "Toggle map markers (1 shows all, 0 hides all).", false, 0, 1, g_akParams_Int, &Script::ToggleMapMarkersFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlayerSpellBook", "psb", FUNCTION_PLAYER_SPELLBOOK, "Add all spells to player.", false, 0, 0, 0, &Script::PlayerSpellBook, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PrintAiList", "pai", FUNCTION_AI_PROCESS_LISTS_PRINT, "Printed Ai Lists.", false, 0, 0, 0, &Script::PrintAILists, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowQuestTargets", "SQT", FUNCTION_SHOW_QUEST_TARGETS, "Show current quest targets", false, 0, 0, 0, &Script::ShowQuestTargetsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "HairTint", "", FUNCTION_HAIR_TINT, "3 ints, RGB", false, 0, 3, g_akParams_ThreeInts, &Script::HairTint, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SaveGame", "save", FUNCTION_SAVE_GAME, "SaveGame <filename>", false, 0, 2, g_akParams_Char_OptInt, &Script::SaveGame, &ScriptCompiler::StandardCompile, 0, false, false },
    { "LoadGame", "load", FUNCTION_LOAD_GAME, "LoadGame <filename>", false, 0, 2, g_akParams_Char_OptInt, &Script::LoadGame, &ScriptCompiler::StandardCompile, 0, false, false },
    { "TestAllCells", "TAC", FUNCTION_TEST_ALL_CELLS, "Test All Cells (0 - stop, 1 - start, 2 - interiors, 3 - current world)", false, 0, 1, g_akParams_Int, &Script::TestAllCellsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SaveWorld", "", FUNCTION_SAVE_WORLD, "Save hkWorld <filename>", false, 0, 1, g_akParams_Char, &Script::SaveWorldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ReloadCurrentClimate", "rcc", FUNCTION_RELOAD_CURRENT_CLIMATE, "Reloads values from the current climate", false, 0, 0, 0, &Script::ReloadCurrentClimate, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ReloadCurrentWeather", "rcw", FUNCTION_RELOAD_CURRENT_WEATHER, "Reloads values from the current weather", false, 0, 0, 0, &Script::ReloadCurrentWeather, &ScriptCompiler::StandardCompile, 0, false, false },
    { "TestSeenData", "tsd", FUNCTION_TESTSEENDATA, "Visually displays the current seen data", false, 0, 0, 0, &Script::TestSeenData, &ScriptCompiler::StandardCompile, 0, false, false },
    { "TestLocalMap", "tlm", FUNCTION_TESTLOCALMAP, "Simulates the local map. (1 or 0 for FOW on or off)", false, 0, 1, g_akParams_Int, &Script::TestLocalMap, &ScriptCompiler::StandardCompile, 0, false, false },
    { "MoveToQuestTarget", "movetoqt", FUNCTION_MOVE_TO_QUEST_TARGET, "Move player to current quest target (optional param: target number).", false, 0, 1, g_akParams_OptInt, &Script::MoveToQuestTargetFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PrintNPCDialog", "pdialog", FUNCTION_PRINT_NPC_DIALOG, "Prints NPC dialog", false, 0, 0, 0, &Script::PrintNPCDialog, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowSubtitle", "", FUNCTION_TOGGLE_SUBTITLE, "show all dialog subtitles (1 shows always, 0 hides always)", false, 0, 1, g_akParams_OptInt, &Script::ToggleDialogSubtitle, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowRenderPasses", "srp", FUNCTION_SHOW_RENDER_PASSES, "display render passes for the next frame", false, 0, 0, 0, &Script::ShowRenderPasses, &ScriptCompiler::StandardCompile, 0, false, false },
    { "FreezeRenderAccumulation", "fra", FUNCTION_FREEZE_RENDER_ACCUM, "only re-render geometry visible during this frame", false, 0, 0, 0, &Script::FreezeRendererAccumulation, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleOcclusion", "tocc", FUNCTION_TOGGLE_OCCLUSION, "toggle occlusion query for geometry", false, 0, 0, 0, &Script::ToggleOcclusion, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OutputMemContexts", "omc", FUNCTION_OUTPUT_MEM_CONTEXTS, "Output Mem Context info to a file", false, 0, 1, g_akParams_OptChar, &Script::OutputMemContexts, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OutputMemStats", "oms", FUNCTION_OUTPUT_MEM_STATS, "Output Mem Stats info to a file", false, 0, 1, g_akParams_OptChar, &Script::OutputMemStats, &ScriptCompiler::StandardCompile, 0, false, false },
#if OBLIVION_VERSION < OBLIVION_1_1_425 // 1.0: PurgeCellBuffers is a console command, later ones shift up
    { "PurgeCellBuffers", "pcb", FUNCTION_TOGGLEDETECTIONSTATS, "Forcibly unloads all unattached cells in cell buffers.", false, 0, 0, 0, &Script::PurgeCellBuffers, &ScriptCompiler::StandardCompile, 0, false, false },
#endif
    { "ToggleDetectionStats", "tds", (SCRIPT_OUTPUT)(0x157 + CONSOLE_OP_SHIFT), "Show the detection stats of the current seletected Ref.", false, 0, 1, g_akParams_OptActor, &Script::ToggleDetectionStats, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetTargetRefraction", "str", (SCRIPT_OUTPUT)(0x158 + CONSOLE_OP_SHIFT), "Sets the refractive value of the target", false, 0, 1, g_akParams_Float, &Script::SetActorRefractionFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetTargetRefractionFire", "strf", (SCRIPT_OUTPUT)(0x159 + CONSOLE_OP_SHIFT), "Sets the refractive fire value of the target", false, 0, 2, g_akParams_Float_Int, &Script::SetTargetRefractionFire, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleRefractionDebug", "trd", (SCRIPT_OUTPUT)(0x15A + CONSOLE_OP_SHIFT), "Toggles refraction debug render texture", false, 0, 0, 0, &Script::ToggleRefractionDebug, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCharControllerShape", "TCCS", (SCRIPT_OUTPUT)(0x15B + CONSOLE_OP_SHIFT), "Toggle char controller shape type.", false, 0, 0, 0, &Script::ToggleCharControllerShapeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowHeadTrackTarget", "SHeadT", (SCRIPT_OUTPUT)(0x15C + CONSOLE_OP_SHIFT), "Show the head track target if set from look function", true, 0, 0, 0, &Script::ShowHeadTrackTarget, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetSkyParam", "SSP", (SCRIPT_OUTPUT)(0x15D + CONSOLE_OP_SHIFT), "Sets various values for the sky", false, 0, 2, g_akParams_TwoFloats, &Script::SetSkyParamFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetHDRParam", "SHP", (SCRIPT_OUTPUT)(0x15E + CONSOLE_OP_SHIFT), "Sets various values for the HDR shader", false, 0, 6, g_akParams_SixFloats, &Script::SetHDRParamFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowPivot", "SP", (SCRIPT_OUTPUT)(0x15F + CONSOLE_OP_SHIFT), "Puts a temporary yellow plus at the pivot point of the selected reference.", true, 0, 0, 0, &Script::ShowPivotFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PrintHDRParam", "PHP", (SCRIPT_OUTPUT)(0x160 + CONSOLE_OP_SHIFT), "Prints current HDR settings.", false, 0, 0, 0, &Script::PrintHDRParamFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleHDRDebug", "THD", (SCRIPT_OUTPUT)(0x161 + CONSOLE_OP_SHIFT), "Toggles HDR debug textures.", false, 0, 0, 0, &Script::ToggleHDRDebugFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RevertWorld", "rw", (SCRIPT_OUTPUT)(0x162 + CONSOLE_OP_SHIFT), "Revert the world", false, 0, 0, 0, &Script::RevertWorld, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OutputArchiveProfile", "oap", (SCRIPT_OUTPUT)(0x163 + CONSOLE_OP_SHIFT), "Output Archive profile info to a file", false, 0, 1, g_akParams_OptChar, &Script::OutputArchiveProfile, &ScriptCompiler::StandardCompile, 0, false, false },
    { "QuitGame", "qqq", (SCRIPT_OUTPUT)(0x164 + CONSOLE_OP_SHIFT), "Exit game without going through menus.", false, 0, 0, 0, &Script::QuitGame, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SaveIniFiles", "saveini", (SCRIPT_OUTPUT)(0x165 + CONSOLE_OP_SHIFT), "Writes all the .ini files.", false, 0, 0, 0, &Script::SaveIniFiles, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetDebugText", "sdt", (SCRIPT_OUTPUT)(0x166 + CONSOLE_OP_SHIFT), "Sets which debug text is shown.", false, 0, 1, g_akParams_Int, &Script::SetDebugTextFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleLiteBrite", "tlb", (SCRIPT_OUTPUT)(0x167 + CONSOLE_OP_SHIFT), "Toggles lite brite render mode.", false, 0, 0, 0, &Script::ToggleLiteBriteFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RunMemoryPass", "rmp", (SCRIPT_OUTPUT)(0x168 + CONSOLE_OP_SHIFT), "Runs a cleanup memory pass", false, 0, 1, g_akParams_Int_2, &Script::RunMemoryPass, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ResetMemContexts", "rmc", (SCRIPT_OUTPUT)(0x169 + CONSOLE_OP_SHIFT), "Reset Max Mem Contexts", false, 0, 0, 0, &Script::OutputMemContexts, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleWaterSystem", "TWS", (SCRIPT_OUTPUT)(0x16A + CONSOLE_OP_SHIFT), "Toggles the water system", false, 0, 0, 0, &Script::ToggleWaterSystem, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleWaterRadius", "TWR", (SCRIPT_OUTPUT)(0x16B + CONSOLE_OP_SHIFT), "", false, 0, 0, 0, &Script::ToggleWaterRadius, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowWhoDetectsPlayer", "SWDP", (SCRIPT_OUTPUT)(0x16C + CONSOLE_OP_SHIFT), " Show who detects the player", false, 0, 0, 0, &Script::ShowWhoDetectsPlayer, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCombatAI", "tcai", (SCRIPT_OUTPUT)(0x16D + CONSOLE_OP_SHIFT), "Toggles ALL Combat AI", false, 0, 0, 0, &Script::ToggleCombatAI, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleFlyCam", "tfc", (SCRIPT_OUTPUT)(0x16E + CONSOLE_OP_SHIFT), "Toggles the Free Fly camera (UFO cam).", false, 0, 0, 0, &Script::ToggleFlyCam, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModWaterShader", "mws", (SCRIPT_OUTPUT)(0x16F + CONSOLE_OP_SHIFT), "Modifies water shader settings", false, 0, 2, g_akParams_Char_OptFloat, &Script::ModifyWaterShader, &ScriptCompiler::StandardCompile, 0, false, false },
    { "WaterShallowColor", "shallow", (SCRIPT_OUTPUT)(0x170 + CONSOLE_OP_SHIFT), "Modifies water shallow color", false, 0, 3, g_akParams_ThreeInts, &Script::ModifyWaterShaderShallowColor, &ScriptCompiler::StandardCompile, 0, false, false },
    { "WaterDeepColor", "deep", (SCRIPT_OUTPUT)(0x171 + CONSOLE_OP_SHIFT), "Modifies water deep color", false, 0, 3, g_akParams_ThreeInts, &Script::ModifyWaterShaderDeepColor, &ScriptCompiler::StandardCompile, 0, false, false },
    { "WaterReflectionColor", "refl", (SCRIPT_OUTPUT)(0x172 + CONSOLE_OP_SHIFT), "Modifies water reflection color", false, 0, 3, g_akParams_ThreeInts, &Script::ModifyWaterShaderReflectionColor, &ScriptCompiler::StandardCompile, 0, false, false },
    { "BeginTrace", "bt", (SCRIPT_OUTPUT)(0x173 + CONSOLE_OP_SHIFT), "Creates a trace file (Xenon only)", false, 0, 0, 0, &Script::AddAchievement, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RunCellTest", "rct", (SCRIPT_OUTPUT)(0x174 + CONSOLE_OP_SHIFT), "Runs a cell test", false, 0, 1, g_akParams_OptInt, &Script::RunCellTest, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StartAllQuests", "saq", (SCRIPT_OUTPUT)(0x175 + CONSOLE_OP_SHIFT), "Starts all quests", false, 0, 0, 0, &Script::StartAllQuests, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CompleteAllQuestStages", "caqs", (SCRIPT_OUTPUT)(0x176 + CONSOLE_OP_SHIFT), "Sets all quest stages", false, 0, 0, 0, &Script::CompleteAllQuestStages, &ScriptCompiler::StandardCompile, 0, false, false },
    { "FlushNonPersistActors", "Flush", (SCRIPT_OUTPUT)(0x177 + CONSOLE_OP_SHIFT), "Deletes all the actors in High who are not persistant", false, 0, 1, g_akParams_Int, &Script::FlushPersistantActors, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleFogOfWar", "TFOW", (SCRIPT_OUTPUT)(0x178 + CONSOLE_OP_SHIFT), "Turns fog of war on or off.", false, 0, 0, 0, &Script::ToggleFogOfWar, &ScriptCompiler::StandardCompile, 0, false, false },
    { "OutputLocalMapPictures", "OLMP", (SCRIPT_OUTPUT)(0x179 + CONSOLE_OP_SHIFT), "Writes out the current local map.", false, 0, 0, 0, &Script::OutputLocalMapPictures, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetGamma", "sg", (SCRIPT_OUTPUT)(0x17A + CONSOLE_OP_SHIFT), "Sets new gamma ramp.", false, 0, 1, g_akParams_Float, &Script::SetGamma, &ScriptCompiler::StandardCompile, 0, false, false },
    { "WasteMemory", "wm", (SCRIPT_OUTPUT)(0x17B + CONSOLE_OP_SHIFT), "Allocates some memory (in MB).", false, 0, 1, g_akParams_Float, &Script::WasteMemory, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ClearAdaptedLight", "cal", (SCRIPT_OUTPUT)(0x17C + CONSOLE_OP_SHIFT), "Clears the HDR adapted light texture", false, 0, 0, 0, &Script::ClearAdaptedLight, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ToggleCastShadows", "tsh", (SCRIPT_OUTPUT)(0x17D + CONSOLE_OP_SHIFT), "", false, 0, 1, g_akParams_Int, &Script::ToggleCastShadows, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ShowSubSpaces", "sss", (SCRIPT_OUTPUT)(0x17E + CONSOLE_OP_SHIFT), "Temporarily displays subspaces.", false, 0, 0, 0, &Script::ShowSubSpaces, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetSTBBColorConstants", "sscc", (SCRIPT_OUTPUT)(0x17F + CONSOLE_OP_SHIFT), "Show speedtree billboard color tweak constants.", false, 0, 4, g_akParams_FourOptFloats, &Script::SetSTBBColorConstantsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CloseFile", "", (SCRIPT_OUTPUT)(0x180 + CONSOLE_OP_SHIFT), "", false, 0, 1, g_akParams_Char, &Script::ForceCloseFile, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetTreeMipmapBias", "stmb", (SCRIPT_OUTPUT)(0x181 + CONSOLE_OP_SHIFT), "Set mipmap LOD bias values for tree billboards.", false, 0, 2, g_akParams_TwoOptFloats, &Script::SetTreeMipmapBias, &ScriptCompiler::StandardCompile, 0, false, false },
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    { "ClearFaceGenModelData", "CFG", FUNCTION_CLEAR_FACEGEN_MODEL_DATA, "Clears facegen model data", false, 0, 0, 0, &Script::ClearFaceGenModelData, &ScriptCompiler::StandardCompile, 0, false, false },
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 || OBLIVION_VERSION < OBLIVION_1_1_425
    { "ADD NEW CONSOLE COMMANDS BEFORE THIS ONE!!!", "", FUNCTION_TOGGLE_LEVELED_REGION, 0, false, 0, 0, 0, 0, 0, 0, false, false },
#else
    { "ADD NEW CONSOLE COMMANDS BEFORE THIS ONE!!!", "", FUNCTION_CLEAR_FACEGEN_MODEL_DATA, 0, false, 0, 0, 0, 0, 0, 0, false, false },
#endif
    { "MessageBox", "", FUNCTION_MESSAGE_BOX, "", false, 0, 1, g_akParams_Char, &Script::MessageBoxFunction, &ScriptCompiler::MessageBoxCompile, 0, false, false },
    { "GetDistance", "", FUNCTION_GET_DISTANCE, "", true, 0, 1, g_akParams_Objectref, &Script::GetDistanceFunction, &ScriptCompiler::StandardCompile, &Script::GetDistanceConditionFunction, false, false },
    { "AddItem", "", FUNCTION_ADD_ITEM, "", true, 0, 2, g_akParams_InventoryObject_Int, &Script::AddItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetEssential", "", FUNCTION_SET_ESSENTIAL, "", false, 0, 2, g_akParams_ActorBase_OptInt, &Script::SetEssentialFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Rotate", "", FUNCTION_ROTATE, "", true, 0, 2, g_akParams_Axis_Int, &Script::RotateFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetLocked", "", FUNCTION_GET_LOCKED, "", true, 0, 0, 0, &Script::GetLockedFunction, &ScriptCompiler::StandardCompile, &Script::GetLockedConditionFunction, false, false },
    { "GetPos", "", FUNCTION_GET_POS, "", true, 0, 1, g_akParams_Axis, &Script::GetPosFunction, &ScriptCompiler::StandardCompile, &Script::GetPosConditionFunction, false, false },
    { "SetPos", "", FUNCTION_SET_POS, "", true, 0, 2, g_akParams_Axis_Float, &Script::SetPosFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetAngle", "", FUNCTION_GET_ANGLE, "", true, 0, 1, g_akParams_Axis, &Script::GetAngleFunction, &ScriptCompiler::StandardCompile, &Script::GetAngleConditionFunction, false, false },
    { "SetAngle", "", FUNCTION_SET_ANGLE, "", true, 0, 2, g_akParams_Axis_Float, &Script::SetAngleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetStartingPos", "", FUNCTION_GET_STARTING_POS, "", true, 0, 1, g_akParams_Axis, &Script::GetStartingPosFunction, &ScriptCompiler::StandardCompile, &Script::GetStartingPosConditionFunction, false, false },
    { "GetStartingAngle", "", FUNCTION_GET_STARTING_ANGLE, "", true, 0, 1, g_akParams_Axis, &Script::GetStartingAngleFunction, &ScriptCompiler::StandardCompile, &Script::GetStartingAngleConditionFunction, false, false },
    { "GetSecondsPassed", "", FUNCTION_GET_SECONDS_PASSED, "", false, 0, 0, 0, &Script::GetSecondsPassedFunction, &ScriptCompiler::StandardCompile, &Script::GetSecondsPassedConditionFunction, false, false },
    { "Activate", "", FUNCTION_ACTIVATE, "", true, 0, 2, g_akParams_OptObjectref_OptInt, &Script::ActivateFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetActorValue", "GetAV", FUNCTION_GET_ACTOR_VALUE, "Get an actor value. [player.getav luck]", true, 0, 1, g_akParams_ActorValue, &Script::GetActorValueFunction, &ScriptCompiler::StandardCompile, &Script::GetActorValueConditionFunction, false, false },
    { "SetActorValue", "SetAV", FUNCTION_SET_ACTOR_VALUE, "Set an actor value. [player.setav luck, 75]", true, 0, 2, g_akParams_ActorValue_Int, &Script::SetActorValueFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModActorValue", "ModAV", FUNCTION_MOD_ACTOR_VALUE, "Modify an actor value. [player.modav luck, -10]", true, 0, 2, g_akParams_ActorValue_Int, &Script::ModActorValueFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SetAtStart", "", FUNCTION_SET_AT_START, "", true, 0, 0, 0, &Script::SetAtStartFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCurrentTime", "", FUNCTION_GET_CURRENT_TIME, "", false, 0, 0, 0, &Script::GetCurrentTimeFunction, &ScriptCompiler::StandardCompile, &Script::GetCurrentTimeConditionFunction, false, false },
    { "PlayGroup", "", FUNCTION_PLAY_GROUP, "IE: PlayGroup SEQNAME 1", true, 0, 2, g_akParams_AnimGroup_Int, &Script::PlayGroupFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "LoopGroup", "", FUNCTION_LOOP_GROUP, "", true, 0, 3, g_akParams_AnimGroup_TwoInts, &Script::LoopGroupFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SkipAnim", "", FUNCTION_SKIP_ANIM, "", true, 0, 0, 0, &Script::SkipAnimFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StartCombat", "", FUNCTION_START_COMBAT, "", true, 0, 1, g_akParams_Actor, &Script::StartCombatFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopCombat", "", FUNCTION_STOP_COMBAT, "", true, 0, 0, 0, &Script::StopCombatFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetScale", "", FUNCTION_GET_SCALE, "", true, 0, 0, 0, &Script::GetScaleFunction, &ScriptCompiler::StandardCompile, &Script::GetScaleConditionFunction, false, false },
    { "UnusedFunction1", "", FUNCTION_UNUSED_1, "", true, 0, 0, 0, 0, &ScriptCompiler::StandardCompile, 0, false, false },
    { "UnusedFunction2", "", FUNCTION_UNUSED_2, "", true, 0, 0, 0, 0, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetLineOfSight", "GetLOS", FUNCTION_GET_LINE_OF_SIGHT, "", true, 0, 1, g_akParams_Objectref, &Script::GetLOSFunction, &ScriptCompiler::StandardCompile, (bool (*)(CONDITION_FUNCTION_ARGS))&Script::GetLOSConditionFunction, false, false },
    { "AddSpell", "", FUNCTION_ADD_SPELL, "", true, 0, 1, g_akParams_SpellItem, &Script::AddSpellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "RemoveSpell", "", FUNCTION_REMOVE_SPELL, "", true, 0, 1, g_akParams_SpellItem, &Script::RemoveSpellFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Cast", "", FUNCTION_CAST, "", true, 0, 2, g_akParams_MagicItem_Objectref, &Script::CastFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetButtonPressed", "", FUNCTION_GET_BUTTON_PRESSED, "", false, 0, 0, 0, &Script::GetButtonPressedFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetInSameCell", "", FUNCTION_GET_IN_SAME_CELL, "", true, 0, 1, g_akParams_Objectref, &Script::GetInSameCell, &ScriptCompiler::StandardCompile, &Script::GetInSameCellConditionFunction, false, false },
    { "Enable", "", FUNCTION_ENABLE, "", true, 0, 0, 0, &Script::EnableFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Disable", "", FUNCTION_DISABLE, "", true, 0, 0, 0, &Script::DisableFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDisabled", "", FUNCTION_GET_DISABLED, "", true, 0, 0, 0, &Script::GetDisabledFunction, &ScriptCompiler::StandardCompile, &Script::GetDisabledConditionFunction, false, false },
    { "MenuMode", "", FUNCTION_MENU_MODE, "", false, 0, 1, g_akParams_OptInt, &Script::MenuModeFunction, &ScriptCompiler::StandardCompile, &Script::GetMenuModeConditionFunction, false, false },
    { "PlaceAtMe", "", FUNCTION_PLACE_AT_ME, "", true, 0, 4, g_akParams_Object_ThreeOptInts, &Script::PlaceAtMeFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PlaySound", "", FUNCTION_PLAY_SOUND, "", false, 0, 1, g_akParams_Sound, &Script::PlaySoundFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDisease", "", FUNCTION_GET_DISEASE, "", true, 0, 0, 0, &Script::GetDisease, &ScriptCompiler::StandardCompile, &Script::GetDiseaseConditionFunction, false, false },
    { "GetVampire", "", FUNCTION_GET_VAMPIRE, "", true, 0, 0, 0, &Script::GetVampire, &ScriptCompiler::StandardCompile, &Script::GetVampireConditionFunction, false, false },
    { "GetClothingValue", "", FUNCTION_GET_CLOTHING_VALUE, "", true, 0, 0, 0, &Script::GetClothingValue, &ScriptCompiler::StandardCompile, &Script::GetClothingValueConditionFunction, false, false },
    { "SameFaction", "", FUNCTION_SAME_FACTION, "", true, 0, 1, g_akParams_Actor, &Script::SameFaction, &ScriptCompiler::StandardCompile, &Script::SameFactionConditionFunction, false, false },
    { "SameRace", "", FUNCTION_SAME_RACE, "", true, 0, 1, g_akParams_Actor, &Script::SameRace, &ScriptCompiler::StandardCompile, &Script::SameRaceConditionFunction, false, false },
    { "SameSex", "", FUNCTION_SAME_SEX, "", true, 0, 1, g_akParams_Actor, &Script::SameSex, &ScriptCompiler::StandardCompile, &Script::SameSexConditionFunction, false, false },
    { "GetDetected", "", FUNCTION_GET_DETECTED, "", true, 0, 1, g_akParams_Actor, &Script::GetDetected, &ScriptCompiler::StandardCompile, &Script::GetDetectedConditionFunction, false, false },
    { "GetDead", "", FUNCTION_GET_DEAD, "", true, 0, 0, 0, &Script::GetDead, &ScriptCompiler::StandardCompile, &Script::GetDeadConditionFunction, false, false },
    { "GetItemCount", "", FUNCTION_GET_ITEM_COUNT, "", true, 0, 1, g_akParams_InventoryObject, &Script::GetItemCount, &ScriptCompiler::StandardCompile, &Script::GetItemCountConditionFunction, false, false },
    { "GetGold", "", FUNCTION_GET_GOLD, "", true, 0, 0, 0, &Script::GetGold, &ScriptCompiler::StandardCompile, &Script::GetGoldConditionFunction, false, false },
    { "GetSleeping", "", FUNCTION_GET_SLEEPING, "", true, 0, 0, 0, &Script::GetSleeping, &ScriptCompiler::StandardCompile, &Script::GetSleepingConditionFunction, false, false },
    { "GetTalkedToPC", "", FUNCTION_GET_TALKED_TO_PC, "", true, 0, 0, 0, &Script::GetTalkedToPC, &ScriptCompiler::StandardCompile, &Script::GetTalkedToPCConditionFunction, false, false },
    { "Say", "", FUNCTION_SAY, "", true, 0, 5, g_akParams_Topic_OptInt_OptNpc_TwoOptInts, &Script::SayFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "SayTo", "", FUNCTION_SAY_TO, "", true, 0, 3, g_akParams_Actor_Topic_OptInt, &Script::SayToFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetScriptVariable", "", FUNCTION_GET_SCRIPT_VAR, "", false, 0, 2, g_akParams_Objectref_ScriptVar, 0, &ScriptCompiler::StandardCompile, &Script::GetScriptVariableConditionFunction, false, false },
    { "StartQuest", "", FUNCTION_START_QUEST, "", false, 0, 1, g_akParams_Quest, &Script::StartQuestFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopQuest", "", FUNCTION_STOP_QUEST, "", false, 0, 1, g_akParams_Quest, &Script::StopQuestFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetQuestRunning", "GetQR", FUNCTION_GET_QUEST_RUNNING, "", false, 0, 1, g_akParams_Quest, &Script::GetQuestRunning, &ScriptCompiler::StandardCompile, &Script::GetQuestRunningConditionFunction, false, false },
    { "SetStage", "", FUNCTION_SET_STAGE, "", false, 0, 2, g_akParams_Quest_Stage, &Script::SetStageFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetStage", "", FUNCTION_GET_STAGE, "", false, 0, 1, g_akParams_Quest, &Script::GetStage, &ScriptCompiler::StandardCompile, &Script::GetStageConditionFunction, false, false },
    { "GetStageDone", "", FUNCTION_GET_STAGE_DONE, "", false, 0, 2, g_akParams_Quest_Stage, &Script::GetStageDone, &ScriptCompiler::StandardCompile, &Script::GetStageDoneConditionFunction, false, false },
    { "GetFactionRankDifference", "", FUNCTION_GET_FACTION_RANK_DIFFERENCE, "", true, 0, 2, g_akParams_Faction_Actor, &Script::GetFactionRankDifference, &ScriptCompiler::StandardCompile, &Script::GetFactionRankDifferenceConditionFunction, false, false },
    { "GetAlarmed", "", FUNCTION_GET_ALARMED, "", true, 0, 0, 0, &Script::GetAlarmed, &ScriptCompiler::StandardCompile, &Script::GetAlarmedConditionFunction, false, false },
    { "IsRaining", "", FUNCTION_IS_RAINING, "", false, 0, 0, 0, &Script::GetIsRaining, &ScriptCompiler::StandardCompile, &Script::GetIsRainingConditionFunction, false, false },
    { "GetAttacked", "", FUNCTION_GET_ATTACKED, "", true, 0, 0, 0, &Script::GetAttacked, &ScriptCompiler::StandardCompile, &Script::GetAttackedConditionFunction, false, false },
    { "GetIsCreature", "", FUNCTION_GET_IS_CREATURE, "", true, 0, 0, 0, &Script::GetIsCreature, &ScriptCompiler::StandardCompile, &Script::GetIsCreatureConditionFunction, false, false },
    { "GetLockLevel", "", FUNCTION_GET_LOCK_LEVEL, "", true, 0, 0, 0, &Script::GetLockLevelFunction, &ScriptCompiler::StandardCompile, &Script::GetLockLevelConditionFunction, false, false },
    { "GetShouldAttack", "", FUNCTION_GET_SHOULD_ATTACK, "", true, 0, 1, g_akParams_Actor, &Script::GetShouldAttack, &ScriptCompiler::StandardCompile, &Script::GetShouldAttackConditionFunction, false, false },
    { "GetInCell", "", FUNCTION_GET_IN_CELL, "", true, 0, 1, g_akParams_Cell, &Script::GetInCell, &ScriptCompiler::StandardCompile, &Script::GetInCellConditionFunction, false, false },
    { "GetIsClass", "", FUNCTION_GET_IS_CLASS, "", true, 0, 1, g_akParams_Class, &Script::GetIsClass, &ScriptCompiler::StandardCompile, &Script::GetIsClassConditionFunction, true, false },
    { "GetIsRace", "", FUNCTION_GET_IS_RACE, "", true, 0, 1, g_akParams_Race, &Script::GetIsRace, &ScriptCompiler::StandardCompile, &Script::GetIsRaceConditionFunction, true, false },
    { "GetIsSex", "", FUNCTION_GET_IS_SEX, "", true, 0, 1, g_akParams_Sex, &Script::GetIsSex, &ScriptCompiler::StandardCompile, &Script::GetIsSexConditionFunction, true, false },
    { "GetInFaction", "", FUNCTION_GET_IN_FACTION, "", true, 0, 1, g_akParams_Faction, &Script::GetInFaction, &ScriptCompiler::StandardCompile, &Script::GetInFactionConditionFunction, true, false },
    { "GetIsID", "", FUNCTION_GET_IS_ID, "", true, 0, 1, g_akParams_Object, &Script::GetIsID, &ScriptCompiler::StandardCompile, &Script::GetIsIDConditionFunction, true, false },
    { "GetFactionRank", "", FUNCTION_GET_FACTION_RANK, "", true, 0, 1, g_akParams_Faction, &Script::GetFactionRank, &ScriptCompiler::StandardCompile, &Script::GetFactionRankConditionFunction, true, false },
    { "GetGlobalValue", "", FUNCTION_GET_GLOBAL_VALUE, "", false, 0, 1, g_akParams_Global, &Script::GetGlobalValue, &ScriptCompiler::StandardCompile, &Script::GetGlobalValueConditionFunction, false, false },
    { "IsSnowing", "", FUNCTION_IS_SNOWING, "", false, 0, 0, 0, &Script::GetIsSnowing, &ScriptCompiler::StandardCompile, &Script::GetIsSnowingConditionFunction, false, false },
    { "GetDisposition", "", FUNCTION_GET_DISPOSITION, "", true, 0, 1, g_akParams_Actor, &Script::GetDisposition, &ScriptCompiler::StandardCompile, &Script::GetDispositionConditionFunction, false, false },
    { "GetRandomPercent", "", FUNCTION_GET_RANDOMPERCENT, "", false, 0, 0, 0, &Script::GetRandomPercent, &ScriptCompiler::StandardCompile, &Script::GetRandomPercentConditionFunction, false, false },
    { "StreamMusic", "", FUNCTION_STREAM_MUSIC, "", false, 0, 1, g_akParams_Char, &Script::StreamMusicFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetQuestVariable", "", FUNCTION_GET_QUEST_VAR, "", false, 0, 2, g_akParams_Quest_ScriptVar, 0, &ScriptCompiler::StandardCompile, &Script::GetScriptVariableConditionFunction, false, false },
    { "GetLevel", "", FUNCTION_GET_LEVEL, "", true, 0, 0, 0, &Script::GetLevel, &ScriptCompiler::StandardCompile, &Script::GetLevelConditionFunction, false, false },
    { "GetArmorRating", "", FUNCTION_GET_ARMOR_RATING, "", true, 0, 0, 0, &Script::GetArmorRating, &ScriptCompiler::StandardCompile, &Script::GetArmorRatingConditionFunction, false, false },
    { "RemoveItem", "", FUNCTION_REMOVE_ITEM, "", true, 0, 2, g_akParams_InventoryObject_Int, &Script::RemoveItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModDisposition", "", FUNCTION_MOD_DISPOSITION, "", true, 0, 2, g_akParams_Actor_Int, &Script::ModDisposition, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetDeadCount", "", FUNCTION_GET_DEAD_COUNT, "", false, 0, 1, g_akParams_ActorBase, &Script::GetDeadCount, &ScriptCompiler::StandardCompile, &Script::GetDeadCountConditionFunction, false, false },
    { "ShowMap", "", FUNCTION_SHOW_MAP, "", false, 0, 2, g_akParams_MapMarker_OptInt, &Script::ShowMap, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StartConversation", "", FUNCTION_START_CONVERSATION, "Start a conversation [Bob.StartConversation Joe, SecretTopic]", true, 0, 2, g_akParams_Actor_OptTopic, &Script::StartConversation, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Drop", "", FUNCTION_DROP, "", true, 0, 2, g_akParams_InventoryObject_Int, &Script::DropItemFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "AddTopic", "", FUNCTION_ADD_TOPIC, "", false, 0, 1, g_akParams_Topic, &Script::AddTopicFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Message", "", FUNCTION_MESSAGE, "", false, 0, 1, g_akParams_Char, &Script::MessageFunction, &ScriptCompiler::MessageCompile, 0, false, false },
    { "SetAlert", "", FUNCTION_SET_ALERT, "", true, 0, 1, g_akParams_Int, &Script::SetAlertFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetIsAlerted", "", FUNCTION_GET_ALERT, "", true, 0, 0, 0, &Script::GetAlertFunction, &ScriptCompiler::StandardCompile, &Script::GetAlertConditionFunction, false, false },
    { "Look", "", FUNCTION_LOOK, "", true, 0, 1, g_akParams_Objectref, &Script::LookFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "StopLook", "", FUNCTION_STOP_LOOK, "", true, 0, 0, 0, &Script::StopLookFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "EvaluatePackage", "evp", FUNCTION_EVALUATE_PACKAGE, "", true, 0, 0, 0, &Script::EvaluatePackageFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Yield", "", FUNCTION_YIELD, "", true, 0, 0, 0, &Script::YieldFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "EnablePlayerControls", "", FUNCTION_ENABLE_PLAYER_CONTROLS, "", false, 0, 0, 0, &Script::EnablePlayerControlsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "DisablePlayerControls", "", FUNCTION_DISABLE_PLAYER_CONTROLS, "", false, 0, 0, 0, &Script::DisablePlayerControlsFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetPlayerControlsDisabled", "", FUNCTION_GET_PLAYER_CONTROLS_DISABLED, "", false, 0, 0, 0, &Script::GetPlayerControlsDisabledFunction, &ScriptCompiler::StandardCompile, &Script::GetPlayerControlsDisabledConditionFunction, false, false },
    { "GetHeadingAngle", "", FUNCTION_GET_HEADING_ANGLE, "", true, 0, 1, g_akParams_Objectref, &Script::GetHeadingAngleFunction, &ScriptCompiler::StandardCompile, &Script::GetHeadingAngleConditionFunction, false, false },
    { "PickIdle", "", FUNCTION_PICK_IDLE, "", true, 0, 0, 0, &Script::PickIdleFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsWeaponOut", "", FUNCTION_IS_WEAPON_OUT, "", true, 0, 0, 0, &Script::IsWeaponOutFunction, &ScriptCompiler::StandardCompile, &Script::IsWeaponOutConditionFunction, false, false },
    { "IsTorchOut", "", FUNCTION_IS_TORCH_OUT, "", true, 0, 0, 0, &Script::IsTorchOutFunction, &ScriptCompiler::StandardCompile, &Script::IsTorchOutConditionFunction, false, false },
    { "IsShieldOut", "", FUNCTION_IS_SHIELD_OUT, "", true, 0, 0, 0, &Script::IsShieldOutFunction, &ScriptCompiler::StandardCompile, &Script::IsShieldOutConditionFunction, false, false },
    { "IsYielding", "", FUNCTION_IS_YIELDING, "", true, 0, 0, 0, &Script::IsYieldingFunction, &ScriptCompiler::StandardCompile, &Script::IsYieldingConditionFunction, false, false },
    { "IsActionRef", "", FUNCTION_IS_ACTION_REF, "", true, 0, 1, g_akParams_Objectref, &Script::IsActionRefFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsFacingUp", "", FUNCTION_IS_FACING_UP, "", true, 0, 0, 0, &Script::IsFacingUpFunction, &ScriptCompiler::StandardCompile, &Script::IsFacingUpConditionFunction, false, false },
    { "GetKnockedState", "", FUNCTION_GET_KNOCKED_STATE, "", true, 0, 0, 0, &Script::GetKnockedStateFunction, &ScriptCompiler::StandardCompile, &Script::GetKnockedStateConditionFunction, false, false },
    { "GetWeaponAnimType", "", FUNCTION_GET_WEAPON_ANIM_TYPE, "", true, 0, 0, 0, &Script::GetWeaponAnimTypeFunction, &ScriptCompiler::StandardCompile, &Script::GetWeaponAnimTypeConditionFunction, false, false },
    { "GetWeaponSkillType", "", FUNCTION_GET_WEAPON_SKILL_TYPE, "", true, 0, 0, 0, &Script::GetWeaponSkillTypeFunction, &ScriptCompiler::StandardCompile, &Script::GetWeaponSkillTypeConditionFunction, false, false },
    { "GetCurrentAIPackage", "", FUNCTION_GET_CURRENT_AI_PACKAGE, "", true, 0, 0, 0, &Script::GetCurrentAIPackageFunction, &ScriptCompiler::StandardCompile, &Script::GetCurrentAIPackageConditionFunction, false, false },
    { "IsWaiting", "", FUNCTION_IS_WAITING, "", true, 0, 0, 0, &Script::IsWaitingFunction, &ScriptCompiler::StandardCompile, &Script::IsWaitingConditionFunction, false, false },
    { "IsIdlePlaying", "", FUNCTION_IS_IDLE_PLAYING, "", true, 0, 0, 0, &Script::IsIdlePlayingFunction, &ScriptCompiler::StandardCompile, &Script::IsIdlePlayingConditionFunction, false, false },
    { "CompleteQuest", "", FUNCTION_COMPLETE_QUEST, "", false, 0, 1, g_akParams_Quest, &Script::CompleteQuestFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "Lock", "", FUNCTION_LOCK, "", true, 0, 2, g_akParams_TwoOptInts, &Script::LockFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "UnLock", "", FUNCTION_UNLOCK, "", true, 0, 1, g_akParams_OptInt, &Script::UnlockFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCrimeGold", "", FUNCTION_GET_CRIME_GOLD, "", true, 0, 0, 0, &Script::GetCrimeGold, &ScriptCompiler::StandardCompile, &Script::GetCrimeGoldConditionFunction, false, false },
    { "SetCrimeGold", "", FUNCTION_SET_CRIME_GOLD, "", true, 0, 1, g_akParams_Int, &Script::SetCrimeGold, &ScriptCompiler::StandardCompile, 0, false, false },
    { "ModCrimeGold", "", FUNCTION_MOD_CRIME_GOLD, "", true, 0, 1, g_akParams_Int, &Script::ModCrimeGold, &ScriptCompiler::StandardCompile, 0, false, false },
    { "GetCrimeKnown", "", FUNCTION_GET_CRIME_KNOWN, "", true, 0, 3, g_akParams_CrimeType_TwoActors, &Script::GetCrimeKnownFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PositionWorld", "PosWorld", FUNCTION_POSITION_WORLD, "", true, 0, 5, g_akParams_FourFloats_World, &Script::PositionWorldFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "PositionCell", "PosCell", FUNCTION_POSITION_CELL, "", true, 0, 5, g_akParams_FourFloats_Cell, &Script::PositionCellFunction, &ScriptCompiler::StandardCompile, 0, false, true },
    { "GetCrime", "", FUNCTION_GET_CRIME, "", true, 0, 2, g_akParams_Actor_OptCrimeType, &Script::GetCrimeFunction, &ScriptCompiler::StandardCompile, &Script::GetCrimeConditionFunction, false, false },
    { "PayFine", "", FUNCTION_PAY_FINE, "", true, 0, 0, 0, &Script::PayFine, &ScriptCompiler::StandardCompile, 0, false, false },
    { "PayFineThief", "", FUNCTION_PAY_FINE_THIEF, "", true, 0, 0, 0, &Script::PayFineThiefFunction, &ScriptCompiler::StandardCompile, 0, false, false },
    { "IsGuard", "", FUNCTION_IS_GUARD, "", true, 0, 0, 0, &Script::IsGuard, &ScriptCompiler::StandardCompile, &Script::IsGuardConditionFunction, true, false },
    { "GoToJail", "", FUNCTION_GO_TO_JAIL, "", true, 0, 0, 0, &Script::GoToJail, &ScriptCompiler::StandardCompile, 0, false, false },
    { "CanPayCrimeGold", "", FUNCTION_GET_CAN_PAY_CRIME_GOLD, "", true, 0, 0, 0, &Script::GetCanPayCrimeGold, &ScriptCompiler::StandardCompile, &Script::CanPayCrimeGoldConditionFunction, false, false },
    { "GetFatiguePercentage", "GetFatigue", FUNCTION_GET_FATIGUE_PERCENT, "", true, 0, 0, 0, &Script::GetFatiguePercentageFunction, &ScriptCompiler::StandardCompile, &Script::GetFatiguePercentageConditionFunction, false, false },
    { "GetPCIsClass", "", FUNCTION_GET_PC_IS_CLASS, "", false, 0, 1, g_akParams_Class, &Script::GetPCIsClass, &ScriptCompiler::StandardCompile, &Script::GetPCIsClassConditionFunction, false, false },
    { "GetPCIsRace", "", FUNCTION_GET_PC_IS_RACE, "", false, 0, 1, g_akParams_Race, &Script::GetPCIsRace, &ScriptCompiler::StandardCompile, &Script::GetPCIsRaceConditionFunction, false, false },
    { "GetPCIsSex", "", FUNCTION_GET_PC_IS_SEX, "", false, 0, 1, g_akParams_Sex, &Script::GetPCIsSex, &ScriptCompiler::StandardCompile, &Script::GetPCIsSexConditionFunction, false, false },
    { "GetPCInFaction", "", FUNCTION_GET_PC_IN_FACTION, "", false, 0, 1, g_akParams_Faction, &Script::GetPCInFaction, &ScriptCompiler::StandardCompile, &Script::GetPCInFactionConditionFunction, false, false },
    { "SameFactionAsPC", "", FUNCTION_SAME_FACTION_PC, "", true, 0, 0, 0, &Script::SameFactionAsPC, &ScriptCompiler::StandardCompile, &Script::SameFactionAsPCConditionFunction, false, false },
    { "SameRaceAsPC", "", FUNCTION_SAME_RACE_PC, "", true, 0, 0, 0, &Script::SameRaceAsPC, &ScriptCompiler::StandardCompile, &Script::SameRaceAsPCConditionFunction, false, false },
    { "SameSexAsPC", "", FUNCTION_SAME_SEX_PC, "", true, 0, 0, 0, &Script::SameSexAsPC, &ScriptCompiler::StandardCompile, &Script::SameSexAsPCConditionFunction, false, false },
    { "GetIsReference", "", FUNCTION_GET_IS_REF, "", true, 0, 1, g_akParams_Objectref, &Script::GetIsRef, &ScriptCompiler::StandardCompile, &Script::GetIsRefConditionFunction, true, false },
    { "SetFactionRank", "", FUNCTION_SET_FACTION_RANK, "", true, 0, 2, g_akParams_Faction_Int, &Script::SetFactionRank, &ScriptCompiler::StandardCompile, 0, false, false },
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005021E0 XB1.2.1 0x82251438 PC1.2 0x00502330 PC1.1 0x004F9F50 PC1.0 0x004FA440 XB1.0 ?.
bool Script::DispelAllSpellsFunction(SCRIPT_FUNCTION_ARGS)
{
    if (apRefObject)
    {
        Actor* pact = dynamic_cast<Actor*>(apRefObject);
        if (pact)
#if OBLIVION_VERSION < OBLIVION_1_1_425
            pact->DispelAllSpells();
#else
            pact->DispelAllSpells(false);
#endif
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Atmosphere::UpdateFogDistance(bool abUpdate)
{
    bUpdateFogDistance = abUpdate;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSFaceGenManager::SetUseEmotions(bool abVal)
{
    bEmotions = abVal;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void MagicSystem::SetShowMagicStats(bool a)
{
    bShowMagicStats = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetCanFastTravel(bool a)
{
    bCanFastTravel = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESActorBaseData::SetEssential(bool abSet)
{
    SetFlag(0x2, abSet);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82263D58 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESActorBaseData::SetMatchesPCLevel(bool abSet)
{
    SetFlag(0x80, abSet);
    AddChange(0x10);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESFaction::SetPCExpelled(bool abSet)
{
    if (abSet) data.cFlags |= 0x8;
    else data.cFlags &= ~0x8;
    AddChange(4);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESFaction::SetPCSubmitAuthority(bool abSet)
{
    if (abSet) data.cFlags |= 0x80;
    else data.cFlags &= ~0x80;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESTopic::GetShowConversationStats()
{
    return bShowConversationStats;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESTopic::SetShowConversationStats(bool a)
{
    bShowConversationStats = a;
}

