// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectCONT.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/AI/AlchemyBench.h"
#include <malloc.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MenuGameSettings.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectCONT.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"

// FUNCTION PC1.2.1 0x004B6B00 XB1.2.1 0x821E89C8 PC1.2 0x004B6870 PC1.1 0x004AE030 PC1.0 0x004AE1C0 XB1.0 ?.
TESObjectCONT::~TESObjectCONT()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B6BD0 XB1.2.1 0x821E9718 PC1.2 0x004B6940 PC1.1 0x004AE0F0 PC1.0 0x004AE280 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B6CB0 XB1.2.1 0x821E8968 PC1.2 0x004B6A20 PC1.1 0x004AE1D0 PC1.0 0x004AE360 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6250 XB1.2.1 0x821E8A98 PC1.2 0x004B5FC0 PC1.1 0x004AD800 PC1.0 0x004AD990 XB1.0 ?.
void TESObjectCONT::InitializeData()
{
    cContFlags = 0;
    pOpenSound = 0;
    pCloseSound = 0;
    TESForm::InitializeData();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B6290 XB1.2.1 0x821E8AB0 PC1.2 0x004B6000 PC1.1 0x004AD810 PC1.0 0x004AD9A0 XB1.0 ?.
void TESObjectCONT::InitItem()
{
    if (GetInitialized())
        return;
    TESScriptableForm::InitItem(this);
    TESContainer::InitItem(this);
    UInt32 itempint;
    if (itempint = (UInt32)(uintptr_t)pOpenSound)
    {
        AddCompileIndex(itempint, GetFile(-1));
        this->pOpenSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
        if (!pOpenSound)
        {
            Warning("Could not find open sound (%08X) for container '%s' (%08X).",
                         itempint, GetFormEditorID(), GetFormID());
        }
    }
    if (itempint = (UInt32)(uintptr_t)pCloseSound)
    {
        AddCompileIndex(itempint, GetFile(-1));
        this->pCloseSound = dynamic_cast<TESSound*>(TESForm::GetFormByNumericID(itempint));
        if (!pCloseSound)
        {
            Warning("Could not find open sound (%08X) for container '%s' (%08X).",
                         itempint, GetFormEditorID(), GetFormID());
        }
    }
    SetInitialized(1);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B63A0 XB1.2.1 0x821E8BD8 PC1.2 0x004B6110 PC1.1 0x004AD920 PC1.0 0x004ADAB0 XB1.0 ?.
bool TESObjectCONT::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != CONT_ID)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'ATAD':
            LoadData(apFile, &cContFlags, 1);
            break;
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
        case 'MANQ':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
                pCloseSound = (TESSound*)(uintptr_t)itempint;
            }
            break;
        case 'MANS':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
                pOpenSound = (TESSound*)(uintptr_t)itempint;
            }
            break;
        case 'OTNC':
            {
                CONTAINER_OBJECT_FILE cfile;
                memset(&cfile, 0, sizeof(cfile));
                apFile->GetChunkData(&cfile, sizeof(cfile));
                TESContainer::SetContainerInitialized(0);
                TESContainer::AddObject(&cfile);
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

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6580 XB1.2.1 0x821E8E78 PC1.2 0x004B62F0 PC1.1 0x004ADB00 PC1.0 0x004ADC90 XB1.0 ?.
void TESObjectCONT::Save()
{
    StartForm();
    TESFullName::Save();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    TESScriptableForm::Save();
    TESContainer::Save();
    SaveData(&cContFlags, 1);
    if (pOpenSound)
        AddChunk(SNAM_ID, this->pOpenSound->GetFormID());
    if (pCloseSound)
        AddChunk(CLNM_ID, this->pCloseSound->GetFormID());
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B6600 XB1.2.1 0x821E8FE0 PC1.2 0x004B6370 PC1.1 0x004ADB80 PC1.0 0x004ADD10 XB1.0 ?.
void TESObjectCONT::Copy(TESForm* apCopy)
{
    TESObjectCONT* cont = dynamic_cast<TESObjectCONT*>(apCopy);
    if (cont)
    {
        CopyAllComponents(apCopy);
        cContFlags = cont->cContFlags;
        pOpenSound = cont->pOpenSound;
        pCloseSound = cont->pCloseSound;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B6650 XB1.2.1 0x821E9050 PC1.2 0x004B63C0 PC1.1 0x004ADBD0 PC1.0 0x004ADD60 XB1.0 ?.
bool TESObjectCONT::Compare(TESForm* apCompare)
{
    TESObjectCONT* pComp = dynamic_cast<TESObjectCONT*>(apCompare);
    if (!pComp)
        return true;
    else if (CompareAllComponents(pComp))
        return true;
    else if (cContFlags != pComp->cContFlags)
        return true;
    else if (GetOpenSound() != pComp->GetOpenSound())
        return true;
    else
        return GetCloseSound() != pComp->GetCloseSound() ? true : false;
}

// Container waiting for the unlock message box.
// GLOBAL PC1.2.1 0x00B35B1C XB1.2.1 ? PC1.2 0x00B35B1C PC1.1 0x00AF2AE0 PC1.0 0x00ADAC00 XB1.0 ?. Name src: OR PDB
static TESObjectREFR* pstaticcontainer;
// GLOBAL PC1.2.1 0x00B38C30 XB1.2.1 ? PC1.2 0x00B38C30 PC1.1 0x00AF8540 PC1.0 0x00ADF5D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> sOpenedContainer;

// FUNCTION PC1.2.1 0x004B6BE0 XB1.2.1 0x821E8858 PC1.2 0x004B6950 PC1.1 0x004AE100 PC1.0 0x004AE290 XB1.0 ?.
TESObjectCONT::TESObjectCONT()
{
    SetFormType(CONT_ID);
    cContFlags = 0;
    pOpenSound = 0;
    pCloseSound = 0;
    TESForm::InitializeData();
}

// Message box callback that unlocks the container with its key.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B6260 XB1.2.1 0x821E9108 PC1.2 0x004B5FD0 PC1.1 0x004ADC30 PC1.0 0x004ADDC0 XB1.0 ?.
void TESObjectCONT::MessageActivateContainer()
{
    if (Interface::GetMessageMenuResult() == 1)
    {
        pstaticcontainer->Activate(pPlayer, 0, 0, 1);
        pstaticcontainer = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B66B0 XB1.2.1 0x821E9168 PC1.2 0x004B6420 PC1.1 0x004ADC60 PC1.0 0x004ADDF0 XB1.0 ?.
bool TESObjectCONT::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                             bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount)
{
    Actor* pActionActor = dynamic_cast<Actor*>(apActionRef);
#ifdef VIBLIVION
    // the player's alchemy bench opens its own menu
    if (pActionActor && pActionActor == (Actor*)pPlayer && alchemybench::OnActivate(apItemActivated))
        return true;
#endif
    PACKAGE_OBJECT_TYPE eUseItem = POTYPE_NONE;
    if (pActionActor)
    {
        bool bignorelock = apItemActivated->IsAnOwner(pActionActor, true);
        REFR_LOCK* pLock = apItemActivated->GetLock();
        if (pLock && pLock->IsLocked() && !bignorelock)
        {
            bool blockpick = pActionActor->HasObjects((TESBoundObject*)pLockpick, POTYPE_NONE, 1, 0, eUseItem);
            if (!blockpick)
                blockpick = pActionActor->HasObjects((TESBoundObject*)pSkeletonKey, POTYPE_NONE, 1, 0, eUseItem);
            TESForm* key = (TESForm*)pLock->pKey;
            if (key && pActionActor->HasObjects((TESBoundObject*)key, POTYPE_NONE, 1, 0, eUseItem))
            {
                if (pstaticcontainer || pActionActor != pPlayer)
                    return false;
                pstaticcontainer = apItemActivated;
                ExtraLock* pextralock = apItemActivated->GetExtraLock();
                if (pextralock)
                {
                    pextralock->UnLockDoor();
                    apItemActivated->AddLockChange();
                }
                Interface::CreateMessageMenu(sOpenedContainer.uValue.str, TESObjectCONT::MessageActivateContainer, 1, sOk.uValue.str, (const char*)0);
                return true;
            }
            if (pstaticcontainer)
                return false;
            if (!blockpick)
            {
                if (pActionActor == pPlayer)
                    Interface::ShowNotify(sNoLockPick.uValue.str, -1.0f, 0, 0);
                AudioManager* paudioManager = appMain->GetAudioManager();
                if (paudioManager)
                {
                    TESGameSoundHandle* psoundHand;
                    if (pActionActor == pPlayer)
                        psoundHand = paudioManager->GetSoundHandleByEditorName("DRSChestLocked", 0x121, true);
                    else
                        psoundHand = paudioManager->GetSoundHandleByEditorName("DRSChestLocked", 0x102, true);
                    if (psoundHand)
                    {
                        if (pActionActor != pPlayer)
                        {
                            NiPoint3 loc = apItemActivated->GetLocationOnReference();
                            psoundHand->SetPosition(loc.x, loc.y, loc.z);
                        }
                        psoundHand->Play(false);
                        delete psoundHand;
                    }
                }
            }
            else if (pActionActor == pPlayer)
            {
                ExtraLock* pextralock = apItemActivated->GetExtraLock();
                if (pextralock && pextralock->pLock->GetLevel() >= 100)
                {
                    Interface::ShowText(sImpossibleLock.uValue.str, 0, 1, 2.0f);
                }
                else
                    Interface::CreateLockPickMenu(apItemActivated);
            }
            else
            {
                Animation* panim = pActionActor->GetAnimation();
                if (panim)
                    panim->SpecialIdleFree(1, 0);
                TESIdleManager::SetUsedItem((TESObject*)pLockpick);
                TESIdleManager::SetUsedItemActivate(true);
                TESIdleManager::SetUsedItemLevel(1);
                pActionActor->GetCurrentAIProcess()->SetupSpecialIdle(pActionActor);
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
            return false;
        }
        if (pActionActor != pPlayer)
        {
            if (GetOpenSound() && apItemActivated && apItemActivated->Get3D())
            {
                AudioManager* paudioManager = appMain->GetAudioManager();
                if (paudioManager)
                {
                    UInt32 uiRefID = this->pOpenSound->GetFormID();
                    TESGameSoundHandle* psoundHand = paudioManager->GetSoundHandle(uiRefID, 0x102, 0);
                    if (psoundHand)
                    {
                        NiPoint3 loc = apItemActivated->GetLocationOnReference();
                        psoundHand->SetPosition(loc.x, loc.y, loc.z);
                        psoundHand->Play(false);
                        delete psoundHand;
                    }
                }
            }
        }
        if (pActionActor == pPlayer)
        {
            Interface::CreateContainerMenu(apItemActivated, 0, 1, 0);
            return true;
        }
        if (apObjecttoGet)
            apItemActivated->RemoveItem(apObjecttoGet, 0, aicount, 0, 0, pActionActor, 0, 0, 1, 0);
        if (pActionActor->IsNpc() && !apItemActivated->IsAnOwner(pActionActor, true) && apItemActivated->GetOwner())
            pActionActor->StealAlarm(apItemActivated, apObjecttoGet, aicount, 1, 0);
        return true;
    }
    return false;
}
