// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Expression.cpp).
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
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/PersuasionMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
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
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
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
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/MapMarkerData.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/PackageLocation.h"
#include "TESShared/TESScriptCompiler.h"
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
#include "TESShared/TESScriptShared.h"
#include "TESShared/GlobalFunc.h"

// GLOBAL PC1.2.1 0x00B09DC0 XB1.2.1 ? PC1.2 0x00B09DC0 PC1.1 0x00ACAEA0 PC1.0 0x00AB58A0 XB1.0 ?. Name src: OR PDB
const char* expressionErrors[7] = { "Expression Error: NOERROR", "Expression Error: OUTOFMEMORY", "Expression Error: STACKOVERFLOW", "Expression Error: STACKUNDERFLOW", "Expression Error: DIVIDEBYZERO", "Expression Error: SYNTAX", "Expression Error: BADOBJECTPOINTER" };




class NiAVObject;
class TESObjectREFR;


typedef bool (*ScriptCompileFunction)(UInt32 auiParamCount, SCRIPT_PARAMETER* apParams, SCRIPT_LINE* apLine,
    ScriptCompileData* apData);

// Builds a box of the given extents in a colour.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F32A0 XB1.2.1 ? PC1.2 0x004F3300 PC1.1 0x004E8FE0 PC1.0 0x004E94A0 XB1.0 ?.
template <> ExpressionOperand Stack<ExpressionOperand, 32>::pop()
{
    return items[top--];
}

// FUNCTION PC1.2.1 0x004F32E0 XB1.2.1 ? PC1.2 0x004F3340 PC1.1 0x004E9020 PC1.0 0x004E94E0 XB1.0 ?.
CExpression::CExpression()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214  // 1.0/1.1 rely on the stack ctors alone
    m_charStack.top = -1;
    m_operandStack.top = -1;
#endif
    m_ExpressionError = ERROR_EXPRESSION_NOERROR;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F3300 XB1.2.1 ? PC1.2 0x004F3360 PC1.1 0x004E8D10 PC1.0 0x004E91D0 XB1.0 ?.
void CExpression::SetError(EXPRESSION_ERROR errorCode)
{
    m_ExpressionError = errorCode;
    SendProgramFlowMessage("%s", expressionErrors[errorCode]);
}

