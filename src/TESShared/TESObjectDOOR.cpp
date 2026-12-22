// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectDOOR.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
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
#include "Oblivion/AI/BSPlayerDistanceCheckController.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Misc/calendar.h"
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
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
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
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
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
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESKey.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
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
#include "Oblivion/Pathfinding/PathAvoider.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESObjectDOOR::IsAutomaticDoor()
{
    return (cFlags & 2) != 0;
}


// INIT PC1.2.1 0x009E2890 XB1.2.1 ? PC1.2 0x009E25B0 PC1.1 0x009ABDA0 PC1.0 0x009A1980 XB1.0 ?.
// DEST PC1.2.1 0x00A1B710 XB1.2.1 ? PC1.2 0x00A1B430 PC1.1 0x009F1BE0 PC1.0 0x009E0560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B24 XB1.2.1 ? PC1.2 0x00B35B24 PC1.1 0x00AF2B88 PC1.0 0x00ADACA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fRandomDoorDistance("fRandomDoorDistance", 1.5e+02f);
// INIT PC1.2.1 0x009E28C0 XB1.2.1 ? PC1.2 0x009E25E0 PC1.1 0x009ABDC0 PC1.0 0x009A19A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B720 XB1.2.1 ? PC1.2 0x00A1B440 PC1.1 0x009F1BF0 PC1.0 0x009E0570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B2C XB1.2.1 ? PC1.2 0x00B35B2C PC1.1 0x00AF2B70 PC1.0 0x00ADAC90 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fAutoDoorActivateDistance("fAutoDoorActivateDistance", 3e+02f);
// INIT PC1.2.1 0x009E28F0 XB1.2.1 ? PC1.2 0x009E2610 PC1.1 0x009ABDE0 PC1.0 0x009A19C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B730 XB1.2.1 ? PC1.2 0x00A1B450 PC1.1 0x009F1C00 PC1.0 0x009E0580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35B34 XB1.2.1 ? PC1.2 0x00B35B34 PC1.1 0x00AF2B68 PC1.0 0x00ADAC88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sRandomDoorTeleportFailureMessage("sRandomDoorTeleportFailureMessage", "This door leads nowhere.");

// GLOBAL PC1.2.1 0x00B35B2C XB1.2.1 ? PC1.2 0x00B35B2C PC1.1 0x00AF2B70 PC1.0 0x00ADAC90 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAutoDoorActivateDistance;

// FUNCTION PC1.2.1 0x004B8620 XB1.2.1 0x821E97F0 PC1.2 0x004B8390 PC1.1 0x004AF970 PC1.0 0x004AFAE0 XB1.0 ?.
TESObjectDOOR::~TESObjectDOOR()
{
    ClearData();
}

// FUNCTION PC1.2.1 0x004B8610 XB1.2.1 0x821ECB00 PC1.2 0x004B8380 PC1.1 0x004AFA10 PC1.0 0x004AFB80 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B8A40 XB1.2.1 ? PC1.2 0x004B87B0 PC1.1 0x004AFE10 PC1.0 0x004AFF80 XB1.0 ?.

