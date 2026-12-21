// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESForm.h).
#ifndef TESSHARED_TESFORM_H
#define TESSHARED_TESFORM_H

#include <string.h>
#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"
#include "OblivionVersion.h"
#ifdef XENON
#include "TESShared/TESSaveLoadGame.h"
#endif

class TESForm;
template <class Value> class BSTCaseInsensitiveStringMap;
template <> class BSTCaseInsensitiveStringMap<TESForm*>;

// Slot names follow xOBSE (obse/GameForms.h) where the disassembly agrees.

class TESFile;
template <class T> class BSStringT;
class TESObjectREFR;
class TESBoundObject;

// One entry per form type, indexed by TESForm::typeID. The signature is filled in
// at startup from the name ("GRUP" -> 'PURG').
// Type location src: inferred.
// CLASS FORM_ENUM_STRING. Name src: OR PDB
struct FORM_ENUM_STRING
{
    UInt8 cFormID;          // 00. Name src: OR PDB
    char* pFormString;      // 04. Name src: OR PDB
    UInt32 iFormString;     // 08. Name src: OR PDB
};

// GLOBAL PC1.2.1 0x00B05E00 XB1.2.1 ? PC1.2 0x00B05E00 PC1.1 0x00AC79E8 PC1.0 0x00AB23E8 XB1.0 ?. Name src: OR PDB
extern FORM_ENUM_STRING formEnumString[];

// Display names of the form types with editor pages ("Activator", ...).
// GLOBAL PC1.2.1 0x00B081D0 XB1.2.1 ? PC1.2 0x00B081D0 PC1.1 0x00AC9438 PC1.0 0x00AB3E38 XB1.0 ?. Name src: OR PDB
extern const char* objectLabel[36];
// Display names of the remaining form types ("Race", "Class", ...).
// GLOBAL PC1.2.1 0x00B06870 XB1.2.1 ? PC1.2 0x00B06870 PC1.1 0x00AC83A8 PC1.0 0x00AB2DA8 XB1.0 ?. Name src: OR PDB
extern const char* formString[22];

// Index into objectLabel, or -1.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047D640 XB1.2.1 ? PC1.2 0x0047D470 PC1.1 0x00476910 PC1.0 0x004769E0 XB1.0 ?.
int FormIDToObjectType(UInt8 type);
// Readable name of a form type. Name src: EXE
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047E190 XB1.2.1 ? PC1.2 0x0047DFB0 PC1.1 0x00476AE0 PC1.0 0x00476BB0 XB1.0 ?.
const char* FormIDToString(UInt8 type);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* GetFormTypeName(UInt32 type)
{
    return formEnumString[type].pFormString;
}

// Record and group header of the plugin file format (groups reuse it with the label in flags and the group type in iFormID).
// Type location src: inferred.
// CLASS FORM. Name src: OR PDB
struct FORM
{
    UInt32 form;            // 00. Name src: OR PDB
    UInt32 length;          // 04 size of the data after the header. Name src: OR PDB
    UInt32 flags;           // 08. Name src: OR PDB
    UInt32 iFormID;         // 0C. Name src: OR PDB
    UInt32 iVersionControl; // 10. Name src: OR PDB
};

// An open group of the file being read or written.
// Type location src: inferred.
// CLASS FORM_GROUP. Name src: OR PDB
struct FORM_GROUP
{
    FORM GroupData;         // 00. Name src: OR PDB
    UInt32 iGroupOffset;    // 14. Name src: OR PDB
};

#pragma pack(push, 2)
// Subrecord header: the type, then the size of the data that follows.
// Type location src: inferred.
// CLASS CHUNK. Name src: OR PDB
struct CHUNK
{
    UInt32 chunk;           // 00. Name src: OR PDB
    UInt16 length;          // 04. Name src: OR PDB
};
#pragma pack(pop)

// Record being written by TESForm::StartForm and the subrecord writers:
// a heap block that grows with every subrecord.

template <class T> class NiTLargeArray;
template <class T> class NiTArray;

template <class Key, class Value> class NiTPointerMap;

// Keyed by the form ID of a TESObject.


// Loads a form from the current record of a file.

// Returns the group order index of a record type.

#include "TESShared/FormComponentCollection.h"

