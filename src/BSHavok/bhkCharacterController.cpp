// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterController.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkAvoidBox.h"
#include "BSHavok/bhkCharControllerShape.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/bhkCharacterState.h"
#include "BSHavok/bhkCharacterStateFlying.h"
#include "BSHavok/bhkCharacterStateInAir.h"
#include "BSHavok/bhkCharacterStateJumping.h"
#include "BSHavok/bhkCharacterStateOnGround.h"
#include "BSHavok/bhkCharacterStateProjectile.h"
#include "BSHavok/bhkCharacterStateSwimming.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSBound.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkClosestCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/Convex/hkConvexShape.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/Phantom/hkSimpleShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/util/hkCollideCapsuleUtil.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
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
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/PlayerPhysics.h"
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
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Misc/SceneGraph.h"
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
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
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
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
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
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSHavok/bhkCharacterProxy.h"
#include <hkdynamics/Phantom/hkPhantom.h>
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include <hkvisualize/shape/hkDisplayCapsule.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>

// GLOBAL PC1.2.1 0x00BA7A60 XB1.2.1 ? PC1.2 0x00B9C460 PC1.1 0x00B623E0 PC1.0 0x00B488AC XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fJumpMoveBase;

// GLOBAL PC1.2.1 0x00B2E778 XB1.2.1 ? PC1.2 0x00B24590 PC1.1 0x00AE6154 PC1.0 0x00AD0B44 XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fJumpFallVelocityMin = 700.0f;

