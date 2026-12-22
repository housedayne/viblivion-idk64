// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/RaceSexMenu.cpp).
#include "BSHavok/bhkCharacterController.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/Lighting30ShaderProperty.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include <mbstring.h>
#include <stdlib.h>
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/GamepadUI.h"
#endif
#include "Oblivion/Interface/Menus/MagicMenu.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/StatsMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/SceneGraph.h"
#ifdef XENON
#include "Oblivion/Misc/XFileCache.h"
#endif
#include "TESShared/MessageHandler.h"
#include "string.h"
#include "TESShared/Animation.h"
#include "TESShared/BirthSigns.h"
#include "TESShared/BSString.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/GlobalFunc.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESRace.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x005C4E20 XB1.2.1 0x8233D7F8 PC1.2 0x005C4CA0 PC1.1 0x005B5FE0 PC1.0 0x005B63A0 XB1.0 ?.

// Clears the name field and applies its length limits.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C2730 XB1.2.1 ? PC1.2 0x005C25B0 PC1.1 0x005B3BF0 PC1.0 0x005B3FB0 XB1.0 ?.
void RaceSexMenu::ReadyTextField()
{
    pNameTextField->SetText("");
    pNameTextField->SetFont(pName->GetFloat(Tile::eFont));
    pNameTextField->SetMaxSize(this->pName->GetFloat(Tile::eWrapWidth));
    pNameTextField->SetEditing(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C26D0 XB1.2.1 0x823402F8 PC1.2 0x005C2550 PC1.1 0x005B3B10 PC1.0 0x005B3ED0 XB1.0 ?.
void RaceSexMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pWindow = apTile;
    else if (aiID == 2)
        pPlayerGrab = apTile;
    else if (aiID == 20)
        pScrollBar = apTile;
    else if (aiID == 21)
        pScrollMarker = apTile;
    else if (aiID == 10)
        pName = apTile;
    else if (aiID == 90)
        pDone = apTile;
}

// Inlined at every site.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8234C128 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void RaceSexMenu::SetSliderValue(Tile* apMenuPaneItem, float afValue)
{
    apMenuPaneItem->Set(Tile::eUser3, -2147483648.0f);
    apMenuPaneItem->Set(Tile::eUser3, afValue);
    apMenuPaneItem->Set(Tile::eUser3, 0.0f);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C2790 XB1.2.1 0x82340358 PC1.2 0x005C2610 PC1.1 0x005B3CA0 PC1.0 0x005B4060 XB1.0 ?.
void RaceSexMenu::DoDownClick(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    if (pMenuItems[aiID])
    {
        int x = pim->GetCursorX();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        double offset = apTarget->GetRealX() - x;
#else
        float offset = apTarget->GetRealX() - x;
#endif
        fMouseDownX = offset - apTarget->GetFloat(Tile::eWidth);
    }
    int y = pim->GetCursorY();
    fScrollOffset = pScrollBar->GetRealY() - y;
    if (aiID == 2)
    {
        bool flag = (pim->iModifierKeys & (1 << 2)) != 0;
        if (!flag)
        {
            int x2 = pim->GetCursorX();
            fMouseDownX = (float)x2 - fHeadRotStart;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C2870 XB1.2.1 0x82342A90 PC1.2 0x005C26F0 PC1.1 0x005B3B70 PC1.0 0x005B3F30 XB1.0 ?.
void RaceSexMenu::DoWheelMove(SInt32 aiID, Tile* apTarget)
{
    if (pScrollBar)
    {
        InterfaceManager* pim = InterfaceManager::Instance(false, true);
        SInt32 scroll = (SInt32)pim->GetMouseWheel() / 120;
        this->pScrollBar->Set(Tile::eUser9, (float)-scroll);
        this->pScrollBar->Set(Tile::eUser9, 0.0f);
        InterfaceManager::Instance(false, true)->ClearOverTileTarget(true);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C3DD0 XB1.2.1 0x82342B70 PC1.2 0x005C3C50 PC1.1 0x005B45D0 PC1.0 0x005B4990 XB1.0 ?.
bool RaceSexMenu::DoKey(SInt32 aikey)
{
    if (pNameTextField->EditingText())
    {
        pNameTextField->HandleKey(aikey);
        RaceSexMenu::UpdateName();
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C2B50 XB1.2.1 0x8234C1B8 PC1.2 0x005C29D0 PC1.1 0x005B3C50 PC1.0 0x005B4010 XB1.0 ?.
void RaceSexMenu::SetToggleValue(Tile* apMenuPaneItem, float afValue)
{
    apMenuPaneItem->Set(Tile::eUser3, -apMenuPaneItem->GetFloat(Tile::eUser0));
    apMenuPaneItem->Set(Tile::eUser3, afValue);
    apMenuPaneItem->Set(Tile::eUser3, 0.0f);
}

// GLOBAL PC1.2.1 0x00B3B5D8 XB1.2.1 0x82AF15AA PC1.2 0x00B3B5D8 PC1.1 0x00AFCA9C PC1.0 0x00AE349C XB1.0 ?. Name src: OR PDB
static bool bMenuFadingOut;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CE570 XB1.2.1 0x82342BD0 PC1.2 0x005CE3F0 PC1.1 0x005BF110 PC1.0 0x005BF4D0 XB1.0 ?.
void RaceSexMenu::DoIdle()
{
    if (!Interface::IsMenuIDVisible(Interface::eMessageMenu, 0) && this->pMenu->GetFloat(Tile::eVisible) == 1.0f)
    {
        PrepForVisibility(0);
        return;
    }
    if (!bDragingFace && !bMenuFadingOut)
    {
        Animation* animation = pPlayer->GetAnimation();
        if (animation)
        {
            pPlayer->PickAnimations(1.0f, 1.0f);
            animation->Update(pPlayer, appTimer.GetSeconds(), -1.0f);
        }
    }
    SliderRelease();
    pPlayer->Actor::Update(0.0f);
    UpdateCamera(1.0f, (float)(fHeadRotStart / 5.0f));
#ifdef XENON
    if (!kKeyboard.IsActive())
    {
        const char* pText = kKeyboard.GetResultText();
        if (pText)
        {
            if (!kKeyboard.WasCancelled() && *pText)
            {
                pNameTextField->SetText(pText);
                RaceSexMenu::UpdateName();
                bNameEntered = 1;
            }
            kKeyboard.Release();
        }
    }
#else
    if (pNameTextField->EditingText())
    {
        pNameTextField->BlinkCursor();
        RaceSexMenu::UpdateName();
    }
#endif
}

// Drags the sliders and turns the character preview with the cursor.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C3BE0 XB1.2.1 0x823404C8 PC1.2 0x005C3A60 PC1.1 0x005B43C0 PC1.0 0x005B4780 XB1.0 ?.
void RaceSexMenu::DoStillDown(SInt32 aiID, Tile* apTarget)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    Tile* pbar = pMenuItems[aiID];
    if (pbar)
    {
        float fmarker = (fMouseDownX + pim->GetCursorX() - pbar->GetRealX()) / apTarget->GetFloat(Tile::eUser8);
        apTarget->Set(Tile::eUser9, -1000000000.0f);
        apTarget->Set(Tile::eUser9, fmarker);
        apTarget->Set(Tile::eUser9, 0.0f);
    }
    else if (aiID == 0x15)
    {
        float imarker = (fScrollOffset + pim->GetCursorY() - pScrollBar->GetRealY()) / pScrollMarker->GetFloat(Tile::eUser8);
        this->pScrollMarker->Set(Tile::eUser9, -1000000000.0f);
        this->pScrollMarker->Set(Tile::eUser9, (float)(SInt32)imarker);
        this->pScrollMarker->Set(Tile::eUser9, 0.0f);
    }
    else if (aiID == 2 && !bDragingFace && !(((pim->iModifierKeys & (1 << 2)) != 0) ? true : false))
    {
        UpdateCamera(1.0f, (float)((pim->GetCursorX() - fMouseDownX) / 5.0f));
        fHeadRotStart = pim->GetCursorX() - fMouseDownX;
    }
}

#if defined(XENON) || defined(VIBLIVION_SDL)
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82340808 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool RaceSexMenu::DoGamepad(Interface::enumGamepadButtons aeButton, float afValue)
{
    if (!Interface::IsTopMenuID(Interface::eRaceSexMenu))
        return false;
    SInt32 iX = 0;
    SInt32 iY;
    appMain->GetControls()->GetStickAxes(2, &iX, &iY);
    if (abs(iX) <= 7849)
        return false;
#ifdef XENON
    UpdateCamera(1.0f, iX * 0.2f);
    fHeadRotStart += iX * 0.001f;
#else  // per frame at 30 fps
    float fScale = GamepadUI::StickScale();
    UpdateCamera(1.0f, iX * 0.2f * fScale);
    fHeadRotStart += iX * 0.001f * fScale;
#endif
    return true;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C2BF0 XB1.2.1 0x823430C0 PC1.2 0x005C2A70 PC1.1 0x005B3FB0 PC1.0 0x005B4370 XB1.0 ?.
void RaceSexMenu::UpdateCamera(float afPercentage, float afAngleMod)
{
    if (bMenuFadingOut)
        return;
    NiPoint3 targetPos(11.0f, 0.0f, 0.0f);
    xCameraPos = NiPoint3(0.0f, 30.0f, 0.0f);
    SceneGraph* pWorldRoot = Main::spWorldRoot;
    NiAVObject* phead = pPlayer->GetFaceNodeSkinned(0);
    if (!phead)
        return;
    const NiBound& kBound = phead->GetWorldBound();
    NiPoint3 headPos = kBound.m_kCenter;
    NiMatrix3 adjustRot;
    adjustRot.MakeZRotation(pPlayer->GetHeading() + (afAngleMod + 0.0f) * 0.017453292f);
    this->xCameraPos = adjustRot * this->xCameraPos + headPos;
    targetPos = adjustRot * targetPos + headPos;
    pPlayer->Setup3rdPersonCameraCaster();
    pPlayer->UpdateChaseCamera(&this->xCameraPos, &targetPos, true);
    // GLOBAL PC1.2.1 0x00B3B704 XB1.2.1 ? PC1.2 0x00B3B704 PC1.1 0x00AFCD80 PC1.0 0x00AE3780 XB1.0 ? `RaceSexMenu::UpdateCamera'::`6'::$S1. Name src: EXE
    // GLOBAL PC1.2.1 0x00B3B5E0 XB1.2.1 ? PC1.2 0x00B3B5E0 PC1.1 0x00AFCB00 PC1.0 0x00AE3500 XB1.0 ? `RaceSexMenu::UpdateCamera'::`6'::chaseCamera. Name src: inferred
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A24E60 XB1.2.1 ? PC1.2 0x00A24B80 PC1.1 0x009F9A80 PC1.0 0x009E8400 XB1.0 ?.
    static NiCamera chaseCamera;
    chaseCamera.SetTranslate(this->xCameraPos);
    chaseCamera.Update(0.0f, true);
    chaseCamera.LookAtWorldPoint(targetPos, NiPoint3::UNIT_Z);
    NiMatrix3 kCamRot = chaseCamera.GetRotate();
    adjustRot.SetEntry(0, 0, kCamRot.GetEntry(0, 2));
    adjustRot.SetEntry(0, 1, kCamRot.GetEntry(0, 0));
    adjustRot.SetEntry(0, 2, kCamRot.GetEntry(0, 1));
    adjustRot.SetEntry(1, 0, kCamRot.GetEntry(1, 2));
    adjustRot.SetEntry(1, 1, kCamRot.GetEntry(1, 0));
    adjustRot.SetEntry(1, 2, kCamRot.GetEntry(1, 1));
    adjustRot.SetEntry(2, 0, kCamRot.GetEntry(2, 2));
    adjustRot.SetEntry(2, 1, kCamRot.GetEntry(2, 0));
    adjustRot.SetEntry(2, 2, kCamRot.GetEntry(2, 1));
    pWorldRoot->GetAt(0)->SetTranslate(this->xCameraPos);
    pWorldRoot->GetAt(0)->SetRotate(adjustRot);
    pWorldRoot->GetAt(0)->Update(0.0f, false);
}

// GLOBAL PC1.2.1 0x00B3B5D4 XB1.2.1 ? PC1.2 0x00B3B5D4 PC1.1 0x00AFCA98 PC1.0 0x00AE3498 XB1.0 ?. Name src: OR PDB
static UInt32 iIDGenerator;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 RaceSexMenu::GenerateID()
{
    return ++iIDGenerator;
}
// GLOBAL PC1.2.1 0x00B3B4C8 XB1.2.1 ? PC1.2 0x00B3B4C8 PC1.1 0x00AFC988 PC1.0 0x00AE3388 XB1.0 ?. Name src: OR PDB
static bool bRandomClicked;
// GLOBAL PC1.2.1 0x00B3B4C9 XB1.2.1 ? PC1.2 0x00B3B4C9 PC1.1 0x00AFCA94 PC1.0 0x00AE3494 XB1.0 ?. Name src: OR PDB
static bool bResetClicked;

// FUNCTION PC1.2.1 0x005C4E40 XB1.2.1 0x8233D3D8 PC1.2 0x005C4CC0 PC1.1 0x005B6000 PC1.0 0x005B63C0 XB1.0 ?.
RaceSexMenu::RaceSexMenu()
{
    pWindow = 0;
    pPlayerGrab = 0;
    pName = 0;
    pDone = 0;
    for (UInt32 i = 0; i < 0x1F4; i++)
        pMenuItems[i] = 0;
    bIsIn3rdPerson = false;
    fMouseDownX = 0.0f;
    fHeadRotStart = 0.0f;
    xCameraPos = NiPoint3::ZERO;
    iDragVert = 0;
    xFaceIntersect = NiPoint3::ZERO;
    iIDGenerator = 0xC8;
    xPlaneNormal = NiPoint3::ZERO;
    fPlaneValue = 0.0f;
    bDragingFace = false;
    pLastProjCoord = new FR2MatrixVTC<float>[1][2][2];
    pLastFaceCoord = new FR2MatrixVTC<float>[1][2][2];
    fMouseLastPosX = 0.0f;
    fMouseLastPosY = 0.0f;
    bGender = true;
    iRace = 0;
    iHair = 0;
    fHairLength = 0.0f;
    iHairColor = 0;
    iEyes = 0;
    fAge = 0.0f;
    fComp = 0.0f;
    pNameTextField = new EditableTextField;
    pHelmet = 0;
    bResetClicked = false;
    bRandomClicked = false;
    bMenuFadingOut = false;
    pModelLoader->LoadFile("Characters\\_Male\\Skeleton.nif", false, NiBSLODNode::LOD_MULT_NONE, 1);
    pModelLoader->LoadFile("Characters\\_Male\\SkeletonBeast.nif", false, NiBSLODNode::LOD_MULT_NONE, 1);
}

// FUNCTION PC1.2.1 0x005C4BF0 XB1.2.1 0x8233D8E8 PC1.2 0x005C4A70 PC1.1 0x005B5DD0 PC1.0 0x005B6190 XB1.0 ?.
RaceSexMenu::~RaceSexMenu()
{
    delete[] pLastProjCoord;
    delete[] pLastFaceCoord;
    if (appMain)
        Main::spWorldRoot->SetCameraFOV(SceneGraph::fDefaultFOV.uValue.f, false);
    if (pPlayer)
    {
        if (pPlayer->GetAnimation(true))
        {
            if (pPlayer->GetAnimation(true)->pReloadPowerAttacks)
            {
                PlayerCharacter* player = pPlayer;
                pPlayer->GetAnimation(false)->pReloadPowerAttacks = player;
            }
        }
        bhkCharacterController* pcon = pPlayer->GetCharController();
        if (pcon)
        {
            float scale = pPlayer->GetScale();
            pcon->fScale = scale;
        }
    }
    delete pNameTextField;
    NiAVObjectPalette* object = pPlayer->TESObjectREFR::GetAnimation()->GetControllerManager()->GetObjectPalette();
    if (object)
    {
        NiDefaultAVObjectPalette* pdefaultPalette = (NiDefaultAVObjectPalette*)NiObject::DynamicCast(&NiDefaultAVObjectPalette::ms_RTTI, object);
        if (pdefaultPalette)
            pdefaultPalette->ResetAndFillFromScenegraph();
    }
    pPlayer->GetAnimation(false)->ReloadTargets(false);
    pPlayer->GetAnimation(false)->ReloadTargets(true);
    pPlayer->GetAnimation(true)->ReloadTargets(false);
    pPlayer->GetAnimation(true)->ReloadTargets(true);
    pModelLoader->ReleaseFile("Characters\\_Male\\Skeleton.nif");
    pModelLoader->ReleaseFile("Characters\\_Male\\SkeletonBeast.nif");
}

// GLOBAL PC1.2.1 0x00B38F70 XB1.2.1 ? PC1.2 0x00B38F70 PC1.1 0x00AF7FD8 PC1.0 0x00ADF550 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMain;
// GLOBAL PC1.2.1 0x00B38F78 XB1.2.1 ? PC1.2 0x00B38F78 PC1.1 0x00AF7E44 PC1.0 0x00ADF398 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sRace;
// GLOBAL PC1.2.1 0x00B38F80 XB1.2.1 ? PC1.2 0x00B38F80 PC1.1 0x00AF82C8 PC1.0 0x00ADF2E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFace;
// GLOBAL PC1.2.1 0x00B38F88 XB1.2.1 ? PC1.2 0x00B38F88 PC1.1 0x00AF77C0 PC1.0 0x00ADEEF0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sHair;
// GLOBAL PC1.2.1 0x00B38F90 XB1.2.1 ? PC1.2 0x00B38F90 PC1.1 0x00AF76A0 PC1.0 0x00ADE8B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEyes;
// GLOBAL PC1.2.1 0x00B38F98 XB1.2.1 ? PC1.2 0x00B38F98 PC1.1 0x00AF8220 PC1.0 0x00ADEBE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sAge;
// GLOBAL PC1.2.1 0x00B38FA8 XB1.2.1 ? PC1.2 0x00B38FA8 PC1.1 0x00AF875C PC1.0 0x00ADF978 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGender;
// GLOBAL PC1.2.1 0x00B38FC0 XB1.2.1 ? PC1.2 0x00B38FC0 PC1.1 0x00AF7960 PC1.0 0x00ADE9A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sRed;
// GLOBAL PC1.2.1 0x00B38FC8 XB1.2.1 ? PC1.2 0x00B38FC8 PC1.1 0x00AF82E0 PC1.0 0x00ADF3D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGreen;
// GLOBAL PC1.2.1 0x00B38FD0 XB1.2.1 ? PC1.2 0x00B38FD0 PC1.1 0x00AF861C PC1.0 0x00ADF6C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBlue;
// GLOBAL PC1.2.1 0x00B38FD8 XB1.2.1 ? PC1.2 0x00B38FD8 PC1.1 0x00AF8958 PC1.0 0x00ADF9D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sLength;
// GLOBAL PC1.2.1 0x00B38FE0 XB1.2.1 ? PC1.2 0x00B38FE0 PC1.1 0x00AF7FB0 PC1.0 0x00ADE830 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sShape;
// GLOBAL PC1.2.1 0x00B38FE8 XB1.2.1 ? PC1.2 0x00B38FE8 PC1.1 0x00AF7D7C PC1.0 0x00ADEED0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sTone;
// GLOBAL PC1.2.1 0x00B38FF0 XB1.2.1 ? PC1.2 0x00B38FF0 PC1.1 0x00AF7F00 PC1.0 0x00ADE9C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sRandom;
// GLOBAL PC1.2.1 0x00B38FF8 XB1.2.1 ? PC1.2 0x00B38FF8 PC1.1 0x00AF7D54 PC1.0 0x00ADEE00 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sReset;
// GLOBAL PC1.2.1 0x00B39000 XB1.2.1 ? PC1.2 0x00B39000 PC1.1 0x00AF7B14 PC1.0 0x00ADEB28 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGeneralFace;
// GLOBAL PC1.2.1 0x00B39008 XB1.2.1 ? PC1.2 0x00B39008 PC1.1 0x00AF8500 PC1.0 0x00ADF5A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBrow;
// GLOBAL PC1.2.1 0x00B39010 XB1.2.1 ? PC1.2 0x00B39010 PC1.1 0x00AF8198 PC1.0 0x00ADF4F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCheeks;
// GLOBAL PC1.2.1 0x00B39018 XB1.2.1 ? PC1.2 0x00B39018 PC1.1 0x00AF806C PC1.0 0x00ADF570 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sChin;
// GLOBAL PC1.2.1 0x00B39020 XB1.2.1 ? PC1.2 0x00B39020 PC1.1 0x00AF88C0 PC1.0 0x00ADF640 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sForehead;
// GLOBAL PC1.2.1 0x00B39028 XB1.2.1 ? PC1.2 0x00B39028 PC1.1 0x00AF8950 PC1.0 0x00ADF9D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sJaw;
// GLOBAL PC1.2.1 0x00B39030 XB1.2.1 ? PC1.2 0x00B39030 PC1.1 0x00AF8190 PC1.0 0x00ADE818 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMouth;
// GLOBAL PC1.2.1 0x00B39038 XB1.2.1 ? PC1.2 0x00B39038 PC1.1 0x00AF80CC PC1.0 0x00ADF158 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNose;
// GLOBAL PC1.2.1 0x00B39040 XB1.2.1 ? PC1.2 0x00B39040 PC1.1 0x00AF891C PC1.0 0x00ADF880 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sGeneralSkin;
// GLOBAL PC1.2.1 0x00B39050 XB1.2.1 ? PC1.2 0x00B39050 PC1.1 0x00AF7C60 PC1.0 0x00ADECE0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBeard;
// GLOBAL PC1.2.1 0x00B39058 XB1.2.1 ? PC1.2 0x00B39058 PC1.1 0x00AF7850 PC1.0 0x00ADE978 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEyebrows;
// GLOBAL PC1.2.1 0x00B39060 XB1.2.1 ? PC1.2 0x00B39060 PC1.1 0x00AF7C10 PC1.0 0x00ADEC60 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMouthLips;
// GLOBAL PC1.2.1 0x00B39320 XB1.2.1 ? PC1.2 0x00B39320 PC1.1 0x00AF7F90 PC1.0 0x00ADF020 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEyesTex;
// GLOBAL PC1.2.1 0x00B39328 XB1.2.1 ? PC1.2 0x00B39328 PC1.1 0x00AF7898 PC1.0 0x00ADF338 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoseTex;
// GLOBAL PC1.2.1 0x00B39438 XB1.2.1 ? PC1.2 0x00B39438 PC1.1 0x00AF7700 PC1.0 0x00ADF1B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoNameCharacter;
// GLOBAL PC1.2.1 0x00B39440 XB1.2.1 ? PC1.2 0x00B39440 PC1.1 0x00AF8250 PC1.0 0x00ADF288 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sEnterName;
// GLOBAL PC1.2.1 0x00B39448 XB1.2.1 ? PC1.2 0x00B39448 PC1.1 0x00AF87F4 PC1.0 0x00ADF868 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sResetFace;
// GLOBAL PC1.2.1 0x00B39450 XB1.2.1 ? PC1.2 0x00B39450 PC1.1 0x00AF8408 PC1.0 0x00ADEFC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sRandomizeFace;
// GLOBAL PC1.2.1 0x00B38660 XB1.2.1 ? PC1.2 0x00B38660 PC1.1 0x00AF7CA8 PC1.0 0x00ADF780 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmChoice1;
// GLOBAL PC1.2.1 0x00B38668 XB1.2.1 ? PC1.2 0x00B38668 PC1.1 0x00AF8924 PC1.0 0x00ADEFA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sConfirmChoice2;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;
// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;

// Whether the menu's tab focus is on a tile. Inlined.
#define RACESEX_FOCUS_IS(name) (this->pMenu->GetFloat(Tile::eUser0) == GetMenuPane(BSStringT<char>((name).uValue.str))->GetFloat(Tile::eID))
// Whether a click id is a tile. Inlined.
#define RACESEX_CLICK_IS(a, b) ((float)aiID == GetMenuPaneItem(BSStringT<char>((a).uValue.str), BSStringT<char>((b).uValue.str))->GetFloat(Tile::eID))
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82349920 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void RaceSexMenu::ChangeAge()
{
#ifdef XENON
    // the Xbox holds off the file cache while the head is rebuilt
    XFileCachePause kPause;
#endif
    UpdatePlayerHead(false);
    UpdatePlayerBody();
}

#ifdef XENON
extern SettingT<GameSettingCollection> sEntryInstructions1;
extern SettingT<GameSettingCollection> sPlayer;
#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CC200 XB1.2.1 0x823408F8 PC1.2 0x005CC080 PC1.1 0x005BD3A0 PC1.0 0x005BD760 XB1.0 ?.
void RaceSexMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    bool keepConfirm = false;
    bool bClear = false;
    bDragingFace = false;
    Tile* pNameTile = pName;
    pNameTile->Set(Tile::eXDefault, 1.0f);
    if (pNameTextField->EditingText())
    {
        pNameTextField->SetEditing(0);
        RaceSexMenu::UpdateName();
    }
    else if (aiID == 0xA)
    {
#ifdef XENON
        // The Xbox takes the name from the on-screen keyboard; DoIdle collects the result.
        BSStringT<char> text;
        text.SPrintF("%s %s.", sEntryInstructions1.uValue.str, sPlayer.uValue.str);
        kKeyboard.Activate(15, bNameEntered ? pName->GetString(Tile::eString) : 0, text.m_data);
#else
        ReadyTextField();
        RaceSexMenu::UpdateName();
#endif
    }
    if (aiID == 0x5A)
    {
        if (!RACESEX_FOCUS_IS(sMain))
        {
            if (RACESEX_FOCUS_IS(sShape) || RACESEX_FOCUS_IS(sTone))
            {
                GetMenuTile()->Set(Tile::eUser0, GetMenuPane(BSStringT<char>(sFace.uValue.str))->GetFloat(Tile::eID));
                GetMenuTile()->Set(Tile::eUser1, GetMenuPane(BSStringT<char>(sFace.uValue.str))->GetFloat(Tile::eChildCount));
            }
            else if (RACESEX_FOCUS_IS(sGeneralFace) || RACESEX_FOCUS_IS(sBrow)
                || RACESEX_FOCUS_IS(sCheeks) || RACESEX_FOCUS_IS(sChin)
                || RACESEX_FOCUS_IS(sEyes) || RACESEX_FOCUS_IS(sForehead)
                || RACESEX_FOCUS_IS(sJaw) || RACESEX_FOCUS_IS(sBrow)
                || RACESEX_FOCUS_IS(sMouth) || RACESEX_FOCUS_IS(sNose))
            {
                GetMenuTile()->Set(Tile::eUser0, GetMenuPane(BSStringT<char>(sShape.uValue.str))->GetFloat(Tile::eID));
                GetMenuTile()->Set(Tile::eUser1, GetMenuPane(BSStringT<char>(sShape.uValue.str))->GetFloat(Tile::eChildCount));
            }
            else if (RACESEX_FOCUS_IS(sGeneralSkin) || RACESEX_FOCUS_IS(sBeard)
                || RACESEX_FOCUS_IS(sEyesTex) || RACESEX_FOCUS_IS(sEyebrows)
                || RACESEX_FOCUS_IS(sMouthLips) || RACESEX_FOCUS_IS(sNoseTex))
            {
                GetMenuTile()->Set(Tile::eUser0, GetMenuPane(BSStringT<char>(sTone.uValue.str))->GetFloat(Tile::eID));
                GetMenuTile()->Set(Tile::eUser1, GetMenuPane(BSStringT<char>(sTone.uValue.str))->GetFloat(Tile::eChildCount));
            }
            else
            {
                Tile* pDoneTile = pDone;
                pDoneTile->Set(Tile::eUser5, 1.0f);
                GetMenuTile()->Set(Tile::eUser0, GetMenuPane(BSStringT<char>(sMain.uValue.str))->GetFloat(Tile::eID));
                GetMenuTile()->Set(Tile::eUser1, GetMenuPane(BSStringT<char>(sMain.uValue.str))->GetFloat(Tile::eChildCount));
            }
        }
        else
        {
                bool bBlankName = true;
                for (SInt32 i = 0; i < strlen(pName->GetString(Tile::eString)); i++)
                {
                    if (this->pName->GetString(Tile::eString)[i] != ' ')
                        bBlankName = false;
                }
                const char* pEnter = sEnterName.String();
                const char* pname = this->pName->GetString(Tile::eString);
                if (_mbscmp((const unsigned char*)pname, (const unsigned char*)pEnter) && !bBlankName)
                {
                    BSStringT<char> strMsg;
                    const char* race = pPlayer->GetRace()->GetFullName();
                    char cFirst = *race;
                    const char* choice = (cFirst == 'a' || cFirst == 'e' || cFirst == 'i' || cFirst == 'o' || cFirst == 'u'
                        || cFirst == 'A' || cFirst == 'E' || cFirst == 'I' || cFirst == 'O' || cFirst == 'U')
                        ? sConfirmChoice2.String() : sConfirmChoice1.String();
                    strMsg.SPrintF("%s %s?", choice, race);
                    Interface::CreateMessageMenu(strMsg.m_data, CheckClose, 1, sNo.String(), sYes.String(), (const char*)0);
                }
                else
                {
                    Interface::CreateMessageMenu(sNoNameCharacter.String(), 0, 1, sOk.String(), (const char*)0);
                    return;
                }
        }
    }
    else if (RACESEX_CLICK_IS(sFace, sRandom))
    {
        if (!bRandomClicked)
        {
            Interface::CreateMessageMenu(sRandomizeFace.uValue.str, RandomizeFace, 1, sNo.uValue.str, sYes.uValue.str, (const char*)0);
            bRandomClicked = true;
        }
        else
            Randomize();
        keepConfirm = true;
    }
    else
    {
        if (aiID == 0x62)
        {
            TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
            pnpc->RecallUndo();
            ReCreatePlayerHead();
        }
        else
        {
            if (RACESEX_CLICK_IS(sFace, sReset))
            {
                if (!bResetClicked)
                {
                    Interface::CreateMessageMenu(sResetFace.uValue.str, ResetFace, 1, sNo.uValue.str, sYes.uValue.str, (const char*)0);
                    bResetClicked = true;
                }
                else
                    Reset();
                bClear = true;
            }
            else if (RACESEX_CLICK_IS(sMain, sAge))
            {
                ChangeAge();
            }
            else
            {
                if (RACESEX_CLICK_IS(sHair, sRed) || RACESEX_CLICK_IS(sHair, sGreen)
                    || RACESEX_CLICK_IS(sHair, sBlue))
                {
                    ChangeHairColor(true);
                }
                else if (RACESEX_CLICK_IS(sHair, sLength))
                {
                    ChangeHairLength();
                }
                else
                {
                    if (RACESEX_CLICK_IS(sRace, sGender))
                    {
                        ToggleGender();
                    }
                    else
                    {
                        if (RACESEX_CLICK_IS(sMain, sFace))
                            ChangeMenuPanes(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sFace.uValue.str), false);
                        else if (RACESEX_CLICK_IS(sFace, sShape))
                            ChangeMenuPanes(BSStringT<char>(sFace.uValue.str), BSStringT<char>(sShape.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sFace, sTone))
                            ChangeMenuPanes(BSStringT<char>(sFace.uValue.str), BSStringT<char>(sTone.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sMain, sHair))
                            ChangeMenuPanes(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str), false);
                        else if (RACESEX_CLICK_IS(sMain, sRace))
                            ChangeMenuPanes(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sRace.uValue.str), false);
                        else if (RACESEX_CLICK_IS(sShape, sGeneralFace))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sGeneralFace.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sBrow))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sBrow.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sCheeks))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sCheeks.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sChin))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sChin.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sEyes))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sEyes.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sForehead))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sForehead.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sJaw))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sJaw.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sMouth))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sMouth.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sShape, sNose))
                            ChangeMenuPanes(BSStringT<char>(sShape.uValue.str), BSStringT<char>(sNose.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sTone, sGeneralSkin))
                            ChangeMenuPanes(BSStringT<char>(sTone.uValue.str), BSStringT<char>(sGeneralSkin.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sTone, sBeard))
                            ChangeMenuPanes(BSStringT<char>(sTone.uValue.str), BSStringT<char>(sBeard.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sTone, sEyesTex))
                            ChangeMenuPanes(BSStringT<char>(sTone.uValue.str), BSStringT<char>(sEyesTex.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sTone, sEyebrows))
                            ChangeMenuPanes(BSStringT<char>(sTone.uValue.str), BSStringT<char>(sEyebrows.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sTone, sMouthLips))
                            ChangeMenuPanes(BSStringT<char>(sTone.uValue.str), BSStringT<char>(sMouthLips.uValue.str), true);
                        else if (RACESEX_CLICK_IS(sTone, sNoseTex))
                            ChangeMenuPanes(BSStringT<char>(sTone.uValue.str), BSStringT<char>(sNoseTex.uValue.str), true);
                        else
                            return;
                    }
                }
            }
        }
    }
    if (!bClear)
        bResetClicked = false;
    if (bClear || !keepConfirm)
        bRandomClicked = false;
    BSShaderManager::GetShadowSceneNode(0)->RemoveObject(pPlayer->Get3D());
    BSShaderManager::GetShadowSceneNode(0)->UpdateLighting(true, true);
}

