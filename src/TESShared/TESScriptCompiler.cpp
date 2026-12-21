// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESScriptCompiler.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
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
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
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
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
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
#include "TESShared/TESConditionItem.h"
#include "OblivionVersion.h"
#include "BSShared/BSAssert.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <malloc.h>
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <time.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Oblivion/AI/AlarmPackage.h"
#include "TESShared/TESForm.h"
#include "BSHavok/bhkAvoidBox.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/HDRShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Oblivion/AI/FleePackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/Menus/DialogMenu.h"
#include "Oblivion/Interface/Menus/EnchantmentMenu.h"
#include "Oblivion/Interface/Menus/LevelUpMenu.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/SpellMakingMenu.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Misc/MoviePlayer.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/Pathfinding/AStarWorld.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/Renderer.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLevCreature.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESQuestStage.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSound.h"
#include "Oblivion/AI/LowProcess.h"
#include "TESShared/TESLevSpell.h"
#include "TESShared/TESScriptShared.h"
#include "TESShared/TESTerrainLODManager.h"
#include "TESShared/Expression.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Misc/Main.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif

// FUNCTION PC1.2.1 0x004FCD60 XB1.2.1 0x82243A60 PC1.2 0x004FCEB0 PC1.1 0x004F2860 PC1.0 0x004F2D30 XB1.0 ?.
ScriptCompileData::ScriptCompileData()
{
    uiLastLineNumber = 0;
    uiInputOffset = 0;
    uiOutputOffset = 0;
    char* pBuffer = (char*)g_formHeap.AllocateMemory(0x4000, 1);
    memset(pBuffer, 0, 0x4000);
    pOutput = pBuffer;
    *(UInt32*)pBuffer = 0;
    memset(&header, 0, sizeof(header));
    *(UInt32*)pOutput = 0;
    eCompilerIndex = DEFAULT_COMPILER;
    bIsPartialScript = false;
    pCurrentScript = 0;
    cScriptName.Set("", 0);
    eLastError = ERROR_SCRIPT_NOERROR;
}

