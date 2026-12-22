// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/MessageHandler.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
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
#include "BSShared/BSStream.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiLog.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <mbstring.h>
#ifdef VIBLIVION
#include "TESShared/Settings/XINISetting.h"
#include <mutex>
#include <string>
#include <unordered_set>
#endif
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
#include "Oblivion/Interface/FaderManager.h"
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
#include "TESShared/BSTimer.h"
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
#include "TESShared/MessageHandler.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Renderer.h"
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
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSShared/BSUtilities.h"
#include "Port/Platform.h"

// GLOBAL PC1.2.1 0x00B34D88 XB1.2.1 ? PC1.2 0x00B34D88 PC1.1 0x00AEFD08 PC1.0 0x00AD8F08 XB1.0 ?. Name src: OR PDB
SInt32 MessageHandler::iWarningCount;

// GLOBAL PC1.2.1 0x00B34D8C XB1.2.1 ? PC1.2 0x00B34D8C PC1.1 0x00AEFD0C PC1.0 0x00AD8F0C XB1.0 ?. Name src: FNV PDB
BSStream* MessageHandler::pLoadingStream;


// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DCA60 XB1.2.1 ? PC1.2 0x009DC780 PC1.1 0x009A35A0 PC1.0 0x0099D100 XB1.0 ?.
// DEST PC1.2.1 0x00A18AE0 XB1.2.1 ? PC1.2 0x00A18800 PC1.1 0x009F03F0 PC1.0 0x009DED90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06B38 XB1.2.1 ? PC1.2 0x00B06B38 PC1.1 0x00AEFE38 PC1.0 0x00AD8F60 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", false);

// Shared buffer of the log file names.
// GLOBAL PC1.2.1 0x00B34C80 XB1.2.1 ? PC1.2 0x00B34C80 PC1.1 0x00AEFC00 PC1.0 0x00AD8E00 XB1.0 ?. Name src: OR PDB
char TempFilename[260];
// Set until the stack trace file of the previous run is deleted.
// GLOBAL PC1.2.1 0x00B06B15 XB1.2.1 ? PC1.2 0x00B06B15 PC1.1 0x00AC85F9 PC1.0 0x00AB2FF9 XB1.0 ?. Name src: inferred
bool g_bFirstCrashTrace = true;
// GLOBAL PC1.2.1 0x00B34D85 XB1.2.1 ? PC1.2 0x00B34D85 PC1.1 0x00A0A4BC PC1.0 0x009F97C8 XB1.0 ?. Name src: OR PDB
bool MessageHandler::bWaitingForMessageBox;