// Returns the pressed message box button.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C2BA0 XB1.2.1 0x8234C9C8 PC1.2 0x005C2A20 PC1.1 0x005B4370 PC1.0 0x005B4730 XB1.0 ?.
void RaceSexMenu::CheckClose()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (pTile && dynamic_cast<RaceSexMenu*>(pTile->GetMenu()) && Interface::GetMessageMenuResult() == 2)
        Close();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C9F70 XB1.2.1 ? PC1.2 0x005C9DF0 PC1.1 0x005BB1D0 PC1.0 0x005BB590 XB1.0 ?.
void RaceSexMenu::ResetFace()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (pTile && dynamic_cast<RaceSexMenu*>(pTile->GetMenu()))
    {
        if (Interface::GetMessageMenuResult() == 2)
            Reset();
        else
            bResetClicked = false;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C9FC0 XB1.2.1 0x8234D0F0 PC1.2 0x005C9E40 PC1.1 0x005B8F00 PC1.0 0x005B92C0 XB1.0 ?.
void RaceSexMenu::RandomizeFace()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (pTile && dynamic_cast<RaceSexMenu*>(pTile->GetMenu()))
    {
        if (Interface::GetMessageMenuResult() == 2)
            Randomize();
        else
            bRandomClicked = false;
    }
}

void UpdatePlayerFaceAge();