template <class Key, class Value> class NiTPointerMap;

// Type location src: OR PDB.
// CLASS TESForm. Name src: EXE
class TESForm : public BaseFormComponent
{
    friend class TESRace;
    friend class TESObjectCELL;
    friend class PlayerCharacter;
    friend class Script;
    friend class TESActorBase;
    friend class TESBoundObject;
    friend class TESDataHandler;
    friend class TESFile;
    friend class TESObject;
    friend class TESObjectREFR;
    friend class TESSaveLoadGame;
    friend class TESSkill;
    friend class TESTopicInfo;
    friend class TESWorldSpace;
    // GLOBAL PC1.2.1 0x00B33C18 XB1.2.1 ? PC1.2 0x00B33C18 PC1.1 0x00AEDE08 PC1.0 0x00AD7AA0 XB1.0 ?. Name src: OR PDB
    static UInt32 iBufferSize;
    // GLOBAL PC1.2.1 0x00B33C14 XB1.2.1 ? PC1.2 0x00B33C14 PC1.1 0x00AEDE04 PC1.0 0x00AD7A9C XB1.0 ?. Name src: OR PDB
    static void* pFormBuffer;
public:
    static NiTPointerMap<unsigned int, TESForm*> allForms;
#ifdef VIBLIVION
    static void LockAllForms();
    static void UnlockAllForms();
    struct ScopedAllFormsLock
    {
        ScopedAllFormsLock() { LockAllForms(); }
        ~ScopedAllFormsLock() { UnlockAllForms(); }
    };
#endif
    // GLOBAL PC1.2.1 0x00B0614C XB1.2.1 ? PC1.2 0x00B0614C PC1.1 0x00AC7D24 PC1.0 0x00AB2724 XB1.0 ?. Name src: OR PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: 16-bit counts (movzx/dec word on the size fields).
    static NiTArray<TESForm*> alteredForms;
#else
    static NiTLargeArray<TESForm*> alteredForms;
#endif
    static BSTCaseInsensitiveStringMap<TESForm*> allFormsByEditorID;
    static TESForm* GetFormByNumericID(UInt32 aiSearchID);
    // Name src: OR PDB
    static TESForm* GetFormByEditorID(const char* apSearchID);
    // Swaps the allow-changes flag and returns the previous value. Name src: OR PDB
    static UInt8 AllowChanges(UInt8 abAllow);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetFormTypeString(UInt32 aeType) { return formEnumString[aeType].pFormString; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetFormTypeString() const { return formEnumString[cFormType].pFormString; }

    // Type location src: OR PDB.
    enum FormFlags
    {
        kFormFlags_FromActiveFile = 0x00000002,
        kFormFlags_Deleted      = 0x00000020,
        kFormFlags_BorderRegion = 0x00000040,
        kFormFlags_QuestItem    = 0x00000400,
        kFormFlags_Temporary    = 0x00004000,
        kFormFlags_FromMaster   = 0x00010000,
        kFormFlags_OffLimits    = 0x00020000,
    };

    // Type location src: OR PDB.
    enum ModifiedFlags
    {
        kModified_FormFlags = 0x00000001,
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFileCount()
    {
        UInt32 uiCount = 0;
        for (BSSimpleList<TESFile*>* pNode = &pSourceFiles; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item)
                uiCount++;
        }
        return uiCount;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearFiles() { pSourceFiles.RemoveAll(); }
    TESForm();
    virtual ~TESForm();                                           // 04
    virtual void CopyComponent(BaseFormComponent* apCopyFC);      // 02
    virtual bool CompareComponent(BaseFormComponent* apCompareFC);   // 03
    virtual void InitializeData();                                // 05
    virtual void ClearData();                                     // 06
    virtual bool Load(TESFile* apFile);                         // 07
    virtual void Save();                                        // 09
    virtual bool Save(TESFile* file);                         // 08
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00412960 XB1.2.1 0x82124E58 PC1.2 0x00412920 PC1.1 0x004122F0 PC1.0 0x004124B0 XB1.0 ?.
    virtual bool LoadEdit(TESFile* apFile);                           // 0A
    virtual bool SaveEdit(TESFile* apFile);                         // 0B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046B500 XB1.2.1 0x82192BB8 PC1.2 0x0046B400 PC1.1 0x00464860 PC1.0 0x004648B0 XB1.0 ?.
    virtual bool SavesBefore(TESForm* form);                           // 0D
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046B510 XB1.2.1 0x82192BD0 PC1.2 0x0046B410 PC1.1 0x00465840 PC1.0 0x00465920 XB1.0 ?.
    virtual bool SavesBefore(FORM* apGroupFORM);                               // 0C
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, NiTPointerMap<TESForm*, TESForm*>* apCopyMap);    // 0E
    virtual void PostDuplicateProcess(NiTPointerMap<TESForm*, TESForm*>* apCopyMap);               // 0F fixes up references after cloning
    virtual void AddChange(UInt32 aiChangeFlags);                     // 10
    virtual void RemoveChange(UInt32 aiChangeFlags);                      // 11
    virtual void ForceChange(UInt32 aiChangeFlags);                        // 12
    virtual UInt16 GetSaveSize(UInt32 aiFlags);                      // 13
    virtual void SaveGame(UInt32 aiFlags);                           // 14
    virtual void LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags);               // 15
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags); // 16
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags) // 17
    {
    }
    virtual void Revert(UInt32 aiFlags);                              // 18
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void LoadQueuedFormData(UInt16 aiSize) // 19
    {
    }
    virtual bool FindInFileFast(TESFile* apFile);                      // 1A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitItem() // 1B
    {
    }
    virtual ENUM_FORM_ID GetSavedFormType();                                 // 1C
    virtual void GetFormDetailedString(BSStringT<char>& aString);                  // 1D
    virtual bool GetQuestObject();                                   // 1E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00412980 XB1.2.1 0x82124E30 PC1.2 0x00412940 PC1.1 0x00412310 PC1.0 0x004124D0 XB1.0 ?.
    virtual bool GetHasSpokenFlag();                                // 1F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00412990 XB1.2.1 0x82124E20 PC1.2 0x00412950 PC1.1 0x00412320 PC1.0 0x004124E0 XB1.0 ?.
    virtual bool GetHavokDeath();                                  // 20
    virtual bool GetNeedtoChangeProcess();                                   // 21
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004CA690 XB1.2.1 ? PC1.2 F0x004CA6C0 PC1.1 F0x004C0840 PC1.0 F0x004C0740 XB1.0 ?.
    virtual bool GetDangerous() { return (iFormFlags & kFormFlags_OffLimits) ? true : false; } // 22
    virtual void SetDelete(bool abDeleted);                            // 23
    virtual void SetAltered(bool abAltered);                     // 24
    virtual void SetQuestObject(bool abQuest);                          // 25
    void SetFireOff(bool abVal);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void SetHasSpokenFlag(bool abSpoke);                       // 26
    virtual void SetHavokDeath(bool abDeath);                         // 27
    virtual void SetNeedToChangeProcess(bool abChange);                          // 28
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsBoundObject() { return false; } // 29
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsObject() { return false; } // 2A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsMagicItem() { return false; } // 2B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 GetRefCount() { return 0; } // 2C
    virtual void Copy(TESForm* apCopy);                           // 2D
    virtual bool Compare(TESForm* apCopy);                          // 2E
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly); // 2F
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);         // 30
    virtual bool IsParentForm();                                  // 31
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool IsFormTypeChild(UInt8 aeType) { return false; } // 32 whether a form type can be a child
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          bool abIdFlag, TESBoundObject* apObjectToGet, SInt32 aiCount); // 33
    virtual char* GetObjectTypeName();                             // 34
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004129A0 XB1.2.1 ? PC1.2 F0x00412960 PC1.1 F0x00412330 PC1.0 F0x00415D60 XB1.0 ?.
    virtual const char* GetFormEditorID() { return ""; } // 35
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
#ifdef VIBLIVION
    // Retail drops the name of every form whose class doesn't keep it. Here it is kept for scripts and the console.
    virtual bool SetFormEditorID(const char* apEditorID); // 36
    // A form's kept name, or 0.
    static const char* GetKeptEditorID(UInt32 auiFormID);
