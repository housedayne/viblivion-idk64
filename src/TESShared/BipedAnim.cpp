// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BipedAnim.cpp).
#include "OBSE/Hooks_Blockhead.h"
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
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/SpectatorPackage.h"
#include "Oblivion/AI/TrespassPackage.h"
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
#include "TESShared/Renderer.h"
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
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/PackageTarget.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESAmmo.h"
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
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "OblivionVersion.h"
#include "TESShared/TESObject.h"
#include "Oblivion/AI/LipSyncBackgroundManager.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/GlobalFunc.h"

// Node name of each attachment slot.
// GLOBAL PC1.2.1 0x00B06550 XB1.2.1 ? PC1.2 0x00B06550 PC1.1 0x00AC8078 PC1.0 0x00AB2A78 XB1.0 ?. Name src: OR PDB
const char* bipedBoneName[9] = { "Bip01 Head", "Bip01 R Finger1", "Bip01 L Finger1", "Weapon", "BackWeapon", "SideWeapon", "Quiver", "Bip01 L ForearmTwist", "Torch" };

// GLOBAL PC1.2.1 0x00B06574 XB1.2.1 ? PC1.2 0x00B06574 PC1.1 0x00AC809C PC1.0 0x00AB2A9C XB1.0 ?. Name src: inferred
static SInt32 g_aiRaceBodyPartSlots[5] = { 2, 3, 4, 5, 15 };

// GLOBAL PC1.2.1 0x00B06588 XB1.2.1 ? PC1.2 0x00B06588 PC1.1 0x00AC80B0 PC1.0 0x00AB2AB0 XB1.0 ?. Name src: OR PDB
const char* bipedObjectName[16] = { "Head", "Hair", "UpperBody", "LowerBody", "Hand", "Foot", "RightRing", "LeftRing", "Amulet", "Weapon", "BackWeapon", "SideWeapon", "Quiver", "Shield", "Torch", "Tail" };

