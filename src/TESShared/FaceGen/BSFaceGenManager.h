// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenManager.h).
#ifndef TESSHARED_BSFACEGENMANAGER_H
#define TESSHARED_BSFACEGENMANAGER_H

#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <string.h>
#include "TESShared/BSString.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/BackgroundLoader.h"
#endif
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"
#include "Oblivion/AI/Actor.h"
#include "TESShared/FaceGen/BSFaceGenDef.h"
#include "SDK/FaceGen/FanControls.hpp"
class TESHair;
class TESEyes;
class TESModel;
class TESTexture;
class BSCriticalSection;
class NiCamera;

// Type location src: OR PDB.
// CLASS BSFaceGenModelMap. Name src: EXE
class BSFaceGenModelMap
{
public:
    // GLOBAL PC1.2.1 0x00B39C00 XB1.2.1 ? PC1.2 0x00B39C00 PC1.1 0x00AF9200 PC1.0 0x00AE0200 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection AccessCrit;
    // GLOBAL PC1.2.1 0x00B39C80 XB1.2.1 ? PC1.2 0x00B39C80 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static BSCriticalSection DeleteCrit;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum DataType
    {
        DATA_TYPE_EGM = 0,
        DATA_TYPE_EGT = 1,
        NUM_DATA_TYPES = 2,
    };
    // Type location src: FNV PDB.
    // CLASS Entry. Name src: Gamebryo 2.6.0.0
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel; // 08. Name src: OR PDB
        UInt32 uiTime;                     // 0C. Name src: OR PDB
    };

    typedef BSTCaseInsensitiveStringMap<NiPointer<Entry> > EntryMap;

    // FUNCTION PC1.2.1 0x00551E80 XB1.2.1 ? PC1.2 0x005522B0 PC1.1 0x00545AA0 PC1.0 0x005460C0 XB1.0 ?.
    BSFaceGenModelMap();
    // FUNCTION PC1.2.1 0x005513A0 XB1.2.1 ? PC1.2 0x005517D0 PC1.1 0x00544D30 PC1.0 0x00545350 XB1.0 ?.
    virtual ~BSFaceGenModelMap();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005515B0 XB1.2.1 0x822A4A38 PC1.2 0x005519E0 PC1.1 0x005455E0 PC1.0 0x00545C00 XB1.0 ?.
    bool GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel);
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005506B0 XB1.2.1 0x822A5258 PC1.2 0x00550A30 PC1.1 0x00544DD0 PC1.0 0x005453F0 XB1.0 ?.
    void VerifyData(Entry* aspNewEntry);
public:
    // Sets the data budget of a type and trims the cached data to it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxDataSize(DataType aDataType, UInt32 auiSize);
    // Adds a model under a path.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00551450 XB1.2.1 0x822A48B8 PC1.2 0x00551880 PC1.1 0x00545470 PC1.0 0x00545A90 XB1.0 ?.
    void SetAt(const char* apPath, BSFaceGenModel* apModel);
protected:
    // Frees the least recently used data of a type.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054FC30 XB1.2.1 0x822A5410 PC1.2 0x0054FEC0 PC1.1 0x005445A0 PC1.0 0x00544C70 XB1.0 ?.
    void FreeLRUData(DataType aDataType, Entry* aspNewEntry);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054FB00 XB1.2.1 0x822A50E8 PC1.2 0x0054FD90 PC1.1 - PC1.0 - XB1.0 ?.
    void UnloadAllMeshData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054F840 XB1.2.1 0x822A4B58 PC1.2 0x0054FAD0 PC1.1 0x00542FD0 PC1.0 0x005436A0 XB1.0 ?.
    void RemoveAll();