// Converts an infix expression to postfix (shunting yard over the tokenizer's operator precedences), the output tokens
// separated by spaces. Returns the output and its length, or 0 after logging a syntax or stack overflow error.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F4080 XB1.2.1 0x82236360 PC1.2 0x004F40E0 PC1.1 0x004E9040 PC1.0 0x004E9500 XB1.0 ?.
char* CExpression::InfixToPostfix(char* apInfix, UInt32& auiSize)
{
    m_ExpressionError = ERROR_EXPRESSION_NOERROR;
    m_charStack.reset();
    m_operandStack.reset();
    char* pWrite = m_Infix;
#ifdef VIBLIVION
    if (auiSize > kMaxInfix)
    {
        SetError(ERROR_EXPRESSION_STACKOVERFLOW);
        return 0;
    }
#endif
    *pWrite = '(';
    pWrite++;
    memcpy(pWrite, apInfix, auiSize);
    pWrite += auiSize;
    pWrite[0] = ')';
    pWrite[1] = 0;
    char* ifptr = this->m_Infix;
    char* pfptr = m_Postfix;
    *pfptr = 0;
    bool bPrevWasValue = false;
    int iLen;
    do
    {
#ifdef VIBLIVION
        char token[kMaxToken];   // a function call is one token with its arguments, texts included
#else
        char token[0x40];
#endif
        EXPRESSION_OPERATORS eNewOperator = EXP_COUNT;
        iLen = GetNextToken(&ifptr, token, eNewOperator, false, 0);
        if (iLen)
        {
            if (eNewOperator < EXP_COUNT)
            {
                switch (eNewOperator)
                {
                case EXP_LEFTPAREN:
                {
                    if (this->m_charStack.full())
                    {
                        SetError(ERROR_EXPRESSION_STACKOVERFLOW);
                        return 0;
                    }
                    m_charStack.push(EXP_LEFTPAREN);
                    continue;
                }
                case EXP_RIGHTPAREN:
                {
                    if (m_charStack.empty())
                    {
                        SetError(ERROR_EXPRESSION_SYNTAX);
                        return 0;
                    }
                    EXPRESSION_OPERATORS eOperator;
                    while ((eOperator = m_charStack.pop()) != EXP_LEFTPAREN)
                    {
                        const char* pName = scriptOperators[eOperator].pOperator;
                        *pfptr++ = ' ';
                        UInt32 uiSize = strlen(pName);
                        memcpy(pfptr, pName, uiSize);
                        pfptr += uiSize;
                    }
                    continue;
                }
                case EXP_SUBTRACT:
                    if (!bPrevWasValue)
                        eNewOperator = EXP_UNARYMINUS;
                    break;
                }
                while (!m_charStack.empty())
                {
                    EXPRESSION_OPERATORS eOperator = m_charStack.pop();
                    if (scriptOperators[eOperator].cPrecedence < scriptOperators[eNewOperator].cPrecedence)
                    {
                        m_charStack.push(eOperator);
                        break;
                    }
                    const char* pName = scriptOperators[eOperator].pOperator;
                    *pfptr++ = ' ';
                    UInt32 uiSize = strlen(pName);
                    memcpy(pfptr, pName, uiSize);
                    pfptr += uiSize;
                }
                if (m_charStack.full())
                {
                    SetError(ERROR_EXPRESSION_STACKOVERFLOW);
                    return 0;
                }
                m_charStack.push(eNewOperator);
            }
            else
            {
                *pfptr++ = ' ';
                memcpy(pfptr, token, iLen);
                pfptr += iLen;
            }
        }
        if (eNewOperator == EXP_COUNT)
            bPrevWasValue = true;
        else
        {
            SInt32 iOperator = eNewOperator;
            if (iOperator >= 0x10)
                iOperator = 0;
            if (iOperator > 1)
                bPrevWasValue = false;
        }
    } while (iLen);
    *pfptr = 0;
    if (!m_charStack.empty())
    {
        SetError(ERROR_EXPRESSION_SYNTAX);
        return 0;
    }
    auiSize = pfptr - this->m_Postfix;
    return m_Postfix;
}

// Reads the next token of a compiled expression into the output: tagged references, variables, numbers, strings and
// function calls are copied whole, operators set their index as the type (only as the first token), other characters
// are copied up to the next token. Returns the token length and advances the text.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F3320 XB1.2.1 0x82236670 PC1.2 0x004F3380 PC1.1 0x004E8D30 PC1.0 0x004E91F0 XB1.0 ?.
UInt32 CExpression::GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian,
    char** apScriptData)
{
    char* pSrc = *appInput;
    char* pOut = apToken;
    aeOperator = EXP_COUNT;
    bool bFirstPass = true;
    while (*pSrc && *pSrc < 0x21)
    {
        pSrc++;
        if (abEndian && apScriptData)
            (*apScriptData)++;
    }
    while (*pSrc)
    {
        char c = *pSrc;
        SInt16 sOpcode = *(SInt16*)(pSrc + 1);
#ifdef VIBLIVION_OBSE  // OBSE commands too (OBSE patched this bound)
        if (c == 'X' && sOpcode >= 0x1000 && ScriptCompiler::GetFunctionDef((SCRIPT_OUTPUT)sOpcode))
#else
        if (c == 'X' && sOpcode >= 0x1000 && sOpcode < 0x1000 + SCRIPT_FUNCTION_COUNT)
#endif
        {
            SInt16 sSize = *(SInt16*)(pSrc + 3);
            sSize += 5;
            memcpy(pOut, pSrc, sSize);
            pOut += sSize;
            pSrc += sSize;
            break;
        }
        else if (c == 's' || c == 'l' || c == 'f' || c == 'G' || c == 'Z' || c == 'r')
        {
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            if (c == 'r')
                bFirstPass = false;
            else
                break;
        }
        else if (c == 'n')
        {
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            break;
        }
        else if (c == 'z')
        {
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            *pOut++ = *pSrc++;
            break;
        }
        else if (c == '"')
        {
            pSrc++;
            *pOut++ = '"';
            while (*pSrc && *pSrc != '"')
                *pOut++ = *pSrc++;
            if (*pSrc == '"')
                *pOut++ = *pSrc++;
            break;
        }
        else if (c == ' ' || c == '	')
            break;
        else
        {
            bool bPartialOperator = false;
            bool bFound = false;
            const SCRIPT_OPERATOR* pOperator = scriptOperators;
            UInt32 i;
            for (i = 0; i < 0x10; i++, pOperator++)
            {
                const char* pName = pOperator->pOperator;
                bPartialOperator = true;
                const char* pCmp = pSrc;
                for (; *pName; pName++, pCmp++)
                {
                    if (*pName != *pCmp)
                    {
                        bPartialOperator = false;
                        break;
                    }
                    bFound = true;
                }
                if (bPartialOperator)
                    break;
            }
            aeOperator = (EXPRESSION_OPERATORS)i;
            if (bPartialOperator)
            {
                if (bFirstPass)
                {
                    for (const char* pName = scriptOperators[aeOperator].pOperator; *pName; pName++)
                    {
                        *pOut++ = *pName;
                        pSrc++;
                    }
                }
                else
                    aeOperator = EXP_COUNT;
                break;
            }
            if (bFound)
                SetError(ERROR_EXPRESSION_SYNTAX);
            *pOut++ = c;
            bFirstPass = false;
            pSrc++;
        }
    }
    *pOut = 0;
    *appInput = pSrc;
    return pOut - apToken;
}