// Applies the sliders of one pane whose value changed.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C9AB0 XB1.2.1 0x8234B450 PC1.2 0x005C9930 PC1.1 0x005BAFA0 PC1.0 0x005BB360 XB1.0 ?.
bool RaceSexMenu::CheckSliderDiff(Tile* apTile)
{
    NiTListItem<Tile*>* pNode = apTile->xChildren.m_pkHead;
    bool bSliders = false;
    bool bNoValue = false;
    Tile* pLast = 0;
    while (pNode)
    {
        Tile* pChild = pNode->m_element;
        if (pChild->GetFloat(Tile::eUser20) == 1.0f)
        {
            if (pChild->GetFloat(Tile::eUser0) != pChild->GetFloat(Tile::eUser10))
            {
                OnFaceSliderChange((SInt32)pChild->GetFloat(Tile::eUser6));
                bNoValue = true;
                pLast = pChild;
                if (pChild->GetFloat(Tile::eUser8) == 1.0f)
                    bSliders = true;
            }
        }
        pNode = pNode->m_pkNext;
    }
    if (bSliders)
    {
        UpdatePlayerFaceAge();
        UpdatePlayerBody();
    }
    if (bNoValue)
    {
        ResetSliders(apTile, (Tile*)pLast);
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C9BA0 XB1.2.1 0x8234B660 PC1.2 0x005C9A20 PC1.1 0x005BB0A0 PC1.0 0x005BB460 XB1.0 ?.
void RaceSexMenu::SliderChecker()
{
    CheckSliderDiff(pMain);
    CheckSliderDiff(pSubFaceGeneral);
    CheckSliderDiff(pBrow);
    CheckSliderDiff(pCheeks);
    CheckSliderDiff(pChin);
    CheckSliderDiff(pEyes);
    CheckSliderDiff(pForehead);
    CheckSliderDiff(pJaw);
    CheckSliderDiff(pMouth);
    CheckSliderDiff(pNose);
    CheckSliderDiff(pSkinGeneral);
    CheckSliderDiff(pBeard);
    CheckSliderDiff(pEyesTexture);
    CheckSliderDiff(pEyebrows);
    CheckSliderDiff(pMouthLips);
    CheckSliderDiff(pNoseTexture);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C9C70 XB1.2.1 0x8234D048 PC1.2 0x005C9AF0 PC1.1 0x005BB170 PC1.0 0x005BB530 XB1.0 ?.
void RaceSexMenu::Reset()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (pTile)
    {
        RaceSexMenu* pMenu = dynamic_cast<RaceSexMenu*>(pTile->GetMenu());
        if (pMenu)
        {
            ((TESNPC*)pPlayer->GetObjectReference())->ResetFaceCoord();
            pMenu->ReCreatePlayerHead();
            pMenu->UpdateLimits(0);
        }
    }
}

class BSFaceGenNiNode;
void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObject, NiAVObjectPalette* apPalette);

// Applies the age sliders to the player's face: the shape age follows the first slider (15 to 65) and the texture
// age offset the second (-2 to 2), the other control of each group keeping its distance; the face nodes are
// re-morphed, and with abRebuild the face nodes are detached and rebuilt.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C7070 XB1.2.1 0x82343668 PC1.2 0x005C6EF0 PC1.1 0x005B6240 PC1.0 0x005B6600 XB1.0 ?.
void RaceSexMenu::UpdatePlayerHead(bool abChangeRace)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (!ptile)
        return;
    RaceSexMenu* pme = (RaceSexMenu*)ptile->GetMenu();
    if (!pme)
        return;
    if (!pPlayer->GetFaceNodeBiped(0) || !pPlayer->GetFaceNodeSkinned(0))
        return;
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    pPlayer->GetCurrentAIProcess()->ClearFaceAnimationData();
    FaceGenData tempcoord;
    FaceGenData destcoord;
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pnpc->GetFormRace()->MeanFaceCoord, (FaceGenData*)pnpc->GetOffsetFaceCoord(), &tempcoord, 0, 0.0f);
    float fvalOldGeo = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_GEO);
    float fvalOldTex = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_TEX);
    float fAge = pme->fAge;
    float fvalNewGeo = FLerp(15.0f, 65.0f, 0.0f, 1.0f, fAge);
    float fvalNewTex = fvalOldTex - (fvalOldGeo - fvalNewGeo);
    fvalNewGeo = min(max(fvalNewGeo, 15.0f), 65.0f);
    fvalNewTex = min(max(fvalNewTex, 15.0f), 65.0f);
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_GEO, fvalNewGeo);
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_AGE, FANTYPE_TEX, fvalNewTex);
    fvalOldGeo = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_GEO) - pnpc->GetSexFaceOffset();
    fvalOldTex = BSFaceGenManager::GetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_TEX) - pnpc->GetSexFaceOffset();
    float fComp = pme->fComp;
    fvalNewGeo = FLerp(-2.0f, 2.0f, 0.0f, 1.0f, fComp);
    fvalNewTex = fvalOldTex - (fvalOldGeo - fvalNewGeo);
    fvalNewGeo = min(max(fvalNewGeo, -2.0f), 2.0f);
    fvalNewTex = min(max(fvalNewTex, -2.0f), 2.0f);
    fvalNewGeo = pnpc->GetSexFaceOffset() + fvalNewGeo;
    fvalNewTex = pnpc->GetSexFaceOffset() + fvalNewTex;
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_GEO, fvalNewGeo);
    BSFaceGenManager::SetFaceCoordAttribute(&tempcoord, FANATT_GENDER, FANTYPE_TEX, fvalNewTex);
    BSFaceGenManager::InitFaceGenCoord(&destcoord);
    FaceGenData maincoord;
    pnpc->GetFaceCoord(maincoord);
    BSFaceGenManager::OffsetFaceGenCoord(&maincoord, &tempcoord, &destcoord);
    BSFaceGenManager::MergeFaceGenCoord(&destcoord, (FaceGenData*)pnpc->GetOffsetFaceCoord(), (FaceGenData*)pnpc->GetOffsetFaceCoord(), 0, 0.0f);
    NiNode* pFace = (NiNode*)pPlayer->GetFaceNodeBiped(0);
    for (SInt32 iPass = 2; iPass; --iPass)
    {
        UInt32 isizeArray = pFace->GetArrayCount();
        for (UInt32 ichild = 0; ichild < isizeArray; ++ichild)
        {
            NiAVObject* pobj = pFace->GetAt(ichild);
            NiTriBasedGeom* ptri;
            if (!pobj || (ptri = pobj->IsTriBasedGeom()) == 0)
                continue;
            if (!strcmp(ptri->GetName(), "FaceGenHair"))
                BSFaceGenManager::ApplyHairMorph(ptri, pnpc->GetHairLength());
            BSFaceGenModelExtraData* pmodelExtraData = BSFaceGenManager::GetFaceGenModelExtraData(ptri);
            if (pmodelExtraData && pmodelExtraData->GetModel())
            {
                pmodelExtraData->GetModel()->ApplyCoordinateToExistingMesh(&destcoord, ptri, 1.0f, 0);
                if (!strcmp(ptri->GetName(), "FaceGenHair"))
                    BSFaceGenManager::ApplyHairMorph(ptri, pnpc->GetHairLength());
            }
        }
        pFace = (NiNode*)pPlayer->GetFaceNodeSkinned(0);
    }
    if (abChangeRace)
    {
        NiNode* proot = (NiNode*)pPlayer->Get3D();
        if (proot && proot->IsNode())
        {
            NiAVObjectPalette* ptmpPal = 0;
            if (pPlayer->GetAnimation(0) && pPlayer->GetAnimation(0)->GetControllerManager())
                ptmpPal = pPlayer->GetAnimation(0)->GetControllerManager()->GetObjectPalette();
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition: drop the old head from the shadow scene
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)pPlayer->GetFaceNodeSkinned(0));
            BSShaderManager::GetShadowSceneNode(0)->RemoveObject((NiNode*)pPlayer->GetFaceNodeBiped(0));
#endif
            NiAVObject* premove = (NiAVObject*)pPlayer->GetFaceNodeSkinned(0);
            if (premove && premove->GetParent())
            {
                RecurseAndRemoveObjectsFromPalette(premove, ptmpPal);
                premove->GetParent()->DetachChild(premove);
            }
            premove = (NiAVObject*)pPlayer->GetFaceNodeBiped(0);
            if (premove && premove->GetParent())
            {
                RecurseAndRemoveObjectsFromPalette(premove, ptmpPal);
                premove->GetParent()->DetachChild(premove);
            }
        }
        pPlayer->GetCurrentAIProcess()->ClearFaceAnimationData();
        pnpc->ClearHead();
        FaceGenNpcData npcData;
        pnpc->GetFormRace()->GetFaceGenData(pnpc, npcData);
        BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pPlayer->GetFaceNodeBiped(0), npcData);
        BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pPlayer->GetFaceNodeSkinned(0), npcData);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C91E0 XB1.2.1 0x823473A8 PC1.2 0x005C9060 PC1.1 0x005B7630 PC1.0 0x005B79F0 XB1.0 ?.
void RaceSexMenu::ReCreatePlayerHead()
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    NiAVObjectPalette* ptmpPal = 0;
    if (pPlayer->GetAnimation(0) && pPlayer->GetAnimation(0)->GetControllerManager())
        ptmpPal = pPlayer->GetAnimation(0)->GetControllerManager()->GetObjectPalette();
    NiAVObject* premove = (NiAVObject*)pPlayer->GetFaceNodeSkinned(0);
    if (premove && premove->GetParent())
    {
        RecurseAndRemoveObjectsFromPalette(premove, ptmpPal);
        premove->GetParent()->DetachChild(premove);
    }
    premove = (NiAVObject*)pPlayer->GetFaceNodeBiped(0);
    if (premove && premove->GetParent())
    {
        RecurseAndRemoveObjectsFromPalette(premove, ptmpPal);
        premove->GetParent()->DetachChild(premove);
    }
    pPlayer->GetCurrentAIProcess()->ClearFaceAnimationData();
    pnpc->ClearHead();
    pnpc->LinearFaceGenHeadLoad(pPlayer, pPlayer->GetBiped());
    FaceGenNpcData npcData;
    pnpc->GetFormRace()->GetFaceGenData(pnpc, npcData);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pPlayer->GetFaceNodeBiped(0), npcData);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pPlayer->GetFaceNodeSkinned(0), npcData);
    UpdatePlayerBody();
}

// Re-applies the age of the player's face after a slider change.
// Name src: inferred.
// FUNCTION PC1.2.1 0x005C7800 XB1.2.1 0x823440C0 PC1.2 0x005C7680 PC1.1 0x005B6930 PC1.0 0x005B6CF0 XB1.0 ?.
void UpdatePlayerFaceAge()
{
    Tile* pMenuTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (!pMenuTile || !pMenuTile->GetMenu())
        return;
    if (!pPlayer->GetFaceNodeBiped(0) || !pPlayer->GetFaceNodeSkinned(0))
        return;
    TESNPC* pNPC = (TESNPC*)pPlayer->GetObjectReference();
    pPlayer->GetCurrentAIProcess()->ClearFaceAnimationData();
    FaceGenData kCurrent;
    FaceGenData kTarget;
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pNPC->GetFormRace()->MeanFaceCoord, (FaceGenData*)pNPC->GetOffsetFaceCoord(), &kCurrent, 0, 0.0f);
    float fZero = 0.0f;
    double fDelta = fZero - fZero;
    float fAge = BSFaceGenManager::GetFaceCoordAttribute(&kCurrent, FANATT_AGE, FANTYPE_TEX) - fDelta;
    fAge = min(max(fAge, 15.0f), 65.0f);
    BSFaceGenManager::SetFaceCoordAttribute(&kCurrent, FANATT_AGE, FANTYPE_TEX, fAge);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fTexture = BSFaceGenManager::GetFaceCoordAttribute(&kCurrent, FANATT_GENDER, FANTYPE_TEX);
#else
    double fTexture = BSFaceGenManager::GetFaceCoordAttribute(&kCurrent, FANATT_GENDER, FANTYPE_TEX);
#endif
    float fOffset = fTexture - pNPC->GetSexFaceOffset();
    fOffset = fOffset - fDelta;
    fOffset = min(max(fOffset, -2.0f), 2.0f);
    fOffset = pNPC->GetSexFaceOffset() + fOffset;
    BSFaceGenManager::SetFaceCoordAttribute(&kCurrent, FANATT_GENDER, FANTYPE_TEX, fOffset);
    BSFaceGenManager::InitFaceGenCoord(&kTarget);
    FaceGenData kParams;
    pNPC->GetFaceCoord(kParams);
    BSFaceGenManager::OffsetFaceGenCoord(&kParams, &kCurrent, &kTarget);
    BSFaceGenManager::MergeFaceGenCoord(&kTarget, (FaceGenData*)pNPC->GetOffsetFaceCoord(), (FaceGenData*)pNPC->GetOffsetFaceCoord(), 0, 0.0f);
    FaceGenNpcData kData;
    pNPC->GetFormRace()->GetFaceGenData(pNPC, kData);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pPlayer->GetFaceNodeBiped(0), kData);
    BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pPlayer->GetFaceNodeSkinned(0), kData);
}

// GLOBAL PC1.2.1 0x00B39520 XB1.2.1 ? PC1.2 0x00B39520 PC1.1 0x00AF8064 PC1.0 0x00ADF100 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sMale;
// GLOBAL PC1.2.1 0x00B39528 XB1.2.1 ? PC1.2 0x00B39528 PC1.1 0x00AF76D0 PC1.0 0x00ADF070 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sFemale;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C9650 XB1.2.1 0x823481A0 PC1.2 0x005C94D0 PC1.1 0x005BA800 PC1.0 0x005BABC0 XB1.0 ?.
void RaceSexMenu::ChangeMenuPanes(BSStringT<char> axButtonPane, BSStringT<char> axPaneLabel, bool abResetSliders)
{
    Tile* rootTile;
    Tile* pPane = GetMenuPane(axPaneLabel);
    (pDone ? pDone : 0)->Set(Tile::eUser5, 2.0f);
    rootTile = pMenu;
    rootTile->Set(Tile::eUser0, pPane->GetFloat(Tile::eID));
    rootTile = this->pMenu;
    rootTile->Set(Tile::eUser1, pPane->GetFloat(Tile::eChildCount));
    if (abResetSliders)
        ResetSliders(pPane, 0);
    (pScrollBar ? pScrollBar : 0)->Set(Tile::eUser9, -999999.0f);
    (pScrollBar ? pScrollBar : 0)->Set(Tile::eUser9, 0.0f);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C9770 XB1.2.1 0x82348358 PC1.2 0x005C95F0 PC1.1 0x005BA900 PC1.0 0x005BACC0 XB1.0 ?.
void RaceSexMenu::ToggleGender()
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    BSStringT<char> xGender(GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str))->GetString(Tile::eUser6));
    if (!xGender.CompareI(sMale.uValue.str))
    {
        GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str))->Set(Tile::eUser6, sMale.uValue.str);
        pnpc->SetFlag(1, true);
    }
    else
    {
        GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str))->Set(Tile::eUser6, sFemale.uValue.str);
        pnpc->SetFlag(1, false);
    }
    TestHair();
    UpdatePlayerHead(true);
    UpdatePlayerBody();
    UpdateLimits(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C3440 XB1.2.1 0x8234A6C8 PC1.2 0x005C32C0 PC1.1 0x005B4EF0 PC1.0 0x005B52B0 XB1.0 ?.
Tile* RaceSexMenu::GetMenuPaneItem(BSStringT<char> axPaneLabel, BSStringT<char> axItemLabel)
{
    return GetMenuPane(axPaneLabel)->GetChildByName(axItemLabel.String());
}

// GLOBAL PC1.2.1 0x00B39330 XB1.2.1 ? PC1.2 0x00B39330 PC1.1 0x00AF8528 PC1.0 0x00ADF280 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sColor;

// Sets a color slider tile. Inlined.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C5F00 XB1.2.1 0x823492D8 PC1.2 0x005C5D80 PC1.1 0x005B7BC0 PC1.0 0x005B7F80 XB1.0 ?.
void RaceSexMenu::ChangePrefabHairColor()
{
    iHairColor = uiHairColor[(SInt32)GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->GetFloat(Tile::eUser0)];
    float fvalue = aucHairColor[0] / 255.0f;
    Tile* pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str));
    SetSliderValue(pTile, fvalue);
    fvalue = aucHairColor[1] / 255.0f;
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str));
    SetSliderValue(pTile, fvalue);
    fvalue = aucHairColor[2] / 255.0f;
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str));
    SetSliderValue(pTile, fvalue);
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    if (!pnpc->GetHair()->IsFixedColor())
        GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6,
            sHairColor[(SInt32)GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->GetFloat(Tile::eUser0)].String());
    else
        GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, "");
    ChangeHairColor(false);
}

// GLOBAL PC1.2.1 0x00B38B80 XB1.2.1 ? PC1.2 0x00B38B80 PC1.1 0x00AF78A8 PC1.0 0x00ADE910 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sBald;
// GLOBAL PC1.2.1 0x00B38FB8 XB1.2.1 ? PC1.2 0x00B38FB8 PC1.1 0x00AF8428 PC1.0 0x00ADF4C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sStyle;

// Picks the first playable hair of the race when the current one does not fit.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C4920 XB1.2.1 0x8234BDD0 PC1.2 0x005C47A0 PC1.1 0x005B5B10 PC1.0 0x005B5ED0 XB1.0 ?.
void RaceSexMenu::TestHair()
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    TESRace* pRace = pnpc->GetRace();
    if (pRace->GetDefaultHair((SEX)pnpc->GetSex()))
    {
        pRace = pnpc->GetRace();
        pnpc->pHair = pRace->GetDefaultHair((SEX)pnpc->GetSex());
    }
    BSSimpleList<TESHair*>* phair_list = pnpc->GetRace()->GetHairList();
    TESHair* currentHair = pnpc->GetHair();
    if (currentHair && (!currentHair->IsPlayable() || !currentHair->CanBeHairForNPC(pnpc)))
    {
        SInt32 iHairStyleNumber = 0;
        if (phair_list && !phair_list->IsEmpty())
        {
            while (phair_list)
            {
                TESHair* pItem = (TESHair*)phair_list->m_item;
                if (!pItem || (pItem->IsPlayable() && ((TESHair*)phair_list->m_item)->CanBeHairForNPC(pnpc)))
                    break;
                phair_list = phair_list->m_pkNext;
                iHairStyleNumber++;
            }
        }
        currentHair = (TESHair*)phair_list->m_item;
        if (!currentHair)
        {
            pnpc->pHair = 0;
            GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str))->Set(Tile::eUser6, sBald.uValue.str);
        }
        else
        {
            GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str))->Set(Tile::eUser6, ((TESHair*)phair_list->m_item)->GetFullName());
            currentHair = (TESHair*)phair_list->m_item;
            GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str))->Set(Tile::eUser6, currentHair->GetFullName());
            SetToggleValue(GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str)), (float)iHairStyleNumber);
            iHair = iHairStyleNumber;
            pnpc->pHair = (TESHair*)phair_list->m_item;
        }
    }
    CheckHairColorChange();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C6EA0 XB1.2.1 0x8234CA60 PC1.2 0x005C6D20 PC1.1 0x005B8B00 PC1.0 0x005B8EC0 XB1.0 ?.