#else
    virtual bool SetFormEditorID(const char* apEditorID) { return true; } // 36
#endif
    bool SetName(const char* apEditorID) { return SetFormEditorID(apEditorID); }

    void SetMaster(bool abMaster);

    // Sets or clears form flag 0x10.
    void SetNoCollision(bool abNoCollision);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAltered() { return ((iFormFlags >> 1) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDeleted() { return ((this->iFormFlags >> 5) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTemporary() { return ((iFormFlags >> 14) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDisabled() { return ((iFormFlags >> 11) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDestroyed() { return ((iFormFlags >> 13) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIgnoreFriendlyHits() { return ((iFormFlags >> 20) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRecentPCDrop();
    // Flag 0x2000 (harvested, for flora).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetEmpty() { return ((iFormFlags >> 13) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDelete() { return (iFormFlags & 0x20) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStillLoading(bool abSet) { if (abSet) iFormFlags |= 0x200000; else iFormFlags &= ~0x200000; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetMaster() { return (iFormFlags & 0x1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInitialized() { return (iFormFlags & 0x8) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetNoCollision() { return (iFormFlags & 0x10) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBorderRegion() { return (iFormFlags & 0x40) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFireOff() { return (iFormFlags & 0x80) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetStartsDead() { return (iFormFlags & 0x80000) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsStillLoading() { return (iFormFlags & 0x200000) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRecentPCDrop(bool abSet) { if (abSet) iFormFlags |= 0x400000; else iFormFlags &= ~0x400000; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFormID() const { return iFormID; }
#ifdef VIBLIVION_OBSE
    // OBSE: load-order index of the form's file; 0xFF for forms created in game.
    UInt8 GetModIndex() const { return (UInt8)(iFormID >> 24); }
    bool IsCloned() const { return GetModIndex() == 0xFF; }
#endif
    void SetDisabled(bool abDisabled);

    // Writes the record header of this form to the save buffer.
    void StartForm();
    // Sets the size of the record started by StartForm.
    void CloseForm();
    // Compresses the record written last.
    static void CompressSaveBuffer();
    void FreeFormBuffer();
    static bool IsDefaultForm(UInt32 aiID);
    // Initializes / clears every component of the form (switch on the form type).
    void InitializeDataAllComponents();
    void ClearDataAllComponents();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0046AB40 XB1.2.1 ? PC1.2 0x0046AA00 PC1.1 0x00464A60 PC1.0 0x00464AB0 XB1.0 ?.
    void SetStartsDead(bool abStartsDead);
    // Sets or clears form flag 0x80.
    void SetInitialized(bool abInit);
    // Sets or clears flag 0x2000 (harvested, for flora), marking the change.
    void SetEmpty(bool abEmpty);
    // Sets or clears flag 0x2000 (destroyed), marking change 1.
    void SetDestroyed(bool abVal);
    // Sets or clears flag 0x100000.
    void SetIgnoreFriendlyHits(bool abIgnoreFriendlyHits);
    // Starts reading the record of this form. Defined in TESShared/TESFile.h. Name src: OR PDB
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void LoadForm(TESFile* file);
    void CopyAllComponents(TESForm* apCopy);
    void SetFormID(UInt32 aiID, bool abUpdateFile);
    // Records a file as defining or overriding the form.
    void SetFile(TESFile* apFile);
    static void AddChunk(CHUNK_ID aeChunkID, const void* apData, UInt32 aiSize);
    static void AddChunk(CHUNK_ID aeChunkID, const char* apData, UInt32 aiSize);
#ifdef XENON
    // Xbox: the scalar is byte-swapped to file (little-endian) order and written through the generic overload.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void AddChunk(CHUNK_ID aeChunkID, UInt32 aiData)
    {
        UInt32 data = aiData;
        data = __loadwordbytereverse(0, &data);
        AddChunk(aeChunkID, &data, 4);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void AddChunk(CHUNK_ID aeChunkID, float afData)
    {
        float data = afData;
        *(UInt32*)&data = __loadwordbytereverse(0, &data);
        AddChunk(aeChunkID, &data, 4);
    }
#else
    static void AddChunk(CHUNK_ID aeChunkID, UInt32 aiData);
    static void AddChunk(CHUNK_ID aeChunkID, float aiData);
#endif
    static void AddChunk(CHUNK_ID aeChunkID, UInt16 aiData);
    static void AddChunk(CHUNK_ID aeChunkID);
    // Grows a change record by aiSize bytes; fails past 64KB.
    bool ExpandChunk(CHUNK* apChunk, UInt16 aiSize);
    void SaveData(void* apData, UInt32 aiSize);
    bool CompareAllComponents(TESForm* apCompare);
    void LoadGameData(void* apData, SInt32 aiSize);
    void SaveGameData(void* apData, SInt32 aiSize);
#ifdef XENON
    // Xbox: typed calls forward to the typed save, so scalars are stored little-endian.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    template <class T> void SaveGameData(T* apData, SInt32 aiSize)
    {
        pSaveLoadGame->SaveGameData(apData, aiSize);
    }
#endif
    void SaveNumericID(UInt32* apNumericID, SInt32 aiSize);
    void LoadNumericID(UInt32* apNumericID, SInt32 aiSize);
    bool IsDefaultForm();
    void RemoveFromDataStructures();
    void SetTemporary();
    bool FormIDMatchesWithoutIndex(UInt32 aiID) const;
    // Returns the plugin at an index of the files that define this form, -1 for the
    // last one.
    TESFile* GetFile(SInt32 aiIndex);
    void LoadData(TESFile* apFile, void* apData, UInt16 asSize);
    // Converts a form ID read from a plugin to a runtime one.
    static void AddCompileIndex(UInt32& aiID, TESFile* apFile);
    // Size of the header part of the DATA subrecord of older files.
    UInt32 GetDataSizeAdded();
    // Returns the length of the editor name, 0 when called recursively.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00404E50 XB1.2.1 0x82191840 PC1.2 0x00404E60 PC1.1 0x00404680 PC1.0 0x00404640 XB1.0 ?.
    inline UInt32 GetFormEditorIDLength();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormType(ENUM_FORM_ID aeType) { this->cFormType = aeType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

private:
    UInt8 cFormType;               // 04. Name src: OR PDB
public:
    UInt8 pad05;                // 05 no byte array here: it would make /GS guard. Name src: inferred
    UInt16 pad06;               // 06 stack copies of forms. Name src: inferred
private:
    UInt32 iFormFlags;               // 08. Name src: OR PDB
    UInt32 iFormID;               // 0C. Name src: OR PDB
    // Name src: OR PDB
    BSSimpleList<TESFile*> pSourceFiles; // 10. Name src: OR PDB
public:
    static ENUM_FORM_ID GetFormTypeFromFormString(UInt32 aiFormString);
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFormFlags() const { return iFormFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormFlags(UInt32 aFormFlags) { iFormFlags = aFormFlags; }
private:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESFile*>* GetFileList() { return &pSourceFiles; }
};

// Set while GetFormEditorIDLength runs.
// GLOBAL PC1.2.1 0x00B333F4 XB1.2.1 0x82AF38D8 PC1.2 0x00B333F4 PC1.1 0x00AEAD0C PC1.0 0x00AD53FC XB1.0 ?. Name src: inferred
extern bool g_bInGetFormEditorID;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00404E50 XB1.2.1 0x82191840 PC1.2 0x00404E60 PC1.1 0x00404680 PC1.0 0x00404640 XB1.0 ?.
inline UInt32 TESForm::GetFormEditorIDLength()
{
    if (!g_bInGetFormEditorID)
    {
        g_bInGetFormEditorID = true;
        const char* peditorID = GetFormEditorID();
        g_bInGetFormEditorID = false;
        if (peditorID)
            return strlen(peditorID);
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412980 XB1.2.1 0x82124E30 PC1.2 0x00412940 PC1.1 0x00412310 PC1.0 0x004124D0 XB1.0 ?.
inline bool TESForm::GetHasSpokenFlag()
{
    return (iFormFlags & kFormFlags_BorderRegion) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412990 XB1.2.1 0x82124E20 PC1.2 0x00412950 PC1.1 0x00412320 PC1.0 0x004124E0 XB1.0 ?.
inline bool TESForm::GetHavokDeath()
{
    return (iFormFlags & kFormFlags_FromMaster) ? true : false;
}

#endif