// GLOBAL PC1.2.1 0x00B2E780 XB1.2.1 ? PC1.2 0x00B24598 PC1.1 0x00AE615C PC1.0 0x00AD0B4C XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fCalculatePitchTimeOut = 5.0f;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterController::ClearManifold()
{
    hkCharacterProxy* pproxy = **this;
    if (pproxy)
        const_cast<hkArray<hkRootCdPoint>&>(pproxy->getManifold()).m_size = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0060D910 XB1.2.1 0x8239EC38 PC1.2 0x0060D750 PC1.1 0x005FD4D0 PC1.0 0x005FD5A0 XB1.0 ?.
UInt32 bhkCharacterController::QCinfoSize()
{
    return 0xB0;
}

// Child "bhkColDisp" of the first child node of the controller's scene root, while the display flag (0x8000 of +0x1F4) is set;
// clears the flag when it is not found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00891160 XB1.2.1 0x8279A118 PC1.2 0x006E9570 PC1.1 0x00719DA0 PC1.0 0x0071B080 XB1.0 ?.
NiAVObject* bhkCharacterController::FindDisplayGeometry()
{
    NiAVObject* pResult = 0;
    if (iFlags & DEBUGDISP)
    {
        if (spShapePhantom)
        {
            NiAVObject* pRoot = spShapePhantom->GetAVObject(0);
            if (pRoot)
            {
                NiNode* pnode = pRoot->IsNode();
                if (pnode)
                {
                    NiNode* pDisplay = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI, pnode->m_kChildren.m_usSize <= 0 ? 0 : (NiAVObject*)pnode->m_kChildren.m_pBase[0]);
                    if (pDisplay)
                    {
                        for (UInt32 I = pDisplay->GetArrayCount(); I;)
                        {
                            I--;
                            NiAVObject* pav = pDisplay->GetAt(I);
                            if (pav && pav->GetName() && !_stricmp(pav->GetName(), "bhkColDisp"))
                            {
                                pResult = pav;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (!pResult)
            ClearFlag(DEBUGDISP);
    }
    return pResult;
}

// Moves the capsule radius toward the target (+0x3A8) at 5 units per second, shifting both end points so the outer extent
// stays put; settles the shape type once the radius and the size (+0x3A0) agree.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCapsuleShape::SetVertex(SInt32 aiInd, const hkVector4& arExt)
{
    hkCapsuleShape* pCapsule = (hkCapsuleShape*)phkObject;
    if (pCapsule)
    {
        if (aiInd)
        {
            pCapsule->setVertex(1, arExt);
            pCapsule->m_vertexB(3) = pCapsule->getRadius();
        }
        else
        {
            pCapsule->setVertex(0, arExt);
            pCapsule->m_vertexA(3) = pCapsule->getRadius();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkConvexShape::SetRadius(float afRadius)
{
    if (phkObject)
        ((hkCapsuleShape*)phkObject)->setRadius(afRadius);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00894C70 XB1.2.1 0x8279DB48 PC1.2 0x006ED0C0 PC1.1 0x0071D910 PC1.0 0x0071EBF0 XB1.0 ?.
void bhkCharacterController::ChangeSize(float afTime)
{
    if (eSize != CS_SIZING)
        return;
    float fadjRad;
    bhkCapsuleShape* pcs = (bhkCapsuleShape*)NiObject::DynamicCast(&bhkCapsuleShape::ms_RTTI, spShapes[0]);
    if (pcs)
    {
        if (QQuickSimulate())
            afTime = 100.0f;
        hkCapsuleShape* pCapsule = (hkCapsuleShape*)pcs->GethkObject();
        float fcurRad = pcs->GetRadius();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fraddiff = afTime * 5.0f;
#else
        float fraddiff = afTime * 5.0;
#endif
        if (fcurRad > fDestRadius)
        {
            float fNew = fcurRad - fraddiff;
            if (fNew <= fDestRadius)
            {
                fraddiff = fDestRadius - fcurRad;
                fadjRad = fDestRadius;
            }
            else
            {
                fraddiff = -fraddiff;
                fadjRad = fNew;
            }
        }
        else
        {
            float fNew = fcurRad + fraddiff;
            if (fNew >= fDestRadius)
            {
                fraddiff = fDestRadius - fcurRad;
                fadjRad = fDestRadius;
            }
            else
                fadjRad = fNew;
        }
        hkVector4 top = pCapsule ? pCapsule->getVertex(0) : hkVector4Zero;
        hkVector4 bottom = pCapsule ? pCapsule->getVertex(1) : hkVector4Zero;
        top(2) = top(2) - fraddiff;
        bottom(2) = fraddiff + bottom(2);
        pcs->SetVertex(0, top);
        pcs->SetVertex(1, bottom);
        pcs->SetRadius(fadjRad);
    }
    else
        fadjRad = fDestRadius;
    if (fadjRad == fDestRadius)
    {
        if (fRadius == fadjRad)
        {
            if (eSizedShapeType != ST_INVALID)
            {
                SetShapeType(eSizedShapeType);
                eSizedShapeType = ST_INVALID;
            }
            eSize = CS_NORMAL;
        }
        else
            eSize = CS_SIZED;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00890720 XB1.2.1 ? PC1.2 0x006E8B10 PC1.1 0x00719430 PC1.0 0x0071A690 XB1.0 ?.
void bhkCharacterController::UpdateState()
{
    if (eWantState != HK_CHARACTER_MAX_STATE_ID)
    {
        m_currentState = (hkCharacterStateType)eWantState;
        eWantState = HK_CHARACTER_MAX_STATE_ID;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00890BA0 XB1.2.1 0x827994A8 PC1.2 0x006E8FB0 PC1.1 0x00719830 PC1.0 0x0071AAD0 XB1.0 ?.
bhkShape* bhkCharacterController::GetShape()
{
    return (SInt32)eShapeType < 2 ? spShapes[eShapeType] : NiPointer<bhkShape>(0);
}

// Unit-circle ring (8 directions) used by the character shape builders.
// GLOBAL PC1.2.1 0x00B2E788 XB1.2.1 ? PC1.2 0x00B245A0 PC1.1 0x00AE6164 PC1.0 0x00AD0B54 XB1.0 ?. Name src: inferred
float g_afRingCos[8] = { 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f, 0.0f, 0.7071f };
// GLOBAL PC1.2.1 0x00B2E7A8 XB1.2.1 ? PC1.2 0x00B245C0 PC1.1 0x0000000C PC1.0 0x0000000C XB1.0 ?. Name src: inferred
float g_afRingSin[8] = { 0.0f, 0.7071f, 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f };

bhkCapsuleShape* CreateCapsuleShape(const NiPoint3* apPointA, const NiPoint3* apPointB, float afRadius);

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkShape* MakeCapsule(const NiPoint3& arPointA, const NiPoint3& arPointB, float afRadius)
{
    bhkShape* pshape = new bhkCapsuleShape(arPointA, arPointB, afRadius);
    return pshape;
}

// Hull of a capsule-like character: bottom tip, a ring at the step height, a ring at the top and the top tip (Havok units).
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00893230 XB1.2.1 0x82799DB0 PC1.2 0x006EB640 PC1.1 0x0071BEB0 PC1.0 0x0071D190 XB1.0 ?.
bhkShape* MakeConvex(const NiPoint3& arTop, const NiPoint3& arBottom, float afRadius, float afStepHeight)
{
    float fRadius = afRadius * 0.1428767293691635f;
    hkArray<hkVector4> hullA;
    hullA.reserve(18);
    hkVector4 pnt;
    hkVector4 temp;
    pnt(0) = NI2HK(arBottom.x);
    pnt(1) = NI2HK(arBottom.y);
    pnt(2) = NI2HK(arBottom.z);
    pnt(2) -= fRadius;
    hullA.pushBack(pnt);
    pnt(2) = afStepHeight + 0.1f + pnt(2);
    for (UInt32 i = 0; i < 8; i++)
    {
        temp = pnt;
        temp(0) = g_afRingCos[i] * fRadius + temp(0);
        temp(1) = g_afRingSin[i] * fRadius + temp(1);
        hullA.pushBack(temp);
    }
    pnt(0) = NI2HK(arTop.x);
    pnt(1) = NI2HK(arTop.y);
    pnt(2) = NI2HK(arTop.z);
    pnt(2) += 0.5f * fRadius;
    for (UInt32 i = 0; i < 8; i++)
    {
        temp = pnt;
        temp(0) = g_afRingCos[i] * fRadius;
        temp(1) = g_afRingSin[i] * fRadius;
        hullA.pushBack(temp);
    }
    pnt(2) = pnt(2) + 0.5f * fRadius;
    hullA.pushBack(pnt);
    bhkConvexVerticesShape* ps = bhkCharControllerShape::CreateFromHull(hullA);
    return ps;
}

// Contact test for the alternate shape (+0x36C == 1): casts a horizontal ray from the controller's top point (raised by the radius at
// +0x248) back towards the contact, through the touched body's shape in its local space. Contacts more than a third of the radius
// above the top are rejected outright, hits on materials 15..29 are ignored, and the ray is drawn grey on a hit, red otherwise.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008919A0 XB1.2.1 0x8279AA58 PC1.2 0x006E9DB0 PC1.1 0x0071A530 PC1.0 0x0071B810 XB1.0 ?.
bool bhkCharacterController::NotConvexStep(const hkRootCdPoint& arPoint)
{
    const hkCollidable* pBodyA = arPoint.m_rootCollidableA;
    hkShapePhantom* pp = static_cast<hkShapePhantom*>(hkGetPhantom(pBodyA));
    const hkCollidable* pBodyB = arPoint.m_rootCollidableB;
    hkRigidBody* prb = hkGetRigidBody(pBodyB);
    bool bResult = true;
    if (pp && prb)
    {
        const hkShape* pcurShape = arPoint.m_rootCollidableB->getShape();
        hkShapeRayCastOutput rco;
        hkTransform hkt = prb->getTransform();
        hkShapeRayCastInput rci;
        rci.m_filterInfo = 0;
        rci.m_rayShapeCollectionFilter = 0;
        rco.m_hitFraction = 1.0f;
        hkVector4 kContact = arPoint.m_contact.getPosition();
        float fContactZ = kContact.getSimdAt(2);
        hkVector4 rayFrom;
        GetPositionNoMark(rayFrom);
        rayFrom(2) = fStepHeight + rayFrom(2);
        bool bAbove = false;
        float fheight = fContactZ - rayFrom.getSimdAt(2);
        if (fheight > 0.0f)
        {
            if (fheight > fStepHeight / 3.0f)
            {
                return true;
            }
            bAbove = true;
        }
        hkVector4 kDir;
        kDir.setSub4(rayFrom, kContact);
        kDir(2) = 0.0f;
        float fLength = fCastDepth;
        kDir.normalize3();
        hkVector4 rayTo = rayFrom;
        rayTo(0) = rayTo(0) - fLength * kDir.getSimdAt(0);
        rayTo(1) = rayTo(1) - kDir.getSimdAt(1) * fLength;
        rci.m_from.setTransformedInversePos(hkt, rayFrom);
        rci.m_to.setTransformedInversePos(hkt, rayTo);
        pcurShape->castRay(rci, rco);
        bResult = rco.hasHit();
        if (bResult)
        {
            bhkShape* pshape = bhkShape::Getbhk(pcurShape);
            if (pshape)
            {
                SInt32 emat;
                if (rco.m_shapeKey != 0xFFFFFFFF)
                {
                    bhkShapeCollection* pshapeCollection = pshape->FindShapeCollection();
                    if (pshapeCollection)
                        emat = pshapeCollection->QSubMaterial(rco.m_shapeKey);
                    else
                        emat = pshape->QMaterial();
                }
                else
                {
                    emat = pshape->QMaterial();
                }
                if (emat >= 15 && emat <= 29)
                {
                    bResult = false;
                }
            }
        }
        else if (bAbove)
        {
            bResult = true;
        }
        hkDebugDisplay::getInstance().displayLine(rayFrom, rayTo, rco.hasHit() ? 0xFF888888 : 0xFFFF0000, 0);
    }
    return bResult;
}

// GLOBAL PC1.2.1 0x00BA7A54 XB1.2.1 ? PC1.2 0x00B9C454 PC1.1 0x00B623D4 PC1.0 0x00B488A0 XB1.0 ?. Name src: OR PDB
hkCharacterStateManager* bhkCharacterControllerCinfo::pDefaultManager;

// Registers a freshly created state with the shared manager and drops the creation reference.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkRegisterCharacterState(hkCharacterState* apState, hkCharacterStateType aeType)
{
    bhkCharacterControllerCinfo::pDefaultManager->registerState(apState, aeType);
    apState->removeReference();
}

// Type location src: inferred.
struct bhkCinfoRefObject
{
    virtual void Destroy(bool abFree);
    LONG m_lRefs;  // Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00608AE0 XB1.2.1 ? PC1.2 0x00608910 PC1.1 0x005F85C0 PC1.0 0x005F8690 XB1.0 ?.
void bhkCharacterControllerCinfo::SetShape(bhkShape* apShape)
{
    spShape = apShape;
}

// Defaults for a character controller: a new collision group on layer 20, zero position/velocity and, on request, the shared state
// manager (created on first use with the six bhk states).
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00890C00 XB1.2.1 0x82799560 PC1.2 0x006E9010 PC1.1 0x00719890 PC1.0 0x0071AB60 XB1.0 ?.
bhkCharacterControllerCinfo::bhkCharacterControllerCinfo(bool abDefaultStates)
    : iColFilter(0u)
{
    bAvoidBox = true;
    pObject = 0;
    UInt32 uiGroup = bhkCollisionFilter::GetNewSystemGroup();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    iColFilter.Init(L_CHARCONTROLLER, uiGroup, P_OTHER);
    fGravity = 1.0f;
    pWorld = 0;
    eStartState = HK_CHARACTER_ON_GROUND;
    pManager = 0;
    fAcrobatics = 0.0f;
    fStepHeight = 4.4291787f;
    eShapeType = ST_CONVEX;
    iPriority = 0;
    fScale = 1.0f;
    bUseDefaultShape = false;
    m_position = hkVector4Zero;
    m_velocity = hkVector4Zero;
    m_characterRadius = 0.0f;
    m_shapePhantom = 0;
    m_staticFriction = 0.0f;
    m_extraUpStaticFriction = 0.0f;
    m_extraDownStaticFriction = 0.0f;
    m_dynamicFriction = 1.0f;
    m_keepDistance = 0.5f;
    m_userPlanes = 4;
#else
    fAcrobatics = 0.0f;
    iColFilter.Init(L_CHARCONTROLLER, uiGroup, P_OTHER);
    fGravity = 1.0f;
    pWorld = 0;
    fStepHeight = 4.4291787f;
    eStartState = HK_CHARACTER_ON_GROUND;
    pManager = 0;
    eShapeType = ST_CONVEX;
    iPriority = 0;
    fScale = 1.0f;
    bUseDefaultShape = false;
    m_position = hkVector4Zero;
    m_velocity = hkVector4Zero;
    m_characterRadius = 0.0f;
    m_staticFriction = 0.0f;
    m_extraUpStaticFriction = 0.0f;
    m_extraDownStaticFriction = 0.0f;
    m_shapePhantom = 0;
    m_userPlanes = 4;
    m_dynamicFriction = 1.0f;
    m_keepDistance = 0.5f;
#endif
    m_keepContactTolerance = 1.0f;
    m_maxCharacterSpeedForSolver = 100.0f;
    if (abDefaultStates)
    {
        if (!pDefaultManager)
        {
            pDefaultManager = new hkCharacterStateManager();
            bhkRegisterCharacterState(new bhkCharacterStateOnGround(), HK_CHARACTER_ON_GROUND);
            bhkRegisterCharacterState(new bhkCharacterStateSwimming(), HK_CHARACTER_USER_STATE_0);
            bhkRegisterCharacterState(new bhkCharacterStateJumping(), HK_CHARACTER_JUMPING);
            bhkRegisterCharacterState(new bhkCharacterStateInAir(), HK_CHARACTER_IN_AIR);
            bhkRegisterCharacterState(new bhkCharacterStateFlying(), HK_CHARACTER_FLYING);
            bhkRegisterCharacterState(new bhkCharacterStateProjectile(), HK_CHARACTER_USER_STATE_1);
        }
        SetManager(pDefaultManager);
    }
}

// FUNCTION PC1.2.1 0x00890F70 XB1.2.1 0x82799990 PC1.2 0x006E9380 PC1.1 0x00719BC0 PC1.0 0x0071AE90 XB1.0 ?.
bhkCharacterControllerCinfo::~bhkCharacterControllerCinfo()
{
    if (pManager)
    {
        pManager->removeReference();
        pManager = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00890560 XB1.2.1 0x82798F38 PC1.2 0x006E8950 PC1.1 0x00719290 PC1.0 0x0071A4F0 XB1.0 ?.
void bhkCharacterControllerCinfo::SetManager(hkCharacterStateManager* apManager)
{
    if (pManager != apManager)
    {
        if (pManager)
            pManager->removeReference();
        pManager = apManager;
        if (apManager)
            apManager->addReference();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008905B0 XB1.2.1 ? PC1.2 0x006E89A0 PC1.1 0x007192E0 PC1.0 0x0071A540 XB1.0 ?.
void bhkCharacterControllerCinfo::ReleaseDefaultManager()
{
    if (pDefaultManager)
        pDefaultManager->removeReference();
}

// Up direction of the character listener.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline hkVector4 GetCharacterUp()
{
    hkVector4 kUp;
    kUp(0) = 0.0f;
    kUp(1) = 0.0f;
    kUp(2) = 1.0f;
    kUp(3) = 0.0f;
    return kUp;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00897230 XB1.2.1 0x827A0098 PC1.2 0x006EF680 PC1.1 0x0071FD80 PC1.0 0x00721060 XB1.0 ?.
bhkCharacterController::bhkCharacterController(bhkCharacterControllerCinfo* apInfo)
    : hkCharacterContext(apInfo->pManager, (hkCharacterStateType)apInfo->eStartState),
#if OBLIVION_VERSION < OBLIVION_1_2_0214
      bhkCharacterListener(GetCharacterUp(), (float)(bhkCharacterController::fMaxSlopeDefault * 0.017453293005625408f), apInfo->QScaledStepHeight()),
#else
      bhkCharacterListener(GetCharacterUp(), (float)(bhkCharacterController::fMaxSlopeDefault * 0.017453293005625408), apInfo->QScaledStepHeight()),
#endif
      LastManifold(5)
{
    fRadius = 2.0f;
    eSize = CS_NORMAL;
    fDestRadius = 2.0f;
    iFlags = 0;
    fHeight = 10.0f;
    RotCenter.setZero4();
    VelocityMod.setZero4();
    fDamageTime = 0.0f;
    fFallTime = 0.0f;
    fVelocityTime = 0.0f;
    fPitchAngle = 0.0f;
    fPitchMult = 1.0f;
    fCalculatePitchTimer = 0.0f;
    fRotMod = 0.0f;
    fRotModTime = 0.0f;
    fAcrobatics = 0.0f;
    fCenter = 0.0f;
    UpVec(0) = 0.0f;
    UpVec(1) = 0.0f;
    UpVec(3) = 0.0f;
    UpVec(2) = 1.0f;
    ForwardVec(0) = 1.0f;
    ForwardVec(1) = 0.0f;
    fGravity = 1.0f;
    ForwardVec(2) = 0.0f;
    ForwardVec(3) = 0.0f;
    eWantState = HK_CHARACTER_ON_GROUND;
    eShapeType = ST_INVALID;
    eSizedShapeType = ST_INVALID;
    iPriority = 0;
    iSupportCount = 0;
    pSupportBody = 0;
    LastManifold.clear();
    Init((hkSerializableCinfo*)apInfo);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00891050 XB1.2.1 0x82799C90 PC1.2 0x006E9460 PC1.1 0x00719C90 PC1.0 0x0071AF70 XB1.0 ?.
hkSerializableCinfo* bhkCharacterController::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        bhkCharacterControllerCinfo* pkInfo = new bhkCharacterControllerCinfo(true);
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
    }
    else
        arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00890660 XB1.2.1 0x82799040 PC1.2 0x006E8A50 PC1.1 0x00719380 PC1.0 0x0071A5E0 XB1.0 ?.
bool bhkCharacterController::SetShape(bhkShape* apShape, const hkVector4& arPos)
{
    if (!this || !phkObject)
        return false;
    hkShapePhantom* pp = static_cast<ahkCharacterProxy*>(phkObject)->getShapePhantom();
    if (!pp)
        return false;
    const hkShape* pnewShape = pp->getCollidable()->getShape();
    if (pnewShape == (apShape ? apShape->GethkObject() : 0))
        return false;
    hkWorld* pw = pp->getWorld();
    hkVector4 kPosition;
    if (phkObject)
        kPosition = static_cast<ahkCharacterProxy*>(phkObject)->getPosition();
    if (pw)
        pw->removePhantom(pp);
    pp->setShape(apShape ? static_cast<hkShape*>(apShape->GethkObject()) : 0);
    if (pw)
        pw->addPhantom(pp);
    return true;
}

// Shrinks or grows the capsule to the given radius: both end points move along z by the radius change so the outer extent stays
// put.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008912A0 XB1.2.1 0x8279A2B0 PC1.2 0x006E96B0 PC1.1 0x00719ED0 PC1.0 0x0071B1B0 XB1.0 ?.
void bhkCharacterController::SetSize(float afRadius)
{
    bhkShape* pFirst = spShapes[0];
    if (!pFirst)
        return;
    bhkCapsuleShape* pShape = pFirst->IsKindOf(&bhkCapsuleShape::ms_RTTI) ? (bhkCapsuleShape*)pFirst : 0;
    if (!pShape)
        return;
    hkCapsuleShape* pCapsule = (hkCapsuleShape*)pShape->GethkObject();
    float fOld = pCapsule ? pCapsule->getRadius() : hkConvexShapeCinfo::fDefaultRadius;
    float fdr = fOld - afRadius;
    hkVector4 kA = pCapsule ? pCapsule->getVertex(0) : hkVector4Zero;
    hkVector4 kB = pCapsule ? pCapsule->getVertex(1) : hkVector4Zero;
    kA(2) = kA(2) + fdr;
    kB(2) = kB(2) - fdr;
    pShape->SetVertex(0, kA);
    pShape->SetVertex(1, kB);
    pShape->SetRadius(afRadius);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00891780 XB1.2.1 0x8279A7B0 PC1.2 0x006E9B90 PC1.1 0x0071A340 PC1.0 0x0071B620 XB1.0 ?.
void bhkCharacterController::InitFrontBack()
{
    if (!GetFlag(1))
        return;
    hkShapePhantom* pp = phkObject ? static_cast<ahkCharacterProxy*>(phkObject)->getShapePhantom() : 0;
    for (UInt32 I = 0; I < 2; I++)
    {
        hkVector4 vert;
        vert(0) = 0.0f;
        vert(1) = (float)(fHeight * 0.5f - fRadius);
        vert(2) = fRadius;
        vert(3) = 0.0f;
        if (I == 1)
            vert(1) = (float)(vert(1) * -1.0f);
        FrontBack[I].setTransformedPos(pp->getTransform(), vert);
        FrontBack[I](2) = FrontBack[I](2) + fStepHeight;
    }
}

// Records what the character stands on: the touched body's filter group (+0x218) and position (+0x220), and its material
// (+0x214), taken from the shape (whole-shape hit) or the sub-shape material of its collection. Flag 0x20000 is raised while the
// material is the climbable one (0x1E).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00891850 XB1.2.1 0x8279A8A0 PC1.2 0x006E9C60 PC1.1 0x0071A3F0 PC1.0 0x0071B6D0 XB1.0 ?.
void bhkCharacterController::SetSupportMaterial(const hkRootCdPoint& arManifold)
{
    if (eSupportMaterial == MT_ELEVATOR)
        return;
    const hkCdBody* pb = arManifold.m_rootCollidableB;
    int econtactMaterial = 0x1F;
    if (!pb)
        return;
    const hkCollidable* pRoot = pb->getRootCollidable();
    eSupportLayer = CFilter(pRoot->getCollisionFilterInfo()).GetLayer();
    COL_LAYER eLayer = eSupportLayer;
    pRoot = pb->getRootCollidable();
    hkRigidBody* prb = hkGetRigidBody(pRoot);
    hkSupportVelocity = prb ? prb->getLinearVelocity() : hkVector4::getZero();
    if (arManifold.m_shapeKeyB == 0xFFFFFFFF)
    {
        const hkShape* pShape = pb->getShape();
        bhkShape* ps1 = pShape ? (bhkShape*)pShape->getUserData() : 0;
        if (ps1)
        {
            int iWrapperMaterial = ps1->QMaterial();
            if (iWrapperMaterial >= 0x1E)
                iWrapperMaterial = 0x1E;
            econtactMaterial = iWrapperMaterial;
        }
    }
    else if (eLayer != L_GROUND)
    {
        bhkShapeCollection* psc = bhkUtilFunctions::FindbhkShapeCollection(*pb);
        if (psc)
        {
            if ((int)psc->QSubMaterial(arManifold.m_shapeKeyB) < 0x1E)
                econtactMaterial = psc->QSubMaterial(arManifold.m_shapeKeyB);
            else
                econtactMaterial = 0x1E;
        }
    }
    if (eSupportMaterial != MT_INVALID && econtactMaterial != 0x1E)
        return;
    eSupportMaterial = (MATERIAL_TYPE)econtactMaterial;
    if (QCheckSupport() || econtactMaterial == 0x1E)
        SetFlag(ON_ELEVATOR, econtactMaterial == 0x1E);
}

// Contact test for the standard shape: like NotConvexStep, but the probe starts at the controller's top point, or (flag 1 at +0x1F4) at the
// nearer end of the touched capsule's axis. Contacts above the probe by more than a third of the radius are accepted outright. Triangle
// collection hits are tested with a capsule sweep against the touched triangle, other shapes with a ray cast back through the shape;
// materials 15..28/29 never support. A rejected contact in flag mode records its height in the listener's per-end slots.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00891CC0 XB1.2.1 0x8279ADA8 PC1.2 0x006EA0D0 PC1.1 0x0071A820 PC1.0 0x0071BB00 XB1.0 ?.
bool bhkCharacterController::NotStep(const hkRootCdPoint& arPoint)
{
    if (eShapeType == ST_CONVEX)
    {
        return NotConvexStep(arPoint);
    }
    const hkCollidable* pBodyA = arPoint.m_rootCollidableA;
    hkShapePhantom* pp = static_cast<hkShapePhantom*>(hkGetPhantom(pBodyA));
    const hkCollidable* pBodyB = arPoint.m_rootCollidableB;
    hkRigidBody* prb = hkGetRigidBody(pBodyB);
    bool bResult = true;
    if (pp && prb)
    {
        const hkShape* pcurShape = pBodyB->getShape();
        bResult = false;
        const hkCapsuleShape* pc;
        float frad;
        if (((hkShape*)pBodyA->getShape())->getType() == HK_SHAPE_CAPSULE)
        {
            pc = (const hkCapsuleShape*)arPoint.m_rootCollidableA->getShape();
            frad = pc->getRadius();
        }
        else
        {
            frad = fRadius;
            pc = 0;
        }
        hkTransform hkt = prb->getTransform();
        hkShapeRayCastOutput rco;
        rco.m_hitFraction = 1.0f;
        hkShapeRayCastInput rci;
        rci.m_filterInfo = 0;
        rci.m_rayShapeCollectionFilter = 0;
        hkVector4 contactPos = arPoint.m_contact.getPosition();
        float fContactZ = contactPos.getSimdAt(2);
        hkVector4 rayFrom;
        GetPositionNoMark(rayFrom);
        UInt32 I = 0;
        int iEnd = 0;
        hkVector4 kDir;
        if (QQuadruped())
        {
            hkVector4 diffs[2];
            for (; I < 2; I++)
            {
                hkVector4 vert;
                if (pc)
                {
                    vert = pc->getVertices()[I];
                }
                else
                {
                    vert(0) = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    vert(1) = fHeight * 0.5f;
#else
                    vert(1) = fHeight * 0.5;
#endif
                    vert(2) = frad;
                    vert(3) = 0.0f;
                    if (I == 1)
                    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        vert(1) = vert(1) * -1.0f;
#else
                        vert(1) = vert(1) * -1.0;
#endif
                    }
                }
                FrontBack[I].setTransformedPos(pp->getTransform(), vert);
                FrontBack[I](2) += fStepHeight;
                diffs[I].setSub4(contactPos, FrontBack[I]);
            }
            iEnd = 0;
            if (diffs[0].lengthSquared3() >= diffs[1].lengthSquared3())
            {
                iEnd = 1;
            }
            rayFrom(0) = FrontBack[iEnd].getSimdAt(0);
            rayFrom(1) = FrontBack[iEnd].getSimdAt(1);
            kDir.setSub4(pp->getTransform().getTranslation(), contactPos);
        }
        else
        {
            kDir.setSub4(rayFrom, contactPos);
        }

        kDir(2) = 0.0f;
        rayFrom(2) = fStepHeight + rayFrom(2);
        kDir.normalize3();
        contactPos(2) = rayFrom.getSimdAt(2);
        bool bAbove = false;
        float fheight = fContactZ - rayFrom.getSimdAt(2);
        if (fheight > 0.0f)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (fheight > fStepHeight / 3.0f)
#else
            if (fheight > fStepHeight / 3.0)
#endif
            {
                if (!QQuadruped())
                {
                    return true;
                }
                fheight = fContactZ - FrontBack[iEnd](2) + fStepHeight;
                if (fheight > 0.0f)
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    if (fheight > fStepHeight / 3.0f)
#else
                    if (fheight > fStepHeight / 3.0)
#endif
                    {
                        return true;
                    }
                    bAbove = true;
                }
            }
            else
            {
                bAbove = true;
            }
        }

        if (arPoint.m_shapeKeyB != 0xFFFFFFFF)
        {
            const hkShape* pshapeCollection = pcurShape;
            hkShapeType eType = ((hkShape*)pcurShape)->getType();
            if (eType == HK_SHAPE_MOPP)
            {
                pshapeCollection = ((const hkMoppBvTreeShape*)pcurShape)->getShapeCollection();
                eType = ((hkShape*)pshapeCollection)->getType();
            }
            if (eType == HK_SHAPE_TRIANGLE_COLLECTION)
            {
                hkShapeCollection::ShapeBuffer buf;
                const hkTriangleShape* psub = (const hkTriangleShape*)((const hkShapeCollection*)pshapeCollection)->getChildShape(arPoint.m_shapeKeyB, buf);
                const hkTransform& kBodyTransform = prb->getTransform();
                hkVector4 triVertices[3];
                hkVector4Util::transformPoints(kBodyTransform, psub->getVertices(), 3, triVertices);
                hkCollideTriangleUtil::PointTriangleDistanceCache cache;
                hkCollideTriangleUtil::setupPointTriangleDistanceCache(triVertices, cache);
                hkVector4 endPoints[2];
                endPoints[0] = contactPos;
                endPoints[1] = contactPos;
                endPoints[1](0) = endPoints[1](0) - kDir(0) * fCastDepth;
                endPoints[1](1) = endPoints[1](1) - kDir.getSimdAt(1) * fCastDepth;
                hkContactPoint points[3];
                hkCollideCapsuleUtilCapsVsTri(endPoints, 0.5f, triVertices, psub->getRadius(), cache, 0.0f, 0, points);
                bool bHit;
                bool bpenetrating = points[0].getDistance() < 0.0f || points[1].getDistance() < 0.0f;
                if (bpenetrating)
                {
                    bHit = true;
                    bhkShapeCollection* pUser = (bhkShapeCollection*)((hkShape*)pshapeCollection)->getUserData();
                    if (pUser)
                    {
                        MATERIAL_TYPE emat = pUser->QSubMaterial(arPoint.m_shapeKeyB);
                        if (emat >= MT_STAIRS && emat <= MT_SNOWSTAIRS)
                        {
                            bHit = false;
                        }
                    }
                }
                else
                {
                    bHit = false;
                    if (bAbove)
                    {
                        bHit = true;
                    }
                }
                if (QQuadruped() && !bHit)
                {
                    static_cast<bhkCharacterListener*>(this)->AddSupportHeight(iEnd, arPoint.m_contact.getPosition().getSimdAt(2));
                }
                hkDebugDisplay::getInstance().displayLine(endPoints[0], endPoints[1], bHit ? 0xFF888888 : 0xFFFF0000, 0);
                return bHit;
            }
        }

        float fLength = fCastDepth + frad;
        hkVector4 vert = rayFrom;
        vert(0) = vert(0) - fLength * kDir.getSimdAt(0);
        vert(1) = vert(1) - kDir.getSimdAt(1) * fLength;
        rayFrom(0) = rayFrom(0) + kDir.getSimdAt(0) * fLength;
        rayFrom(1) = rayFrom(1) + kDir.getSimdAt(1) * fLength;
        rci.m_from.setTransformedInversePos(hkt, rayFrom);
        rci.m_to.setTransformedInversePos(hkt, vert);
        pcurShape->castRay(rci, rco);
        if (rco.m_hitFraction < 1.0f)
        {
            if (rco.m_shapeKey != arPoint.m_shapeKeyB)
            {
                hkVector4 contactNorm;
                contactNorm.setRotatedDir(hkt.getRotation(), rco.m_normal);
                if (contactNorm.equals4(kDir, 0.01f))
                {
                    bhkShape* pUser = bhkShape::Getbhk(pcurShape);
                    bResult = true;
                    if (pUser)
                    {
                        MATERIAL_TYPE emat;
                        bhkShapeCollection* pshapeCollection;
                        if (rco.m_shapeKey == 0xFFFFFFFF || (pshapeCollection = pUser->FindShapeCollection()) == 0)
                        {
                            emat = pUser->QMaterial();
                        }
                        else
                        {
                            emat = pshapeCollection->QSubMaterial(rco.m_shapeKey);
                        }
                        if (emat >= MT_STAIRS && emat <= MT_CHAINSTAIRS)
                        {
                            bResult = false;
                        }
                    }
                }
                else if (bAbove)
                {
                    bResult = true;
                }
            }
            else
            {
                bhkShape* pUser = bhkShape::Getbhk(pcurShape);
                bResult = true;
                if (pUser)
                {
                    MATERIAL_TYPE emat;
                    bhkShapeCollection* pshapeCollection;
                    if (rco.m_shapeKey == 0xFFFFFFFF || (pshapeCollection = pUser->FindShapeCollection()) == 0)
                    {
                        emat = pUser->QMaterial();
                    }
                    else
                    {
                        emat = pshapeCollection->QSubMaterial(rco.m_shapeKey);
                    }
                    if (emat >= MT_STAIRS && emat <= MT_CHAINSTAIRS)
                    {
                        bResult = false;
                    }
                }
            }
        }

        hkDebugDisplay::getInstance().displayLine(rayFrom, vert, rco.hasHit() ? 0xFF888888 : 0xFFFF0000, 0);
        if (QQuadruped() && !bResult)
        {
            static_cast<bhkCharacterListener*>(this)->AddSupportHeight(iEnd, arPoint.m_contact.getPosition().getSimdAt(2));
        }
    }
    return bResult;
}

// Convex hull shared by every controller built with the shared-hull flag (+0x85).
// INIT PC1.2.1 0x00A120F0 XB1.2.1 ? PC1.2 0x00A00270 PC1.1 0x009DC0E0 PC1.0 0x009CAAD0 XB1.0 ?.
// DEST PC1.2.1 0x00A27A40 XB1.2.1 ? PC1.2 0x00A26510 PC1.1 0x009FA720 PC1.0 0x009E9180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7A64 XB1.2.1 ? PC1.2 0x00B9C464 PC1.1 0x00B623E4 PC1.0 0x00B488B0 XB1.0 ?. Name src: OR PDB
NiPointer<bhkShape> bhkCharacterController::spDefaultConvexShape;

// Drops the shared convex hull at shutdown.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00891010 XB1.2.1 ? PC1.2 0x006E9420 PC1.1 0x00719C50 PC1.0 0x0071AF30 XB1.0 ?.
void bhkCharacterController::ReleaseDefaultShape()
{
    spDefaultConvexShape = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008910F0 XB1.2.1 0x82799D20 PC1.2 0x006E9500 PC1.1 0x00719D30 PC1.0 0x0071B010 XB1.0 ?.
void bhkCharacterController::SetBSReference(UInt32 aiKey, void* apObject)
{
    bhkShapePhantom* pp = spShapePhantom;
    bhkWorldObject* pObject = (bhkWorldObject*)pp;
    if (pObject && !pObject->HasProperty(aiKey))
    {
        hkWorldObject* pHavok = (hkWorldObject*)pObject->GethkObject();
#ifdef VIBLIVION  // the value is read back with getPtr
        hkPropertyValue kValue(apObject);
#else
        hkPropertyValue kValue((int)(uintptr_t)apObject);
#endif
        if (pHavok)
            pHavok->addProperty(aiKey, kValue);
    }
}

// Builds the controller's shapes from the construction info: an explicit shape is taken as is; otherwise the size comes from the node's
// bound (scaled by +0x98) or from the default proportions. Flag 1 at +0x1F4 (a bound wider than tall) builds a list of three capsules
// along the long horizontal axis, otherwise one vertical capsule plus the convex hull alternative (+0x378, shared when +0x85 is set).
// Also records the radius / height fields and, on request (+0x84), creates the Aabb phantom at +0x368 around the character.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00895190 XB1.2.1 0x8279E078 PC1.2 0x006ED5E0 PC1.1 0x0071DDC0 PC1.0 0x0071F0A0 XB1.0 ?.
void bhkCharacterController::InitShapes(bhkCharacterControllerCinfo* apInfo)
{
    eSizedShapeType = ST_INVALID;
    if (!apInfo)
    {
        return;
    }
    // avoid-box extents: favoidtop (+x of the base), favoidbottom, fAabbZ (the character radius) and favoidoffset (the box offset)
    float favoidtop = 0.0f;
    float favoidbottom = 0.0f;
    float fAabbZ = 0.0f;
    float favoidoffset = 0.0f;
    float fhght = 0.0f;
    float frad;
    NiPoint3 kCenter;
    NiPoint3 ext;
    if (apInfo->QShape())
    {
        spShapes[apInfo->QShape() ? ST_CUSTOM : apInfo->QShapeType()] = (bhkShape*)apInfo->QShape();
        frad = HK2NI(((bhkConvexShape*)GetShape())->GetRadius());
        // The game leaves ext unset here: fActorHeight below reads stale stack.
    }
    else
    {
        if (apInfo->pObject && !apInfo->bUseDefaultShape)
        {
            BSBound* pb = BSBound::Find((NiObjectNET*)apInfo->pObject);
            if (pb)
            {
                ext = pb->GetExtents() * apInfo->QScale();
                kCenter = pb->GetCenter() * apInfo->QScale();
            }
            else
            {
                const NiBound& kBound = ((NiAVObject*)apInfo->pObject)->GetWorldBound();
                kCenter = NiPoint3::ZERO;
                float fSize = apInfo->QScale() * 25.0;
                ext.x = fSize;
                if (QQuadruped())
                {
                    ext.y = kBound.m_fRadius;
                    ext.z = fSize;
                }
                else
                {
                    ext.y = fSize;
                    ext.z = kBound.m_fRadius;
                }
            }
        }
        else
        {
            float fscale = apInfo->bUseDefaultShape ? 1.0f : apInfo->QScale();
            kCenter = NiPoint3::ZERO;
            ext.x = fscale * 23.0;
            ext.y = fscale * 17.5;
            ext.z = fscale * 64.0;
        }
        if (ext.z < ext.x || ext.z < ext.y)
        {
            SetQuadruped(true);
        }

        NiPoint3 top = kCenter;
        NiPoint3 bottom;
        if (QQuadruped())
        {
            // along the longer horizontal axis: radius the smaller of the two other extents
            top.z = 0.0f;
            float fmax;
            if (ext.x > ext.y)
            {
                fhght = ext.x * 2.0;
                if (ext.y < ext.z)
                {
                    frad = ext.y;
                    fmax = ext.z;
                }
                else
                {
                    frad = ext.z;
                    fmax = ext.y;
                }
                bottom.y = top.y;
                bottom.z = top.z;
                top.x = ext.x - frad + top.x;
                bottom.x = top.x * -1.0;
            }
            else
            {
                fhght = ext.y * 2.0;
                if (ext.x < ext.z)
                {
                    frad = ext.x;
                    fmax = ext.z;
                }
                else
                {
                    frad = ext.z;
                    fmax = ext.x;
                }
                bottom.x = top.x;
                bottom.z = top.z;
                top.y = ext.y - frad + top.y;
                bottom.y = top.y * -1.0;
            }
            if (fmax * 0.75 > frad)
            {
                // a horizontal capsule raised by the spare height plus two short vertical legs, one at each end
                fmax = fmax - frad;
                top.z = fmax * 2.0 + frad + 0.0;
                bottom.z = top.z;
                fCenter = apInfo->m_keepDistance * 2.0;
                RotCenter(2) = RotCenter(2) + fCenter;
                if (apInfo->m_characterRadius == 0.0f)
                {
                    apInfo->m_characterRadius = NI2HK(frad);
                }
                hkListShapeCinfo lsi;
                bhkShape* pcs0 = new bhkCapsuleShape(top, bottom, frad);
                favoidtop = NI2HK(top.z);
                favoidbottom = 0.0f;
                fAabbZ = NI2HK(frad);
                float fdiff = (top - bottom).Length() * 0.5;
                fdiff = NI2HK(fdiff);
                favoidoffset = fdiff + (fAabbZ + fAabbZ);
                NiPoint3 top2(top.x, top.y - 8.0, fmax + 1.0);
                NiPoint3 bottom2(top.x, top.y - 8.0, fmax - 1.0);
                bhkShape* pcs1 = new bhkCapsuleShape(top2, bottom2, fmax - 1.0);
                top2 = NiPoint3(bottom.x, bottom.y + 8.0, fmax + 1.0);
                bottom2 = NiPoint3(bottom.x, bottom.y + 8.0, fmax - 1.0);
                bhkShape* pcs2 = new bhkCapsuleShape(top2, bottom2, fmax - 1.0);
                lsi.m_childShapes.pushBack(pcs0 ? (hkShape*)pcs0->GethkObject() : 0);
                lsi.m_childShapes.pushBack(pcs1 ? (hkShape*)pcs1->GethkObject() : 0);
                lsi.m_childShapes.pushBack(pcs2 ? (hkShape*)pcs2->GethkObject() : 0);
                lsi.m_childShapeFilterInfo.pushBack(0);
                lsi.m_childShapeFilterInfo.pushBack(0);
                lsi.m_childShapeFilterInfo.pushBack(0);
                apInfo->SetShapeType(ST_CAPSULE);
                spShapes[apInfo->QShape() ? ST_CUSTOM : apInfo->QShapeType()] = new bhkListShape(&lsi);
            }
            else
            {
                // too flat for legs: one capsule on the ground plane
                bottom.z = 0.0f;
            }
        }
        else
        {
            // one vertical capsule and the convex hull alternative
            // the shape is centred on the origin: RotCenter applies the bound centre x/y and fCenter the height
            top = NiPoint3::ZERO;
            fhght = ext.z + ext.z;
            frad = (ext.x + ext.y) * 0.5;
            top.z = ext.z - frad + top.z;
            bottom.x = top.x;
            bottom.y = top.y;
            bottom.z = top.z * -1.0;
            float fMinHeight = NI2HK(frad * 0.75);
            if (fMinHeight > fStepHeight)
            {
                fStepHeight = fMinHeight;
            }
        }
        RotCenter(0) = NI2HK(kCenter.x);
        RotCenter(1) = NI2HK(kCenter.y);
        if (!spShapes[0])
        {
            fCenter = apInfo->m_keepDistance * 2.0 + NI2HK(top.z + frad);
            RotCenter(2) = RotCenter(2) + fCenter;
            if (apInfo->m_characterRadius == 0.0f)
            {
                apInfo->m_characterRadius = NI2HK(frad);
            }
            fAabbZ = apInfo->m_characterRadius;
            favoidoffset = fAabbZ * 2.0 + fAabbZ * 0.5;
            favoidbottom = NI2HK(bottom.z) - fAabbZ;
            if (QQuadruped())
            {
                apInfo->SetShapeType(ST_CAPSULE);
                favoidtop = fAabbZ + NI2HK(top.z);
                bhkConvexShape* pcs = new bhkCapsuleShape(top, bottom, frad);
                spShapes[apInfo->QShape() ? ST_CUSTOM : apInfo->QShapeType()] = pcs;
            }
            else
            {
                favoidtop = NI2HK(top.z);
                spShapes[0] = CreateCapsuleShape(&top, &bottom, frad);
                if (apInfo->bUseDefaultShape)
                {
                    if (!bhkCharacterController::spDefaultConvexShape)
                    {
                        bhkCharacterController::spDefaultConvexShape = MakeConvex(top, bottom, frad, fStepHeight);
                    }
                    spShapes[1] = bhkCharacterController::spDefaultConvexShape;
                }
                else
                {
                    spShapes[1] = MakeConvex(top, bottom, frad, fStepHeight);
                }
            }
        }
    }
    frad = NI2HK(frad);
    fRadius = frad;
    fDestRadius = frad;
    fHeight = NI2HK(fhght);
    fActorHeight = NI2HK(ext.z + ext.z);
    SetShapeType(apInfo->QShape() ? ST_CUSTOM : apInfo->QShapeType());

    if (apInfo->bAvoidBox)
    {
        hkAabbPhantomCinfo abci;
        CFilter ifil = apInfo->iColFilter;
        ifil.SetLayer(L_AVOIDBOX);
        abci.m_collisionFilterInfo = ifil.iFilter;
        favoidbottom = fStepHeight + favoidbottom;
        favoidtop = fAabbZ + favoidtop;
        if (favoidtop <= favoidbottom)
        {
            favoidtop = favoidtop + fStepHeight;
        }
        float fSide = fAabbZ * 2.0;
        abci.aabb.m_min.getQuad() = _mm_setr_ps(-fSide, -fSide, favoidbottom, 0.0f);
        abci.aabb.m_max.getQuad() = _mm_setr_ps(fSide, fSide, favoidtop, 0.0f);
        spAvoidBox = new bhkAvoidBox(&abci);
        hkVector4 avoidboxoffset;
        avoidboxoffset(0) = 0.0f;
        avoidboxoffset(1) = favoidoffset;
        avoidboxoffset(2) = 0.0f;
        avoidboxoffset(3) = 0.0f;
        spAvoidBox->Offset = avoidboxoffset;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00891230 XB1.2.1 0x8279A230 PC1.2 0x006E9640 PC1.1 0x00719E70 PC1.0 0x0071B150 XB1.0 ?.
void bhkCharacterController::MoveAvoidBox(UInt32 aiMoveDirection, float afAngle)
{
    if (spAvoidBox)
    {
        hkTransform hkt;
        ((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->GetTransform(&hkt);
        hkVector4 posrot = hkt.getTranslation();
        posrot(3) = afAngle;
        ((bhkAvoidBox*)spAvoidBox)->SetTransform(posrot, aiMoveDirection);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00890740 XB1.2.1 ? PC1.2 0x006E8B30 PC1.1 0x00719450 PC1.0 0x0071A6B0 XB1.0 ?.
void bhkCharacterController::UpdateDamage()
{
    fFallTime += StepInfo.m_deltaTime;
#ifdef VIBLIVION
    // Under stronger gravity a fall is faster and shorter by the same root: undone here, a height hurts as before.
    const float fFallScale = sqrtf(PlayerPhysics::GravityMult(*this));
    if (-OutVelocity(2) >= QJumpFallVelocityMin() * fFallScale)
#else
    if (-OutVelocity(2) >= QJumpFallVelocityMin())
#endif
    {
        UInt32 uiFlags = iFlags;
        bool bA = (uiFlags >> 8) & 1;
        if (!bA)
        {
            bool bB = (uiFlags >> 9) & 1;
            if (!bB)
            {
#ifdef VIBLIVION
                fDamageTime += StepInfo.m_deltaTime * fFallScale;
#else
                fDamageTime += StepInfo.m_deltaTime;
#endif
                return;
            }
        }
    }
    fDamageTime = 0.0f;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00890A10 XB1.2.1 0x82799350 PC1.2 0x006E8E00 PC1.1 0x007196B0 PC1.0 0x0071A950 XB1.0 ?.
bool bhkWorldObject::HasProperty(UInt32 aiKey)
{
    hkWorldObject* pObject = this ? (hkWorldObject*)phkObject : 0;
    return pObject ? pObject->hasProperty(aiKey) : hkBool(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008914C0 XB1.2.1 0x8279A4D0 PC1.2 0x006E98D0 PC1.1 0x0071A0B0 PC1.0 0x0071B390 XB1.0 ?.
void bhkCharacterController::GetPositionNoMark(hkVector4& arPos)
{
    hkTransform hkt = static_cast<hkShapePhantom*>(spShapePhantom->GethkObject())->getTransform();
    hkVector4 cntr;
    cntr.setRotatedDir(hkt.getRotation(), RotCenter);
    ahkCharacterProxy* pProxy = static_cast<ahkCharacterProxy*>(phkObject);
    arPos.setSub4((pProxy ? pProxy->getPosition() : hkVector4Zero), cntr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::SetPosition(const hkVector4& arPos)
{
    ahkCharacterProxy* pProxy = static_cast<ahkCharacterProxy*>(phkObject);
    if (pProxy)
        ((bhkWorldObject*)this)->MarkWrite();
    pProxy->setPosition(arPos);
    ((bhkWorldObject*)this)->MarkWrite();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00891560 XB1.2.1 0x8279A590 PC1.2 0x006E9970 PC1.1 0x0071A130 PC1.0 0x0071B410 XB1.0 ?.
void bhkCharacterController::SetPosition(const hkVector4& arPos)
{
    hkTransform hkt;
    ((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->GetTransform(&hkt);
    hkVector4 cntr;
    cntr.setRotatedDir(hkt.getRotation(), RotCenter);
    hkVector4 hkp;
    hkp.setAdd4(arPos, cntr);
    bhkCharacterProxy::SetPosition(hkp);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00890890 XB1.2.1 ? PC1.2 0x006E8C80 PC1.1 0x00719580 PC1.0 0x0071A7E0 XB1.0 ?.
void bhkCharacterController::SetRotationModifier(float afRotationMod, float afTime)
{
    if (fabsf(afRotationMod) > fabsf(fRotMod))
    {
        fRotMod = afRotationMod;
        fRotModTime = afTime;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008908E0 XB1.2.1 ? PC1.2 0x006E8CD0 PC1.1 0x007195C0 PC1.0 0x0071A820 XB1.0 ?.
float bhkCharacterController::ApplyRotationModifier(float afOldRotation, float afDeltaTime)
{
    float frot = afOldRotation;
    if (fRotModTime > 0.0f)
    {
        float fStep = (afDeltaTime < fRotModTime) ? afDeltaTime : fRotModTime;
        frot += fRotMod * fStep;
        fRotModTime -= afDeltaTime;
        fRotMod -= 0.05f;
    }
    else
        fRotMod = 0.0f;
    return frot;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00890970 XB1.2.1 ? PC1.2 0x006E8D60 PC1.1 0x00719640 PC1.0 0x0071A8A0 XB1.0 ?.
void bhkCharacterController::ApplyVelocityMod()
{
    if (fVelocityTime > 0.0f)
    {
#ifdef VIBLIVION
        __m128 mod = _mm_set_ss(fVelocityTime * PlayerPhysics::KnockbackMult(*this));
#else
        __m128 mod = _mm_set_ss(fVelocityTime);
#endif
        mod = _mm_shuffle_ps(mod, mod, 0);
        if (!GetFlag(0x1800))
        {
            OutVelocity.getQuad() = _mm_add_ps(OutVelocity.getQuad(), _mm_mul_ps(mod, VelocityMod.getQuad()));
        }
    }
    else
    {
        VelocityMod = hkVector4Zero;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00891130 XB1.2.1 0x82799D78 PC1.2 0x006E9540 PC1.1 0x00719D70 PC1.0 0x0071B050 XB1.0 ?.
void* bhkCharacterController::FindBSReference(unsigned int aiKey, hkPhantom* apPhantom)
{
    void* pobj = 0;
    if (apPhantom)
    {
        hkPropertyValue kValue = apPhantom->getProperty(aiKey);
        pobj = kValue.getPtr();
    }
    return pobj;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008903D0 XB1.2.1 0x82798E08 PC1.2 0x006E87D0 PC1.1 0x00719140 PC1.0 0x0071A3C0 XB1.0 ?.
bool bhkCharacterController::QUseZ() const
{
    return GetState() == HK_CHARACTER_USER_STATE_0 || GetState() == HK_CHARACTER_USER_STATE_1 || GetState() == HK_CHARACTER_FLYING;
}

// FUNCTION PC1.2.1 0x008931E0 XB1.2.1 ? PC1.2 0x006EB5F0 PC1.1 F0x00678890 PC1.0 F0x00678B10 XB1.0 ?.
// FUNCTION PC1.2.1 0x008931F0 XB1.2.1 ? PC1.2 0x006EB600 PC1.1 0x0071BE70 PC1.0 0x0071D150 XB1.0 ?.

// Releases the character proxy listeners and the controller's Havok references.
// FUNCTION PC1.2.1 0x00893040 XB1.2.1 0x82799A58 PC1.2 0x006EB450 PC1.1 0x0071BCE0 PC1.0 0x0071CFC0 XB1.0 ?.
bhkCharacterController::~bhkCharacterController()
{
    LastManifold.clear();
    bhkWorld* pw = GetWorld();
    if (pw)
    {
        pw->MarkForWrite();
        if (phkObject)
            ((hkCharacterProxy*)phkObject)->removeCharacterProxyListener(static_cast<bhkCharacterListener*>(this));
        pw->UnMarkForWrite();
    }
    // spAvoidBox / spShapePhantom are released by their member dtors
    // the state manager reference is released by the hkCharacterContext member dtor
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008915F0 XB1.2.1 0x8279A608 PC1.2 0x006E9A00 PC1.1 0x0071A1E0 PC1.0 0x0071B4C0 XB1.0 ?.
bool bhkCharacterController::FindSupportPoint(UInt32 aiFrontBack, hkVector4& arPos)
{
    bhkPickData pickRes;
    hkClosestRayHitCollector collector;
    pickRes.SetClosestCollector(&collector);
    arPos = FrontBack[aiFrontBack];
    pickRes.m_from = arPos;
    (arPos)(2) = (float)((arPos)(2) - 25.0f);
    pickRes.SetLength(hkVector4::getZero());
    pickRes.m_to = arPos;
    CFilter iflt = GetCollisionFilter();
    pickRes.m_filterInfo = iflt.iFilter;
    bhkWorld* pw = GetWorld();
    if (pw)
        pw->MarkForWrite();
    bool bres = pw->PickObject(pickRes);
    pw->UnMarkForWrite();
    if (bres)
    {
        float ffrac = 1.0f - collector.m_rayHit.m_hitFraction;
        (arPos)(2) = (float)(ffrac * 25.0f + (arPos)(2));
    }
    return bres;
}

// Converts a Havok vector to a Gamebryo point.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00892570 XB1.2.1 0x8279B6D8 PC1.2 0x006EA980 PC1.1 0x0071B1B0 PC1.0 0x0071C490 XB1.0 ?.
void bhkCharacterController::objectInteractionCallback(hkCharacterProxy* apProxy, const hkCharacterObjectInteractionEvent& arInput, hkCharacterObjectInteractionResult& arOutput)
{
    float fmass = arInput.m_body->getMass();
    UInt32 iflt = arInput.m_body->getCollidable()->getCollisionFilterInfo();
    hkVector4& rImpulse = arOutput.m_objectImpulse;
    if (!(fmass > 0.0f) || !(fmass < bhkCharacterListener::fMoveLimitMass))
    {
        rImpulse.setZero4();
        return;
    }
    float fFactor = 2.0f;
    float fLength = rImpulse.length3();
    float fRatio = fLength / fmass;
    if (fRatio > 1000.0f)
    {
        float fscale = (float)(1000.0f / fRatio);
        rImpulse.mul4(fscale);
    }
    if ((iflt & 0x3F) == 0xA)
        fFactor = (bhkCharacterListener::fMoveLimitMass * 0.5f < fmass) ? 0.1f : 3.0f;
    if ((iflt & 0x3F) == 0xE)
        fFactor = 0.1f;
    if (!QQuadruped() && QNoFriction())
    {
        hkVector4 pos;
        GetPositionNoMark(pos);
        hkVector4 posDelta;
        posDelta.setSub4(arInput.m_position, pos);
        if (posDelta(2) > fHeight * 0.9f)
        {
            const hkVector4& rDirection = OutVelocity;
            hkSimdReal fInvDirLength = rDirection.lengthInverse3();
            hkReal fImpulseLength = rImpulse.length3();
            rImpulse.setMul4(fInvDirLength, rDirection);
            rImpulse.mul4(fImpulseLength);
        }
    }
    rImpulse.mul4(fFactor);
}

// Push scale of character-character contacts.
// GLOBAL PC1.2.1 0x00B2E898 XB1.2.1 ? PC1.2 0x00B246B0 PC1.1 0x00AE61A4 PC1.0 0x00AD0B94 XB1.0 ?. Name src: inferred
float g_fCharacterPushScale = 2.0f;
// Facing ratio bias of character-character contacts.
// GLOBAL PC1.2.1 0x00B2E89C XB1.2.1 ? PC1.2 0x00B246B4 PC1.1 0x00AE61A8 PC1.0 0x00AD0B98 XB1.0 ?. Name src: inferred
float g_fCharacterHeadOnBias = 0.05f;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00892870 XB1.2.1 0x8279B910 PC1.2 0x006EAC80 PC1.1 0x0071B4B0 PC1.0 0x0071C790 XB1.0 ?.
void bhkCharacterController::characterInteractionCallback(hkCharacterProxy* apProxy, hkCharacterProxy* apOtherProxy, const hkContactPoint& arContact)
{
    bhkCharacterController* pcc = (bhkCharacterController*)static_cast<ahkCharacterProxy*>(apOtherProxy)->getUserData();
    if (!pcc)
        return;
    UInt32 isizeType = eSize;
    if (pcc->iPriority > iPriority)
        return;
    if (pcc->iFlags & 0x4000)
        return;
    apOtherProxy->getLinearVelocity();
    bhkCharacterController* pController;
    {
        hkVector4 normal = arContact.getSeparatingNormal();
        normal(2) = 0.0f;
        if (normal.lengthSquared3() > 0.0f)
            normal.normalize3();
        pController = this;
        hkVector4 vel = pController->GethkLinearVelocity();
        vel(2) = 0.0f;
        float fspeed = vel.length3();
        if (isizeType == 2)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            fspeed = fspeed + 20.0f;
        float fPush = fspeed * -0.25f;
#else
            fspeed = fspeed + 20.0;
        float fPush = fspeed * -0.25;
#endif
        hkVector4 kPush;
        kPush.setMul4(fPush, normal);
        NiPoint3 mod;
        HK2NI(&mod, &kPush);
        pcc->AddPushDelta(kPush);
        pcc->SetVelocityModifier(mod, 0.01f);
    }
    if (!pcc->QQuadruped())
        return;
    hkVector4 toContact = arContact.getPosition();
    toContact.sub4(pcc->GethkPosition());
    toContact(2) = 0.0f;
    hkVector4 curDirection = pcc->ForwardVec;
    curDirection(2) = 0.0f;
    curDirection.normalize3();
    float flen = curDirection.dot3(toContact);
    hkVector4 headOnCheck;
    headOnCheck.setMul4(flen, curDirection);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fheadOn = headOnCheck.length3() / (pcc->fHeight * 0.5f) - g_fCharacterHeadOnBias;
#else
    float fheadOn = headOnCheck.length3() / (pcc->fHeight * 0.5) - g_fCharacterHeadOnBias;
#endif
    hkVector4 kDirection = arContact.getSeparatingNormal();
    kDirection(2) = 0.0f;
    kDirection.normalize3();
    hkVector4 velocity = pController->GethkLinearVelocity();
    velocity(2) = 0.0f;
    velocity.normalize3();
    float freduce = -(float)velocity.dot3(kDirection) * fheadOn;
    freduce = max(0.0f, min(1.0f, freduce));
    if (!(freduce > 0.0f))
        return;
    hkVector4 sideTest;
    sideTest.setCross(toContact, headOnCheck);
    if (sideTest(2) > 0.0f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        freduce = freduce * -1.0f;
#else
        freduce = freduce * -1.0;
#endif
    pcc->SetRotationModifier(freduce * g_fCharacterPushScale, 0.2f);
}

// Debug colour of a Havok collision layer.

// Builds the wireframe collision display ("bhkColDisp") under the target node, or under the first child of the scene root when
// no target is given.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008935D0 XB1.2.1 0x8279C1B0 PC1.2 0x006EB9E0 PC1.1 0x0071C210 PC1.0 0x0071D4F0 XB1.0 ?.
void bhkCharacterController::BuildDisplayGeometry(NiNode* apNode)
{
    NiAVObject* pav = FindDisplayGeometry();
    if (pav)
        return;
    NiNode* pTarget = apNode;
    if (!pTarget)
    {
        if (!spShapePhantom)
            return;
        NiAVObject* pRoot = spShapePhantom->GetAVObject(0);
        if (!pRoot)
            return;
        pTarget = (NiNode*)pRoot->IsNode();
        if (!pTarget)
            return;
        if (pTarget->m_kChildren.m_usSize)
            pTarget = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI, pTarget->GetAt(0));
        if (!pTarget)
            return;
    }
    if (!GetShape())
        return;
    NiNode* pchar = new NiNode(0);
    pTarget->AttachChild(pchar, false);
    pchar->SetName("bhkColDisp");
    float fInvScale = 1.0f / pTarget->GetWorldScale();
    NiPoint3 kOffset;
    NiPoint3* pOffset = HK2NI(&kOffset, &RotCenter);
    float fX = pOffset->x * fInvScale;
    float fY = pOffset->y * fInvScale;
    float fZ = pOffset->z * fInvScale;
    NiPoint3 kTranslate( fX, fY, fZ );
    pchar->SetTranslate(kTranslate);
    if (pTarget->GetWorldScale())
        pchar->SetScale(1.0f / pTarget->GetWorldScale());
    NiVertexColorProperty* pvp = new NiVertexColorProperty;
    pvp->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pvp->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pchar->AttachProperty(pvp);
    NiZBufferProperty* pzp = new NiZBufferProperty;
    pzp->SetZBufferTest(true);
    pzp->SetZBufferWrite(true);
    pchar->AttachProperty(pzp);
    NiWireframeProperty* pwp = new NiWireframeProperty;
    pwp->SetWireframe(true);
    pchar->AttachProperty(pwp);
    NiColor clr;
    clr.r = 0.0f;
    clr.g = 0.0f;
    clr.b = 0.0f;
    bhkCollisionFilter::GetDebugColor(GetCollisionFilter(), clr);
    NiMaterialProperty* pmat = new NiMaterialProperty;
    pmat->SetAmbientColor(NiColor::WHITE);
    pmat->SetDiffuseColor(NiColor::WHITE);
    pmat->SetEmissiveColor(clr);
    pchar->AttachProperty(pmat);
    GetShape()->BuildDisplayGeometry(pchar);
    pchar->UpdateProperties();
    if (bhkNiCollisionObject::GetDebugDisplayCallback())
        bhkNiCollisionObject::GetDebugDisplayCallback()(pchar);
    SetFlag(DEBUGDISP, true);
}

// Maximum slope tilt of the character, in degrees.
// GLOBAL PC1.2.1 0x00B2E77C XB1.2.1 ? PC1.2 0x00B24594 PC1.1 0x00AE6158 PC1.0 0x00AD0B48 XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fMaxSlopeDefault = 47.0f;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00897040 XB1.2.1 0x8279FED0 PC1.2 0x006EF490 PC1.1 0x0071FB70 PC1.0 0x00720E50 XB1.0 ?.
void bhkCharacterController::Init(hkSerializableCinfo* apInfo)
{
    bhkCharacterControllerCinfo* pkInfo = (bhkCharacterControllerCinfo*)apInfo;
    if (!pkInfo)
        return;
    fStepHeight = pkInfo->QScaledStepHeight();
    InitShapes(pkInfo);
    hkSimpleShapePhantomCinfo spci;
    spci.m_collisionFilterInfo = pkInfo->iColFilter.iFilter;
    bhkShape* pShape = GetShape();
    spci.m_shape = pShape ? static_cast<hkShape*>(pShape->phkObject) : 0;
    bhkSimpleShapePhantom* pPhantom = new bhkSimpleShapePhantom(&spci);
    spShapePhantom = pPhantom;
    if (pkInfo->pWorld)
    {
        if (spShapePhantom)
        {
            ((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->Add((bhkWorld*)pkInfo->pWorld);
            ((bhkWorld*)pkInfo->pWorld)->SetDebugObjectColor((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom, hkColor::rgbFromChars(0x96, 0x96, 0, 0x19));
            if (((bhkWorld*)pkInfo->pWorld)->bDebugDisplay)
                BuildDisplayGeometry(0);
        }
        if (spAvoidBox)
            ((bhkWorldObject*)(bhkAvoidBox*)spAvoidBox)->Add((bhkWorld*)pkInfo->pWorld);
    }
    eWantState = pkInfo->GetStartState();
    fAcrobatics = pkInfo->fAcrobatics;
    fGravity = pkInfo->fGravity;
    iPriority = pkInfo->QPriority();
    bhkShapePhantom* pShapePhantom = spShapePhantom;
    pkInfo->m_shapePhantom = pShapePhantom ? (hkShapePhantom*)((bhkWorldObject*)pShapePhantom)->phkObject : 0;
    bhkCharacterProxy::Init((hkSerializableCinfo*)pkInfo);
    bhkCharacterListener* pListener = this;
    hkCharacterProxy* pProxy = (hkCharacterProxy*)phkObject;
    if (pProxy)
        pProxy->addCharacterProxyListener(pListener);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00895F00 XB1.2.1 0x8279D928 PC1.2 0x006EE350 PC1.1 0x0071E960 PC1.0 0x0071FC40 XB1.0 ?.
bool bhkCharacterController::CheckPenetration()
{
    bool bpenetrating = false;
    hkShapePhantom* pp = GethkShapePhantom();
    if (pp->getWorld())
    {
        hkAllCdBodyPairCollector penCollector;
        pp->getPenetrations(penCollector);
        int iCount = penCollector.m_hits.getSize();
        for (int i = 0; i < iCount; i++)
        {
            UInt32 elayer = CFilter(penCollector.m_hits[i].m_rootCollidableB->getCollisionFilterInfo()).GetLayer();
            switch (elayer)
            {
            case 4: case 5: case 6: case 7:
            case 10: case 11: case 12:
            case 16: case 17:
                break;
            default:
                bpenetrating = true;
                break;
            }
        }
    }
    return bpenetrating;
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0071D5D0 PC1.0 0x0071E8B0 XB1.0 ? bhkCharacterController::`scalar deleting destructor'.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008939B0 XB1.2.1 0x8279C5D8 PC1.2 0x006EBDC0 PC1.1 0x0071C5B0 PC1.0 0x0071D890 XB1.0 ?.
void bhkCharacterController::CalculatePitch()
{
    if (!QQuadruped())
        return;
    bool bCalc = !QFarAway() && fCalculatePitchTimer > 0.0f;
    if (!bCalc)
        return;
    hkTransform kTransform;
    bhkShapePhantom* pp = spShapePhantom;
    ((bhkWorldObject*)pp)->GetTransform(&kTransform);
    float fh0 = SupportHeight[0];
    float fh1 = SupportHeight[1];
    hkVector4 pos;
    if (fh0 == FLT_MIN)
    {
        FindSupportPoint(0, pos);
        fh0 = pos.getSimdAt(2);
    }
    if (fh1 == FLT_MIN)
    {
        FindSupportPoint(1, pos);
        fh1 = pos.getSimdAt(2);
    }
    float fDiff = fh1 - fh0;
    float fnewAngle;
    if (fDiff != 0.0f)
    {
        fDiff = fDiff / fHeight;
        fnewAngle = (float)atan(fDiff);
        if (fnewAngle > 0.0f)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            float fLimit = bhkCharacterController::fMaxSlopeDefault * 0.017453293f;
#else
            float fLimit = (float)(bhkCharacterController::fMaxSlopeDefault * 0.017453293005625408);
#endif
            if (fnewAngle > fLimit)
                fnewAngle = fLimit;
        }
        else
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
            float fLimit = bhkCharacterController::fMaxSlopeDefault * -0.017453293f;
#else
            float fLimit = (float)(bhkCharacterController::fMaxSlopeDefault * -0.017453293005625408);
#endif
            if (fnewAngle < fLimit)
                fnewAngle = fLimit;
        }
    }
    else
        fnewAngle = 0.0f;
    float fdeltaAngle = fnewAngle - fPitchAngle;
    if (fdeltaAngle != 0.0f)
    {
        if (fPitchMult > 1.0f)
            fPitchMult = 1.0f;
        fPitchAngle = fdeltaAngle * fPitchMult + fPitchAngle;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00894E80 XB1.2.1 0x8279DD28 PC1.2 0x006ED2D0 PC1.1 0x0071DAD0 PC1.0 0x0071EDB0 XB1.0 ?.
void bhkCharacterController::MoveAsProjectile(float afTimeDelta)
{
    if ((bool)((iFlags >> 19) & 1) && spShapePhantom)
    {
        hkAllCdPointCollector PointCollector;
        hkLinearCastInput input;
        input.m_maxExtraPenetration = FLT_EPSILON;
        input.m_startPointTolerance = FLT_EPSILON;
        hkVector4 startPos;
        GetPosition(startPos);
        input.m_to.setAddMul4(startPos, OutVelocity, afTimeDelta);
        bhkWorldObject* pWorldObject = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
        hkShapePhantom* pPhantom;
        if (pWorldObject && (pPhantom = (hkShapePhantom*)pWorldObject->GethkObject()) != 0)
        {
            pWorldObject->MarkWrite();
            pPhantom->setPositionAndLinearCast(startPos, input, PointCollector, 0);
            pWorldObject->MarkWrite();
        }
        hkBool bHit = PointCollector.getHits().getSize() > 0;
        if (bHit)
        {
            PointCollector.sortHits();
            for (int i = 0; i < PointCollector.getHits().getSize(); i++)
                static_cast<bhkCharacterListener*>(this)->contactPointAddedCallback(PointCollector.getHits()[i]);
        }
        SetPosition(input.m_to);
    }
    else
    {
        hkVector4 startPos;
        GetPosition(startPos);
        startPos.addMul4(afTimeDelta, OutVelocity);
        SetPosition(startPos);
    }
}

// Debug-watched character and its height offset.
// GLOBAL PC1.2.1 0x00BA7A5C XB1.2.1 ? PC1.2 0x00B9C45C PC1.1 0x00B623DC PC1.0 0x00B488A8 XB1.0 ?. Name src: OR PDB
hkRigidBody* gElevator;
// GLOBAL PC1.2.1 0x00BA7A58 XB1.2.1 ? PC1.2 0x00B9C458 PC1.1 0x00B623D8 PC1.0 0x00B488A4 XB1.0 ?. Name src: OR PDB
float gHeightOfFloor;
// Mass below which a pushed debris body does not move the character.

// Per-contact constraint pass of the character proxy. The surface normal starts as the up vector; for the second
// shape the two capsule ends are found (and drawn). Each contact may first probe straight down for a keyframed body
// the character stands on (picking the highest hit that is not a ladder material), then has its constraint adjusted
// by the touched layer: static and debris bodies flatten the plane and stop the surface velocity, characters and
// some layers lose their velocity, and water planes are made vertical. Walkable contacts may record the support
// heights; too-steep ones are split into an extra vertical constraint (up to four) or flagged as a slope, and every
// contact adds its plane to the surface normal, which is normalized at the end.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00893B90 XB1.2.1 0x8279C770 PC1.2 0x006EBFA0 PC1.1 0x0071C760 PC1.0 0x0071DA40 XB1.0 ?.
void bhkCharacterController::processConstraintsCallback(const hkArray<hkRootCdPoint>& arManifold, hkSimplexSolverInput& arInput)
{
    bhkCharacterListener::Reset();
    if (QCheckSupport())
        pSupportBody = 0;
    iSupportCount = 0;
    int inewConstraintsAdded = 0;
    UInt32 inumInvalid = 0;
    bool bnormalSet = false;
    hkSupportNorm = UpVec;
    GethkLinearVelocity();
    float fcheckrad = 0.0f;
    bool bcheckspheres = false;
    bool bFirstShape = eShapeType == 1;
    hkVector4 top1;
    hkVector4 top2;
    if (!bFirstShape && !QStuckQuadriped())
    {
        // Ends of the two capsules of the list shape, in world space.
        hkShapePhantom* pp = GethkShapePhantom();
        bhkShape* pshape = spShapes[0];
        if (pp && pshape)
        {
            const hkListShape* pList = (const hkListShape*)pshape->GethkObject();
            if (pList && pList->getType() == HK_SHAPE_LIST && pList->getNumChildShapes() == 3)
            {
                const hkCapsuleShape* pTop = (const hkCapsuleShape*)pList->getChildShape(1);
                if (pTop && pTop->getType() == HK_SHAPE_CAPSULE)
                {
                    float fRadius = pTop->getRadius();
                    hkVector4 totop(0.0f, 0.0f, fRadius, 0.0f);
                    hkVector4 temppt = pTop->getVertex(0);
                    temppt.add4(totop);
                    const hkTransform& rTransform = pp->getTransform();
                    top1.setTransformedPos(rTransform, temppt);
                    const hkCapsuleShape* pBottom = (const hkCapsuleShape*)pList->getChildShape(2);
                    if (pBottom && pBottom->getType() == HK_SHAPE_CAPSULE)
                    {
                        fRadius = pBottom->getRadius();
                        hkVector4 totop(0.0f, 0.0f, fRadius, 0.0f);
                        hkVector4 temppt = pBottom->getVertex(0);
                        temppt.add4(totop);
                        top2.setTransformedPos(rTransform, temppt);
                        fRadius = pBottom->getRadius();
                        fcheckrad = (float)(fRadius * 0.3330000042915344);
                        bcheckspheres = true;
                        hkDebugDisplay::getInstance().displayStar(top1, 4.0f, 0xFF0000FF, 0);
                        hkDebugDisplay::getInstance().displayStar(top2, 4.0f, 0xFF008000, 0);
                    }
                }
            }
        }
    }
    int iCount = arInput.m_numConstraints;
    for (int i = 0; i < iCount; i++)
    {
        const hkRootCdPoint& rpnt = arManifold[i];
        hkSurfaceConstraintInfo* pConstraint = &arInput.m_constraints[i];
        bool bblockWall = !QChaseBip();
        const hkCollidable* pCollidable = rpnt.m_rootCollidableB;
        UInt32 elayer = CFilter(pCollidable->getCollisionFilterInfo()).GetLayer();
        hkRigidBody* pbody = hkGetRigidBody(pCollidable);
        float fsurfaceVerticalComponent = rpnt.m_contact.getSeparatingNormal().getSimdAt(2);
        if (pbody && fsurfaceVerticalComponent > 0.985 && pbody->getMotionType() == 6 && !gElevator)
        {
            hkVector4 stepPos;
            GetPositionNoMark(stepPos);
            stepPos(2) = fStepHeight + stepPos(2);
            if (rpnt.m_contact.getPosition().getSimdAt(2) <= stepPos.getSimdAt(2))
            {
                // Probe straight down through the overlapped keyframed bodies for the highest standable hit.
                hkSimpleShapePhantom* pp
                    = (hkSimpleShapePhantom*)((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->GethkObject();
                hkClosestRayHitCollector theCollector;
                hkArray<hkSimpleShapePhantom::hkCollisionDetail> theDetails;
                theDetails = pp->getCollisionDetails();
                hkVector4 worldStart;
                worldStart.setAdd4(rpnt.m_contact.getPosition(), hkVector4(0.0f, 0.0f, 36.0f, 0.0f));
                hkVector4 worldEnd;
                worldEnd.setSub4(worldStart, hkVector4(0.0f, 0.0f, 54.0f, 0.0f));
                gHeightOfFloor = -9999999827968.0f;
                for (int j = 0; j < theDetails.getSize(); j++)
                {
                    const hkCollidable* pOverlap = theDetails[j].m_collidable;
                    if (!pOverlap || !hkGetRigidBody(pOverlap))
                        continue;
                    if (hkGetRigidBody(theDetails[j].m_collidable)->getMotionType() != 6)
                        continue;
                    hkShapeRayCastOutput theOutput;
                    theOutput.m_hitFraction = 1.0f;
                    hkShapeRayCastInput theInput;
                    theInput.m_from.setTransformedInversePos(pOverlap->getTransform(), worldStart);
                    theInput.m_to.setTransformedInversePos(pOverlap->getTransform(), worldEnd);
                    theDetails[j].m_collidable->getShape()->castRay(theInput, theOutput);
                    if (!theOutput.hasHit())
                        continue;
                    UInt32 uiGroup = CFilter(theDetails[j].m_collidable->getCollisionFilterInfo()).GetLayer();
                    eSupportLayer = (COL_LAYER)uiGroup;
                    int iMaterial;
                    bool bMaterial = false;
                    if (theOutput.m_shapeKey == 0xFFFFFFFF)
                    {
                        const hkShape* pshape = theDetails[j].m_collidable->getShape();
                        bhkShape* ps1 = pshape ? bhkShape::Getbhk(pshape) : 0;
                        if (ps1)
                        {
                            iMaterial = ps1->QMaterial();
                            if (iMaterial >= 0x1E)
                                iMaterial = 0x1E;
                            bMaterial = true;
                        }
                    }
                    else if (uiGroup != 0x11)
                    {
                        bhkShapeCollection* psc = bhkUtilFunctions::FindbhkShapeCollection(*theDetails[j].m_collidable);
                        if (psc)
                        {
                            if ((int)psc->QSubMaterial(theOutput.m_shapeKey) >= 0x1E)
                                bMaterial = false;
                            else
                            {
                                iMaterial = psc->QSubMaterial(theOutput.m_shapeKey);
                                bMaterial = true;
                            }
                        }
                    }
                    // Ladder-like materials are not stood on.
                    if (bMaterial && iMaterial >= 0xF && iMaterial <= 0x1D)
                        continue;
                    float newHeight = (worldEnd(2) - worldStart(2)) * theOutput.m_hitFraction + worldStart(2);
                    if (newHeight > gHeightOfFloor)
                    {
                        gHeightOfFloor = newHeight;
                        gElevator = hkGetRigidBody(theDetails[j].m_collidable);
                        hkDebugDisplay::getInstance().displayStar(hkVector4(worldStart(0), worldStart(1), newHeight, 0.0f), 4.0f, 0xFFFFFF00, 0);
                    }
                }
            }
        }
        hkVector4 tempSupportNormal = pConstraint->m_plane;
        if (pbody)
        {
            switch (elayer)
            {
            case 2:
                if (pbody->getMotionType() >= 6)
                {
                    pConstraint->m_extraDownStaticFriction = 0.57700002f;
                    break;
                }
            case 10:
                if (!QCheckSupport())
                {
                    tempSupportNormal.set(0.0f, 0.0f, 1.0f, 0.0f);
                    fsurfaceVerticalComponent = 1.0f;
                    pConstraint->m_dynamicFriction = 0.0f;
                    if (pbody->getMotionType() < 6)
                        pConstraint->m_velocity.setZero4();
                }
                bblockWall = false;
                break;
            case 4:
            case 5:
            case 6:
                if (!QCheckSupport())
                {
                    float fmass = pbody->getMass();
                    if (fmass < bhkCharacterListener::fMoveLimitMass)
                        pConstraint->m_velocity.setZero4();
                    tempSupportNormal.set(0.0f, 0.0f, 1.0f, 0.0f);
                    fsurfaceVerticalComponent = 1.0f;
                }
                bblockWall = false;
                break;
            default:
                if (bcheckspheres && !QStuckQuadriped())
                {
                    // A contact near either capsule end marks the shape as blocked.
                    hkVector4 kDelta;
                    kDelta.setSub4(rpnt.m_contact.getPosition(), top1);
                    float fDistance = kDelta.length4();
                    if (fDistance < fcheckrad)
                        SetStuckQuadriped(true);
                    else
                    {
                        kDelta.setSub4(rpnt.m_contact.getPosition(), top2);
                        if (kDelta.length4() < fcheckrad)
                            SetStuckQuadriped(true);
                    }
                }
                break;
            }
        }
        else
        {
            switch (elayer)
            {
            case 12:
            case 16:
                pConstraint->m_velocity.setZero4();
                break;
            case 14:
                if (QCheckSupport())
                    pConstraint->m_velocity.setZero4();
                break;
            case 20:
                fsurfaceVerticalComponent = 0.0f;
                pConstraint->m_plane(2) = 0.0f;
                pConstraint->m_plane.normalize3();
                break;
            }
        }
        if (!(fsurfaceVerticalComponent >= -0.0099999998f) || !pbody)
            continue;
        bool bCountFlat = true;
        if (fMaxSlope > fsurfaceVerticalComponent)
        {
            bool bnotStep = NotStep(rpnt);
            if (bnotStep)
            {
                if (inewConstraintsAdded < 4 && bblockWall)
                {
                    // Too steep to walk: add a vertical wall constraint next to this one.
                    if (fsurfaceVerticalComponent < 0.20000000298023224)
                        bCountFlat = false;
                    hkSurfaceConstraintInfo* pWall = &arInput.m_constraints[arInput.m_numConstraints];
                    *pWall = *pConstraint;
                    pWall->m_velocity.setZero4();
                    pWall->m_plane(2) = 0.0f;
                    pWall->m_plane.normalize3();
                    inewConstraintsAdded++;
                    arInput.m_numConstraints++;
                    if (!bCountFlat)
                        continue;
                    inumInvalid++;
                }
            }
            else
            {
                if (!QNoAcrobatics())
                    pConstraint->m_dynamicFriction = 0.0f;
                iFlags |= 0x404;
                if (!bFirstShape)
                {
                    tempSupportNormal(2) = 1.0f;
                    float fpenetration = pConstraint->m_plane.getSimdAt(3);
                    fpenetration = fpenetration - fpenetration;
                    tempSupportNormal.normalize3();
                    pConstraint->m_plane = tempSupportNormal;
                    if (fpenetration < 0.0f)
                        fpenetration = 0.0f;
                    pConstraint->m_velocity(2) = fpenetration * 5.0 + 1.0 + pConstraint->m_velocity(2);
                }
                else
                {
                    tempSupportNormal(2) = 1.0f;
                    tempSupportNormal.normalize3();
                }
            }
        }
        else
        {
            if (!QCheckSupport() && QQuadruped())
                AddSupportHeight2(FrontBack, rpnt.m_contact.getPosition());
            SetCanJump(true);
            if (!QNoFriction())
                pConstraint->m_extraDownStaticFriction = 5.770000457763672f;
        }
        SetSupported2(true);
        iSupportCount++;
        SetSupportMaterial(arManifold[i]);
        if (bnormalSet)
            hkSupportNorm.add4(tempSupportNormal);
        else
        {
            bnormalSet = true;
            hkSupportNorm = tempSupportNormal;
        }
        if (QCheckSupport())
            pSupportBody = (bhkRigidBody*)pbody->getUserData();
    }
    UInt32 uiTouched = iSupportCount;
    bAllSurfacesStopped = uiTouched == inumInvalid;
    if (uiTouched && hkSupportNorm.lengthSquared3() > 0.0f)
        hkSupportNorm.normalize3();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::CheckSupport(const hkVector4& arDirection, hkSurfaceInfo& arInfo)
{
    if (hkCharacterProxy* pProxy = (hkCharacterProxy*)phkObject)
    {
        ((bhkWorldObject*)this)->MarkWrite();
        pProxy->checkSupport(arDirection, arInfo);
        ((bhkWorldObject*)this)->MarkWrite();
    }
}

// GLOBAL PC1.2.1 0x00B2E76C XB1.2.1 ? PC1.2 0x00B24584 PC1.1 0x00AE6148 PC1.0 0x00AD0B38 XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fJumpMoveMult = 0.3f;

// GLOBAL PC1.2.1 0x00B2E770 XB1.2.1 ? PC1.2 0x00B24588 PC1.1 0x00AE6150 PC1.0 0x00AD0B40 XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fJumpDoubleMult = 0.5f;

// GLOBAL PC1.2.1 0x00B2E774 XB1.2.1 ? PC1.2 0x00B2458C PC1.1 0x00AE6150 PC1.0 0x00AD0B40 XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fJumpDoubleSkill = 0.75f;

// GLOBAL PC1.2.1 0x00B2E784 XB1.2.1 ? PC1.2 0x00B2459C PC1.1 0x00AE6160 PC1.0 0x00AD0B50 XB1.0 ?. Name src: OR PDB
float bhkCharacterController::fMultipleStepSpeedSquared = 10.0f;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00895060 XB1.2.1 0x8279DEC0 PC1.2 0x006ED4B0 PC1.1 0x0071DCA0 PC1.0 0x0071EF80 XB1.0 ?.
void bhkCharacterController::SetWorld(bhkWorld* apWorld)
{
    bhkWorld* pNew = apWorld;
    bhkWorld* pw = GetWorld();
    if (pw == pNew)
        return;
    if (pw)
    {
        pw->MarkForWrite();
        CleanUp();
        bhkWorldObject* pObject = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
        if (spShapePhantom)
            pObject->Remove();
        pObject = (bhkWorldObject*)(bhkAvoidBox*)spAvoidBox;
        if (spAvoidBox)
            pObject->Remove();
        pw->UnMarkForWrite();
    }
    ClearManifold();
    if (!pNew)
        return;
    if (spShapePhantom)
    {
        if (!QQuadruped() && !QQuickSimulate())
        {
            SetRadius(0.00142876722f);
            SetSize(0.00142876722f);
            SetRadius(0.0f);
        }
        ((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->Add(pNew);
        bhkWorldObject* pObject = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
        pNew->SetDebugObjectColor(pObject, hkColor::rgbFromChars(0x96, 0x96, 0, 0x19));
    }
    bhkWorldObject* pSecond = (bhkWorldObject*)(bhkAvoidBox*)spAvoidBox;
    if (spAvoidBox)
        pSecond->Add(pNew);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00894940 XB1.2.1 0x8279D578 PC1.2 0x006ECD90 PC1.1 0x0071D5F0 PC1.0 0x0071E8D0 XB1.0 ?.
void bhkCharacterController::SetShapeType(SHAPE_TYPES aeType)
{
    if (eShapeType == aeType || (SInt32)aeType >= 2 || !spShapes[aeType])
        return;
    bool bdebugDisp = ((iFlags >> 15) & 1) != 0;
    if (bdebugDisp)
        KillDisplayGeometry();
    eShapeType = aeType;
    hkCharacterProxy* pProxy = (hkCharacterProxy*)phkObject;
    const hkVector4* pPos = pProxy ? &pProxy->getPosition() : &hkVector4::getZero();
    SetShape(GetShape(), *pPos);
    if (bdebugDisp)
        BuildDisplayGeometry(0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
NiAVObject* bhkNiCollisionObject::GetTargetObject() const
{
    return m_pkSceneObject;
}

// Moves the character to a position and reports whether the move is free of penetrating contacts; the three flags enable the
// contact layers that are normally ignored.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008949C0 XB1.2.1 0x8279D630 PC1.2 0x006ECE10 PC1.1 0x0071D670 PC1.0 0x0071E950 XB1.0 ?.
bool bhkCharacterController::CheckGoodPos(const NiPoint3& arPosition, bool abCheckDangerous, bool abCheckActors, bool abCheckGround)
{
    bool bpenetrating = false;
    hkShapePhantom* pp = GethkShapePhantom();
    if (pp->getWorld())
    {
        // Moves the controller to pos, collects what overlaps the phantom there (start points of a zero-length cast)
        // and moves it back to where it was.
        hkClosestCdPointCollector castCollector;
        hkAllCdPointCollector startPointCollector;
        hkLinearCastInput castInput;
        castInput.m_startPointTolerance = 0.01f;
        castInput.m_maxExtraPenetration = 0.01f;
        hkVector4 oldPos;
        GetPosition(oldPos);
        SetPosition(arPosition);
        castInput.m_to = pp->getTransform().getTranslation();
        pp->setPositionAndLinearCast(castInput.m_to, castInput, castCollector, &startPointCollector);
        for (int i = 0; i < startPointCollector.getHits().getSize(); i++)
        {
            const hkRootCdPoint& kHit = startPointCollector.getHits()[i];
            const hkCollidable* pc = kHit.m_rootCollidableB;
            switch (CFilter(pc->getCollisionFilterInfo()).GetLayer())
            {
            case 4: case 5: case 6: case 7:
            case 10: case 11:
                continue;
            case 12: case 16:
                if (abCheckDangerous)
                    break;
                continue;
            case 8: case 20:
                if (abCheckActors)
                    break;
                continue;
            case 17:
                if (!abCheckGround)
                    continue;
            default:
                break;
            }
            bpenetrating |= kHit.m_contact.getDistance() < -0.1f;
        }
        SetPosition(oldPos);
    }
    return !bpenetrating;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00893950 XB1.2.1 0x8279C568 PC1.2 0x006EBD60 PC1.1 0x0071C550 PC1.0 0x0071D830 XB1.0 ?.
void bhkCharacterController::KillDisplayGeometry()
{
    NiAVObject* pav = FindDisplayGeometry();
    if (pav)
    {
        NiNode* pparent = pav->GetParent();
        if (pparent)
            pparent->DetachChild(pav);
    }
    iFlags &= 0xFFFF7FFF;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00894BD0 XB1.2.1 0x8279DA98 PC1.2 0x006ED020 PC1.1 0x0071D870 PC1.0 0x0071EB50 XB1.0 ?.
void bhkCharacterController::SetRadius(float afRadius)
{
    if (iFlags & 1)
        return;
    if (afRadius > fHeight * 0.5f)
        afRadius = fHeight * 0.5f;
    float foldRadius = afRadius <= 0.0f ? fRadius : afRadius;
    if (foldRadius != fDestRadius)
    {
        if (eSizedShapeType == ST_INVALID)
        {
            eSizedShapeType = eShapeType;
            SetShapeType(ST_CAPSULE);
        }
        fDestRadius = foldRadius;
        eSize = CS_SIZING;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008913C0 XB1.2.1 0x8279A3D0 PC1.2 0x006E97D0 PC1.1 0x00719FB0 PC1.0 0x0071B290 XB1.0 ?.
float bhkCharacterController::GetRadius()
{
    float fResult;
    bhkShape* pShape = spShapes[0];
    if (pShape)
    {
        bhkCapsuleShape* pcs = pShape->IsKindOf(&bhkCapsuleShape::ms_RTTI) ? (bhkCapsuleShape*)pShape : 0;
        if (pcs)
        {
            float fCapsule;
            if (pcs->phkObject)
                fCapsule = ((hkCapsuleShape*)pcs->GethkObject())->getRadius();
            else
                fCapsule = hkConvexShapeCinfo::fDefaultRadius;
            fResult = fCapsule;
        }
        else
            fResult = fRadius;
    }
    else
        fResult = fRadius;
    return fResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00890700 XB1.2.1 ? PC1.2 0x006E8AF0 PC1.1 0x00719410 PC1.0 0x0071A670 XB1.0 ?.
void bhkCharacterController::Jump(float afHeight)
{
    eWantState = HK_CHARACTER_JUMPING;
    fJumpHeight = NI2HK(afHeight);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005E1500 XB1.2.1 0x823956E8 PC1.2 0x005E1390 PC1.1 0x005D1B20 PC1.0 0x005D1CB0 XB1.0 ?.
void bhkCharacterController::GetPosition(NiPoint3& arPos)
{
    hkVector4 cntr;
    GetPosition(cntr);
    HK2NI(&arPos, &cntr);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00891440 XB1.2.1 0x8279A450 PC1.2 0x006E9850 PC1.1 0x0071A010 PC1.0 0x0071B2F0 XB1.0 ?.
void bhkCharacterController::GetPosition(hkVector4& arPos)
{
    hkTransform hkt;
    ((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->GetTransform(&hkt);
    hkVector4 cntr;
    cntr.setRotatedDir(hkt.getRotation(), RotCenter);
    hkCharacterProxy* pp = (hkCharacterProxy*)phkObject;
    arPos.setSub4((pp ? pp->getPosition() : hkVector4::getZero()), cntr);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005E1550 XB1.2.1 ? PC1.2 0x005E13E0 PC1.1 - PC1.0 - XB1.0 ?.
bool bhkCharacterController::IsSwimming()
{
    return getState() == 5;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005EA2F0 XB1.2.1 ? PC1.2 0x005EA130 PC1.1 0x005D5F80 PC1.0 0x005D60D0 XB1.0 ?.
void bhkCharacterController::SetFarAwayFlag(bool abFarAway)
{
    if (abFarAway)
        SetFlag(FAR_AWAY, true);
    else
        ClearFlag(FAR_AWAY);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x005EA320 XB1.2.1 ? PC1.2 0x005EA160 PC1.1 0x005D5FB0 PC1.0 0x005D6100 XB1.0 ?.
void bhkCharacterController::SetQuickSimulateFlag(UInt8 aucQuickSimulate)
{
    if (aucQuickSimulate)
        SetFlag(QUICK_SIMULATE, true);
    else
        ClearFlag(QUICK_SIMULATE);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004D9A50 XB1.2.1 ? PC1.2 0x004D9A50 PC1.1 0x004CF5E0 PC1.0 0x004CF800 XB1.0 ?.
void bhkCharacterController::SetPhantomObject(UInt32 auiNode)
{
    if (spShapePhantom)
        spShapePhantom->SetAVObject((NiNode*)(uintptr_t)auiNode, 0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00531E00 XB1.2.1 ? PC1.2 0x00531A50 PC1.1 0x005267A0 PC1.0 0x00526CD0 XB1.0 ?.
NiPoint3* bhkCharacterController::GetProxyPosition()
{
    hkCharacterProxy* pProxy = this ? (hkCharacterProxy*)phkObject : 0;
    return (NiPoint3*)(pProxy ? &pProxy->getPosition() : &hkVector4::getZero());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008907A0 XB1.2.1 0x827991A0 PC1.2 0x006E8B90 PC1.1 0x007194B0 PC1.0 0x0071A710 XB1.0 ?.
void bhkCharacterController::SetVelocityModifier(const NiPoint3& arVelocity, float afTime)
{
    hkVector4 nvm;
    nvm(0) = NI2HK(arVelocity.x);
    nvm(1) = NI2HK(arVelocity.y);
    nvm(2) = NI2HK(arVelocity.z);
    float fInvTime = 1.0f / afTime;
    nvm.mul4(fInvTime);
    hkVector4* pOld = &VelocityMod;
    if (nvm.lengthSquared3() > pOld->lengthSquared3())
    {
        fVelocityTime = afTime;
        *pOld = nvm;
    }
}

// Per-frame character update. Without a world a still character just moves by the rotated velocity. Otherwise a long
// step is split in two, the size change and turn advance, the velocity is put in Havok units in the character frame
// (optionally pitched), the phantom transform follows the heading and roll, and the forward vector is refreshed. A
// state-only update runs the character state once; else each substep checks the support, works out the on-ground flag,
// runs the character state and integrates the proxy, unless a still character sees the same manifold as last time.
// The first five manifold points are cached, the debug colour shows the state, and the push and forward timers run
// down. Returns 2 when a transient flag of 0xE0 is set.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00896000 XB1.2.1 0x8279EAE8 PC1.2 0x006EE450 PC1.1 0x0071EA50 PC1.0 0x0071FD30 XB1.0 ?.
MOVE_RESULTS bhkCharacterController::Move(MoveData& arData)
{
    MoveData* pParams = &arData;
    iFlags &= 0xFFFFFF1F;
    MOVE_RESULTS eres = (MOVE_RESULTS)0;
    if (pParams->fTime == 0.0f || !GethkWorld())
        return MOVE_OK;
    float ftotalTime = pParams->fTime;
    bool bStill = CloseTo(pParams->Displacement, NiPoint3::ZERO, 0.0099999998f);
    bool bStateOnly = QProjectile();
    bool bforceOneStep = false;
    bool bSlowSolve = QQuickSimulate();
    if (bSlowSolve || bStateOnly || (!QStep() && pParams->Displacement.SqrLength() < bhkCharacterController::fMultipleStepSpeedSquared))
        bforceOneStep = true;
    if (!bStill)
    {
        ClearPush();
        fRotMod = 0.0f;
        fRotModTime = 0.0f;
    }
    hkVector4& rPush = VelocityMod;
    bStill &= rPush.equals3(hkVector4Zero, 0.001f);
#ifdef VIBLIVION
    if (bStill && PlayerPhysics::Sliding(*this))
        bStill = false;
    // The player's jump and fall take the multiplied gravity for the length of this call only: saves keep the plain one.
    struct GravityScope
    {
        float& rGravity;
        float fSaved;
        GravityScope(float& arGravity, float afMult) : rGravity(arGravity), fSaved(arGravity) { rGravity = fSaved * afMult; }
        ~GravityScope() { rGravity = fSaved; }
    } kGravityScope(fGravity, PlayerPhysics::GravityMult(*this));
#endif
    if (!bStill)
        SetFlag(8, true);
    else
        ClearFlag(8u);
    HK_TIMER_BEGIN("Character movement", HK_NULL);
    if (!GethkWorld())
    {
        if (!bStill)
        {
            NiMatrix3 rot;
            rot.MakeZRotation(pParams->Angle.z);
            pParams->Displacement = rot * pParams->Displacement;
            NiPoint3 pos;
            GetPosition(pos);
            pos.x = pos.x + pParams->Displacement.x;
            pos.y = pParams->Displacement.y + pos.y;
            pos.z = pParams->Displacement.z + pos.z;
            SetPosition(pos);
        }
    }
    else
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        SInt32 isteps = 1 - (SInt32)(pParams->fTime / -0.05000000074505806f);
#else
        SInt32 isteps = 1 - (SInt32)(pParams->fTime / -0.05000000074505806);
#endif
        if (!bStill && isteps > 1 && !bforceOneStep)
        {
            if (isteps > 2)
                isteps = 2;
            float fScale = 1.0f / isteps;
            pParams->Displacement *= fScale;
            pParams->fTime = fScale * pParams->fTime;
        }
        else
            isteps = 1;
        ChangeSize(ftotalTime);
        ClearSupportMaterial();
        bhkWorldObject* pPhantom = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
        if (iFlags & 1)
            pParams->Angle.z = ApplyRotationModifier(pParams->Angle.z, pParams->fTime);
        hkVector4& rUp = UpVec;
        hkQuaternion kHeading;
        kHeading.setAxisAngle(rUp, -pParams->Angle.z);
        hkStepInfo& rStep = StepInfo;
        rStep.m_deltaTime = pParams->fTime;
        rStep.m_invDeltaTime = 1.0f / pParams->fTime;
        NiPoint3 disp = pParams->Displacement;
        if (!QIsSwimming() && !QChaseBip())
            disp.z = 0.0f;
        float fInv = rStep.m_invDeltaTime;
        disp.x = disp.x * fInv;
        disp.y = fInv * disp.y;
        disp.z = fInv * disp.z;
        hkVector4& rDesired = Direction;
        rDesired(0) = (float)(disp.x * 0.1428767293691635f);
        rDesired(1) = (float)(disp.y * 0.1428767293691635f);
        rDesired(2) = (float)(disp.z * 0.1428767293691635f);
        if (QUseZ() && pParams->Angle.x != 0.0f)
        {
            hkVector4 xAxis;
            xAxis.set(-1.0f, 0.0f, 0.0f, 0.0f);
            hkQuaternion kPitch;
            kPitch.setAxisAngle(xAxis, pParams->Angle.x);
            rDesired.setRotatedDir(kPitch, rDesired);
        }
        RotCenter(2) = fCenter;
        hkQuaternion kNormalized = kHeading;
        kNormalized.m_vec.normalize4();
        hkVector4 kForwardLocal;
        kForwardLocal.set(0.0f, -1.0f, 0.0f, 0.0f);
        hkVector4 down;
        down.setNeg4(rUp);
        hkTransform hkt;
        pPhantom->GetTransform(&hkt);
        hkt.getRotation().set(kNormalized);
        if (fPitchAngle != 0.0f)
        {
            float cs = cos(fPitchAngle);
            float sn = sin(fPitchAngle);
            hkMatrix3 kRoll;
            hkVector4 col0;
            col0.set(1.0f, 0.0f, 0.0f, 0.0f);
            hkVector4 col1;
            col1.set(0.0f, cs, -sn, 0.0f);
            hkVector4 col2;
            col2.set(0.0f, sn, cs, 0.0f);
            kRoll.setCols(col0, col1, col2);
            hkt.getRotation().mul(kRoll);
        }
        if (pPhantom && pPhantom->phkObject)
        {
            hkShapePhantom* pHkPhantom = (hkShapePhantom*)pPhantom->GethkObject();
            pPhantom->MarkWrite();
            pHkPhantom->setTransform(hkt);
            pPhantom->MarkWrite();
        }
        hkVector4 tmpForward;
        tmpForward.setRotatedDir(kHeading, kForwardLocal);
        hkVector4& rForward = ForwardVec;
        if (!bStill || !tmpForward.equals3(rForward, 0.001f))
            fCalculatePitchTimer = bhkCharacterController::fCalculatePitchTimeOut;
        rForward = tmpForward;
        hkCharacterProxy* pp = (hkCharacterProxy*)phkObject;
        hkVector4& rVelocity = OutVelocity;
        bool brunIntegrate = true;
        if (bStateOnly)
        {
            rVelocity = pp ? pp->getLinearVelocity() : hkVector4Zero;
            m_surfaceVelocity = hkVector4Zero;
            HK_TIMER_BEGIN("update character state", HK_NULL);
            GetCurrentState()->Update(*this);
            HK_TIMER_END();
            if (phkObject)
                ((hkCharacterProxy*)phkObject)->setLinearVelocity(rVelocity);
            MoveAsProjectile(rStep.m_deltaTime);
        }
        else
        {
            hkArray<hkRootCdPoint>& rCache = LastManifold;
            while (isteps)
            {
                isteps--;
                gElevator = 0;
                rVelocity = phkObject ? ((hkCharacterProxy*)phkObject)->getLinearVelocity() : hkVector4Zero;
                if (bStill && GetState() != 2)
                    OutVelocity(2) = 0.0f;
                iFlags &= 0xFFFFF9FF;
                SetFlag(CHECKSUPPORT, true);
                InitFrontBack();
                CheckSupport(down, *static_cast<hkSurfaceInfo*>(this));
                iFlags &= 0xFFFEFFFF;
                bool bsupported = m_supportedState == 2
                    && !bAllSurfacesStopped;
                UInt32 uiFlags = iFlags;
                bool bOnGround;
                if (uiFlags & JUMPING)
                {
                    // A jump in progress lands only once it falls back onto ground it can stand on.
                    if (!bsupported && !(((uiFlags & 0x200) ? true : false)))
                        ClearFlag(JUMPING);
                    else if (0.0f >= OutVelocity(2))
                        ClearFlag(JUMPING);
                    else
                    {
                        float fSpeed = rVelocity.length3();
                        if (fSpeed > 0.0f)
                        {
                            hkVector4 kDirection;
                            kDirection.setMul4(1.0f / fSpeed, rVelocity);
                            if (bsupported && (((uiFlags & 0x200) ? true : false))
                                && hkSupportNorm(2) >= fMaxSlope)
                            {
                                kDirection.mul4(hkSupportNorm);
                                float fDot = kDirection(0) + kDirection(1) + kDirection(2);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                if (fDot <= 0.05000000074505806f)
#else
                                if (fDot <= 0.05000000074505806)
#endif
                                    ClearFlag(JUMPING);
                            }
                        }
                    }
                    bOnGround = false;
                }
                else
                    bOnGround = bsupported | (((uiFlags & 0x200) ? true : false));
                SetSupported(bOnGround);
                HK_TIMER_BEGIN("update character state", HK_NULL);
                GetCurrentState()->Update(*this);
                HK_TIMER_END();
#ifdef VIBLIVION
                // Match 60 Hz semi-implicit Euler jump parabola (v0*t + 0.5*g*t^2 + 0.5*g*t*(1/60)) at higher FPS:
                // pre-shift Integrate(dt) vertical velocity by 0.5*g*(1/60 - dt) and undo after Integrate if unblocked.
                bool bAirEulerAdjust = false;
                float fPreAirVelZ = 0.0f;
                float fPostAirRestoreZ = 0.0f;
                const float fRefAirStep = 1.0f / 60.0f;
                if (GetState() == HK_CHARACTER_IN_AIR && rStep.m_deltaTime > 0.0f && fRefAirStep - rStep.m_deltaTime > 1e-6f)
                {
                    GethkWorld()->markForRead();
                    const float fGravZ = GethkWorld()->getGravity()(2);
                    GethkWorld()->unmarkForRead();
                    const float fPreShiftZ = 0.5f * fGravZ * fGravity * (fRefAirStep - rStep.m_deltaTime);
                    rVelocity(2) += fPreShiftZ;
                    bAirEulerAdjust = true;
                    fPreAirVelZ = rVelocity(2);
                    fPostAirRestoreZ = -fPreShiftZ;
                }
#endif
                if (phkObject)
                    ((hkCharacterProxy*)phkObject)->setLinearVelocity(rVelocity);
                brunIntegrate = true;
#ifdef VIBLIVION
                if (bStill && GetState() != 2 && bsupported && pp->getManifold().getSize() <= LastManifold.getSize())
#else
                if (bStill && GetState() != 2 && pp->getManifold().getSize() <= LastManifold.getSize())
#endif
                {
                    // A still character touching the same points as last time does not need to move.
                    brunIntegrate = false;
                    for (int i = 0; !brunIntegrate && i < pp->getManifold().getSize(); i++)
                    {
                        if (!rCache[i].m_contact.getPosition().equals4(pp->getManifold()[i].m_contact.getPosition())
                            || !rCache[i].m_contact.getSeparatingNormal().equals4(pp->getManifold()[i].m_contact.getSeparatingNormal())
                            || rCache[i].m_rootCollidableA != pp->getManifold()[i].m_rootCollidableA
                            || rCache[i].m_rootCollidableB != pp->getManifold()[i].m_rootCollidableB)
                            brunIntegrate = true;
                    }
                }
                if (brunIntegrate)
                {
                    hkCharacterProxy_maxCastIterations = bSlowSolve ? 1 : 4;
                    Integrate(rStep);
                    hkCharacterProxy_maxCastIterations = 4;
#ifdef VIBLIVION
                    if (bAirEulerAdjust && pp)
                    {
                        hkVector4 vPost = pp->getLinearVelocity();
                        if (fabsf(vPost(2) - fPreAirVelZ) < 1e-3f)
                        {
                            vPost(2) += fPostAirRestoreZ;
                            pp->setLinearVelocity(vPost);
                            rVelocity(2) = vPost(2);
                        }
                    }
#endif
                }
                else
                {
                    rVelocity = hkVector4Zero;
                    if (phkObject)
                        ((hkCharacterProxy*)phkObject)->setLinearVelocity(rVelocity);
                }
                if (gElevator && !GetFlag(JUMPING))
                {
                    // Debug view: lift the watched character by its height offset.
                    ((bhkWorldObject*)this)->MarkWrite();
                    hkCharacterProxy* pWatched = (hkCharacterProxy*)((bhkWorldObject*)this)->MarkRead();
                    hkVector4 pos = pWatched->getPosition();
                    float fLift = gElevator->getLinearVelocity()(2) * rStep.m_deltaTime;
                    pos(2) = gHeightOfFloor + RotCenter(2) + fLift;
                    hkDebugDisplay::getInstance().displayStar(pos, 4.0f, 0xFFFF0000, 0);
                    pWatched->setPosition(pos);
                    pos(2) = fLift + gHeightOfFloor;
                    hkDebugDisplay::getInstance().displayStar(pos, 4.0f, 0xFF00FFFF, 0);
                    ((bhkWorldObject*)this)->MarkWrite();
                }
                eWantState = HK_CHARACTER_MAX_STATE_ID;
            }
            int iclr = pp->getManifold().getSize() > 5 ? 5 : pp->getManifold().getSize();
            for (int i = 0; i < iclr; i++)
            {
                if (!(i < rCache.getSize()))
                {
                    rCache.pushBack(pp->getManifold()[i]);
                }
                else
                {
                    rCache[i] = pp->getManifold()[i];
                }
            }
        }
        CalculatePitch();
        if (iFlags & 0xE0)
            eres = (MOVE_RESULTS)2;
        NiColor stateColor;
        if (QStep())
        {
            stateColor = NiColor(1.0f, 0.2f, 0.0f);
        }
        else if (!brunIntegrate)
        {
            stateColor = NiColor(0.0f, 1.0f, 0.2f);
        }
        else
        {
            switch (GetState())
            {
            case 2:
                stateColor = NiColor(0.0f, 0.5f, 1.0f);
                break;
            case 5:
                stateColor = NiColor(0.5f, 0.0f, 0.5f);
                break;
            default:
                stateColor = NiColor(1.0f, 1.0f, 0.0f);
                break;
            }
        }
        if (GetWorld())
        {
            hkUint32 uiColor = hkColor::rgbFromFloats(stateColor.r, stateColor.g, stateColor.b, 0.13725491f);
            GetWorld()->SetDebugObjectColor((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom, uiColor);
        }
        MoveAvoidBox(pParams->iMoveDirection, pParams->Angle.z);
        if (NiAVObject* pav = FindDisplayGeometry())
        {
            if (NiMaterialProperty* pmp = (NiMaterialProperty*)pav->GetProperty(NiProperty::MATERIAL))
                pmp->SetEmissiveColor(stateColor);
        }
    }
    HK_TIMER_END();
    if (0.0f < fVelocityTime)
    {
        fVelocityTime = fVelocityTime - ftotalTime;
        if (fVelocityTime <= 0.0f)
        {
            fVelocityTime = 0.0f;
            rPush.setZero4();
        }
    }
    if (!QShouldCalulatePitch())
        fCalculatePitchTimer = fCalculatePitchTimer - ftotalTime;
    ClearFlag(FOLLOWRAGDOLL);
    return eres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005E14E0 XB1.2.1 ? PC1.2 0x005E1370 PC1.1 0x005D1B00 PC1.0 0x005D1C90 XB1.0 ?.
void bhkCharacterListener::SetStickyCollisions(const bool& bSticky)
{
    bStickyCollisions = bSticky;
    if (!bSticky)
        iNumCollisions = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00628E70 XB1.2.1 ? PC1.2 0x00628C30 PC1.1 0x00616C80 PC1.0 0x00616DD0 XB1.0 ?.
bool bhkCharacterListener::StuckToSomeone()
{
    return bStickyCollisions && iNumCollisions > 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008927E0 XB1.2.1 0x827992A8 PC1.2 0x006EABF0 PC1.1 0x0071B430 PC1.0 0x0071C710 XB1.0 ?.
void bhkCharacterController::SetAvoidBoxEnabled(bool abTF)
{
    if (!spAvoidBox)
        return;
    bhkAvoidBox* pBox = (bhkAvoidBox*)(bhkAvoidBox*)spAvoidBox;
    bool bEnabled = pBox->bDisabled == 0;
    if (abTF == bEnabled)
        return;
    if (abTF)
    {
        pBox->SetDisabled(false);
        pBox = (bhkAvoidBox*)(bhkAvoidBox*)spAvoidBox;
        pBox->Add(GetWorld());
    }
    else
    {
        pBox->Remove();
        ((bhkAvoidBox*)(bhkAvoidBox*)spAvoidBox)->SetDisabled(true);
    }
}

// Casts short rays from the character towards the facing direction against the overlapping triangle-shaped
// collidables (shape types 3, 9 and 0x18), stepping up three times; true when a shape is hit only from the far side.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00892D90 XB1.2.1 0x8279BDC0 PC1.2 0x006EB1A0 PC1.1 0x0071BA10 PC1.0 0x0071CCF0 XB1.0 ?.
bool bhkCharacterController::CheckInsideOfObject()
{
    bhkWorldObject* pObject = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
    bhkSimpleShapePhantom* pp = (bhkSimpleShapePhantom*)pObject;
    hkSimpleShapePhantom* phkPhantom = pp ? **pp : 0;
    float fhghtAdj = fActorHeight * 0.25f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fReach = GetRadius() + 4.572055339813232f;
#else
    float fReach = GetRadius() + 4.572055339813232;
#endif
    hkVector4 posOffset;
    posOffset.set(0.0f, fReach, 0.0f, 0.0f);
    hkTransform hkt;
    pObject->GetTransform(&hkt);
    posOffset.setRotatedDir(hkt.getRotation(), posOffset);
    hkVector4 worldStart;
    GetPosition(worldStart);
    hkVector4 worldEnd;
    worldEnd.setAdd4(worldStart, posOffset);
    for (int icols = 0; icols < phkPhantom->getCollisionDetails().getSize(); icols++)
    {
        const hkCollidable* pcollidable = phkPhantom->getCollisionDetails()[icols].m_collidable;
        if (!pcollidable)
            continue;
        UInt32 elayer = CFilter(pcollidable->getCollisionFilterInfo()).GetLayer();
        switch (elayer)
        {
        case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 16: case 17: case 20:
            continue;
        }
        hkShape* ps = (hkShape*)pcollidable->getShape();
        hkShapeType etype = ps->getType();
        if (etype != 3 && etype != 9 && etype != 0x18)
            continue;
        hkShapeRayCastOutput theOutput;
        theOutput.m_hitFraction = 1.0f;
        hkShapeRayCastInput theInput;
        theInput.m_from.setTransformedInversePos(pcollidable->getTransform(), worldStart);
        theInput.m_to.setTransformedInversePos(pcollidable->getTransform(), worldEnd);
        bool bhit = false;
        for (UInt32 I = 0; I < 3; I++)
        {
            theOutput.m_hitFraction = 1.0f;
            theInput.m_from(2) += fhghtAdj;
            theInput.m_to(2) += fhghtAdj;
            ps->castRay(theInput, theOutput);
            if (theOutput.hasHit())
            {
                bhit = true;
                break;
            }
        }
        // the same rays backwards: a hit only from the far side counts
        theInput.m_from.setTransformedInversePos(pcollidable->getTransform(), worldEnd);
        theInput.m_to.setTransformedInversePos(pcollidable->getTransform(), worldStart);
        if (bhit)
            continue;
        for (UInt32 I = 0; I < 3; I++)
        {
            theOutput.m_hitFraction = 1.0f;
            theInput.m_from(2) += fhghtAdj;
            theInput.m_to(2) += fhghtAdj;
            ps->castRay(theInput, theOutput);
            if (theOutput.hasHit())
                return true;
        }
    }
    return false;
}

// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif
class PlayerCharacter;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004121A0 XB1.2.1 ? PC1.2 0x00412170 PC1.1 0x004117B0 PC1.0 0x00411910 XB1.0 ?.

// FUNCTION PC1.2.1 0x005322E0 XB1.2.1 0x82286A50 PC1.2 0x00531F40 PC1.1 0x00526C60 PC1.0 0x00527170 XB1.0 ?.

// FUNCTION PC1.2.1 0x00538C80 XB1.2.1 0x8228E348 PC1.2 0x00538CD0 PC1.1 0x0052D5D0 PC1.0 0x0052DB60 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008909D0 XB1.2.1 ? PC1.2 0x006E8DC0 PC1.1 0x00832A70 PC1.0 0x0071A910 XB1.0 ?.

// FUNCTION PC1.2.1 0x00564B30 XB1.2.1 ? PC1.2 0x00564A90 PC1.1 0x00557DC0 PC1.0 0x00799F60 XB1.0 ?.

// Game units to Havok units.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004529E0 XB1.2.1 ? PC1.2 0x004529C0 PC1.1 0x0044CBA0 PC1.0 0x0044CD00 XB1.0 ?.
hkVector4* NI2HK(hkVector4* apOut, const NiPoint3* apIn)
{
    float dScale = 0.1428767293691635f;
    (*apOut)(0) = (float)(apIn->x * dScale);
    (*apOut)(1) = (float)(apIn->y * dScale);
    (*apOut)(2) = (float)(apIn->z * dScale);
    return apOut;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008904E0 XB1.2.1 ? PC1.2 0x006E88D0 PC1.1 0x00719240 PC1.0 0x00718EB0 XB1.0 ?.
bool CloseTo(const NiPoint3& arA, const NiPoint3& arB, float afTolerance)
{
    return CloseTo(arA.x, arB.x, afTolerance) && CloseTo(arA.y, arB.y, afTolerance) && CloseTo(arA.z, arB.z, afTolerance);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00893200 XB1.2.1 0x8279C150 PC1.2 0x006EB610 PC1.1 0x0071BE80 PC1.0 0x0071D160 XB1.0 ?.
void bhkCharacterController::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        bhkCharacterControllerCinfo* pi = (bhkCharacterControllerCinfo*)pInfo;
        if (pi)
        {
            delete pi;
        }
        pInfo = 0;
    }
}

// Creates a capsule from two Gamebryo points and a radius.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008905E0 XB1.2.1 0x82798A88 PC1.2 0x006E89D0 PC1.1 0x00719310 PC1.0 0x0071A570 XB1.0 ?.
bhkCapsuleShape* CreateCapsuleShape(const NiPoint3* apPointA, const NiPoint3* apPointB, float afRadius)
{
    return new bhkCapsuleShape(*apPointA, *apPointB, afRadius);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkCharacterController::QCheckSupport() const
{
    return GetFlag(CHECKSUPPORT);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float bhkCharacterController::QJumpFallVelocityMin()
{
    return fJumpFallVelocityMin;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkCharacterController::QNoAcrobatics() const
{
    return GetFlag(CHASEBIP | FOLLOWRAGDOLL);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkCharacterController::QQuickSimulate() const
{
    return GetFlag(QUICK_SIMULATE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCharacterController::SetSupported2(bool abSet)
{
    if (abSet) SetFlag(SUPPORT2, true);
    else ClearFlag(SUPPORT2);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float bhkCharacterControllerCinfo::QScale()
{
    return fScale;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float bhkCharacterControllerCinfo::QScaledStepHeight()
{
    float fHeight = fScale * fStepHeight;
    return fHeight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bhkShape* bhkCharacterControllerCinfo::QShape()
{
    return spShape;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SHAPE_TYPES bhkCharacterControllerCinfo::QShapeType()
{
    return eShapeType;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkCharacterListener::QNoFriction() const
{
    return GetFlag(NOFRICTION);
}