void RaceSexMenu::SetDefaultHair()
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    TESRace* pRace = pnpc->GetRace();
    if (pRace->GetDefaultHair((SEX)pnpc->GetSex()))
    {
        pRace = pnpc->GetRace();
        pnpc->pHair = pRace->GetDefaultHair((SEX)pnpc->GetSex());
    }
    SInt8 cColor = pnpc->GetFormRace()->GetDefaultHairColor();
    Tile* pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str));
    pTile->Set(Tile::eUser3, -pTile->GetFloat(Tile::eUser0));
    pTile->Set(Tile::eUser3, (float)cColor);
    pTile->Set(Tile::eUser3, 0.0f);
    const char* pHairColorName = TESRace::GetHairColorName(pnpc->GetFormRace()->GetDefaultHairColor());
    GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, pHairColorName);
    ChangePrefabHairColor();
    CheckHairColorChange();
}

// GLOBAL PC1.2.1 0x00B394D8 XB1.2.1 ? PC1.2 0x00B394D8 PC1.1 0x00AF8718 PC1.0 0x00ADF608 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sCustomColor;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C62D0 XB1.2.1 0x823496B8 PC1.2 0x005C6150 PC1.1 0x005B7F50 PC1.0 0x005B8310 XB1.0 ?.
void RaceSexMenu::ChangeHairLength()
{
    float flength = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sLength.uValue.str))->GetFloat(Tile::eUser0);
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    pnpc->SetHairLength(flength);
    UpdatePlayerHair(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C34D0 XB1.2.1 0x8234C298 PC1.2 0x005C3350 PC1.1 0x005B4F70 PC1.0 0x005B5330 XB1.0 ?.
void RaceSexMenu::CheckHairColorChange()
{
    Tile* pTile;
    if (((TESNPC*)pPlayer->GetObjectReference())->GetHair()->IsFixedColor())
    {
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str));
        pTile->Set(Tile::eUser13, 1.0f);
        GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, " ");
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str));
        pTile->Set(Tile::eUser13, 1.0f);
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str));
        pTile->Set(Tile::eUser13, 1.0f);
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str));
        pTile->Set(Tile::eUser13, 1.0f);
    }
    else
    {
        float fcolorR = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str))->GetFloat(Tile::eUser0);
        float fcolorG = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str))->GetFloat(Tile::eUser0);
        float fcolorB = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str))->GetFloat(Tile::eUser0);
        UInt32 icolor = ((UInt8)(fcolorB * 255.0f) << 16) | ((UInt8)(fcolorG * 255.0f) << 8) | (UInt8)(fcolorR * 255.0f);
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str));
        pTile->Set(Tile::eUser13, 2.0f);
        if (icolor == uiHairColor[(SInt32)GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->GetFloat(Tile::eUser0)])
        {
            BSStringT<char>* pString = &sHairColor[(SInt32)GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->GetFloat(Tile::eUser0)];
            char* pData = pString->m_data;
            GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, pData);
        }
        else
            GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, sCustomColor.uValue.str);
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str));
        pTile->Set(Tile::eUser13, 2.0f);
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str));
        pTile->Set(Tile::eUser13, 2.0f);
        pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str));
        pTile->Set(Tile::eUser13, 2.0f);
    }
}

// Reads one FaceGen slider value.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C6860 XB1.2.1 0x8234AFB8 PC1.2 0x005C66E0 PC1.1 0x005B8590 PC1.0 0x005B8950 XB1.0 ?.
float RaceSexMenu::GetSliderValue(SInt32 aiSubID)
{
    FaceGenData tempcoord;
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    TESRace* pRace = pnpc->GetFormRace();
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pRace->MeanFaceCoord, (FaceGenData*)pnpc->GetOffsetFaceCoord(), &tempcoord, 0, 0.0f);
    float fClampValue;
    if (pMenu->GetFloat(Tile::eUser0) == GetMenuPane(BSStringT<char>(sGeneralFace.uValue.str))->GetFloat(Tile::eID))
        fClampValue = pnpc->GetFormRace()->fClampFaceGeoValue2 > 0.0f ? pnpc->GetFormRace()->fClampFaceGeoValue2 : 3.0f;
    else
        fClampValue = pnpc->GetFormRace()->fClampFaceGeoValue > 0.0f ? pnpc->GetFormRace()->fClampFaceGeoValue : 5.0f;
    float fResult;
    if ((SInt32)pMenuItems[aiSubID]->GetFloat(Tile::eUser8) == 0)
    {
        Tile* pTile = pMenuItems[aiSubID];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fRaw = BSFaceGenManager::GetFaceCoordValue(&tempcoord, (FanTypeE)((SInt32)pTile->GetFloat(Tile::eUser8)), FANSYMM_SYMM, (UInt32)(pTile->GetFloat(Tile::eUser7) - 1.0f));
#else
        float fRaw = BSFaceGenManager::GetFaceCoordValue(&tempcoord, (FanTypeE)((SInt32)pTile->GetFloat(Tile::eUser8)), FANSYMM_SYMM, (UInt32)(pTile->GetFloat(Tile::eUser7) - 1.0));
#endif
        float fMin = -fClampValue;
        fResult = FLerp(0.0f, 1.0f, fMin, fClampValue, fRaw);
    }
    else
    {
        Tile* pTile = pMenuItems[aiSubID];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        UInt32 uiIndex = (UInt32)(pTile->GetFloat(Tile::eUser7) - 1.0f);
#else
        UInt32 uiIndex = (UInt32)(pTile->GetFloat(Tile::eUser7) - 1.0);
#endif
        float fRaw = BSFaceGenManager::GetFaceCoordValue(&tempcoord, (FanTypeE)((SInt32)pTile->GetFloat(Tile::eUser8)), FANSYMM_SYMM, uiIndex);
        fResult = FLerp(0.0f, 1.0f, -10.0f, 10.0f, fRaw);
    }
    return fResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C4800 XB1.2.1 0x82348030 PC1.2 0x005C4680 PC1.1 0x005B4AA0 PC1.0 0x005B4E60 XB1.0 ?.
Tile* RaceSexMenu::AddText(Tile* apParent, BSStringT<char> asText)
{
    SInt32 iID = GenerateID();
    Tile* pTile = RenderTemplate(apParent, "race_template_text", 0);
    BSStringT<char> kName;
    kName.SPrintF("%s", asText.m_data);
    pTile->SetName(kName);
    pTile->Set(Tile::eID, (float)iID);
    pTile->Set(Tile::eListIndex, apParent->GetFloat(Tile::eChildCount) - 1.0f);
    pMenuItems[iID] = pTile;
    return pTile;
}

// GLOBAL PC1.2.1 0x00B38FB8 XB1.2.1 ? PC1.2 0x00B38FB8 PC1.1 0x00AF8428 PC1.0 0x00ADF4C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sStyle;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C5B00 XB1.2.1 0x82348E58 PC1.2 0x005C5980 PC1.1 0x005B7830 PC1.0 0x005B7BF0 XB1.0 ?.
void RaceSexMenu::ChangeHairStyle()
{
    if (UpdatePlayerHair(true))
    {
        if ((SInt32)iHair != GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str))->GetFloat(Tile::eUser0))
            SetToggleValue(GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str)), (float)(SInt32)this->iHair);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C4340 XB1.2.1 0x823476A8 PC1.2 0x005C41C0 PC1.1 0x005B4610 PC1.0 0x005B49D0 XB1.0 ?.
Tile* RaceSexMenu::AddPane(Tile* apWindow, BSStringT<char> axLabel, SInt32 aiID, SInt32 aiPageNum)
{
    Tile* ptile = RenderTemplate(apWindow, "race_template_pane", 0);
    SInt32 iID = (aiID == -1) ? GenerateID() : aiID;
    aiID = iID;
    BSStringT<char> xname;
    xname.SPrintF("%s", axLabel.m_data);
    ptile->SetName(xname);
    ptile->Set(Tile::eID, (float)aiID);
    ptile->Set(Tile::eListIndex, apWindow->GetFloat(Tile::eChildCount) - 1.0f);
    ptile->Set(Tile::eUser0, (float)iID);
    pMenuItems[aiID] = ptile;
    return ptile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C4480 XB1.2.1 0x82347860 PC1.2 0x005C4300 PC1.1 0x005B4750 PC1.0 0x005B4B10 XB1.0 ?.
Tile* RaceSexMenu::AddButton(Tile* apPane, BSStringT<char> axLabel, BSStringT<char> axString, bool abShowLabel, bool abDefault)
{
    SInt32 iID = GenerateID();
    Tile* ptile = RenderTemplate(apPane, "race_template_button", 0);
    BSStringT<char> xname;
    xname.SPrintF("%s", axLabel.m_data);
    ptile->SetName(xname);
    ptile->Set(Tile::eID, (float)iID);
    ptile->Set(Tile::eListIndex, apPane->GetFloat(Tile::eChildCount) - 1.0f);
    ptile->Set(Tile::eUser1, 0.0f);
    if (abShowLabel)
        ptile->Set(Tile::eUser2, axLabel.m_data);
    else
        ptile->Set(Tile::eUser2, "   ");
    ptile->Set(Tile::eUser3, -2147483648.0f);
    ptile->Set(Tile::eUser3, 0.0f);
    ptile->Set(Tile::eUser6, axString.m_data);
    if (abDefault)
        ptile->Set(Tile::eXDefault, 2.0f);
    pMenuItems[iID] = ptile;
    return ptile;
}

// Adds a toggle button under a parent tile.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C4630 XB1.2.1 0x82347AE0 PC1.2 0x005C44B0 PC1.1 0x005B48F0 PC1.0 0x005B4CB0 XB1.0 ?.
Tile* RaceSexMenu::AddToggle(Tile* apPane, BSStringT<char> axLabel, bool abDefault)
{
    SInt32 iID = GenerateID();
    Tile* ptile = RenderTemplate(apPane, "race_template_toggle", 0);
    BSStringT<char> xname;
    xname.SPrintF("%s", axLabel.m_data);
    ptile->SetName(xname);
    ptile->Set(Tile::eID, (float)iID);
    ptile->Set(Tile::eListIndex, apPane->GetFloat(Tile::eChildCount) - 1.0f);
    ptile->Set(Tile::eUser1, 0.0f);
    ptile->Set(Tile::eUser2, axLabel.m_data);
    ptile->Set(Tile::eUser3, -ptile->GetFloat(Tile::eUser0));
    ptile->Set(Tile::eUser3, 0.0f);
    ptile->Set(Tile::eUser3, 0.0f);
    ptile->Set(Tile::eUser4, 0.0f);
    ptile->Set(Tile::eUser5, 0.0f);
    ptile->Set(Tile::eUser6, "          ");
    if (abDefault)
        ptile->Set(Tile::eXDefault, 2.0f);
    pMenuItems[iID] = ptile;
    return ptile;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C9980 XB1.2.1 0x823497B0 PC1.2 0x005C9800 PC1.1 0x005B8000 PC1.0 0x005B83C0 XB1.0 ?.
void RaceSexMenu::ChangeEyes(bool abRecreateHead)
{
    if (UpdatePlayerEyes())
    {
        if ((SInt32)iEyes != GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))->GetFloat(Tile::eUser0))
            SetToggleValue(GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str)), (float)(SInt32)this->iEyes);
        if (abRecreateHead)
            ReCreatePlayerHead();
    }
}


// Rebuilds the player's 3D after a race or face change.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C2F20 XB1.2.1 0x823433B8 PC1.2 0x005C2DA0 PC1.1 0x005B42A0 PC1.0 0x005B4660 XB1.0 ?.
void RaceSexMenu::UpdatePlayerBody()
{
    BSFaceGenManager::ClearBodyTexturesFromPalette(pPlayer->GetObjectReference()->GetFormID());
    bBipedAnimUpdateSkins = true;
    pPlayer->GetCurrentAIProcess()->ClearFaceAnimationData();
    pPlayer->GetCurrentAIProcess()->Set3DUpdateFlag(1);
    pPlayer->GetCurrentAIProcess()->Update3dModel(pPlayer);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (!pPlayer->GetFaceNodeSkinned(0) && !pPlayer->GetFaceNodeBiped(0))
    {
        TESNPC* pnpc = (TESNPC*)pPlayer->GetActorBase(false);
        QueuedHead queuedHead(pnpc, IO_TASK_PRIORITY_CRITICAL);
        queuedHead.Run();
        QueuedFile* pFile = &queuedHead;
        pFile->CheckFinished();
        queuedHead.Attach(pPlayer, (BipedAnim*)pPlayer->GetBiped(false));
    }
#endif
    bBipedAnimUpdateSkins = false;
    NiNode* p1stPerson = (NiNode*)pPlayer->Get3D(true);
    NiAVObject* pskeleton = p1stPerson->GetAt(0);
    NiMatrix3 rot = NiMatrix3::IDENTITY;
    pskeleton->SetRotate(pPlayer->MultipleMatrixByRace(rot, 0));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pModelLoader->LoadQueuedPriority(0x46, false);
#else
    pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C30C0 XB1.2.1 0x82347620 PC1.2 0x005C2F40 PC1.1 0x005B4580 PC1.0 0x005B4940 XB1.0 ?.
void RaceSexMenu::UpdateName()
{
    pName->Set(Tile::eString, pNameTextField->GetDisplayText());
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    const char* pName = pNameTextField->GetEnteredText();
    pnpc->SetFullName(pName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C93F0 XB1.2.1 0x82347D30 PC1.2 0x005C9270 PC1.1 0x005BA5C0 PC1.0 0x005BA980 XB1.0 ?.
Tile* RaceSexMenu::AddSlider(Tile* apPane, BSStringT<char> axLabel, SInt32 aiEditorID, SInt32 aiTexGeoFlag, bool abDefault)
{
    SInt32 iID = GenerateID();
    SInt32 iDragID = GenerateID();
    Tile* ptile = RenderTemplate(apPane, "race_template_slider", 0);
    BSStringT<char> xname;
    xname.SPrintF("%s", axLabel.m_data);
    ptile->SetName(BSStringT<char>(xname.m_data));
    ptile->Set(Tile::eID, (float)iID);
    ptile->Set(Tile::eListIndex, apPane->GetFloat(Tile::eChildCount) - 1.0f);
    ptile->Set(Tile::eUser1, 0.0f);
    ptile->Set(Tile::eUser2, axLabel.m_data);
    ptile->Set(Tile::eUser3, -2147483648.0f);
    ptile->Set(Tile::eUser3, 0.0f);
    ptile->Set(Tile::eUser3, 0.0f);
    ptile->Set(Tile::eUser6, (float)iDragID);
    ptile->Set(Tile::eUser7, (float)(aiEditorID + 1));
    ptile->Set(Tile::eUser8, (float)aiTexGeoFlag);
    pMenuItems[iID] = ptile;
    pMenuItems[iDragID] = ptile;
    if (aiEditorID != -1)
    {
        float fvalue = GetSliderValue(iDragID);
        ptile->Set(Tile::eUser3, -2147483648.0f);
        ptile->Set(Tile::eUser3, fvalue);
        ptile->Set(Tile::eUser3, 0.0f);
        ptile->Set(Tile::eUser10, fvalue);
        ptile->Set(Tile::eUser20, 1.0f);
    }
    if (abDefault)
        ptile->Set(Tile::eXDefault, 2.0f);
    return ptile;
}

void DoNothing();

// Applies the chosen race and sex to the player and closes the menu.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C28F0 XB1.2.1 0x82342DA0 PC1.2 0x005C2770 PC1.1 0x005B3D80 PC1.0 0x005B4140 XB1.0 ?.
void RaceSexMenu::Close()
{
    Tile* pTile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (!pTile)
        return;
    RaceSexMenu* pMenu = (RaceSexMenu*)pTile->GetMenu();
    if (pMenu)
    {
        pTile->Set(0x1772, 2.0f);
        pMenu->StartFadeOut();
        if (pMenu->pHelmet)
            pPlayer->EquipObject((TESBoundObject*)((TESForm*)pMenu->pHelmet), 1, 0, 1, false);
        bMenuFadingOut = true;
    }
    TESNPC* pBase = (TESNPC*)pPlayer->GetObjectReference();
    if (iClassCharactergenClass.uValue.u != pPlayer->GetClass()->GetFormID())
    {
        BirthSign* pSign = (BirthSign*)pPlayer->GetBirthSign();
        if (pSign)
        {
            for (BSSimpleList<SpellItem*>* pNode = pSign->GetSpellList(); pNode && pNode->GetItem(); pNode = pNode->m_pkNext)
                pPlayer->RemoveSpell(pNode->m_item);
        }
        pPlayer->MagicTarget::UpdateTarget(0.0f);
        pBase->InitValues(true);
        pPlayer->iSkillAdvanceCount = 0;
        pPlayer->bReadyToLevelUp = false;
        pPlayer->ResetAttributeSkillCount();
        pPlayer->ResetSpecializationUses();
        if (pSign)
        {
            for (BSSimpleList<SpellItem*>* pNode = pSign->GetSpellList(); pNode && pNode->GetItem(); pNode = pNode->m_pkNext)
                pPlayer->AddSpell(pNode->m_item);
        }
        pPlayer->CalculateSkillAdvancementUses();
        Interface::UpdateLevelProgression();
        pPlayer->RestoreHealth(2.0f);
        float fMagicka = pPlayer->GetBaseActorValue(ActorValue::MAGICKA);
        pPlayer->RestoreMagicka(fMagicka, true);
        pPlayer->SetPlayerStartSpells();
        MagicMenu::Create();
        StatsMenu::Create();
    }
    else
    {
        pBase->InitValues(true);
    }
    Interface::UpdateLevelProgression();
    pBase->InitDisposition();
    pPlayer->SetRaceSpells();
    pPlayer->RestoreHealth(2.0f);
    pPlayer->RestoreMagicka(200.0f, true);
    DoNothing();
    pPlayer->SetSelectedSpell(0);
    pPlayer->ComputeSkillAdvancesInChargen();
#ifdef VIBLIVION_OBSE
    OBSEHooks::RaceSelectionComplete();
#endif
    pPlayer->SetFirstPerson(!pMenu->bIsIn3rdPerson);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C3110 XB1.2.1 0x8234A248 PC1.2 0x005C2F90 PC1.1 0x005B4BC0 PC1.0 0x005B4F80 XB1.0 ?.
Tile* RaceSexMenu::GetMenuPane(BSStringT<char> axPaneLabel)
{
    if (!_mbscmp((const unsigned char*)sMain.uValue.str, (const unsigned char*)axPaneLabel.m_data))
        return pMain;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sRace.uValue.str))
        return pSubRace;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sHair.uValue.str))
        return pSubHair;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sFace.uValue.str))
        return pSubFace;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sShape.uValue.str))
        return pSubShape;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sTone.uValue.str))
        return pSubTone;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sGeneralFace.uValue.str))
        return pSubFaceGeneral;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sBrow.uValue.str))
        return pBrow;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sCheeks.uValue.str))
        return pCheeks;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sChin.uValue.str))
        return pChin;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sEyes.uValue.str))
        return pEyes;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sForehead.uValue.str))
        return pForehead;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sJaw.uValue.str))
        return pJaw;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sMouth.uValue.str))
        return pMouth;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sNose.uValue.str))
        return pNose;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sGeneralSkin.uValue.str))
        return pSkinGeneral;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sBeard.uValue.str))
        return pBeard;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sEyesTex.uValue.str))
        return pEyesTexture;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sEyebrows.uValue.str))
        return pEyebrows;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sMouthLips.uValue.str))
        return pMouthLips;
    else if (!_mbscmp((const unsigned char*)axPaneLabel.m_data, (const unsigned char*)sNoseTex.uValue.str))
        return pNoseTexture;
    return 0;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C50A0 XB1.2.1 0x823446B8 PC1.2 0x005C4F20 PC1.1 0x005B6C80 PC1.0 0x005B7040 XB1.0 ?.