// Attachment node index of each biped object.
// GLOBAL PC1.2.1 0x00B065C8 XB1.2.1 ? PC1.2 0x00B065C8 PC1.1 0x00AC80F0 PC1.0 0x00AB2AF0 XB1.0 ?. Name src: OR PDB
SInt32 objToBone[16] = { 0, 0, -1, -1, -1, -1, 1, 2, -1, 3, 4, 5, 6, 7, 8, -1 };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00477EC0 XB1.2.1 ? PC1.2 0x00477DD0 PC1.1 0x00470DC0 PC1.0 0x00470E80 XB1.0 ?.
NiNode* BipedAnim::GetParentBone(BIPED_BONE type)
{
    return bone[type].pParent;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478070 XB1.2.1 0x821A2B30 PC1.2 0x00477EE0 PC1.1 0x00471010 PC1.0 0x004710B0 XB1.0 ?.
void BipedAnim::InitRoot(NiNode* apNode)
{
    root = (NiNode*)BSUtilities::GetObjectByName(apNode, "Bip01");
    for (SInt32 i = 0; i < 9; i++)
    {
        NiPointer<NiAVObject> obj = (NiAVObject*)BSUtilities::GetObjectByName(apNode, bipedBoneName[i]);
        if (obj && obj->IsNode())
        {
            bone[i].cFlags |= 1;
            bone[i].pParent = (NiNode*)(NiAVObject*)obj;
        }
        else
            Warning("Missing bone '%s' for '%s'", bipedBoneName[i], apNode->GetName());
    }
    bhkNiCollisionObject::EnableCollision(bone[4].pParent, false);
    bhkNiCollisionObject::EnableCollision(bone[5].pParent, false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478220 XB1.2.1 0x821A7088 PC1.2 0x00478090 PC1.1 0x00470E20 PC1.0 0x00470EE0 XB1.0 ?.
void BipedAnim::AddFlames(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester)
{
    NiExtraData* pextraData = apClonedFrom->GetExtraData(BSXFlags::pTag);
    BSXFlags* pFlags = (BSXFlags*)pextraData;
    if (pFlags && pFlags->QFlame())
    {
        if (apRequester && aeAttachmentType == BO_TORCH)
        {
            BipedAnim* pbiped = apRequester->GetBiped();
            if (pbiped && pbiped->object[14].pPart)
            {
                TESObjectLIGH* pLight = static_cast<TESObjectLIGH*>(pbiped->object[14].pPart);
                pLight->GenDynamic(apRequester, apNode);
            }
        }
        TESObjectREFR::AddFlames(apNode);
    }
}

// INIT PC1.2.1 0x009DC240 XB1.2.1 ? PC1.2 0x009DBF60 PC1.1 0x009A1B80 PC1.0 0x0099C620 XB1.0 ?.
// DEST PC1.2.1 0x00A18640 XB1.2.1 ? PC1.2 0x00A18360 PC1.1 0x009F0170 PC1.0 0x009DEB20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33E00 XB1.2.1 ? PC1.2 0x00B33E00 PC1.1 0x00AEE800 PC1.0 0x00AD7E00 XB1.0 ?. Name src: OR PDB
BSCriticalSection sPartsCriticalSection;
#ifdef VIBLIVION
// Skin instances borrow their bones. Bind before stripping the source nodes:
// a missing bone would otherwise point into a discarded clone, potentially
// following an unrelated actor when its node allocation is reused.
static void BindPartBones(NiNode* skeleton, NiNode* part)
{
    for (UInt32 i = 0; i < part->GetArrayCount(); ++i)
    {
        NiAVObject* child = part->GetAt(i);
        if (!child || !child->IsGeometry())
            continue;
        NiSkinInstance* skin = static_cast<NiGeometry*>(child)->GetSkinInstance();
        if (!skin)
            continue;
        UInt32 count = skin->GetSkinData()->GetBoneCount();
        for (UInt32 j = 0; j < count; ++j)
        {
            NiAVObject* source = skin->GetBones()[j];
            const char* name = source ? source->GetName() : 0;
            NiAVObject* bone = name && *name ? BSUtilities::GetObjectByName(skeleton, name) : 0;
            if (!bone)
            {
                Warning("Skipping skinned geometry '%s': missing skeleton bone '%s'.",
                    child->GetName() ? child->GetName() : "(unnamed)", name ? name : "(unnamed)");
                part->DetachChild(child);
                break;
            }
            skin->SetBone(j, bone);
        }
    }
}
#endif
// Binds the skinned geometry of a body part to the bones of a skeleton by name and moves it under apAttachTo;
// non-geometry children are dropped. LOD nodes are walked recursively.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478EC0 XB1.2.1 0x821A62E0 PC1.2 0x00478D00 PC1.1 0x00471670 PC1.0 0x00471710 XB1.0 ?.
void BipedAnim::AttachToSkeleton(NiNode* apSkeleton, NiNode* apNode, NiNode* apParentNode)
{
#ifdef VIBLIVION
    BindPartBones(apSkeleton, apNode);
#endif
    apNode->CompactChildArray();
    bool bbodyPartWarningGiven = false;
    for (SInt32 i = 0; i < apNode->GetArrayCount(); i++)
    {
        NiAVObject* pobj = apNode->GetAt(i);
        if (!pobj)
            continue;
        NiNode* ptemp = pobj->IsNode();
        if (apNode->IsKindOf(&NiBSLODNode::ms_RTTI) && ptemp)
        {
            BipedAnim::AttachToSkeleton(apSkeleton, (NiNode*)pobj, apParentNode);
            continue;
        }
        if (!pobj->IsGeometry())
        {
            if (!bbodyPartWarningGiven && ptemp && ((NiNode*)pobj)->GetChildCount())
            {
                Warning("Body part '%s'->'%s' for skeleton '%s' was exported incorectly.\r\nHide the skeleton before you export body parts.",
                    apNode->GetParent()->GetName(), apNode->GetName(), apSkeleton->GetName());
                bbodyPartWarningGiven = true;
            }
            apNode->DetachChild(pobj);
            continue;
        }
        NiSkinInstance* pskin = ((NiGeometry*)pobj)->GetSkinInstance();
        if (!pskin)
            continue;
#ifndef VIBLIVION
        UInt32 ibonecount = pskin->GetSkinData()->GetBoneCount();
        NiAVObject** pbones = (NiAVObject**)pskin->GetBones();
        for (UInt32 j = 0; j < ibonecount; j++)
        {
            if (!pbones[j])
                continue;
            NiAVObject* pnewBone = (NiAVObject*)BSUtilities::GetObjectByName(apSkeleton, pbones[j]->GetName());
            if (pnewBone)
            {
                pskin->SetBone(j, pnewBone);
            }
            else
            {
                if (!_strnicmp(pobj->GetName(), pbones[j]->GetName(), strlen(pbones[j]->GetName())))
                    Warning("Bone '%s' not found for part '%s->%s'.\r\nMake sure all the verticies are skinned to a bone in Max.",
                        pbones[j]->GetName(), apNode->GetParent()->GetName(), apNode->GetName());
                else
                    Warning("Bone '%s' not found for part '%s'.\r\nRequested by model '%s'.",
                        pbones[j]->GetName(), apNode->GetName(), apSkeleton->GetParent()->GetName());
            }
        }
#endif
        if (apParentNode)
        {
            pskin->SetRootParent(apParentNode);
            apParentNode->AttachChild(pobj, true);
        }
    }
    apNode->m_kChildren.Compact();
    apNode->m_kChildren.UpdateSize();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00478A40 XB1.2.1 0x821A6680 PC1.2 0x00478880 PC1.1 0x00471DA0 PC1.0 0x00471E60 XB1.0 ?.
BSFaceGenModel* BipedAnim::LoadHelmetFaceGen()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    sPartsCriticalSection.Enter("na");
#endif
    TESModel* pmodel = object[1].pPart;
    BSFaceGenModel* pfgmodel = 0;
    if (pmodel)
    {
        BSStringT<char> fileEGM;
        char filename[260];
        strcpy(filename, XENON_DATA_ROOT "Data\\Meshes\\");
        strcat(filename, pmodel->GetModel());
        pfgmodel = BSFaceGenManager::GetFaceGenModel(BSFaceGenManager::GetAsEGMFile(fileEGM, filename), 0, 0, 0, true, false);
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    sPartsCriticalSection.Leave();
#endif
    return pfgmodel;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DC1C0 XB1.2.1 ? PC1.2 0x009DBEE0 PC1.1 0x009A1B40 PC1.0 0x0099C5E0 XB1.0 ?.
// DEST PC1.2.1 0x00A18650 XB1.2.1 ? PC1.2 0x00A18370 PC1.1 0x009F0180 PC1.0 0x009DEB30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33D84 XB1.2.1 ? PC1.2 0x00B33D84 PC1.1 0x00AEE898 PC1.0 0x00AD7E98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
// INIT PC1.2.1 0x009DC1E0 XB1.2.1 ? PC1.2 0x009DBF00 PC1.1 0x009A1B60 PC1.0 0x0099C600 XB1.0 ?.
// DEST PC1.2.1 0x00A18660 XB1.2.1 ? PC1.2 0x00A18380 PC1.1 0x009F0190 PC1.0 0x009DEB40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06608 XB1.2.1 ? PC1.2 0x00B06608 PC1.1 0x00AEE890 PC1.0 0x00AD7E90 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bLoadHelmetsInBackground("bLoadHelmetsInBackground:BackgroundLoad", true);

// GLOBAL PC1.2.1 0x00B33D80 XB1.2.1 0x82AF1247 PC1.2 0x00B33D80 PC1.1 0x00AEE780 PC1.0 0x00AD7D80 XB1.0 ?. Name src: OR PDB
bool bBipedAnimUpdateSkins;

// Declarations of code that stayed in its original file.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1: loads the helmet's FaceGen model and model node for the FaceGen head build, under the parts lock.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00471EA0 PC1.0 0x00471F60 XB1.0 ?.
void BipedAnim::LoadHelmetParts(BSFaceGenModel*& arpfgModel, NiNode*& arpNode)
{
    sPartsCriticalSection.Enter("na");
    arpfgModel = LoadHelmetFaceGen();
    if (object[1].pPart)
        arpNode = pModelLoader->LoadFile(object[1].pPart->GetModel(), true, NiBSLODNode::LOD_MULT_ACTORS, 1);
    else
        arpNode = 0;
    sPartsCriticalSection.Leave();
}
#endif

template <>
NiTPointerMap<char const *,NiObject * (*)(void)>::~NiTPointerMap();

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004786C0 XB1.2.1 0x821A7D08 PC1.2 0x004784E0 PC1.1 0x00471A40 PC1.0 0x00471B00 XB1.0 ?.
template NiTPointerMap<NiObject *,bool>::~NiTPointerMap();

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00478650 XB1.2.1 0x821A7BD8 PC1.2 0x00478470 PC1.1 0x004719B0 PC1.0 0x00471A70 XB1.0 ?.
NiTPointerMap<NiObject*, NiObject*>::~NiTPointerMap()
{
    RemoveAll();
}

// FUNCTION PC1.2.1 0x00478C60 XB1.2.1 0x821A7CA8 PC1.2 0x00478AA0 PC1.1 0x00471A20 PC1.0 0x00471AE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00478450 XB1.2.1 ? PC1.2 0x00478270 PC1.1 0x00471940 PC1.0 0x004719E0 XB1.0 ?.
template class NiTPointerMap<NiObject *, bool >;

void RecursivelyRemoveAllDecals(NiAVObject* apObject);

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00478730 XB1.2.1 0x821A2AD0 PC1.2 0x00478570 PC1.1 0x004714D0 PC1.0 0x00471570 XB1.0 ?.
BipedAnim::BipedAnim(TESObjectREFR* apRef, NiNode* apNode)
{
    memset(this, 0, sizeof(BipedAnim));
    memset(g_aucSavedBipObjects, 0, sizeof(g_aucSavedBipObjects));
    this->m_pRequester = apRef;
    if (apNode)
        InitRoot(apNode);
}

// FUNCTION PC1.2.1 0x0047AB80 XB1.2.1 0x821A2C40 PC1.2 0x0047A9C0 PC1.1 0x00472100 PC1.0 0x004721C0 XB1.0 ?.
BipedAnim::~BipedAnim() throw()
{
    RemoveAllParts();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004796F0 XB1.2.1 ? PC1.2 0x00479530 PC1.1 0x00471F10 PC1.0 0x00471FD0 XB1.0 ?.
void BipedAnim::RemoveAllParts()
{
    sPartsCriticalSection.Enter("na");
    for (UInt32 i = 0; i < 16; i++)
        RemovePart(&object[i], true, 0);
    sPartsCriticalSection.Leave();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00479740 XB1.2.1 ? PC1.2 0x00479580 PC1.1 0x00471F50 PC1.0 0x00472010 XB1.0 ?.
void BipedAnim::RemovePart(TESForm* apObj)
{
    if (!apObj)
        return;
    for (UInt32 i = 0; i < 16; i++)
    {
        if (object[i].pParent == apObj)
            RemovePart(&object[i], true, 0);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478780 XB1.2.1 0x821A2CA0 PC1.2 0x004785C0 PC1.1 0x00471510 PC1.0 0x004715B0 XB1.0 ?.
void BipedAnim::RemovePart(BIPOBJECT* apObj, bool abClear, SInt32 aiClearValue)
{
    if (apObj->pPartClone)
    {
        BIPOBJECT* pSaved = (BIPOBJECT*)g_aucSavedBipObjects;
        if (apObj == &pSaved[14] || apObj == &object[14])
            TESObjectREFR::RemoveFlames((NiNode*)apObj->pPartClone);
        BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)apObj->pPartClone);
        RecursivelyRemoveAllDecals(apObj->pPartClone);
        if (apObj->pPartClone->GetParent())
        {
            SetDeviceThreadMode(3);
            apObj->pPartClone->GetParent()->DetachChild(apObj->pPartClone);
            SetDeviceThreadMode(2);
        }
        if (apObj == &pSaved[BO_WEAPON] || apObj == &object[BO_WEAPON])
        {
            // Only a rebuild removing its saved weapon owns the saved torch slot.
            // DetachChild compares addresses against live children before taking a
            // reference. Never dereference the shared scratch slot's form or clone.
            NiNode* pTorch = GetBipedTorchClone();
            NiAVObject* pSavedTorch = apObj == &pSaved[BO_WEAPON] ? pSaved[BO_TORCH].pPartClone : 0;
            for (int i = BIPED_BONE_BACK_WEAPON; i <= BIPED_BONE_SIDE_WEAPON; ++i)
            {
                NiNode* pNode = bone[i].pParent;
                if (!pNode)
                    continue;
                NiPointer<NiAVObject> spTorch, spSavedTorch;
                if (pTorch)
                    spTorch = pNode->DetachChild(pTorch);
                if (pSavedTorch && pSavedTorch != pTorch)
                    spSavedTorch = pNode->DetachChild(pSavedTorch);
                bhkNiCollisionObject::EnableCollision(pNode, false);
                pNode->m_kChildren.RemoveAll();
                if (spTorch)
                    RestoreTorch(spTorch, pNode);
                if (spSavedTorch)
                    RestoreTorch(spSavedTorch, pNode);
            }
            if (m_pRequester == pPlayer && this == pPlayer->GetBiped(false))
                Interface::SetHUDWeaponIcon(sHandToHandIcon.uValue.str);
        }
        const char* pPath = apObj->pPart->GetModel();
        pModelLoader->ReleaseFile(pPath);
        apObj->pPartClone = 0;
    }
    if (abClear)
    {
        apObj->pParent = 0;
        apObj->pPart = (TESModel*)(uintptr_t)aiClearValue;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047AA00 XB1.2.1 0x821A4AF8 PC1.2 0x0047A840 PC1.1 0x00471F90 PC1.0 0x00472050 XB1.0 ?.
void BipedAnim::SetBipedPart(TESForm* apParent, TESModel* apModel, BIPED_OBJECT aeObjectSlot)
{
    TESBipedModelForm* pBipedModel = dynamic_cast<TESBipedModelForm*>(apParent);
    TESRace* prace = dynamic_cast<TESRace*>(apParent);
    if (pBipedModel)
    {
        if (aeObjectSlot != BO_NONE && (pBipedModel->FillsBipedSlot((BIPED_OBJECT)BO_LEFT_RING, false) || pBipedModel->FillsBipedSlot(BO_RIGHT_RING, false)))
        {
            BIPOBJECT* target = &object[aeObjectSlot];
            RemovePart(target, true, 0);
            object[aeObjectSlot].pParent = apParent;
            object[aeObjectSlot].pPart = apModel;
            return;
        }
        for (UInt32 i = 0; i < 16; i++)
        {
            BIPOBJECT* current = &object[i];
            if (pBipedModel->FillsBipedSlot((BIPED_OBJECT)i, false) && current->pParent != apParent)
            {
                if (current->pParent && dynamic_cast<TESRace*>(current->pParent))
                    RemovePart(current, true, 0);
                else
                    RemovePart(current->pParent);
            }
        }
        for (UInt32 i = 0; i < 16; i++)
        {
            if (pBipedModel->FillsBipedSlot((BIPED_OBJECT)i, true))
            {
                object[i].pParent = apParent;
                object[i].pPart = apModel;
                return;
            }
        }
    }
    else if (prace)
    {
        BIPOBJECT* target = &object[aeObjectSlot];
        RemovePart(target, true, 0);
        target->pParent = apParent;
        object[aeObjectSlot].pPart = apModel;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00479450 XB1.2.1 0x821A6D78 PC1.2 0x00479290 PC1.1 0x00472650 PC1.0 0x004726E0 XB1.0 ?.
NiAVObject* BipedAnim::LoadAndAttachAddOn(const char* apFilename, BIPED_OBJECT aeAttachmentType,
    TESObjectREFR* apRequester, NiAVObject* apObj3D)
{
    if (!apFilename || !apRequester)
        return 0;
    NiNode* pparent = (NiNode*)apObj3D;
    if (!pparent)
    {
        NiAVObject* pobj3D = (NiAVObject*)apRequester->m_spData3D;
        pparent = (NiNode*)pobj3D;
        if (!pparent)
            return 0;
    }
    NiNode* pModel = pModelLoader->LoadFile(apFilename, true, NiBSLODNode::LOD_MULT_ACTORS, 1);
    BSCloningProcess cloneData(1.0f);
    NiPointer<NiObject> spdeepCopy;
    NiObject* pClone;
    if (HasMorpherController(pModel))
    {
        spdeepCopy = tes->CreateDeepCopySameTextures(pModel, cloneData);
        pClone = spdeepCopy;
    }
    else
        pClone = pModel->Clone(cloneData);
    AddFlames(pModel, (NiNode*)pClone, aeAttachmentType, apRequester);
    ((NiNode*)pClone)->RemoveAllExtraData();
    if (pClone)
    {
        if (NiRTTI::IsObjectOfRTTIType(&BSFadeNode::ms_RTTI, pClone))
            ((BSFadeNode*)pClone)->SetLODMultType(NiBSLODNode::LOD_MULT_ACTOR_BODY_PART);
        ((NiNode*)pClone)->SetTranslate(NiPoint3::ZERO);
        ((NiNode*)pClone)->SetRotate(NiMatrix3::IDENTITY);
        if (Animation::FindSkinnedNode((NiNode*)pClone))
            Warning("Tyring to add skinned object '%s' as an add on to skeleton.", ((NiNode*)pClone)->GetName());
        else
        {
            AttachToParent(pparent, (NiNode*)pClone, pModel, 0, BO_NONE, 0);
            if (((NiNode*)pClone)->IsNode())
            {
                NiNode* pdefaultParent = ((NiNode*)pClone)->GetParent();
                NiNode* pparentNode = 0;
                if ((!pdefaultParent || aeAttachmentType == BO_LEFT_RING || aeAttachmentType == BO_RIGHT_RING) && aeAttachmentType != BO_NONE
                    && objToBone[aeAttachmentType] != -1)
                    pparentNode = (NiNode*)BSUtilities::GetObjectByName((NiNode*)pparent,
                        bipedBoneName[objToBone[aeAttachmentType]]);
                if (pdefaultParent)
                {
                    if (aeAttachmentType == BO_LEFT_RING || aeAttachmentType == BO_RIGHT_RING)
                    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        if (pparentNode)
                            pparentNode->AttachChild((NiNode*)pClone, true);
#else
                        BipedAnim* pbiped = apRequester->GetBiped();
                        if ((!pbiped || ((NiNode*)pClone)->GetParent() != pbiped->GetParentBone(BIPED_BONE_WEAPON)) && pparentNode)
                            pparentNode->AttachChild((NiNode*)pClone, true);
#endif
                    }
                }
                else if (pparentNode)
                    pparentNode->AttachChild((NiNode*)pClone, true);
                else
                    ((NiNode*)pparent)->AttachChild((NiNode*)pClone, true);
            }
        }
        ((NiNode*)pClone)->UpdateEffects();
        ((NiNode*)pClone)->UpdateProperties();
    }
    return (NiNode*)pClone;
}

// Wears a torch in the torch slot and attaches its model.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047A2C0 XB1.2.1 0x821A3E88 PC1.2 0x0047A100 PC1.1 0x00473850 PC1.0 0x004738E0 XB1.0 ?.
void BipedAnim::AttachBipedTorch(TESObjectLIGH* apTorch)
{
    if (!apTorch || apTorch->GetFormType() != LIGH_ID)
        return;
    RemovePart(&object[14], true, 0);
    SetBipedTorch(apTorch);
    if (!object[14].pPart)
        return;
    Actor* pActor = (Actor*)m_pRequester;
    if (pActor == pPlayer)
    {
        object[14].pPartClone = LoadAndAttachAddOn(object[14].pPart->GetModel(), BO_TORCH, m_pRequester, pPlayer->Get3D(pPlayer->Is1stPersonBiped(this)));
        if (pPlayer->GetExtra()->GetLight())
        {
            NiPointLight* pLight = pPlayer->GetExtra()->GetLight()->spLight;
            pPlayer->SetLightPointer(pLight, pPlayer->Is1stPersonBiped(this));
        }
        else
            pPlayer->SetLightPointer(0, pPlayer->Is1stPersonBiped(this));
    }
    else
        object[14].pPartClone = LoadAndAttachAddOn(object[14].pPart->GetModel(), BO_TORCH, pActor, 0);
    {
        BSStringT<char> newName;
        newName.SPrintF("%s %s (%08X)", bipedObjectName[14], object[14].pParent->GetFormEditorID(), object[14].pParent->GetFormID());
        if (object[14].pPartClone)
            object[14].pPartClone->SetName(newName.m_data);
    }
}

// Wears a weapon in the weapon slot, attaches its model (on the bow node for a bow), shows its icon on the HUD
// for the player's first person biped, and redraws or sheathes it to match the actor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00479780 XB1.2.1 0x821A30E8 PC1.2 0x004795C0 PC1.1 0x00472D50 PC1.0 0x00472DE0 XB1.0 ?.
void BipedAnim::AttachBipedWeapon(TESObjectWEAP* apWeapon)
{
    bool bBad = !apWeapon || apWeapon->GetFormType() != WEAP_ID;
    if (bBad)
        return;
    SetBipedWeapon(apWeapon);
    TESObjectWEAP* pWeapon = (TESObjectWEAP*)apWeapon;
    SInt32 iSlot = 9;
    if ((UInt8)pWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        iSlot = 0xE;
    Actor* pactor = (Actor*)m_pRequester;
    if (pactor == pPlayer)
    {
        object[9].pPartClone = LoadAndAttachAddOn(object[9].pPart->GetModel(), (BIPED_OBJECT)iSlot, m_pRequester,
            pPlayer->Get3D(pPlayer->Is1stPersonBiped(this)));
        if (this == pPlayer->GetBiped(false))
        {
            BSStringT<char> fullIconPath;
            char picon[128];
            sprintf(picon, "%s\\%s", "Icons", static_cast<TESIcon*>(pWeapon)->GetTextureName());
            Interface::SetHUDWeaponIcon(picon);
        }
    }
    else
        object[9].pPartClone = LoadAndAttachAddOn(object[9].pPart->GetModel(), (BIPED_OBJECT)iSlot, pactor, 0);
    BSStringT<char> newName;
    newName.SPrintF("%s %s (%08X)", bipedObjectName[9], object[9].pParent->GetFormEditorID(), object[9].pParent->GetFormID());
    object[9].pPartClone->SetName(newName.m_data);
    if (m_pRequester->IsActor() && ((Actor*)m_pRequester)->GetCurrentAIProcess())
    {
        Actor* pOwner = (Actor*)m_pRequester;
        if (pOwner == pPlayer && this == pPlayer->GetBiped(true))
        {
            pOwner->GetCurrentAIProcess()->ForceWeaponDrawnSheathed(pOwner->IsWeaponDrawn(), this, pPlayer->GetAnimation(true), pOwner);
        }
        else
        {
            pOwner->GetCurrentAIProcess()->ForceWeaponDrawnSheathed(pOwner->IsWeaponDrawn(), this, pOwner->TESObjectREFR::GetAnimation(), pOwner);
        }
    }
}

// Wears a ring on a hand (the left one when asked) and, unless a worn item hides it, attaches its model to the
// hand bone.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047A640 XB1.2.1 0x821A4330 PC1.2 0x0047A480 PC1.1 0x00473BD0 PC1.0 0x00473C60 XB1.0 ?.
void BipedAnim::AttachBipedRing(TESObjectCLOT* apRing, bool abLeft)
{
    if (!apRing || apRing->GetFormType() != CLOT_ID)
        return;
    SInt32 ebo = (abLeft != 0) + 6;
    RemovePart(&object[ebo], true, 0);
    apRing->AddToBiped(this, (SEX)(((TESActorBase*)m_pRequester->GetObjectReference())->GetSex()), (BIPED_OBJECT)ebo);
    if (!object[ebo].pPart || GetSlotHidden((BIPED_OBJECT)ebo))
        return;
    Actor* pActor = (Actor*)m_pRequester;
    NiAVObject* pObj;
    if (pActor == pPlayer)
        pObj = LoadAndAttachAddOn(object[ebo].pPart->GetModel(), (BIPED_OBJECT)ebo, m_pRequester, pPlayer->Get3D(pPlayer->Is1stPersonBiped(this)));
    else
        pObj = LoadAndAttachAddOn(object[ebo].pPart->GetModel(), (BIPED_OBJECT)ebo, pActor, 0);
    object[ebo].pPartClone = pObj;
    BSStringT<char> newName;
    newName.SPrintF("%s %s (%08X)", bipedObjectName[ebo], object[ebo].pParent->GetFormEditorID(), object[ebo].pParent->GetFormID());
    if (object[ebo].pPartClone)
        object[ebo].pPartClone->SetName(newName.m_data);
}

// Name prefix of the quiver node.

// Wears ammo in the quiver slot and attaches its model.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00479C40 XB1.2.1 0x821A3630 PC1.2 0x00479A80 PC1.1 0x004731C0 PC1.0 0x00473250 XB1.0 ?.
void BipedAnim::AttachBipedAmmo(TESAmmo* apAmmo)
{
    if (!apAmmo || apAmmo->GetFormType() != AMMO_ID)
        return;
    RemovePart(&object[12], true, 0);
    SetBipedAmmo(apAmmo);
    if (!object[12].pPart)
        return;
    Actor* pActor = (Actor*)m_pRequester;
    if (pActor == pPlayer)
        object[12].pPartClone = LoadAndAttachAddOn(object[12].pPart->GetModel(), BO_QUIVER, m_pRequester, pPlayer->Get3D(pPlayer->Is1stPersonBiped(this)));
    else
        object[12].pPartClone = LoadAndAttachAddOn(object[12].pPart->GetModel(), BO_QUIVER, pActor, 0);
    {
        BSStringT<char> newName;
        newName.SPrintF("%s %s (%08X)", bipedObjectName[12], object[12].pParent->GetFormEditorID(), object[12].pParent->GetFormID());
        object[12].pPartClone->SetName(newName.m_data);
    }
}

// Name prefix of the shield node.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478CA0 XB1.2.1 ? PC1.2 0x00478AE0 PC1.1 0x00471B70 PC1.0 0x00471C30 XB1.0 ?.
void BipedAnim::SetBipedWeapon(TESObjectWEAP* apWeapon)
{
    if (apWeapon && apWeapon->GetFormType() == WEAP_ID)
    {
        RemovePart(&object[9], true, 0);
        object[9].pParent = apWeapon;
        object[9].pPart = static_cast<TESModel*>(apWeapon);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00478CE0 XB1.2.1 0x821A2FF0 PC1.2 0x00478B20 PC1.1 0x00471BB0 PC1.0 0x00471C70 XB1.0 ?.
void BipedAnim::RemoveBipedWeapon()
{
    RemovePart(&object[9], true, 0);
    if (m_pRequester->IsActor())
    {
        Actor* pactor = (Actor*)m_pRequester;
        if (!pactor->IsCreature() && pactor->GetCurrentAIProcess() && pactor->IsWeaponDrawn())
        {
            Animation* panim;
            if (m_pRequester == pPlayer && this == pPlayer->GetBiped(true))
                panim = pPlayer->GetAnimation(true);
            else
                panim = pactor->TESObjectREFR::GetAnimation();
            if (panim)
                panim->pReloadPowerAttacks = pactor;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478D70 XB1.2.1 ? PC1.2 0x00478BB0 PC1.1 0x00471C40 PC1.0 0x00471D00 XB1.0 ?.
void BipedAnim::SetBipedAmmo(TESAmmo* apAmmo)
{
    if (apAmmo && apAmmo->GetFormType() == AMMO_ID)
    {
        BIPOBJECT* pSlot = &object[12];
        RemovePart(pSlot, true, 0);
        pSlot->pParent = apAmmo;
        object[12].pPart = static_cast<TESModel*>(apAmmo);
    }
}

// Wears a shield in the shield slot and attaches its model.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00479F80 XB1.2.1 0x821A39F8 PC1.2 0x00479DC0 PC1.1 0x00473500 PC1.0 0x00473590 XB1.0 ?.
void BipedAnim::AttachBipedShield(TESObjectARMO* apShield)
{
    if (!apShield || apShield->GetFormType() != ARMO_ID)
        return;
    RemovePart(&object[13], true, 0);
    ((TESObjectARMO*)apShield)->AddToBiped(this, (SEX)(((TESActorBase*)m_pRequester->GetObjectReference())->GetSex()), BO_NONE);
    if (!object[13].pPart)
        return;
    Actor* pActor = (Actor*)m_pRequester;
    if (pActor == pPlayer)
        object[13].pPartClone = LoadAndAttachAddOn(object[13].pPart->GetModel(), BO_SHIELD, m_pRequester, pPlayer->Get3D(pPlayer->Is1stPersonBiped(this)));
    else
        object[13].pPartClone = LoadAndAttachAddOn(object[13].pPart->GetModel(), BO_SHIELD, pActor, 0);
    {
        BSStringT<char> newName;
        newName.SPrintF("%s %s (%08X)", bipedObjectName[13], object[13].pParent->GetFormEditorID(), object[13].pParent->GetFormID());
        object[13].pPartClone->SetName(newName.m_data);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478DF0 XB1.2.1 ? PC1.2 0x00478C30 PC1.1 0x00471CC0 PC1.0 0x00471D80 XB1.0 ?.
void BipedAnim::SetBipedTorch(TESObjectLIGH* apTorch)
{
    if (apTorch && apTorch->GetFormType() == LIGH_ID)
    {
        BIPOBJECT* pSlot = &object[14];
        RemovePart(pSlot, true, 0);
        pSlot->pParent = apTorch;
        object[14].pPart = static_cast<TESModel*>(apTorch);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00478E30 XB1.2.1 0x821A3DD8 PC1.2 0x00478C70 PC1.1 0x00471D00 PC1.0 0x00471DC0 XB1.0 ?.
void BipedAnim::RemoveBipedTorch()
{
    TESForm* pTorch = object[14].pParent;
    if (pTorch && pTorch->GetFormType() == LIGH_ID)
        RemovePart(&object[14], true, 0);
    if (m_pRequester == pPlayer)
        pPlayer->SetLightPointer(0, pPlayer->Is1stPersonBiped(this));
}

// Attaches an equipped model under the node its "Prn" extra data names. Quivers use the left hand node;
// a missing node on a creature only detaches the scabbard.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00479140 XB1.2.1 0x821A64D8 PC1.2 0x00478F80 PC1.1 0x004722B0 PC1.0 0x00472340 XB1.0 ?.
void BipedAnim::AttachToParent(NiNode* apSkeleton, NiNode* apNode, NiNode* apClonedFromNode, BipedAnim* apBipedAnim, BIPED_OBJECT aeBipedObject, BSFaceGenModel* apfgModel)
{
    NiAVObject* pparentObj = 0;
    NiExtraData* pextraData = 0;
    if (apClonedFromNode)
        pextraData = apClonedFromNode->GetExtraData("Prn");
    if (!pextraData)
        pextraData = apNode->GetExtraData("Prn");
    if (pextraData)
    {
        NiStringExtraData* pparentName = NiDynamicCast(NiStringExtraData, pextraData);
        if (pparentName)
        {
            bool bLeftRing = aeBipedObject == BO_LEFT_RING;
            if (bLeftRing)
                ((char*)pparentName->GetValue())[6] = 'L';
            pparentObj = BSUtilities::GetObjectByName(apSkeleton, pparentName->GetValue());
            if (bLeftRing)
                ((char*)pparentName->GetValue())[6] = 'R';
            if (!pparentObj)
            {
                TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(apSkeleton);
                if (pref && pref->GetObjectReference() && pref->GetObjectReference()->GetFormType() == CREA_ID)
                    RemoveScabard(apNode);
                else
                    Warning("Could not find parent node '%s' for object '%s'.", pparentName->GetValue(), apNode->GetName());
            }

        }
        else
            Warning("Extra data 'Prn' on '%s' is not an NiStringExtraData.", apNode->GetName());
    }
    else
        Warning("Could not find parent node extra data for '%s'.", apNode->GetName());
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the helmet FaceGen morph moved to LoadBipedParts.
    BSFaceGenModel* pfgmodel;
    if (apBipedAnim && aeBipedObject == BO_HAIR && (pfgmodel = apfgModel ? apfgModel : apBipedAnim->LoadHelmetFaceGen()) != 0)
    {
        for (UInt32 j = 0; j < apNode->GetArrayCount(); j++)
        {
            NiTriBasedGeom* pGeometry = (NiTriBasedGeom*)apNode->GetAt(j);
            if (!pGeometry || !pGeometry->GetModelData() || !apBipedAnim->m_pRequester || !apBipedAnim->m_pRequester->GetObjectReference()
                || apBipedAnim->m_pRequester->GetObjectReference()->GetFormType() != NPC__ID)
                continue;
            TESNPC* pnpc = (TESNPC*)apBipedAnim->m_pRequester->GetObjectReference();
            FR2MatrixVTC<float> fgcoord[2][2];
            NiPointer<NiObject> spData((NiObject*)pGeometry->GetModelData()->CreateDeepCopy());
            pGeometry->SetModelData((NiGeometryData*)(NiObject*)spData);
            pnpc->GetFaceCoord(fgcoord);
            if (!BSFaceGenManager::GetUseFaceGenHeads() || pfgmodel->ApplyCoordinateToExistingMesh((FaceGenData*)fgcoord, pGeometry, 1.0f, 0))
            {
                NiMatrix3 rot;
                rot.MakeYRotation(-1.5707964f);
                pGeometry->SetRotate(pGeometry->m_kLocal.m_Rotate * rot);
            }
        }
    }
#endif
    if (pparentObj)
    {
        ((NiNode*)pparentObj)->AttachChild(apNode, true);
        NiAVObject* pscabardObj = (NiAVObject*)BSUtilities::GetObjectByName(apNode, "Scb");
        if (pscabardObj)
        {
            ((NiNode*)pparentObj)->AttachChild(pscabardObj, true);
            bhkNiCollisionObject::EnableCollision(pparentObj, true);
            pscabardObj->UpdateProperties();
            pscabardObj->UpdateEffects();
            apNode->CompactChildArray();
        }
    }
    bhkWorld::KillHavok(apNode, true, true);
}

class NiAVObject;
class TESObjectREFR;

// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00477E90 XB1.2.1 ? PC1.2 0x00477DA0 PC1.1 0x00470D90 PC1.0 0x00470E50 XB1.0 ?.
BIPOBJECT* BipedAnim::FindBipObject(TESForm* apObj)
{
    if (apObj)
    {
        for (SInt32 m = 0; m < 16; m++)
        {
            if (object[m].pParent == apObj)
                return &object[m];
        }
        return 0;
    }
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047AB90 XB1.2.1 0x821A2EF0 PC1.2 0x0047A9D0 PC1.1 0x00472110 PC1.0 0x004721D0 XB1.0 ?.
void BipedAnim::InitNaked(TESRace* apRace, SEX aeSex)
{
    if (!apRace)
        return;
    BIPOBJECT* pSaved = (BIPOBJECT*)g_aucSavedBipObjects;
    for (SInt32 i = 0; i < 16; i++)
    {
        pSaved[i] = object[i];
        memset(&object[i], 0, sizeof(BIPOBJECT));
    }
    for (SInt32 j = 0; j < 5; j++)
    {
        SInt32 iSlot = objToBone[g_aiRaceBodyPartSlots[j]];
        if (iSlot == -1 || (bone[iSlot].cFlags & 1))
        {
            TESModel* pPartModel = apRace->GetPartModel(aeSex, (BIPED_OBJECT)g_aiRaceBodyPartSlots[j]);
#ifdef VIBLIVION_OBSE
            TESNPC* pNPC = m_pRequester ? dynamic_cast<TESNPC*>((TESForm*)m_pRequester->GetObjectReference()) : 0;
            pPartModel = OBSEHooks::BodyModel(pNPC, g_aiRaceBodyPartSlots[j], pPartModel);
#endif
            SetBipedPart(apRace, pPartModel, (BIPED_OBJECT)g_aiRaceBodyPartSlots[j]);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00478DB0 XB1.2.1 ? PC1.2 0x00478BF0 PC1.1 0x00471C80 PC1.0 0x00471D40 XB1.0 ?.
void BipedAnim::RemoveBipedAmmo()
{
    RemovePart(&object[12], true, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00478DD0 XB1.2.1 ? PC1.2 0x00478C10 PC1.1 0x00471CA0 PC1.0 0x00471D60 XB1.0 ?.
void BipedAnim::RemoveBipedShield()
{
    RemovePart(&object[13], true, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00478180 XB1.2.1 ? PC1.2 0x00477FF0 PC1.1 0x00470DD0 PC1.0 0x00470E90 XB1.0 ?.
NiNode* BipedAnim::GetBipedTorchClone()
{
    TESForm* item = object[14].pParent;
    if (item && item->GetFormType() == LIGH_ID)
        return (NiNode*)object[14].pPartClone;
    return 0;
}

// Undo the sheath transform only when the torch can return to the hand.
// On skeletons without a Torch bone the original parent must keep it alive.
void BipedAnim::RestoreTorch(NiAVObject* apTorch, NiNode* apFallback)
{
    NiNode* hand = GetParentBone(BIPED_BONE_TORCH);
    if (hand)
    {
        apTorch->SetTranslate(NiPoint3::ZERO);
        apTorch->SetRotate(NiMatrix3::IDENTITY);
    }
    (hand ? hand : apFallback)->AttachChild(apTorch, true);
}

static NiAVObject* FindNamedChild(NiNode* apBone, const char* apName)
{
    if (apBone)
    {
        for (UInt32 i = 0; i < apBone->GetArrayCount(); ++i)
        {
            NiAVObject* child = apBone->GetAt(i);
            if (child && child->GetName() && !strcmp(child->GetName(), apName))
                return child;
        }
    }
    return 0;
}

// TESObjectREFR::AttachWeapon names the clone when there is no biped slot.
NiAVObject* BipedAnim::FindNamedWeapon(NiNode* apBone, TESObjectWEAP* apWeapon)
{
    if (apWeapon->GetWeaponType() == WEAPON_MARKSMAN_BOW)
        return FindAttachedBow(apBone);
    char name[32];
    sprintf(name, "Weapon (%08X)", apWeapon->GetFormID());
    return FindNamedChild(apBone, name);
}

NiAVObject* BipedAnim::FindAttachedBow(NiNode* apBone)
{
    return FindNamedChild(apBone, "Bow");
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478E80 XB1.2.1 ? PC1.2 0x00478CC0 PC1.1 0x00471D50 PC1.0 0x00471E10 XB1.0 ?.
void BipedAnim::RemoveBipedRing(bool abLeft)
{
    RemovePart(&object[abLeft ? 7 : 6], true, 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00478EA0 XB1.2.1 ? PC1.2 0x00478CE0 PC1.1 0x00471D80 PC1.0 0x00471E40 XB1.0 ?.
void BipedAnim::RemoveBipedAmulet()
{
    RemovePart(&object[8], true, 0);
}

// Wears an amulet in the amulet slot and, unless a worn item hides amulets or the player is in first person,
// attaches its model.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047B9A0 XB1.2.1 0x821A47D0 PC1.2 0x0047B7E0 PC1.1 0x004749C0 PC1.0 0x00474A50 XB1.0 ?.
void BipedAnim::AttachBipedAmulet(TESObjectCLOT* apAmulet)
{
    if (!apAmulet || apAmulet->GetFormType() != CLOT_ID)
        return;
    RemovePart(&object[8], true, 0);
    apAmulet->AddToBiped(this, (SEX)(((TESActorBase*)m_pRequester->GetObjectReference())->GetSex()), BO_NONE);
    if (!object[8].pPart)
        return;
    if (GetSlotHidden(BO_AMULET))
        return;
    if (m_pRequester == pPlayer && pPlayer->Is1stPersonBiped(this))
        return;
    NiNode* pNode = pModelLoader->LoadFile(object[8].pPart->GetModel(), true, NiBSLODNode::LOD_MULT_ACTORS, 1);
    BSCloningProcess cloneData(1.0f);
    NiNode* pclone = (NiNode*)pNode->Clone(cloneData);
    NiAVObject* ppartClone = 0;
    if (pclone)
    {
        if (NiRTTI::IsObjectOfRTTIType(&BSFadeNode::ms_RTTI, pclone))
            ((BSFadeNode*)pclone)->SetLODMultType(NiBSLODNode::LOD_MULT_ACTOR_BODY_PART);
        pclone->RemoveExtraData("REF");
        pclone->m_kLocal.m_Translate = NiPoint3::ZERO;
        pclone->m_kLocal.m_Rotate = NiMatrix3::IDENTITY;
        ppartClone = ApplySkinnedObjects(pclone, BO_AMULET, 0, 0);
        if (!ppartClone)
        {
            ppartClone = pclone;
            AttachToParent((NiNode*)(NiAVObject*)m_pRequester->m_spData3D, pclone, 0, this, BO_AMULET, 0);
        }
        BSStringT<char> newName;
        newName.SPrintF("%s %s (%08X)", bipedObjectName[8], object[8].pParent->GetFormEditorID(), object[8].pParent->GetFormID());
        ppartClone->SetName(newName.m_data);
        if (object[8].bSkinned)
        {
            NiMatrix3 rot = ppartClone->m_kLocal.m_Rotate;
            ppartClone->m_kLocal.m_Rotate = m_pRequester->MultipleMatrixByRace(rot, true);
        }
    }
    object[8].pPartClone = ppartClone;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00470DF0 PC1.0 0x00470EB0 XB1.0 ?.
void BipedAnim::QueueHelmetLoad(UInt8 aucPriority)
{
    if (object[1].pPart && object[1].pPart != (TESModel*)-1)
        BSFaceGenManager::AddHeadToQueue(m_pRequester, this, aucPriority, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00471110 PC1.0 0x004711B0 XB1.0 ?.
void BipedAnim::QueueBipedParts(UInt8 aucPriority)
{
    TESNPC* pnpc = dynamic_cast<TESNPC*>(m_pRequester->GetObjectReference());
    if (pnpc)
    {
        for (SInt32 n = 0; n < 16; n++)
        {
            TESModel* pModel = object[n].pPart;
            if (pModel && pModel != (TESModel*)-1)
            {
                if (n == 1 && m_pRequester != pPlayer && bLoadHelmetsInBackground.uValue.b && BSFaceGenManager::GetUseFaceGenHeads() && BSFaceGenManager::GetUseMultiThreading())
                    QueueHelmetLoad(aucPriority);
                else
                    pModelLoader->QueueModelRecord(pModel, NiBSLODNode::LOD_MULT_ACTORS, aucPriority, 0, true, m_pRequester, false);
            }
        }
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004788E0 XB1.2.1 0x821A4D10 PC1.2 0x00478720 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedHelmet> BipedAnim::QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    NiPointer<QueuedHelmet> spqueuedHelmet;
    TESNPC* pnpc = dynamic_cast<TESNPC*>(m_pRequester->GetObjectReference());
    if (pnpc)
    {
        for (SInt32 n = 0; n < 16; n++)
        {
            TESModel* pModel = object[n].pPart;
            if (pModel && pModel != (TESModel*)-1)
            {
                if (n == 1 && bLoadHelmetsInBackground.uValue.b && BSFaceGenManager::GetUseFaceGenHeads() && BSFaceGenManager::GetUseMultiThreading())
                    spqueuedHelmet = QueueHelmetLoad(aePriority, apParent);
                else
                    pModelLoader->QueueModel(pModel, aePriority, apParent, NiBSLODNode::LOD_MULT_ACTORS, false, true, false);
            }
        }
    }
    return spqueuedHelmet;
}

// Rebuilds the models of the worn parts: a part whose model is kept from before gets its saved node back, every
// other worn part is loaded, cloned and attached to the skeleton (the helmet takes the FaceGen shape of the head),
// then the actor's properties and effects are updated.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047BC40 XB1.2.1 0x821A4E78 PC1.2 0x0047BA80 PC1.1 0x00474C50 PC1.0 0x00474CE0 XB1.0 ?.
void BipedAnim::LoadBipedParts()
{
    bool bfirstPerson = false;
    if (m_pRequester == pPlayer && pPlayer->Is1stPersonBiped(this))
        bfirstPerson = true;
    if (bBipedAnimUpdateSkins)
        BSFaceGenManager::ClearBodyTexturesFromPalette(m_pRequester->GetObjectReference()->GetFormID());
    BIPOBJECT* pSaved = (BIPOBJECT*)g_aucSavedBipObjects;
    // (Original Oblivion Bug) Defer ForceWeaponDrawnSheathed until after slot 14
    // (BO_TORCH) has been restored from g_aucSavedBipObjects or removed. Otherwise,
    // calling it at n == 9 sees GetBipedTorchClone() == 0 while the saved torch
    // is still on the Torch bone, reparenting the torch onto BackWeapon where
    // weapon cleanup later destroys it and leaves object[14].pPartClone dangling.
    bool bUpdateWeaponDraw = false;
    for (BIPED_OBJECT n = (BIPED_OBJECT)0; n < 16; n = (BIPED_OBJECT)(n + 1))
    {
        if (object[n].pPart && object[n].pPart == pSaved[n].pPart)
        {
            bool bcreateClone = false;
            object[n] = pSaved[n];
            pSaved[n] = BIPOBJECT();
            switch (n)
            {
            case 6:
            case 7:
            case 8:
                if (!GetSlotHidden(n))
                {
                    if (!object[n].pPartClone)
                        bcreateClone = true;
                }
                else
                {
                    RemovePart(&object[n], false, 0);
                    continue;
                }
            }
            if (bBipedAnimUpdateSkins)
            {
                NiNode* pNode = NiDynamicCast(NiNode, object[n].pPartClone);
                if (pNode)
                {
                    for (UInt32 j = 0; j < pNode->GetArrayCount(); j++)
                        AdjustSkinComplexion(pNode->GetAt(j));
                }
            }
            if (object[n].bSkinned && object[n].pPartClone)
            {
                NiMatrix3 matrot = NiMatrix3::IDENTITY;
                object[n].pPartClone->SetRotate(m_pRequester->MultipleMatrixByRace(matrot, true));
            }
            if (!bcreateClone)
                continue;
        }
        else
            // Also clear the saved form and model when there was no clone.
            RemovePart(&pSaved[n], true, 0);
        if (n >= 6 && n <= 8 && GetSlotHidden(n))
            continue;
        if (!object[n].pPart || object[n].pPart == (TESModel*)-1)
            continue;
        if (bfirstPerson)
        {
            switch (n)
            {
            case 2:
            case 4:
            case 6:
            case 7:
            case 9:
            case 12:
            case 13:
            case 14:
                break;
            default:
                continue;
            }
        }
        if (n == 1)
        {
            if (m_pRequester != pPlayer && !object[1].pPartClone && bLoadHelmetsInBackground.uValue.b && BSFaceGenManager::GetUseFaceGenHeads() && BSFaceGenManager::GetUseMultiThreading())
            {
                QueueHelmetLoad(IO_TASK_PRIORITY_CRITICAL, 0);
                continue;
            }
        }
        else if (n == 14 && m_pRequester && ((Actor*)m_pRequester)->GetCurrentAIProcess())
            ((Actor*)m_pRequester)->GetCurrentAIProcess()->StartTorchSound((Actor*)m_pRequester);
        BIPED_BONE boneIndex = (BIPED_BONE)objToBone[n];
        NiNode* pLoaded = pModelLoader->LoadFile(object[n].pPart->GetModel(), true, NiBSLODNode::LOD_MULT_ACTORS, 1);
        BSCloningProcess cloneData(1.0f);
        NiPointer<NiObject> spdeepCopy;
        NiObject* pClone;
        if (HasMorpherController(pLoaded))
        {
            spdeepCopy = tes->CreateDeepCopySameTextures(pLoaded, cloneData);
            pClone = spdeepCopy;
        }
        else
            pClone = pLoaded->Clone(cloneData);
        if (pClone)
        {
            if (NiObject::IsKindOf(&BSFadeNode::ms_RTTI, pClone))
                ((BSFadeNode*)pClone)->SetLODMultType(NiBSLODNode::LOD_MULT_ACTOR_BODY_PART);
            ((NiNode*)pClone)->RemoveExtraData("REF");
            ((NiNode*)pClone)->SetTranslate(NiPoint3::ZERO);
            ((NiNode*)pClone)->SetRotate(NiMatrix3::IDENTITY);
            NiAVObject* pobj = ApplySkinnedObjects((NiNode*)pClone, n, bfirstPerson, 0);
            if (!pobj)
            {
                NiAVObject* ppartClone = (NiAVObject*)pClone;
                pobj = ppartClone;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.2 change: the helmet FaceGen morph is applied here instead of in AttachToParent.
                BSFaceGenModel* pfgmodel;
                if (n == 1 && (pfgmodel = LoadHelmetFaceGen()) != 0)
                {
                    NiNode* pNode = (NiNode*)pClone;
                    for (UInt32 j = 0; j < pNode->GetArrayCount(); j++)
                    {
                        NiTriBasedGeom* pGeometry = (NiTriBasedGeom*)pNode->GetAt(j);
                        if (!pGeometry || !pGeometry->GetModelData() || !m_pRequester || !m_pRequester->GetObjectReference()
                            || m_pRequester->GetObjectReference()->GetFormType() != NPC__ID)
                            continue;
                        TESNPC* pnpc = (TESNPC*)m_pRequester->GetObjectReference();
                        FR2MatrixVTC<float> fgcoord[2][2];
                        NiPointer<NiObject> spdata((NiObject*)pGeometry->GetModelData()->CreateDeepCopy());
                        pGeometry->SetModelData((NiGeometryData*)(NiObject*)spdata);
                        pnpc->GetFaceCoord(fgcoord);
                        if (!BSFaceGenManager::GetUseFaceGenHeads() || pfgmodel->ApplyCoordinateToExistingMesh((FaceGenData*)fgcoord, pGeometry, 1.0f, 0))
                        {
                            NiMatrix3 rot;
                            rot.MakeYRotation(-1.5707964f);
                            pGeometry->SetRotate(pGeometry->m_kLocal.m_Rotate * rot);
                        }
                    }
                }
#endif
                AttachToParent(root, (NiNode*)pClone, 0, this, n, 0);
                if (!pSaveLoadGame->GetLoading() && n == 9 && ((Actor*)m_pRequester)->GetCurrentAIProcess())
                    bUpdateWeaponDraw = true;
            }
            {
                BSStringT<char> newName;
                newName.SPrintF("%s %s (%08X)", bipedObjectName[n], object[n].pParent->GetFormEditorID(),
                object[n].pParent->GetFormID());
                pobj->SetName(newName.m_data);
                if (object[n].bSkinned)
                {
                    NiMatrix3 matrot = pobj->m_kLocal.m_Rotate;
                    pobj->SetRotate(m_pRequester->MultipleMatrixByRace(matrot, true));
                }
                AddFlames(pLoaded, (NiNode*)pClone, n, m_pRequester);
                if (n == 14 && m_pRequester == pPlayer)
                {
                    if (pPlayer->GetExtra()->GetLight())
                    {
                        NiPointLight* pLight = pPlayer->GetExtra()->GetLight()->spLight;
                        pPlayer->SetLightPointer(pLight, pPlayer->Is1stPersonBiped(this));
                    }
                    else
                        pPlayer->SetLightPointer(0, pPlayer->Is1stPersonBiped(this));
                }
                if (!object[n].bSkinned && pobj->IsNode())
                {
                    NiNode* pparent = pobj->GetParent();
                    if (boneIndex == -1)
                    {
                        Warning("The biped part '%s' should be skinned for '%s'.", object[n].pPart->GetModel(),
                            m_pRequester->GetFullName());
                        if (pparent)
                            pparent->DetachChild(pobj);
                        else
                            NiPointer<NiAVObject> spDrop = pobj;
                        pobj = 0;
                    }
                    else if (pparent)
                    {
                        if (boneIndex == 3 && pPlayer == m_pRequester && !bfirstPerson)
                        {
                            BSStringT<char> fullIconPath;
                            fullIconPath.SPrintF("\\%s\\%s", "Icons", TESTexture::GetTextureName(object[n].pParent, false), pPlayer);
                            Interface::SetHUDWeaponIcon(fullIconPath.m_data);
                        }
                    }
                    else if (bone[boneIndex].pParent)
                        bone[boneIndex].pParent->AttachChild(pobj, true);
                    else if (pparent)
                        root->AttachChild(pobj, true);
                }
                object[n].pPartClone = pobj;
            }
        }
    }
    if (bUpdateWeaponDraw && ((Actor*)m_pRequester)->GetCurrentAIProcess())
    {
        Actor* pactor = (Actor*)m_pRequester;
        if (pactor == pPlayer && pPlayer->GetBiped(true) == this)
        {
            pactor->GetCurrentAIProcess()->ForceWeaponDrawnSheathed(pactor->IsWeaponDrawn(), this, pPlayer->GetAnimation(true),
                pactor);
        }
        else
        {
            pactor->GetCurrentAIProcess()->ForceWeaponDrawnSheathed(pactor->IsWeaponDrawn(), this,
                pactor->TESObjectREFR::GetAnimation(), pactor);
        }
    }
    m_pRequester->m_spData3D->UpdateProperties();
    m_pRequester->m_spData3D->UpdateEffects();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004781D0 XB1.2.1 ? PC1.2 0x00478040 PC1.1 - PC1.0 - XB1.0 ?.
NiPointer<QueuedHelmet> BipedAnim::QueueHelmetLoad(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    if (object[1].pPart && object[1].pPart != (TESModel*)-1)
        return pModelLoader->QueueHelmet(this, aePriority, apParent);
    return NiPointer<QueuedHelmet>(NULL);
}

// Gives a "skin" geometry the race skin texture (and normal map) of the body part its name starts with.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsPPLightingShaderType(BSShaderProperty* pProperty)
{
    return pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 5 && (SInt32)pProperty->GetShaderPropertyType() <= 10;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047AC20 XB1.2.1 0x821A7120 PC1.2 0x0047AA60 PC1.1 0x004728D0 PC1.0 0x00472960 XB1.0 ?.
void BipedAnim::AdjustSkinComplexion(NiAVObject* apObj)
{
    if (!apObj || !apObj->IsGeometry())
        return;
    NiMaterialProperty* pMaterial = (NiMaterialProperty*)apObj->GetProperty(NiProperty::MATERIAL);
    NiProperty* pTexturing = apObj->GetProperty(NiProperty::TEXTURING);
    if (!pMaterial || !pMaterial->GetName() || _stricmp(pMaterial->GetName(), "skin"))
        return;
    FR2MatrixVTC<float> facecoord[2][2];
    TESNPC* pNPC = dynamic_cast<TESNPC*>(m_pRequester->GetObjectReference());
    NiPointer<NiTexture> spTexture;
    NiPointer<NiTexture> spNormal;
    const char* pName = apObj->GetName();
    const char* apParts[6] = { "UpperBody", "LowerBody", "Hand", "Foot", "Arms", "Tail" };
    SInt32 iSlot = 3;
    SInt32 i;
    for (i = 0; i < 6; i++)
        if (!_strnicmp(pName, apParts[i], strlen(apParts[i])))
            break;
    switch (i)
    {
    case 0:
        iSlot = 2;
        break;
    case 1:
        iSlot = 3;
        break;
    case 2:
        iSlot = 4;
        break;
    case 3:
        iSlot = 5;
        break;
    case 4:
        iSlot = 2;
        break;
    case 5:
        iSlot = 15;
        break;
    default:
        Warning("Bad skin name '%s' on '%s'.", pName, apObj->GetParent()->GetName());
        break;
    }
    bool bFail = false;
    if (pNPC)
    {
        pNPC->GetFaceCoord(facecoord);
        if (!pNPC->GetRace()->GetBodyTexture(spTexture, spNormal, pNPC, (BIPED_OBJECT)iSlot))
        {
            const char* pRaceName = pNPC->GetRace()->GetFullName();
            const char* pPart = bipedObjectName[iSlot];
            const char* pSex = sexName[pNPC->GetSex()];
            Warning("Missing '%s' race texture for '%s' in race '%s'.", pSex, pPart, pRaceName);
            bFail = true;
        }
    }
    if (!bFail)
    {
    if (pTexturing)
        {
            NiTexturingProperty* pClone = (NiTexturingProperty*)pTexturing->Clone();
            pClone->SetBaseTexture(spTexture);
            apObj->RemoveProperty(6);
            apObj->AttachProperty(pClone);
        }
        else
        {
            BSShaderProperty* pProperty = (BSShaderProperty*)apObj->GetProperty(NiProperty::SHADE);
            BSShaderPPLightingProperty* pShader = IsPPLightingShaderType(pProperty) ? (BSShaderPPLightingProperty*)pProperty : 0;
            if (pShader)
            {
                pShader->SetDiffuseTexture(0, spTexture);
                NiSourceTexture* pSource = NiDynamicCast(NiSourceTexture, (NiTexture*)spTexture);
                char pfilename[0x104];
                const char* pSrcName = 0;
                if (pSource)
                    pSrcName = pSource->GetPlatformSpecificFilename();
                BSShaderManager::GetModifiedTextureFilename(pfilename, pSrcName, "_n");
                if (pfilename[0])
                {
                    NiPointer<NiTexture> spMap = BSShaderManager::GetTexture(pfilename, 1, 1);
                    if (spMap)
                        pShader->SetNormalTexture(0, spMap);
                }
                pShader->SetDiffuseTexture(1, spNormal);
                pShader->SetNormalTexture(1, BSFaceGenManager::GetDefaultDetailModulationTexture());
                static_cast<BSShaderProperty*>(pShader)->ulFlags |= 0x400;
                pShader->iLastRenderPassState = 0;
            }
            else
            {
                NiTexturingProperty* pNew = new NiTexturingProperty;
                pNew->SetBaseTexture(spTexture);
                apObj->AttachProperty(pNew);
    
        }
    }
}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESBipedModelForm::GetHideSlot(HIDDEN_SLOT aeSlot)
{
    return (this->bipedModelData.sFlags & aeSlot) != 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047B5B0 XB1.2.1 0x821A5B38 PC1.2 0x0047B3F0 PC1.1 0x00474480 PC1.0 0x00474510 XB1.0 ?.
NiAVObject* BipedAnim::ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson, BSFaceGenModel* apfgModel)
{
    NiNode* pnode = !apClone ? 0 : (apClone->IsKindOf(&NiBSLODNode::ms_RTTI) ? (NiNode*)apClone : 0);
    NiPointer<NiNode> spnode;
    if (!apClone)
        return 0;
    bool bSkinned = Animation::FindSkinnedNode(apClone);
    object[aeBipedObject].bSkinned = bSkinned;
    if (!root)
        return apClone;
    NiAVObject* pclone;
    if (bSkinned)
    {
        NiPointer<NiNode> spAttach;
        if (pnode)
            spAttach = pnode;
        else
            spAttach = new NiNode(0);
        NiNode* pAttach = spAttach;
        pAttach->SetTranslate(NiPoint3::ZERO);
        pAttach->SetRotate(NiMatrix3::IDENTITY);
        NiNode* pparent = (NiNode*)BSUtilities::GetObjectByName(root, "SkinAttachment");
        if (pparent)
            pparent->AttachChild(pAttach, true);
        else
            root->GetParent()->AttachChild(pAttach, true);
        if (pnode)
        {
            for (SInt32 i = 0; i < pnode->GetArrayCount(); i++)
                AttachSkinnedObject((NiNode*)pnode->GetAt(i), 0, aeBipedObject, abFirstPerson, apfgModel);
        }
        else
            AttachSkinnedObject(apClone, pAttach, aeBipedObject, abFirstPerson, apfgModel);
        pclone = pAttach;
        if (pAttach != apClone)
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        {
            // Frees the source model when nothing else holds it.
            NiPointer<NiAVObject> spclone = apClone;
        }
#else
            delete apClone; // 1.0/1.1 delete the source model outright
#endif
    }
    else
        pclone = 0;
    return pclone;
}

// Skins the geometry of a loaded biped part to this skeleton and attaches it under apParent. Non-geometry
// children (and, when asked, the upper body) are dropped; a helmet with FaceGen data morphs the part mesh.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047B090 XB1.2.1 0x821A5D60 PC1.2 0x0047AED0 PC1.1 0x00473F70 PC1.0 0x00474000 XB1.0 ?.
void BipedAnim::AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson, BSFaceGenModel* apfgModel)
{
    BSFaceGenModel* pfgmodel = 0;
#ifdef VIBLIVION
    BindPartBones(root, apNode);
#endif
    apNode->CompactChildArray();
    if (aeBipedObject == BO_HAIR)
        pfgmodel = apfgModel ? apfgModel : LoadHelmetFaceGen();
    apNode->m_kLocal.m_Translate = NiPoint3::ZERO;
    if (apParentNode)
        apParentNode->m_kLocal.m_Translate = NiPoint3::ZERO;
    for (SInt32 i = 0; i < apNode->GetArrayCount(); i++)
    {
        NiAVObject* pobj = apNode->GetAt(i);
        if (pobj && !pobj->IsGeometry())
        {
            apNode->DetachChild(pobj);
            continue;
        }
        if (abFirstPerson && !_strnicmp(pobj->GetName(), bipedObjectName[2], strlen(bipedObjectName[2])))
        {
            apNode->DetachChild(pobj);
            continue;
        }
        NiTriBasedGeom* pGeometry = (NiTriBasedGeom*)pobj;
#ifndef VIBLIVION
        NiSkinInstance* pskin = pGeometry->GetSkinInstance();
#endif
        if (pGeometry->GetModelData() && pGeometry->GetSkinInstance() && pfgmodel)
        {
            if (m_pRequester)
            {
                if (!(!m_pRequester->GetObjectReference() || m_pRequester->GetObjectReference()->GetFormType() != NPC__ID))
                {
                    {
                        TESNPC* pnpc = (TESNPC*)m_pRequester->GetObjectReference();
                        FR2MatrixVTC<float> fgcoord[2][2];
                        NiPointer<NiObject> spdata((NiObject*)pGeometry->GetModelData()->CreateDeepCopy());
                        pGeometry->SetModelData((NiGeometryData*)(NiObject*)spdata);
                        if (pGeometry->GetSkinInstance() && pGeometry->GetSkinInstance()->GetSkinPartition())
                        {
                            NiPointer<NiObject> spskinPartition((NiObject*)pGeometry->GetSkinInstance()->GetSkinPartition()->CreateDeepCopy());
                            pGeometry->SetSkinInstance((NiSkinInstance*)pGeometry->GetSkinInstance()->Clone());
                            pGeometry->GetSkinInstance()->SetSkinPartition((NiSkinPartition*)(NiObject*)spskinPartition);
                        }
                        pnpc->GetFaceCoord(fgcoord);
                        if (BSFaceGenManager::GetUseFaceGenHeads())
                            pfgmodel->ApplyCoordinateToExistingMesh((FaceGenData*)fgcoord, pGeometry, 1.0f, 0);
                    }
                }
            }
        }
        AdjustSkinComplexion(pobj);
#ifdef VIBLIVION
        // FaceGen may have replaced the skin with a clone.
        NiSkinInstance* pskin = pGeometry->GetSkinInstance();
#endif
        if (pskin)
        {
#ifndef VIBLIVION
            UInt32 ibonecount = pskin->GetSkinData()->GetBoneCount();
            NiAVObject* const* pbones = pskin->GetBones();
            for (UInt32 j = 0; j < ibonecount; j++)
            {
                NiAVObject* pnewBone = BSUtilities::GetObjectByName(root, pbones[j]->GetName());
                if (pnewBone)
                {
                    pskin->SetBone(j, pnewBone);
                    continue;
                }
                if (!_strnicmp(pobj->GetName(), pbones[j]->GetName(), strlen(pbones[j]->GetName())))
                    Warning("Bone '%s' not found for part '%s->%s'.\r\nMake sure all the vertices are skinned to a bone in Max.",
                        pbones[j]->GetName(), apNode->GetParent() ? apNode->GetParent()->GetName() : "NULL", apNode->GetName());
                else
                {
                    const char* pParentName = root->GetParent() ? root->GetParent()->GetName() : "NULL";
                    const char* pNodeName = apNode->GetName();
                    const char* pBoneName = pbones[j]->GetName();
                    Warning("Bone '%s' not found for part '%s'.\r\nRequested by '%s' model '%s'.", pBoneName, pNodeName, m_pRequester->GetFullName(), pParentName);
                }
            }
#endif
            if (apParentNode)
            {
                pskin->SetRootParent(apParentNode);
                apParentNode->AttachChild(pobj, true);
            }
        }
    }
    apNode->m_kChildren.Compact();
    apNode->m_kChildren.UpdateSize();
}

// Clones the helmet model for the face and resets its local transform.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004792F0 XB1.2.1 0x821A69D0 PC1.2 0x00479130 PC1.1 - PC1.0 - XB1.0 ?.
NiNode* BipedAnim::CloneHelmet(BSFaceGenModel* apfgModel, NiNode* apNode)
{
    if (!object[1].pPartClone && apfgModel && apNode)
    {
        BSCloningProcess cloneData(1.0f);
        NiPointer<NiAVObject> spdeepCopy;
        NiObject* pClone;
        if (HasMorpherController(apNode))
        {
            spdeepCopy = tes->CreateDeepCopySameTextures(apNode, cloneData);
            pClone = spdeepCopy;
        }
        else
            pClone = apNode->Clone(cloneData);
        if (pClone)
        {
            if (NiRTTI::IsObjectOfRTTIType(&BSFadeNode::ms_RTTI, pClone))
                ((BSFadeNode*)pClone)->SetLODMultType(NiBSLODNode::LOD_MULT_ACTOR_BODY_PART);
            ((NiAVObject*)pClone)->RemoveExtraData("REF");
            ((NiAVObject*)pClone)->SetTranslate(NiPoint3::ZERO);
            ((NiAVObject*)pClone)->SetRotate(NiMatrix3::IDENTITY);
            return (NiNode*)pClone;
        }
    }
    return 0;
}

// FUNCTION PC1.2.1 0x00478400 XB1.2.1 ? PC1.2 0x00478220 PC1.1 0x004718F0 PC1.0 0x00471990 XB1.0 ?.
NiTPointerMap<NiObject*, NiObject*>::NiTPointerMap(UInt32 hashSize)
    : NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>(hashSize)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047B7D0 XB1.2.1 0x821A6B40 PC1.2 0x0047B610 PC1.1 0x004746A0 PC1.0 0x00474730 XB1.0 ?.
void BipedAnim::AttachHelmet(BSFaceGenModel* apfgModel, NiNode* apNode)
{
    if (apfgModel && apNode)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the loaded helmet is attached directly instead of a clone.
        BSCloningProcess cloneData(1.0f);
        NiPointer<NiObject> spdeepCopy;
        NiObject* pClone;
        if (HasMorpherController(apNode))
        {
            spdeepCopy = tes->CreateDeepCopySameTextures(apNode, cloneData);
            pClone = spdeepCopy;
        }
        else
            pClone = apNode->Clone(cloneData);
        if (pClone)
        {
            if (NiObject::IsKindOf(&BSFadeNode::ms_RTTI, pClone))
                ((BSFadeNode*)pClone)->SetLODMultType(NiBSLODNode::LOD_MULT_ACTOR_BODY_PART);
            ((NiNode*)pClone)->RemoveExtraData("REF");
            ((NiNode*)pClone)->SetTranslate(NiPoint3::ZERO);
            ((NiNode*)pClone)->SetRotate(NiMatrix3::IDENTITY);
        }
        NiNode* pHelmet = (NiNode*)pClone;
#else
        NiNode* pHelmet = apNode;
#endif
        if (pHelmet)
        {
            bool b1st;
            SInt32 boneIndex = objToBone[1];
            b1st = false;
            if (m_pRequester == pPlayer && pPlayer->Is1stPersonBiped(this))
                b1st = true;
            NiAVObject* ppartClone = ApplySkinnedObjects(pHelmet, BO_HAIR, b1st, apfgModel);
            if (!ppartClone)
            {
                ppartClone = pHelmet;
                AttachToParent(root, pHelmet, 0, this, BO_HAIR, apfgModel);
            }
            BSStringT<char> newName;
            newName.SPrintF("%s %s (%08X)", bipedObjectName[1], object[1].pParent->GetFormEditorID(), object[1].pParent->GetFormID());
            ppartClone->SetName(newName.m_data);
            if (object[1].bSkinned)
            {
                NiMatrix3 rot = ppartClone->m_kLocal.m_Rotate;
                ppartClone->m_kLocal.m_Rotate = m_pRequester->MultipleMatrixByRace(rot, true);
            }
            BSXFlags* pFlags = (BSXFlags*)apNode->GetExtraData(BSXFlags::pTag);
            if (pFlags && pFlags->QFlame())
                TESObjectREFR::AddFlames(pHelmet);
            if (!object[1].bSkinned && ppartClone->IsNode())
            {
                if (bone[boneIndex].pParent)
                    bone[boneIndex].pParent->AttachChild(ppartClone, true);
                else if (ppartClone->GetParent())
                    root->AttachChild(ppartClone, true);
            }
            object[1].pPartClone = ppartClone;
        }
    }
    if (m_pRequester && m_pRequester->m_spData3D)
    {
        m_pRequester->m_spData3D->UpdateProperties();
        m_pRequester->m_spData3D->UpdateEffects();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00478290 XB1.2.1 0x821A75F8 PC1.2 0x00478100 PC1.1 0x00470E80 PC1.0 0x00470F40 XB1.0 ?.
bool BipedAnim::GetSlotHidden(BIPED_OBJECT aeBipedObject)
{
    UInt32 uiMask;
    switch (aeBipedObject)
    {
    case BO_RIGHT_RING:
    case BO_LEFT_RING:
        uiMask = 1;
        break;
    case BO_AMULET:
        uiMask = 2;
        break;
    default:
        return false;
    }
    for (SInt32 eslot = 0; eslot < 16; eslot++)
    {
        TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(object[eslot].pParent);
        if (pbipedModel && pbipedModel->GetHideSlot((TESBipedModelForm::HIDDEN_SLOT)uiMask))
            return true;
    }
    return false;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00472220 PC1.0 0x00472270 XB1.0 ?.
