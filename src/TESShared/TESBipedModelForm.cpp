// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESBipedModelForm.cpp).
#include "OBSE/Hooks_Blockhead.h"
#include "BSShared/BSXFlags.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <math.h>
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSFadeNode.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include <time.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"

// FUNCTION PC1.2.1 0x004690D0 XB1.2.1 0x8218FC58 PC1.2 0x00468F80 PC1.1 0x00462C70 PC1.0 0x00462CB0 XB1.0 ?.
TESBipedModelForm::TESBipedModelForm()
{
    InitializeDataComponent();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468CC0 XB1.2.1 0x8218FD88 PC1.2 0x00468B70 PC1.1 0x00462920 PC1.0 0x00462960 XB1.0 ?.
void TESBipedModelForm::InitializeDataComponent()
{
    bipedModelData.sBipedObjectSlots = 0;
    this->bipedModelData.sFlags = 0;
    bipedModel[SEX_MALE].InitializeDataComponent();
    worldModel[SEX_MALE].InitializeDataComponent();
    inventoryIcon[SEX_MALE].InitializeDataComponent();
    bipedModel[SEX_FEMALE].InitializeDataComponent();
    this->worldModel[SEX_FEMALE].InitializeDataComponent();
    this->inventoryIcon[SEX_FEMALE].InitializeDataComponent();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468D10 XB1.2.1 0x8218FE38 PC1.2 0x00468BC0 PC1.1 0x00462960 PC1.0 0x004629A0 XB1.0 ?.
void TESBipedModelForm::ClearDataComponent()
{
    bipedModel[SEX_MALE].ClearDataComponent();
    worldModel[SEX_MALE].ClearDataComponent();
    inventoryIcon[SEX_MALE].ClearDataComponent();
    bipedModel[SEX_FEMALE].ClearDataComponent();
    this->worldModel[SEX_FEMALE].ClearDataComponent();
    this->inventoryIcon[SEX_FEMALE].ClearDataComponent();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00468D60 XB1.2.1 0x8218FED8 PC1.2 0x00468C10 PC1.1 0x004629A0 PC1.0 0x004629E0 XB1.0 ?.
void TESBipedModelForm::Save()
{
    TESForm::AddChunk(BMDT_ID, &bipedModelData, sizeof(bipedModelData));

    bipedModel[SEX_MALE].Save(MODL_ID, MODB_ID, MODT_ID);
    worldModel[SEX_MALE].Save(MOD2_ID, MO2B_ID, MO2T_ID);
    inventoryIcon[SEX_MALE].Save(ICON_ID);
    bipedModel[SEX_FEMALE].Save(MOD3_ID, MO3B_ID, MO3T_ID);
    this->worldModel[SEX_FEMALE].Save(MOD4_ID, MO4B_ID, MO4T_ID);
    this->inventoryIcon[SEX_FEMALE].Save(ICO2_ID);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468DF0 XB1.2.1 0x8218FFD0 PC1.2 0x00468CA0 PC1.1 0x00462A30 PC1.0 0x00462A70 XB1.0 ?.
void TESBipedModelForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESBipedModelForm* pCopy = dynamic_cast<TESBipedModelForm*>(apCopyFC);
    if (pCopy)
    {
        bipedModelData = pCopy->bipedModelData;
        bipedModel[SEX_MALE].CopyComponent(&pCopy->bipedModel[SEX_MALE]);
        worldModel[SEX_MALE].CopyComponent(&pCopy->worldModel[SEX_MALE]);
        inventoryIcon[SEX_MALE].CopyComponent(&pCopy->inventoryIcon[SEX_MALE]);
        bipedModel[SEX_FEMALE].CopyComponent(&pCopy->bipedModel[SEX_FEMALE]);
        this->worldModel[SEX_FEMALE].CopyComponent(&pCopy->worldModel[SEX_FEMALE]);
        this->inventoryIcon[SEX_FEMALE].CopyComponent(&pCopy->inventoryIcon[SEX_FEMALE]);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00468E80 XB1.2.1 0x821900C8 PC1.2 0x00468D30 PC1.1 0x00462AB0 PC1.0 0x00462AF0 XB1.0 ?.
bool TESBipedModelForm::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESBipedModelForm* pCompare = dynamic_cast<TESBipedModelForm*>(apCompareFC);
    if (!pCompare)
        return true;
    if (memcmp(&bipedModelData, &pCompare->bipedModelData, sizeof(BIPED_MODEL)))
        return true;
    if (bipedModel[SEX_MALE].CompareComponent(&pCompare->bipedModel[SEX_MALE]))
        return true;
    if (worldModel[SEX_MALE].CompareComponent(&pCompare->worldModel[SEX_MALE]))
        return true;
    if (inventoryIcon[SEX_MALE].CompareComponent(&pCompare->inventoryIcon[SEX_MALE]))
        return true;
    if (bipedModel[SEX_FEMALE].CompareComponent(&pCompare->bipedModel[SEX_FEMALE]))
        return true;
    if (this->worldModel[SEX_FEMALE].CompareComponent(&pCompare->worldModel[SEX_FEMALE]))
        return true;
    if (this->inventoryIcon[SEX_FEMALE].CompareComponent(&pCompare->inventoryIcon[SEX_FEMALE]))
        return true;
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468FD0 XB1.2.1 ? PC1.2 0x00468E80 PC1.1 0x00462B50 PC1.0 0x00462B90 XB1.0 ?.
bool TESBipedModelForm::FillsMatchingBipedSlots(TESBipedModelForm* apOtherBiped)
{
    return (bipedModelData.sBipedObjectSlots & apOtherBiped->bipedModelData.sBipedObjectSlots) ? true : false;
}

// Compiler-generated; emitted here for the icon arrays.
// FUNCTION PC1.2.1 0x004B9C30 XB1.2.1 ? PC1.2 0x004B9970 PC1.1 0x00412110 PC1.0 0x004B1110 XB1.0 ?.

// FUNCTION PC1.2.1 0x004B4B70 XB1.2.1 ? PC1.2 0x004B48F0 PC1.1 0x004AC220 PC1.0 0x004AC3C0 XB1.0 ?.
void DestroyTESBipedModelForm(TESBipedModelForm* form)
{
    form->~TESBipedModelForm();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00468FF0 XB1.2.1 ? PC1.2 0x00468EA0 PC1.1 0x00462B70 PC1.0 0x00462BB0 XB1.0 ?.
bool TESBipedModelForm::FillsBipedSlot(BIPED_OBJECT aeBipedSlot, bool abHairTest)
{
    if (abHairTest && aeBipedSlot == BO_HAIR && ((UInt8)bipedModelData.sBipedObjectSlots & aeBipedSlot))
        return false;
    return (this->bipedModelData.sBipedObjectSlots & (1 << aeBipedSlot)) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00469020 XB1.2.1 ? PC1.2 0x00468ED0 PC1.1 0x00462BA0 PC1.0 0x00462BE0 XB1.0 ?.
void TESBipedModelForm::SetFillsBipedSlot(BIPED_OBJECT aeBipedSlot, bool abVal)
{
    SInt32 imask = 1 << aeBipedSlot;
    if (abVal)
        bipedModelData.sBipedObjectSlots |= imask;
    else
        this->bipedModelData.sBipedObjectSlots &= ~imask;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469240 XB1.2.1 ? PC1.2 0x004690F0 PC1.1 0x00462DB0 PC1.0 0x00462DF0 XB1.0 ?.
TESModel* TESBipedModelForm::GetWorldTESModel(SEX aeSex)
{
    if (!worldModel[aeSex].cModel.Length() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return &this->worldModel[aeSex];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004691D0 XB1.2.1 0x82190240 PC1.2 0x00469080 PC1.1 0x00462D40 PC1.0 0x00462D80 XB1.0 ?.
void TESBipedModelForm::AddToBiped(BipedAnim* apBiped, SEX aeSex, BIPED_OBJECT aeBipedObject)
{
    if (aeSex == SEX_FEMALE && !bipedModel[SEX_FEMALE].cModel.Length())
        aeSex = SEX_MALE;
    apBiped->SetBipedPart(dynamic_cast<TESForm*>(this), &bipedModel[aeSex], aeBipedObject);
#ifdef VIBLIVION_OBSE
    OBSEHooks::WornModel(apBiped, dynamic_cast<TESForm*>(this), aeBipedObject);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469440 XB1.2.1 0x82190320 PC1.2 0x004692F0 PC1.1 0x00462FB0 PC1.0 0x00462FF0 XB1.0 ?.
const char* TESBipedModelForm::GetIcon(TESForm* apObj, TESObjectREFR* apRef)
{
    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(apObj);
    if (!pbipedModel)
        return 0;
    if (!apRef)
    {
        const char* pPath = pbipedModel->inventoryIcon[0].GetTextureName();
        return pPath ? pPath : "";
    }
    TESActorBase* powner = (TESActorBase*)apRef->GetOwner();
    SInt32 esex = 0;
    if (powner && powner->GetFormType() == NPC__ID)
        esex = powner->GetSex();
    return pbipedModel->GetIcon((SEX)esex);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00469050 XB1.2.1 ? PC1.2 0x00468F00 PC1.1 0x00462BD0 PC1.0 0x00462C10 XB1.0 ?.
UInt32 TESBipedModelForm::IsJewelry()
{
    bool bRingAmulet = ((bipedModelData.sBipedObjectSlots >> 6) & 1) ? true : false;
    bool bRing = ((this->bipedModelData.sBipedObjectSlots >> 7) & 1) ? true : false;
    bool bThird = ((bipedModelData.sBipedObjectSlots >> 8) & 1) ? true : false;
    if (bRingAmulet || bRing || bThird)
        return true;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00469080 XB1.2.1 ? PC1.2 0x00468F30 PC1.1 0x00462C00 PC1.0 0x00462C40 XB1.0 ?.
bool TESBipedModelForm::GetPlayable()
{
    return ((bipedModelData.sFlags >> 6) & 1) ? false : true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004691B0 XB1.2.1 ? PC1.2 0x00469060 PC1.1 0x00462C10 PC1.0 0x00462C50 XB1.0 ?.
TESBipedModelForm* TESBipedModelForm::GetFormAsBipedModel(TESForm* apForm)
{
    TESBipedModelForm* pbiped = 0;
    if (apForm)
    {
        switch (apForm->GetFormType())
        {
        case ARMO_ID:
            pbiped = static_cast<TESObjectARMO*>(apForm);
            break;
        case CLOT_ID:
            pbiped = static_cast<TESObjectCLOT*>(apForm);
            break;
        }
    }
    return pbiped;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004692E0 XB1.2.1 ? PC1.2 0x00469190 PC1.1 0x00462E50 PC1.0 0x00462E90 XB1.0 ?.
const char* TESBipedModelForm::GetWorldModel(SEX aeSex)
{
    if (!worldModel[aeSex].cModel.Length() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return this->worldModel[aeSex].GetModel();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004693E0 XB1.2.1 0x82190320 PC1.2 0x00469290 PC1.1 0x00462F50 PC1.0 0x00462F90 XB1.0 ?.
const char* TESBipedModelForm::GetWorldModel(TESForm* apObj, TESObjectREFR* apRef)
{
    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(apObj);
    if (!pbipedModel)
        return 0;
    if (!apRef)
        return pbipedModel->worldModel[0].GetModel();
    TESForm* powner = apRef->GetOwner();
    SEX esex = SEX_MALE;
    if (powner && powner->GetFormType() == NPC__ID)
        esex = static_cast<TESNPC*>(powner)->GetSex();
    return pbipedModel->GetWorldModel(esex);
}

// Picks the ground model of a biped form for the sex of the reference's owner.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004694A0 XB1.2.1 0x82190428 PC1.2 0x00469350 PC1.1 0x00463010 PC1.0 0x00463050 XB1.0 ?.
TESModel* TESBipedModelForm::GetWorldTESModel(TESForm* apObj, TESObjectREFR* apRef)
{
    TESBipedModelForm* pbipedModel = dynamic_cast<TESBipedModelForm*>(apObj);
    if (!pbipedModel)
        return 0;
    if (!apRef)
        return &pbipedModel->worldModel[0];
    TESForm* powner = apRef->GetOwner();
    UInt32 esex = 0;
    if (powner && powner->GetFormType() == NPC__ID)
        esex = ((TESActorBase*)(TESNPC*)powner)->GetSex();
    return pbipedModel->GetWorldTESModel((SEX)esex);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469290 XB1.2.1 0x82190530 PC1.2 0x00469140 PC1.1 0x00462E00 PC1.0 0x00462E40 XB1.0 ?.
TESModel* TESBipedModelForm::GetBipedTESModel(SEX aeSex)
{
    if (!bipedModel[aeSex].cModel.Length() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return &bipedModel[aeSex];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469330 XB1.2.1 0x821905A0 PC1.2 0x004691E0 PC1.1 0x00462EA0 PC1.0 0x00462EE0 XB1.0 ?.
const char* TESBipedModelForm::GetBipedModel(SEX aeSex)
{
    if (!bipedModel[aeSex].cModel.Length() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return bipedModel[aeSex].GetModel();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469380 XB1.2.1 ? PC1.2 0x00469230 PC1.1 0x00462EF0 PC1.0 0x00462F30 XB1.0 ?.
const char* TESBipedModelForm::GetIcon(SEX aeSex)
{
    if (!inventoryIcon[aeSex].GetTextureNameLength() && aeSex == SEX_FEMALE)
        aeSex = SEX_MALE;
    return this->inventoryIcon[aeSex].GetTextureName();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00469090 XB1.2.1 ? PC1.2 0x00468F40 PC1.1 0x00462C30 PC1.0 0x00462C70 XB1.0 ?.
void TESBipedModelForm::SetWorldModel(SEX aeSex, const char* apModelName)
{
    worldModel[aeSex].SetModel(apModelName);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004690B0 XB1.2.1 ? PC1.2 0x00468F60 PC1.1 0x00462C50 PC1.0 0x00462C90 XB1.0 ?.
void TESBipedModelForm::SetBipedModel(SEX aeSex, const char* apModelName)
{
    bipedModel[aeSex].SetModel(apModelName);
}