bool RaceSexMenu::UpdatePlayerHair(bool abSwapHairType)
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    NiPointer<NiSourceTexture> sptexBase;
    NiPointer<NiTriBasedGeom> spHair;
    NiPointer<NiTriBasedGeom> spNewHair;
    BSStringT<char> fileTRI;
    BSStringT<char> fileEGM;
    BSStringT<char> filename;
    BSStringT<char> fileEGT;
    BSStringT<char> fileFIM;
    if (!pPlayer->GetFaceNodeBiped(0))
        return false;
    if (abSwapHairType)
    {
        BSSimpleList<TESHair*>* phair_list = pnpc->GetFormRace()->GetHairList();
        SInt32 a = -1;
        while (phair_list && a != iHair)
        {
            if (phair_list->GetItem() && ((TESHair*)phair_list->GetItem())->IsPlayable()
                && ((TESHair*)phair_list->GetItem())->CanBeHairForNPC(pnpc))
                ++a;
            if (a != this->iHair)
                phair_list = phair_list->m_pkNext;
        }
        if (phair_list)
        {
            TESHair* phair_item = (TESHair*)phair_list->GetItem();
            if (phair_item)
            {
                GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str))
                    ->Set(Tile::eUser6, phair_item->GetFullName());
                GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str))
                    ->Set(Tile::eUser6, phair_item->GetFullName());
                pnpc->pHair = phair_item;
                CheckHairColorChange();
            }
            else
                return false;
        }
        else
            return false;
    }
    UInt32 isizeArray = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetArrayCount();
    for (UInt32 ichild = 0; ichild < isizeArray; ++ichild)
    {
        NiAVObject* pChild = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetAt(ichild);
        if (strcmp(pChild->GetName(), "FaceGenHair"))
            continue;
        spHair = pChild->IsTriBasedGeom();
        if (!spHair)
            break;
        if (abSwapHairType)
        {
            NiMatrix3 matrot;
            matrot.MakeYRotation(-1.5707964f);
            filename.SPrintF("Meshes\\%s", pnpc->GetHair()->GetModel());
            const char* pPath = filename.m_data;
            BSFaceGenModel* phairModel = BSFaceGenManager::GetFaceGenModel(
                BSFaceGenManager::GetAsEGMFile(fileEGM, pPath), pPath,
                BSFaceGenManager::GetAsTRIFile(fileTRI, pPath), 0, true, true);
            FaceGenData tmpcoord;
            pnpc->GetFaceCoord(tmpcoord);
            if (phairModel)
                phairModel->ApplyCoordinateToNewMesh(&tmpcoord, spNewHair);
            if (spNewHair)
            {
                spNewHair->SetName("FaceGenHair");
                BSFaceGenManager::ApplyHairMorph(spNewHair, pnpc->GetHairLength());
                if (spHair->m_uFlags & 1)
                    spNewHair->m_uFlags |= 1;
                fileEGT.SPrintF("Textures\\%s", pnpc->GetHair()->GetTextureName());
                sptexBase = tes->CreateTextureImage(fileEGT.m_data, false, false);
                if (sptexBase)
                {
                    NiTexturingProperty* ptexprop = new NiTexturingProperty();
                    ptexprop->SetBaseTexture(sptexBase);
                    ptexprop->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                    ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                    if (spNewHair->GetProperty(NiProperty::TEXTURING))
                        spNewHair->RemoveProperty(6);
                    spNewHair->AttachProperty(ptexprop);
                }
                if (!spNewHair->GetProperty(NiProperty::ALPHA))
                    spNewHair->AttachProperty(BSFaceGenManager::GetHairTeethAlphaProperty());
                spNewHair->SetRotate(matrot);
                ((NiNode*)pPlayer->GetFaceNodeBiped(0))->DetachChild(spHair);
                ((NiNode*)pPlayer->GetFaceNodeBiped(0))->AttachChild(spNewHair, true);
                NiAVObject* pobj = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetObjectByName("FaceGenHair");
                if (pobj)
                {
                    BSShaderManager::PrepareObject(pobj, 1, 1, 1);
                    NiProperty* pProp = pobj->GetProperty(NiProperty::SHADE);
                    BSShaderPPLightingProperty* pPPLighting = (pProp && ((BSShaderProperty*)pProp)->GetShaderPropertyType() == 5)
                        ? (BSShaderPPLightingProperty*)pProp : 0;
                    if (pPPLighting)
                    {
                        UInt32 uiColor = pnpc->GetHairColor();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        pPPLighting->pHairTintColor = NiColorA((UInt8)uiColor / 255.0f, (UInt8)(uiColor >> 8) / 255.0f, (UInt8)(uiColor >> 16) / 255.0f, 1.0f);
#else
                        pPPLighting->pHairTintColor = NiColorA((UInt8)uiColor / 255.0, (UInt8)(uiColor >> 8) / 255.0, (UInt8)(uiColor >> 16) / 255.0, 1.0f);
#endif
                    }
                    else
                    {
                        Lighting30ShaderProperty* pLighting30 = (pProp && ((BSShaderProperty*)pProp)->GetShaderPropertyType() == 0xA)
                            ? (Lighting30ShaderProperty*)pProp : 0;
                        if (pLighting30)
                        {
                            UInt32 uiColor = pnpc->GetHairColor();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                            pLighting30->kHairTintColor = NiColorA((UInt8)uiColor / 255.0f, (UInt8)(uiColor >> 8) / 255.0f, (UInt8)(uiColor >> 16) / 255.0f, 1.0f);
#else
                            pLighting30->kHairTintColor = NiColorA((UInt8)uiColor / 255.0, (UInt8)(uiColor >> 8) / 255.0, (UInt8)(uiColor >> 16) / 255.0, 1.0f);
#endif
                        }
                    }
                }
                ((NiNode*)pPlayer->GetFaceNodeBiped(0))->UpdateEffects();
                ((NiNode*)pPlayer->GetFaceNodeBiped(0))->UpdateProperties();
            }
        }
        else
        {
            BSFaceGenManager::ApplyHairMorph(spHair, pnpc->GetHairLength());
            NiProperty* pProp = spHair->GetProperty(NiProperty::SHADE);
            BSShaderPPLightingProperty* pPPLighting = (pProp && ((BSShaderProperty*)pProp)->GetShaderPropertyType() == 5)
                ? (BSShaderPPLightingProperty*)pProp : 0;
            if (pPPLighting)
            {
                UInt32 uiColor = pnpc->GetHairColor();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pPPLighting->pHairTintColor = NiColorA((UInt8)uiColor / 255.0f, (UInt8)(uiColor >> 8) / 255.0f, (UInt8)(uiColor >> 16) / 255.0f, 1.0f);
#else
                pPPLighting->pHairTintColor = NiColorA((UInt8)uiColor / 255.0, (UInt8)(uiColor >> 8) / 255.0, (UInt8)(uiColor >> 16) / 255.0, 1.0f);
#endif
            }
            else
            {
                Lighting30ShaderProperty* pLighting30 = (pProp && ((BSShaderProperty*)pProp)->GetShaderPropertyType() == 0xA)
                    ? (Lighting30ShaderProperty*)pProp : 0;
                if (pLighting30)
                {
                    UInt32 uiColor = pnpc->GetHairColor();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    pLighting30->kHairTintColor = NiColorA((UInt8)uiColor / 255.0f, (UInt8)(uiColor >> 8) / 255.0f, (UInt8)(uiColor >> 16) / 255.0f, 1.0f);
#else
                    pLighting30->kHairTintColor = NiColorA((UInt8)uiColor / 255.0, (UInt8)(uiColor >> 8) / 255.0, (UInt8)(uiColor >> 16) / 255.0, 1.0f);
#endif
                }
            }
        }
        ((NiNode*)pPlayer->GetFaceNodeBiped(0))->Update(0.0f, true);
        break;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005C5C30 XB1.2.1 0x82348FB0 PC1.2 0x005C5AB0 PC1.1 0x005B7950 PC1.0 0x005B7D10 XB1.0 ?.
void RaceSexMenu::ChangeHairColor(bool abChangeName)
{
    float fcolorR = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str))->GetFloat(Tile::eUser0);
    float fcolorG = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str))->GetFloat(Tile::eUser0);
    float fcolorB = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str))->GetFloat(Tile::eUser0);
    UInt32 icolor = ((UInt8)(fcolorB * 255.0f) << 16) | ((UInt8)(fcolorG * 255.0f) << 8) | (UInt8)(fcolorR * 255.0f);
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    if (abChangeName)
    {
        if (!pnpc->GetHair()->IsFixedColor())
            GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, sCustomColor.uValue.str);
        else
            GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, "");
    }
    pnpc->SetHairColor(icolor);
    UpdatePlayerHair(false);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C6AF0 XB1.2.1 0x8234B748 PC1.2 0x005C6970 PC1.1 0x005B87C0 PC1.0 0x005B8B80 XB1.0 ?.
void RaceSexMenu::ResetSliders(Tile* apTile, Tile* apIgnoreTile)
{
    FaceGenData tempcoord;
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pnpc->GetFormRace()->MeanFaceCoord, (FaceGenData*)pnpc->GetOffsetFaceCoord(), &tempcoord, 0, 0.0f);
    for (NiTListItem<Tile*>* xelem = apTile->xChildren.m_pkHead; xelem; xelem = xelem->m_pkNext)
    {
        Tile* pChild = xelem->m_element;
        if (pChild == apIgnoreTile)
            continue;
        float fClampValue;
        if (pMenu->GetFloat(Tile::eUser0) == GetMenuPane(BSStringT<char>(sGeneralFace.uValue.str))->GetFloat(Tile::eID))
            fClampValue = pnpc->GetFormRace()->fClampFaceGeoValue2 > 0.0f ? pnpc->GetFormRace()->fClampFaceGeoValue2 : 3.0f;
        else
            fClampValue = pnpc->GetFormRace()->fClampFaceGeoValue > 0.0f ? pnpc->GetFormRace()->fClampFaceGeoValue : 5.0f;
        if ((SInt32)GetTileBySubID(pChild)->GetFloat(Tile::eUser8) == 0)
        {
            Tile* pSliderTile = GetTileBySubID(pChild);
            Tile* pTile = GetTileBySubID(pChild);
            float fRaw = BSFaceGenManager::GetFaceCoordValue(&tempcoord, (FanTypeE)((SInt32)pTile->GetFloat(Tile::eUser8)), FANSYMM_SYMM, (UInt32)(pSliderTile->GetFloat(Tile::eUser7) - 1.0f));
            float fMin = -fClampValue;
            pChild->Set(Tile::eUser3, -2147483648.0f);
            pChild->Set(Tile::eUser3, FLerp(0.0f, 1.0f, fMin, fClampValue, fRaw));
        }
        else
        {
            Tile* pSliderTile = GetTileBySubID(pChild);
            Tile* pTile = GetTileBySubID(pChild);
            float fRaw = BSFaceGenManager::GetFaceCoordValue(&tempcoord, (FanTypeE)((SInt32)pTile->GetFloat(Tile::eUser8)), FANSYMM_SYMM, (UInt32)(pSliderTile->GetFloat(Tile::eUser7) - 1.0f));
            pChild->Set(Tile::eUser3, -2147483648.0f);
            pChild->Set(Tile::eUser3, FLerp(0.0f, 1.0f, -10.0f, 10.0f, fRaw));
        }
        pChild->Set(Tile::eUser3, 0.0f);
        pChild->Set(Tile::eUser10, pChild->GetFloat(Tile::eUser0));
    }
}

// GLOBAL PC1.2.1 0x00B38FA0 XB1.2.1 ? PC1.2 0x00B38FA0 PC1.1 0x00AF7C58 PC1.0 0x00ADEC98 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sComplexion;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C9CD0 XB1.2.1 0x8234CD20 PC1.2 0x005C9B50 PC1.1 0x005B8CB0 PC1.0 0x005B9070 XB1.0 ?.
void RaceSexMenu::Randomize()
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (!ptile)
        return;
    RaceSexMenu* pme = dynamic_cast<RaceSexMenu*>(ptile->GetMenu());
    if (!pme)
        return;
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    pnpc->RandomizeFaceCoord(false, false, false);
    pme->ReCreatePlayerHead();
    FaceGenData tmpcoord;
    pnpc->GetFaceCoord(tmpcoord);
    float fOldAge = BSFaceGenManager::GetFaceCoordAttribute(&tmpcoord, FANATT_AGE, FANTYPE_GEO);
    float fMin = 0.0f;
    float fMax = 1.0f;
    double fScale = fMax - fMin;
    pme->fAge = fMin + fScale * ((fOldAge - 15.0f) / 50.0f);
    Tile* pAge = pme->GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sAge.uValue.str));
    float fValue = pme->fAge;
    pAge->Set(Tile::eUser3, -2147483648.0f);
    pAge->Set(Tile::eUser3, fValue);
    pAge->Set(Tile::eUser3, 0.0f);
    float fOldComp = BSFaceGenManager::GetFaceCoordAttribute(&tmpcoord, FANATT_GENDER, FANTYPE_GEO) - pnpc->GetSexFaceOffset();
    pme->fComp = (fOldComp - -2.0f) * 0.25f * fScale + 0.0f;
    Tile* pComplexion = pme->GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sComplexion.uValue.str));
    float fCompValue = pme->fComp;
    pComplexion->Set(Tile::eUser3, -2147483648.0f);
    pComplexion->Set(Tile::eUser3, fCompValue);
    pComplexion->Set(Tile::eUser3, 0.0f);
}

// GLOBAL PC1.2.1 0x00B38B78 XB1.2.1 ? PC1.2 0x00B38B78 PC1.1 0x00AF7B24 PC1.0 0x00ADECD8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoRace;
// GLOBAL PC1.2.1 0x00B38FB0 XB1.2.1 ? PC1.2 0x00B38FB0 PC1.1 0x00AF7688 PC1.0 0x00ADF5D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sRaceDescription;
// GLOBAL PC1.2.1 0x00B38B68 XB1.2.1 ? PC1.2 0x00B38B68 PC1.1 0x00AF8914 PC1.0 0x00ADF2B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNPCModelBeast;
// GLOBAL PC1.2.1 0x00B38B70 XB1.2.1 ? PC1.2 0x00B38B70 PC1.1 0x00AF7698 PC1.0 0x00ADF8F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNPCModel;
// Camera node of the player's 3D.

// Applies the race selected in the race list to the player: its name, description and spells, and reloads the
// player's 3D when the race changes whether it has a tail.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005CDA30 XB1.2.1 0x82348640 PC1.2 0x005CD8B0 PC1.1 0x005BAB00 PC1.0 0x005BAEC0 XB1.0 ?.
void RaceSexMenu::ChangeRace()
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    SInt32 irace = (SInt32)GetMenuPaneItem(BSStringT<char>(sRace.uValue.str),
        BSStringT<char>(sRace.uValue.str))->GetFloat(Tile::eUser0);
    BSSimpleList<TESRace*>* prace_list = (BSSimpleList<TESRace*>*)pDataHandler->GetRaceList();
    SInt32 a = -1;
    bool bbeastPrev = false;
    bool bbeastNow = false;
    while (prace_list && a != irace)
    {
        if (prace_list && prace_list->GetItem() && prace_list->m_item->GetPlayable())
            a++;
        if (a != irace)
            prace_list = prace_list->m_pkNext;
    }
    if (prace_list)
    {
        TESRace* prace_item = prace_list->m_item;
        if (prace_item)
        {
            bbeastPrev = pnpc->GetFormRace()->GetTailModel(SEX_MALE) != 0;
            GetMenuPaneItem(BSStringT<char>(sMain.uValue.str),
                BSStringT<char>(sRace.uValue.str))->Set(Tile::eUser6, prace_item->GetFullName());
            GetMenuPaneItem(BSStringT<char>(sRace.uValue.str),
                BSStringT<char>(sRace.uValue.str))->Set(Tile::eUser6, prace_item->GetFullName());
            pPlayer->RemoveRaceSpells();
#if OBLIVION_VERSION < OBLIVION_1_1_425
            pPlayer->DispelAllSpells();
#else
            pPlayer->DispelAllSpells(false);
#endif
            pPlayer->DispelPermanentMagic();
            pnpc->SetFormRace(prace_item);
            TESDescription* pDescription = prace_item;
            if (pDescription->GetDescription(0, DESC_ID))
                GetMenuPaneItem(BSStringT<char>(sRace.uValue.str),
                    BSStringT<char>(sRaceDescription.uValue.str))->Set(Tile::eUser6,
                    pDescription->GetDescription(0, DESC_ID));
            bbeastNow = pnpc->GetFormRace()->GetTailModel(SEX_MALE) != 0;
            pPlayer->GetCurrentAIProcess()->LoadDynamicIdle(pPlayer);
        }
        else
        {
            GetMenuPaneItem(BSStringT<char>(sRace.uValue.str),
                BSStringT<char>(sRaceDescription.uValue.str))->Set(Tile::eUser6, sNoRace.uValue.str);
        }
    }
    else
    {
        GetMenuPaneItem(BSStringT<char>(sRace.uValue.str),
            BSStringT<char>(sRace.uValue.str))->Set(Tile::eUser6, sNoRace.uValue.str);
        GetMenuPaneItem(BSStringT<char>(sRace.uValue.str),
            BSStringT<char>(sRaceDescription.uValue.str))->Set(Tile::eUser6, " ");
    }
    ChangeEyes(false);
    SetDefaultHair();
    UpdatePlayerHead(true);
    if (bbeastNow != bbeastPrev)
    {
        NiNode* pparent = pPlayer->m_spData3D->GetParent();
        pPlayer->TESObjectREFR::Set3D(0);
        if (bbeastNow)
            pnpc->SetModel(sNPCModelBeast.uValue.str);
        else
            pnpc->SetModel(sNPCModel.uValue.str);
        bBipedAnimUpdateSkins = true;
        NiNode* p3d = (NiNode*)pPlayer->MobileObject::Load3D();
        pparent->AttachChild(p3d, true);
        bBipedAnimUpdateSkins = false;
        p3d->SetName("Player");
        p3rdPersonCamera = p3d->GetObjectByName("Camera01");
        pPlayer->InitHavok();
        UpdatePlayerBody();
        pPlayer->GetCurrentAIProcess()->LoadDynamicIdle(pPlayer);
    }
    else
        UpdatePlayerBody();
    UpdateLimits(0);
}
#define RACESEX_ITEM(pane, item) GetMenuPaneItem(BSStringT<char>(pane.uValue.str), BSStringT<char>(item.uValue.str))

