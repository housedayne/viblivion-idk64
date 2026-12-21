// File src: inferred.
// 1.0 builds it without /GS (no cookie on MakeDirAndFile/BSHash) while ResolveRelativePath has
// one, so it is a separate BSShared object.
#include "BSShared/BSArchive.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

char HashFileExtensionStrings[5][10] = {
    "", ".NIF", ".KF", ".DDS", ".WAV"
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FA040 XB1.2.1 0x825A5BE8 PC1.2 0x007B2CD0 PC1.1 0x0070A2E0 PC1.0 0x0070A4C0 XB1.0 ?.
unsigned int HashString(const char* apString, unsigned char acLength)
{
    unsigned int ihash = 0;
    if (acLength > 0)
    {
        unsigned int ichar = acLength;
        do
        {
            ihash = tolower(*apString++) + 0x1003F * ihash;
            --ichar;
        }
        while (ichar);
    }
    return ihash;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FA080 XB1.2.1 0x825A5C48 PC1.2 0x007B2D10 PC1.1 0x0070A320 PC1.0 0x0070A500 XB1.0 ?.
void BSHash::Create(const char* apString, const char* apExtension,
    BSHash& arHash)
{
    arHash.cLength = static_cast<unsigned char>(strlen(apString));
    arHash.cFirst = static_cast<unsigned char>(tolower(apString[0]));
    arHash.cLast = static_cast<unsigned char>(
        tolower(apString[arHash.cLength - 1]));
    arHash.cLast2 = static_cast<unsigned char>(
        arHash.cLength > 2 ? tolower(apString[arHash.cLength - 2]) : 0);
    arHash.iCRC = 0;
    if (arHash.cLength > 3)
        arHash.iCRC = HashString(apString + 1, arHash.cLength - 3);

    if (apExtension)
    {
        unsigned char extLength = static_cast<unsigned char>(strlen(apExtension));
        arHash.iCRC += HashString(apExtension, extLength);
        for (UInt32 i = 0; i < 5; ++i)
        {
            if (_stricmp(HashFileExtensionStrings[i], apExtension) == 0)
            {
                arHash.cFirst += 0x20 * (i & 0xFC);
                arHash.cLast += (i & 0xFE) << 6;
                arHash.cLast2 += i << 7;
                break;
            }
        }
    }
}


// FUNCTION PC1.2.1 0x006FA180 XB1.2.1 ? PC1.2 0x007B2E10 PC1.1 0x0070A430 PC1.0 0x0070A610 XB1.0 ?.
BSArchiveHeader::BSArchiveHeader()
{
    iTag = 'B' | ('S' << 8) | ('A' << 16); // "BSA\0"
    iVersion = 0x67;
    iHeaderSize = 0x24;
    iDirectories = 0;
    iFiles = 0;
    iDirectoryNamesLength = 0;
    iFileNamesLength = 0;
    iArchiveType = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FA1B0 XB1.2.1 0x825A5DF0 PC1.2 0x007B2E40 PC1.1 0x0070A460 PC1.0 0x0070A640 XB1.0 ?.
void BSHash::MakeDirAndFile(const char* apString, BSHash& arDirHash,
    BSHash& arFileHash)
{
    char pdrive[260];
    char pext[260];   // 16 in retail: too short for a name with a dot in the middle
    char pfile[260];
    char pdir[260];

    pdrive[0] = 0;
    pdir[0] = 0;
    pfile[0] = 0;
    pext[0] = 0;

    _splitpath(apString, pdrive, pdir, pfile, pext);
    BSHash::Create(pfile, pext, arFileHash);
    strcpy(pfile, pdrive);
    strcat(pfile, pdir);
    if (!pfile[0])
        strcpy(pfile, ".");
    unsigned int ilength = static_cast<unsigned int>(strlen(pfile));
    if (pfile[ilength - 1] == '\\')
        pfile[ilength - 1] = 0;
    BSHash::Create(pfile, 0, arDirHash);
}

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006FA2D0 XB1.2.1 0x825A5F00 PC1.2 0x007B2F60 PC1.1 0x0070A550 PC1.0 0x0070A730 XB1.0 ?.
BSHash::BSHash(const char* apString, BSHash::HASHPROCESS aeProcess)
{
    const char* pextension = 0;
    char pdrive[260];
    char pext[260];   // 16 in retail: too short for a name with a dot in the middle
    char pfile[260];
    char pdir[260];

    if (aeProcess != BSHash::HASH_NORMAL)
    {
        pdrive[0] = 0;
        pdir[0] = 0;
        pfile[0] = 0;
        pext[0] = 0;
        _splitpath(apString, pdrive, pdir, pfile, pext);
        if (!aeProcess)
        {
            pextension = pext;
        }
        else
        {
            strcpy(pfile, pdrive);
            strcat(pfile, pdir);
            if (!pfile[0])
                strcpy(pfile, ".");
            UInt32 ilength = static_cast<UInt32>(strlen(pfile));
            if (pfile[ilength - 1] == '\\')
                pfile[ilength - 1] = 0;
        }
        apString = pfile;
    }
    BSHash::Create(apString, pextension, *this);
}