protected:
    // Total bytes of one data type over every model.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054F890 XB1.2.1 0x822A4E88 PC1.2 0x0054FB20 PC1.1 0x00544360 PC1.0 0x00544A30 XB1.0 ?.
    UInt32 GetTotalDataSize(DataType aDataType);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMaxDataSize(DataType aDataType);
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0054F9C0 XB1.2.1 0x822A4FB0 PC1.2 0x0054FC50 PC1.1 0x00544480 PC1.0 0x00544B50 XB1.0 ?.
    void UnloadAllEGMAndEGTData();
    // Refreshes the cached data of a model.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005516B0 XB1.2.1 0x822A4BD8 PC1.2 0x00551AE0 PC1.1 0x005456D0 PC1.0 0x00545CF0 XB1.0 ?.
    bool LoadEGMData(BSFaceGenModel* apModel);
    // Refreshes the cached EGT data of a model.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005517F0 XB1.2.1 0x822A4D30 PC1.2 0x00551C20 PC1.1 0x00545820 PC1.0 0x00545E40 XB1.0 ?.
    bool LoadEGTData(BSFaceGenModel* apModel);

protected:
    EntryMap Map;               // 04. Name src: OR PDB
    UInt32 uiMaxDataSize[2]; // 18. Name src: OR PDB
public:
    typedef NiPointer<BSFaceGenModelMap::Entry> EntryPtr;
};

// Type location src: OR PDB.
struct FaceGenNpcData
{
    // FUNCTION PC1.2.1 0x00527C90 XB1.2.1 0x8227B6E8 PC1.2 0x005279C0 PC1.1 0x0051BFF0 PC1.0 0x0051C410 XB1.0 ?.
    FaceGenNpcData();
    // FUNCTION PC1.2.1 0x00526CE0 XB1.2.1 0x82275988 PC1.2 0x00526C90 PC1.1 0x0051BB10 PC1.0 0x0051BF30 XB1.0 ?.
    ~FaceGenNpcData();

    FaceGenData FaceCoord;                         // 00. Name src: OR PDB
    TESHair* pHair;                                // 60. Name src: OR PDB
    SInt32 iHairColor;                             // 64. Name src: OR PDB
    float fHairLength;                             // 68. Name src: OR PDB
    TESEyes* pEyes;                                // 6C. Name src: OR PDB
    SEX eSex;                                      // 70. Name src: OR PDB
    NiTArray<TESModel*> pModel;                    // 74. Name src: OR PDB
    NiTArray<TESTexture*> pTexture;                // 84. Name src: OR PDB
    NiTArray<const char*> pHeadPartNodeName;       // 94. Name src: OR PDB
    NiTArray<NiPointer<NiTexture> > spTexBaseMod;  // A4. Name src: OR PDB
    bool bFaceGenTexturing;                        // B4. Name src: OR PDB
    TESModel* pLeftEye;                            // B8. Name src: OR PDB
    TESModel* pRightEye;                           // BC. Name src: OR PDB
    BS_FACEGEN_LOD eLod;                             // C0. Name src: OR PDB
#ifdef VIBLIVION
    TESNPC* pNPC = 0;                 // whose head it is, and the head texture of its race (OBSEHooks::HeadFiles)
    TESTexture* pOwnHeadTexture = 0;
#endif
};

class NiObjectNET;
class NiGeometry;
class BSFaceGenBaseMorphExtraData;
class BSFaceGenNiNode;

// Strided vertex position output.
// FaceGen helpers.
class NiProperty;

class NiPoint3;

class NiAVObject;
class NiAlphaProperty;

// The face generation manager.
// CLASS BSFaceGenManager. Name src: OR PDB
class BSFaceGenManager
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 load FaceGen data on a background loader thread (RTTI base)
    : public BackgroundLoader