// Applies the menu sliders that changed since the last call: hair color, length and prefab color, race, sex,
// the two face sliders, and the two lists.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x005CDEF0 XB1.2.1 0x823499F0 PC1.2 0x005CDD70 PC1.1 0x005BEB00 PC1.0 0x005BEEC0 XB1.0 ?.
void RaceSexMenu::SliderRelease()
{
    TESNPC* pNPC = (TESNPC*)pPlayer->GetObjectReference();
    float fRed = RACESEX_ITEM(sHair, sRed)->GetFloat(Tile::eUser0);
    float fGreen = RACESEX_ITEM(sHair, sGreen)->GetFloat(Tile::eUser0);
    float fBlue = RACESEX_ITEM(sHair, sBlue)->GetFloat(Tile::eUser0);
    UInt32 uiColor = ((((UInt8)(SInt32)(fBlue * 255.0f) << 8) | (UInt8)(SInt32)(fGreen * 255.0f)) << 8)
        | (UInt8)(SInt32)(fRed * 255.0f);
    if (uiColor != pNPC->GetHairColor())
        ChangeHairColor(true);
    if (RACESEX_ITEM(sHair, sLength)->GetFloat(Tile::eUser0) != pNPC->GetHairLength())
        ChangeHairLength();
    if (RACESEX_ITEM(sHair, sColor)->GetFloat(Tile::eUser0) != (float)iColorLast)
    {
        ChangePrefabHairColor();
        this->iColorLast = (SInt32)RACESEX_ITEM(sHair, sColor)->GetFloat(Tile::eUser0);
    }
    SInt32 iRace = (SInt32)RACESEX_ITEM(sRace, sRace)->GetFloat(Tile::eUser0);
    if (iRace != this->iRace)
    {
        ChangeRace();
        this->iRace = iRace;
    }
    SInt32 iSex = (SInt32)RACESEX_ITEM(sRace, sGender)->GetFloat(Tile::eUser0);
    if (iSex != bGender)
    {
        ToggleGender();
        bGender = iSex > 0;
    }
    float fX = RACESEX_ITEM(sMain, sAge)->GetFloat(Tile::eUser0);
    float fY = RACESEX_ITEM(sMain, sComplexion)->GetFloat(Tile::eUser0);
    if (fX != fAge || fY != fComp)
    {
        this->fAge = fX;
        this->fComp = fY;
        UpdatePlayerHair(false);
        UpdatePlayerHead(true);
        UpdatePlayerBody();
    }
    SInt32 iValue = (SInt32)RACESEX_ITEM(sMain, sEyes)->GetFloat(Tile::eUser0);
    if (iValue != iEyes)
    {
        this->iEyes = iValue;
        ChangeEyes(true);
    }
    iValue = (SInt32)RACESEX_ITEM(sHair, sStyle)->GetFloat(Tile::eUser0);
    if (iValue != iHair)
    {
        this->iHair = iValue;
        ChangeHairStyle();
    }
    SliderChecker();
}
#undef RACESEX_ITEM
// Maps a value from one range onto another.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float MapRange(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax)
{
    return afOutMin + (afOutMax - afOutMin) * ((afValue - afInMin) / (afInMax - afInMin));
}


// Writes a FaceGen slider: maps the drag tile's position to the slider range, stores it in the player's face
// coordinates, re-morphs the FaceGen meshes of both face nodes for the morph group, and records the value.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x005C6390 XB1.2.1 0x8234A748 PC1.2 0x005C6210 PC1.1 0x005B8130 PC1.0 0x005B84F0 XB1.0 ?.
void RaceSexMenu::OnFaceSliderChange(SInt32 apChangedSlider)
{
    FaceGenData kData;
    FaceGenData kResult;
    TESNPC* pNPC = (TESNPC*)pPlayer->GetObjectReference();
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pNPC->GetFormRace()->MeanFaceCoord, (FaceGenData*)pNPC->GetOffsetFaceCoord(), &kData, 0, 0.0f);
    float fRange;
    if (pMenu->GetFloat(Tile::eUser0) == GetMenuPane(BSStringT<char>(sGeneralFace.uValue.str))->GetFloat(Tile::eID))
        fRange = pNPC->GetFormRace()->fClampFaceGeoValue2 > 0.0f ? pNPC->GetFormRace()->fClampFaceGeoValue2 : 3.0f;
    else
        fRange = pNPC->GetFormRace()->fClampFaceGeoValue > 0.0f ? pNPC->GetFormRace()->fClampFaceGeoValue : 5.0f;
    float fValue;
    if ((SInt32)pMenuItems[apChangedSlider]->GetFloat(Tile::eUser8) == 0)
    {
        float fRaw = pMenuItems[apChangedSlider]->GetFloat(Tile::eUser0);
        fValue = MapRange(fRaw, 0.0f, 1.0f, -fRange, fRange);
    }
    else
    {
        float fRaw = pMenuItems[apChangedSlider]->GetFloat(Tile::eUser0);
        fValue = MapRange(fRaw, 0.0f, 1.0f, -10.0f, 10.0f);
    }
    Tile* pTile = pMenuItems[apChangedSlider];
    BSFaceGenManager::SetFaceCoordValue(&kData, (FanTypeE)((SInt32)pTile->GetFloat(Tile::eUser8)), FANSYMM_SYMM, (UInt32)(pTile->GetFloat(Tile::eUser7) - 1.0f), fValue);
    FaceGenData kParams;
    pNPC->GetFaceCoord(kParams);
    BSFaceGenManager::OffsetFaceGenCoord(&kParams, &kData, &kResult);
    BSFaceGenManager::MergeFaceGenCoord(&kResult, (FaceGenData*)pNPC->GetOffsetFaceCoord(), (FaceGenData*)pNPC->GetOffsetFaceCoord(), 0, 0.0f);
    if (pMenuItems[apChangedSlider]->GetFloat(Tile::eUser8) == 0.0f)
    {
        NiNode* pFace = (NiNode*)pPlayer->GetFaceNodeBiped(0);
        if (pFace)
        {
            for (SInt32 iPass = 2; iPass; --iPass)
            {
                UInt32 uiCount = pFace->GetArrayCount();
                for (UInt32 i = 0; i < uiCount; ++i)
                {
                    NiAVObject* pChild = pFace->GetAt(i);
                    NiTriBasedGeom* pGeom;
                    if (!pChild || (pGeom = pChild->IsTriBasedGeom()) == 0)
                        continue;
                    if (!strcmp(pGeom->GetName(), "FaceGenHair"))
                        BSFaceGenManager::ApplyHairMorph(pGeom, pNPC->GetHairLength());
                    BSFaceGenModelExtraData* pExtra = BSFaceGenManager::GetFaceGenModelExtraData(pGeom);
                    if (pExtra && pExtra->GetModel())
                    {
                        pExtra->GetModel()->ApplyCoordinateToExistingMesh(&kResult, pGeom, 1.0f, 0);
                        if (!strcmp(pGeom->GetName(), "FaceGenHair"))
                            BSFaceGenManager::ApplyHairMorph(pGeom, pNPC->GetHairLength());
                    }
                }
                pFace = (NiNode*)pPlayer->GetFaceNodeSkinned(0);
            }
        }
    }
    pTile = pMenuItems[apChangedSlider];
    pTile->Set(Tile::eUser10, pTile->GetFloat(Tile::eUser0));
}


// Applies the eye color picked on the slider to the player: the playable race eye at the slider index (else the
// race's first eye) is shown on the menu and given to the player, and its texture is put on both eye meshes.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005C3E10 XB1.2.1 0x82345690 PC1.2 0x005C3C90 PC1.1 0x005B5600 PC1.0 0x005B59C0 XB1.0 ?.
bool RaceSexMenu::UpdatePlayerEyes()
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    NiPointer<NiTriBasedGeom> spLeftEye;
    NiPointer<NiTriBasedGeom> spRightEye;
    if (pPlayer->GetFaceNodeBiped(0))
    {
        BSSimpleList<TESEyes*>* peyes_list = &pnpc->GetFormRace()->EyeList;
        SInt32 a = -1;
        TESEyes* peye_item;
        for (; peyes_list; )
        {
            if (a == (SInt32)iEyes)
                break;
            if (peyes_list && peyes_list->m_item && ((TESEyes*)peyes_list->m_item)->IsPlayable())
                ++a;
            if (a != (SInt32)this->iEyes)
                peyes_list = peyes_list->m_pkNext;
        }
        if (peyes_list)
        {
            peye_item = (TESEyes*)peyes_list->m_item;
            if (!peye_item)
                return false;
            GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))
                ->Set(Tile::eUser6, peye_item->GetFullName());
            pnpc->SetEyeColor(peye_item);
        }
        else
        {
            peye_item = (TESEyes*)pnpc->GetFormRace()->EyeList.m_item;
            if (!peye_item)
                return false;
            GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))
                ->Set(Tile::eUser6, peye_item->GetFullName());
            pnpc->SetEyeColor(peye_item);
        }
        UInt32 isizeArray = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetArrayCount();
        for (UInt32 ichild = 0; ichild < isizeArray; ichild++)
        {
            NiAVObject* pChild = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetAt(ichild);
            if (!strcmp(pChild->GetName(), "FaceGenEyeLeft"))
                spLeftEye = pChild->IsTriBasedGeom();
            if (!strcmp(pChild->GetName(), "FaceGenEyeRight"))
                spRightEye = pChild->IsTriBasedGeom();
        }
        if (spLeftEye && spRightEye)
        {
            BSStringT<char> filename;
            if (pnpc->GetEyeColor())
                filename.SPrintF("Textures\\%s", pnpc->GetEyeColor()->GetTextureName());
            else
                filename.SPrintF("Textures\\Characters\\Eyes\\EyeDefault.dds");
            NiPointer<NiSourceTexture> sptexBase = tes->CreateTextureImage(filename.m_data, false, false);
            if (sptexBase)
            {
                NiTexturingProperty* ptexprop = new NiTexturingProperty;
                ptexprop->SetBaseTexture(sptexBase);
                ptexprop->SetBaseClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
                ptexprop->SetBaseFilterMode(NiTexturingProperty::FILTER_TRILERP);
                if (spLeftEye->GetProperty(NiProperty::TEXTURING))
                    spLeftEye->RemoveProperty(6);
                spLeftEye->AttachProperty(ptexprop);
                if (spRightEye->GetProperty(NiProperty::TEXTURING))
                    spRightEye->RemoveProperty(6);
                spRightEye->AttachProperty(ptexprop);
            }
        }
        NiAVObject* pobj = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetObjectByName("FaceGenEyeLeft");
        if (pobj)
            BSShaderManager::PrepareObject(pobj, 1, 1, 1);
        pobj = ((NiNode*)pPlayer->GetFaceNodeBiped(0))->GetObjectByName("FaceGenEyeRight");
        if (pobj)
            BSShaderManager::PrepareObject(pobj, 1, 1, 1);
        return true;
    }
    return false;
}

// GLOBAL PC1.2.1 0x00B14500 XB1.2.1 0x82A66AF6 PC1.2 0x00B14500 PC1.1 0x00AD4F30 PC1.0 0x00ABF940 XB1.0 ?. Name src: OR PDB
bool RaceSexMenu::bFirstDisplay = true;

// Refreshes every race/sex menu control from the player: the eye, race, hair and sex lists with their names and
// toggles, the hair colour and length sliders, and the age and gender sliders from the face data. Returns true.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005C7BA0 XB1.2.1 0x82345D20 PC1.2 0x005C7A20 PC1.1 0x005B8F50 PC1.0 0x005B9310 XB1.0 ?.
bool RaceSexMenu::UpdateLimits(bool abOnCreate)
{
    TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
    Tile* pTile;
    BSSimpleList<TESEyes*>* peyes_list = &pnpc->GetFormRace()->EyeList;
    TESEyes* pEyes;
    SInt32 a = 0;
    this->iEyes = 0;
    if (peyes_list && !peyes_list->IsEmpty())
    {
        if (peyes_list->ItemsInList() == 1)
        {
            Tile* pEyesTile = GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str));
            pEyesTile->Set(Tile::eUser13, 1.0f);
        }
        else
        {
            Tile* pEyesTile = GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str));
            pEyesTile->Set(Tile::eUser13, 2.0f);
        }
        do
        {
            TESEyes* peye_item = (TESEyes*)peyes_list->m_item;
            pEyes = peye_item;
            if (pEyes)
            {
                if (!pnpc->GetEyeColor() && pEyes->IsPlayable() && !a)
                {
                    GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))
                        ->Set(Tile::eUser6, pEyes->GetFullName());
                    this->iEyes = 0;
                }
                else if (pnpc->GetEyeColor() == pEyes)
                {
                    GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))
                        ->Set(Tile::eUser6, pEyes->GetFullName());
                    this->iEyes = a;
                }
                if (pEyes->IsPlayable())
                    a++;
            }
            peyes_list = peyes_list->m_pkNext;
        } while (peyes_list);
    }
    else
    {
        BSSimpleList<TESEyes*>* prace_list = (BSSimpleList<TESEyes*>*)pDataHandler->GetEyesList();
        while (prace_list)
        {
            TESEyes* pDefault = prace_list->m_item;
            if (pDefault
                && !_stricmp(pDefault->GetTextureName(), "Characters\\Eyes\\EyeDefault.dds"))
            {
                GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))
                    ->Set(Tile::eUser6, pDefault->GetFullName());
                break;
            }
            prace_list = prace_list->m_pkNext;
        }
    }
    pTile = GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str));
    pTile->Set(Tile::eUser4, 0.0f);
    pTile = GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str));
    pTile->Set(Tile::eUser5, (float)(a - 1));
    if ((double)(SInt32)this->iEyes != GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str))->GetFloat(Tile::eUser0))
        SetToggleValue(GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sEyes.uValue.str)), (float)(SInt32)this->iEyes);

    BSSimpleList<TESRace*>* prace_list = (BSSimpleList<TESRace*>*)pDataHandler->GetRaceList();
    a = 0;
    while (prace_list)
    {
        TESRace* prace_item = prace_list->m_item;
        if (prace_item)
        {
            if (pnpc->GetFormRace() == prace_item)
            {
                GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sRace.uValue.str))
                    ->Set(Tile::eUser6, prace_item->GetFullName());
                GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRace.uValue.str))
                    ->Set(Tile::eUser6, prace_item->GetFullName());
                iRace = a;
                TESDescription* pDescription = prace_item;
                if (pDescription->GetDescription(0, DESC_ID))
                {
                    GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRaceDescription.uValue.str))
                        ->Set(Tile::eUser6, pDescription->GetDescription(0, DESC_ID));
                }
                else
                {
                    GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRaceDescription.uValue.str))
                        ->Set(Tile::eUser6, " ");
                }
            }
            if (prace_item->GetPlayable())
                a++;
        }
        prace_list = prace_list->m_pkNext;
    }
    pTile = GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRace.uValue.str));
    pTile->Set(Tile::eUser4, 0.0f);
    pTile = GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRace.uValue.str));
    pTile->Set(Tile::eUser5, (float)(a - 1));
    if ((double)(SInt32)this->iRace != GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRace.uValue.str))->GetFloat(Tile::eUser0))
        SetToggleValue(GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sRace.uValue.str)), (float)(SInt32)this->iRace);

    BSSimpleList<TESHair*>* phair_list = pnpc->GetFormRace()->GetHairList();
    a = 0;
    if (phair_list && !phair_list->IsEmpty())
    {
        while (phair_list)
        {
            TESHair* phair_item = (TESHair*)phair_list->m_item;
            if (phair_item)
            {
                if (!pnpc->GetHair() && phair_item->IsPlayable() && phair_item->CanBeHairForNPC(pnpc) && !a)
                {
                    GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str))
                        ->Set(Tile::eUser6, phair_item->GetFullName());
                    GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str))
                        ->Set(Tile::eUser6, phair_item->GetFullName());
                    iHair = 0;
                }
                else if (pnpc->GetHair() == phair_item)
                {
                    GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str))
                        ->Set(Tile::eUser6, phair_item->GetFullName());
                    GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str))
                        ->Set(Tile::eUser6, phair_item->GetFullName());
                    this->iHair = a;
                }
                if (phair_item->IsPlayable() && phair_item->CanBeHairForNPC(pnpc))
                    a++;
            }
            phair_list = phair_list->m_pkNext;
        }
    }
    else
        GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sHair.uValue.str))
            ->Set(Tile::eUser6, sBald.uValue.str);
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str));
    pTile->Set(Tile::eUser4, 0.0f);
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str));
    pTile->Set(Tile::eUser5, (float)(a - 1));
    if ((double)(SInt32)this->iHair != GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str))->GetFloat(Tile::eUser0))
        SetToggleValue(GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sStyle.uValue.str)), (float)(SInt32)this->iHair);

    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str));

    pTile->Set(Tile::eUser4, 0.0f);
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str));
    pTile->Set(Tile::eUser5, 15.0f);
    iColorLast = (SInt32)GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->GetFloat(Tile::eUser0);
    iHairColor = pnpc->GetHairColor();
    if (!abOnCreate || RaceSexMenu::bFirstDisplay)
        ChangePrefabHairColor();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fColor = aucHairColor[0] / 255.0f;
