// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FileIO/Archive.h).
#ifndef TESSHARED_FILEIO_ARCHIVE_H
#define TESSHARED_FILEIO_ARCHIVE_H

#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/zlib/zlib121/zlib.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS ArchiveManager. Name src: OR PDB
class ArchiveManager
{
    friend class TESTextureList;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    friend class TESModel; // 1.0/1.1 TESModel::LoadModelTextureChunk reads bUseArchives itself
#endif
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042E800 XB1.2.1 0x82142060 PC1.2 0x0042E560 PC1.1 0x0042CB90 PC1.0 0x0042CC40 XB1.0 ?.
    static bool InvalidateFile(const char* apFileName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E8E0 XB1.2.1 0x82142100 PC1.2 0x0042E640 PC1.1 0x0042DBA0 PC1.0 0x0042DC50 XB1.0 ?.
    static ArchiveFile* GetFile(const char* apFileName, UInt32 aiBufferSize, ARCHIVE_TYPE aeArchiveType);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BA50 XB1.2.1 ? PC1.2 0x0042B860 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetStartupFinished();
    // Archive that holds a file, searching the last hit first.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042EA60 XB1.2.1 0x82142248 PC1.2 0x0042E7C0 PC1.1 0x0042CC80 PC1.0 0x0042CD30 XB1.0 ?.
    static Archive* GetArchiveForFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType);
    // Whether any loaded archive holds a file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042EBA0 XB1.2.1 ? PC1.2 0x0042E900 PC1.1 0x0042CDD0 PC1.0 0x0042CE80 XB1.0 ?.
    static bool FindFile(const char* apFileName, ARCHIVE_TYPE aeArchiveType);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042EDF0 XB1.2.1 ? PC1.2 0x0042EB50 PC1.1 0x0042CF50 PC1.0 0x0042D000 XB1.0 ?.
    static void InvalidateFileInArchives(BSHash& arDirectoryHash, BSHash& arFileNameHash, UInt32 aeArchiveType);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042DB10 XB1.2.1 ? PC1.2 0x0042D870 PC1.1 0x0042BF00 PC1.0 0x0042BF70 XB1.0 ?.
    static BSFileEntry* GetFileEntryForFile(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSHash& arDirectoryHash, BSHash& arFileNameHash,
        const char* apFileName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042EBC0 XB1.2.1 0x82142368 PC1.2 0x0042E920 PC1.1 0x0042DD30 PC1.0 0x0042DDE0 XB1.0 ?.
    static ArchiveFile* GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, UInt32 aiBufferSize,
        const char* apFileName);
private:
    // GLOBAL PC1.2.1 0x00B338E0 XB1.2.1 0x82AF11D0 PC1.2 0x00B338E0 PC1.1 0x00AEBB08 PC1.0 0x00AD5CB0 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<Archive*>* pArchiveList;
    // GLOBAL PC1.2.1 0x00B338E4 XB1.2.1 ? PC1.2 0x00B338E4 PC1.1 0x00AEBB0C PC1.0 0x00AD5CB4 XB1.0 ?. Name src: OR PDB
    static Archive* pLastArchive;
    // GLOBAL PC1.2.1 0x00B338E8 XB1.2.1 ? PC1.2 0x00B338E8 PC1.1 0x00AEBB10 PC1.0 0x00AD5CB8 XB1.0 ?. Name src: OR PDB
    static Archive* pMasterArchives[2][9];
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static Archive* GetMasterArchive(ARCHIVE_TYPE_INDEX aeTypeIndex, UInt32 aiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetMasterArchive(Archive* apArchive, ARCHIVE_TYPE_INDEX aeTypeIndex, UInt32 aiIndex);
private:
    // GLOBAL PC1.2.1 0x00B04458 XB1.2.1 ? PC1.2 0x00B04458 PC1.1 0x00AEBB94 PC1.0 0x00AD5D38 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sMasterArchiveList;
    // GLOBAL PC1.2.1 0x00B04450 XB1.2.1 ? PC1.2 0x00B04450 PC1.1 0x00AEBBE4 PC1.0 0x00AD5D40 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sArchiveInvalidationFile;
    // GLOBAL PC1.2.1 0x00B04360 XB1.2.1 ? PC1.2 0x00B04360 PC1.1 0x00AC5F70 PC1.0 0x00AB0978 XB1.0 ?. Name src: OR PDB
    static UInt32 iArchiveFileBufferSize;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetArchiveFileBufferSize();
private:
    // GLOBAL PC1.2.1 0x00B04368 XB1.2.1 ? PC1.2 0x00B04368 PC1.1 0x00AC5F78 PC1.0 0x00AB0980 XB1.0 ?. Name src: OR PDB
    static ArchiveTypeExtension ArchiveTypeExtensionsMap[];
public:
    // GLOBAL PC1.2.1 0x00B33930 XB1.2.1 ? PC1.2 0x00B33930 PC1.1 0x00AEBB58 PC1.0 0x00AD5D00 XB1.0 ?. Name src: OR PDB
    static NiTArray<BSHash*>* pInvalidateFileNameHashes;
    // GLOBAL PC1.2.1 0x00B33934 XB1.2.1 ? PC1.2 0x00B33934 PC1.1 0x00AEBB5C PC1.0 0x00AD5D04 XB1.0 ?. Name src: OR PDB
    static NiTArray<BSHash*>* pInvalidateDirectoryHashes;
    // GLOBAL PC1.2.1 0x00B04440 XB1.2.1 ? PC1.2 0x00B04440 PC1.1 0x00AEBB68 PC1.0 0x00AD5D08 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iRetainFilenameStringTable;
    // GLOBAL PC1.2.1 0x00B04448 XB1.2.1 0x82A700AC PC1.2 0x00B04448 PC1.1 0x00AEBB60 PC1.0 0x00AD5D28 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iRetainFilenameOffsetTable;
    // GLOBAL PC1.2.1 0x00B04438 XB1.2.1 ? PC1.2 0x00B04438 PC1.1 0x00AEBBA0 PC1.0 0x00AD5D20 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iRetainDirectoryStringTable;
private:
    // GLOBAL PC1.2.1 0x00B04428 XB1.2.1 ? PC1.2 0x00B04428 PC1.1 0x00AEBB10 PC1.0 0x00AD5CB8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bUseArchives;
public:
    // GLOBAL PC1.2.1 0x00B04460 XB1.2.1 ? PC1.2 0x00B04460 PC1.1 0x00AEBBC8 PC1.0 0x00AD5D30 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bInvalidateOlderFiles;
    // GLOBAL PC1.2.1 0x00B04430 XB1.2.1 ? PC1.2 0x00B04430 PC1.1 0x00AEBBA8 PC1.0 0x00AD5D18 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bCheckRuntimeCollisions;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BE70 XB1.2.1 0x82141B98 PC1.2 0x0042BC10 PC1.1 0x0042B0E0 PC1.0 0x0042B150 XB1.0 ?.
    static void CloseAll();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042F610 XB1.2.1 0x821415B8 PC1.2 0x0042F370 PC1.1 0x0042DDE0 PC1.0 0x0042DE90 XB1.0 ?.
    static bool OpenMasterArchives();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042F4C0 XB1.2.1 0x821417E0 PC1.2 0x0042F220 PC1.1 0x0042DA60 PC1.0 0x0042DB10 XB1.0 ?.
    static Archive* OpenArchive(const char* apArchiveName, UInt16 aiForceArchiveType, bool abInvalidateOtherArchives);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042BA90 XB1.2.1 0x82142F28 PC1.2 0x0042B8A0 PC1.1 0x0042A4B0 PC1.0 0x0042A600 XB1.0 ?.
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(char* apExtension);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* TrimFileName(const char* apFileName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static ARCHIVE_TYPE GetArchiveTypeFromFileName(const char* apFileName);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042EC70 XB1.2.1 0x82142530 PC1.2 0x0042E9D0 PC1.1 0x0042CDF0 PC1.0 0x0042CEA0 XB1.0 ?.
    static void AddToFileList(BSSimpleList<const char*>* apFileNameList,
        const char* apSearchName, const char* apBaseFilename, ARCHIVE_TYPE aeArchiveType);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042D840 XB1.2.1 0x82141E38 PC1.2 0x0042D5A0 PC1.1 0x0042C8F0 PC1.0 0x0042C9A0 XB1.0 ?.
    static void LoadInvalidationFile(const char* apFileName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C970 XB1.2.1 0x82141D50 PC1.2 0x0042C710 PC1.1 0x0042B210 PC1.0 0x0042B280 XB1.0 ?.
    static void CleanupArchiveStringsAfterStartup();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042DB50 XB1.2.1 0x82142800 PC1.2 0x0042D8B0 PC1.1 0x0042BF40 PC1.0 0x0042BFB0 XB1.0 ?.
    static BSHash** AddArchiveToFileList(Archive* apArchive, UInt32 aiNumFiles, BSHash** apHashArray, BSHash& arDirectoryHash, BSHash& arSearchHash, BSSimpleList<const char*>* apFileNameList, const char* apBaseFilename);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042DDF0 XB1.2.1 0x82142AE0 PC1.2 0x0042DB50 PC1.1 0x0042C1C0 PC1.0 0x0042C230 XB1.0 ?.
    static bool GetRandomFileNameForDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType);
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82142CF0 PC1.2 - PC1.1 - PC1.0 - XB1.0 -.
    static bool GetSmallestFileNameForDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BE10 XB1.2.1 0x82141A18 PC1.2 0x0042BBB0 PC1.1 0x0042B080 PC1.0 0x0042B0F0 XB1.0 ?.
    static bool RemoveArchive(Archive* apArchive);
#ifdef XENON
    // Closes and deletes the loaded archive a file name resolves to. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82141AB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool Unk_82141AB8(const char* apFileName);
    // Loaded archive opened from a path. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821419B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static Archive* Unk_821419B8(const char* apFileName);
    friend class Archive;
#endif
#ifdef VIBLIVION
    friend class Archive;
#endif
};

// Type location src: OR PDB.
// CLASS Archive. Name src: EXE
class Archive : public BSArchive, public BSFile
{
    friend class ArchiveManager;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSDirectoryEntry* GetDirectory(UInt32 aiIndex);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ARCHIVE_FLAGS
    {
        ARCHIVE_FLAG_DISABLED = 1,
        ARCHIVE_FLAG_DELETED = 2,
        ARCHIVE_FLAG_PRIMARY = 4,
        ARCHIVE_FLAG_SECONDARY = 8,
        ARCHIVE_FLAG_HAS_DIRECTORY_STRINGS = 16,
        ARCHIVE_FLAG_HAS_FILE_STRINGS = 32,
    };
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042EE80 XB1.2.1 0x821430C0 PC1.2 0x0042EBE0 PC1.1 0x0042D000 PC1.0 0x0042D0B0 XB1.0 ?.
    Archive(char* apArchiveName = "", UInt32 aiBufferSize = 0,
        bool abSecondaryArchive = false, bool abInvalidateOtherArchives = false);
    // FUNCTION PC1.2.1 0x0042CA60 XB1.2.1 ? PC1.2 0x0042C800 PC1.1 0x0042B300 PC1.0 0x0042B370 XB1.0 ?.
    virtual ~Archive();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E590 XB1.2.1 0x82144B88 PC1.2 0x0042E2F0 PC1.1 0x0042D830 PC1.0 0x0042D8E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042D240 XB1.2.1 0x82142478 PC1.2 0x0042CFE0 PC1.1 0x0042BAC0 PC1.0 0x0042BB30 XB1.0 ?.
    BSFileEntry* GetFileEntryForFile(BSHash& directoryHash,
        BSHash& fileHash, const char* path);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042E020 XB1.2.1 0x82143EB8 PC1.2 0x0042DD80 PC1.1 0x0042C3F0 PC1.0 0x0042C460 XB1.0 ?.
    bool FindFile(BSHash& directoryHash,
        BSHash& fileHash, UInt32& directoryIndex,
        UInt32& fileIndex, const char* path);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042CE40 XB1.2.1 0x82143F28 PC1.2 0x0042CBE0 PC1.1 0x0042B6C0 PC1.0 0x0042B730 XB1.0 ?.
    bool FindDirectory(BSHash& arDirectoryHash,
        UInt32& ariDirectoryIndex, const char* apFileName);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042D000 XB1.2.1 0x82144078 PC1.2 0x0042CDA0 PC1.1 0x0042B880 PC1.0 0x0042B8F0 XB1.0 ?.
    bool FindFileInDirectory(UInt32 aiDirectoryIndex,
        BSHash& arFileNameHash, UInt32& ariFileIndex, const char* apFileName,
        bool abSkipSecondaryArchiveCheck);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool InvalidateFile(UInt32 aiDirectoryIndex, BSHash& arFileNameHash, const char* apFileName);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82144560 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C2D0 XB1.2.1 ? PC1.2 0x0042C070 PC1.1 0x0042A790 PC1.0 0x0042A8E0 XB1.0 ?.
    bool CheckValidFile(BSFileEntry* apFileEntry, bool abSkipSecondaryArchiveCheck);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C1D0 XB1.2.1 0x82144CB8 PC1.2 0x0042BF70 PC1.1 0x0042A690 PC1.0 0x0042A7E0 XB1.0 ?.
    bool CheckInvalidateFile(BSFileEntry* apFile, const char* apFileName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CheckRetain(bool abArchive, SInt32 aiINI);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRetainDirectoryStringTable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BD30 XB1.2.1 ? PC1.2 0x0042BAD0 PC1.1 0x0042AFD0 PC1.0 0x0042B040 XB1.0 ?.
    bool QRetainFilenameStringTable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BD50 XB1.2.1 ? PC1.2 0x0042BAF0 PC1.1 0x0042AFF0 PC1.0 0x0042B060 XB1.0 ?.
    bool QRetainFilenameOffsetTable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BD70 XB1.2.1 ? PC1.2 0x0042BB10 PC1.1 0x0042B010 PC1.0 0x0042B080 XB1.0 ?.
    bool QLoadStrings();
#ifdef XENON
    // Removes a deleted archive once no file of it is open. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82144DB8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Unk_82144DB8();
    // Moves the files already copied to the cache partition (auiCachedBytes of the archive) over to the cached
    // copy, opening it on the first call; disables this archive once every file has moved. Returns the cached
    // archive. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82144E28 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    Archive* Unk_82144E28(Archive* apCached, const char* apCachePath, UInt32 auiCachedBytes,
        UInt32& ariDirectory, UInt32& ariFile);
#endif
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C080 XB1.2.1 0x821438E8 PC1.2 0x0042BE20 PC1.1 0x0042A530 PC1.0 0x0042A680 XB1.0 ?.
    void DeleteDirectoryStringArray();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C0D0 XB1.2.1 0x82143970 PC1.2 0x0042BE70 PC1.1 0x0042A580 PC1.0 0x0042A6D0 XB1.0 ?.
    void DeleteFilenameStringArray(bool abPreserveOffsets);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C160 XB1.2.1 ? PC1.2 0x0042BF00 PC1.1 0x0042A620 PC1.0 0x0042A770 XB1.0 ?.
    void DeleteFileData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042D2A0 XB1.2.1 0x82144890 PC1.2 0x0042D040 PC1.1 0x0042BB20 PC1.0 0x0042BB90 XB1.0 ?.
    UInt32 InvalidateOlderFilesByPath(const char* apBasePath,
        const char* apPath, FILETIME* apArchiveTime);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E2D0 XB1.2.1 0x821445F0 PC1.2 0x0042E030 PC1.1 0x0042C440 PC1.0 0x0042C4B0 XB1.0 ?.
    UInt32 FindNewerAndInvalidate();
#ifdef VIBLIVION
    // Like Skyrim: a loose file always beats the archives, a plugin's archive beats those of plugins before it and the
    // game's own come last. Hides the losing copies so every lookup, by name or by hash, finds the winner.
    static void ApplyFilePriority();
    static SettingT<INISettingCollection> bModFilesWin;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C910 XB1.2.1 0x821465F8 PC1.2 0x0042C6B0 PC1.1 0x0042BEA0 PC1.0 0x0042BF10 XB1.0 ?.
    void DecrementOpenFileCount();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042CAE0 XB1.2.1 0x82143A40 PC1.2 0x0042C880 PC1.1 0x0042B370 PC1.0 0x0042B3E0 XB1.0 ?.
    char* GetDirectoryString(UInt32 aiDirectoryIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042CC00 XB1.2.1 0x82143BC8 PC1.2 0x0042C9A0 PC1.1 0x0042B490 PC1.0 0x0042B500 XB1.0 ?.
    char* GetFileString(UInt32 aiDirectoryIndex, UInt32 aiFileIndex);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E070 XB1.2.1 0x821442A8 PC1.2 0x0042DDD0 PC1.1 0x0042D5E0 PC1.0 0x0042D690 XB1.0 ?.
    ArchiveFile* GetFile(UInt32 aiDirectoryIndex, UInt32 aiFileIndex,
        UInt32 aiBufferSize, const char* apFileName);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0042E1A0 XB1.2.1 0x82144410 PC1.2 0x0042DF00 PC1.1 0x0042D710 PC1.0 0x0042D7C0 XB1.0 ?.
    ArchiveFile* GetFileByFileEntry(BSFileEntry* entry, UInt32 initialRead,
        const char* path);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncrementOpenFileCount();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CheckDelete();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CriticalSectionEnter(char* apName) { ArchiveCriticalSection.Enter(apName); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CriticalSectionLeave() { ArchiveCriticalSection.Leave(); }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHasDirectoryStrings();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDisabled() { return (cArchiveFlags & 0x1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDisabled(bool abSet) { if (abSet) this->cArchiveFlags |= 0x1; else this->cArchiveFlags &= ~0x1; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPrimary() { return (cArchiveFlags & 0x4) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSecondary();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSecondary(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHasDirectoryStrings(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHasFileStrings(bool abSet);

protected:
    // 154: BSArchive (header fields and m_pDirectoryEntries)
    // time_t: 64-bit under VS2005 (aligned to 180), 32-bit at 17C under VS2003 (1.0/1.1).
    time_t ArchiveFileTime;              // 180 modification time of the archive file. Name src: OR PDB
    UInt32 iFileNameArrayOffset;                   // 188. Name src: OR PDB
    UInt32 iLastDirectoryIndex;      // 18C. Name src: OR PDB
    UInt32 iLastFileIndex;           // 190. Name src: OR PDB
    UInt8 cArchiveFlags;               // 194. Name src: OR PDB
public:
    UInt8 m_aucPad195[3];                 // 195. Name src: inferred
protected:
    char* pDirectoryStringArray;                // 198. Name src: OR PDB
    UInt32* pDirectoryStringOffsets;         // 19C. Name src: OR PDB
    char* pFileNameStringArray;                  // 1A0. Name src: OR PDB
    UInt32** pFileNameStringOffsets;          // 1A4. Name src: OR PDB
    SInt32 iOpenFileCount;                   // 1A8. Name src: OR PDB
    bool bDeleteThis;                      // 1AC. Name src: OR PDB
public:
    UInt8 m_aucPad1AD[3];                 // 1AD. Name src: inferred
protected:
    BSCriticalSection ArchiveCriticalSection; // 200. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS ArchiveFile. Name src: EXE
class ArchiveFile : public BSFile
{
    friend class Archive;
protected:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042D540 XB1.2.1 0x82145148 PC1.2 0x0042D2E0 PC1.1 0x0042BDA0 PC1.0 0x0042BE10 XB1.0 ?.
    ArchiveFile(const char* path, Archive* archive, UInt32 archiveOffset,
        UInt32 fileSize, UInt32 initialRead);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C360 XB1.2.1 ? PC1.2 0x0042C100 PC1.1 0x0042A820 PC1.0 0x0042A970 XB1.0 ?.
    virtual void Seek(SInt32 offset, SInt32 origin);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C310 XB1.2.1 0x821453B0 PC1.2 0x0042C0B0 PC1.1 0x0042A7D0 PC1.0 0x0042A920 XB1.0 ?.
    virtual bool Open(bool text, bool createIfMissing);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C540 XB1.2.1 0x82145780 PC1.2 0x0042C2E0 PC1.1 0x0042AA30 PC1.0 0x0042AB70 XB1.0 ?.
    virtual UInt32 ReadF(void* destination, UInt32 bytes);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C560 XB1.2.1 0x821457B8 PC1.2 0x0042C300 PC1.1 0x0042AA50 PC1.0 0x0042AB90 XB1.0 ?.
    virtual UInt32 Read(BSStringT<wchar_t>& arString, UInt32 aiMaxLength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C600 XB1.2.1 0x82145888 PC1.2 0x0042C3A0 PC1.1 0x0042AAF0 PC1.0 0x0042AC30 XB1.0 ?.
    virtual UInt32 Read(BSStringT<char>& arString, UInt32 aiMaxLength);
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0042BB20 XB1.2.1 ? PC1.2 0x0042B960 PC1.1 0x0042AE90 PC1.0 0x0042ACD0 XB1.0 ?.
    virtual bool Exists();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E6C0 XB1.2.1 0x82145978 PC1.2 0x0042E420 PC1.1 0x0042D960 PC1.0 0x0042DA10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E000 XB1.2.1 0x82143808 PC1.2 0x0042DD60 PC1.1 0x0042C3D0 PC1.0 0x0042C440 XB1.0 ?.
    virtual UInt32 GetSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 0x00772FD0 XB1.0 ?.
    virtual UInt32 WriteF(const void* apBuffer, UInt32 aiBytes);
    // FUNCTION PC1.2.1 0x0042D650 XB1.2.1 0x82145340 PC1.2 0x0042D3F0 PC1.1 0x0042C720 PC1.0 0x0042C790 XB1.0 ?.
    virtual ~ArchiveFile();

protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C3E0 XB1.2.1 0x821454F0 PC1.2 0x0042C180 PC1.1 0x0042A8B0 PC1.0 0x0042A9F0 XB1.0 ?.
    UInt32 ReadFromArchive(void* apReadBuffer, UInt32 aiByteCount, SInt32 aiOffset);
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0042C4A0 XB1.2.1 0x821455D8 PC1.2 0x0042C240 PC1.1 0x0042A970 PC1.0 0x0042AAB0 XB1.0 ?.
    UInt32 ReadBuffered(void* destination, UInt32 bytes);
protected:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 ReadFromBuffer(void* apReadBuffer, UInt32 aiByteCount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CriticalSectionEnter()
    {
        Archive* pArch = pArchive;
        if (pArch)
            pArch->CriticalSectionEnter(pArch->pFileName);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CriticalSectionLeave()
    {
        if (pArchive)
            pArchive->CriticalSectionLeave();
    }

    Archive* pArchive;                  // 154. Name src: OR PDB
    UInt32 iArchiveOffset;             // 158. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS CompressedArchiveFile. Name src: EXE
class CompressedArchiveFile : public ArchiveFile
{
    friend class Archive;
protected:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042D6D0 XB1.2.1 0x82145A68 PC1.2 0x0042D470 PC1.1 0x0042C790 PC1.0 0x0042C800 XB1.0 ?.
    CompressedArchiveFile(const char* path, Archive* archive,
        UInt32 archiveOffset, UInt32 fileSize, UInt32 initialRead);
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x0042C920 XB1.0 ?.
    virtual inline ~CompressedArchiveFile()
    {
        z_stream* stream = static_cast<z_stream*>(pZStream);
        if (stream)
        {
            inflateEnd(stream);
            operator delete(stream);
        }
        if (pUncompressedBuffer)
            operator delete(this->pUncompressedBuffer);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0042BB50 XB1.2.1 ? PC1.2 0x0042B950 PC1.1 0x0042AC00 PC1.0 0x0042AD50 XB1.0 ?.
    virtual UInt32 GetFileSize() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042BB50 XB1.2.1 ? PC1.2 F0x0042B950 PC1.1 F0x0042AC00 PC1.0 F0x0042AD50 XB1.0 ?.
    virtual UInt32 GetSize();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042BB30 XB1.2.1 ? PC1.2 0x0042B930 PC1.1 0x0042ABE0 PC1.0 0x0042AD30 XB1.0 ?.
    virtual void Seek(SInt32 offset, SInt32 origin);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042E7F0 XB1.2.1 0x82145E50 PC1.2 0x0042E550 PC1.1 0x0042DA50 PC1.0 0x0042DB00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C6A0 XB1.2.1 ? PC1.2 0x0042C440 PC1.1 0x0042AB90 PC1.0 0x0042ACE0 XB1.0 ?.
    virtual bool Open(bool text, bool createIfMissing);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042C8C0 XB1.2.1 ? PC1.2 F0x0042C660 PC1.1 F0x0042AE70 PC1.0 F0x0042AFC0 XB1.0 ?.
    virtual UInt32 Read(BSStringT<wchar_t>& arString, UInt32 aiMaxLength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C8C0 XB1.2.1 ? PC1.2 0x0042C660 PC1.1 0x0042AE70 PC1.0 0x0042AFC0 XB1.0 ?.
    virtual UInt32 Read(BSStringT<char>& arString, UInt32 aiMaxLength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042C6F0 XB1.2.1 0x82145C38 PC1.2 0x0042C490 PC1.1 0x0042AC10 PC1.0 0x0042AD60 XB1.0 ?.
    virtual UInt32 ReadF(void* apReadBuffer, UInt32 aiByteCount);

    void* pZStream;               // 15C. Name src: OR PDB
    char* pUncompressedBuffer;            // 160. Name src: OR PDB
    UInt32 iUncompressedFileSize;       // 164. Name src: OR PDB
    UInt32 iUncompressedBufferSize;           // 168. Name src: OR PDB
    UInt32 iUncompressedBufferPos;         // 16C. Name src: OR PDB
    UInt32 iUncompressedBufferReadSize;             // 170. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Archive::CheckDelete()
{
    if (bDeleteThis) delete this;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Archive::InvalidateFile(UInt32 aiDirectoryIndex, BSHash& arFileNameHash, const char* apFileName)
{
    UInt32 fileIndex;
    if (FindFileInDirectory(aiDirectoryIndex, arFileNameHash, fileIndex, apFileName, false))
    {
        BSFileEntry& entry = pDirectories[aiDirectoryIndex].pFiles[fileIndex];
        entry.iOffset &= 0x80000000;
        return true;
    }
    return false;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82144560 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Archive::InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName)
{
    UInt32 directoryIndex;
    if (FindDirectory(arDirectoryHash, directoryIndex, apFileName))
        return InvalidateFile(directoryIndex, arFileNameHash, apFileName);
    return false;
}

#endif