// FUNCTION PC1.2.1 0x004FF440 XB1.2.1 0x82243B38 PC1.2 0x004FF590 PC1.1 0x004F5400 PC1.0 0x004F58D0 XB1.0 ?.
ScriptCompileData::~ScriptCompileData()
{
    ClearAllScriptLines();
    ClearAllReferenceObjects();
    ClearAllVariables();
    char* pData = pOutput;
    g_formHeap.FreeIfNotNull(pData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FCC90 XB1.2.1 ? PC1.2 0x004FCDE0 PC1.1 0x004F27D0 PC1.0 0x004F2CA0 XB1.0 ?.
void ScriptCompileData::ClearAllScriptLines()
{
    BSSimpleList<SCRIPT_LINE*>* pList = &listLines;
    while (pList && !pList->IsEmpty())
    {
        delete pList->m_item;
        pList->RemoveHead();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FD520 XB1.2.1 ? PC1.2 0x004FD670 PC1.1 0x004F2FE0 PC1.0 0x004F34B0 XB1.0 ?.
void ScriptCompileData::ClearAllReferenceObjects()
{
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects;
    while (pList && !pList->IsEmpty())
    {
        SCRIPT_REFERENCED_OBJECT* pRef = (SCRIPT_REFERENCED_OBJECT*)pList->m_item;
        if (pRef)
        {
            delete pRef;
        }
        pList->RemoveHead();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FD580 XB1.2.1 ? PC1.2 0x004FD6D0 PC1.1 0x004F3040 PC1.0 0x004F3510 XB1.0 ?.
void ScriptCompileData::ClearAllVariables()
{
    BSSimpleList<ScriptVariable*>* pList = &listVariables;
    while (pList && !pList->IsEmpty())
    {
        ScriptVariable* pVar = pList->m_item;
        if (pVar)
            delete pVar;
        pList->RemoveHead();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FD5F0 XB1.2.1 0x82243CD8 PC1.2 0x004FD740 PC1.1 0x004F30A0 PC1.0 0x004F3570 XB1.0 ?.
bool ScriptCompileData::GetVariable(SCRIPT_WORD* apCurrentWord)
{
    size_t size = strlen(apCurrentWord->pText);
    if (apCurrentWord->pForm)
    {
        Script* pScript = 0;
        TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(apCurrentWord->pForm);
        if (pRef)
        {
            pRef->InitScript();
            pScript = pRef->GetScriptPointer();
        }
        else
        {
            TESScriptableForm* pScriptable = dynamic_cast<TESScriptableForm*>(apCurrentWord->pForm);
            pScript = pScriptable ? pScriptable->GetFormScript() : 0;
        }
        if (!pScript)
        {
            apCurrentWord->uiVariableID = 0;
            return false;
        }
        apCurrentWord->cVariableType = pScript->FindVariable(apCurrentWord->pText, &apCurrentWord->uiVariableID);
        if (apCurrentWord->cVariableType)
            return true;
        apCurrentWord->uiVariableID = 0;
        return false;
    }
    apCurrentWord->uiVariableID = 0;
    for (BSSimpleList<ScriptVariable*>* pList = &listVariables; pList; pList = pList->m_pkNext)
    {
        if (!pList->m_item)
            break;
        ScriptVariable* pVar = pList->m_item;
        if (!_strnicmp(pVar->cName.m_data, apCurrentWord->pText, size))
        {
            char nextchar = pVar->cName.m_data[size];
            if (!isalnum(nextchar) && nextchar != '-' && nextchar != '_')
            {
                apCurrentWord->cVariableType = pVar->data.bIsInteger ? 's' : 'f';
                apCurrentWord->uiVariableID = pVar->data.uiID;
                return true;
            }
        }
    }
    if (pCurrentScript)
    {
        apCurrentWord->cVariableType = pCurrentScript->FindVariable(apCurrentWord->pText, &apCurrentWord->uiVariableID);
        if (apCurrentWord->cVariableType)
            return true;
    }
    if (pDataHandler->GetGlobal(apCurrentWord->pText) && GetReferencedObject(apCurrentWord, 0, 0))
    {
        apCurrentWord->cVariableType = 'G';
        apCurrentWord->uiVariableID = 0;
        return true;
    }
    apCurrentWord->cVariableType = 0;
    apCurrentWord->uiVariableID = 0;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FCE30 XB1.2.1 0x82243EF8 PC1.2 0x004FCF80 PC1.1 0x004F2920 PC1.0 0x004F2DF0 XB1.0 ?.
void ScriptCompiler::ScriptError(ScriptCompileData* apCompileData, const char* text, ...)
{
#ifdef VIBLIVION
    char buffer[0x400];   // some messages quote the whole line
    va_list kArgs;
    va_start(kArgs, text);
    vsnprintf(buffer, sizeof(buffer), text, kArgs);
    va_end(kArgs);
#else
    char buffer[0x104];
    va_list kArgs;
    va_start(kArgs, text);
    vsprintf(buffer, text, kArgs);
#endif
    BSStringT<char> cErrorMessage;
    cErrorMessage.SPrintF("Script '%s', line %d:\n%s", apCompileData->cScriptName.String(), apCompileData->uiLastLineNumber, buffer);
    if (apCompileData->eCompilerIndex == SYSTEM_WINDOW_COMPILER)
        Interface::PrintLine("%s", cErrorMessage.m_data);   // not as the format: the script's text may hold a %
    else
        Warning("%s", cErrorMessage.m_data);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FD060 XB1.2.1 ? PC1.2 0x004FD1B0 PC1.1 0x004F2B40 PC1.0 0x004F3010 XB1.0 ?.
bool ScriptCompileData::VerifyReferencedObjectList()
{
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects;
    while (pList && pList->m_item)
    {
        SCRIPT_REFERENCED_OBJECT* pRef = (SCRIPT_REFERENCED_OBJECT*)pList->m_item;
        pList = pList->m_pkNext;
        if (!pRef->pForm && !pRef->uiVariableID)
        {
            ScriptCompiler::ScriptError(this, "Unknown referenced object '%s'.", pRef->cEditorID.m_data);
            return false;
        }
    }
    return true;
}

// Reads and parses the next line of the script, queuing it on listLines. Returns the type of the line, or 0xFFFF at the end of the script or on error.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FF4C0 XB1.2.1 0x82244308 PC1.2 0x004FF610 PC1.1 0x004F5470 PC1.0 0x004F5940 XB1.0 ?.
SCRIPT_OUTPUT ScriptCompiler::GetNextExpression(ScriptCompileData* apCompileData)
{
    if (apCompileData->uiInputOffset >= strlen(apCompileData->input))
        return SCRIPT_DONE;
    SCRIPT_LINE* pNewLine = new SCRIPT_LINE();
    pNewLine->uiLineNumber = apCompileData->uiLastLineNumber + 1;
    UInt32 uiRead = ScriptCompiler::GetNextLine(apCompileData, pNewLine);
    if (uiRead == 0)
    {
        apCompileData->eLastError = pNewLine->eScriptError;
        delete pNewLine;
        return SCRIPT_DONE;
    }
    apCompileData->uiInputOffset += uiRead;
    SCRIPT_WORD currentWord;
    if (!ScriptCompiler::GetNextWord(apCompileData, &currentWord, pNewLine->pLine, pNewLine->uiOffset, 1, 1))
    {
        ScriptCompiler::ScriptError(apCompileData, "Syntax Error\r\n%s\r\nCould not parse this line.", pNewLine->pLine);
        delete pNewLine;
        return SCRIPT_DONE;
    }
    pNewLine->uiRefObjectIndex = currentWord.uiRefObjectIndex;
    bool bFound = currentWord.cVariableType == 'X';
    if (bFound)
    {
        if (currentWord.eFunctionCode >= 0x100 && currentWord.eFunctionCode < CONSOLE_COMMAND_COUNT && apCompileData->eCompilerIndex != SYSTEM_WINDOW_COMPILER)
        {
            bFound = false;
            ScriptCompiler::ScriptError(apCompileData, "Script command \"%s\" is a console-only command.", currentWord.pText);
        }
    }
    else
    {
        apCompileData->uiLastLineNumber++;
        ScriptCompiler::ScriptError(apCompileData, "Script command \"%s\" not found.", currentWord.pText);
        apCompileData->eLastError = ERROR_SCRIPT_UNHANDLEDCOMMAND;
    }
    if (bFound)
    {
        pNewLine->sExpression = (SCRIPT_OUTPUT)currentWord.eFunctionCode;
#ifdef VIBLIVION
        // The two overlap, which strcpy does not allow and faster ones get wrong.
        memmove(pNewLine->pLine, pNewLine->pLine + pNewLine->uiOffset, strlen(pNewLine->pLine + pNewLine->uiOffset) + 1);
#else
        strcpy(pNewLine->pLine, pNewLine->pLine + pNewLine->uiOffset);
#endif
        pNewLine->uiSize -= pNewLine->uiOffset;
        apCompileData->uiLastLineNumber = (UInt32)pNewLine->uiLineNumber;
        if (pNewLine->sExpression == FLOW_SCRIPTNAME)
        {
            UInt32 uiOffset = 0;
            SCRIPT_WORD scriptWord;
            if (ScriptCompiler::GetNextWord(apCompileData, &scriptWord, pNewLine->pLine, uiOffset, 0, 0))
                apCompileData->cScriptName.Set(scriptWord.pText, 0);
            else
            {
                ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Missing script name.");
                apCompileData->eLastError = ERROR_SCRIPT_SCRIPT_NAME_MISSING;
                delete pNewLine;
                return SCRIPT_DONE;
            }
        }
        apCompileData->GetScriptLineList()->Append(pNewLine);
        return (SCRIPT_OUTPUT)pNewLine->sExpression;
    }
    delete pNewLine;
    return SCRIPT_DONE;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ScriptCompiler::CheckQuotes(const char* apExpLine, UInt32 auiLineOffset)
{
    int count = 0;
    for (int offset = auiLineOffset; apExpLine[offset]; offset++)
    {
        if (apExpLine[offset] == '"')
            count++;
    }
    if (count < 2 || (count & 1))
        return false;
    return true;
}

// Copies the next line of the script into a line buffer, dropping comments and leading blanks.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FCF10 XB1.2.1 0x82244618 PC1.2 0x004FD060 PC1.1 0x004F29F0 PC1.0 0x004F2EC0 XB1.0 ?.
SInt32 ScriptCompiler::GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine)
{
    const char* input = apCompileData->input + apCompileData->uiInputOffset;
    SInt32 offset = 0;
    bool blankLine = true;
    for (;;)
    {
        char ch = input[offset++];
        if (ch && ch != '\r')
        {
            if (ch != ';')
            {
                if (pScriptLine->uiSize + 1 >= 0x200)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Max script line length (%d characters) exceeded.", 0x200);
                    pScriptLine->eScriptError = ERROR_SCRIPT_LINE_TOO_LONG;
                    return 0;
                }
                if (isalnum((unsigned char)ch) || ch == '"')
                    blankLine = false;
                if (blankLine)
                    continue;
                pScriptLine->pLine[pScriptLine->uiSize] = ch;
                pScriptLine->uiSize++;
                continue;
            }
            do
            {
                if (ch == '\n')
                    break;
                ch = input[offset++];
            } while (ch);
        }
        if (ch && input[offset] == '\n')
            offset++;
        if (!blankLine)
        {
            while (pScriptLine->uiSize)
            {
                char cLast = pScriptLine->pLine[pScriptLine->uiSize - 1];
                if (cLast != ' ' && cLast != '\t')
                    break;
                pScriptLine->uiSize--;
                pScriptLine->pLine[pScriptLine->uiSize] = 0;
            }
            if (pScriptLine->uiSize)
            {
                pScriptLine->pLine[pScriptLine->uiSize] = 0;
                return offset;
            }
        }
        else if (!ch)
            return 0;
        *(UInt32*)pScriptLine += 1;
        pScriptLine->uiSize = 0;
        memset(pScriptLine->pLine, 0, sizeof(pScriptLine->pLine));
    }
}

// Counts the lines of the current begin/end block, up to its end.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004FD370 XB1.2.1 0x82245D18 PC1.2 0x004FD4C0 PC1.1 0x004F2C50 PC1.0 0x004F3120 XB1.0 ?.
int ScriptCompiler::CountBlockLines(ScriptCompileData* apCompileData, SCRIPT_LINE* apStartingLine)
{
    int iCount = 0;
    int bFound = 0;
    BSSimpleList<SCRIPT_LINE*>* pList = apCompileData->GetScriptLineList();
    if (pList)
    {
        do
        {
            if (pList->IsEmpty())
                break;
            if (bFound)
                return iCount;
            SCRIPT_LINE* pCurrentLine = pList->m_item;
            if (pCurrentLine->uiLineNumber > apStartingLine->uiLineNumber)
            {
                switch (pCurrentLine->sExpression)
                {
                case FLOW_BEGIN:
                    ScriptCompiler::ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                    return -1;
                case 0x11:
                    bFound = 1;
                    break;
                case FLOW_SHORT:
                case FLOW_LONG:
                case FLOW_FLOAT:
                    break;
                case SCRIPT_DONE:
                    ScriptCompiler::ScriptError(apCompileData, "Begin without matching end starting on line %d.", apStartingLine->uiLineNumber);
                    return -1;
                default:
                    iCount++;
                    break;
                }
            }
            pList = pList->m_pkNext;
        } while (pList);
        if (bFound)
            return iCount;
    }
    ScriptCompiler::ScriptError(apCompileData, "Mismatched begin/end block starting on line %d.", apStartingLine->uiLineNumber);
    return -1;
}

// Checks that every script line is inside a begin/end block and that the blocks do not nest.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004FD2A0 XB1.2.1 0x82245B90 PC1.2 0x004FD3F0 PC1.1 0x004F2B80 PC1.0 0x004F3050 XB1.0 ?.
bool ScriptCompiler::VerifyBlocks(ScriptCompileData* apCompileData)
{
    bool bInside = false;
    BSSimpleList<SCRIPT_LINE*>* pList = apCompileData->GetScriptLineList();
    if (pList)
    {
        do
        {
            if (pList->IsEmpty())
                break;
            SCRIPT_LINE* pCurrentLine = pList->m_item;
            switch (pCurrentLine->sExpression)
            {
            case FLOW_BEGIN:
                if (bInside)
                {
                    apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
                    ScriptCompiler::ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                    return false;
                }
                bInside = true;
                break;
            case 0x11:
                if (!bInside)
                {
                    apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
                    ScriptCompiler::ScriptError(apCompileData, "End without matching Begin.");
                    return false;
                }
                bInside = false;
                break;
            case FLOW_SHORT:
            case FLOW_LONG:
            case FLOW_FLOAT:
            case FLOW_SCRIPTNAME:
            case FLOW_REF:
                break;
            default:
                if (!bInside)
                {
                    apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
                    ScriptCompiler::ScriptError(apCompileData, "All script commands must be inside a begin/end block.");
                    return false;
                }
                break;
            }
            pList = pList->m_pkNext;
        } while (pList);
    }
    return true;
}

// Reads the next token of a script line into a word, resolving references and variables. Returns the length of the token, or 0 on error.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FD7C0 XB1.2.1 0x822447C8 PC1.2 0x004FD910 PC1.1 0x004F3270 PC1.0 0x004F3740 XB1.0 ?.
int ScriptCompiler::GetNextWord(ScriptCompileData* apCompileData, SCRIPT_WORD* apNextWord, const char* apExpLine, UInt32& auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef)
{
    ScriptCompiler::SkipWhiteSpace(apExpLine, auiLineOffset);
    SInt32 offset = 0;
    if (apExpLine[auiLineOffset] == '"')
    {
        if (!CheckQuotes(apExpLine, auiLineOffset))
        {
            ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Mismatched quotes.");
            return 0;
        }
        char* quote1 = (char*)strchr(apExpLine + auiLineOffset, '"');
        *quote1 = ' ';
        char* quote2 = (char*)strchr(apExpLine + auiLineOffset, '"');
        *quote2 = 0;
        strcpy(apNextWord->pText, quote1 + 1);
        offset = strlen(apNextWord->pText);
        *quote1 = '"';
        *quote2 = '"';
        auiLineOffset += offset + 2;
        if (apExpLine[auiLineOffset] == '.')
        {
            if (!abAllowVariable)
            {
                ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Reference not allowed in this context.");
                return 0;
            }
            if (apNextWord->uiRefObjectIndex > 0)
            {
                ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Invalid reference syntax.");
                return 0;
            }
            ++auiLineOffset;
            if (!apCompileData->GetReferencedObject(apNextWord, 0, abAllowUnknownRef))
            {
                ScriptCompiler::ScriptError(apCompileData, "Unknown object '%s'.", apNextWord->pText);
                return 0;
            }
            return GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
        }
        apNextWord->pText[offset] = 0;
    }
    if (!offset)
    {
        for (;;)
        {
            if (!isalnum((int)apExpLine[auiLineOffset]) && apExpLine[auiLineOffset] != '.' &&
                apExpLine[auiLineOffset] != '-' && apExpLine[auiLineOffset] != '_')
                break;
            apNextWord->pText[offset] = apExpLine[auiLineOffset];
            ++auiLineOffset;
            offset++;
            if (apNextWord->pText[offset - 1] == '.' && isalpha((int)apNextWord->pText[0]))
            {
                if (!abAllowVariable)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Reference not allowed in this context.");
                    return 0;
                }
                if (apNextWord->uiRefObjectIndex != 0)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Invalid reference syntax.");
                    return 0;
                }
                apNextWord->pText[offset - 1] = 0;
                if (!apCompileData->GetReferencedObject(apNextWord, 0, abAllowUnknownRef))
                {
                    ScriptCompiler::ScriptError(apCompileData, "Unknown object '%s'.", apNextWord->pText);
                    return 0;
                }
                return GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
            }
            apNextWord->pText[offset] = 0;
        }
    }
    if (abAllowVariable)
    {
        if (apNextWord->uiRefObjectIndex > 0)
        {
            if (!apCompileData->GetVariable(apNextWord) && !ScriptCompiler::GetFunction(apNextWord))
            {
                ScriptCompiler::ScriptError(apCompileData, "Unknown variable or function '%s'.", apNextWord->pText);
                return 0;
            }
            SCRIPT_REFERENCED_OBJECT* pScriptRefObj = apCompileData->GetReferencedObject(apNextWord->uiRefObjectIndex);
            TESObjectREFR* pRefTest = dynamic_cast<TESObjectREFR*>((TESForm*)pScriptRefObj->pForm);
            TESQuest* pQuestTest = dynamic_cast<TESQuest*>((TESForm*)pScriptRefObj->pForm);
            if (!pRefTest && !pQuestTest)
            {
                if (!abAllowUnknownRef)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Syntax error.  Invalid reference '%s' (only quests and object references are allowed in this context).", ((TESForm*)pScriptRefObj->pForm)->GetFormEditorID());
                    return 0;
                }
            }
            else if (pQuestTest && apNextWord->cVariableType == 'X')
            {
                ScriptCompiler::ScriptError(apCompileData, "Syntax error.  Functions may not be called on quests.");
                return 0;
            }
        }
        if (apNextWord->cVariableType == 0)
        {
            if (!apCompileData->GetVariable(apNextWord))
                ScriptCompiler::GetFunction(apNextWord);
        }
    }
    return offset;
}

// Counts the lines of the current if block, up to its else, elseif or endif.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FD430 XB1.2.1 0x82245E50 PC1.2 0x004FD580 PC1.1 0x004F2D00 PC1.0 0x004F31D0 XB1.0 ?.
int ScriptCompiler::CountIfLines(ScriptCompileData* apCompileData, SCRIPT_LINE* apStartingLine)
{
    int count = 0;
    int nested = 0;
    int done = 0;
    BSSimpleList<SCRIPT_LINE*>* pList = apCompileData->GetScriptLineList();
    if (pList)
    {
        do
        {
            if (pList->IsEmpty())
                break;
            if (done)
                return count;
            SCRIPT_LINE* pCurrentLine = pList->m_item;
            if (pCurrentLine->uiLineNumber > apStartingLine->uiLineNumber)
            {
                switch (pCurrentLine->sExpression)
                {
                case FLOW_SHORT:
                case FLOW_LONG:
                case FLOW_FLOAT:
                    break;
                case FLOW_IF:
                    count++;
                    nested++;
                    if (nested >= 10)
                    {
                        ScriptCompiler::ScriptError(apCompileData, "Max nesting of %d exceeded.", 10);
                        return -1;
                    }
                    break;
                case FLOW_ELSE:
                case FLOW_ELSEIF:
                    if (!nested)
                        done = 1;
                    else
                        count++;
                    break;
                case FLOW_ENDIF:
                    if (!nested)
                        done = 1;
                    else
                    {
                        nested--;
                        count++;
                    }
                    break;
                case SCRIPT_DONE:
                    ScriptCompiler::ScriptError(apCompileData, "Mismatched if/else/endif.");
                    return -1;
                default:
                    count++;
                    break;
                }
            }
            pList = pList->m_pkNext;
        } while (pList);
        if (done)
            return count;
    }
    ScriptCompiler::ScriptError(apCompileData, "Mismatched if/else/endif block starting on line %d.", apStartingLine->uiLineNumber);
    return -1;
}

// Resolves a referenced object of the script, adding it to the reference list. Name src: OR PDB
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FD0A0 XB1.2.1 0x82244C28 PC1.2 0x004FD1F0 PC1.1 0x004F2DE0 PC1.0 0x004F32B0 XB1.0 ?.
bool ScriptCompileData::GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef)
{
    UInt32 n = 1;
    char* pstop;
    for (BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects; pList && pList->m_item; pList = pList->m_pkNext, n++)
    {
        if (!((SCRIPT_REFERENCED_OBJECT*)pList->m_item)->cEditorID.CompareI(apCurrentWord->pText))
        {
            apCurrentWord->uiRefObjectIndex = n;
            apCurrentWord->pForm = (TESForm*)((SCRIPT_REFERENCED_OBJECT*)pList->m_item)->pForm;
            if (abAddRefVariable)
                ((SCRIPT_REFERENCED_OBJECT*)pList->m_item)->uiVariableID = apCurrentWord->uiVariableID;
            else
                apCurrentWord->uiVariableID = ((SCRIPT_REFERENCED_OBJECT*)pList->m_item)->uiVariableID;
            return true;
        }
    }
    SCRIPT_REFERENCED_OBJECT* pRefObject = new SCRIPT_REFERENCED_OBJECT;
    if (!abAddRefVariable)
    {
        bool bFailed = false;
        if (!BSstricmp(apCurrentWord->pText, "Player"))
            pRefObject->pForm = (TESForm*)pPlayer;
        else if (!(pRefObject->pForm = (TESForm*)pDataHandler->GetFormByEditorID(apCurrentWord->pText)) &&
            !(pRefObject->pForm = (TESForm*)pDataHandler->GetGlobal(apCurrentWord->pText)))
        {
            pstop = 0;
            UInt32 iNumericID = strtoul(apCurrentWord->pText, &pstop, 16);
            if (!iNumericID || !pstop || *pstop || !(pRefObject->pForm = (TESForm*)pDataHandler->LookupForm(iNumericID)))
                bFailed = true;
        }
        if (!bFailed && eCompilerIndex != SYSTEM_WINDOW_COMPILER)
        {
            TESObjectREFR* pTestRef = dynamic_cast<TESObjectREFR*>((TESForm*)pRefObject->pForm);
            if (pTestRef && !pTestRef->GetRefPersists())
            {
                ScriptCompiler::ScriptError(this, "Non-persistent reference '%s' cannot be used in a script.", apCurrentWord->pText);
                bFailed = true;
            }
        }
        if (bFailed && !abAllowUnknownRef)
        {
            delete pRefObject;
            return false;
        }
    }
    if (abAddRefVariable)
    {
        pRefObject->pForm = 0;
        pRefObject->uiVariableID = apCurrentWord->uiVariableID;
    }
    else
    {
        apCurrentWord->pForm = (TESForm*)pRefObject->pForm;
        pRefObject->uiVariableID = 0;
    }
    pRefObject->cEditorID.Set(apCurrentWord->pText, 0);
    header.refObjectCount++;
    listRefObjects.Append(pRefObject);
    apCurrentWord->uiRefObjectIndex = header.refObjectCount;
    return true;
}

// Appends a value to the compiled data of a line.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
static inline void AppendLineValue(SCRIPT_LINE* apLine, T aValue)
{
    *(T*)(apLine->pOutput + apLine->uiOutputSize) = aValue;
    apLine->uiOutputSize += sizeof(T);
}

// GLOBAL PC1.2.1 0x00B081AC XB1.2.1 ? PC1.2 0x00B081AC PC1.1 0x00AC9558 PC1.0 0x00AB3F58 XB1.0 ?. Name src: inferred
extern UInt8 g_aucModelTestFormTypes[0x24];

// Writes one reference parameter to the line output: 'r' and the reference index.
#define SCRIPT_PARAM_WRITE_REF()                                                                        \
    {                                                                                                   \
        apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'r';                                                           \
        apScriptLine->uiOutputSize++;                                                                               \
        *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)currentWord.uiRefObjectIndex;                     \
        apScriptLine->uiOutputSize += 2;                                                                \
        continue;                                                                                       \
    }

// Compiles the parameters of a script command with the standard rules: the parameter count is written, then
// every parameter as text, a number, a variable or a reference, checking that a reference is of the type the
// parameter needs. Missing optional parameters end the list. Returns false after reporting an error.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004FDE30 XB1.2.1 0x82246430 PC1.2 0x004FDF80 PC1.1 0x004F38C0 PC1.0 0x004F3D90 XB1.0 ?.
bool ScriptCompiler::StandardCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine, ScriptCompileData* apCompileData)
{
#ifdef VIBLIVION_OBSE
    bool bobseResult;
    if (OBSEHooks::CompileOverrideParams(asParamCount, apParameters, apScriptLine, apCompileData, bobseResult))
        return bobseResult;
#endif
    apScriptLine->uiOffset = 0;
    UInt16* pCount = (UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize];
    *pCount = asParamCount;
    apScriptLine->uiOutputSize += 2;
    SInt16 sCurrentParam = 0;
    SInt32 iCount = asParamCount;
    for (; sCurrentParam < iCount; sCurrentParam++)
    {
        {
            bool bLookForVariable = g_akScriptParamTypes[apParameters[sCurrentParam].eParamType].bVariableAllowed;
            SCRIPT_WORD currentWord;
            int size = ScriptCompiler::GetNextWord(apCompileData, &currentWord, apScriptLine->pLine, apScriptLine->uiOffset, bLookForVariable, 0);
            if (!size)
            {
                if (!(UInt8)apParameters[sCurrentParam].bOptional)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Missing parameter %s.\r\nCompiled script not saved!",
                        apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *pCount = sCurrentParam;
                return true;
            }
            if (!bLookForVariable && (currentWord.uiRefObjectIndex > 0 || currentWord.cVariableType))
            {
                ScriptCompiler::ScriptError(apCompileData,
                    "Parameter %s may not be a variable.\r\nCompiled script not saved!", apParameters[sCurrentParam].pParamName);
                return false;
            }
            if (g_akScriptParamTypes[apParameters[sCurrentParam].eParamType].bIsForm
                && (!apCompileData->GetReferencedObject(&currentWord, 0, 0) || !currentWord.uiRefObjectIndex))
            {
                ScriptCompiler::ScriptError(apCompileData,
                    "Item '%s' not found for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                    apParameters[sCurrentParam].pParamName);
                return false;
            }
            if (g_akScriptParamTypes[apParameters[sCurrentParam].eParamType].bIsForm)
            {
                switch (apParameters[sCurrentParam].eParamType)
                {
                case 3:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !TESContainer::ContainerCanHoldType(currentWord.pForm->GetFormType())))
                    {
                        ScriptCompiler::ScriptError(apCompileData,
                            "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                            currentWord.pText, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;
                case 4:
                case 6:
                case 0x18:
                case 0x1A:
                {
                    if (currentWord.uiVariableID)
                        break;
                    TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(currentWord.pForm);
                    if (!pRef)
                    {
                        ScriptCompiler::ScriptError(apCompileData,
                            "Invalid object reference '%s' for parameter %s.\r\nCompiled script not saved!",
                            currentWord.pText, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    switch (apParameters[sCurrentParam].eParamType)
                    {
                    case 6:
                        if (!pRef->IsActor())
                        {
                            ScriptCompiler::ScriptError(apCompileData,
                                "Invalid actor '%s' for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                                apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                        break;
                    case 0x18:
                        if (pRef->GetObjectReference() != pMapMarker)
                        {
                            ScriptCompiler::ScriptError(apCompileData,
                                "Invalid map marker '%s' for parameter %s.\r\nCompiled script not saved!",
                                currentWord.pText, apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                        break;
                    case 0x1A:
                        if (!pRef->HasContainer())
                        {
                            ScriptCompiler::ScriptError(apCompileData,
                                "Invalid container reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                currentWord.pText, apParameters[sCurrentParam].pParamName);
                            return false;
                        }
                        break;
                    }
                    break;
                }
                case 7:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || (!dynamic_cast<SpellItem*>(currentWord.pForm)
                        && !dynamic_cast<TESObjectBOOK*>(currentWord.pForm))))
                    {
                        ScriptCompiler::ScriptError(apCompileData,
                            "Invalid spell item '%s' for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                            apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;
                case 9:
                {
                    TESObjectCELL* pCell = dynamic_cast<TESObjectCELL*>(currentWord.pForm);
                    if (!currentWord.uiVariableID && (!pCell || !pCell->GetInterior()))
                    {
                        ScriptCompiler::ScriptError(apCompileData,
                            "Invalid interior cell '%s' for parameter %s.\r\nCompiled script not saved!",
                            currentWord.pText, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;
                }
#define SCRIPT_PARAM_CAST_CASE(Type, Class, Text)                                                      \
                case Type:                                                                              \
                    if (!currentWord.uiVariableID && (!currentWord.pForm || !dynamic_cast<Class*>(currentWord.pForm)))    \
                    {                                                                                   \
                        ScriptCompiler::ScriptError(apCompileData,                                         \
                            "Invalid " Text " '%s' for parameter %s.\r\nCompiled script not saved!",    \
                            currentWord.pText, apParameters[sCurrentParam].pParamName);                                            \
                        return false;                                                                   \
                    }                                                                                   \
                    break;
#define SCRIPT_PARAM_TYPE_CASE(Type, FormType, Text)                                                   \
                case Type:                                                                              \
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != FormType))       \
                    {                                                                                   \
                        ScriptCompiler::ScriptError(apCompileData,                                         \
                            "Invalid " Text " '%s' for parameter %s.\r\nCompiled script not saved!",    \
                            currentWord.pText, apParameters[sCurrentParam].pParamName);                                            \
                        return false;                                                                   \
                    }                                                                                   \
                    break;
                SCRIPT_PARAM_CAST_CASE(0x1B, TESWorldSpace, "worldspace")
                SCRIPT_PARAM_CAST_CASE(0xB, MagicItem, "magic item")
                SCRIPT_PARAM_CAST_CASE(0x1F, EffectSetting, "effect setting")
                SCRIPT_PARAM_TYPE_CASE(0xC, 0xA, "sound")
                SCRIPT_PARAM_TYPE_CASE(0xD, 0x39, "topic")
                SCRIPT_PARAM_TYPE_CASE(0xE, 0x3B, "info")
                SCRIPT_PARAM_TYPE_CASE(0xF, 9, "race")
                SCRIPT_PARAM_TYPE_CASE(0x10, 5, "class")
                SCRIPT_PARAM_TYPE_CASE(0x20, 0x11, "birthsign")
                SCRIPT_PARAM_TYPE_CASE(0x11, 6, "faction")
                SCRIPT_PARAM_TYPE_CASE(0x13, 4, "global")
                SCRIPT_PARAM_TYPE_CASE(0x14, 0x20, "furniture object")
                SCRIPT_PARAM_CAST_CASE(0x15, TESObject, "object")
                SCRIPT_PARAM_CAST_CASE(0x19, TESActorBase, "actor base")
                SCRIPT_PARAM_CAST_CASE(0x1D, TESPackage, "package")
                SCRIPT_PARAM_CAST_CASE(0x1E, TESCombatStyle, "combat style")
                SCRIPT_PARAM_TYPE_CASE(0x22, 0x2D, "weather")
                SCRIPT_PARAM_TYPE_CASE(0x23, 0x23, "NPC")
#undef SCRIPT_PARAM_CAST_CASE
#undef SCRIPT_PARAM_TYPE_CASE
                case 0x24:
                    if (!currentWord.uiVariableID && (!currentWord.pForm
                        || (currentWord.pForm->GetFormType() != NPC__ID && currentWord.pForm->GetFormType() != FACT_ID)))
                    {
                        ScriptCompiler::ScriptError(apCompileData,
                            "Invalid owner '%s' for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                            apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;
                case 0x25:
                    if (!currentWord.uiVariableID && (!currentWord.pForm || currentWord.pForm->GetFormType() != EFSH_ID))
                    {
                        ScriptCompiler::ScriptError(apCompileData,
                            "Invalid Effect Shader '%s' for parameter %s.\r\nCompiled script not saved!",
                            currentWord.pText, apParameters[sCurrentParam].pParamName);
                        return false;
                    }
                    break;
                default:
                    Warning("Param type '%d' (referenced object) unimplemented in ScriptCompiler::StandardCompile.",
                        apParameters[sCurrentParam].eParamType);
                    return false;
                }
                SCRIPT_PARAM_WRITE_REF();
            }
            switch (apParameters[sCurrentParam].eParamType)
            {
            case 0:
                *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)size;
                apScriptLine->uiOutputSize += 2;
                memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], currentWord.pText, size);
                apScriptLine->uiOutputSize += size;
                continue;
            case 1:
            case 2:
            case 0x17:
                if (currentWord.uiRefObjectIndex > 0)
                {
                    if (currentWord.cVariableType == 'G')
                        apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'G';
                    else
                        apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'r';
                    apScriptLine->uiOutputSize++;
                    *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)currentWord.uiRefObjectIndex;
                    apScriptLine->uiOutputSize += 2;
                }
                if (currentWord.cVariableType == 'G')
                    continue;
                if (currentWord.uiVariableID > 0)
                {
                    apScriptLine->pOutput[apScriptLine->uiOutputSize] = currentWord.cVariableType;
                    apScriptLine->uiOutputSize++;
                    *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)currentWord.uiVariableID;
                    apScriptLine->uiOutputSize += 2;
                    continue;
                }
                if (apParameters[sCurrentParam].eParamType == 1 || apParameters[sCurrentParam].eParamType == 0x17)
                {
                    if (!IsAnInteger(currentWord.pText))
                    {
                    ScriptCompiler::ScriptError(apCompileData, "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!",
                        currentWord.pText, apParameters[sCurrentParam].pParamName);
                    return false;
                    }
                    apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'n';
                    apScriptLine->uiOutputSize++;
                    *(SInt32*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = atol(currentWord.pText);
                    apScriptLine->uiOutputSize += 4;
                }
                else
                {
                    if (!IsAFloat(currentWord.pText))
                    {
                    ScriptCompiler::ScriptError(apCompileData, "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!",
                        currentWord.pText, apParameters[sCurrentParam].pParamName);
                    return false;
                    }
                    apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'z';
                    apScriptLine->uiOutputSize++;
                    *(double*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = atof(currentWord.pText);
                    apScriptLine->uiOutputSize += 8;
                }
                continue;
            case 5:
            {
                UInt32 uiValue;
                bool bFound = false;
                for (uiValue = 0; uiValue < 0x48; uiValue++)
                {
                    if (!_stricmp(actorValueNames[uiValue], currentWord.pText))
                    {
                        bFound = true;
                        break;
                    }
                }
                if (!bFound)
                {
                    ScriptCompiler::ScriptError(apCompileData,
                        "Invalid actor value '%s' for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                        apParameters[sCurrentParam].pParamName);
                    return false;
                }
                *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)uiValue;
                apScriptLine->uiOutputSize += 2;
                continue;
            }
            case 0x1C:
            {
                if (!IsAnInteger(currentWord.pText))
                {
                    ScriptCompiler::ScriptError(apCompileData,
                        "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from 0-%d.\r\n"
                        "Compiled script not saved!", currentWord.pText, apParameters[sCurrentParam].pParamName, 5);
                    return false;
                }
                UInt32 uiCrime = atol(currentWord.pText);
                if (uiCrime > 5)
                {
                    ScriptCompiler::ScriptError(apCompileData,
                        "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from 0-%d.\r\n"
                        "Compiled script not saved!", currentWord.pText, apParameters[sCurrentParam].pParamName, 5);
                    return false;
                }
                *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)uiCrime;
                apScriptLine->uiOutputSize += 2;
                continue;
            }
            case 8:
            {
                char cAxis = toupper(currentWord.pText[0]);
                if (cAxis != 'X' && cAxis != 'Y' && cAxis != 'Z')
                {
                    ScriptCompiler::ScriptError(apCompileData,
                        "Axis (X,Y,Z) required for parameter %s.\r\nCompiled script not saved!", apParameters[sCurrentParam].pParamName);
                    return false;
                }
                apScriptLine->pOutput[apScriptLine->uiOutputSize] = cAxis;
                apScriptLine->uiOutputSize++;
                continue;
            }
            case 0x12:
                if (!_stricmp(currentWord.pText, sexName[0]))
                {
                    *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = 0;
                    apScriptLine->uiOutputSize += 2;
                    continue;
                }
                if (!_stricmp(currentWord.pText, sexName[1]))
                {
                    *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = 1;
                    apScriptLine->uiOutputSize += 2;
                    continue;
                }
                ScriptCompiler::ScriptError(apCompileData,
                    "Sex (Male, Female) required for parameter %s.\r\nCompiled script not saved!", apParameters[sCurrentParam].pParamName);
                return false;
            case 0xA:
            {
                SInt32 iGroup = 0;
                bool bFound = false;
                for (; iGroup < 43; iGroup++)
                {
                    if (!_stricmp(currentWord.pText, animGroupInfo[iGroup].pName))
                    {
                        bFound = true;
                        break;
                    }
                }
                if (bFound && iGroup != 0xFF)
                {
                    *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)iGroup;
                    apScriptLine->uiOutputSize += 2;
                    continue;
                }
                ScriptCompiler::ScriptError(apCompileData,
                    "Animation group \"%s\" not found for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                    apParameters[sCurrentParam].pParamName);
                return false;
            }
            case 0x21:
            {
                bool bTypeFound = false;
                for (SInt32 iType = 0; iType < 0x24; iType++)
                {
                    if (!_stricmp(currentWord.pText, objectLabel[iType]))
                    {
                        UInt8 etype = g_aucModelTestFormTypes[iType];
                        if (!etype)
                            break;
                        *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = etype;
                        bTypeFound = true;
                        break;
                    }
                }
                if (bTypeFound)
                {
                    apScriptLine->uiOutputSize += 2;
                    continue;
                }
                ScriptCompiler::ScriptError(apCompileData,
                    "Form Type \"%s\" not found for parameter %s.\r\nCompiled script not saved!", currentWord.pText,
                    apParameters[sCurrentParam].pParamName);
                return false;
            }
            default:
                Warning("Param type '%d' unimplemented in ScriptCompiler::StandardCompile.", apParameters[sCurrentParam].eParamType);
                return false;
            }
            ScriptCompiler::ScriptError(apCompileData, "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!",
                currentWord.pText, apParameters[sCurrentParam].pParamName);
            return false;
        }
    }
#ifdef VIBLIVION_OBSE
    // a command nested in an OBSE expression: the expression goes on after its arguments
    if (apScriptLine->uiOffset < apScriptLine->uiSize && !OBSEHooks::ParsingNestedFunction())
#else
    if (apScriptLine->uiOffset < apScriptLine->uiSize)
#endif
    {
        ScriptCompiler::ScriptError(apCompileData, "Expected end of line.\r\nCompiled script not saved!",
            apParameters[sCurrentParam].pParamName);
        return false;
    }
    return true;
}

#undef SCRIPT_PARAM_WRITE_REF

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FEF80 XB1.2.1 0x82247780 PC1.2 0x004FF0D0 PC1.1 0x004F4EA0 PC1.0 0x004F5370 XB1.0 ?.
bool ScriptCompiler::MessageBoxCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine,
                          ScriptCompileData* apCompileData, bool abIsMessageBox)
{
    apScriptLine->uiOffset = 0;
    AppendLineValue<UInt16>(apScriptLine, 1);
    SCRIPT_WORD messageText;
    int size = ScriptCompiler::GetNextWord(apCompileData, &messageText, apScriptLine->pLine, apScriptLine->uiOffset, 0, 0);
    if (!size)
    {
        ScriptCompiler::ScriptError(apCompileData, "No message text.");
        return false;
    }
    AppendLineValue<UInt16>(apScriptLine, (UInt16)size);
    memcpy(apScriptLine->pOutput + apScriptLine->uiOutputSize, messageText.pText, size);
    apScriptLine->uiOutputSize += size;
    const char* pChar = messageText.pText;
    int iVarCount = 0;
    for (; *pChar; pChar++)
    {
        if (*pChar == '%')
        {
            if (pChar[1] == '%')
                pChar++;
            else
                iVarCount++;
        }
    }
    if (iVarCount >= 10)
    {
        ScriptCompiler::ScriptError(apCompileData, "Max variables of %d exceeded.", 10);
        return false;
    }
    AppendLineValue<UInt16>(apScriptLine, (UInt16)iVarCount);
    for (int n = 0; n < iVarCount; n++)
    {
        SCRIPT_WORD currentWord;
        if (!ScriptCompiler::GetNextWord(apCompileData, &currentWord, apScriptLine->pLine, apScriptLine->uiOffset, 1, 0))
        {
            ScriptCompiler::ScriptError(apCompileData, "Too few variables in MessageBox parameters; expected %d, found %d.", iVarCount, n);
            return false;
        }
        if (!currentWord.cVariableType)
        {
            ScriptCompiler::ScriptError(apCompileData, "Unknown variable '%s' in MessageBox parameters.", currentWord.pText);
            return false;
        }
        if (currentWord.uiRefObjectIndex > 0)
        {
            if (currentWord.cVariableType == 'G')
                AppendLineValue<UInt8>(apScriptLine, currentWord.cVariableType);
            else
                AppendLineValue<UInt8>(apScriptLine, 'r');
            AppendLineValue<UInt16>(apScriptLine, (UInt16)currentWord.uiRefObjectIndex);
        }
        if (currentWord.cVariableType != 'G')
        {
            if (currentWord.uiVariableID <= 0)
            {
                ScriptCompiler::ScriptError(apCompileData, "Unknown compiler error in MessageBoxCompile.  Failed to parse variable '%s'.", currentWord.pText);
                return false;
            }
            AppendLineValue<UInt8>(apScriptLine, currentWord.cVariableType);
            AppendLineValue<UInt16>(apScriptLine, (UInt16)currentWord.uiVariableID);
        }
    }
    if (abIsMessageBox)
    {
        int iButtonCount = 0;
        SCRIPT_WORD buttonWords[10];
        while (iButtonCount < 10 && ScriptCompiler::GetNextWord(apCompileData, &buttonWords[iButtonCount], apScriptLine->pLine, apScriptLine->uiOffset, 0, 0) > 0)
            iButtonCount++;
        AppendLineValue<UInt16>(apScriptLine, (UInt16)iButtonCount);
        for (int n = 0; n < iButtonCount; n++)
        {
            AppendLineValue<UInt16>(apScriptLine, 1);
            UInt32 uiLength = strlen(buttonWords[n].pText);
            AppendLineValue<UInt16>(apScriptLine, (UInt16)uiLength);
            memcpy(apScriptLine->pOutput + apScriptLine->uiOutputSize, buttonWords[n].pText, uiLength);
            apScriptLine->uiOutputSize += uiLength;
        }
    }
    else
    {
        SInt32 iSeconds = 0;
        SCRIPT_WORD currentWord;
        if (ScriptCompiler::GetNextWord(apCompileData, &currentWord, apScriptLine->pLine, apScriptLine->uiOffset, 0, 0) > 0)
        {
            if (!IsAnInteger(currentWord.pText))
            {
                ScriptCompiler::ScriptError(apCompileData, "Message time must be an integer.\r\nCompiled script not saved!");
                return false;
            }
            iSeconds = atol(currentWord.pText);
        }
        AppendLineValue<SInt32>(apScriptLine, iSeconds);
    }
    return true;
}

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

extern void (Error)(const char* format, ...);


class NiAVObject;
class TESObjectREFR;


void (Error)(const char* format, ...);

// Builds a box of the given extents in a colour.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FCD20 XB1.2.1 ? PC1.2 0x004FCE70 PC1.1 0x004F2820 PC1.0 0x004F2CF0 XB1.0 ?.
SCRIPT_REFERENCED_OBJECT* ScriptCompileData::GetReferencedObject(UInt32 aiIndex)
{
    if (!aiIndex)
        return 0;
    if (aiIndex > header.refObjectCount)
        return 0;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &listRefObjects;
    for (UInt32 aiCount = 1; pList && !pList->IsEmpty() && aiCount < aiIndex; aiCount++)
        pList = pList->m_pkNext;
    SCRIPT_REFERENCED_OBJECT* pRefObject = (SCRIPT_REFERENCED_OBJECT*)pList->m_item;
    return pRefObject;
}

// Verifies that the script function and console command lists are fully named.
// FUNCTION PC1.2.1 0x004FCCE0 XB1.2.1 ? PC1.2 0x004FCE30 PC1.1 0x004F25C0 PC1.0 0x004F2A90 XB1.0 ?.
ScriptCompiler::ScriptCompiler()
{
    if (scriptFunctions[SCRIPT_FUNCTION_COUNT].eOutput != 0x1000 + SCRIPT_FUNCTION_COUNT)
        Error("The script function list doesn't have all the names filled in.\r\n");
    if (scriptConsole[CONSOLE_COMMAND_COUNT - 0x100].eOutput != CONSOLE_COMMAND_COUNT)
        Error("The script console-command list doesn't have all the names filled in.\r\n");
}

// GLOBAL PC1.2.1 0x00B0A110 XB1.2.1 0x82A67EBC PC1.2 0x00B0A110 PC1.1 0x00ACB1E0 PC1.0 0x00AB5BE0 XB1.0 ?. Name src: OR PDB
const char* compilerNames[3] = { "DefaultCompiler", "SysWindowCompileAndRun", "DialogueCompileAndRun" };

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Compiles a script: parses every line into the compile data, checks it starts with "scriptname" (type 0x1D) and
// that its blocks are well formed, compiles the lines, checks the referenced objects and stores the result in
// the script.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00500170 XB1.2.1 0x82243FA0 PC1.2 0x005002C0 PC1.1 0x004F60E0 PC1.0 0x004F65D0 XB1.0 ?.
bool ScriptCompiler::Compile(Script* apScript, ScriptCompileData* apCompileData)
{
    if (!apScript || !apCompileData)
        return false;
#ifdef VIBLIVION_OBSE
    if (!OBSEHooks::BeginCompile(apCompileData))
        return false;
#endif
    apCompileData->header.bIsQuestScript = apScript->GetHeader()->bIsQuestScript;
    apCompileData->header.bIsMagicEffectScript = apScript->GetHeader()->bIsMagicEffectScript;
    apCompileData->header.m_uiLastID = apScript->GetHeader()->m_uiLastID;
    if (apCompileData->input)
    {
        while (ScriptCompiler::GetNextExpression(apCompileData) != 0xFFFF)
            ;
        if ((SInt32)apCompileData->eLastError > ERROR_SCRIPT_NOERROR)
            return false;
        apCompileData->uiLastLineNumber = 0;
        if (!apCompileData->bIsPartialScript)
        {
            BSSimpleList<SCRIPT_LINE*>* pLines = apCompileData->GetScriptLineList();
            if (!pLines || pLines->IsEmpty())
            {
                ScriptCompiler::ScriptError(apCompileData, "You need to start scripts with \"scriptname ScriptName\"");
                return false;
            }
            UInt32 uiType = pLines->m_item->sExpression;
            if (uiType == 0xFFFF)
                return false;
            if (uiType != 0x1D)
            {
                ScriptCompiler::ScriptError(apCompileData, "You need to start scripts with \"scriptname ScriptName\"");
                return false;
            }
            if (!ScriptCompiler::VerifyBlocks(apCompileData))
                return false;
        }
    }
    for (BSSimpleList<SCRIPT_LINE*>* pNode = apCompileData->GetScriptLineList(); pNode && !pNode->IsEmpty(); pNode = pNode->m_pkNext)
    {
        SCRIPT_LINE* pCurrentLine = pNode->m_item;
        apCompileData->uiLastLineNumber = pCurrentLine->uiLineNumber;
        if (!CompileLine(apScript, apCompileData, pCurrentLine))
            return false;
    }
    apCompileData->header.dataSize = apCompileData->uiOutputOffset;
    if (!apCompileData->VerifyReferencedObjectList())
        return false;
    apScript->Init(apCompileData);
    return true;
}

// Compiles a script with a compiler index. A partial script compiled for a reference with a script takes that
// script's header and referenced objects; the compile data is named after the script's editor ID (except for the
// console compiler, index 1) or after the compiler.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00500280 XB1.2.1 0x822441C8 PC1.2 0x005003D0 PC1.1 0x004F61F0 PC1.0 0x004F66E0 XB1.0 ?.
bool ScriptCompiler::CompilePartialScript(Script* apScript, TESObjectREFR* apOwnerObject, COMPILER_NAME index)
{
    ScriptCompileData compileData;
    compileData.eCompilerIndex = index;
    compileData.bIsPartialScript = true;
    if (apOwnerObject && apOwnerObject->GetScriptPointer())
    {
        Script* pScript = apOwnerObject->GetScriptPointer();
        compileData.pCurrentScript = pScript;
        compileData.header = pScript->m_header;
        Script::CopyReferencedObjectList(pScript->GetReferencedObjectList(), &compileData.listRefObjects, 0);
    }
    else
        compileData.pCurrentScript = apScript;
    if (index == 1 || !compileData.pCurrentScript->GetFormEditorIDLength())
        compileData.cScriptName = compilerNames[compileData.eCompilerIndex];
    else
        compileData.cScriptName.Set(compileData.pCurrentScript->GetFormEditorID(), 0);
    compileData.input = apScript->GetText();
    return Compile(apScript, &compileData);
}

typedef bool (*ScriptCompileFn)(const UInt16 ausParamCount, const SCRIPT_PARAMETER* apParams, SCRIPT_LINE* apLine, ScriptCompileData* apData);

// GLOBAL PC1.2.1 0x00B0AF48 XB1.2.1 ? PC1.2 0x00B0AF48 PC1.1 0x00ACC008 PC1.0 0x00AB6A08 XB1.0 ?. Name src: inferred
extern SCRIPT_FUNCTION g_akBlockTypeFunctions[];

// Console command or script function of a function code; 0 for an unknown code.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FCA30 XB1.2.1 0x82245B30 PC1.2 0x004FCB80 PC1.1 0x004F2600 PC1.0 0x004F2AD0 XB1.0 ?.
SCRIPT_FUNCTION* ScriptCompiler::GetFunctionDef(SCRIPT_OUTPUT aeExpression)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    const SCRIPT_OUTPUT eConsoleEnd = FUNCTION_TOGGLE_LEVELED_REGION;
    const SCRIPT_OUTPUT eFunctionEnd = FUNCTION_SELECT_ARCHETYPE;
#elif OBLIVION_VERSION >= OBLIVION_1_1_425
    // 1.1 ends before the console/script functions 1.2 added.
    const SCRIPT_OUTPUT eConsoleEnd = FUNCTION_CLEAR_FACEGEN_MODEL_DATA;
    const SCRIPT_OUTPUT eFunctionEnd = FUNCTION_TOGGLE_PLAYER_IN_SE_WORLD;
#else
    // 1.0 has one console function more than 1.1 and lacks the script functions from PurgeCellBuffers on.
    const SCRIPT_OUTPUT eConsoleEnd = FUNCTION_TOGGLE_LEVELED_REGION;
    const SCRIPT_OUTPUT eFunctionEnd = FUNCTION_PURGECELLBUFFERS;
#endif
    SCRIPT_FUNCTION* pFunctionDef = 0;
#ifdef VIBLIVION_OBSE
    // OBSE's table: its commands from 0x1400 and its copies (or replacements) of the script functions
    if (aeExpression >= START_OF_FUNCTION_SECTION && (pFunctionDef = OBSEHooks::GetFunctionDef(aeExpression)) != 0)
        return pFunctionDef;
#endif
    if (aeExpression >= START_OF_CONSOLE_SECTION && aeExpression < eConsoleEnd)
        pFunctionDef = &scriptConsole[aeExpression - START_OF_CONSOLE_SECTION];
    else if (aeExpression >= START_OF_FUNCTION_SECTION && aeExpression < eFunctionEnd)
        pFunctionDef = &scriptFunctions[aeExpression - START_OF_FUNCTION_SECTION];
    return pFunctionDef;
}

typedef bool (*ScriptCompileFunction)(const UInt16 ausParamCount, const SCRIPT_PARAMETER* apParams, SCRIPT_LINE* apLine,
    ScriptCompileData* apData);

// Compiles the words of an expression into the output: references, variables and function calls (with their
// compiled parameters) become tagged indices and every other character is copied. Returns the output length,
// or 0 on an error.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FDAF0 XB1.2.1 0x82245FC8 PC1.2 0x004FDC40 PC1.1 0x004F35B0 PC1.0 0x004F3A80 XB1.0 ?.
UInt32 ScriptCompiler::ReplaceVariablesAndFunctions(ScriptCompileData* apCompileData, const SCRIPT_LINE* apScriptLine, char* apPostfix, char* apExpLine)
{
    UInt32 uiLength = strlen(apPostfix);
    int iOut = 0;
    UInt32 i = 0;
    for (; i < uiLength; i++)
    {
        if (isalpha(apPostfix[i]) || apPostfix[i] == '"')
        {
            SCRIPT_WORD currentWord;
            if (!ScriptCompiler::GetNextWord(apCompileData, &currentWord, apPostfix, i, 1, 1))
                return 0;
            char cType = currentWord.cVariableType;
            if (currentWord.uiRefObjectIndex > 0)
            {
                if (cType == 'G')
                    apExpLine[iOut++] = cType;
                else
                    apExpLine[iOut++] = 'r';
                *(UInt16*)(apExpLine + iOut) = (UInt16)currentWord.uiRefObjectIndex;
                iOut += 2;
            }
            if (currentWord.uiVariableID > 0)
            {
                apExpLine[iOut] = cType;
                iOut++;
                *(UInt16*)(apExpLine + iOut) = (UInt16)currentWord.uiVariableID;
                iOut += 2;
            }
            else if (cType == 'X')
            {
                apExpLine[iOut] = cType;
                iOut++;
                *(UInt16*)(apExpLine + iOut) = (UInt16)currentWord.eFunctionCode;
                iOut += 2;
                SCRIPT_FUNCTION* pFunction = ScriptCompiler::GetFunctionDef(currentWord.eFunctionCode);
                if (!pFunction)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Undefined function '%s'.", currentWord.pText);
                    return 0;
                }
                if (pFunction->bReferenceFunction && apCompileData->header.bIsQuestScript && !currentWord.uiRefObjectIndex)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Reference function '%s' requires explicit reference in quest script.", currentWord.pText);
                    return 0;
                }
                SCRIPT_PARAMETER* pParameterDef = pFunction->pParameters;
                if (pParameterDef)
                {
                    ScriptCompileFn pCompile = pFunction->pCompileFunction;
                    UInt16 sCount = pFunction->sParamCount;
                    SCRIPT_LINE tempLine;
                    strcpy(tempLine.pLine, apPostfix + i);
                    tempLine.uiLineNumber = apScriptLine->uiLineNumber;
                    tempLine.uiOutputSize = 0;
                    if (!pCompile(sCount, pParameterDef, &tempLine, apCompileData))
                        return 0;
                    UInt32 uiParamLength = tempLine.uiOutputSize;
                    *(UInt16*)(apExpLine + iOut) = (UInt16)uiParamLength;
                    iOut += 2;
                    memcpy(apExpLine + iOut, tempLine.pOutput, uiParamLength);
                    iOut += uiParamLength;
                    i += tempLine.uiOffset;
                }
                else
                {
                    *(UInt16*)(apExpLine + iOut) = 0;
                    iOut += 2;
                }
            }
            else if (cType != 'G')
            {
                if (currentWord.uiRefObjectIndex || !apCompileData->GetReferencedObject(&currentWord, 0, 0))
                {
                    ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Unknown command '%s'.", currentWord.pText);
                    return 0;
                }
                apExpLine[iOut] = 'Z';
                iOut++;
                *(UInt16*)(apExpLine + iOut) = (UInt16)currentWord.uiRefObjectIndex;
                iOut += 2;
            }
        }
        if (i < uiLength)
        {
            apExpLine[iOut] = apPostfix[i];
            iOut++;
        }
    }
    apExpLine[iOut + 1] = 0;
    return iOut;
}

// Names indexed by the value stored in CExpression::SetError.

// Compiles one parsed line: begin and end store their jump blocks, variable declarations add the variable, set
// and if/elseif compile their expressions, else stores its jump, and other commands compile their parameters;
// every line but the declarations is then appended to the compiled script with its opcode and length.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FF710 XB1.2.1 0x82244FC8 PC1.2 0x004FF860 PC1.1 0x004F56F0 PC1.0 0x004F5BC0 XB1.0 ?.
bool ScriptCompiler::CompileLine(Script* apScript, ScriptCompileData* apCompileData, SCRIPT_LINE* apScriptLine)
{
    // GLOBAL PC1.2.1 0x00B361F8 XB1.2.1 ? PC1.2 0x00B361F8 PC1.1 0x00AF3FD0 PC1.0 0x00ADB940 XB1.0 ?. Name src: inferred
    static UInt32 g_uiBlockEndOffset;
    SCRIPT_WORD scriptWord;
    CExpression ce;
    apScriptLine->uiOutputSize = 0;
    apScriptLine->uiOffset = 0;
    switch (apScriptLine->sExpression)
    {
    case FLOW_BEGIN:
    {
        if (ScriptCompiler::GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, 0, 0))
        {
            SInt32 n;
#ifdef VIBLIVION_OBSE
            // 'begin _gamemode': OBSE's compiler override for the block
            const char* pblockName = OBSEHooks::CompileBlockName(scriptWord.pText);
            for (n = 0; n < 31; n++)
            {
                if (!_stricmp(g_akBlockTypeFunctions[n].pFunctionName, pblockName) || !_stricmp(g_akBlockTypeFunctions[n].pShortName, pblockName))
                    break;
            }
#else
            for (n = 0; n < 31; n++)
            {
                if (!_stricmp(g_akBlockTypeFunctions[n].pFunctionName, scriptWord.pText) || !_stricmp(g_akBlockTypeFunctions[n].pShortName, scriptWord.pText))
                    break;
            }
#endif
            if (n >= 31)
            {
                ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Invalid block type in 'begin' command.");
                return false;
            }
            *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)g_akBlockTypeFunctions[n].eOutput;
            apScriptLine->uiOutputSize += 2;
            if (ScriptCompiler::CountBlockLines(apCompileData, apScriptLine) == -1)
            {
                ScriptCompiler::ScriptError(apCompileData, "Mismatched begin/end block.");
                return false;
            }
            *(UInt32*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = 0x55555555;
            g_uiBlockEndOffset = apCompileData->uiOutputOffset + apScriptLine->uiOutputSize;
            apScriptLine->uiOutputSize += 4;
            SCRIPT_FUNCTION* pFunctionDef = &g_akBlockTypeFunctions[n];
            if (pFunctionDef)
            {
                if (pFunctionDef->bReferenceFunction && apCompileData->header.bIsQuestScript)
                {
                    ScriptCompiler::ScriptError(apCompileData, "Invalid block type for quest script.");
                    return false;
                }
            }
            if (pFunctionDef && pFunctionDef->pParameters)
            {
                SCRIPT_PARAMETER* pParameterDef = pFunctionDef->pParameters;
                ScriptCompileFunction pCompile = pFunctionDef->pCompileFunction;
                UInt16 sCount = pFunctionDef->sParamCount;
                SCRIPT_LINE tempLine;
                strcpy(tempLine.pLine, apScriptLine->pLine + apScriptLine->uiOffset);
                tempLine.uiOutputSize = 0;
                tempLine.uiLineNumber = apScriptLine->uiLineNumber;
                if (!pCompile(sCount, pParameterDef, &tempLine, apCompileData))
                    return false;
                memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], tempLine.pOutput, tempLine.uiOutputSize);
                apScriptLine->uiOutputSize += tempLine.uiOutputSize;
            }
            if (g_uiBlockEndOffset)
                *(UInt32*)&apScriptLine->pOutput[g_uiBlockEndOffset - apCompileData->uiOutputOffset] =
                    apScriptLine->uiOutputSize + apCompileData->uiOutputOffset;
                    break;
        }
        else
        {
            ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Missing block type in 'begin' command.");
            return false;
        }
    }
    case FLOW_END:
#ifdef VIBLIVION_OBSE
        if (g_uiBlockEndOffset && !OBSEHooks::CompileBlockEnd(apCompileData))
            return false;
#endif
        if (g_uiBlockEndOffset)
        {
            UInt32* pJump = (UInt32*)(apCompileData->pOutput + g_uiBlockEndOffset + 4);
            *pJump = apCompileData->uiOutputOffset - *pJump;
            g_uiBlockEndOffset = 0;
        }
        else
        {
            ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Failed to store the 'begin' 'end' jump block.");
            return false;
        }
        break;
    case FLOW_SHORT:
    case FLOW_LONG:
    case FLOW_FLOAT:
    case FLOW_REF:
    {
        if (!ScriptCompiler::GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, 0, 0))
        {
            ScriptCompiler::ScriptError(apCompileData, "Missing variable name in variable declaration.");
            return false;
        }
        ScriptVariable* pNewVariable = new ScriptVariable;
        pNewVariable->data.bIsInteger = apScriptLine->sExpression != FLOW_FLOAT && apScriptLine->sExpression != FLOW_REF;
        pNewVariable->cName.Set(scriptWord.pText, 0);
        if (!apScript->FindVariable(pNewVariable->cName.m_data, &pNewVariable->data.uiID))
        {
            apCompileData->header.m_uiLastID++;
            pNewVariable->data.uiID = apCompileData->header.m_uiLastID;
        }
        apCompileData->listVariables.Append(pNewVariable);
        if (apScriptLine->sExpression == FLOW_REF)
        {
            scriptWord.uiVariableID = pNewVariable->data.uiID;
            apCompileData->GetReferencedObject(&scriptWord, 1, 0);
        }
        break;
    }
    case FLOW_SET:
    {
        if (!ScriptCompiler::GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, 1, 1))
        {
            ScriptCompiler::ScriptError(apCompileData, "Missing variable name in set command.");
            return false;
        }
        if (!scriptWord.cVariableType)
        {
            ScriptCompiler::ScriptError(apCompileData, "Unknown variable '%s'.", scriptWord.pText);
            return false;
        }
        SCRIPT_WORD scriptWord2;
        ScriptCompiler::GetNextWord(apCompileData, &scriptWord2, apScriptLine->pLine, apScriptLine->uiOffset, 0, 0);
        if (tolower(scriptWord2.pText[0]) != 't' || tolower(scriptWord2.pText[1]) != 'o')
        {
            ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Missing \"to\" in set command.");
            return false;
        }
        if (scriptWord.uiRefObjectIndex > 0)
        {
            if (scriptWord.cVariableType == 'G')
                apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'G';
            else
                apScriptLine->pOutput[apScriptLine->uiOutputSize] = 'r';
            apScriptLine->uiOutputSize++;
            *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)scriptWord.uiRefObjectIndex;
            apScriptLine->uiOutputSize += 2;
        }
        if (scriptWord.uiVariableID > 0)
        {
            apScriptLine->pOutput[apScriptLine->uiOutputSize] = scriptWord.cVariableType;
            apScriptLine->uiOutputSize++;
            *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)scriptWord.uiVariableID;
            apScriptLine->uiOutputSize += 2;
        }
        if (!ScriptCompiler::CheckParentheses(apScriptLine->pLine, apScriptLine->uiOffset))
            return false;
        ScriptCompiler::SkipWhiteSpace(apScriptLine->pLine, apScriptLine->uiOffset);