#else
    float fColor = aucHairColor[0] / 255.0;
#endif
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str));
    SetSliderValue(pTile, fColor);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    fColor = aucHairColor[1] / 255.0f;
#else
    fColor = aucHairColor[1] / 255.0;
#endif
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str));
    SetSliderValue(pTile, fColor);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    fColor = aucHairColor[2] / 255.0f;
#else
    fColor = aucHairColor[2] / 255.0;
#endif
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str));
    SetSliderValue(pTile, fColor);
    float fLength = pnpc->GetHairLength();
    fHairLength = fLength;
    pTile = GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sLength.uValue.str));
    SetSliderValue(pTile, fHairLength);

    bGender = pnpc->GetSex() == SEX_FEMALE;
    GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str))
        ->Set(Tile::eUser6, pnpc->GetSex() == SEX_MALE ? sMale.uValue.str : sFemale.uValue.str);
    pTile = GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str));
    pTile->Set(Tile::eUser4, 0.0f);
    pTile = GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str));
    pTile->Set(Tile::eUser5, 1.0f);
    if (bGender != (GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str))->GetFloat(Tile::eUser0) == 2.0f))
        SetToggleValue(GetMenuPaneItem(BSStringT<char>(sRace.uValue.str), BSStringT<char>(sGender.uValue.str)), (float)bGender);

    FaceGenData tmpcoord;
    BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pnpc->GetFormRace()->GetMeanFaceCoord(), (FaceGenData*)pnpc->GetOffsetFaceCoord(), &tmpcoord, 0, 0.0f);
    float fOldAge = BSFaceGenManager::GetFaceCoordAttribute(&tmpcoord, FANATT_AGE, FANTYPE_GEO);
    this->fAge = FLerp(0.0f, 1.0f, 15.0f, 65.0f, fOldAge);
    pTile = GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sAge.uValue.str));
    SetSliderValue(pTile, this->fAge);
    float fSexFaceOffset = pnpc->GetSex() == SEX_MALE ? -2.0f : 2.0f;
    float dOldComp = BSFaceGenManager::GetFaceCoordAttribute(&tmpcoord, FANATT_GENDER, FANTYPE_GEO) - fSexFaceOffset;
    fComp = FLerp(0.0f, 1.0f, -2.0f, 2.0f, dOldComp);
    pTile = GetMenuPaneItem(BSStringT<char>(sMain.uValue.str), BSStringT<char>(sComplexion.uValue.str));
    SetSliderValue(pTile, this->fComp);
    return true;
}

extern SettingT<GameSettingCollection> sAge;
extern SettingT<GameSettingCollection> sBeard;
extern SettingT<GameSettingCollection> sBeardcheeks;
extern SettingT<GameSettingCollection> sBeardcircle;
extern SettingT<GameSettingCollection> sBeardflushed;
extern SettingT<GameSettingCollection> sBeardgoatee;
extern SettingT<GameSettingCollection> sBeardlight;
extern SettingT<GameSettingCollection> sBeardmoustache;
extern SettingT<GameSettingCollection> sBlue;
extern SettingT<GameSettingCollection> sBrow;
extern SettingT<GameSettingCollection> sBrowRidge;
extern SettingT<GameSettingCollection> sBrowRidgeInner;
extern SettingT<GameSettingCollection> sBrowRidgeOuter;
extern SettingT<GameSettingCollection> sCheekblush;
extern SettingT<GameSettingCollection> sCheekboneslow;
extern SettingT<GameSettingCollection> sCheekbonesshallow;
extern SettingT<GameSettingCollection> sCheekbonesthin;
extern SettingT<GameSettingCollection> sCheeks;
extern SettingT<GameSettingCollection> sCheeksconcave;
extern SettingT<GameSettingCollection> sCheeksround;
extern SettingT<GameSettingCollection> sChin;
extern SettingT<GameSettingCollection> sChinforward;
extern SettingT<GameSettingCollection> sChinpronounced;
extern SettingT<GameSettingCollection> sChinretracted;
extern SettingT<GameSettingCollection> sChinshallow;
extern SettingT<GameSettingCollection> sChinsmall;
extern SettingT<GameSettingCollection> sChintall;
extern SettingT<GameSettingCollection> sChinwide;
extern SettingT<GameSettingCollection> sColor;
extern SettingT<GameSettingCollection> sComplexion;
extern SettingT<GameSettingCollection> sEnterName;
extern SettingT<GameSettingCollection> sEyebrows;
extern SettingT<GameSettingCollection> sEyebrowsdark;
extern SettingT<GameSettingCollection> sEyebrowslow;
extern SettingT<GameSettingCollection> sEyebrowslower;
extern SettingT<GameSettingCollection> sEyebrowsouter;
extern SettingT<GameSettingCollection> sEyebrowsthick;
extern SettingT<GameSettingCollection> sEyebrowsuppert;
extern SettingT<GameSettingCollection> sEyebrowsvery;
extern SettingT<GameSettingCollection> sEyelidslight;
extern SettingT<GameSettingCollection> sEyelidspale;
extern SettingT<GameSettingCollection> sEyeliner;
extern SettingT<GameSettingCollection> sEyes;
extern SettingT<GameSettingCollection> sEyesTex;
extern SettingT<GameSettingCollection> sEyesdown;
extern SettingT<GameSettingCollection> sEyeshadow;
extern SettingT<GameSettingCollection> sEyesocketsbruised;
extern SettingT<GameSettingCollection> sEyesocketsdark;
extern SettingT<GameSettingCollection> sEyessmall;
extern SettingT<GameSettingCollection> sEyestilt;
extern SettingT<GameSettingCollection> sEyestogether;
extern SettingT<GameSettingCollection> sFace;
extern SettingT<GameSettingCollection> sFacebrow;
extern SettingT<GameSettingCollection> sFaceforehead;
extern SettingT<GameSettingCollection> sFaceheavy;
extern SettingT<GameSettingCollection> sFaceround;
extern SettingT<GameSettingCollection> sFacethin;
extern SettingT<GameSettingCollection> sForehead;
extern SettingT<GameSettingCollection> sForeheadsmall;
extern SettingT<GameSettingCollection> sForeheadtall;
extern SettingT<GameSettingCollection> sForeheadtilt;
extern SettingT<GameSettingCollection> sGender;
extern SettingT<GameSettingCollection> sGeneralFace;
extern SettingT<GameSettingCollection> sGeneralSkin;
extern SettingT<GameSettingCollection> sGreen;
extern SettingT<GameSettingCollection> sHair;
extern SettingT<GameSettingCollection> sJaw;
extern SettingT<GameSettingCollection> sJawNeck;
extern SettingT<GameSettingCollection> sJawline;
extern SettingT<GameSettingCollection> sJawretracted;
extern SettingT<GameSettingCollection> sJawwide;
extern SettingT<GameSettingCollection> sLength;
extern SettingT<GameSettingCollection> sLips;
extern SettingT<GameSettingCollection> sLipsflushed;
extern SettingT<GameSettingCollection> sLipstickdarkblue;
extern SettingT<GameSettingCollection> sLipstickdarkred;
extern SettingT<GameSettingCollection> sMain;
extern SettingT<GameSettingCollection> sMouth;
extern SettingT<GameSettingCollection> sMouthChin;
extern SettingT<GameSettingCollection> sMouthLips;
extern SettingT<GameSettingCollection> sMouthdrawn;
extern SettingT<GameSettingCollection> sMouthhappy;
extern SettingT<GameSettingCollection> sMouthhigh;
extern SettingT<GameSettingCollection> sMouthlipsdeflated;
extern SettingT<GameSettingCollection> sMouthlipslarge;
extern SettingT<GameSettingCollection> sMouthlipspuckered;
extern SettingT<GameSettingCollection> sMouthprotruding;
extern SettingT<GameSettingCollection> sMouthtilt;
extern SettingT<GameSettingCollection> sMouthunderbite;
extern SettingT<GameSettingCollection> sNares;
extern SettingT<GameSettingCollection> sNasolabiallines;
extern SettingT<GameSettingCollection> sNose;
extern SettingT<GameSettingCollection> sNoseTex;
extern SettingT<GameSettingCollection> sNosebridgeshallow;
extern SettingT<GameSettingCollection> sNosebridgeshort;
extern SettingT<GameSettingCollection> sNosedown;
extern SettingT<GameSettingCollection> sNoseflat;
extern SettingT<GameSettingCollection> sNosenostrilssmall;
extern SettingT<GameSettingCollection> sNosenostrilswide;
extern SettingT<GameSettingCollection> sNosenostriltilt;
extern SettingT<GameSettingCollection> sNoseregion;
extern SettingT<GameSettingCollection> sNoseselliondown;
extern SettingT<GameSettingCollection> sNosesellionlower;
extern SettingT<GameSettingCollection> sNosesellionshallow;
extern SettingT<GameSettingCollection> sNosesellionthin;
extern SettingT<GameSettingCollection> sNoseshort;
extern SettingT<GameSettingCollection> sNosetilt;
extern SettingT<GameSettingCollection> sRace;
extern SettingT<GameSettingCollection> sRaceDescription;
extern SettingT<GameSettingCollection> sRandom;
extern SettingT<GameSettingCollection> sRed;
extern SettingT<GameSettingCollection> sReset;
extern SettingT<GameSettingCollection> sShape;
extern SettingT<GameSettingCollection> sSkin;
extern SettingT<GameSettingCollection> sSkinflushed;
extern SettingT<GameSettingCollection> sSkinshade;
extern SettingT<GameSettingCollection> sSkintintorange;
extern SettingT<GameSettingCollection> sSkintintpurple;
extern SettingT<GameSettingCollection> sStyle;
extern SettingT<GameSettingCollection> sTone;
extern SettingT<GameSettingCollection> sHairColor0;
extern SettingT<GameSettingCollection> sHairColor1;
extern SettingT<GameSettingCollection> sHairColor2;
extern SettingT<GameSettingCollection> sHairColor3;
extern SettingT<GameSettingCollection> sHairColor4;
extern SettingT<GameSettingCollection> sHairColor5;
extern SettingT<GameSettingCollection> sHairColor6;
extern SettingT<GameSettingCollection> sHairColor7;
extern SettingT<GameSettingCollection> sHairColor8;
extern SettingT<GameSettingCollection> sHairColor9;
extern SettingT<GameSettingCollection> sHairColor10;
extern SettingT<GameSettingCollection> sHairColor11;
extern SettingT<GameSettingCollection> sHairColor12;
extern SettingT<GameSettingCollection> sHairColor13;
extern SettingT<GameSettingCollection> sHairColor14;
extern SettingT<GameSettingCollection> sHairColor15;
extern SettingT<GameSettingCollection> iHairColor00;
extern SettingT<GameSettingCollection> iHairColor01;
extern SettingT<GameSettingCollection> iHairColor02;
extern SettingT<GameSettingCollection> iHairColor03;
extern SettingT<GameSettingCollection> iHairColor04;
extern SettingT<GameSettingCollection> iHairColor05;
extern SettingT<GameSettingCollection> iHairColor06;
extern SettingT<GameSettingCollection> iHairColor07;
extern SettingT<GameSettingCollection> iHairColor08;
extern SettingT<GameSettingCollection> iHairColor09;
extern SettingT<GameSettingCollection> iHairColor10;
extern SettingT<GameSettingCollection> iHairColor11;
extern SettingT<GameSettingCollection> iHairColor12;
extern SettingT<GameSettingCollection> iHairColor13;
extern SettingT<GameSettingCollection> iHairColor14;
extern SettingT<GameSettingCollection> iHairColor15;

#include "TESShared/BSTimer.h"
// Name the player had when the menu was last opened.
// GLOBAL PC1.2.1 0x00B3B4D0 XB1.2.1 ? PC1.2 0x00B3B4D0 PC1.1 0x00AFC990 PC1.0 0x00AE3390 XB1.0 ?. Name src: inferred
char g_acLastPlayerName[MAX_PATH];