// INIT PC1.2.1 0x009DC7A0 XB1.2.1 ? PC1.2 0x009DC4C0 PC1.1 0x009A33E0 PC1.0 0x0099CF60 XB1.0 ?.
// DEST PC1.2.1 0x00A18990 XB1.2.1 ? PC1.2 0x00A186B0 PC1.1 0x009F0320 PC1.0 0x009DECC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06B18 XB1.2.1 ? PC1.2 0x00B06B18 PC1.1 0x00AEFE88 PC1.0 0x00AD8FA0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MessageHandler::bDisableWarningMessageBox("bDisableWarning:MESSAGES", true);
// INIT PC1.2.1 0x009DC800 XB1.2.1 ? PC1.2 0x009DC520 PC1.1 0x009A3400 PC1.0 0x0099CF80 XB1.0 ?.
// DEST PC1.2.1 0x00A189C0 XB1.2.1 ? PC1.2 0x00A186E0 PC1.1 0x009F0330 PC1.0 0x009DECD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06B20 XB1.2.1 ? PC1.2 0x00B06B20 PC1.1 0x00AEFE58 PC1.0 0x00AD8F70 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MessageHandler::bAllowYesToAll("bAllowYesToAll:MESSAGES", true);
// INIT PC1.2.1 0x009DC860 XB1.2.1 ? PC1.2 0x009DC580 PC1.1 0x009A3420 PC1.0 0x0099CFA0 XB1.0 ?.
// DEST PC1.2.1 0x00A189F0 XB1.2.1 ? PC1.2 0x00A18710 PC1.1 0x009F0340 PC1.0 0x009DECE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06B28 XB1.2.1 ? PC1.2 0x00B06B28 PC1.1 0x00AEFE50 PC1.0 0x00AD8F68 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MessageHandler::bSkipProgramFlows("bSkipProgramFlows:MESSAGES", true);
// INIT PC1.2.1 0x009DC8C0 XB1.2.1 ? PC1.2 0x009DC5E0 PC1.1 0x009A3440 PC1.0 0x0099CFC0 XB1.0 ?.
// DEST PC1.2.1 0x00A18A20 XB1.2.1 ? PC1.2 0x00A18740 PC1.1 0x009F0350 PC1.0 0x009DECF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06B30 XB1.2.1 ? PC1.2 0x00B06B30 PC1.1 0x00AEFE08 PC1.0 0x00AD8F20 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> MessageHandler::bSkipInitializationFlows("bSkipInitializationFlows:MESSAGES", true);
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
// INIT PC1.2.1 0x009DC920 XB1.2.1 ? PC1.2 0x009DC640 PC1.1 0x009A3460 PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A18980 XB1.2.1 ? PC1.2 0x00A186A0 PC1.1 0x009F0310 PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34E00 XB1.2.1 ? PC1.2 0x00B34E00 PC1.1 0x00AEFD80 PC1.0 - XB1.0 ?. Name src: FNV PDB
BSCriticalSection MessageHandler::LoadingStreamCritical;
#endif

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494390 XB1.2.1 - PC1.2 0x004941C0 PC1.1 0x0048D040 PC1.0 0x0048D180 XB1.0 -.
void MessageHandler::Error(const char* apMessage)
{
#if OBLIVION_VERSION < OBLIVION_1_1_425
    // 1.0: log and show the error before exiting; 1.1.511 and 1.2 just exit.
    WriteFile(GetWarningFileName(), apMessage, false);
    OutputDebugStringA(apMessage);
    DoMessageBox(apMessage, "Error", 0x2010);
#endif
    ExitProcess(0);
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004944F0 XB1.2.1 ? PC1.2 0x00494310 PC1.1 0x0048CAC0 PC1.0 0x0048CBF0 XB1.0 ?.
const char* GetProgramFlowFileName()
{
    strcpy(TempFilename, BSUtilities::pPersonalPath);
    strcat(TempFilename, "ProgramFlow.txt");
    return TempFilename;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00494560 XB1.2.1 ? PC1.2 0x00494380 PC1.1 0x0048CB10 PC1.0 0x0048CC40 XB1.0 ?.
const char* GetProgrammerOutputFileName()
{
    strcpy(TempFilename, BSUtilities::pPersonalPath);
    strcat(TempFilename, "ProgrammerOutput.txt");
    return TempFilename;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
static int MessageHandler_LoadWarning(const char*, const char*, UInt32)
{
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
static void MessageHandler_Log(int, const char*)
{
}

// GLOBAL PC1.2.1 0x00B34D84 XB1.2.1 ? PC1.2 0x00B34D84 PC1.1 0x00AEFD04 PC1.0 0x00AD8F04 XB1.0 ?. Name src: OR PDB
bool MessageHandler::bYesToAll;

// GLOBAL PC1.2.1 0x00B34D90 XB1.2.1 0x82AF12C0 PC1.2 0x00B34D90 PC1.1 0x00AEFD14 PC1.0 0x00AD8F14 XB1.0 ?. Name src: OR PDB
MessageHandler* MessageHandler::pHandler;

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00494650 XB1.2.1 ? PC1.2 0x00494470 PC1.1 0x0048CBE0 PC1.0 0x0048CD10 XB1.0 ?.
MessageHandler::MessageHandler(bool abStatic)
{
    bStatic = abStatic;
    typedef BOOL (WINAPI* DeleteFileFn)(LPCSTR);
    DeleteFileFn pDeleteFile = DeleteFileA;
    pDeleteFile(GetWarningFileName());
    pDeleteFile(GetProgramFlowFileName());
    pDeleteFile(GetProgrammerOutputFileName());
    iMessageLen = 0;
    iMessageResult = 0;
    pMessage[0] = 0;
    MessageHandler::pHandler = this;
    NiMessageBox::ms_pfnMessageBox = (NiMessageBox::NiMessageBoxFunction)MessageHandler_LoadWarning;
    NiLogger::pNiLogFunc = MessageHandler_Log;
}

// .
// FUNCTION PC1.2.1 0x004946B0 XB1.2.1 0x821C4EA8 PC1.2 0x004944D0 PC1.1 0x0048CC40 PC1.0 0x0048CD70 XB1.0 ?.
MessageHandler::~MessageHandler()
{
    HANDLE hFile = CreateFileA(GetWarningFileName(), GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile && hFile != INVALID_HANDLE_VALUE && !GetLastError())
    {
        SInt32 uisize = GetFileSize(hFile, 0);
        CloseHandle(hFile);
        if (uisize == 0x46)
            DeleteFileA(GetWarningFileName());
    }
    if (MessageHandler::pHandler == this)
        MessageHandler::pHandler = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004945E0 XB1.2.1 ? PC1.2 0x00494400 PC1.1 0x0048CB80 PC1.0 0x0048CCB0 XB1.0 ?.
const char* GetStackTraceFileName()
{
    strcpy(TempFilename, BSUtilities::pPersonalPath);
    strcat(TempFilename, "StackTrace.txt");
    return TempFilename;
}

#ifdef XENON
// The Xbox writes no log files: the slot is the shared return-true stub.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool MessageHandler::WriteFile(const char* apFileName, const char* apBuffer, bool abFlush)
{
    return true;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494730 XB1.2.1 - PC1.2 0x00494550 PC1.1 0x0048CEE0 PC1.0 0x0048D030 XB1.0 -.
bool MessageHandler::WriteFile(const char* apFileName, const char* apBuffer, bool abFlush)
{
    // GLOBAL PC1.2.1 0x00B34E80 XB1.2.1 ? PC1.2 0x00B34E80 PC1.1 0x00AEFEC8 PC1.0 0x00AD8FE0 XB1.0 ?. Name src: inferred
    static bool bstreamHeader;
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
    LoadingStreamCritical.Enter("na");
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (pLoadingStream && !bstreamHeader)
#else
    BSStream* pStream = pLoadingStream;
    if (pStream && !bstreamHeader)
#endif
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        BSStream* pStream = pLoadingStream;
#endif
        const char* pName = pStream->m_BSStreamHeader.pAuthor;
        if (*pName)
            bstreamHeader = true;
        else
        {
            bstreamHeader = true;
            pName = "UNKNOWN";
        }
        char acPrefix[0x100];
        sprintf(acPrefix, "(%s by %s) -> ", pStream->GetFileName(), pName);
        WriteFile(apFileName, acPrefix, false);
        bstreamHeader = false;
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425 // 1.1 addition
    LoadingStreamCritical.Leave();
#endif
    bool bResult = false;
    HANDLE hFile = CreateFileA(apFileName, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        DWORD uiWritten;
        UInt32 uiLength = strlen(apBuffer);
        SetFilePointer(hFile, 0, 0, FILE_END);
        bResult = ::WriteFile(hFile, apBuffer, uiLength, &uiWritten, 0) != 0;
        if (!bstreamHeader && bResult && (apBuffer[uiLength - 2] != '\r' || apBuffer[uiLength - 1] != '\n'))
            bResult = ::WriteFile(hFile, "\r\n", 2, &uiWritten, 0) != 0;
        if (abFlush)
            FlushFileBuffers(hFile);
        CloseHandle(hFile);
    }
    return bResult;
}
#endif

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494890 XB1.2.1 - PC1.2 0x004946B0 PC1.1 0x0048D050 PC1.0 0x0048D370 XB1.0 -.
void MessageHandler::InitializationFlow(const char* apMessage)
{
    if (!MessageHandler::QSkipInitializationFlows())
    {
        char acBuffer[0x4E20];
        clock_t iTime = clock();
        sprintf(acBuffer, "%02d%02d%02d: %s", iTime / 1000 / 60 % 60, iTime / 1000 % 60, iTime / 500 % 100, apMessage);
        WriteFile(GetProgramFlowFileName(), acBuffer, true);
    }
}
#endif

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00494950 XB1.2.1 - PC1.2 0x00494770 PC1.1 0x0048D110 PC1.0 0x0048D430 XB1.0 -.
void MessageHandler::CrashTrace(const char* apMessage)
{
    if (g_bFirstCrashTrace)
    {
        DeleteFileA(GetStackTraceFileName());
        g_bFirstCrashTrace = false;
    }
    char acBuffer[0x4E20];
    strcpy(acBuffer, apMessage);
    WriteFile(GetStackTraceFileName(), acBuffer, true);
}
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004943B0 XB1.2.1 0x821C4F80 PC1.2 0x004941D0 PC1.1 0x0048D620 PC1.0 0x0048D940 XB1.0 ?.
SInt32 MessageHandler::MenuMessageBoxYesNo(const char* apMessageText)
{
    bWaitingForMessageBox = true;
#ifdef XENON
    SInt32 ibutton = DoMessageBox(apMessageText, "Confirm", 0x31);
#else
    SInt32 ibutton = DoMessageBox(apMessageText, "Confirm", 0x2034);
#endif
    bWaitingForMessageBox = false;
    return ibutton;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004943E0 XB1.2.1 0x821C4FD8 PC1.2 0x00494200 PC1.1 0x0048D650 PC1.0 0x0048D970 XB1.0 ?.
SInt32 MessageHandler::MenuMessageBoxYesNoAll(const char* apMessageText)
{
    bWaitingForMessageBox = true;
#ifdef XENON
    SInt32 ibutton = DoMessageBox(apMessageText, "Confirm", 0x35);
#else
    SInt32 ibutton = DoMessageBox(apMessageText, "Confirm", 0x2033);
#endif
    bWaitingForMessageBox = false;
    return ibutton;
}

// Set when message boxes are answered without showing them.
// GLOBAL PC1.2.1 0x00B06B38 XB1.2.1 ? PC1.2 0x00B06B38 PC1.1 0x00AEFE38 PC1.0 0x00AD8F60 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bBlockMessageBoxes;
// Clear while a game message box is up.
// GLOBAL PC1.2.1 0x00B06B16 XB1.2.1 ? PC1.2 0x00B06B16 PC1.1 0x00AC85FA PC1.0 0x00AB2FFA XB1.0 ?. Name src: inferred
bool g_bMessageBoxEnabled = true;
// Main game timer.
// Localized message box button labels. Names unknown.
extern SettingT<GameSettingCollection> fFadeToBlackFadeSeconds;


#ifdef XENON
// The Xbox shows no system message boxes: the slot is the shared return-zero stub.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 MessageHandler::DoMessageBox(const char* apText, const char* apCaption, UInt32 aiType)
{
    return 0;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004949E0 XB1.2.1 - PC1.2 0x00494800 PC1.1 0x0048D190 PC1.0 0x0048D4B0 XB1.0 -.
SInt32 MessageHandler::DoMessageBox(const char* apText, const char* apCaption, UInt32 aiType)
{
    SInt32 ibutton = IDYES;
    if (bBlockMessageBoxes.uValue.b)
    {
        SInt8 cDefault;
        switch ((UInt8)aiType & 0xF)
        {
        case MB_ABORTRETRYIGNORE:
            cDefault = IDIGNORE;
            break;
        default:
            cDefault = IDYES;
            break;
        }
        return cDefault;
    }
    appTimer.Disable();
    SInt8 cType = aiType & 0xF;
    Main* pMain;
    UInt32 uiThreadID;
    if (g_bMessageBoxEnabled && (pMain = appMain) != 0 && pMain->GetControls() && (uiThreadID = pMain->GetThread(), GetCurrentThreadId() == uiThreadID))
    {
        SInt32 iType = cType;
        g_bMessageBoxEnabled = false;
        char cbuttonPushed = -1;
        SInt32 ifirstButton = 0;
        const char* pbutton1;
        const char* pbutton2 = 0;
        const char* pbutton3 = 0;
        switch (iType)
        {
        case MB_ABORTRETRYIGNORE:
            pbutton1 = MessageHandler::pAbortText.uValue.str;
            pbutton2 = MessageHandler::pRetryText.uValue.str;
            pbutton3 = MessageHandler::pIgnoreText.uValue.str;
            ifirstButton = 3;
            break;
        case MB_YESNOCANCEL:
            pbutton3 = MessageHandler::pYesToAllText.uValue.str;
        case MB_YESNO:
            pbutton1 = MessageHandler::pYesText.uValue.str;
            pbutton2 = MessageHandler::pNoText.uValue.str;
            break;
        default:
            pbutton1 = MessageHandler::pOKText.uValue.str;
            break;
        }
        if (Interface::CreateMessageMenu(apText, 0, ifirstButton, pbutton1, pbutton2, pbutton3, (const char*)0))
        {
            Controls* pcontrols = appMain->GetControls();
            bool baddTheFader = pFaderManager->IsFadingIn(FADER_TO_BLACK);
            Interface::WarningPrepCursor();
            pFaderManager->RemoveFader(FADER_TO_BLACK, true);
            do
            {
#ifdef VIBLIVION_SDL
                port::PumpEvents();
                if (port::IsWindowActive())
#else
                MSG msg;
                memset(&msg, 0, sizeof(msg));
                while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE))
                {
                    TranslateMessage(&msg);
                    DispatchMessageA(&msg);
                }
                HWND__* pWnd;
                if ((pWnd = appMain->GetWindow(), GetActiveWindow() == pWnd))
#endif
                {
                    pcontrols->Poll();
                    switch (cType)
                    {
                    case MB_ABORTRETRYIGNORE:
                        if (pcontrols->GetKeyboardButton(0x1E, 1) || pcontrols->GetKeyboardButton(0x1E, 0))
                            cbuttonPushed = (SInt8)ifirstButton;
                        else if (pcontrols->GetKeyboardButton(0x13, 1) || pcontrols->GetKeyboardButton(0x13, 0))
                            cbuttonPushed = (SInt8)ifirstButton + 1;
                        else if (pcontrols->GetKeyboardButton(0x17, 1) || pcontrols->GetKeyboardButton(0x17, 0))
                            cbuttonPushed = (SInt8)ifirstButton + 2;
                        break;
                    case MB_YESNOCANCEL:
                        if (pcontrols->GetKeyboardButton(1, 1) || pcontrols->GetKeyboardButton(1, 0))
                            cbuttonPushed = 2;
                    case MB_YESNO:
                        if (pcontrols->GetKeyboardButton(0x1C, 1) || pcontrols->GetKeyboardButton(0x1C, 0)
                            || pcontrols->GetKeyboardButton(0x15, 1) || pcontrols->GetKeyboardButton(0x15, 0)
                            || pcontrols->GetKeyboardButton(0x9C, 1) || pcontrols->GetKeyboardButton(0x9C, 0))
                            cbuttonPushed = 0;
                        else if (pcontrols->GetKeyboardButton(0x31, 1) || pcontrols->GetKeyboardButton(0x31, 0))
                            cbuttonPushed = 1;
                        break;
                    default:
                        if (pcontrols->GetKeyboardButton(0x1C, 1) || pcontrols->GetKeyboardButton(0x1C, 0)
                            || pcontrols->GetKeyboardButton(0x9C, 1) || pcontrols->GetKeyboardButton(0x9C, 0))
                            cbuttonPushed = 0;
                        break;
                    }
                    Interface::PreIdleStuff();
                    if (cbuttonPushed == -1)
                    {
                        Interface::WarningUpdateCursor();
                        cbuttonPushed = Interface::GetMessageMenuResult();
                    }
                    else if (cbuttonPushed != 2 || !InterfaceManager::Instance(false, true)->GetPlayer3D())
                    {
                        Menu* pmenu = (Menu*)Tile::GetMenuByClass(Interface::eMessageMenu);
                        if (pmenu)
                            delete pmenu;
                        pcontrols->ClearKeystrokes();
                    }
                    Interface::PostIdleStuff();
                }
                Interface::Click(0);
                Interface::SwapBuffers();
            } while (cbuttonPushed == -1);
            switch (cbuttonPushed)
            {
            case 0:
                ibutton = IDYES;
                break;
            case 1:
                ibutton = IDNO;
                break;
            case 2:
                ibutton = IDCANCEL;
                break;
            case 3:
                ibutton = IDABORT;
                break;
            case 4:
                ibutton = IDRETRY;
                break;
            case 5:
                ibutton = IDIGNORE;
                break;
            }
            Interface::CloseMessageMenu();
            Interface::Click(0);
            Interface::SwapBuffers();
            if (baddTheFader)
                pFaderManager->CreateFader(FADER_TO_BLACK, *fFadeToBlackFadeSeconds.GetFloatPtr());
        }
        g_bMessageBoxEnabled = true;
    }
    else if (Renderer::QFullScreen() && Renderer::hRendererWnd)
    {
        switch (cType)
        {
        case MB_ABORTRETRYIGNORE:
            ibutton = IDIGNORE;
            break;
        case MB_YESNOCANCEL:
        case MB_YESNO:
            ibutton = IDYES;
            break;
        }
        appTimer.Enable();
        return ibutton;
    }
    else
        ibutton = MessageBoxA(0, apText, apCaption, aiType);
    if (ibutton == IDRETRY)
        ibutton = IDIGNORE;
    appTimer.Enable();
    return ibutton;
}
#endif

// Game settings defined in this file.
// INIT PC1.2.1 0x009DC940 XB1.2.1 ? PC1.2 0x009DC660 PC1.1 0x009A3480 PC1.0 0x0099CFE0 XB1.0 ?.
// DEST PC1.2.1 0x00A18A50 XB1.2.1 ? PC1.2 0x00A18770 PC1.1 0x009F0360 PC1.0 0x009DED00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34D94 XB1.2.1 ? PC1.2 0x00B34D94 PC1.1 0x00AEFE60 PC1.0 0x00AD8F18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pRestoreName("sRestoreName", "");
// INIT PC1.2.1 0x009DC960 XB1.2.1 ? PC1.2 0x009DC680 PC1.1 0x009A34A0 PC1.0 0x0099D000 XB1.0 ?.
// DEST PC1.2.1 0x00A18A60 XB1.2.1 ? PC1.2 0x00A18780 PC1.1 0x009F0370 PC1.0 0x009DED10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34D9C XB1.2.1 ? PC1.2 0x00B34D9C PC1.1 0x00AEFE98 PC1.0 0x00AD8FB0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pYesText("sYesText", "Yes");
// INIT PC1.2.1 0x009DC980 XB1.2.1 ? PC1.2 0x009DC6A0 PC1.1 0x009A34C0 PC1.0 0x0099D020 XB1.0 ?.
// DEST PC1.2.1 0x00A18A70 XB1.2.1 ? PC1.2 0x00A18790 PC1.1 0x009F0380 PC1.0 0x009DED20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DA4 XB1.2.1 ? PC1.2 0x00B34DA4 PC1.1 0x00AEFE70 PC1.0 0x00AD8F7C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pNoText("sNoText", "No");
// INIT PC1.2.1 0x009DC9A0 XB1.2.1 ? PC1.2 0x009DC6C0 PC1.1 0x009A34E0 PC1.0 0x0099D040 XB1.0 ?.
// DEST PC1.2.1 0x00A18A80 XB1.2.1 ? PC1.2 0x00A187A0 PC1.1 0x009F0390 PC1.0 0x009DED30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DAC XB1.2.1 ? PC1.2 0x00B34DAC PC1.1 0x00AEFE00 PC1.0 0x00AD8F88 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pYesToAllText("sYesToAllText", "Yes to all");
// INIT PC1.2.1 0x009DC9C0 XB1.2.1 ? PC1.2 0x009DC6E0 PC1.1 0x009A3500 PC1.0 0x0099D060 XB1.0 ?.
// DEST PC1.2.1 0x00A18A90 XB1.2.1 ? PC1.2 0x00A187B0 PC1.1 0x009F03A0 PC1.0 0x009DED40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DB4 XB1.2.1 ? PC1.2 0x00B34DB4 PC1.1 0x00AEFEB4 PC1.0 0x00AD8FCC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pAbortText("sAbortText", "Abort");
// INIT PC1.2.1 0x009DC9E0 XB1.2.1 ? PC1.2 0x009DC700 PC1.1 0x009A3520 PC1.0 0x0099D080 XB1.0 ?.
// DEST PC1.2.1 0x00A18AA0 XB1.2.1 ? PC1.2 0x00A187C0 PC1.1 0x009F03B0 PC1.0 0x009DED50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DBC XB1.2.1 ? PC1.2 0x00B34DBC PC1.1 0x00AEFE80 PC1.0 0x00AD8F98 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pRetryText("sRetryText", "Retry");
// INIT PC1.2.1 0x009DCA00 XB1.2.1 ? PC1.2 0x009DC720 PC1.1 0x009A3540 PC1.0 0x0099D0A0 XB1.0 ?.
// DEST PC1.2.1 0x00A18AB0 XB1.2.1 ? PC1.2 0x00A187D0 PC1.1 0x009F03C0 PC1.0 0x009DED60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DC4 XB1.2.1 ? PC1.2 0x00B34DC4 PC1.1 0x00AEFE90 PC1.0 0x00AD8F54 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pIgnoreText("sIgnoreText", "Ignore");
// INIT PC1.2.1 0x009DCA20 XB1.2.1 ? PC1.2 0x009DC740 PC1.1 0x009A3560 PC1.0 0x0099D0C0 XB1.0 ?.
// DEST PC1.2.1 0x00A18AC0 XB1.2.1 ? PC1.2 0x00A187E0 PC1.1 0x009F03D0 PC1.0 0x009DED70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DCC XB1.2.1 ? PC1.2 0x00B34DCC PC1.1 0x00AEFE1C PC1.0 0x00AD8FA8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pOKText("sOKText", "OK");
// INIT PC1.2.1 0x009DCA40 XB1.2.1 ? PC1.2 0x009DC760 PC1.1 0x009A3580 PC1.0 0x0099D0E0 XB1.0 ?.
// DEST PC1.2.1 0x00A18AD0 XB1.2.1 ? PC1.2 0x00A187F0 PC1.1 0x009F03E0 PC1.0 0x009DED80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34DD4 XB1.2.1 ? PC1.2 0x00B34DD4 PC1.1 0x00AEFE48 PC1.0 0x00AD8F4C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> MessageHandler::pContinueText("sContinueText", "Continue Running Executable?");

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00494410 XB1.2.1 ? PC1.2 0x00494230 PC1.1 0x0048D680 PC1.0 0x0048D9A0 XB1.0 ?.
MessageHandler& MessageHandler::operator<<(const MESSAGE_OP& aeOp)
{
    switch (aeOp)
    {
    case START:
        pMessage[0] = 0;
        iMessageLen = 0;
        break;
    case ENDL:
        strcat(pMessage + iMessageLen, "\r\n");
        iMessageLen = strlen(pMessage);
        break;
    }
    return *this;
}


#ifdef XENON
extern SettingT<INISettingCollection> bUseHardDriveCache;
#endif
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00494480 XB1.2.1 ? PC1.2 0x004942A0 PC1.1 0x0048CA70 PC1.0 0x0048CBA0 XB1.0 ?.
const char* GetWarningFileName()
{
#ifdef XENON
    // Xbox writes the warnings to the hard drive cache partition when it is in use, else to the game disc root.
    return bUseHardDriveCache.uValue.b ? "cache:\\Warnings.txt" : "D:\\Warnings.txt";
#else
    strcpy(TempFilename, BSUtilities::pPersonalPath);
    strcat(TempFilename, "Warnings.txt");
    return TempFilename;
#endif
}


#ifndef XENON
#ifdef VIBLIVION
// Retail drops every warning; [General] bLogWarnings writes each distinct one to Warnings.txt.
static SettingT<INISettingCollection> bLogWarnings("bLogWarnings:General", false);
static std::mutex s_kWarningLock;
static std::unordered_set<std::string>* s_pWarningsSeen;
static FILE* s_pWarningLog;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004943A0 XB1.2.1 - PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 -.
int MessageHandler::Warning(char const * apMessage)
{
#ifdef VIBLIVION
    if (!bLogWarnings.uValue.b || !apMessage)
        return 0;
    std::lock_guard<std::mutex> kLock(s_kWarningLock);
    if (!s_pWarningsSeen)
        s_pWarningsSeen = new std::unordered_set<std::string>;
    if (s_pWarningsSeen->size() >= 10000 || !s_pWarningsSeen->insert(apMessage).second)
        return 0;
    if (!s_pWarningLog)
        s_pWarningLog = fopen("Warnings.txt", "wb");
    if (s_pWarningLog)
    {
        fputs(apMessage, s_pWarningLog);
        fflush(s_pWarningLog);
    }
#endif
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
void MessageHandler::ProgramFlow(char const * apMessage)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 - PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 -.
void MessageHandler::DebugString(char const * apMessage)
{
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
int MessageHandler::Assert(char const * apMessage)
{
    return 0;
}

#ifndef XENON
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004941A0 XB1.2.1 - PC1.2 0x00493FD0 PC1.1 0x0048CCC0 PC1.0 0x0048CDF0 XB1.0 -.
SInt32 MessageHandler::VSend(TES_MESSAGE_TYPES aeType, const char* apMessage, va_list aList)
{
    char acBuffer[0x32C8];
    SInt32 iResult = 0;
#ifdef VIBLIVION
    // skip formatting warnings nobody logs
    if (aeType == M_WARNING && !bLogWarnings.uValue.b)
        return 0;
#endif
    if (pHandler)
    {
        SInt32 iLength = vsprintf(acBuffer, apMessage, aList);
        if (iLength >= 0)
        {
            if (acBuffer[iLength - 2] != '\r' || acBuffer[iLength - 1] != '\n')
                strcat(acBuffer, "\r\n");
            switch (aeType)
            {
            case M_ERROR:
                pHandler->Error(acBuffer);
                break;
            case M_WARNING:
                iResult = pHandler->Warning(acBuffer);
                break;
            case M_PROGRAMFLOW:
                pHandler->ProgramFlow(acBuffer);
                break;
            case M_INITFLOW:
                pHandler->InitializationFlow(acBuffer);
                break;
            case M_DEBUGSTRING:
                pHandler->DebugString(acBuffer);
                break;
            case M_MESSAGEBOX:
                iResult = pHandler->MenuMessageBoxYesNo(acBuffer);
                break;
            case M_MESSAGEBOX_YNA:
                iResult = pHandler->MenuMessageBoxYesNoAll(acBuffer);
                break;
            case M_ASSERT:
                iResult = pHandler->Assert(acBuffer);
                break;
            case M_MEMWARNING:
#if OBLIVION_VERSION < OBLIVION_1_1_425  // 1.1 change: memory warnings no longer reach the handler.
                iResult = pHandler->Message(acBuffer);
#endif
                break;
            case M_CRASHTRACE:
                pHandler->CrashTrace(acBuffer);
                break;
            default:
                iResult = pHandler->Warning(acBuffer);
                break;
            }
        }
    }
    return iResult;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool MessageHandler::QSkipInitializationFlows()
{
    return bSkipInitializationFlows.uValue.b;
}