#ifdef VIBLIVION
        char expLine[CExpression::kMaxInfix + 8];
#else
        char expLine[0x200];
#endif
        memset(expLine, 0, sizeof(expLine));
        UInt32 uiLength = 0;
        uiLength = ScriptCompiler::ReplaceVariablesAndFunctions(apCompileData, apScriptLine, apScriptLine->pLine + apScriptLine->uiOffset, expLine);
        if (!uiLength)
        {
            ScriptCompiler::ScriptError(apCompileData, "Syntax Error.  Missing expression in set command.");
            return false;
        }
        char* postfix = ce.InfixToPostfix(expLine, uiLength);
        if (ce.ExpressionError())
        {
            ScriptCompiler::ScriptError(apCompileData, "InfixToPostfix Error.");
            return false;
        }
        *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)uiLength;
        apScriptLine->uiOutputSize += 2;
#ifdef VIBLIVION
        if (apScriptLine->uiOutputSize + uiLength > sizeof(apScriptLine->pOutput))
        {
            ScriptCompiler::ScriptError(apCompileData, "The expression is too long.");
            return false;
        }
#endif
        memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], postfix, uiLength);
        apScriptLine->uiOutputSize += uiLength;
        break;
    }
    case FLOW_IF:
    case FLOW_ELSEIF:
    {
        UInt32 uiOffset = 0;
        if (!ScriptCompiler::CheckParentheses(apScriptLine->pLine, 0))
        {
            ScriptCompiler::ScriptError(apCompileData, "Mismatched parentheses.");
            return false;
        }
        ScriptCompiler::SkipWhiteSpace(apScriptLine->pLine, uiOffset);
#ifdef VIBLIVION
        char expLine[CExpression::kMaxInfix + 8];
#else
        char expLine[0x200];
#endif
        memset(expLine, 0, sizeof(expLine));
        UInt32 uiLength = 0;
        uiLength = ScriptCompiler::ReplaceVariablesAndFunctions(apCompileData, apScriptLine, apScriptLine->pLine + uiOffset, expLine);
        if (!uiLength)
            return false;
        char* postfix = ce.InfixToPostfix(expLine, uiLength);
        if (ce.ExpressionError())
        {
            ScriptCompiler::ScriptError(apCompileData, expressionErrors[ce.ExpressionError()]);
            return false;
        }
        int lines = ScriptCompiler::CountIfLines(apCompileData, apScriptLine);
        if (lines == -1)
        {
            ScriptCompiler::ScriptError(apCompileData, "Mismatched if/then/else block.");
            return false;
        }
        *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)lines;
        apScriptLine->uiOutputSize += 2;
        *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)uiLength;
        apScriptLine->uiOutputSize += 2;