// Opens the race/sex menu: loads its tiles, takes off the worn hood, builds the panes with their toggles and
// sliders, shows the player name and hair colour and moves the camera to the face. Returns the existing menu tile
// when it is already open.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005CA010 XB1.2.1 0x8233DAB8 PC1.2 0x005C9E90 PC1.1 0x005BB220 PC1.0 0x005BB5E0 XB1.0 ?.
Tile* RaceSexMenu::Create(bool abFirstTime)
{
    Tile* pold_menu_tile = Tile::GetMenuByClass(Interface::eRaceSexMenu);
    if (pold_menu_tile)
        return pold_menu_tile;
    InterfaceManager* pin = InterfaceManager::Instance(false, true);
    float ftop_depth = Tile::GetMaximumDepth();
    Tile* ptile = pin->GetMenusRoot()->ReadFile("Data\\Menus\\CharGen\\race_sex_menu.xml");
    RaceSexMenu* pme = (RaceSexMenu*)ptile->GetMenu();
    if (!pme)
        return 0;
    if (pPlayer)
    {
        ItemChange* pitemHair = pPlayer->GetExtra()->GetContainerChanges()->GetWornItem(BO_HAIR, false);
        ItemChange* pitemHead = pPlayer->GetExtra()->GetContainerChanges()->GetWornItem(BO_HEAD, false);
        if (pitemHair)
            pme->pHelmet = (TESBoundObject*)pitemHair->GetContainerObject();
        else if (pitemHead)
            pme->pHelmet = (TESBoundObject*)pitemHead->GetContainerObject();
        else
            pme->pHelmet = 0;
        if (pme->pHelmet)
            pPlayer->UnEquipObject((TESBoundObject*)((TESForm*)pme->pHelmet), 1, 0, false, false, false);
        pPlayer->StopVanityMode();
        pme->SetMenuTile(dynamic_cast<TileMenu*>(ptile));
        if (!pme->IsWellFormedMenu())
        {
            Warning("Race/Sex Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (ptile->GetFloat(Tile::eStackingType) == 6006.0f || ptile->GetFloat(Tile::eStackingType) == 102.0f)
            ptile->Set(Tile::eDepth, ftop_depth);
        TESNPC* pnpc = (TESNPC*)pPlayer->GetObjectReference();
        BSFaceGenManager::MergeFaceGenCoord((FaceGenData*)pnpc->GetFormRace()->MeanFaceCoord, (FaceGenData*)pnpc->GetOffsetFaceCoord(), (FaceGenData*)pme->pLastFaceCoord, 0,
            0.0f);
        pme->uiHairColor[0] = iHairColor00.uValue.i;
        pme->sHairColor[0].SPrintF("%s", sHairColor0.uValue.str);
        pme->uiHairColor[1] = iHairColor01.uValue.i;
        pme->sHairColor[1].SPrintF("%s", sHairColor1.uValue.str);
        pme->uiHairColor[2] = iHairColor02.uValue.i;
        pme->sHairColor[2].SPrintF("%s", sHairColor2.uValue.str);
        pme->uiHairColor[3] = iHairColor03.uValue.i;
        pme->sHairColor[3].SPrintF("%s", sHairColor3.uValue.str);
        pme->uiHairColor[4] = iHairColor04.uValue.i;
        pme->sHairColor[4].SPrintF("%s", sHairColor4.uValue.str);
        pme->uiHairColor[5] = iHairColor05.uValue.i;
        pme->sHairColor[5].SPrintF("%s", sHairColor5.uValue.str);
        pme->uiHairColor[6] = iHairColor06.uValue.i;
        pme->sHairColor[6].SPrintF("%s", sHairColor6.uValue.str);
        pme->uiHairColor[7] = iHairColor07.uValue.i;
        pme->sHairColor[7].SPrintF("%s", sHairColor7.uValue.str);
        pme->uiHairColor[8] = iHairColor08.uValue.i;
        pme->sHairColor[8].SPrintF("%s", sHairColor8.uValue.str);
        pme->uiHairColor[9] = iHairColor09.uValue.i;
        pme->sHairColor[9].SPrintF("%s", sHairColor9.uValue.str);
        pme->uiHairColor[10] = iHairColor10.uValue.i;
        pme->sHairColor[10].SPrintF("%s", sHairColor10.uValue.str);
        pme->uiHairColor[11] = iHairColor11.uValue.i;
        pme->sHairColor[11].SPrintF("%s", sHairColor11.uValue.str);
        pme->uiHairColor[12] = iHairColor12.uValue.i;
        pme->sHairColor[12].SPrintF("%s", sHairColor12.uValue.str);
        pme->uiHairColor[13] = iHairColor13.uValue.i;
        pme->sHairColor[13].SPrintF("%s", sHairColor13.uValue.str);
        pme->uiHairColor[14] = iHairColor14.uValue.i;
        pme->sHairColor[14].SPrintF("%s", sHairColor14.uValue.str);
        pme->uiHairColor[15] = iHairColor15.uValue.i;
        pme->sHairColor[15].SPrintF("%s", sHairColor15.uValue.str);
        pme->pMain = pme->AddPane(pme->pWindow, BSStringT<char>(sMain.uValue.str), 0, 0);
        pme->AddButton(pme->pMain, BSStringT<char>(sRace.uValue.str), BSStringT<char>("          "), 1, 0);
        pme->AddButton(pme->pMain, BSStringT<char>(sFace.uValue.str), BSStringT<char>(sFace.uValue.str), 0, 0);
        pme->AddButton(pme->pMain, BSStringT<char>(sHair.uValue.str), BSStringT<char>("          "), 1, 0);
        pme->AddToggle(pme->pMain, BSStringT<char>(sEyes.uValue.str), 0);
        pme->AddSlider(pme->pMain, BSStringT<char>(sAge.uValue.str), -1, -1, 0);
        pme->AddSlider(pme->pMain, BSStringT<char>(sComplexion.uValue.str), -1, -1, 0);
        pme->pSubRace = pme->AddPane(pme->pWindow, BSStringT<char>(sRace.uValue.str), -1, -1);
        pme->AddToggle(pme->pSubRace, BSStringT<char>(sGender.uValue.str), 0);
        pme->AddToggle(pme->pSubRace, BSStringT<char>(sRace.uValue.str), 0);
        pme->AddText(pme->pSubRace, BSStringT<char>(sRaceDescription.uValue.str));
        pme->pSubHair = pme->AddPane(pme->pWindow, BSStringT<char>(sHair.uValue.str), -1, -1);
        pme->AddToggle(pme->pSubHair, BSStringT<char>(sStyle.uValue.str), 1);
        pme->AddToggle(pme->pSubHair, BSStringT<char>(sColor.uValue.str), 0);
        pme->AddSlider(pme->pSubHair, BSStringT<char>(sRed.uValue.str), -1, -1, 0);
        pme->AddSlider(pme->pSubHair, BSStringT<char>(sGreen.uValue.str), -1, -1, 0);
        pme->AddSlider(pme->pSubHair, BSStringT<char>(sBlue.uValue.str), -1, -1, 0);
        pme->AddSlider(pme->pSubHair, BSStringT<char>(sLength.uValue.str), -1, -1, 0);
        pme->pSubFace = pme->AddPane(pme->pWindow, BSStringT<char>(sFace.uValue.str), -1, -1);
        pme->AddButton(pme->pSubFace, BSStringT<char>(sShape.uValue.str), BSStringT<char>(sShape.uValue.str), 0, 1);
        pme->AddButton(pme->pSubFace, BSStringT<char>(sTone.uValue.str), BSStringT<char>(sTone.uValue.str), 0, 0);
        pme->AddButton(pme->pSubFace, BSStringT<char>(sRandom.uValue.str), BSStringT<char>(sRandom.uValue.str), 0, 0);
        pme->AddButton(pme->pSubFace, BSStringT<char>(sReset.uValue.str), BSStringT<char>(sReset.uValue.str), 0, 0);
        pme->pSubShape = pme->AddPane(pme->pWindow, BSStringT<char>(sShape.uValue.str), -1, -1);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sGeneralFace.uValue.str), BSStringT<char>(sFace.uValue.str), 0, 1);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sBrow.uValue.str), BSStringT<char>(sBrow.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sCheeks.uValue.str), BSStringT<char>(sCheeks.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sChin.uValue.str), BSStringT<char>(sChin.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sEyes.uValue.str), BSStringT<char>(sEyes.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sForehead.uValue.str), BSStringT<char>(sForehead.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sJaw.uValue.str), BSStringT<char>(sJaw.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sMouth.uValue.str), BSStringT<char>(sMouth.uValue.str), 0, 0);
        pme->AddButton(pme->pSubShape, BSStringT<char>(sNose.uValue.str), BSStringT<char>(sNose.uValue.str), 0, 0);
        pme->pSubTone = pme->AddPane(pme->pWindow, BSStringT<char>(sTone.uValue.str), -1, -1);
        pme->AddButton(pme->pSubTone, BSStringT<char>(sGeneralSkin.uValue.str), BSStringT<char>(sSkin.uValue.str), 0, 1);
        pme->AddButton(pme->pSubTone, BSStringT<char>(sBeard.uValue.str), BSStringT<char>(sBeard.uValue.str), 0, 0);
        pme->AddButton(pme->pSubTone, BSStringT<char>(sEyesTex.uValue.str), BSStringT<char>(sEyes.uValue.str), 0, 0);
        pme->AddButton(pme->pSubTone, BSStringT<char>(sEyebrows.uValue.str), BSStringT<char>(sEyebrows.uValue.str), 0, 0);
        pme->AddButton(pme->pSubTone, BSStringT<char>(sMouthLips.uValue.str), BSStringT<char>(sLips.uValue.str), 0, 0);
        pme->AddButton(pme->pSubTone, BSStringT<char>(sNoseTex.uValue.str), BSStringT<char>(sNose.uValue.str), 0, 0);
        pme->pSubFaceGeneral = pme->AddPane(pme->pWindow, BSStringT<char>(sGeneralFace.uValue.str), -1, -1);
        pme->AddSlider(pme->pSubFaceGeneral, BSStringT<char>(sFacebrow.uValue.str), 0x13, 0, 1);
        pme->AddSlider(pme->pSubFaceGeneral, BSStringT<char>(sFaceforehead.uValue.str), 0x14, 0, 0);
        pme->AddSlider(pme->pSubFaceGeneral, BSStringT<char>(sFaceheavy.uValue.str), 0x15, 0, 0);
        pme->AddSlider(pme->pSubFaceGeneral, BSStringT<char>(sFaceround.uValue.str), 0x16, 0, 0);
        pme->AddSlider(pme->pSubFaceGeneral, BSStringT<char>(sFacethin.uValue.str), 0x17, 0, 0);
        pme->pBrow = pme->AddPane(pme->pWindow, BSStringT<char>(sBrow.uValue.str), -1, -1);
        pme->AddSlider(pme->pBrow, BSStringT<char>(sBrowRidge.uValue.str), 0, 0, 1);
        pme->AddSlider(pme->pBrow, BSStringT<char>(sBrowRidgeInner.uValue.str), 1, 0, 0);
        pme->AddSlider(pme->pBrow, BSStringT<char>(sBrowRidgeOuter.uValue.str), 2, 0, 0);
        pme->pCheeks = pme->AddPane(pme->pWindow, BSStringT<char>(sCheeks.uValue.str), -1, -1);
        pme->AddSlider(pme->pCheeks, BSStringT<char>(sCheekboneslow.uValue.str), 3, 0, 1);
        pme->AddSlider(pme->pCheeks, BSStringT<char>(sCheekbonesshallow.uValue.str), 4, 0, 0);
        pme->AddSlider(pme->pCheeks, BSStringT<char>(sCheekbonesthin.uValue.str), 5, 0, 0);
        pme->AddSlider(pme->pCheeks, BSStringT<char>(sCheeksconcave.uValue.str), 6, 0, 0);
        pme->AddSlider(pme->pCheeks, BSStringT<char>(sCheeksround.uValue.str), 7, 0, 0);
        pme->pChin = pme->AddPane(pme->pWindow, BSStringT<char>(sChin.uValue.str), -1, -1);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChinforward.uValue.str), 8, 0, 1);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChinpronounced.uValue.str), 9, 0, 0);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChinretracted.uValue.str), 0xa, 0, 0);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChinshallow.uValue.str), 0xb, 0, 0);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChinsmall.uValue.str), 0xc, 0, 0);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChintall.uValue.str), 0xd, 0, 0);
        pme->AddSlider(pme->pChin, BSStringT<char>(sChinwide.uValue.str), 0xe, 0, 0);
        pme->pEyes = pme->AddPane(pme->pWindow, BSStringT<char>(sEyes.uValue.str), -1, -1);
        pme->AddSlider(pme->pEyes, BSStringT<char>(sEyesdown.uValue.str), 0xf, 0, 1);
        pme->AddSlider(pme->pEyes, BSStringT<char>(sEyessmall.uValue.str), 0x10, 0, 0);
        pme->AddSlider(pme->pEyes, BSStringT<char>(sEyestilt.uValue.str), 0x11, 0, 0);
        pme->AddSlider(pme->pEyes, BSStringT<char>(sEyestogether.uValue.str), 0x12, 0, 0);
        pme->pForehead = pme->AddPane(pme->pWindow, BSStringT<char>(sForehead.uValue.str), -1, -1);
        pme->AddSlider(pme->pForehead, BSStringT<char>(sForeheadsmall.uValue.str), 0x18, 0, 1);
        pme->AddSlider(pme->pForehead, BSStringT<char>(sForeheadtall.uValue.str), 0x19, 0, 0);
        pme->AddSlider(pme->pForehead, BSStringT<char>(sForeheadtilt.uValue.str), 0x1a, 0, 0);
        pme->pJaw = pme->AddPane(pme->pWindow, BSStringT<char>(sJaw.uValue.str), -1, -1);
        pme->AddSlider(pme->pJaw, BSStringT<char>(sJawretracted.uValue.str), 0x1b, 0, 1);
        pme->AddSlider(pme->pJaw, BSStringT<char>(sJawwide.uValue.str), 0x1c, 0, 0);
        pme->AddSlider(pme->pJaw, BSStringT<char>(sJawNeck.uValue.str), 0x1d, 0, 0);
        pme->AddSlider(pme->pJaw, BSStringT<char>(sJawline.uValue.str), 0x1e, 0, 0);
        pme->pMouth = pme->AddPane(pme->pWindow, BSStringT<char>(sMouth.uValue.str), -1, -1);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthdrawn.uValue.str), 0x1f, 0, 1);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthhappy.uValue.str), 0x20, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthhigh.uValue.str), 0x21, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthlipsdeflated.uValue.str), 0x22, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthlipslarge.uValue.str), 0x23, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthlipspuckered.uValue.str), 0x24, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthprotruding.uValue.str), 0x25, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthtilt.uValue.str), 0x26, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthunderbite.uValue.str), 0x27, 0, 0);
        pme->AddSlider(pme->pMouth, BSStringT<char>(sMouthChin.uValue.str), 0x28, 0, 0);
        pme->pNose = pme->AddPane(pme->pWindow, BSStringT<char>(sNose.uValue.str), -1, -1);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosebridgeshallow.uValue.str), 0x29, 0, 1);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosebridgeshort.uValue.str), 0x2a, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosedown.uValue.str), 0x2b, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNoseflat.uValue.str), 0x2c, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosenostriltilt.uValue.str), 0x2d, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosenostrilssmall.uValue.str), 0x2e, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosenostrilswide.uValue.str), 0x2f, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNoseregion.uValue.str), 0x30, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNoseselliondown.uValue.str), 0x31, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosesellionshallow.uValue.str), 0x32, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosesellionlower.uValue.str), 0x33, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosesellionthin.uValue.str), 0x34, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNoseshort.uValue.str), 0x35, 0, 0);
        pme->AddSlider(pme->pNose, BSStringT<char>(sNosetilt.uValue.str), 0x36, 0, 0);
        pme->pSkinGeneral = pme->AddPane(pme->pWindow, BSStringT<char>(sGeneralSkin.uValue.str), -1, -1);
        pme->AddSlider(pme->pSkinGeneral, BSStringT<char>(sSkinflushed.uValue.str), 0x1c, 1, 1);
        pme->AddSlider(pme->pSkinGeneral, BSStringT<char>(sSkinshade.uValue.str), 0x1d, 1, 0);
        pme->AddSlider(pme->pSkinGeneral, BSStringT<char>(sSkintintorange.uValue.str), 0x1e, 1, 0);
        pme->AddSlider(pme->pSkinGeneral, BSStringT<char>(sSkintintpurple.uValue.str), 0x1f, 1, 0);
        pme->AddSlider(pme->pSkinGeneral, BSStringT<char>(sCheekblush.uValue.str), 6, 1, 0);
        pme->pBeard = pme->AddPane(pme->pWindow, BSStringT<char>(sBeard.uValue.str), -1, -1);
        pme->AddSlider(pme->pBeard, BSStringT<char>(sBeardflushed.uValue.str), 0, 1, 1);
        pme->AddSlider(pme->pBeard, BSStringT<char>(sBeardlight.uValue.str), 1, 1, 0);
        pme->AddSlider(pme->pBeard, BSStringT<char>(sBeardcheeks.uValue.str), 2, 1, 0);
        pme->AddSlider(pme->pBeard, BSStringT<char>(sBeardcircle.uValue.str), 3, 1, 0);
        pme->AddSlider(pme->pBeard, BSStringT<char>(sBeardgoatee.uValue.str), 4, 1, 0);
        pme->AddSlider(pme->pBeard, BSStringT<char>(sBeardmoustache.uValue.str), 5, 1, 0);
        pme->pEyesTexture = pme->AddPane(pme->pWindow, BSStringT<char>(sEyesTex.uValue.str), -1, -1);
        pme->AddSlider(pme->pEyesTexture, BSStringT<char>(sEyesocketsbruised.uValue.str), 7, 1, 1);
        pme->AddSlider(pme->pEyesTexture, BSStringT<char>(sEyesocketsdark.uValue.str), 8, 1, 0);
        pme->AddSlider(pme->pEyesTexture, BSStringT<char>(sEyelidslight.uValue.str), 0x10, 1, 0);
        pme->AddSlider(pme->pEyesTexture, BSStringT<char>(sEyelidspale.uValue.str), 0x11, 1, 0);
        pme->AddSlider(pme->pEyesTexture, BSStringT<char>(sEyeliner.uValue.str), 0x12, 1, 0);
        pme->AddSlider(pme->pEyesTexture, BSStringT<char>(sEyeshadow.uValue.str), 0x13, 1, 0);
        pme->pEyebrows = pme->AddPane(pme->pWindow, BSStringT<char>(sEyebrows.uValue.str), -1, -1);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowsdark.uValue.str), 9, 1, 1);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowslow.uValue.str), 0xa, 1, 0);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowsthick.uValue.str), 0xb, 1, 0);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowsvery.uValue.str), 0xc, 1, 0);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowslower.uValue.str), 0xd, 1, 0);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowsouter.uValue.str), 0xe, 1, 0);
        pme->AddSlider(pme->pEyebrows, BSStringT<char>(sEyebrowsuppert.uValue.str), 0xf, 1, 0);
        pme->pMouthLips = pme->AddPane(pme->pWindow, BSStringT<char>(sMouthLips.uValue.str), -1, -1);
        pme->AddSlider(pme->pMouthLips, BSStringT<char>(sLipsflushed.uValue.str), 0x16, 1, 1);
        pme->AddSlider(pme->pMouthLips, BSStringT<char>(sLipstickdarkred.uValue.str), 0x17, 1, 0);
        pme->AddSlider(pme->pMouthLips, BSStringT<char>(sLipstickdarkblue.uValue.str), 0x18, 1, 0);
        pme->pNoseTexture = pme->AddPane(pme->pWindow, BSStringT<char>(sNoseTex.uValue.str), -1, -1);
        pme->AddSlider(pme->pNoseTexture, BSStringT<char>(sNasolabiallines.uValue.str), 0x19, 1, 1);
        pme->AddSlider(pme->pNoseTexture, BSStringT<char>(sNares.uValue.str), 0x1a, 1, 0);
        ptile->Set(Tile::eUser0, pme->GetMenuPane(BSStringT<char>(sMain.uValue.str))->GetFloat(Tile::eID));
        ptile->Set(Tile::eUser1, pme->GetMenuPane(BSStringT<char>(sMain.uValue.str))->GetFloat(Tile::eChildCount));
        if (RaceSexMenu::bFirstDisplay || !_mbscmp((const unsigned char*)g_acLastPlayerName,
            (const unsigned char*)pPlayer->GetFullName()) || !_mbscmp((const unsigned char*)"Bendu Olo",
            (const unsigned char*)pPlayer->GetFullName()))
        {
            strcpy(g_acLastPlayerName, pPlayer->GetFullName());
            pme->pName->Set(Tile::eString, sEnterName.uValue.str);
        }
        else
            pme->pName->Set(Tile::eString, pPlayer->GetFullName());
        Tile* pName = pme->pName;
        pName->Set(Tile::eXDefault, 2.0f);
        pme->UpdateLimits(true);
        if (RaceSexMenu::bFirstDisplay)
        {
            pme->SetDefaultHair();
            RaceSexMenu::bFirstDisplay = false;
        }
        else if (!pnpc->GetHair()->IsFixedColor())
        {
            pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6,
                pme->sHairColor[(SInt32)pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))
                ->GetFloat(Tile::eUser0)].String());
        }
        else
        {
            pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(0xFBB, 1);
            pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->Set(Tile::eUser6, " ");
            pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str))->Set(0xFBB, 1);
            pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str))->Set(0xFBB, 1);
            pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str))->Set(0xFBB, 1);
        }
        if (pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sColor.uValue.str))->GetFloat(Tile::eUser13) == 2.0f)
        {
            float fcolorR = pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sRed.uValue.str))->GetFloat(Tile::eUser0);
            float fcolorG = pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sGreen.uValue.str))->GetFloat(Tile::eUser0);
            float fcolorB = pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str), BSStringT<char>(sBlue.uValue.str))->GetFloat(Tile::eUser0);
            UInt32 icolor = ((((UInt8)(SInt32)(fcolorB * 255.0f) << 8) | (UInt8)(SInt32)(fcolorG * 255.0f)) << 8) | (UInt8)(SInt32)(fcolorR * 255.0f);
            for (SInt32 ii = 0; ii < 0x10; ii++)
            {
                if (icolor == pme->uiHairColor[ii])
                    pme->SetToggleValue(pme->GetMenuPaneItem(BSStringT<char>(sHair.uValue.str),
                        BSStringT<char>(sColor.uValue.str)), (float)ii);
            }
        }
        RaceSexMenu::UpdatePlayerHead(false);
        if (Interface::IsMenuIDVisible(Interface::eMessageMenu, 0))
            ptile->Set(Tile::eVisible, 1.0f);
        else
            pme->PrepForVisibility(false);
        pme->bIsIn3rdPerson = pPlayer->Is3rdPerson();
        pPlayer->SetFirstPerson(false);
        pme->UpdateCamera(1.0f, 0.0f);
        pPlayer->GetCurrentAIProcess()->LoadDynamicIdle(pPlayer);
        pme->iTimer = appTimer.GetTime();
        return ptile;
    }
    else
    {
        if (pme->pMenu)
            delete pme;
        return 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSSimpleList<TESRace*>* TESDataHandler::GetRaceList()
{
    return &listRaces;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESNPC::SetEyeColor(TESEyes* a)
{
    pEyeColor = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESNPC::SetHairColor(UInt32 a)
{
    iHairColor = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESNPC::SetHairLength(float a)
{
    fHairLength = a;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
char TESRace::GetDefaultHairColor()
{
    return cDefaultHairColor;
}