// Evaluates a compiled expression on a value stack: numbers and variables are pushed, an operator pops its
// operands and pushes the result (a double when either operand is one). With abCompileOnly only the parameters
// are checked. Errors (stack underflow, division by zero, a bad value) leave a code and give 0.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004F3620 XB1.2.1 0x82236A78 PC1.2 0x004F3680 PC1.1 0x004E9370 PC1.0 0x004E9830 XB1.0 ?.
double CExpression::Eval(const char* sptr, TESObjectREFR* apFunctionOwner, TESObjectREFR* apContainer,
    Script* script, ScriptLocals* scriptLocals, SInt32 postfixSize, bool abEndian)
{
    EXPRESSION_OPERATORS eOperator = EXP_COUNT;
    EXPRESSION_ERROR eError;
    ExpressionOperand kA;
    ExpressionOperand kResult;
    memset(&kResult, 0, sizeof(kResult));
#ifdef VIBLIVION
    char tokenBuffer[kMaxToken];
    char postfix[kMaxInfix + 1];
    if (!postfixSize || m_ExpressionError)
        return 0.0;
    if (postfixSize < 0 || postfixSize > (SInt32)kMaxInfix)
    {
        SetError(ERROR_EXPRESSION_STACKOVERFLOW);
        return 0.0;
    }
#else
    char tokenBuffer[0x40];
    char postfix[0x201];
    if (!postfixSize || m_ExpressionError)
        return 0.0;
#endif
    m_operandStack.top = -1;
    memcpy(postfix, sptr, postfixSize);
    postfix[postfixSize] = 0;
    char* tokenInPostfix = postfix;
    SInt32 iLength = GetNextToken(&tokenInPostfix, tokenBuffer, eOperator, abEndian, (char**)&sptr);
    while (iLength)
    {
        if (eOperator >= EXP_AND && eOperator <= EXP_UNARYMINUS)
        {
            if (m_operandStack.empty())
            {
                eError = ERROR_EXPRESSION_STACKUNDERFLOW;
                SetError(eError);
                return 0.0;
            }
            kA = m_operandStack.pop();
            if (eOperator == EXP_UNARYMINUS)
            {
                if (!kA.Type)
                    kResult.eoLong = -kA.eoLong;
                else
                    kResult.eoDouble = -kA.eoDouble;
                kResult.Type = kA.Type;
                m_operandStack.push(kResult);
            }
            else
            {
                if (m_operandStack.empty())
                {
                    eError = ERROR_EXPRESSION_STACKUNDERFLOW;
                    SetError(eError);
                    return 0.0;
                }
                ExpressionOperand kB = m_operandStack.pop();
                switch (eOperator)
                {
                case EXP_AND:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong && kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong && kA.eoDouble != 0.0) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble != 0.0 && kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble != 0.0 && kA.eoDouble != 0.0) ? 1 : 0;
                    }
                    break;
                case EXP_OR:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong || kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong || kA.eoDouble != 0.0) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble != 0.0 || kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble != 0.0 || kA.eoDouble != 0.0) ? 1 : 0;
                    }
                    break;
                case EXP_GREATER:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong > kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong > kA.eoDouble) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble > kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble > kA.eoDouble) ? 1 : 0;
                    }
                    break;
                case EXP_GREATEREQUAL:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong >= kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong >= kA.eoDouble) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble >= kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble >= kA.eoDouble) ? 1 : 0;
                    }
                    break;
                case EXP_LESS:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong < kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong < kA.eoDouble) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble < kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble < kA.eoDouble) ? 1 : 0;
                    }
                    break;
                case EXP_LESSEQUAL:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong <= kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong <= kA.eoDouble) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble <= kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble <= kA.eoDouble) ? 1 : 0;
                    }
                    break;
                case EXP_EQUAL:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong == kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong == kA.eoDouble) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble == kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble == kA.eoDouble) ? 1 : 0;
                    }
                    break;
                case EXP_NOTEQUAL:
                    kResult.Type = 0;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoLong != kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoLong != kA.eoDouble) ? 1 : 0;
                    }
                    else
                    {
                        if (!kA.Type)
                            kResult.eoLong = (kB.eoDouble != kA.eoLong) ? 1 : 0;
                        else
                            kResult.eoLong = (kB.eoDouble != kA.eoDouble) ? 1 : 0;
                    }
                    break;
                case EXP_SUBTRACT:
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                        {
                            kResult.Type = kA.Type;
                            kResult.eoLong = kB.eoLong - kA.eoLong;
                        }
                        else
                        {
                            kResult.Type = 1;
                            kResult.eoDouble = kB.eoLong - kA.eoDouble;
                        }
                    }
                    else
                    {
                        kResult.Type = 1;
                        if (!kA.Type)
                            kResult.eoDouble = kB.eoDouble - kA.eoLong;
                        else
                            kResult.eoDouble = kB.eoDouble - kA.eoDouble;
                    }
                    break;
                case EXP_ADD:
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                        {
                            kResult.Type = kA.Type;
                            kResult.eoLong = kA.eoLong + kB.eoLong;
                        }
                        else
                        {
                            kResult.Type = 1;
                            kResult.eoDouble = kB.eoLong + kA.eoDouble;
                        }
                    }
                    else
                    {
                        kResult.Type = 1;
                        if (!kA.Type)
                            kResult.eoDouble = kA.eoLong + kB.eoDouble;
                        else
                            kResult.eoDouble = kA.eoDouble + kB.eoDouble;
                    }
                    break;
                case EXP_MULTIPLY:
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                        {
                            kResult.Type = kA.Type;
                            kResult.eoLong = kA.eoLong * kB.eoLong;
                        }
                        else
                        {
                            kResult.Type = 1;
                            kResult.eoDouble = kB.eoLong * kA.eoDouble;
                        }
                    }
                    else
                    {
                        kResult.Type = 1;
                        if (!kA.Type)
                            kResult.eoDouble = kA.eoLong * kB.eoDouble;
                        else
                            kResult.eoDouble = kA.eoDouble * kB.eoDouble;
                    }
                    break;
                case EXP_DIVIDE:
                case EXP_MODULUS:
                    if (abEndian)
                        break;
                    if (!kB.Type)
                    {
                        if (!kA.Type)
                        {
                            if (!kA.eoLong)
                            {
                                eError = ERROR_EXPRESSION_DIVIDEBYZERO;
                                SetError(eError);
                                return 0.0;
                            }
                            kResult.Type = kA.Type;
                            if (eOperator == EXP_DIVIDE)
                                kResult.eoLong = kB.eoLong / kA.eoLong;
                            else
                                kResult.eoLong = kB.eoLong % kA.eoLong;
                        }
                        else
                        {
                            if (kA.eoDouble == 0.0)
                            {
                                eError = ERROR_EXPRESSION_DIVIDEBYZERO;
                                SetError(eError);
                                return 0.0;
                            }
                            kResult.Type = 1;
                            if (eOperator == EXP_DIVIDE)
                                kResult.eoDouble = kB.eoLong / kA.eoDouble;
                            else
                                kResult.eoDouble = kB.eoLong % (SInt32)kA.eoDouble;
                        }
                    }
                    else if (!kA.Type)
                    {
                        if (!kA.eoLong)
                        {
                            eError = ERROR_EXPRESSION_DIVIDEBYZERO;
                            SetError(eError);
                            return 0.0;
                        }
                        kResult.Type = 1;
                        if (eOperator == EXP_DIVIDE)
                            kResult.eoDouble = kB.eoDouble / kA.eoLong;
                        else
                            kResult.eoDouble = (SInt32)kB.eoDouble % kA.eoLong;
                    }
                    else
                    {
                        if (kA.eoDouble == 0.0)
                        {
                            eError = ERROR_EXPRESSION_DIVIDEBYZERO;
                            SetError(eError);
                            return 0.0;
                        }
                        kResult.Type = 1;
                        if (eOperator == EXP_DIVIDE)
                            kResult.eoDouble = kB.eoDouble / kA.eoDouble;
                        else
                        {
                            SInt32 iDivisor = (SInt32)kA.eoDouble;
                            kResult.eoDouble = (SInt32)kB.eoDouble % iDivisor;
                        }
                    }
                    break;
                default:
                    Warning("Unhandled operator '%s' in Expression::Eval()", tokenBuffer);
                    kResult.Type = 0;
                    kResult.eoLong = 0;
                    break;
                }
                m_operandStack.push(kResult);
            }
        }
        else
        {
            if (IsAnInteger(tokenBuffer))
            {
                kResult.Type = 0;
                kResult.eoLong = atol(tokenBuffer);
            }
            else
            {
                kResult.Type = 1;
                if (IsAFloat(tokenBuffer))
                    kResult.eoDouble = atof(tokenBuffer);
                else
                {
                    UInt32 uiTokenOffset = 0;
                    if (abEndian)
                        Script::GetValue(kResult.eoDouble, sptr, uiTokenOffset, apFunctionOwner, apContainer, script,
                            scriptLocals, abEndian);
                    else if (!Script::GetValue(kResult.eoDouble, tokenBuffer, uiTokenOffset, apFunctionOwner, apContainer, script,
                        scriptLocals, false))
                    {
                        eError = ERROR_EXPRESSION_SYNTAX;
                        SetError(eError);
                        return 0.0;
                    }
                }
            }
            m_operandStack.push(kResult);
        }
        if (!iLength)
            break;
        sptr += iLength;
        iLength = GetNextToken(&tokenInPostfix, tokenBuffer, eOperator, abEndian, (char**)&sptr);
    }
    if (m_operandStack.empty())
    {
        eError = ERROR_EXPRESSION_SYNTAX;
        SetError(eError);
        return 0.0;
    }
    kResult = m_operandStack.pop();
    if (!m_operandStack.empty())
    {
        eError = ERROR_EXPRESSION_SYNTAX;
        SetError(eError);
        return 0.0;
    }
    if (kResult.Type)
        return kResult.eoDouble;
    return kResult.eoLong;
    eError = ERROR_EXPRESSION_DIVIDEBYZERO;
    SetError(eError);
    return 0.0;
}

// GLOBAL PC1.2.1 0x00B0A128 XB1.2.1 ? PC1.2 0x00B0A128 PC1.1 0x00ACB1F0 PC1.0 0x00AB5BF0 XB1.0 ?. Name src: OR PDB
SCRIPT_OPERATOR scriptOperators[16] = {
    { EXP_LEFTPAREN, 0, "(" },
    { EXP_RIGHTPAREN, 0, ")" },
    { EXP_AND, 1, "&&" },
    { EXP_OR, 2, "||" },
    { EXP_LESSEQUAL, 3, "<=" },
    { EXP_LESS, 3, "<" },
    { EXP_GREATEREQUAL, 3, ">=" },
    { EXP_GREATER, 3, ">" },
    { EXP_EQUAL, 3, "==" },
    { EXP_NOTEQUAL, 3, "!=" },
    { EXP_SUBTRACT, 4, "-" },
    { EXP_ADD, 4, "+" },
    { EXP_MULTIPLY, 5, "*" },
    { EXP_DIVIDE, 5, "/" },
    { EXP_MODULUS, 5, "%" },
    { EXP_UNARYMINUS, 6, "~" },
};