#ifdef VIBLIVION
        if (apScriptLine->uiOutputSize + uiLength > sizeof(apScriptLine->pOutput))
        {
            ScriptCompiler::ScriptError(apCompileData, "The expression is too long.");
            return false;
        }
#endif
        memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], postfix, uiLength);
        apScriptLine->uiOutputSize += uiLength;
        break;
    }
    case FLOW_ELSE:
    {
        int lines = ScriptCompiler::CountIfLines(apCompileData, apScriptLine);
        if (lines == -1)
        {
            ScriptCompiler::ScriptError(apCompileData, "Mismatched if/then/else block.");
            return false;
        }
        *(UInt16*)&apScriptLine->pOutput[apScriptLine->uiOutputSize] = (UInt16)lines;
        apScriptLine->uiOutputSize += 2;
        break;
    }
#if OBLIVION_VERSION < OBLIVION_1_1_425
    case FLOW_REFERENCE_FUNCTION:
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESScriptCompiler.cpp", 1568);
        break;
#endif
    case FLOW_ENDIF:
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    case FLOW_REFERENCE_FUNCTION:
#endif
    case FLOW_SCRIPTNAME:
    case FLOW_RETURN:
        break;
    default:
    {
        SCRIPT_FUNCTION* pFunction = ScriptCompiler::GetFunctionDef(apScriptLine->sExpression);
        if (!pFunction)
        {
            ScriptCompiler::ScriptError(apCompileData, "Unknown function code %d.", apScriptLine->sExpression);
            return false;
        }
        if (pFunction)
        {
            if (pFunction->bReferenceFunction && apCompileData->header.bIsQuestScript && !apScriptLine->uiRefObjectIndex)
            {
                ScriptCompiler::ScriptError(apCompileData,
                    "Reference function requires explicit reference in quest script.");
                return false;
            }
            if (pFunction->bReferenceFunction && apScriptLine->uiRefObjectIndex > 0)
            {
                SCRIPT_REFERENCED_OBJECT* pScriptRefObj = apCompileData->GetReferencedObject(apScriptLine->uiRefObjectIndex);
                TESObjectREFR* pRefTest = dynamic_cast<TESObjectREFR*>((TESForm*)pScriptRefObj->pForm);
                if (!pRefTest && !pScriptRefObj->uiVariableID)
                {
                    ScriptCompiler::ScriptError(apCompileData,
                        "Syntax error.  Invalid reference '%s' (only object references and reference variables are allowed in this context).",
                        pScriptRefObj->cEditorID.m_data);
                    return false;
                }
            }
            if (pFunction->pParameters)
            {
                SCRIPT_PARAMETER* pParameterDef = pFunction->pParameters;
                ScriptCompileFunction pCompile = pFunction->pCompileFunction;
                UInt16 sCount = pFunction->sParamCount;
                if (!pCompile(sCount, pParameterDef, apScriptLine, apCompileData))
                    return false;
            }
        }
        break;
    }
    }
    if (apScriptLine->sExpression < FLOW_SHORT || (apScriptLine->sExpression > FLOW_FLOAT && apScriptLine->sExpression != FLOW_REF))
    {
        if (apCompileData->uiOutputOffset + apScriptLine->uiOutputSize + 10 >= 0x4000)
        {
            ScriptCompiler::ScriptError(apCompileData, "MAX_SCRIPT_SIZE exceeded.\r\nCompiled script not saved!");
            return false;
        }
        if (apScriptLine->uiRefObjectIndex > 0)
        {
            *(UInt16*)(apCompileData->pOutput + apCompileData->uiOutputOffset) = FLOW_REFERENCE_FUNCTION;
            apCompileData->uiOutputOffset += 2;
            *(UInt16*)(apCompileData->pOutput + apCompileData->uiOutputOffset) = (UInt16)apScriptLine->uiRefObjectIndex;
            apCompileData->uiOutputOffset += 2;
        }
        *(UInt16*)(apCompileData->pOutput + apCompileData->uiOutputOffset) = (UInt16)apScriptLine->sExpression;
        apCompileData->uiOutputOffset += 2;
        *(UInt16*)(apCompileData->pOutput + apCompileData->uiOutputOffset) = (UInt16)apScriptLine->uiOutputSize;
        apCompileData->uiOutputOffset += 2;
        memcpy(apCompileData->pOutput + apCompileData->uiOutputOffset, apScriptLine->pOutput, apScriptLine->uiOutputSize);
        apCompileData->uiOutputOffset += apScriptLine->uiOutputSize;
#ifdef VIBLIVION_OBSE
        if (apScriptLine->sExpression == FLOW_BEGIN && !OBSEHooks::CompileBlockBegun(apCompileData))
            return false;
#endif
    }
    return true;
}


// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
ScriptCompiler::~ScriptCompiler()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004FCA70 XB1.2.1 0x82246300 PC1.2 0x004FCBC0 PC1.1 0x004F2650 PC1.0 0x004F2B20 XB1.0 ?.
bool ScriptCompiler::GetFunction(SCRIPT_WORD* apWord)
{
    SInt32 n;
    for (n = 0; n < 0x10; n++)
    {
        if (!_stricmp(flow[n].pFunctionName, apWord->pText) || !_stricmp(flow[n].pShortName, apWord->pText))
        {
            apWord->cVariableType = 'X';
            apWord->eFunctionCode = flow[n].eOutput;
            return true;
        }
    }
    for (n = 0; n < SCRIPT_FUNCTION_COUNT; n++)
    {
        if (!_stricmp(apWord->pText, scriptFunctions[n].pFunctionName) || !_stricmp(apWord->pText, scriptFunctions[n].pShortName))
        {
            apWord->cVariableType = 'X';
            apWord->eFunctionCode = scriptFunctions[n].eOutput;
            return true;
        }
    }
    for (n = 0; n < CONSOLE_COMMAND_COUNT - 0x100; n++)
    {
        if (!_stricmp(apWord->pText, scriptConsole[n].pFunctionName) || !_stricmp(apWord->pText, scriptConsole[n].pShortName))
        {
            apWord->cVariableType = 'X';
            apWord->eFunctionCode = scriptConsole[n].eOutput;
            return true;
        }
    }
#ifdef VIBLIVION_OBSE
    if (SCRIPT_FUNCTION* pObse = OBSEHooks::GetFunctionByName(apWord->pText))
    {
        apWord->cVariableType = 'X';
        apWord->eFunctionCode = pObse->eOutput;
        return true;
    }
#endif
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004FCB90 XB1.2.1 ? PC1.2 0x004FCCE0 PC1.1 0x004F2760 PC1.0 0x004F2C30 XB1.0 ?.
bool ScriptCompiler::CheckParentheses(const char* apExpLine, UInt32 auiLineOffset)
{
    SInt32 count = 0;
    for (const char* pChar = apExpLine + auiLineOffset; *pChar; pChar++)
    {
        switch (*pChar)
        {
        case '(':
            count++;
            break;
        case ')':
            count--;
            break;
        }
    }
    if (count)
        return false;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00500130 XB1.2.1 0x82247770 PC1.2 0x00500280 PC1.1 0x004F60A0 PC1.0 0x004F6590 XB1.0 ?.
bool ScriptCompiler::MessageBoxCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine,
                          ScriptCompileData* apCompileData)
{
    return ScriptCompiler::MessageBoxCompile(asParamCount, apParameters, apScriptLine, apCompileData, true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00500150 XB1.2.1 0x82247778 PC1.2 0x005002A0 PC1.1 0x004F60C0 PC1.0 0x004F65B0 XB1.0 ?.
bool ScriptCompiler::MessageCompile(UInt16 asParamCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* apScriptLine,
                          ScriptCompileData* apCompileData)
{
    return ScriptCompiler::MessageBoxCompile(asParamCount, apParameters, apScriptLine, apCompileData, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004FCBD0 XB1.2.1 ? PC1.2 0x004FCD20 PC1.1 0x004F27A0 PC1.0 0x004F2C70 XB1.0 ?.
void ScriptCompiler::SkipWhiteSpace(const char* apExpLine, UInt32& auiLineOffset)
{
    while (apExpLine[auiLineOffset] == '	' || apExpLine[auiLineOffset] == ' ' || apExpLine[auiLineOffset] == ',')
        ++auiLineOffset;
}