#endif
{
    friend void BSFaceGenHead_SetupEye(NiAVObject* apEye, UInt32 auiLevel);
public:
    static void UnloadAllCachedModelMeshData();
    static void SetFaceCoordValue(FaceGenData* apCoord, FanTypeE aeFanType, FanSymmE aeFanSymm, UInt32 aiCtrlID, float afValue);
    static float GetFaceCoordValue(const FaceGenData* apCoord, FanTypeE aeFanType, FanSymmE aeFanSymm, UInt32 aiCtrlID);
    static void InitFaceGenCoord(FaceGenData* apCoord);
    // Reads one FaceGen control value (age, complexion...).
    static float GetFaceCoordAttribute(const FaceGenData* apData, FanAttribE auiGroup, FanTypeE auiControl);
protected:
    static void PrecacheFaceGeometry(NiAVObject* apObj, UInt32 auiLevel);
public:
    // Writes the per-group values of one FaceGen control.
    static void SetFaceCoordAttributes(FaceGenData* apData, FanTypeE auiControl, float* apValues);
    // Writes one FaceGen control value, keeping the other group's value.
    static void SetFaceCoordAttribute(FaceGenData* apData, FanAttribE auiGroup, FanTypeE auiControl, float afValue);
    static class BSFaceGenModelExtraData* GetFaceGenModelExtraData(NiTriBasedGeom* apGeom);
    static void ApplyHairMorph(NiTriBasedGeom* apGeom, float afModifierValue);
protected:
    // GLOBAL PC1.2.1 0x00B120F4 XB1.2.1 ? PC1.2 0x00B120F4 PC1.1 0x00AF911C PC1.0 0x00AE011C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> uiMaxEGTDataSize;
    // GLOBAL PC1.2.1 0x00B120EC XB1.2.1 ? PC1.2 0x00B120EC PC1.1 0x00AF9154 PC1.0 0x00AE0154 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> uiMaxEGMDataSize;
    // GLOBAL PC1.2.1 0x00B120BC XB1.2.1 ? PC1.2 0x00B120BC PC1.1 0x00AF9170 PC1.0 0x00AE0170 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bFixNormals;
    // GLOBAL PC1.2.1 0x00B11FE0 XB1.2.1 ? PC1.2 0x00B11FE0 PC1.1 0x00AD2C28 PC1.0 0x00ABD628 XB1.0 ?. Name src: OR PDB
    static const char* pFaceGenMorphTypeText[4];
    // GLOBAL PC1.2.1 0x00B12024 XB1.2.1 ? PC1.2 0x00B12024 PC1.1 0x00AD2CF8 PC1.0 0x00ABD6F8 XB1.0 ?. Name src: OR PDB
    static const char* pFaceGenCustomMorphText[1];
    // GLOBAL PC1.2.1 0x00B120B0 XB1.2.1 ? PC1.2 0x00B120B0 PC1.1 0x000000B4 PC1.0 0x000000B4 XB1.0 ?. Name src: OR PDB
    static BS_FACEGEN_LOD iForcedLod;
    // GLOBAL PC1.2.1 0x00B39D00 XB1.2.1 ? PC1.2 0x00B39D00 PC1.1 0x00AF9300 PC1.0 0x00AE0300 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection QueueCritical;
    // GLOBAL PC1.2.1 0x00B39B84 XB1.2.1 ? PC1.2 0x00B39B84 PC1.1 0x00AF9104 PC1.0 0x00AE0104 XB1.0 ?. Name src: OR PDB
    static NiCamera* pWorldCamera;
    // GLOBAL PC1.2.1 0x00B39B88 XB1.2.1 ? PC1.2 0x00B39B88 PC1.1 0x00AD2D04 PC1.0 0x00ABD704 XB1.0 ?. Name src: OR PDB
    static NiSemaphore LoadingSema;
    // GLOBAL PC1.2.1 0x00B12070 XB1.2.1 ? PC1.2 0x00B12070 PC1.1 0x00AD2CB8 PC1.0 0x00ABD6B8 XB1.0 ?. Name src: OR PDB
    static const char* pFaceGenPhonemeText[16];
    // GLOBAL PC1.2.1 0x00B12028 XB1.2.1 ? PC1.2 0x00B12028 PC1.1 0x00AD2C70 PC1.0 0x00ABD670 XB1.0 ?. Name src: OR PDB
    static const char* pFaceGenModifierText[17];
    // GLOBAL PC1.2.1 0x00B11FF0 XB1.2.1 ? PC1.2 0x00B11FF0 PC1.1 0x00AD2C38 PC1.0 0x00ABD638 XB1.0 ?. Name src: OR PDB
    static const char* pFaceGenExpressionText[13];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetFaceGenExpressionText(BS_FACEGEN_EXPRESSION aeIndex) { return pFaceGenExpressionText[aeIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetFaceGenModifierText(BS_FACEGEN_MODIFIER aeIndex) { return pFaceGenModifierText[aeIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetFaceGenPhonemeText(BS_FACEGEN_PHONEME aeIndex) { return pFaceGenPhonemeText[aeIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetFaceGenCustomMorphText(BS_FACEGEN_CUSTOM_MORPH aeIndex) { return pFaceGenCustomMorphText[aeIndex]; }
protected:
    BSFaceGenManager();
    ~BSFaceGenManager();
    FanFgFileDataS FgData;          // 000. Name src: OR PDB
    FanLinCtlGrpS LinCtrls;         // 088. Name src: OR PDB
    FanGenCtlsGrpC GenCtrls;        // 0C8. Name src: OR PDB
    UInt32 iBasisSize[2][2];        // D9C (the control file's table sizes). Name src: OR PDB
    BSFaceGenModelMap* pModelMap;   // DAC. Name src: OR PDB
    NiPointer<NiAlphaProperty> spHairTeethAlphaProp; // DB0. Name src: OR PDB
    NiPointer<NiTexture> spDefaultBaseMod; // DB4. Name src: OR PDB
    NiPointer<NiTexture> spDefaultDetailMod; // DB8. Name src: OR PDB

    // GLOBAL PC1.2.1 0x00B120D4 XB1.2.1 ? PC1.2 0x00B120D4 PC1.1 0x00AF939C PC1.0 0x00AE039C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTalkingDistance;
    // GLOBAL PC1.2.1 0x00B120CC XB1.2.1 ? PC1.2 0x00B120CC PC1.1 0x00AF9394 PC1.0 0x00AE0394 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLodDistance;
    // GLOBAL PC1.2.1 0x00B120DC XB1.2.1 ? PC1.2 0x00B120DC PC1.1 0x00AF910C PC1.0 0x00AE010C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseMultiThreadedFaceGen;
    // GLOBAL PC1.2.1 0x00B120C4 XB1.2.1 ? PC1.2 0x00B120C4 PC1.1 0x00AF9148 PC1.0 0x00AE0148 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseFaceGenLOD;
    // GLOBAL PC1.2.1 0x00B120B4 XB1.2.1 0x82A74594 PC1.2 0x00B120B4 PC1.1 0x00AF9178 PC1.0 0x00AE0178 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseFaceGenHeads;
    // GLOBAL PC1.2.1 0x00B120E4 XB1.2.1 ? PC1.2 0x00B120E4 PC1.1 0x00AF9188 PC1.0 0x00AE0188 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseEyeEnvMapping;
    // GLOBAL PC1.2.1 0x00B1210C XB1.2.1 ? PC1.2 0x00B1210C PC1.1 0x00AF9168 PC1.0 0x00AE0168 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bLoadBackgroundFaceGen;
public:
    // Whether face heads load on the background threads.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00477ED0 XB1.2.1 0x82153A68 PC1.2 0x00477DE0 PC1.1 0x004047F0 PC1.0 0x00404780 XB1.0 ?.
    static bool GetUseMultiThreading() { return bUseMultiThreadedFaceGen.uValue.b && GetUseFaceGenHeads(); }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Attaches the finished queued heads whose reference has 3D.
    static void ProcessCurrentQueue();
    // Preloads an NPC's FaceGen files through the file loader.
    static void PreloadFaceGenFiles(class TESNPC* apNPC);
    // Queues a head build on the FaceGen thread.
    static void AddHeadToQueue(TESObjectREFR* apRef, BipedAnim* apBipedAnim, UInt8 aucPriority, bool abHelmet);
    // Whether a head build for the reference is already queued.
    static bool AlreadyQueued(TESObjectREFR* apRef, bool abHelmet);
    // Moves a queued head build of the reference to its new priority.
    static bool ChangePriorityIfAlreadyQueued(TESObjectREFR* apRef, UInt8 aucPriority, bool abHelmet);
    // Marks the queued head build of a reference for deletion.
    static void MarkNodeForDeletion(TESObjectREFR* apRef, bool abHelmet);
    // Whether the queue still holds a head build at or above the priority.
    static bool StillWork(UInt8 aucPriority);
    // Whether any head build is queued.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00543620 PC1.0 0x00543CF0 XB1.0 ?.
    static bool HasQueuedHeads();
    // Removes the finished queue nodes and builds the queued heads.
    virtual void BackgroundLoad();
private:
    // Builds the head (or the helmet) of a queued node.
    static void LoadQueuedHead(struct QueueNode* apNode);
    // Attaches the built head (or helmet) of a queued node to its reference.
    static void AttachQueuedHead(struct QueueNode* apNode);
public:
#endif
    // World position of the look-at node, or the origin.
    static const NiPoint3& GetCameraPosition();
    // Deletes the model map.
    static void ClearModelCache();
    // The manager's DB8 value, or 0 without a manager.
    static NiTexture* GetDefaultDetailModulationTexture();
    // The manager's DB4 value, or 0 without a manager.
    static NiTexture* GetDefaultBaseModulationTexture();
    // The manager's shared property at DB0, or null without a manager.
    static NiAlphaProperty* GetHairTeethAlphaProperty();
    static void UnloadAllCachedEGMAndEGTData();
    // Forwards to the model map when the manager exists. Names unknown.
    // Creates the manager instance.
    static void InitializeSystem();
    // Name src: OR PDB
    static void ResetQuantityArray(float* apQuantities, UInt32 aiNumQuantities, bool abForceZero);
    // Name src: OR PDB
    static void SetToZero(float* apQuantities, UInt32 aiNumQuantities);
    // Returns the manager instance, creating it first.
    static BSFaceGenManager* GetInstance();
    // Precaches the geometry of an object as a static mesh.
    static void PrecacheGeometry(NiObject* apObject, UInt32 auiIndex);
    // Finds the age texture of a model, stepping down by ten years.
    static const char* GetAsNearestDetailDDSFile(BSStringT<char>& aOutFilename, SEX aeSex, UInt8 acAge, const char* apModel);
    static bool LoadEGMData(BSFaceGenModel* apModel);
    static bool LoadEGTData(BSFaceGenModel* apModel);
    static BSFaceGenBaseMorphExtraData* GetFaceGenBaseMorphExtraData(NiTriBasedGeom* apGeom);
    static void RefreshMeshFromBaseMorphExtraData(NiTriBasedGeom* apGeom, NiGeometryDataIteratorNiPoint3& arIterator);
    // Name src: OR PDB
    static void RefreshMeshFromBaseMorphExtraData(NiTriBasedGeom*);
    static const char* GetAsEGMFile(BSStringT<char>& arOut, const char* apPath);
    static const char* GetAsNIFFile(BSStringT<char>& arOut, const char* apPath);
    static const char* GetAsTRIFile(BSStringT<char>& arOut, const char* apPath);
    static const char* GetAsEGTFile(BSStringT<char>& arOut, const char* apPath);
    // The model path with the text after the last underscore swapped for ".nif".
    static const char* GetAsNIFFileHighLOD(BSStringT<char>& arOut, const char* apPath);
    // The "_50" LOD mesh of a model when that mesh exists in the archives.
    static const char* GetAsNIFFileLowLOD(BSStringT<char>& aOutFilename, const char* apModel);
    static bool CreateFaceGenHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned,
        FaceGenNpcData& arNpcData, bool abForceNoSkinning);
    // Returns the cached face model of a path, loading it when asked.
    // Name + args src: OR PDB
    static BSFaceGenModel* GetFaceGenModel(NiTriBasedGeom* apGeom);
    static BSFaceGenModel* GetFaceGenModel(const char* apEGMFilename, const char* apNIFFilename, const char* apTRIFilename, const char* apEGTFilename, bool abAllowCreate, bool abIsHair);
    static void PrepareHeadForShaders(BSFaceGenNiNode* apNode, FaceGenNpcData& arNpcData);
    static bool CompareFaceGenCoord(const FaceGenData* apCoord1, FaceGenData* apCoord2);
    static void CopyFaceGenCoord(const FaceGenData* apCopyFromCoord, FaceGenData* apCopyToCoord);
    // Name src: OR PDB
    static FaceGenData* GetFaceGenCoord();
    static class BSFaceGenMorphDataHair* GetFaceGenMorphDataHair(NiTriBasedGeom* apGeom);
    static class BSFaceGenMorphDataHead* GetFaceGenMorphDataHead(NiTriBasedGeom* apGeom);
protected:
    // GLOBAL PC1.2.1 0x00B1206C XB1.2.1 ? PC1.2 0x00B1206C PC1.1 0x00AD2CFC PC1.0 0x00ABD6FC XB1.0 ?. Name src: OR PDB
    static bool bEmotions;
    // GLOBAL PC1.2.1 0x00B39B80 XB1.2.1 0x82AF1518 PC1.2 0x00B39B80 PC1.1 0x00AF9100 PC1.0 0x00AE0100 XB1.0 ?. Name src: OR PDB
    static BSFaceGenManager* pInstance;
public:
    static void ClearBodyTexturesFromPalette(UInt32 aiID);
    static void ReplaceFaceMeshLOD(BSFaceGenNiNode* apNode, SInt32 aDetail);
    static void AttachHairToHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned, FaceGenNpcData& arNpcData, bool abForceNoSkinning);
    static void AttachEyesToHead(BSFaceGenNiNode*& apOutNodeBiped, BSFaceGenNiNode*& apOutNodeSkinned, FaceGenNpcData& arNpcData, bool abForceNoSkinning);
    static BS_FACEGEN_MORPH_TYPE GetFaceGenMorphTypeFromText(const char* apText);
    static SInt32 GetFaceGenAnimationFromText(const char* apText, BS_FACEGEN_MORPH_TYPE& aeOutWhich);
    static void RandomizeFaceGenetic(float afVariation, FaceGenData* apBaseFaceCoord, FaceGenData* apOutCoord);
    static void FixExclusiveValues(float afNeg, float afPos, float& afOutNeg, float& afOutPos);
    static BS_FACEGEN_EXPRESSION GetExpressionFromEmotion(DIALOGUE_EMOTION aeWhich);
    static void DestroySystem();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetUseFaceGenHeads() { return bUseFaceGenHeads.uValue.b; }
    static bool GetFixNormals();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetUseEmotions() { return bEmotions; }
    static void SetUseEmotions(bool abVal);
    static bool GetUseLOD();
    static float GetLodDistance();
    static float GetTalkingLodDistance();
    static BS_FACEGEN_LOD GetForcedLod();
    static bool GetUseEyeEnvMapping();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCamera(NiCamera* apCamera) { pWorldCamera = apCamera; }
public:
    static void ComputeModelBound(NiBound* apBound, NiGeometryDataIteratorNiPoint3* apStream, SInt32 aiCount);
public:
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00552C10 XB1.2.1 0x822A6930 PC1.2 0x00553080 PC1.1 0x00546880 PC1.0 0x00546E90 XB1.0 ?.
    static void OffsetFaceGenCoord(FaceGenData* apCopyCoordOld, FaceGenData* apCopyCoordNew, FaceGenData* apCopyToCoord);
public:
    // Name src: FNV PDB. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00552990 XB1.2.1 0x822A6818 PC1.2 0x00552E00 PC1.1 0x00546670 PC1.0 0x00546C80 XB1.0 ?.
    static void MergeFaceGenCoord(FaceGenData* apCopyFromCoord1, FaceGenData* apCopyFromCoord2, FaceGenData* apCopyToCoord, UInt32 abNoTextureMerge, float afClampVal);
};

// Resets face data.
// Combines race and NPC face data.
// Randomizes face data around a base.
// Writes the per-table difference apTo - apFrom into apOut.

// FUNCTION PC1.2.1 0x00527C90 XB1.2.1 0x8227B6E8 PC1.2 0x005279C0 PC1.1 0x0051BFF0 PC1.0 0x0051C410 XB1.0 ?.
inline FaceGenNpcData::FaceGenNpcData()
{
    pHair = 0;
    iHairColor = 0;
    fHairLength = 0.0f;
    pEyes = 0;
    eSex = SEX_MALE;
    pModel.RemoveAll();
    pTexture.RemoveAll();
    pHeadPartNodeName.RemoveAll();
    bFaceGenTexturing = false;
    eLod = BS_FACEGEN_LOD_NONE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00550550 XB1.2.1 0x822AB4D0 PC1.2 0x005507E0 PC1.1 0x00542F70 PC1.0 0x00543640 XB1.0 ?.
inline NiAlphaProperty* BSFaceGenManager::GetHairTeethAlphaProperty()
{
    return BSFaceGenManager::pInstance ? BSFaceGenManager::pInstance->spHairTeethAlphaProp : NiPointer<NiAlphaProperty>(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00523D80 XB1.2.1 0x8227B9F8 PC1.2 0x00523D60 PC1.1 0x005175D0 PC1.0 0x00517B80 XB1.0 ?.
inline NiTexture* BSFaceGenManager::GetDefaultBaseModulationTexture()
{
    return BSFaceGenManager::pInstance ? BSFaceGenManager::pInstance->spDefaultBaseMod : NiPointer<NiTexture>();
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerList.h"
class BSFaceGenNiNode;
class NiNode;

// A head or helmet build queued for the FaceGen thread.
// Type location src: inferred.
// CLASS QueueNode. Name src: EXE
struct QueueNode
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00544310 PC1.0 0x005449E0 XB1.0 ?.
    QueueNode();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00543300 PC1.0 0x005439D0 XB1.0 ?.
    ~QueueNode();
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00542EC0 PC1.0 0x00543590 XB1.0 ?.
    void Reset();

    TESObjectREFR* pRef;                          // 00. Name src: inferred
    BipedAnim* pBipedAnim;                        // 04. Name src: inferred
    UInt8 ucPriority;                             // 08. Name src: inferred
    bool bDone;                                   // 09. Name src: inferred
    bool bAttached;                               // 0A. Name src: inferred
    bool bDelete;                                 // 0B. Name src: inferred
    bool bHelmet;                                 // 0C. Name src: inferred
    NiPointer<BSFaceGenNiNode> spFaceNodeBiped;   // 10. Name src: inferred
    NiPointer<BSFaceGenNiNode> spFaceNodeSkinned; // 14. Name src: inferred
    NiPointer<NiNode> spHelmetNode;               // 18. Name src: inferred
    NiPointer<BSFaceGenModel> spHelmetModel;      // 1C. Name src: inferred
};

// The FaceGen thread's head build queue, by priority.
extern NiTPointerList<QueueNode*> kFaceGenQueue;
#endif

#endif
