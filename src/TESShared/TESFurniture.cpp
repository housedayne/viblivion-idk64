// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFurniture.cpp).
#include "BSShared/BSFurnitureMarker.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFurniture.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESScript.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AE530 XB1.2.1 0x821DE398 PC1.2 0x004AE240 PC1.1 0x004A6700 PC1.0 0x004A6870 XB1.0 ?.
void TESFurniture::InitializeData()
{
    iFurnFlags = 0;
    TESObjectACTI::InitializeData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AEC30 XB1.2.1 0x821DE3A8 PC1.2 0x004AE940 PC1.1 0x004A6DD0 PC1.0 0x004A6F40 XB1.0 ?.
void TESFurniture::InitItem()
{
    if (!GetInitialized())
    {
        VerifyMarkers();
        SetInitialized(1);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AE540 XB1.2.1 0x821DE5A0 PC1.2 0x004AE250 PC1.1 0x004A6830 PC1.0 0x004A69A0 XB1.0 ?.
void TESFurniture::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESScriptableForm::Save();
    TESForm::AddChunk(MNAM_ID, &iFurnFlags, 4);
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AEC50 XB1.2.1 0x821DE648 PC1.2 0x004AE960 PC1.1 0x004A6DF0 PC1.0 0x004A6F60 XB1.0 ?.
void TESFurniture::Copy(TESForm* apCopy)
{
    TESFurniture* pcopy = dynamic_cast<TESFurniture*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(apCopy);
        iFurnFlags = pcopy->iFurnFlags;
        VerifyMarkers();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AE600 XB1.2.1 0x821DE728 PC1.2 0x004AE310 PC1.1 0x004A68F0 PC1.0 0x004A6A60 XB1.0 ?.
bool TESFurniture::Compare(TESForm* apCompare)
{
    TESFurniture* pcomp = dynamic_cast<TESFurniture*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return iFurnFlags != pcomp->iFurnFlags ? true : false;
}

// Shows the sleep/wait menu.

// GLOBAL PC1.2.1 0x00B38D00 XB1.2.1 ? PC1.2 0x00B38D00 PC1.1 0x00AF80BC PC1.0 0x00ADF130 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNo;
// GLOBAL PC1.2.1 0x00B38CF8 XB1.2.1 ? PC1.2 0x00B38CF8 PC1.1 0x00AF8020 PC1.0 0x00ADF0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sYes;
// GLOBAL PC1.2.1 0x00B38B30 XB1.2.1 ? PC1.2 0x00B38B30 PC1.1 0x00AF7AC4 PC1.0 0x00ADEBB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sServeTimeQuestion;
// GLOBAL PC1.2.1 0x00B38AA8 XB1.2.1 ? PC1.2 0x00B38AA8 PC1.1 0x00AF7D2C PC1.0 0x00ADEBA8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoSleepInOwnedBed;
// GLOBAL PC1.2.1 0x00B38AC0 XB1.2.1 ? PC1.2 0x00B38AC0 PC1.1 0x00AF8548 PC1.0 0x00ADF5F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoSleepHostilActorsNear;
// GLOBAL PC1.2.1 0x00B38AB8 XB1.2.1 ? PC1.2 0x00B38AB8 PC1.1 0x00AF7C18 PC1.0 0x00ADEF88 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoSleepCombat;
// GLOBAL PC1.2.1 0x00B38AA0 XB1.2.1 ? PC1.2 0x00B38AA0 PC1.1 0x00AF76F0 PC1.0 0x00ADEB40 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoSleepTrespass;
// GLOBAL PC1.2.1 0x00B38AB0 XB1.2.1 ? PC1.2 0x00B38AB0 PC1.1 0x00AF77D0 PC1.0 0x00ADEEE8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sNoSitOnOwnedFurniture;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AE8C0 XB1.2.1 0x821DE7C0 PC1.2 0x004AE5D0 PC1.1 0x004A6940 PC1.0 0x004A6AB0 XB1.0 ?.
bool TESFurniture::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                            bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aicount)
{
    PlayerCharacter* pactor = dynamic_cast<PlayerCharacter*>(apActionRef);
    if (!pactor)
        return false;
    if (!pactor->GetSitSleepState())
    {
        UInt32 iunusedMarker = 0;
        FurnitureMark marker;
        if (!(apItemActivated)->GetClosestFreeMarker(apActionRef->GetLocationOnReference(), 1, 1, marker, iunusedMarker))
            return false;
        if (marker.QNumber() < 10)
        {
            if (pactor->GetisInJail() && !pPlayer->bEscapedfromJail)
            {
                Interface::CreateMessageMenu(sServeTimeQuestion.uValue.str, PlayerCharacter::HandleJailMessage, 1, sYes.uValue.str, sNo.uValue.str, (const char*)0);
                return true;
            }
            if (!pPlayer->IsTresPassing())
            {
                if (!pPlayer->IsPlayerCharacterInCombat(0))
                {
                    if (!g_processManager.AreHostilActorsNear(pPlayer->GetInterior()))
                    {
                        if ((apItemActivated)->GetOwner() && !(apItemActivated)->IsAnOwner(pactor, true))
                        {
                            if (pactor == pPlayer)
                                Interface::CreateMessageMenu(sNoSleepInOwnedBed.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
                            return true;
                        }
                        g_processManager.KillAllProjectiles();
                        Interface::CreateSleepMenu(1);
                        return true;
                    }
                    Interface::CreateMessageMenu(sNoSleepHostilActorsNear.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
                    return true;
                }
                Interface::CreateMessageMenu(sNoSleepCombat.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
                return true;
            }
            Interface::CreateMessageMenu(sNoSleepTrespass.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            return true;
        }
        if ((apItemActivated)->GetOwner() && !(apItemActivated)->IsAnOwner(pactor, true))
        {
            if (pactor == pPlayer)
                Interface::CreateMessageMenu(sNoSitOnOwnedFurniture.uValue.str, 0, 1, sOk.uValue.str, (const char*)0);
            return true;
        }
        pactor->ForceTemp3rdPerson();
        pactor->ClearSitHeadingDelta();
        pactor->InitiateSitSleepPackage((apItemActivated));
        return true;
    }
    pactor->ForceTemp3rdPerson();
    pactor->ClearSitHeadingDelta();
    pactor->InitiateGetUpPackage();
    return true;
}

// FUNCTION PC1.2.1 0x004AE4C0 XB1.2.1 ? PC1.2 0x004AE1D0 PC1.1 0x004A6690 PC1.0 0x004A6800 XB1.0 ?.
TESFurniture::~TESFurniture()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004AE650 XB1.2.1 0x821DEC50 PC1.2 0x004AE360 PC1.1 0x004A6CA0 PC1.0 0x004A6E10 XB1.0 ?.
// FUNCTION PC1.2.1 0x004AE6E0 XB1.2.1 0x821DE308 PC1.2 0x004AE3F0 PC1.1 0x004A6D20 PC1.0 0x004A6E90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AE830 XB1.2.1 0x821DE6B0 PC1.2 0x004AE540 PC1.1 0x004A6D40 PC1.0 0x004A6EB0 XB1.0 ?.
void TESFurniture::VerifyMarkers()
{
    if (GetTemporary())
        return;
    if (!iFurnFlags)
    {
        if (!BSFurnitureMarker::Find((NiObjectNET*)Clone3D(0)))
            Warning("No FurnitureMarkers found in '%s'.", GetModel());
        else
            Warning("You have not selected any FurnitureMarkers for '%s'.", GetFormEditorID());
        UnClone3D(0);
        return;
    }
    if (!(iFurnFlags & 0xC0000000))
        Warning("Furniture '%s' is not marked for sitting or sleeping.", GetFormEditorID());
}

// FUNCTION PC1.2.1 0x004AE660 XB1.2.1 ? PC1.2 0x004AE370 PC1.1 0x004A6CB0 PC1.0 0x004A6E20 XB1.0 ?.
TESFurniture::TESFurniture()
{
    SetFormType(FURN_ID);
    iFurnFlags = 0;
    TESObjectACTI::InitializeData();
    SetInitialized(1);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AE700 XB1.2.1 0x821DE3F0 PC1.2 0x004AE410 PC1.1 0x004A6710 PC1.0 0x004A6880 XB1.0 ?.
bool TESFurniture::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'IRCS':
            {
                UInt32 tempint = 0;
                apFile->GetChunkData(tempint);
                pFormScript = (Script*)(uintptr_t)tempint;
                TESScriptableForm::InitItem(this);
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LLUF':
            TESFullName::LoadFullNameChunk(this, apFile);
            break;
        case 'MANM':
            apFile->GetChunkData(iFurnFlags);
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AE590 XB1.2.1 ? PC1.2 0x004AE2A0 PC1.1 0x004A6880 PC1.0 0x004A69F0 XB1.0 ?.
bool TESFurniture::CanSitOn()
{
    return (iFurnFlags & 0x40000000) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AE5A0 XB1.2.1 ? PC1.2 0x004AE2B0 PC1.1 0x004A6890 PC1.0 0x004A6A00 XB1.0 ?.
bool TESFurniture::CanSleepOn()
{
    return (iFurnFlags >> 31) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AE5B0 XB1.2.1 ? PC1.2 0x004AE2C0 PC1.1 0x004A68A0 PC1.0 0x004A6A10 XB1.0 ?.
bool TESFurniture::GetMarkerEnabled(UInt32 aiMarkerIndex)
{
    bool bretval = false;
    if (aiMarkerIndex < 0x20)
    {
        if (iFurnFlags & (1 << aiMarkerIndex))
            bretval = true;
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AE5D0 XB1.2.1 ? PC1.2 0x004AE2E0 PC1.1 0x004A68C0 PC1.0 0x004A6A30 XB1.0 ?.
bool TESFurniture::IsSleepMarker(UInt32 aiNumber)
{
    bool result = false;
    if (aiNumber < 10)
        result = true;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AE5E0 XB1.2.1 ? PC1.2 0x004AE2F0 PC1.1 0x004A68D0 PC1.0 0x004A6A40 XB1.0 ?.
bool TESFurniture::IsSitMarker(UInt32 aiNumber)
{
    bool result = false;
    if (aiNumber >= 10 && aiNumber < 20)
        result = true;
    return result;
}

// Game settings defined in this file.
// INIT PC1.2.1 0x009E1290 XB1.2.1 0x829E2958 PC1.2 0x009E0FB0 PC1.1 0x009A9BB0 PC1.0 0x009A0130 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE70 XB1.2.1 0x82A18B38 PC1.2 0x00A1AB90 PC1.1 0x009F1550 PC1.0 0x009DFED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35830 XB1.2.1 ? PC1.2 0x00B35830 PC1.1 0x00AF21F0 PC1.0 0x00ADA5B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker01DeltaX("fFurnitureMarker01DeltaX", 0.0f);
// INIT PC1.2.1 0x009E12C0 XB1.2.1 0x829E2998 PC1.2 0x009E0FE0 PC1.1 0x009A9BD0 PC1.0 0x009A0150 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE80 XB1.2.1 0x82A18B48 PC1.2 0x00A1ABA0 PC1.1 0x009F1560 PC1.0 0x009DFEE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35838 XB1.2.1 ? PC1.2 0x00B35838 PC1.1 0x00AF2138 PC1.0 0x00ADA500 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker01DeltaY("fFurnitureMarker01DeltaY", 0.0f);
// INIT PC1.2.1 0x009E12F0 XB1.2.1 0x829E29D8 PC1.2 0x009E1010 PC1.1 0x009A9BF0 PC1.0 0x009A0170 XB1.0 ?.
// DEST PC1.2.1 0x00A1AE90 XB1.2.1 0x82A18B58 PC1.2 0x00A1ABB0 PC1.1 0x009F1570 PC1.0 0x009DFEF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35840 XB1.2.1 ? PC1.2 0x00B35840 PC1.1 0x00AF2130 PC1.0 0x00ADA4F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker01DeltaZ("fFurnitureMarker01DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1320 XB1.2.1 0x829E2A18 PC1.2 0x009E1040 PC1.1 0x009A9C10 PC1.0 0x009A0190 XB1.0 ?.
// DEST PC1.2.1 0x00A1AEA0 XB1.2.1 0x82A18B68 PC1.2 0x00A1ABC0 PC1.1 0x009F1580 PC1.0 0x009DFF00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35848 XB1.2.1 ? PC1.2 0x00B35848 PC1.1 0x00AF20CC PC1.0 0x00ADA494 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker02DeltaX("fFurnitureMarker02DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1350 XB1.2.1 0x829E2A58 PC1.2 0x009E1070 PC1.1 0x009A9C30 PC1.0 0x009A01B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AEB0 XB1.2.1 0x82A18B78 PC1.2 0x00A1ABD0 PC1.1 0x009F1590 PC1.0 0x009DFF10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35850 XB1.2.1 ? PC1.2 0x00B35850 PC1.1 0x00AF1FD8 PC1.0 0x00ADA3A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker02DeltaY("fFurnitureMarker02DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1380 XB1.2.1 0x829E2A98 PC1.2 0x009E10A0 PC1.1 0x009A9C50 PC1.0 0x009A01D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AEC0 XB1.2.1 0x82A18B88 PC1.2 0x00A1ABE0 PC1.1 0x009F15A0 PC1.0 0x009DFF20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35858 XB1.2.1 ? PC1.2 0x00B35858 PC1.1 0x00AF2108 PC1.0 0x00ADA4D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker02DeltaZ("fFurnitureMarker02DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E13B0 XB1.2.1 0x829E2AD8 PC1.2 0x009E10D0 PC1.1 0x009A9C70 PC1.0 0x009A01F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AED0 XB1.2.1 0x82A18B98 PC1.2 0x00A1ABF0 PC1.1 0x009F15B0 PC1.0 0x009DFF30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35860 XB1.2.1 ? PC1.2 0x00B35860 PC1.1 0x00AF2120 PC1.0 0x00ADA4E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker03DeltaX("fFurnitureMarker03DeltaX", 0.0f);
// INIT PC1.2.1 0x009E13E0 XB1.2.1 0x829E2B18 PC1.2 0x009E1100 PC1.1 0x009A9C90 PC1.0 0x009A0210 XB1.0 ?.
// DEST PC1.2.1 0x00A1AEE0 XB1.2.1 0x82A18BA8 PC1.2 0x00A1AC00 PC1.1 0x009F15C0 PC1.0 0x009DFF40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35868 XB1.2.1 ? PC1.2 0x00B35868 PC1.1 0x00AF2238 PC1.0 0x00ADA600 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker03DeltaY("fFurnitureMarker03DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1410 XB1.2.1 0x829E2B58 PC1.2 0x009E1130 PC1.1 0x009A9CB0 PC1.0 0x009A0230 XB1.0 ?.
// DEST PC1.2.1 0x00A1AEF0 XB1.2.1 0x82A18BB8 PC1.2 0x00A1AC10 PC1.1 0x009F15D0 PC1.0 0x009DFF50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35870 XB1.2.1 ? PC1.2 0x00B35870 PC1.1 0x00AF2248 PC1.0 0x00ADA610 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker03DeltaZ("fFurnitureMarker03DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1440 XB1.2.1 0x829E2B98 PC1.2 0x009E1160 PC1.1 0x009A9CD0 PC1.0 0x009A0250 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF00 XB1.2.1 0x82A18BC8 PC1.2 0x00A1AC20 PC1.1 0x009F15E0 PC1.0 0x009DFF60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35878 XB1.2.1 ? PC1.2 0x00B35878 PC1.1 0x00AF21B0 PC1.0 0x00ADA578 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker04DeltaX("fFurnitureMarker04DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1470 XB1.2.1 0x829E2BD8 PC1.2 0x009E1190 PC1.1 0x009A9CF0 PC1.0 0x009A0270 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF10 XB1.2.1 0x82A18BD8 PC1.2 0x00A1AC30 PC1.1 0x009F15F0 PC1.0 0x009DFF70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35880 XB1.2.1 ? PC1.2 0x00B35880 PC1.1 0x00AF226C PC1.0 0x00ADA634 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker04DeltaY("fFurnitureMarker04DeltaY", 0.0f);
// INIT PC1.2.1 0x009E14A0 XB1.2.1 0x829E2C18 PC1.2 0x009E11C0 PC1.1 0x009A9D10 PC1.0 0x009A0290 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF20 XB1.2.1 0x82A18BE8 PC1.2 0x00A1AC40 PC1.1 0x009F1600 PC1.0 0x009DFF80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35888 XB1.2.1 ? PC1.2 0x00B35888 PC1.1 0x00AF21D0 PC1.0 0x00ADA598 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker04DeltaZ("fFurnitureMarker04DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E14D0 XB1.2.1 0x829E2C58 PC1.2 0x009E11F0 PC1.1 0x009A9D30 PC1.0 0x009A02B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF30 XB1.2.1 0x82A18BF8 PC1.2 0x00A1AC50 PC1.1 0x009F1610 PC1.0 0x009DFF90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35890 XB1.2.1 ? PC1.2 0x00B35890 PC1.1 0x00AF204C PC1.0 0x00ADA414 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker05DeltaX("fFurnitureMarker05DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1500 XB1.2.1 0x829E2C98 PC1.2 0x009E1220 PC1.1 0x009A9D50 PC1.0 0x009A02D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF40 XB1.2.1 0x82A18C08 PC1.2 0x00A1AC60 PC1.1 0x009F1620 PC1.0 0x009DFFA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35898 XB1.2.1 ? PC1.2 0x00B35898 PC1.1 0x00AF2100 PC1.0 0x00ADA4C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker05DeltaY("fFurnitureMarker05DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1530 XB1.2.1 0x829E2CD8 PC1.2 0x009E1250 PC1.1 0x009A9D70 PC1.0 0x009A02F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF50 XB1.2.1 0x82A18C18 PC1.2 0x00A1AC70 PC1.1 0x009F1630 PC1.0 0x009DFFB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358A0 XB1.2.1 ? PC1.2 0x00B358A0 PC1.1 0x00AF21B8 PC1.0 0x00ADA580 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker05DeltaZ("fFurnitureMarker05DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1560 XB1.2.1 0x829E2D18 PC1.2 0x009E1280 PC1.1 0x009A9D90 PC1.0 0x009A0310 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF60 XB1.2.1 0x82A18C28 PC1.2 0x00A1AC80 PC1.1 0x009F1640 PC1.0 0x009DFFC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358A8 XB1.2.1 ? PC1.2 0x00B358A8 PC1.1 0x00AF2208 PC1.0 0x00ADA5D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker06DeltaX("fFurnitureMarker06DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1590 XB1.2.1 0x829E2D58 PC1.2 0x009E12B0 PC1.1 0x009A9DB0 PC1.0 0x009A0330 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF70 XB1.2.1 0x82A18C38 PC1.2 0x00A1AC90 PC1.1 0x009F1650 PC1.0 0x009DFFD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358B0 XB1.2.1 ? PC1.2 0x00B358B0 PC1.1 0x00AF2054 PC1.0 0x00ADA41C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker06DeltaY("fFurnitureMarker06DeltaY", 0.0f);
// INIT PC1.2.1 0x009E15C0 XB1.2.1 0x829E2D98 PC1.2 0x009E12E0 PC1.1 0x009A9DD0 PC1.0 0x009A0350 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF80 XB1.2.1 0x82A18C48 PC1.2 0x00A1ACA0 PC1.1 0x009F1660 PC1.0 0x009DFFE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358B8 XB1.2.1 ? PC1.2 0x00B358B8 PC1.1 0x00AF215C PC1.0 0x00ADA524 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker06DeltaZ("fFurnitureMarker06DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E15F0 XB1.2.1 0x829E2DD8 PC1.2 0x009E1310 PC1.1 0x009A9DF0 PC1.0 0x009A0370 XB1.0 ?.
// DEST PC1.2.1 0x00A1AF90 XB1.2.1 0x82A18C58 PC1.2 0x00A1ACB0 PC1.1 0x009F1670 PC1.0 0x009DFFF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358C0 XB1.2.1 ? PC1.2 0x00B358C0 PC1.1 0x00AF2240 PC1.0 0x00ADA608 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker07DeltaX("fFurnitureMarker07DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1620 XB1.2.1 0x829E2E18 PC1.2 0x009E1340 PC1.1 0x009A9E10 PC1.0 0x009A0390 XB1.0 ?.
// DEST PC1.2.1 0x00A1AFA0 XB1.2.1 0x82A18C68 PC1.2 0x00A1ACC0 PC1.1 0x009F1680 PC1.0 0x009E0000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358C8 XB1.2.1 ? PC1.2 0x00B358C8 PC1.1 0x00AF2140 PC1.0 0x00ADA508 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker07DeltaY("fFurnitureMarker07DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1650 XB1.2.1 0x829E2E58 PC1.2 0x009E1370 PC1.1 0x009A9E30 PC1.0 0x009A03B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AFB0 XB1.2.1 0x82A18C78 PC1.2 0x00A1ACD0 PC1.1 0x009F1690 PC1.0 0x009E0010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358D0 XB1.2.1 ? PC1.2 0x00B358D0 PC1.1 0x00AF222C PC1.0 0x00ADA5F4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker07DeltaZ("fFurnitureMarker07DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1680 XB1.2.1 0x829E2E98 PC1.2 0x009E13A0 PC1.1 0x009A9E50 PC1.0 0x009A03D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AFC0 XB1.2.1 0x82A18C88 PC1.2 0x00A1ACE0 PC1.1 0x009F16A0 PC1.0 0x009E0020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358D8 XB1.2.1 ? PC1.2 0x00B358D8 PC1.1 0x00AF2148 PC1.0 0x00ADA510 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker08DeltaX("fFurnitureMarker08DeltaX", 0.0f);
// INIT PC1.2.1 0x009E16B0 XB1.2.1 0x829E2ED8 PC1.2 0x009E13D0 PC1.1 0x009A9E70 PC1.0 0x009A03F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1AFD0 XB1.2.1 0x82A18C98 PC1.2 0x00A1ACF0 PC1.1 0x009F16B0 PC1.0 0x009E0030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358E0 XB1.2.1 ? PC1.2 0x00B358E0 PC1.1 0x00AF2090 PC1.0 0x00ADA458 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker08DeltaY("fFurnitureMarker08DeltaY", 0.0f);
// INIT PC1.2.1 0x009E16E0 XB1.2.1 0x829E2F18 PC1.2 0x009E1400 PC1.1 0x009A9E90 PC1.0 0x009A0410 XB1.0 ?.
// DEST PC1.2.1 0x00A1AFE0 XB1.2.1 0x82A18CA8 PC1.2 0x00A1AD00 PC1.1 0x009F16C0 PC1.0 0x009E0040 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358E8 XB1.2.1 ? PC1.2 0x00B358E8 PC1.1 0x00AF1FF8 PC1.0 0x00ADA3C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker08DeltaZ("fFurnitureMarker08DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1710 XB1.2.1 0x829E2F58 PC1.2 0x009E1430 PC1.1 0x009A9EB0 PC1.0 0x009A0430 XB1.0 ?.
// DEST PC1.2.1 0x00A1AFF0 XB1.2.1 0x82A18CB8 PC1.2 0x00A1AD10 PC1.1 0x009F16D0 PC1.0 0x009E0050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358F0 XB1.2.1 ? PC1.2 0x00B358F0 PC1.1 0x00AF21D8 PC1.0 0x00ADA5A0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker09DeltaX("fFurnitureMarker09DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1740 XB1.2.1 0x829E2F98 PC1.2 0x009E1460 PC1.1 0x009A9ED0 PC1.0 0x009A0450 XB1.0 ?.
// DEST PC1.2.1 0x00A1B000 XB1.2.1 0x82A18CC8 PC1.2 0x00A1AD20 PC1.1 0x009F16E0 PC1.0 0x009E0060 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B358F8 XB1.2.1 ? PC1.2 0x00B358F8 PC1.1 0x00AF1FE0 PC1.0 0x00ADA3A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker09DeltaY("fFurnitureMarker09DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1770 XB1.2.1 0x829E2FD8 PC1.2 0x009E1490 PC1.1 0x009A9EF0 PC1.0 0x009A0470 XB1.0 ?.
// DEST PC1.2.1 0x00A1B010 XB1.2.1 0x82A18CD8 PC1.2 0x00A1AD30 PC1.1 0x009F16F0 PC1.0 0x009E0070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35900 XB1.2.1 ? PC1.2 0x00B35900 PC1.1 0x00AF21A0 PC1.0 0x00ADA568 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker09DeltaZ("fFurnitureMarker09DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E17A0 XB1.2.1 0x829E3018 PC1.2 0x009E14C0 PC1.1 0x009A9F10 PC1.0 0x009A0490 XB1.0 ?.
// DEST PC1.2.1 0x00A1B020 XB1.2.1 0x82A18CE8 PC1.2 0x00A1AD40 PC1.1 0x009F1700 PC1.0 0x009E0080 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35908 XB1.2.1 ? PC1.2 0x00B35908 PC1.1 0x00AF2274 PC1.0 0x00ADA63C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker10DeltaX("fFurnitureMarker10DeltaX", 0.0f);
// INIT PC1.2.1 0x009E17D0 XB1.2.1 0x829E3058 PC1.2 0x009E14F0 PC1.1 0x009A9F30 PC1.0 0x009A04B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B030 XB1.2.1 0x82A18CF8 PC1.2 0x00A1AD50 PC1.1 0x009F1710 PC1.0 0x009E0090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35910 XB1.2.1 ? PC1.2 0x00B35910 PC1.1 0x00AF225C PC1.0 0x00ADA624 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker10DeltaY("fFurnitureMarker10DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1800 XB1.2.1 0x829E3098 PC1.2 0x009E1520 PC1.1 0x009A9F50 PC1.0 0x009A04D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B040 XB1.2.1 0x82A18D08 PC1.2 0x00A1AD60 PC1.1 0x009F1720 PC1.0 0x009E00A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35918 XB1.2.1 ? PC1.2 0x00B35918 PC1.1 0x00AF20D4 PC1.0 0x00ADA49C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker10DeltaZ("fFurnitureMarker10DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1830 XB1.2.1 0x829E30D8 PC1.2 0x009E1550 PC1.1 0x009A9F70 PC1.0 0x009A04F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B050 XB1.2.1 0x82A18D18 PC1.2 0x00A1AD70 PC1.1 0x009F1730 PC1.0 0x009E00B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35920 XB1.2.1 ? PC1.2 0x00B35920 PC1.1 0x00AF21C0 PC1.0 0x00ADA588 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker11DeltaX("fFurnitureMarker11DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1860 XB1.2.1 0x829E3118 PC1.2 0x009E1580 PC1.1 0x009A9F90 PC1.0 0x009A0510 XB1.0 ?.
// DEST PC1.2.1 0x00A1B060 XB1.2.1 0x82A18D28 PC1.2 0x00A1AD80 PC1.1 0x009F1740 PC1.0 0x009E00C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35928 XB1.2.1 ? PC1.2 0x00B35928 PC1.1 0x00AF2000 PC1.0 0x00ADA3C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker11DeltaY("fFurnitureMarker11DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1890 XB1.2.1 0x829E3158 PC1.2 0x009E15B0 PC1.1 0x009A9FB0 PC1.0 0x009A0530 XB1.0 ?.
// DEST PC1.2.1 0x00A1B070 XB1.2.1 0x82A18D38 PC1.2 0x00A1AD90 PC1.1 0x009F1750 PC1.0 0x009E00D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35930 XB1.2.1 ? PC1.2 0x00B35930 PC1.1 0x00AF20BC PC1.0 0x00ADA484 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker11DeltaZ("fFurnitureMarker11DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E18C0 XB1.2.1 0x829E3198 PC1.2 0x009E15E0 PC1.1 0x009A9FD0 PC1.0 0x009A0550 XB1.0 ?.
// DEST PC1.2.1 0x00A1B080 XB1.2.1 0x82A18D48 PC1.2 0x00A1ADA0 PC1.1 0x009F1760 PC1.0 0x009E00E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35938 XB1.2.1 ? PC1.2 0x00B35938 PC1.1 0x00AF21E0 PC1.0 0x00ADA5A8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker12DeltaX("fFurnitureMarker12DeltaX", 0.0f);
// INIT PC1.2.1 0x009E18F0 XB1.2.1 0x829E31D8 PC1.2 0x009E1610 PC1.1 0x009A9FF0 PC1.0 0x009A0570 XB1.0 ?.
// DEST PC1.2.1 0x00A1B090 XB1.2.1 0x82A18D58 PC1.2 0x00A1ADB0 PC1.1 0x009F1770 PC1.0 0x009E00F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35940 XB1.2.1 ? PC1.2 0x00B35940 PC1.1 0x00AF2030 PC1.0 0x00ADA3F8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker12DeltaY("fFurnitureMarker12DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1920 XB1.2.1 0x829E3218 PC1.2 0x009E1640 PC1.1 0x009AA010 PC1.0 0x009A0590 XB1.0 ?.
// DEST PC1.2.1 0x00A1B0A0 XB1.2.1 0x82A18D68 PC1.2 0x00A1ADC0 PC1.1 0x009F1780 PC1.0 0x009E0100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35948 XB1.2.1 ? PC1.2 0x00B35948 PC1.1 0x00AF20F4 PC1.0 0x00ADA4BC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker12DeltaZ("fFurnitureMarker12DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1950 XB1.2.1 0x829E3258 PC1.2 0x009E1670 PC1.1 0x009AA030 PC1.0 0x009A05B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B0B0 XB1.2.1 0x82A18D78 PC1.2 0x00A1ADD0 PC1.1 0x009F1790 PC1.0 0x009E0110 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35950 XB1.2.1 ? PC1.2 0x00B35950 PC1.1 0x00AF21C8 PC1.0 0x00ADA590 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker13DeltaX("fFurnitureMarker13DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1980 XB1.2.1 0x829E3298 PC1.2 0x009E16A0 PC1.1 0x009AA050 PC1.0 0x009A05D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B0C0 XB1.2.1 0x82A18D88 PC1.2 0x00A1ADE0 PC1.1 0x009F17A0 PC1.0 0x009E0120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35958 XB1.2.1 ? PC1.2 0x00B35958 PC1.1 0x00AF2028 PC1.0 0x00ADA3F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker13DeltaY("fFurnitureMarker13DeltaY", 0.0f);
// INIT PC1.2.1 0x009E19B0 XB1.2.1 0x829E32D8 PC1.2 0x009E16D0 PC1.1 0x009AA070 PC1.0 0x009A05F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B0D0 XB1.2.1 0x82A18D98 PC1.2 0x00A1ADF0 PC1.1 0x009F17B0 PC1.0 0x009E0130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35960 XB1.2.1 ? PC1.2 0x00B35960 PC1.1 0x00AF2264 PC1.0 0x00ADA62C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker13DeltaZ("fFurnitureMarker13DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E19E0 XB1.2.1 0x829E3318 PC1.2 0x009E1700 PC1.1 0x009AA090 PC1.0 0x009A0610 XB1.0 ?.
// DEST PC1.2.1 0x00A1B0E0 XB1.2.1 0x82A18DA8 PC1.2 0x00A1AE00 PC1.1 0x009F17C0 PC1.0 0x009E0140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35968 XB1.2.1 ? PC1.2 0x00B35968 PC1.1 0x00AF2224 PC1.0 0x00ADA5EC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker14DeltaX("fFurnitureMarker14DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1A10 XB1.2.1 0x829E3358 PC1.2 0x009E1730 PC1.1 0x009AA0B0 PC1.0 0x009A0630 XB1.0 ?.
// DEST PC1.2.1 0x00A1B0F0 XB1.2.1 0x82A18DB8 PC1.2 0x00A1AE10 PC1.1 0x009F17D0 PC1.0 0x009E0150 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35970 XB1.2.1 ? PC1.2 0x00B35970 PC1.1 0x00AF2088 PC1.0 0x00ADA450 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker14DeltaY("fFurnitureMarker14DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1A40 XB1.2.1 0x829E3398 PC1.2 0x009E1760 PC1.1 0x009AA0D0 PC1.0 0x009A0650 XB1.0 ?.
// DEST PC1.2.1 0x00A1B100 XB1.2.1 0x82A18DC8 PC1.2 0x00A1AE20 PC1.1 0x009F17E0 PC1.0 0x009E0160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35978 XB1.2.1 ? PC1.2 0x00B35978 PC1.1 0x00AF2110 PC1.0 0x00ADA4D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker14DeltaZ("fFurnitureMarker14DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1A70 XB1.2.1 0x829E33D8 PC1.2 0x009E1790 PC1.1 0x009AA0F0 PC1.0 0x009A0670 XB1.0 ?.
// DEST PC1.2.1 0x00A1B110 XB1.2.1 0x82A18DD8 PC1.2 0x00A1AE30 PC1.1 0x009F17F0 PC1.0 0x009E0170 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35980 XB1.2.1 ? PC1.2 0x00B35980 PC1.1 0x00AF228C PC1.0 0x00ADA654 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker15DeltaX("fFurnitureMarker15DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1AA0 XB1.2.1 0x829E3418 PC1.2 0x009E17C0 PC1.1 0x009AA110 PC1.0 0x009A0690 XB1.0 ?.
// DEST PC1.2.1 0x00A1B120 XB1.2.1 0x82A18DE8 PC1.2 0x00A1AE40 PC1.1 0x009F1800 PC1.0 0x009E0180 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35988 XB1.2.1 ? PC1.2 0x00B35988 PC1.1 0x00AF2168 PC1.0 0x00ADA530 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker15DeltaY("fFurnitureMarker15DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1AD0 XB1.2.1 0x829E3458 PC1.2 0x009E17F0 PC1.1 0x009AA130 PC1.0 0x009A06B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B130 XB1.2.1 0x82A18DF8 PC1.2 0x00A1AE50 PC1.1 0x009F1810 PC1.0 0x009E0190 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35990 XB1.2.1 ? PC1.2 0x00B35990 PC1.1 0x00AF2064 PC1.0 0x00ADA42C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker15DeltaZ("fFurnitureMarker15DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1B00 XB1.2.1 0x829E3498 PC1.2 0x009E1820 PC1.1 0x009AA150 PC1.0 0x009A06D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B140 XB1.2.1 0x82A18E08 PC1.2 0x00A1AE60 PC1.1 0x009F1820 PC1.0 0x009E01A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35998 XB1.2.1 ? PC1.2 0x00B35998 PC1.1 0x00AF21E8 PC1.0 0x00ADA5B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker16DeltaX("fFurnitureMarker16DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1B30 XB1.2.1 0x829E34D8 PC1.2 0x009E1850 PC1.1 0x009AA170 PC1.0 0x009A06F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B150 XB1.2.1 0x82A18E18 PC1.2 0x00A1AE70 PC1.1 0x009F1830 PC1.0 0x009E01B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359A0 XB1.2.1 ? PC1.2 0x00B359A0 PC1.1 0x00AF2010 PC1.0 0x00ADA3D8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker16DeltaY("fFurnitureMarker16DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1B60 XB1.2.1 0x829E3518 PC1.2 0x009E1880 PC1.1 0x009AA190 PC1.0 0x009A0710 XB1.0 ?.
// DEST PC1.2.1 0x00A1B160 XB1.2.1 0x82A18E28 PC1.2 0x00A1AE80 PC1.1 0x009F1840 PC1.0 0x009E01C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359A8 XB1.2.1 ? PC1.2 0x00B359A8 PC1.1 0x00AF1FE8 PC1.0 0x00ADA3B0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker16DeltaZ("fFurnitureMarker16DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1B90 XB1.2.1 0x829E3558 PC1.2 0x009E18B0 PC1.1 0x009AA1B0 PC1.0 0x009A0730 XB1.0 ?.
// DEST PC1.2.1 0x00A1B170 XB1.2.1 0x82A18E38 PC1.2 0x00A1AE90 PC1.1 0x009F1850 PC1.0 0x009E01D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359B0 XB1.2.1 ? PC1.2 0x00B359B0 PC1.1 0x00AF2200 PC1.0 0x00ADA5C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker17DeltaX("fFurnitureMarker17DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1BC0 XB1.2.1 0x829E3598 PC1.2 0x009E18E0 PC1.1 0x009AA1D0 PC1.0 0x009A0750 XB1.0 ?.
// DEST PC1.2.1 0x00A1B180 XB1.2.1 0x82A18E48 PC1.2 0x00A1AEA0 PC1.1 0x009F1860 PC1.0 0x009E01E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359B8 XB1.2.1 ? PC1.2 0x00B359B8 PC1.1 0x00AF2128 PC1.0 0x00ADA4F0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker17DeltaY("fFurnitureMarker17DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1BF0 XB1.2.1 0x829E35D8 PC1.2 0x009E1910 PC1.1 0x009AA1F0 PC1.0 0x009A0770 XB1.0 ?.
// DEST PC1.2.1 0x00A1B190 XB1.2.1 0x82A18E58 PC1.2 0x00A1AEB0 PC1.1 0x009F1870 PC1.0 0x009E01F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359C0 XB1.2.1 ? PC1.2 0x00B359C0 PC1.1 0x00AF2298 PC1.0 0x00ADA660 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker17DeltaZ("fFurnitureMarker17DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1C20 XB1.2.1 0x829E3618 PC1.2 0x009E1940 PC1.1 0x009AA210 PC1.0 0x009A0790 XB1.0 ?.
// DEST PC1.2.1 0x00A1B1A0 XB1.2.1 0x82A18E68 PC1.2 0x00A1AEC0 PC1.1 0x009F1880 PC1.0 0x009E0200 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359C8 XB1.2.1 ? PC1.2 0x00B359C8 PC1.1 0x00AF2154 PC1.0 0x00ADA51C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker18DeltaX("fFurnitureMarker18DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1C50 XB1.2.1 0x829E3658 PC1.2 0x009E1970 PC1.1 0x009AA230 PC1.0 0x009A07B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B1B0 XB1.2.1 0x82A18E78 PC1.2 0x00A1AED0 PC1.1 0x009F1890 PC1.0 0x009E0210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359D0 XB1.2.1 ? PC1.2 0x00B359D0 PC1.1 0x00AF2178 PC1.0 0x00ADA540 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker18DeltaY("fFurnitureMarker18DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1C80 XB1.2.1 0x829E3698 PC1.2 0x009E19A0 PC1.1 0x009AA250 PC1.0 0x009A07D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B1C0 XB1.2.1 0x82A18E88 PC1.2 0x00A1AEE0 PC1.1 0x009F18A0 PC1.0 0x009E0220 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359D8 XB1.2.1 ? PC1.2 0x00B359D8 PC1.1 0x00AF227C PC1.0 0x00ADA644 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker18DeltaZ("fFurnitureMarker18DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1CB0 XB1.2.1 0x829E36D8 PC1.2 0x009E19D0 PC1.1 0x009AA270 PC1.0 0x009A07F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B1D0 XB1.2.1 0x82A18E98 PC1.2 0x00A1AEF0 PC1.1 0x009F18B0 PC1.0 0x009E0230 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359E0 XB1.2.1 ? PC1.2 0x00B359E0 PC1.1 0x00AF20C4 PC1.0 0x00ADA48C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker19DeltaX("fFurnitureMarker19DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1CE0 XB1.2.1 0x829E3718 PC1.2 0x009E1A00 PC1.1 0x009AA290 PC1.0 0x009A0810 XB1.0 ?.
// DEST PC1.2.1 0x00A1B1E0 XB1.2.1 0x82A18EA8 PC1.2 0x00A1AF00 PC1.1 0x009F18C0 PC1.0 0x009E0240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359E8 XB1.2.1 ? PC1.2 0x00B359E8 PC1.1 0x00AF22A4 PC1.0 0x00ADA66C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker19DeltaY("fFurnitureMarker19DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1D10 XB1.2.1 0x829E3758 PC1.2 0x009E1A30 PC1.1 0x009AA2B0 PC1.0 0x009A0830 XB1.0 ?.
// DEST PC1.2.1 0x00A1B1F0 XB1.2.1 0x82A18EB8 PC1.2 0x00A1AF10 PC1.1 0x009F18D0 PC1.0 0x009E0250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359F0 XB1.2.1 ? PC1.2 0x00B359F0 PC1.1 0x00AF2038 PC1.0 0x00ADA400 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker19DeltaZ("fFurnitureMarker19DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1D40 XB1.2.1 0x829E3798 PC1.2 0x009E1A60 PC1.1 0x009AA2D0 PC1.0 0x009A0850 XB1.0 ?.
// DEST PC1.2.1 0x00A1B200 XB1.2.1 0x82A18EC8 PC1.2 0x00A1AF20 PC1.1 0x009F18E0 PC1.0 0x009E0260 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B359F8 XB1.2.1 ? PC1.2 0x00B359F8 PC1.1 0x00AF20E4 PC1.0 0x00ADA4AC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker20DeltaX("fFurnitureMarker20DeltaX", 0.0f);
// INIT PC1.2.1 0x009E1D70 XB1.2.1 0x829E37D8 PC1.2 0x009E1A90 PC1.1 0x009AA2F0 PC1.0 0x009A0870 XB1.0 ?.
// DEST PC1.2.1 0x00A1B210 XB1.2.1 0x82A18ED8 PC1.2 0x00A1AF30 PC1.1 0x009F18F0 PC1.0 0x009E0270 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A00 XB1.2.1 ? PC1.2 0x00B35A00 PC1.1 0x00AF207C PC1.0 0x00ADA444 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker20DeltaY("fFurnitureMarker20DeltaY", 0.0f);
// INIT PC1.2.1 0x009E1DA0 XB1.2.1 0x829E3818 PC1.2 0x009E1AC0 PC1.1 0x009AA310 PC1.0 0x009A0890 XB1.0 ?.
// DEST PC1.2.1 0x00A1B220 XB1.2.1 0x82A18EE8 PC1.2 0x00A1AF40 PC1.1 0x009F1900 PC1.0 0x009E0280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A08 XB1.2.1 ? PC1.2 0x00B35A08 PC1.1 0x00AF2250 PC1.0 0x00ADA618 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker20DeltaZ("fFurnitureMarker20DeltaZ", 0.0f);
// INIT PC1.2.1 0x009E1DD0 XB1.2.1 0x829E3858 PC1.2 0x009E1AF0 PC1.1 0x009AA330 PC1.0 0x009A08B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B230 XB1.2.1 0x82A18EF8 PC1.2 0x00A1AF50 PC1.1 0x009F1910 PC1.0 0x009E0290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A10 XB1.2.1 ? PC1.2 0x00B35A10 PC1.1 0x00AF1FF0 PC1.0 0x00ADA3B8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker01HeadingDelta("fFurnitureMarker01HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1E00 XB1.2.1 0x829E3898 PC1.2 0x009E1B20 PC1.1 0x009AA350 PC1.0 0x009A08D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B240 XB1.2.1 0x82A18F08 PC1.2 0x00A1AF60 PC1.1 0x009F1920 PC1.0 0x009E02A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A18 XB1.2.1 ? PC1.2 0x00B35A18 PC1.1 0x00AF2190 PC1.0 0x00ADA558 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker02HeadingDelta("fFurnitureMarker02HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1E30 XB1.2.1 0x829E38D8 PC1.2 0x009E1B50 PC1.1 0x009AA370 PC1.0 0x009A08F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B250 XB1.2.1 0x82A18F18 PC1.2 0x00A1AF70 PC1.1 0x009F1930 PC1.0 0x009E02B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A20 XB1.2.1 ? PC1.2 0x00B35A20 PC1.1 0x00AF2284 PC1.0 0x00ADA64C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker03HeadingDelta("fFurnitureMarker03HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1E60 XB1.2.1 0x829E3918 PC1.2 0x009E1B80 PC1.1 0x009AA390 PC1.0 0x009A0910 XB1.0 ?.
// DEST PC1.2.1 0x00A1B260 XB1.2.1 0x82A18F28 PC1.2 0x00A1AF80 PC1.1 0x009F1940 PC1.0 0x009E02C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A28 XB1.2.1 ? PC1.2 0x00B35A28 PC1.1 0x00AF20AC PC1.0 0x00ADA474 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker04HeadingDelta("fFurnitureMarker04HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1E90 XB1.2.1 0x829E3958 PC1.2 0x009E1BB0 PC1.1 0x009AA3B0 PC1.0 0x009A0930 XB1.0 ?.
// DEST PC1.2.1 0x00A1B270 XB1.2.1 0x82A18F38 PC1.2 0x00A1AF90 PC1.1 0x009F1950 PC1.0 0x009E02D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A30 XB1.2.1 ? PC1.2 0x00B35A30 PC1.1 0x00AF2118 PC1.0 0x00ADA4E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker05HeadingDelta("fFurnitureMarker05HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1EC0 XB1.2.1 0x829E3998 PC1.2 0x009E1BE0 PC1.1 0x009AA3D0 PC1.0 0x009A0950 XB1.0 ?.
// DEST PC1.2.1 0x00A1B280 XB1.2.1 0x82A18F48 PC1.2 0x00A1AFA0 PC1.1 0x009F1960 PC1.0 0x009E02E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A38 XB1.2.1 ? PC1.2 0x00B35A38 PC1.1 0x00AF21F8 PC1.0 0x00ADA5C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker06HeadingDelta("fFurnitureMarker06HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1EF0 XB1.2.1 0x829E39D8 PC1.2 0x009E1C10 PC1.1 0x009AA3F0 PC1.0 0x009A0970 XB1.0 ?.
// DEST PC1.2.1 0x00A1B290 XB1.2.1 0x82A18F58 PC1.2 0x00A1AFB0 PC1.1 0x009F1970 PC1.0 0x009E02F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A40 XB1.2.1 ? PC1.2 0x00B35A40 PC1.1 0x00AF20B4 PC1.0 0x00ADA47C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker07HeadingDelta("fFurnitureMarker07HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1F20 XB1.2.1 0x829E3A18 PC1.2 0x009E1C40 PC1.1 0x009AA410 PC1.0 0x009A0990 XB1.0 ?.
// DEST PC1.2.1 0x00A1B2A0 XB1.2.1 0x82A18F68 PC1.2 0x00A1AFC0 PC1.1 0x009F1980 PC1.0 0x009E0300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A48 XB1.2.1 ? PC1.2 0x00B35A48 PC1.1 0x00AF2008 PC1.0 0x00ADA3D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker08HeadingDelta("fFurnitureMarker08HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1F50 XB1.2.1 0x829E3A58 PC1.2 0x009E1C70 PC1.1 0x009AA430 PC1.0 0x009A09B0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B2B0 XB1.2.1 0x82A18F78 PC1.2 0x00A1AFD0 PC1.1 0x009F1990 PC1.0 0x009E0310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A50 XB1.2.1 ? PC1.2 0x00B35A50 PC1.1 0x00AF21A8 PC1.0 0x00ADA570 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker09HeadingDelta("fFurnitureMarker09HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1F80 XB1.2.1 0x829E3A98 PC1.2 0x009E1CA0 PC1.1 0x009AA450 PC1.0 0x009A09D0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B2C0 XB1.2.1 0x82A18F88 PC1.2 0x00A1AFE0 PC1.1 0x009F19A0 PC1.0 0x009E0320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A58 XB1.2.1 ? PC1.2 0x00B35A58 PC1.1 0x00AF205C PC1.0 0x00ADA424 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker10HeadingDelta("fFurnitureMarker10HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1FB0 XB1.2.1 0x829E3AD8 PC1.2 0x009E1CD0 PC1.1 0x009AA470 PC1.0 0x009A09F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B2D0 XB1.2.1 0x82A18F98 PC1.2 0x00A1AFF0 PC1.1 0x009F19B0 PC1.0 0x009E0330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A60 XB1.2.1 ? PC1.2 0x00B35A60 PC1.1 0x00AF2198 PC1.0 0x00ADA560 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker11HeadingDelta("fFurnitureMarker11HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E1FE0 XB1.2.1 0x829E3B18 PC1.2 0x009E1D00 PC1.1 0x009AA490 PC1.0 0x009A0A10 XB1.0 ?.
// DEST PC1.2.1 0x00A1B2E0 XB1.2.1 0x82A18FA8 PC1.2 0x00A1B000 PC1.1 0x009F19C0 PC1.0 0x009E0340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A68 XB1.2.1 ? PC1.2 0x00B35A68 PC1.1 0x00AF20DC PC1.0 0x00ADA4A4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker12HeadingDelta("fFurnitureMarker12HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E2010 XB1.2.1 0x829E3B58 PC1.2 0x009E1D30 PC1.1 0x009AA4B0 PC1.0 0x009A0A30 XB1.0 ?.
// DEST PC1.2.1 0x00A1B2F0 XB1.2.1 0x82A18FB8 PC1.2 0x00A1B010 PC1.1 0x009F19D0 PC1.0 0x009E0350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A70 XB1.2.1 ? PC1.2 0x00B35A70 PC1.1 0x00AF221C PC1.0 0x00ADA5E4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker13HeadingDelta("fFurnitureMarker13HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E2040 XB1.2.1 0x829E3B98 PC1.2 0x009E1D60 PC1.1 0x009AA4D0 PC1.0 0x009A0A50 XB1.0 ?.
// DEST PC1.2.1 0x00A1B300 XB1.2.1 0x82A18FC8 PC1.2 0x00A1B020 PC1.1 0x009F19E0 PC1.0 0x009E0360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A78 XB1.2.1 ? PC1.2 0x00B35A78 PC1.1 0x00AF20A0 PC1.0 0x00ADA468 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker14HeadingDelta("fFurnitureMarker14HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E2070 XB1.2.1 0x829E3BD8 PC1.2 0x009E1D90 PC1.1 0x009AA4F0 PC1.0 0x009A0A70 XB1.0 ?.
// DEST PC1.2.1 0x00A1B310 XB1.2.1 0x82A18FD8 PC1.2 0x00A1B030 PC1.1 0x009F19F0 PC1.0 0x009E0370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A80 XB1.2.1 ? PC1.2 0x00B35A80 PC1.1 0x00AF2018 PC1.0 0x00ADA3E0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker15HeadingDelta("fFurnitureMarker15HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E20A0 XB1.2.1 0x829E3C18 PC1.2 0x009E1DC0 PC1.1 0x009AA510 PC1.0 0x009A0A90 XB1.0 ?.
// DEST PC1.2.1 0x00A1B320 XB1.2.1 0x82A18FE8 PC1.2 0x00A1B040 PC1.1 0x009F1A00 PC1.0 0x009E0380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A88 XB1.2.1 ? PC1.2 0x00B35A88 PC1.1 0x00AF2180 PC1.0 0x00ADA548 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker16HeadingDelta("fFurnitureMarker16HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E20D0 XB1.2.1 0x829E3C58 PC1.2 0x009E1DF0 PC1.1 0x009AA530 PC1.0 0x009A0AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B330 XB1.2.1 0x82A18FF8 PC1.2 0x00A1B050 PC1.1 0x009F1A10 PC1.0 0x009E0390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A90 XB1.2.1 ? PC1.2 0x00B35A90 PC1.1 0x00AF20EC PC1.0 0x00ADA4B4 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker17HeadingDelta("fFurnitureMarker17HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E2100 XB1.2.1 0x829E3C98 PC1.2 0x009E1E20 PC1.1 0x009AA550 PC1.0 0x009A0AD0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B340 XB1.2.1 0x82A19008 PC1.2 0x00A1B060 PC1.1 0x009F1A20 PC1.0 0x009E03A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35A98 XB1.2.1 ? PC1.2 0x00B35A98 PC1.1 0x00AF2098 PC1.0 0x00ADA460 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker18HeadingDelta("fFurnitureMarker18HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E2130 XB1.2.1 0x829E3CD8 PC1.2 0x009E1E50 PC1.1 0x009AA570 PC1.0 0x009A0AF0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B350 XB1.2.1 0x82A19018 PC1.2 0x00A1B070 PC1.1 0x009F1A30 PC1.0 0x009E03B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AA0 XB1.2.1 ? PC1.2 0x00B35AA0 PC1.1 0x00AF2188 PC1.0 0x00ADA550 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker19HeadingDelta("fFurnitureMarker19HeadingDelta", 0.0f);
// INIT PC1.2.1 0x009E2160 XB1.2.1 0x829E3D18 PC1.2 0x009E1E80 PC1.1 0x009AA590 PC1.0 0x009A0B10 XB1.0 ?.
// DEST PC1.2.1 0x00A1B360 XB1.2.1 0x82A19028 PC1.2 0x00A1B080 PC1.1 0x009F1A40 PC1.0 0x009E03C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35AA8 XB1.2.1 ? PC1.2 0x00B35AA8 PC1.1 0x00AF2020 PC1.0 0x00ADA3E8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fFurnitureMarker20HeadingDelta("fFurnitureMarker20HeadingDelta", 0.0f);

// One furniture marker's offset and heading settings.
// Type location src: inferred.
struct FurnitureMarkerEntry
{
    Setting* pX;  // Name src: inferred
    Setting* pY;  // Name src: inferred
    Setting* pZ;  // Name src: inferred
    Setting* pHeading;  // Name src: inferred
};

// GLOBAL PC1.2.1 0x00B07F48 XB1.2.1 ? PC1.2 0x00B07F48 PC1.1 0x00AC91DC PC1.0 0x00AB3BDC XB1.0 ?. Name src: inferred
FurnitureMarkerEntry g_furnitureMarkerEntries[20] =
{
    { &fFurnitureMarker01DeltaX, &fFurnitureMarker01DeltaY, &fFurnitureMarker01DeltaZ, &fFurnitureMarker01HeadingDelta },
    { &fFurnitureMarker02DeltaX, &fFurnitureMarker02DeltaY, &fFurnitureMarker02DeltaZ, &fFurnitureMarker02HeadingDelta },
    { &fFurnitureMarker03DeltaX, &fFurnitureMarker03DeltaY, &fFurnitureMarker03DeltaZ, &fFurnitureMarker03HeadingDelta },
    { &fFurnitureMarker04DeltaX, &fFurnitureMarker04DeltaY, &fFurnitureMarker04DeltaZ, &fFurnitureMarker04HeadingDelta },
    { &fFurnitureMarker05DeltaX, &fFurnitureMarker05DeltaY, &fFurnitureMarker05DeltaZ, &fFurnitureMarker05HeadingDelta },
    { &fFurnitureMarker06DeltaX, &fFurnitureMarker06DeltaY, &fFurnitureMarker06DeltaZ, &fFurnitureMarker06HeadingDelta },
    { &fFurnitureMarker07DeltaX, &fFurnitureMarker07DeltaY, &fFurnitureMarker07DeltaZ, &fFurnitureMarker07HeadingDelta },
    { &fFurnitureMarker08DeltaX, &fFurnitureMarker08DeltaY, &fFurnitureMarker08DeltaZ, &fFurnitureMarker08HeadingDelta },
    { &fFurnitureMarker09DeltaX, &fFurnitureMarker09DeltaY, &fFurnitureMarker09DeltaZ, &fFurnitureMarker09HeadingDelta },
    { &fFurnitureMarker10DeltaX, &fFurnitureMarker10DeltaY, &fFurnitureMarker10DeltaZ, &fFurnitureMarker10HeadingDelta },
    { &fFurnitureMarker11DeltaX, &fFurnitureMarker11DeltaY, &fFurnitureMarker11DeltaZ, &fFurnitureMarker11HeadingDelta },
    { &fFurnitureMarker12DeltaX, &fFurnitureMarker12DeltaY, &fFurnitureMarker12DeltaZ, &fFurnitureMarker12HeadingDelta },
    { &fFurnitureMarker13DeltaX, &fFurnitureMarker13DeltaY, &fFurnitureMarker13DeltaZ, &fFurnitureMarker13HeadingDelta },
    { &fFurnitureMarker14DeltaX, &fFurnitureMarker14DeltaY, &fFurnitureMarker14DeltaZ, &fFurnitureMarker14HeadingDelta },
    { &fFurnitureMarker15DeltaX, &fFurnitureMarker15DeltaY, &fFurnitureMarker15DeltaZ, &fFurnitureMarker15HeadingDelta },
    { &fFurnitureMarker16DeltaX, &fFurnitureMarker16DeltaY, &fFurnitureMarker16DeltaZ, &fFurnitureMarker16HeadingDelta },
    { &fFurnitureMarker17DeltaX, &fFurnitureMarker17DeltaY, &fFurnitureMarker17DeltaZ, &fFurnitureMarker17HeadingDelta },
    { &fFurnitureMarker18DeltaX, &fFurnitureMarker18DeltaY, &fFurnitureMarker18DeltaZ, &fFurnitureMarker18HeadingDelta },
    { &fFurnitureMarker19DeltaX, &fFurnitureMarker19DeltaY, &fFurnitureMarker19DeltaZ, &fFurnitureMarker19HeadingDelta },
    { &fFurnitureMarker20DeltaX, &fFurnitureMarker20DeltaY, &fFurnitureMarker20DeltaZ, &fFurnitureMarker20HeadingDelta },
};

// Inlined Setting::GetFloatPtr.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* FurnitureSettingFloat(Setting* apSetting, float afZero)
{
    if (apSetting)
        return &apSetting->uValue.f;
    Setting::stdef.f = afZero;
    return &Setting::stdef.f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AEB40 XB1.2.1 0x821DEBB0 PC1.2 0x004AE850 PC1.1 0x004A6BB0 PC1.0 0x004A6D20 XB1.0 ?.
NiPoint3 TESFurniture::GetMarkerTargetOffset(UInt32 aiIndex, float afScale)
{
    NiPoint3 delta = NiPoint3::ZERO;
    if (aiIndex > 0 && aiIndex <= 20)
    {
        float fZero = 0.0f;
        delta.x = *FurnitureSettingFloat(g_furnitureMarkerEntries[aiIndex - 1].pX, fZero);
        delta.y = *FurnitureSettingFloat(g_furnitureMarkerEntries[aiIndex - 1].pY, fZero);
        delta.z = (afScale - 1.0f) * *FurnitureSettingFloat(g_furnitureMarkerEntries[aiIndex - 1].pZ, fZero);
    }
    return delta;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004AEBE0 XB1.2.1 ? PC1.2 0x004AE8F0 PC1.1 0x004A6C60 PC1.0 0x004A6DD0 XB1.0 ?.
float TESFurniture::GetMarkerHeadingOffset(UInt32 aiIndex)
{
    float fHeading = 0.0f;
    if (aiIndex > 0 && aiIndex <= 20)
    {
        Setting* pSetting = g_furnitureMarkerEntries[aiIndex - 1].pHeading;
        float* pValue;
        if (pSetting)
            pValue = &pSetting->uValue.f;
        else
        {
            Setting::stdef.f = fHeading;
            pValue = &Setting::stdef.f;
        }
        fHeading = *pValue;
    }
    return fHeading;
}