// Makes the player's nearby door the reference of the target.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B76A0 XB1.2.1 0x821EB698 PC1.2 0x004B7430 PC1.1 0x004AE620 PC1.0 0x004AE7B0 XB1.0 ?.
void TESObjectDOOR::AutoDoorCallback(NiAVObject* apDoor3D)
{
    TESObjectREFR* pdoorref = TESObjectREFR::FindReferenceFor3D(apDoor3D);
    if (pdoorref && pdoorref->GetObjectReference()->GetFormType() == DOOR_ID && !pdoorref->GetDestroyed())
    {
        HighProcess* pprocess = dynamic_cast<HighProcess*>(pPlayer->GetCurrentAIProcess());
        if (pprocess && pprocess->GetFadeState() != BaseProcess::FADE_TELEPORT_OUT)
            pPlayer->SetForceActivateRef(pdoorref);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6CD0 XB1.2.1 0x821E98B8 PC1.2 0x004B6A40 PC1.1 0x004AE210 PC1.0 0x004AE3A0 XB1.0 ?.
void TESObjectDOOR::InitializeData()
{
    pOpenSound = 0;
    pCloseSound = 0;
    pLoopSound = 0;
    cFlags = 0;
    TESForm::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B7A20 XB1.2.1 0x821E98D0 PC1.2 0x004B77B0 PC1.1 0x004AF570 PC1.0 0x004AF6E0 XB1.0 ?.
void TESObjectDOOR::ClearData()
{
    // ClearRandomTeleportList expanded in place.
    RandomTeleports.RemoveAll();
    TESForm::ClearData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B6DB0 XB1.2.1 0x821E9908 PC1.2 0x004B6B40 PC1.1 0x004AE770 PC1.0 0x004AE900 XB1.0 ?.
void TESObjectDOOR::InitItem()
{
    if (!GetInitialized())
    {
        TESScriptableForm::InitItem(this);
        BSSimpleList<TESForm*>* plastlist = 0;
        BSSimpleList<TESForm*>* plist = &RandomTeleports;
        while (plist)
        {
            if (plist->IsEmpty())
                break;
            UInt32 tempint = (UInt32)(uintptr_t)plist->m_item;
            AddCompileIndex(tempint, GetFile(-1));
            TESForm* pform = TESForm::GetFormByNumericID(tempint);
            if (pform)
            {
                plist->m_item = pform;
                plastlist = plist;
                plist = plist->m_pkNext;
            }
            else
            {
                Warning("Could not find RandomTeleport (%08X) for Door '%s' (%08X).",
                             tempint, GetFormEditorID(), GetFormID());
                if (plastlist)
                {
                    plastlist->Remove((TESForm*)(uintptr_t)tempint);
                    plist = plastlist->m_pkNext;
                }
                else
                    plist->RemoveHead();
            }
        }
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B6EA0 XB1.2.1 0x821E9A48 PC1.2 0x004B6C30 PC1.1 0x004AE860 PC1.0 0x004AE9F0 XB1.0 ?.
bool TESObjectDOOR::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != DOOR_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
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
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANA':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
#if OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 reads the raw form ID
                AddCompileIndex(itempint, apFile);
#endif
                pCloseSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
            }
            break;
        case 'MANB':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
#if OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 reads the raw form ID
                AddCompileIndex(itempint, apFile);
#endif
                pLoopSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
            }
            break;
        case 'MANF':
            apFile->GetChunkData(&cFlags, 1);
            break;
        case 'MANS':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
#if OBLIVION_VERSION >= OBLIVION_1_1_425  // 1.0 reads the raw form ID
                AddCompileIndex(itempint, apFile);
#endif
                pOpenSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
            }
            break;
        case 'MANT':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                RandomTeleports.AddHead((TESForm*)(uintptr_t)tempint);
            }
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B7120 XB1.2.1 0x821E9DC0 PC1.2 0x004B6EB0 PC1.1 0x004AEAD0 PC1.0 0x004AEC40 XB1.0 ?.
void TESObjectDOOR::Save()
{
    UInt32 itempint;
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESScriptableForm::Save();
    if (pOpenSound)
    {
        itempint = this->pOpenSound->GetFormID();
        AddChunk(SNAM_ID, &itempint, 4);
    }
    if (pCloseSound)
    {
        itempint = this->pCloseSound->GetFormID();
        AddChunk(ANAM_ID, &itempint, 4);
    }
    if (pLoopSound)
    {
        itempint = this->pLoopSound->GetFormID();
        AddChunk(BNAM_ID, &itempint, 4);
    }
    AddChunk(FNAM_ID, &cFlags, 1);
    for (BSSimpleList<TESForm*>* plist = &RandomTeleports; plist && (!plist->IsEmpty()); plist = plist->m_pkNext)
    {
        itempint = plist->m_item->GetFormID();
        AddChunk(TNAM_ID, &itempint, 4);
    }
    CloseForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B7A60 XB1.2.1 0x821E9F48 PC1.2 0x004B77F0 PC1.1 0x004AF590 PC1.0 0x004AF700 XB1.0 ?.
void TESObjectDOOR::Copy(TESForm* apCopy)
{
    TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(apCopy);
    if (!pdoor)
        return;
    ClearRandomTeleportList();
    BSSimpleList<TESForm*>* plist = &RandomTeleports;
    for (BSSimpleList<TESForm*>* pcopylist = &pdoor->RandomTeleports; pcopylist && (!pcopylist->IsEmpty()); pcopylist = pcopylist->m_pkNext)
    {
        TESForm* teleport = pcopylist->m_item;
        if (teleport)
        {
            BSSimpleList<TESForm*>* last = plist;
            while (last->m_pkNext)
                last = last->m_pkNext;
            if (last->m_item)
                last->m_pkNext = new BSSimpleList<TESForm*>(teleport);
            else
                last->m_item = teleport;
        }
        if (plist->GetNext())
            plist = plist->m_pkNext;
    }
    cFlags = pdoor->cFlags;
    pOpenSound = pdoor->pOpenSound;
    pCloseSound = pdoor->pCloseSound;
    pLoopSound = pdoor->pLoopSound;
    CopyAllComponents(apCopy);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B7210 XB1.2.1 0x821EA0A8 PC1.2 0x004B6FA0 PC1.1 0x004AEBC0 PC1.0 0x004AED30 XB1.0 ?.
bool TESObjectDOOR::Compare(TESForm* apCompare)
{
    TESObjectDOOR* pcomp = dynamic_cast<TESObjectDOOR*>(apCompare);
    if (!pcomp)
        return true;
    if (CompareAllComponents(pcomp))
        return true;
    if (pOpenSound != pcomp->pOpenSound)
        return true;
    if (pCloseSound != pcomp->pCloseSound)
        return true;
    if (pLoopSound != pcomp->pLoopSound)
        return true;
    if (cFlags != pcomp->cFlags)
        return true;
    BSSimpleList<TESForm*>* teleports = &RandomTeleports;
    BSSimpleList<TESForm*>* pcomplist = &pcomp->RandomTeleports;
#if OBLIVION_VERSION < OBLIVION_1_1_425  // 1.0: no count local, the other list is counted first
    if (teleports->CountItems() != pcomplist->CountItems())
        return true;
#else
    UInt32 count = teleports->CountItems();
    if (count != pcomplist->CountItems())
        return true;
#endif
    for (; pcomplist; pcomplist = pcomplist->m_pkNext)
    {
        if (!pcomplist->m_pkNext && !pcomplist->m_item)
            break;
        if (!teleports->IsInList(pcomplist->m_item))
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6CF0 XB1.2.1 ? PC1.2 0x004B6A60 PC1.1 0x004AE230 PC1.0 0x004AE3C0 XB1.0 ?.
bool TESObjectDOOR::IsOblivionGate()
{
    return (cFlags & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6D00 XB1.2.1 ? PC1.2 0x004B6A70 PC1.1 0x004AE240 PC1.0 0x004AE3D0 XB1.0 ?.
bool TESObjectDOOR::IsHidden()
{
    return ((cFlags >> 2) & 1) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B7F70 XB1.2.1 0x821EB9E0 PC1.2 0x004B7D00 PC1.1 0x004AEE00 PC1.0 0x004AEF70 XB1.0 ?.
NiAVObject* TESObjectDOOR::Clone3D(TESObjectREFR* apRequester)
{
    NiNode* p3D = (NiNode*)TESBoundObject::Clone3D(apRequester);
    if (p3D)
    {
        NiTimeController* pcon = p3D->GetController(&BSPlayerDistanceCheckController::ms_RTTI);
        if (IsAutomaticDoor() && !(apRequester && apRequester->GetDestroyed()))
        {
            if (!pcon)
            {
                BSPlayerDistanceCheckController* pcontrol = new BSPlayerDistanceCheckController;
                pcontrol->SetCheckDistance(fAutoDoorActivateDistance.uValue.f);
                pcontrol->SetCallback(TESObjectDOOR::AutoDoorCallback);
                pcontrol->SetTarget(p3D);
            }
            BSXFlags* pextra = (BSXFlags*)p3D->GetExtraData(BSXFlags::pTag);
            if (!pextra)
            {
                pextra = new BSXFlags;
                p3D->AddExtraData(BSXFlags::pTag, pextra);
            }
            pextra->SetFlags(BSXFlags::ANIMATED, true);
        }
        else if (pcon)
        {
            p3D->RemoveController(pcon);
        }
    }
    return p3D;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B78E0 XB1.2.1 ? PC1.2 0x004B7670 PC1.1 0x004AF0E0 PC1.0 0x004AF250 XB1.0 ?.
bool TESObjectDOOR::IsRandomDoor()
{
    if (!RandomTeleports.IsEmpty())
        return true;
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004B7930 XB1.2.1 0x821EBE18 PC1.2 0x004B76C0 PC1.1 0x004AE6C0 PC1.0 0x004AE850 XB1.0 ?.
bool TESObjectDOOR::CanBeRandomTeleport(TESForm* apForm)
{
    bool result = false;
    if (apForm)
    {
        ENUM_FORM_ID type = apForm->GetFormType();
        switch (type)
        {
        case CELL_ID:
        {
            TESObjectCELL* pCell = dynamic_cast<TESObjectCELL*>(apForm);
            if (pCell && pCell->GetInterior())
                result = true;
            break;
        }
        case WRLD_ID:
            result = true;
            break;
        }
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B80A0 XB1.2.1 ? PC1.2 0x004B7E30 PC1.1 0x004AF100 PC1.0 0x004AF270 XB1.0 ?.
bool TESObjectDOOR::RandomlyTeleportsTo(TESForm* apSpace)
{
    bool result = false;
    if (apSpace && CanBeRandomTeleport(apSpace))
    {
        for (BSSimpleList<TESForm*>* node = &RandomTeleports; node; node = node->m_pkNext)
        {
            if (node->m_item == apSpace)
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B7900 XB1.2.1 ? PC1.2 0x004B7690 PC1.1 - PC1.0 - XB1.0 ?.
void TESObjectDOOR::ClearRandomTeleportList()
{
    while (RandomTeleports.m_pkNext)
    {
        BSSimpleList<TESForm*>* next = this->RandomTeleports.m_pkNext->m_pkNext;
        delete RandomTeleports.m_pkNext;
        RandomTeleports.m_pkNext = next;
    }
    RandomTeleports.m_item = 0;
}

template <class T> class SettingT;
class GameSettingCollection;
// GLOBAL PC1.2.1 0x00B386A0 XB1.2.1 ? PC1.2 0x00B386A0 PC1.1 0x00AF8278 PC1.0 0x00ADF940 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOpenWithKey;
// GLOBAL PC1.2.1 0x00B38698 XB1.2.1 ? PC1.2 0x00B38698 PC1.1 0x00AF86A8 PC1.0 0x00ADF750 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoLockPickKey;
// GLOBAL PC1.2.1 0x00B36768 XB1.2.1 ? PC1.2 0x00B36768 PC1.1 0x00AF5C64 PC1.0 0x00ADCF30 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iCrimeGoldJailBreak;
// Door waiting for the unlock message box.
// GLOBAL PC1.2.1 0x00B35B20 XB1.2.1 ? PC1.2 0x00B35B20 PC1.1 0x00AF2B3C PC1.0 0x00ADAC5C XB1.0 ?. Name src: OR PDB
static TESObjectREFR* pstaticdoor;


// FUNCTION PC1.2.1 0x004B8550 XB1.2.1 0x821E9720 PC1.2 0x004B82C0 PC1.1 0x004AFD60 PC1.0 0x004AFED0 XB1.0 ?.
TESObjectDOOR::TESObjectDOOR()
{
    SetFormType(DOOR_ID);
    pOpenSound = 0;
    pCloseSound = 0;
    pLoopSound = 0;
    cFlags = 0;
    TESForm::InitializeData();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B8A60 XB1.2.1 0x821EA250 PC1.2 0x004B87D0 PC1.1 0x004AFE30 PC1.0 0x004AFFA0 XB1.0 ?.
bool TESObjectDOOR::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                             bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount)
{
    if (!apItemActivated || apItemActivated->GetDestroyed())
        return false;
    DoorTeleportData* pTel = apItemActivated->GetTeleport();
    REFR_LOCK* pLock = apItemActivated->GetLock();
    if ((pTel || pLock) && apActionRef && apActionRef->IsActor() && ((Actor*)apActionRef)->GetHorse())
        return false;
    if (!pTel && IsRandomDoor())
    {
        TESObjectREFR* pteldoor = FindRandomTeleportTarget(apItemActivated, apActionRef);
        if (!pteldoor)
        {
            Interface::ShowText(sRandomDoorTeleportFailureMessage.uValue.str, 0, 0, -1.0f);
            return false;
        }
        TESObjectDOOR::LinkRandomTeleportDoors(apItemActivated, pteldoor);
        pTel = apItemActivated->GetTeleport();
        if (!pTel)
            return false;
    }
    Actor* pActionActor = dynamic_cast<Actor*>(apActionRef);
    BaseProcess* pprocess = pActionActor ? pActionActor->GetCurrentAIProcess() : 0;
    if (pActionActor)
    {
        if (!PathAvoider::GetActorUsesSmartAvoidance(pActionActor))
            return false;
        if (pActionActor->GetCurrentAIProcess()->GetCurrentFurniture() && pActionActor->GetSitSleepState())
            return false;
        if (pActionActor == pPlayer)
            pPlayer->iCombatPersue = 0;
        bool bignorelock = false;
        bool unlocked;
        bool bChecked = false;
        DoorTeleportData* destTeleport = apItemActivated->GetTeleport();
        TESObjectCELL* ptelcell = 0;
        REFR_LOCK* curLock = apItemActivated->GetLock();
        if (!curLock)
            unlocked = true;
        else
        {
            if (destTeleport)
            {
                ptelcell = destTeleport->GetTeleportCell();
                if (pActionActor != pPlayer && pActionActor->GetParentCell() && pActionActor->GetParentCell()->GetOwner()
                    && pActionActor->GetParentCell()->IsActorCellOwner(pActionActor))
                {
                    if (!ptelcell || !ptelcell->GetOwner() || ptelcell->IsActorCellOwner(pActionActor))
                        bignorelock = true;
                    bChecked = true;
                }
            }
            if (!bChecked)
            {
                if (apItemActivated->IsAnOwner(pActionActor, true))
                {
                    PACKAGE_OBJECT_TYPE eUseItem;
                    bignorelock = pActionActor != pPlayer || !curLock->pKey
                        || !pPlayer->HasObjects(curLock->pKey, POTYPE_NONE, 1, 0, eUseItem);
                }
                else if (pActionActor->IsActoraGuard() && pActionActor->IsAlarmed())
                    bignorelock = true;
                else if (pActionActor == pPlayer && pPlayer->IsTresPassing())
                {
                    if (destTeleport && curLock->cBaseLevel != 100
                        && (!ptelcell || !ptelcell->GetInterior() || ptelcell->GetPublic()))
                        bignorelock = true;
                }
                else if (pActionActor->IsFollowing() && pActionActor->GetCurrentAIProcess()->GetTarget() == pPlayer && pActionActor->IsTresPassing())
                    bignorelock = true;
            }
            unlocked = bignorelock;
        }
        if (pLock && pLock->IsLocked() && !unlocked)
        {
            PACKAGE_OBJECT_TYPE eUseItem;
            bool blockpick = pActionActor->HasObjects((TESBoundObject*)pLockpick, POTYPE_NONE, 1, 0, eUseItem);
            if (!blockpick)
                blockpick = pActionActor->HasObjects((TESBoundObject*)pSkeletonKey, POTYPE_NONE, 1, 0, eUseItem);
            bool bPick = false;
            if (pLock->pKey)
            {
                if (pstaticdoor || pActionActor->HasObjects(pLock->pKey, POTYPE_NONE, 1, 0, eUseItem))
                {
                    if (pActionActor == pPlayer && !pstaticdoor)
                    {
                        pstaticdoor = apItemActivated;
                        ExtraLock* pextralock = apItemActivated->GetExtraLock();
                        if (pextralock)
                        {
                            pextralock->UnLockDoor();
                            apItemActivated->AddLockChange();
                        }
                        char message[264];
                        sprintf(message, "%s%s.", sOpenWithKey.uValue.str, ((TESKey*)pLock->pKey)->GetFullName());
                        Interface::CreateMessageMenu(message, TESObjectDOOR::MessageActivateDoor, 1, sOk.uValue.str, (const char*)0);
                        return false;
                    }
                }
                else
                {
                    if (!blockpick)
                    {
                        if (pActionActor != pPlayer)
                            return false;
                        if (pLock->GetLevel() >= 100)
                            Interface::ShowText(sImpossibleLock.uValue.str, 0, 1, 2.0f);
                        else
                            Interface::ShowText(sNoLockPickKey.uValue.str, 0, 1, 2.0f);
                        return false;
                    }
                    if (pActionActor == pPlayer)
                    {
                        ExtraLock* pextralock = apItemActivated->GetExtraLock();
                        if (pextralock && pextralock->pLock->GetLevel() >= 100)
                        {
                            Interface::ShowText(sImpossibleLock.uValue.str, 0, 1, 2.0f);
                            return false;
                        }
                        Interface::CreateLockPickMenu(apItemActivated);
                        return false;
                    }
                    bPick = true;
                }
            }
            else
            {
                if (!blockpick)
                {
                    if (pActionActor == pPlayer)
                    {
                        if (pLock->GetLevel() >= 100)
                            Interface::ShowNotify(sImpossibleLock.uValue.str, -1.0f, 0, 0);
                        else
                            Interface::ShowNotify(sNoLockPick.uValue.str, -1.0f, 0, 0);
                    }
                    AudioManager* pAudioManager = appMain->GetAudioManager();
                    if (!pAudioManager)
                        return false;
                    TESGameSoundHandle* pSoundHandle;
                    if (pActionActor == pPlayer)
                        pSoundHandle = pAudioManager->GetSoundHandleByEditorName("DRSLocked", 0x121, true);
                    else
                    {
                        if (pActionActor->GetCurrentProccesType())
                            return false;
                        pSoundHandle = pAudioManager->GetSoundHandleByEditorName("DRSLocked", 0x102, true);
                    }
                    if (!pSoundHandle)
                        return false;
                    if (pActionActor != pPlayer)
                    {
                        NiPoint3 loc = apItemActivated->GetLocationOnReference();
                        pSoundHandle->SetPosition(loc.x, loc.y, loc.z);
                    }
                    pSoundHandle->Play(false);
                    delete pSoundHandle;
                    return false;
                }
                if (pActionActor == pPlayer)
                {
                    ExtraLock* pextralock = apItemActivated->GetExtraLock();
                    if (pextralock && pextralock->pLock->GetLevel() >= 100)
                    {
                        Interface::ShowText(sImpossibleLock.uValue.str, 0, 1, 2.0f);
                        InterfaceManager::PlayMenuSound(MENU_SOUND_DOOR_LOCKED);
                        return false;
                    }
                    Interface::CreateLockPickMenu(apItemActivated);
                    return false;
                }
                bPick = true;
            }
            if (bPick)
            {
                Animation* panim = pActionActor->GetAnimation();
                if (panim)
                    panim->SpecialIdleFree(1, 0);
                TESIdleManager::SetUsedItem((TESObject*)pLockpick);
                TESIdleManager::SetUsedItemActivate(true);
                TESIdleManager::SetUsedItemLevel(1);
                pprocess->SetupSpecialIdle(pActionActor);
                TESIdleManager::SetUsedItem(0);
                TESIdleManager::SetUsedItemActivate(false);
                TESIdleManager::SetUsedItemLevel(-1);
                ExtraLock* pextralock = apItemActivated->GetExtraLock();
                if (pextralock)
                {
                    pextralock->UnLockDoor();
                    apItemActivated->AddLockChange();
                }
            }
        }
    }
    if (pActionActor == pPlayer && pPlayer->GetisInJail())
    {
        if (pTel)
        {
            pPlayer->idaysinprison = 0;
            pPlayer->SetEscaped(false);
            pPlayer->bShowQuestItemsInInventory = false;
        }
        else
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 && !defined(XENON)  // Shivering Isles (1.2)
        if (!pPlayer->bInSEWorld)
#endif
        {
            pPlayer->SetEscaped(true);
            pPlayer->ModCrimeGold(iCrimeGoldJailBreak.uValue.i);
        }
    }
    if (pTel && pActionActor)
    {
        if (!pPlayer->IsSleepingorResting() && !pprocess->GetProcessLevel() && pprocess->GetFadeState() != BaseProcess::FADE_TELEPORT_OUT)
        {
            if (pOpenSound && apItemActivated->Get3D() && appMain->GetAudioManager())
            {
                TESGameSoundHandle* pSoundHandle;
                if (pActionActor == pPlayer)
                    pSoundHandle = appMain->GetAudioManager()->GetSoundHandle(this->pOpenSound->GetFormID(), 0x121, 0);
                else
                    pSoundHandle = appMain->GetAudioManager()->GetSoundHandle(this->pOpenSound->GetFormID(), 0x102, 0);
                if (pSoundHandle)
                {
                    if (pActionActor != pPlayer)
                    {
                        NiPoint3 loc = apItemActivated->GetLocationOnReference();
                        pSoundHandle->SetPosition(loc.x, loc.y, loc.z);
                    }
                    pSoundHandle->Play(false);
                    delete pSoundHandle;
                }
            }
            static_cast<HighProcess*>(pprocess)->FadeOut(pActionActor, apItemActivated, 1);
            return false;
        }
        if (pprocess->GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH)
            ((MiddleHighProcess*)pprocess)->fTorchEvalTimer = 0.0f;
        TESObjectCELL* ptelcell = pTel->GetTeleportCell();
        TESWorldSpace* ptelworld = pTel->GetTeleportWorldSpace();
        if (cFlags & 1)
        {
            if (!pActionActor->GetOblivionEntryGate())
                pActionActor->SetOblivionEntryPoint(apItemActivated);
            else if (pActionActor->GetOblivionEntryGate() != apItemActivated)
                pActionActor->SetOblivionEntryPoint(0);
        }
        pActionActor->GetCurrentAIProcess()->SetDoor(apItemActivated);
        if (pActionActor == pPlayer)
        {
            pPlayer->pLastDoorActivated = apItemActivated;
            pPlayer->btransporting = true;
            pPlayer->HaveFollowersRecheckPackages();
            HandlePlayerTeleport(apItemActivated);
            pPlayer->btransporting = false;
            return true;
        }
        apActionRef->SetLocationOnReference(pTel->GetTeleportPosition());
        float angle;
        if (ptelcell && tes->IsCellLoaded(ptelcell, false))
        {
            apActionRef->SetAngleOnReferenceZ(pTel->GetTeleportRotation().z);
            angle = 0.0f;
        }
        else
            angle = 3.4028234663852886e+38f;
        apActionRef->SetAngleOnReferenceX(angle);
        Actor* pac = dynamic_cast<Actor*>(apActionRef);
        if (pac)
            pac->SetForceUpdateQuest(0);
        TESObjectREFR::MoveRefToNewSpace(apActionRef, ptelcell, ptelworld);
        return true;
    }
    ExtraLock* pextralock = apItemActivated->GetExtraLock();
    if (pextralock)
    {
        pextralock->UnLockDoor();
        apItemActivated->AddLockChange();
    }
    if ((NiNode*)apItemActivated->Get3D() && ((NiNode*)apItemActivated->Get3D())->GetAt(0)
        && ((NiNode*)apItemActivated->Get3D())->GetAt(0)->GetControllers())
    {
        NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI,
            ((NiNode*)apItemActivated->Get3D())->GetAt(0)->GetControllers());
        if (!pmanager)
            return true;
        NiControllerSequence* popenSeq = pmanager->GetSequenceByName("Open");
        NiControllerSequence* pcloseSeq = pmanager->GetSequenceByName("Close");
        if (!popenSeq || !pcloseSeq || popenSeq->GetState() == 1 || pcloseSeq->GetState() == 1)
            return true;
        NiControllerSequence* pplayThisSeq = pcloseSeq;
        if (apItemActivated->GetAction(OBJECT_ACTION_OPEN_DOOR))
            apItemActivated->SetAction(OBJECT_ACTION_OPEN_DOOR);
        else
        {
            pplayThisSeq = popenSeq;
            apItemActivated->ClearAction(OBJECT_ACTION_OPEN_DOOR);
        }
        pmanager->SetActive(true);
        pmanager->ActivateSequence(pplayThisSeq, 0, false, 1.0f, 0.0f, 0);
        pplayThisSeq->SetOffset(-NI_INFINITY);
        return true;
    }
    switch (apItemActivated->GetDoorOpenState())
    {
    case DOOR_OPEN:
    case DOOR_OPENING:
        apItemActivated->SetAction(OBJECT_ACTION_OPEN_DOOR);
        break;
    default:
        apItemActivated->ClearAction(OBJECT_ACTION_OPEN_DOOR);
        break;
    }
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B7490 XB1.2.1 0x821EB540 PC1.2 0x004B7220 PC1.1 0x004AE420 PC1.0 0x004AE5B0 XB1.0 ?.
bool TESObjectDOOR::CanActorOpenDoor(TESObjectREFR* apDoorRef, Actor* apActor, bool& abOutMustPick)
{
    bool bretval = false;
    PACKAGE_OBJECT_TYPE eUseItem = POTYPE_NONE;
    TESObjectCELL* pDestCell = 0;
    abOutMustPick = false;
    if (apDoorRef && apDoorRef->GetObjectReference()->GetFormType() == DOOR_ID && apActor)
    {
        DoorTeleportData* pTeleport = apDoorRef->GetTeleport();
        REFR_LOCK* plock = apDoorRef->GetLock();
        if (!plock)
            bretval = true;
        else
        {
            if (pTeleport)
                pDestCell = pTeleport->GetTeleportCell();
            bool bDone = false;
            if (pTeleport && apActor != pPlayer && apActor->GetParentCell() && apActor->GetParentCell()->GetOwner()
                && apActor->GetParentCell()->IsActorCellOwner(apActor))
            {
                if (!pDestCell || !pDestCell->GetOwner())
                    bDone = true;
                else
                    bDone = pDestCell->IsActorCellOwner(apActor);
            }
            else if (apDoorRef->IsAnOwner(apActor, true))
                bDone = true;
            else if (apActor->IsActoraGuard() && apActor->IsAlarmed())
                bDone = true;
            else if (apActor == pPlayer && pPlayer->IsTresPassing())
            {
                if (pTeleport && plock->cBaseLevel != 100)
                {
                    if (!pDestCell || !pDestCell->GetInterior())
                        bDone = true;
                    else
                        bDone = pDestCell->GetPublic();
                }
            }
            else if (apActor->IsFollowing() && apActor->pCurrentProcess->GetTarget() == pPlayer)
                bDone = apActor->IsTresPassing();
            if (bDone)
                bretval = true;
            else
            {
                plock = apDoorRef->GetLock();
                if (!plock || !plock->IsLocked())
                    bretval = true;
                else if (plock->pKey && apActor->HasObjects(plock->pKey, POTYPE_NONE, 1, 0, eUseItem))
                    bretval = true;
                else if (plock->GetLevel() < 100)
                {
                    if (apActor->HasObjects((TESBoundObject*)pLockpick, POTYPE_NONE, 1, 0, eUseItem)
                        || apActor->HasObjects((TESBoundObject*)pSkeletonKey, POTYPE_NONE, 1, 0, eUseItem))
                    {
                        abOutMustPick = true;
                        bretval = true;
                    }
                }
            }
        }
    }
    return bretval;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6D20 XB1.2.1 0x821EBB68 PC1.2 0x004B6A90 PC1.1 0x004AE690 PC1.0 0x004AE820 XB1.0 ?.
void TESObjectDOOR::MessageActivateDoor()
{
    if (Interface::GetMessageMenuResult() == 1)
    {
        pstaticdoor->Activate(pPlayer, 0, 0, 1);
        pstaticdoor = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B7720 XB1.2.1 0x821EBBC8 PC1.2 0x004B74B0 PC1.1 0x004AEF20 PC1.0 0x004AF090 XB1.0 ?.
void TESObjectDOOR::PlayerPullFollower()
{
    ExtraFollower* pfollow = pPlayer->GetExtra()->GetFollowerExtra();
    if (!pfollow)
        return;
    BSSimpleList<Actor*>* ptemp = new BSSimpleList<Actor*>();
    BSSimpleList<Actor*>* pTempList = new BSSimpleList<Actor*>();
    BSSimpleList<Actor*>* plist = pfollow->pActorlist;
    while (plist && plist->GetItem())
    {
        pTempList->AddTail(plist->GetItem());
        plist = plist->m_pkNext;
    }
    
    while (pTempList)
    {
        Actor* ptarget = pTempList->GetItem();
        if (!pTempList->GetItem())
            break;
        TESPackage* ptargpack = ptarget->GetPackageSetAsPcurrent();
        if (ptargpack && (ptargpack->GetPackType() == 1 || ptargpack->GetPackType() == 7))
        {
            ptarget->GetCurrentProccesType();
            BaseProcess* process = ptarget->GetCurrentAIProcess();
            process->SetLastTimeProcessed(appCalendar.GetHour() - 1.0f);
        }
        else
        {
            ptemp->AddHead(ptarget);
        }
        pTempList = pTempList->m_pkNext;
    }
    BSSimpleList<Actor*>* pNode = ptemp;
    while (pNode && pNode->GetItem())
    {
        pPlayer->GetExtra()->RemoveFollower(pNode->GetItem());
        pNode = pNode->m_pkNext;
    }
    ptemp->RemoveAll();
    delete ptemp;
    ExtraFollower* pCheck = pfollow;
    if (pCheck->pActorlist->IsEmpty())
        pPlayer->GetExtra()->RemoveFollowerExtra();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B80E0 XB1.2.1 0x821EC360 PC1.2 0x004B7E70 PC1.1 0x004AF140 PC1.0 0x004AF2B0 XB1.0 ?.
void TESObjectDOOR::LinkRandomTeleportDoors(TESObjectREFR* apDoor1, TESObjectREFR* apDoor2)
{
    if (!apDoor1 || !apDoor2 || apDoor1 == apDoor2)
        return;
    TESObjectDOOR* pbasedoor1 = dynamic_cast<TESObjectDOOR*>(apDoor1->GetObjectReference());
    TESObjectDOOR* pbasedoor2 = dynamic_cast<TESObjectDOOR*>(apDoor2->GetObjectReference());
    if (!pbasedoor1 || !pbasedoor2)
        return;
    if (apDoor1->GetTeleport() || apDoor2->GetTeleport())
        return;
    DoorTeleportData* ptel1 = apDoor1->AddTeleport();
    DoorTeleportData* ptel2 = apDoor2->AddTeleport();
    if (ptel1 && ptel2)
    {
        float fClamped;
        float fDistance = *fRandomDoorDistance.GetFloatPtr();
        fClamped = (fDistance > *fAutoDoorActivateDistance.GetFloatPtr() + 100.0f) ? fDistance : *fAutoDoorActivateDistance.GetFloatPtr() + 100.0f;
        ptel1->SetLinkedDoor(apDoor2);
        {
            TESObjectREFR* pmark = apDoor2->GetRandomTeleportMarker();
            if (pmark)
            {
                ptel1->SetTeleportPosition(pmark->GetLocationOnReference());
                ptel1->SetTeleportRotation(pmark->GetAngleOnReference());
            }
            else
            {
                NiPoint3 delta = apDoor2->GetDeltaForAngle(3.1415927f);
                if (pbasedoor2->IsAutomaticDoor())
                    delta *= fClamped;
                else
                    delta *= fDistance;
                ptel1->SetTeleportPosition(apDoor2->GetLocationOnReference() + delta);
                ptel1->SetTeleportRotation(NiPoint3(0.0f, 0.0f, apDoor2->GetAngleOnReference().z + 3.1415927f));
            }
        }
        ptel2->SetLinkedDoor(apDoor1);
        {
            TESObjectREFR* pmark = apDoor1->GetRandomTeleportMarker();
            if (pmark)
            {
                ptel2->SetTeleportPosition(pmark->GetLocationOnReference());
                ptel2->SetTeleportRotation(pmark->GetAngleOnReference());
            }
            else
            {
                NiPoint3 delta = apDoor1->GetDeltaForAngle(3.1415927f);
                if (pbasedoor1->IsAutomaticDoor())
                    delta *= fClamped;
                else
                    delta *= fDistance;
                ptel2->SetTeleportPosition(apDoor1->GetLocationOnReference() + delta);
                ptel2->SetTeleportRotation(NiPoint3(0.0f, 0.0f, apDoor1->GetAngleOnReference().z + 3.1415927f));
            }
        }
    }
    AStarWorld::AddDoorToMap(apDoor1);
}

// FUNCTION PC1.2.1 0x004B79A0 XB1.2.1 0x821EC9C8 PC1.2 0x004B7730 PC1.1 0x004AF460 PC1.0 0x004AF5D0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,TESObjectCELL *,bool>;

// FUNCTION PC1.2.1 0x004B79F0 XB1.2.1 0x821ECA98 PC1.2 0x004B7780 PC1.1 0x004AF530 PC1.0 0x004AF6A0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, TESObjectCELL *, bool >;

// FUNCTION PC1.2.1 0x004B7980 XB1.2.1 0x821EC960 PC1.2 0x004B7710 PC1.1 0x004AF3D0 PC1.0 0x004AF540 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,int,bool>;

// FUNCTION PC1.2.1 0x004B79C0 XB1.2.1 0x821ECA30 PC1.2 0x004B7750 PC1.1 0x004AF4F0 PC1.0 0x004AF660 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, int, bool >;

// FUNCTION PC1.2.1 0x004B8470 XB1.2.1 ? PC1.2 0x004B81E0 PC1.1 0x004AF480 PC1.0 0x004AF5F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B8A20 XB1.2.1 0x821EC900 PC1.2 0x004B8790 PC1.1 0x004AF950 PC1.0 0x004AFAC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B8420 XB1.2.1 0x821EC820 PC1.2 0x004B8190 PC1.1 0x004AF8E0 PC1.0 0x004AFA50 XB1.0 ?.
template class NiTPointerMap<TESObjectCELL *, bool >;

// FUNCTION PC1.2.1 0x004B84E0 XB1.2.1 ? PC1.2 0x004B8250 PC1.1 0x004AF3F0 PC1.0 0x004AF560 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B8A00 XB1.2.1 0x821EC8A0 PC1.2 0x004B8770 PC1.1 0x004AF930 PC1.0 0x004AFAA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B83B0 XB1.2.1 ? PC1.2 0x004B8140 PC1.1 0x004AF890 PC1.0 0x004AFA00 XB1.0 ?.
template class NiTPointerMap<int, bool >;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6D10 XB1.2.1 ? PC1.2 0x004B6A80 PC1.1 0x004AE250 PC1.0 0x004AE3E0 XB1.0 ?.
bool TESObjectDOOR::IsMinimalUse()
{
    return ((cFlags >> 3) & 1) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B72C0 XB1.2.1 0x821EB2A0 PC1.2 0x004B7050 PC1.1 0x004AE260 PC1.0 0x004AE3F0 XB1.0 ?.
bool TESObjectDOOR::CanActorIgnoreLock(TESObjectREFR* apDoorRef, Actor* apActor, bool abactivate, bool abmovement)
{
    PACKAGE_OBJECT_TYPE eUseItem;
    bool bretval = false;
    if (apActor && apDoorRef)
    {
        DoorTeleportData* pTel = apDoorRef->GetTeleport();
        TESObjectCELL* pcell = 0;
        REFR_LOCK* pLock = apDoorRef->GetLock();
        if (!pLock && abmovement)
            return true;
        if (pTel)
            pcell = pTel->GetTeleportCell();
        if (pTel && apActor != pPlayer && apActor->GetParentCell() && apActor->GetParentCell()->GetOwner()
            && apActor->GetParentCell()->IsActorCellOwner(apActor))
        {
            if (pcell && pcell->GetOwner())
            {
                if (pcell->IsActorCellOwner(apActor))
                    bretval = true;
            }
            else
                bretval = true;
        }
        else if (apDoorRef->IsAnOwner(apActor, true))
        {
            if (apActor == pPlayer && abactivate && pLock->pKey && pPlayer->HasObjects(pLock->pKey, POTYPE_NONE, 1, 0, eUseItem))
                bretval = false;
            else
                bretval = true;
        }
        else if (apActor->IsActoraGuard() && apActor->IsAlarmed())
            bretval = true;
        else if (apActor == pPlayer && pPlayer->IsTresPassing())
        {
            if (pTel && pLock && pLock->cBaseLevel != 100 && !(pcell && pcell->GetInterior() && !pcell->GetPublic()))
                bretval = true;
        }
        else if (apActor->IsFollowing() && (Actor*)apActor->GetCurrentAIProcess()->GetTarget() == pPlayer && apActor->IsTresPassing())
            return true;
    }
    return bretval;
}

// Plays the "Unequip" sequence of a load door, then updates its sound.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B7DB0 XB1.2.1 0x821EB750 PC1.2 0x004B7B40 PC1.1 0x004AEC70 PC1.0 0x004AEDE0 XB1.0 ?.
void TESObjectDOOR::DestroyOblivionGate(TESObjectREFR* apGate, bool abImmediate)
{
    if (!apGate)
        return;
    TESObjectDOOR* pdoor = dynamic_cast<TESObjectDOOR*>(apGate->GetObjectReference());
    if (pdoor && (pdoor->cFlags & 1))
    {
        apGate->SetDestroyed(true);
        if ((NiNode*)apGate->Get3D() && ((NiNode*)apGate->Get3D())->GetAt(0) &&
            ((NiNode*)apGate->Get3D())->GetAt(0)->GetControllers())
        {
            NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(
                &NiControllerManager::ms_RTTI, ((NiNode*)apGate->Get3D())->GetAt(0)->GetControllers());
            if (pmanager)
            {
                NiControllerSequence* pseq = pmanager->GetSequenceByName("Unequip");
                if (pseq)
                {
                    pmanager->DeactivateAll(0.0f);
                    pmanager->SetActive(true);
                    pmanager->ActivateSequence(pseq, 0, true, 1.0f, 0.0f, 0);
                    if (abImmediate)
                    {
                        apGate->Get3D()->Update(0.0f, true);
                        float fEnd = pseq->GetEndKeyTime();
                        apGate->Get3D()->Update(fEnd, true);
                        pseq->Deactivate(0.0f, false);
                        apGate->SetLastFinishedSequence(pseq->GetName());
                        pmanager->SetActive(false);
                        bhkNiCollisionObject::ResetSim(apGate->Get3D(), 1);
                    }
                }
            }
        }
        else
        {
            apGate->SetLastFinishedSequence("Unequip");
        }
    }
    apGate->AttachSound(0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B6D50 XB1.2.1 0x821EC780 PC1.2 0x004B6AC0 PC1.1 0x004AE710 PC1.0 0x004AE8A0 XB1.0 ?.
void TESObjectDOOR::BreakTeleportLink(TESObjectREFR* apDoor)
{
    if (!apDoor)
        return;
    DoorTeleportData* ptel = (DoorTeleportData*)apDoor->GetTeleport();
    if (!ptel)
        return;
    AStarWorld::RemoveDoorFromMap(apDoor);
    TESObjectREFR* plinkdoor = ptel->GetLinkedDoor();
    if (plinkdoor)
        plinkdoor->RemoveTeleport();
    apDoor->RemoveTeleport();
}

// GLOBAL PC1.2.1 0x00B13228 XB1.2.1 ? PC1.2 0x00B13228 PC1.1 0x00AFA9E0 PC1.0 0x00AE1490 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnTravel;
// GLOBAL PC1.2.1 0x00B13230 XB1.2.1 ? PC1.2 0x00B13230 PC1.1 0x00AFAA00 PC1.0 0x00AE14B0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bSaveOnInteriorExteriorSwitch;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B7B40 XB1.2.1 0x821EAF90 PC1.2 0x004B78D0 PC1.1 0x004AF620 PC1.0 0x004AF790 XB1.0 ?.
void TESObjectDOOR::HandlePlayerTeleport(TESObjectREFR* apActivatedDoor)
{
    if (!apActivatedDoor || apActivatedDoor->GetObjectReference() != this)
        return;
    DoorTeleportData* pTel = apActivatedDoor->GetTeleport();
    if (!pTel)
        return;
    TESObjectCELL* ptelcell = pTel->GetTeleportCell();
    TESWorldSpace* ptelworld = pTel->GetTeleportWorldSpace();
    if (pExteriorCellLoader)
        pExteriorCellLoader->CancelAllCellLoads();
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    if (!ptelcell)
    {
        if (!ptelworld)
            return;
        SInt32 icellx = FastFloatToInt(pTel->GetTeleportPosition().x) >> 12;
        SInt32 icelly = FastFloatToInt(pTel->GetTeleportPosition().y) >> 12;
        ptelcell = ptelworld->GetCellFromCellCoord(icellx, icelly);
        if (!ptelcell)
        {
            ptelcell = ptelworld->LoadCell(icellx, icelly);
            if (!ptelcell)
                return;
        }
    }
    TESObjectCELL* poriginalParentCell = pPlayer->GetParentCell();
    bool bWasInterior = poriginalParentCell ? poriginalParentCell->GetInterior() : false;
    TESWorldSpace* pworld1 = pPlayer->GetParentCell() ? pPlayer->GetParentCell()->GetWorldSpace() : 0;
    TESWorldSpace* pworld2 = ptelcell->GetWorldSpace();
    if (pworld1 && pworld2 && pworld1 != pworld2 && !(cFlags & 1))
        Sky::GetInstance()->pOverrideWeather = 0;
    const NiPoint3* pRotation = &pTel->GetTeleportRotation();
    const NiPoint3* pPosition = &pTel->GetTeleportPosition();
    pPlayer->PositionPlayer(*pPosition, *pRotation, ptelcell, 0);
    PlayerPullFollower();
    if (ptelcell && ptelcell->GetInterior())
        ptelcell->ProcessActors();
    if (GetCloseSound() && pTel->GetLinkedDoor() && pTel->GetLinkedDoor()->Get3D())
    {
        if (appMain->GetAudioManager())
        {
            TESGameSoundHandle* pSoundHandle = appMain->GetAudioManager()->GetSoundHandle(this->pCloseSound->GetFormID(), 0x121, 0);
            if (pSoundHandle)
            {
                pSoundHandle->Play(false);
                delete pSoundHandle;
            }
        }
    }
    TESObjectCELL* pNewCell = pPlayer->GetParentCell();
    if (bSaveOnInteriorExteriorSwitch.uValue.b && bSaveOnTravel.uValue.b && poriginalParentCell && pNewCell
        && bWasInterior != pNewCell->GetInterior())
        pSaveLoadGame->SetAutosaveWhenFadedIn(true);
}

// Picks a door of a teleport destination; the fallback receives a door without a free link.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00452570 XB1.2.1 ? PC1.2 F0x004E85E0 PC1.1 F0x00676DF0 PC1.0 F0x006E3B90 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B86C0 XB1.2.1 0x821EBEB0 PC1.2 0x004B8430 PC1.1 0x004AFA20 PC1.0 0x004AFB90 XB1.0 ?.
TESObjectREFR* TESObjectDOOR::FindRandomTeleportTarget(TESObjectREFR* apStartDoor, TESObjectREFR* apActionRef)
{
    TESObjectREFR* pretdoor = 0;
    TESObjectREFR* pbackup = 0;
    if (apStartDoor)
    {
        TESForm* pstartspace = apStartDoor->GetWorldSpace();
        if (!pstartspace && apStartDoor->GetParentCell() && apStartDoor->GetParentCell()->GetInterior())
            pstartspace = apStartDoor->GetParentCell();
        TESForm* poblivionspace = 0;
        if (apActionRef)
        {
            TESObjectREFR* pentrygate = apActionRef->GetOblivionEntryGate();
            if (pentrygate && pentrygate->GetTeleport() && pentrygate->GetTeleport()->GetLinkedDoor())
                poblivionspace = pentrygate->GetTeleport()->GetLinkedDoor()->GetSpace();
        }
        if (pstartspace)
        {
            // Indices already tried.
            NiTPointerMap<int, bool> checked(0x25);
            UInt32 itry = 0;
            UInt32 uiCount = 0;
            uiCount = RandomTeleports.ItemsInList();
            if (poblivionspace && poblivionspace != pstartspace)
            {
                // The gate's destination is used directly when it is one of the random teleports, skipping the draws.
                BSSimpleList<TESForm*>* plist = &this->RandomTeleports;
                while (plist)
                {
                    if (plist->IsEmpty())
                        break;
                    if (plist->m_item == poblivionspace)
                    {
                        itry = uiCount;
                        pretdoor = TESObjectCELL::PickRandomTeleportDoorInSpace(poblivionspace, pstartspace, &pbackup);
                        pbackup = 0;
                        break;
                    }
                    plist = plist->m_pkNext;
                }
            }
            UInt32 iindex = -1;
            SInt32 iBackupIndex = iindex;
            SInt32 ilasttry = pPlayer->GetLastSpaceForDoor(this);
            while (itry < uiCount && !pretdoor)
            {
                itry++;
                iindex = Random() % uiCount;
                for (;;)
                {
                    bool bTried;
                    if (!checked.GetAt(iindex, bTried) || !bTried)
                        break;
                    iindex = Random() % uiCount;
                }
                TESForm* ptryspace = 0;
                SInt32 iPos = 0;
                BSSimpleList<TESForm*>* plist = &RandomTeleports;
                while (plist && (!plist->IsEmpty()))
                {
                    if (iPos == iindex)
                    {
                        ptryspace = plist->m_item;
                        break;
                    }
                    plist = plist->m_pkNext;
                    iPos++;
                }
                pretdoor = TESObjectCELL::PickRandomTeleportDoorInSpace(ptryspace, pstartspace, &pbackup);
                if (pbackup && iBackupIndex == -1)
                    iBackupIndex = iindex;
                if (pretdoor && iindex == ilasttry)
                {
                    pbackup = pretdoor;
                    iBackupIndex = iindex;
                    pretdoor = 0;
                }
                checked.SetAt(iPos, true);
            }
            if (!pretdoor && pbackup && IsOblivionGate())
            {
                BreakTeleportLink(pbackup);
                TESWorldSpace* pworld = pbackup->GetWorldSpace();
                if (pworld)
                    pworld->ResetWorld();
                else
                {
                    TESObjectCELL* pcell = pbackup->GetParentCell();
                    if (pcell && pcell->GetInterior())
                    {
                        NiTPointerMap<TESObjectCELL*, bool> resetcells(0x25);
                        pcell->ResetCell(&resetcells);
                        resetcells.RemoveAll();
                    }
                }
                pretdoor = pbackup;
                iindex = iBackupIndex;
            }
            if (iindex != -1)
                pPlayer->SetLastSpaceForDoor(this, (UInt8)iindex);
        }
    }
    return pretdoor;
}

// Whether an owner is an evil faction or an NPC in evil factions only.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsEvilOwner(TESForm* apOwner)
{
    if (apOwner->GetFormType() == FACT_ID)
        return ((TESFaction*)apOwner)->GetEvil();
    if (apOwner->GetFormType() == NPC__ID)
        return ((TESNPC*)apOwner)->IsInEvilFactionsOnly();
    return false;
}

// Whether activating the door leads into a cell the player may not enter.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsForbiddenTeleportCell(TESObjectCELL* apCell, bool abCheckOwner)
{
    bool bResult = false;
    bool bEvil = false;
    if (apCell)
    {
        TESForm* pOwner = (TESForm*)apCell->GetOwner();
        if (pOwner && IsEvilOwner(pOwner))
            bEvil = true;
        if (apCell->GetInterior() && !apCell->GetPublicState() && !bEvil)
            bResult = !abCheckOwner || !apCell->IsActorCellOwner(pPlayer);
    }
    return bResult;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004EF310 XB1.2.1 ? PC1.2 0x004EF390 PC1.1 0x004E6990 PC1.0 0x00434180 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B8400 XB1.2.1 0x8216FFD0 PC1.2 0x00478550 PC1.1 0x00444BF0 PC1.0 0x00471A30 XB1.0 ?.


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetForceActivateRef(TESObjectREFR* a)
{
    pForceActivateRef = a;
}
