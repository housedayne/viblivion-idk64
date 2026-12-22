// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ClassMenu.cpp).
#include "BSShared/BSAssert.h"
#include "BSShared/BSUtilities.h"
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
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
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
#include "Oblivion/Interface/Menus/ClassMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/SkillsMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/TextEditMenu.h"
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
#include "TESShared/TESSkill.h"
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
extern SettingT<GameSettingCollection> iPlayerCustomClass;

// GLOBAL PC1.2.1 0x00B38660 XB1.2.1 ? PC1.2 0x00B38660 PC1.1 0x00AF7CA8 PC1.0 0x00ADF780 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmChoice1;
// GLOBAL PC1.2.1 0x00B38668 XB1.2.1 ? PC1.2 0x00B38668 PC1.1 0x00AF8924 PC1.0 0x00ADEFA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmChoice2;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005966B0 XB1.2.1 0x822FB240 PC1.2 0x00596610 PC1.1 0x00589470 PC1.0 0x00589620 XB1.0 ?.
void ClassMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    switch (aiID)
    {
    case 0x1:
        pClassList = apTile;
        break;
    case 0x2:
        pScrollBar = apTile;
        break;
    case 0x3:
        pScrollMarker = apTile;
        break;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596FE0 XB1.2.1 0x822FB270 PC1.2 0x00596F40 PC1.1 0x00589C90 PC1.0 0x00589E40 XB1.0 ?.
void ClassMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 4)
    {
        BS_ASSERT_LINE(pClass, "C:\\Projects\\tes4\\Oblivion\\interface\\menus\\ClassMenu.cpp", 232);
        BSStringT<char> text;
        const char* name = pClass->GetFullName();
        const char* question = 0;
        if (name)
        {
            char c = name[0];
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'
                || c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U')
                question = sConfirmChoice2.uValue.str;
            else
                question = sConfirmChoice1.uValue.str;
        }
        BS_ASSERT_LINE(question, "C:\\Projects\\tes4\\Oblivion\\interface\\menus\\ClassMenu.cpp", 242);
        text.SPrintF("%s %s?", question, name);
        Interface::CreateMessageMenu(text.m_data, Finish, 1, sNo.uValue.str, sYes.uValue.str, (const char*)0);
    }
    else if (aiID == 0x63)
    {
        apTarget->Set(Tile::eUser2, 2.0f);
        TESClass* apClass = (TESClass*)GetTESClass(apTarget);
        if (apClass)
        {
            InterfaceManager::PlayMenuSound(MENU_SOUND_MESSAGE);
            iIndex = (SInt32)apTarget->GetFloat(Tile::eListIndex);
            this->pClass = apClass;
            UpdateClassDisplay(0);
        }
    }
    else if (aiID == 5)
    {
        InterfaceManager::PlayMenuSound(MENU_SOUND_OK);
        eStage = STG_BEGIN;
        StartFadeOut();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005971C0 XB1.2.1 ? PC1.2 0x00597120 PC1.1 0x00589BD0 PC1.0 0x00589D80 XB1.0 ?.
void ClassMenu::DoLeave(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 99)
        UpdateClassDisplay(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00597170 XB1.2.1 0x822FB458 PC1.2 0x005970D0 PC1.1 0x00589B80 PC1.0 0x00589D30 XB1.0 ?.
void ClassMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if ((SInt32)aiID >= 99)
    {
        UpdateClassDisplay(GetTESClass(apTarget));
#ifndef XENON
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
    }
#ifndef XENON
    else if (aiID == 4 || aiID == 5)
        InterfaceManager::PlayMenuSound(MENU_SOUND_FOCUS);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596760 XB1.2.1 0x822FB728 PC1.2 0x005966C0 PC1.1 0x005894A0 PC1.0 0x00589650 XB1.0 ?.
void ClassMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    if (aiID == 3)
    {
        InterfaceManager* pInterfaceManager = InterfaceManager::Instance(false, true);
        float fmax = pScrollBar->GetFloat(Tile::eUser2);
        float fmin = this->pScrollBar->GetFloat(Tile::eUser1);
        int v = pInterfaceManager->GetCursorY();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double offset = (float)v - this->pScrollBar->GetRealY();
        float frac = offset / this->pScrollBar->GetFloat(Tile::eHeight);
        if (!(frac < 1.0f))
            frac = 1.0f;
        else if (!(frac > 0.0f))
            frac = 0.0f;
        float fnew = (fmax - fmin) * frac;
        float rounded = FloatFloor(fnew);
        double result;
        if ((fmax - fmin) * frac - rounded <= 0.5)
            result = FloorValue((fmax - fmin) * frac);
        else
            result = FloorValue((fmax - fmin) * frac) + 1.0 + fmin;
#else
        // pre-1.2 the scroll value is computed in float throughout
        float offset = (float)v - this->pScrollBar->GetRealY();
        float frac = offset / this->pScrollBar->GetFloat(Tile::eHeight);
        if (!(frac < 1.0f))
            frac = 1.0f;
        else if (!(frac > 0.0f))
            frac = 0.0f;
        float fnew = (fmax - fmin) * frac;
        float rounded = FloatFloor(fnew);
        float result;
        if ((fmax - fmin) * frac - rounded <= 0.5f)
            result = FloatFloor((fmax - fmin) * frac);
        else
            result = (FloatFloor((fmax - fmin) * frac) + 1.0f) + fmin;
#endif
        this->pScrollBar->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollBar->Set(Tile::eUser9, (float)result);
        this->pScrollBar->Set(Tile::eUser9, 0.0f);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596900 XB1.2.1 0x822FBC80 PC1.2 0x00596860 PC1.1 0x00589650 PC1.0 0x00589800 XB1.0 ?.
void ClassMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    Tile* ptargetmarker = pScrollMarker;
    if (pScrollBar)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        ptargetmarker->Set(Tile::eUser9, (float)-scroll);
        ptargetmarker->Set(Tile::eUser9, 0.0f);
        InterfaceManager::Instance(false, true)->ClearOverTileTarget(true);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596980 XB1.2.1 0x822FBD60 PC1.2 0x005968E0 PC1.1 0x005896D0 PC1.0 0x00589880 XB1.0 ?.
bool ClassMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::GetTopMenuID() == GetClass())
    {
        switch (aiButton)
        {
        case Interface::eButtonA:
        {
            InterfaceManager* im = InterfaceManager::Instance(false, false);
            DoClick(0x63, im->GetCurrentFocusTarget());
            return true;
        }
        case Interface::eButtonB:
            DoClick(4, 0);
            return true;
        case Interface::eButtonX:
            DoClick(5, 0);
            return true;
        }
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B38658 XB1.2.1 ? PC1.2 0x00B38658 PC1.1 0x00AF7768 PC1.0 0x00ADE7F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sClassMenuPrompt;
// GLOBAL PC1.2.1 0x00B38650 XB1.2.1 ? PC1.2 0x00B38650 PC1.1 0x00AF81D8 PC1.0 0x00ADF238 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sReplace;
// GLOBAL PC1.2.1 0x00B38648 XB1.2.1 ? PC1.2 0x00B38648 PC1.1 0x00AF7948 PC1.0 0x00ADED70 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCreate;
// GLOBAL PC1.2.1 0x00B38F40 XB1.2.1 ? PC1.2 0x00B38F40 PC1.1 0x00AF7DA4 PC1.0 0x00ADF4C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sClass;
#ifdef XENON
extern SettingT<GameSettingCollection> sEntryInstructions1;
extern SettingT<GameSettingCollection> sEntryInstructions2;
#endif

// GLOBAL PC1.2.1 0x00B3B274 XB1.2.1 ? PC1.2 0x00B3B274 PC1.1 0x00AFBC4C PC1.0 0x00AE26A4 XB1.0 ?. Name src: OR PDB
bool ClassMenu::CustomClassNameHasBeenSet;

// FUNCTION PC1.2.1 0x00596EF0 XB1.2.1 0x822FAE28 PC1.2 0x00596E50 PC1.1 0x00589F80 PC1.0 0x0058A160 XB1.0 ?.
ClassMenu::ClassMenu()
{
    pClassList = 0;
    pScrollBar = 0;
    pScrollMarker = 0;
    pPCClass = 0;
    pSelectedTile = 0;
    pClass = 0;
    pCustomClass = pDataHandler->GetClass(iPlayerCustomClass.uValue.u);
    iIndex = 0;
    eStage = STG_NONE;
    bSkipIdle = 0;
    tCustomData.eSpecial = SPECIALIZATION_NONE;
    this->tCustomData.eFavAttr[1] = ActorValue::ATTRIBUTE_NONE;
    tCustomData.eFavAttr[0] = ActorValue::ATTRIBUTE_NONE;
    for (int i = 0; i < 7; i++)
        tCustomData.eMajSkil[i] = ActorValue::SKILL_NONE;
    for (int j = 0; j < 3; j++)
        iSaveValue[j] = -1;
}

// FUNCTION PC1.2.1 0x00596C70 XB1.2.1 ? PC1.2 0x00596BD0 PC1.1 0x00589C10 PC1.0 0x00589DC0 XB1.0 ?.
ClassMenu::~ClassMenu()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005976B0 XB1.2.1 0x822FB498 PC1.2 0x00597610 PC1.1 0x0058A3D0 PC1.0 0x0058A5B0 XB1.0 ?.
void ClassMenu::DoIdle()
{
#ifdef XENON
    // The Xbox names the custom class through the on-screen keyboard instead of TextEditMenu.
    if (Interface::GetTopMenuID() != GetClass())
        return;
    if (kKeyboard.IsActive())
        return;
    if (bSkipIdle)
        return;
    if (!kKeyboard.IsActive())
    {
        const char* pText = kKeyboard.GetResultText();
        if (pText)
        {
            if (!kKeyboard.WasCancelled() && *pText)
            {
                tCustomData.strName.operator=(pText);
                ++eStage;
            }
            else
            {
                --eStage;
            }
            kKeyboard.Release();
        }
    }
#else
    if (Interface::GetTopMenuID() == 0x41B)
    {
        ClassMenu::CustomClassNameHasBeenSet = true;
        return;
    }
    if (Interface::GetTopMenuID() != GetClass())
        return;
    if (bSkipIdle)
        return;
    if (ClassMenu::CustomClassNameHasBeenSet && Interface::GetTopMenuID() == GetClass())
    {
        ClassMenu::CustomClassNameHasBeenSet = false;
        if (TextEditMenu::strText.m_data && *TextEditMenu::strText.m_data)
        {
            tCustomData.strName.operator=(TextEditMenu::strText.m_data);
            ++eStage;
        }
        else
        {
            --eStage;
        }
    }
#endif
        switch (eStage)
        {
        case ClassMenu::STG_BEGIN:
            SkillsMenu::Create(iSaveValue[2], 2);
            break;
        case ClassMenu::STG_ATTR:
            SkillsMenu::Create(this->iSaveValue[1], 1);
            break;
        case ClassMenu::STG_SKIL:
            SkillsMenu::Create(this->iSaveValue[0], 0);
            break;
        case ClassMenu::STG_NAME:
        {
#ifdef XENON
            BSStringT<char> text;
            text.SPrintF("%s %s %s", sEntryInstructions1.uValue.str, sClass.uValue.str, sEntryInstructions2.uValue.str);
            kKeyboard.Activate(12, pCustomClass->GetFullName(), text.m_data);
#else
            const char* pclassname = pCustomClass->GetFullName();
            TextEditMenu::Create(sClassMenuPrompt.uValue.str, pclassname);
#endif
            break;
        }
        case ClassMenu::STG_CONF:
        {
            this->bSkipIdle = 1;
            BSStringT<char> text;
            const char* pClass = sClass.uValue.str;
            if (pPCClass)
                text.SPrintF("%s %s %s?", sReplace.uValue.str, pCustomClass->GetFullName(), pClass);
            else
                text.SPrintF("%s %s %s?", sCreate.uValue.str, this->tCustomData.strName.m_data, pClass);
            Interface::CreateMessageMenu(text.m_data, DoAction, 1, sYes.uValue.str, sNo.uValue.str, (const char*)0);
            break;
        }
        }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00597340 XB1.2.1 0x822FB960 PC1.2 0x005972A0 PC1.1 0x0058A060 PC1.0 0x0058A240 XB1.0 ?.
void ClassMenu::UpdateClassList(bool abSelect)
{
    pClassList->DeleteChildren();
    SInt32 i = 0;
    Tile* ptarget = 0;
    for (BSSimpleList<TESClass*>* plist = pDataHandler->GetClassList(); plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        TESClass* ptemp = plist->GetItem();
        if (ptemp->IsPlayable())
        {
            const char* CurrentMajorSkillName = ptemp->GetFullName();
            Tile* pnew = AddClass(CurrentMajorSkillName, ptemp, i, ptemp == this->pClass ? 2 : 0);
            i++;
            if (!ptarget || this->pClass == ptemp)
                ptarget = pnew;
        }
    }
    if (ptarget && abSelect)
        DoClick((SInt32)ptarget->GetFloat(Tile::eID), ptarget);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005971E0 XB1.2.1 0x822FBA88 PC1.2 0x00597140 PC1.1 0x00589E10 PC1.0 0x00589FF0 XB1.0 ?.
Tile* ClassMenu::AddClass(const char* apName, TESClass* apClass, SInt32 aiIndex, SInt32 aiSelected)
{
    char ptext[256];
    Tile* pnew = RenderTemplate(pClassList, "class_template", 0);
    if (pnew)
    {
    for (SInt32 i = 0; i < 256; i++)
    {
        ptext[i] = apName[i];
        if (ptext[i] == ' ')
            ptext[i] = '_';
        if (!ptext[i])
            break;
    }
    ptext[255] = 0;
    pnew->SetName(ptext);
    pnew->Set(Tile::eListIndex, (float)aiIndex);
    pnew->Set(Tile::eUser1, apName);
    if (apClass == pCustomClass)
        pPCClass = (Tile*)pnew;
    if (aiSelected)
    {
        pnew->Set(Tile::eXDefault, (float)aiSelected);
        pnew->Set(Tile::eUser2, 2.0f);
        if (apClass)
            this->pMenu->Set(Tile::eUser21, apClass->GetTextureName());
    }
    else
    {
        pnew->Set(Tile::eUser2, 1.0f);
        pnew->Set(Tile::eXDefault, 1.0f);
    }
    return pnew;
    }
    return 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005973F0 XB1.2.1 0x822FBE40 PC1.2 0x00597350 PC1.1 0x0058A110 PC1.0 0x0058A2F0 XB1.0 ?.
void ClassMenu::CustomClassWasModified()
{
    pPlayer->SetClassBasedOn(pClass);
    if (!pCustomClass->IsPlayable())
        this->pCustomClass->SetPlayable(true);
    this->pCustomClass->SetTextureName(this->pClass->GetTextureName());
    this->pCustomClass->SetSpecialization(tCustomData.eSpecial);
    this->pCustomClass->SetPrimaryAttribute(this->tCustomData.eFavAttr[0]);
    this->pCustomClass->SetSecondaryAttribute(tCustomData.eFavAttr[1]);
    this->pCustomClass->SetFullName(tCustomData.strName.m_data);
    for (int a = 0; a < 7; a++)
        this->pCustomClass->SetMajorSkill(a, tCustomData.eMajSkil[a]);
    pDataHandler->GetClassList()->Remove(this->pCustomClass);
    pDataHandler->GetClassList()->Insert(this->pCustomClass, SortFunc);
    pClass = this->pCustomClass;
    UpdateClassDisplay(0);
    UpdateClassList(true);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00596BC0 XB1.2.1 ? PC1.2 0x00596B20 PC1.1 0x00589B30 PC1.0 0x00589CE0 XB1.0 ?.
TESClass* ClassMenu::GetTESClass(Tile* apTarget)
{
    SInt32 a = (SInt32)apTarget->GetFloat(Tile::eListIndex);
    SInt32 ipos = 0;
    TESClass* apClass = 0;
    for (BSSimpleList<TESClass*>* plist = pDataHandler->GetClassList(); plist; plist = plist->m_pkNext)
    {
        if (!plist->m_item || ipos > a)
            break;
        apClass = (TESClass*)plist->m_item;
        if (apClass->IsPlayable())
            ++ipos;
    }
    return apClass;
}

// GLOBAL PC1.2.1 0x00B38628 XB1.2.1 ? PC1.2 0x00B38628 PC1.1 0x00AF864C PC1.0 0x00ADF268 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCustomClassDefaultName;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00597540 XB1.2.1 0x822FAFC8 PC1.2 0x005974A0 PC1.1 0x0058A260 PC1.0 0x0058A440 XB1.0 ?.
Tile* ClassMenu::Create(TESClass* apClass)
{
    Tile* pold_menu_tile = (Tile*)Tile::GetMenuByClass(Interface::eClassMenu);
    if (pold_menu_tile)
        delete pold_menu_tile;
    float ftop_depth;
    Tile* ptile;
    {
        InterfaceManager* pin = InterfaceManager::Instance(false, true);
        ftop_depth = Tile::GetMaximumDepth();
        Tile* pMenusRoot2 = pin->GetMenusRoot();
        ptile = pMenusRoot2->ReadFile("Data\\Menus\\Chargen\\class_menu.xml");
    }
    Menu* pmenu = ptile->GetMenu();
    if (!pmenu)
        return 0;
    if (pmenu->GetClass() == 0x406)
    {
        pmenu->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        ClassMenu* pme = dynamic_cast<ClassMenu*>(pmenu);
        if (!pme->IsWellFormedMenu())
        {
            Warning("Class Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        if (!pme->pCustomClass->IsPlayable())
            pme->pCustomClass->SetFullName(sCustomClassDefaultName.uValue.str);
        pme->pClass = apClass;
        pme->UpdateClassList(true);
        pme->UpdateClassDisplay(0);
        pmenu->PrepForVisibility(0);
        return ptile;
    }
    if (pmenu->GetMenuTile())
        delete pmenu;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005974E0 XB1.2.1 0x822FC3F0 PC1.2 0x00597440 PC1.1 0x0058A200 PC1.0 0x0058A3E0 XB1.0 ?.
void ClassMenu::DoAction()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eClassMenu);
    if (pTile)
    {
        ClassMenu* pMenu = dynamic_cast<ClassMenu*>(pTile->GetMenu());
        if (pMenu)
        {
            if (Interface::GetMessageMenuResult() == 1)
                pMenu->CustomClassWasModified();
            pMenu->eStage = ClassMenu::STG_NONE;
            pMenu->bSkipIdle = 0;
            pMenu->StartFadeIn();
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00596710 XB1.2.1 ? PC1.2 0x00596670 PC1.1 0x00589430 PC1.0 0x005895E0 XB1.0 ?.
void ClassMenu::Close()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eClassMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
        {
            tile->Set(0x1772, 2.0f);
            menu->StartFadeOut();
        }
    }
}

// Message box callback that applies the chosen class to the player.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00596A00 XB1.2.1 0x822FC4A0 PC1.2 0x00596960 PC1.1 0x00589980 PC1.0 0x00589B30 XB1.0 ?.
void ClassMenu::Finish()
{
    ClassMenu* menu = dynamic_cast<ClassMenu*>(((Tile*)Tile::GetMenuByClass(Interface::eClassMenu))->GetMenu());
    if (!menu || Interface::GetMessageMenuResult() != 2)
        return;
    if (menu->pClass)
    {
        TESNPC* npc = dynamic_cast<TESNPC*>(pPlayer->GetObjectReference());
        if (npc)
        {
            BirthSign* sign = (BirthSign*)pPlayer->GetBirthSign();
            if (sign)
            {
                BSSimpleList<SpellItem*>* node = sign->GetSpellList();
                while (node && node->GetItem())
                {
                    pPlayer->RemoveSpell(node->m_item);
                    node = node->m_pkNext;
                }
            }
            pPlayer->UpdateTarget(0.0f);
            npc->pCl = menu->pClass;
            npc->InitValues(true);
            pPlayer->iSkillAdvanceCount = 0;
            pPlayer->bReadyToLevelUp = false;
            pPlayer->ResetAttributeSkillCount();
            pPlayer->ResetSpecializationUses();
            if (sign)
            {
                BSSimpleList<SpellItem*>* node = sign->GetSpellList();
                while (node && node->GetItem())
                {
                    pPlayer->AddSpell(node->m_item);
                    node = node->m_pkNext;
                }
            }
            pPlayer->CalculateSkillAdvancementUses();
            Interface::UpdateLevelProgression();
            pPlayer->RestoreHealth(2.0f);
            float fValue = pPlayer->GetBaseActorValue(ActorValue::MAGICKA);
            pPlayer->RestoreMagicka(fValue, true);
            pPlayer->SetPlayerStartSpells();
            MagicMenu::Create();
            StatsMenu::Create();
        }
    }
    ClassMenu::Close();
}

namespace GSSpecializationNames { const char* GetSpecializationName(SPECIALIZATION aeSpecialization); }

// Fills the class panel: major skills, specialization, attributes and image, and highlights the selected list entry.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596CF0 XB1.2.1 0x822FBFC0 PC1.2 0x00596C50 PC1.1 0x00589780 PC1.0 0x00589930 XB1.0 ?.
void ClassMenu::UpdateClassDisplay(TESClass* apClass)
{
    TESClass* pClass = apClass;
    if (!pClass)
        pClass = this->pClass;
    Tile* pRoot;
    for (SInt32 a = 0; a < 7; ++a)
    {
        Tile* pSkillRoot = pMenu;
        pSkillRoot->Set(0xFAF + a, GSSkillNames::GetSkillName(pClass->GetMajorSkill(a)));
        pRoot = this->pMenu;
        pRoot->Set(0xFB9 + a, (float)(SInt32)pClass->GetMajorSkill(a));
    }
    pRoot = pMenu;
    pRoot->Set(Tile::eUser8, GSSpecializationNames::GetSpecializationName(pClass->GetSpecialization()));
    pRoot = pMenu;
    pRoot->Set(Tile::eUser18, (float)(SInt32)pClass->GetSpecialization());
    pRoot = pMenu;
    pRoot->Set(Tile::eUser9, GSAttributeNames::GetAttributeName(pClass->GetPrimaryAttribute()));
    pRoot = pMenu;
    pRoot->Set(Tile::eUser19, (float)(SInt32)pClass->GetPrimaryAttribute());
    pRoot = pMenu;
    pRoot->Set(Tile::eUser10, GSAttributeNames::GetAttributeName(pClass->GetSecondaryAttribute()));
    pRoot = pMenu;
    pRoot->Set(Tile::eUser20, (float)(SInt32)pClass->GetSecondaryAttribute());
    const char* pImage = pClass->GetTextureName();
    pMenu->Set(Tile::eUser21, pImage);
    for (NiTListItem<Tile*>* elem = pClassList->xChildren.m_pkHead; elem; )
    {
        Tile* ptile = this->pClassList->xChildren.GetNext(elem);
        if (ptile->GetFloat(Tile::eListIndex) == (float)iIndex)
        {
            ptile->Set(Tile::eUser2, 2.0f);
            InterfaceManager::Instance(false, true);
            UInt32& ruiLast = InterfaceManager::Instance(false, true)->iLastXDefault;
            ++ruiLast;
            ptile->Set(Tile::eXDefault, (float)ruiLast);
        }
        else
        {
            ptile->Set(Tile::eUser2, 1.0f);
        }
    }
}

// Out-of-line copy the constructor unwinds through.
// FUNCTION PC1.2.1 0x00596C50 XB1.2.1 ? PC1.2 0x00596BB0 PC1.1 0x00589BF0 PC1.0 0x00589DA0 XB1.0 ?.
void EmitClassMenuCustomClassDtor(ClassMenu::CustomClassData* apThis)
{
    apThis->ClassMenu::CustomClassData::~CustomClassData();
}

// Case-insensitive comparison of the names at +0x1C; null names compare as an empty string.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00596C20 XB1.2.1 ? PC1.2 0x00596B80 PC1.1 0x00589750 PC1.0 0x00589900 XB1.0 ?.
SInt32 ClassMenu::SortFunc(TESClass* apFirst, TESClass* apSecond)
{
    return _mbsicmp((const unsigned char*)apFirst->GetFullName(), (const unsigned char*)apSecond->GetFullName());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void PlayerCharacter::SetClassBasedOn(TESClass* aClassBasedOn)
{
    pClassBasedOn = aClassBasedOn;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESClass*>* TESDataHandler::GetClassList()
{
    return &listClasses;
}
