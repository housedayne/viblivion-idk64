// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSString.h).
#ifndef GAME_BSSTRING_H
#define GAME_BSSTRING_H

#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Types.h"
#include "OblivionVersion.h"

#if OBLIVION_VERSION < OBLIVION_1_2_0214
int BSStrCmp_1_0(const char* apStr1, const char* apStr2);
#endif

// Out-of-line strcpy used by BSStringT<char>.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004028B0 XB1.2.1 ? PC1.2 0x004028C0 PC1.1 0x00402880 PC1.0 0x004027C0 XB1.0 ?.
char* BSstrcpy(char* dst, const char* src);
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* BSstrcpy(char* dst, UInt32 auiSize, const char* src) { return strncpy(dst, src, auiSize); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int BSstrcmp(const char* a, const char* b) { return strcmp(a, b); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int BSstricmp(const char* a, const char* b) { return _stricmp(a, b); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 BSstrlen(const char* str) { return (UInt32)strlen(str); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 BSstrlen(const char* str, UInt32 auiMax) { UInt32 n = 0; while (n < auiMax && str[n]) ++n; return n; }
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* strmove(char* dst, const char* src) { return (char*)memmove(dst, src, strlen(src) + 1); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* BSstrcat(char* dst, const char* src) { return strcat(dst, src); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* BSstrcat(char* dst, UInt32 auiSize, const char* src) { return strncat(dst, src, auiSize - strlen(dst) - 1); }
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int BSvsprintf(char* dst, const char* fmt, va_list args) { return vsprintf(dst, fmt, args); }

// Bethesda's heap string. A length of 0xFFFF means "unknown, use strlen".
// CLASS BSStringT<char>. Name src: OR PDB
template <class T> class BSStringT;
// Type location src: OR PDB.
template <> class BSStringT<char>
{
public:
    enum
    {
        kLength_Unknown = 0xFFFF,
    };

    // FUNCTION PC1.2.1 0x00402D60 XB1.2.1 ? PC1.2 0x00402D70 PC1.1 0x00402D30 PC1.0 0x00402C70 XB1.0 ?.
    BSStringT<char>()
    {
        Init();
    }
    BSStringT<char>(const BSStringT<char>& other)
    {
        m_data = 0;
        m_dataLen = 0;
        m_bufLen = 0;
        Set(other.String(), 0);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSStringT<char>& operator=(const BSStringT<char>& other)
    {
        Set(other.m_data, 0);
        return *this;
    }
    // FUNCTION PC1.2.1 0x00419B10 XB1.2.1 0x82124318 PC1.2 0x004198D0 PC1.1 0x004196B0 PC1.0 0x00419800 XB1.0 ?.
    BSStringT<char>(const char* src)
    {
        m_data = 0;
        m_dataLen = 0;
        m_bufLen = 0;
        Set(src, 0);
    }
    // FUNCTION PC1.2.1 0x00402DA0 XB1.2.1 ? PC1.2 0x00402DB0 PC1.1 0x004F1B80 PC1.0 0x00402CB0 XB1.0 ?.
    ~BSStringT<char>()
    {
        Set(0, 0);
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 Length() const { return m_dataLen == kLength_Unknown ? strlen(m_data) : m_dataLen; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* c_str() const { return m_data != 0 ? m_data : ""; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* String() const { return m_data; }
    // Name src: OR PDB
    operator const char*() const { return m_data; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init() { m_data = 0; m_dataLen = 0; m_bufLen = 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 ByteLength() const { return m_data ? strlen(m_data) : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 ByteLengthWithNull() const { return ByteLength() + 1; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 MaxLength() const { return m_bufLen; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLength(UInt16 ausLength) { m_dataLen = ausLength; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaxLength(UInt16 ausLength) { m_bufLen = ausLength; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char& operator[](UInt32 auiIndex) { return m_data[m_data ? auiIndex : 0]; }

    // Case-insensitive inequality.
    bool operator!=(const BSStringT<char>& other) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool operator==(const BSStringT<char>& other) const
    {
        if (m_data == other.m_data)
            return true;
        if (!m_data || !other.m_data)
            return false;
        return strcmp(m_data, other.m_data) == 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline bool operator==(const char* apString) const { return Compare(apString, true) == 0; }

    // Like Compare, ignoring case.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline int CompareI(const char* str) const
    {
        if (!str || !m_data)
            return str ? -1 : 1;
        return _stricmp(m_data, str);
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Free()
    {
        delete (m_data);
        m_data = 0;
        m_bufLen = 0;
        m_dataLen = 0;
    }

    // Clear the string and optionally reserve storage for reuse.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Free(UInt32 reserve)
    {
        Free();
        if (reserve)
        {
            m_data = (char*)FormHeap_Allocate(reserve);
            m_bufLen = reserve;
        }
    }

    bool Set(const char* src, UInt32 minLen);
    // Out-of-line copy of Length.
    UInt32 GetLength() const;
    // Null-safe compare, case-insensitive when asked.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00412F40 XB1.2.1 0x82126690 PC1.2 0x00412F40 PC1.1 - PC1.0 - XB1.0 ?.
    int Compare(const char* str, bool ignoreCase) const
    {
        if (!str || !String())
            return str ? -1 : 1;
        if (ignoreCase)
            return _stricmp(String(), str);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        return BSStrCmp_1_0(String(), str);
#else
        return strcmp(String(), str);
#endif
    }
    int VSPrintF(const char* fmt, va_list args);
    int SPrintF(const char* fmt, ...);
    BSStringT<char>& operator+=(const char* str);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00488810 XB1.2.1 ? PC1.2 0x00488640 PC1.1 0x0048BDF0 PC1.0 0x0048BF20 XB1.0 ?.
    BSStringT<char>& operator=(const char* str)
    {
        Set(str, 0);
        return *this;
    }
    // Out-of-line copy assignment.
    BSStringT<char>& SetFromString(const BSStringT<char>& other);
    // Case-insensitive equality.
    bool IsEqualI(const char* str) const;

    char* m_data;       // 00. Name src: inferred
    UInt16 m_dataLen;   // 04. Name src: inferred
    UInt16 m_bufLen;    // 06. Name src: inferred
};

// Sets the contents, reserving at least minLen characters. src may be null.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004028D0 XB1.2.1 0x82113048 PC1.2 0x004028E0 PC1.1 0x00402BD0 PC1.0 0x00402B10 XB1.0 ?.
inline bool BSStringT<char>::Set(const char* apString, UInt32 aiMaxLen)
{
    UInt32 inewLen;
    if (!apString || (inewLen = strlen(apString)) <= aiMaxLen)
        inewLen = aiMaxLen;

    if (inewLen <= m_bufLen)
    {
        if (inewLen)
        {
            if (apString)
                BSstrcpy(m_data, apString);
            else
                *m_data = 0;
        }
        else
        {
            delete m_data;
            inewLen = 0;
            m_data = 0;
            m_bufLen = 0;
        }
    }
    else
    {
        char* pold = m_data;
        m_data = (char*)FormHeap_Allocate(inewLen + 1);
        if (m_data)
        {
            if (apString)
                BSstrcpy(m_data, apString);
            else
                *m_data = 0;
        }
        else
            inewLen = 0;
        delete pold;
        m_bufLen = inewLen <= kLength_Unknown ? (UInt16)inewLen : kLength_Unknown;
    }
    m_dataLen = inewLen <= kLength_Unknown ? (UInt16)inewLen : kLength_Unknown;
    return inewLen != 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00402D00 XB1.2.1 ? PC1.2 0x00402D10 PC1.1 0x00402CD0 PC1.0 0x00402C10 XB1.0 ?.
inline int BSStringT<char>::VSPrintF(const char* apFormat, va_list aList)
{
#ifdef VIBLIVION
    char pstring[8192];   // retail's 1024 without a limit ran over the stack with long texts from mods
    int ires = vsnprintf(pstring, sizeof(pstring), apFormat, aList);
    if (ires < 0)
        pstring[0] = 0;
#else
    char pstring[1024];
    int ires = vsprintf(pstring, apFormat, aList);
#endif
    Set(pstring, 0);
    return ires;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402E30 XB1.2.1 0x82112FD0 PC1.2 0x00402E40 PC1.1 0x00402D70 PC1.0 0x00402CD0 XB1.0 ?.
inline int BSStringT<char>::SPrintF(const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    return VSPrintF(fmt, args);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00412FA0 XB1.2.1 0x821266F8 PC1.2 0x00412FA0 PC1.1 0x004128B0 PC1.0 0x00412A80 XB1.0 ?.
inline BSStringT<char>& BSStringT<char>::operator+=(const char* str)
{
    if (str)
    {
        if (m_data)
        {
            UInt32 uiLen = strlen(str) + Length();
            if (uiLen > m_bufLen)
                Set(m_data, uiLen);
            else
            {
                m_dataLen = uiLen <= kLength_Unknown ? (UInt16)uiLen : kLength_Unknown;
            }
            strcat(m_data, str);
        }
        else
            Set(str, 0);
    }
    return *this;
}

// Wide-character string used by BSFile/Archive string reads.
// Type location src: OR PDB.
// CLASS BSStringT<wchar_t>. Name src: OR PDB
template <> class BSStringT<wchar_t>
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00430480 XB1.2.1 0x82145EA8 PC1.2 0x004301E0 PC1.1 0x0042EF00 PC1.0 0x0042EFD0 XB1.0 ?.
    bool Set(const wchar_t* src, UInt32 minLen);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004305A0 XB1.2.1 0x82146018 PC1.2 0x00430300 PC1.1 0x0042F000 PC1.0 0x0042F0D0 XB1.0 ?.
    BSStringT<wchar_t>& operator+=(const wchar_t* str);

    wchar_t* m_data;    // 00. Name src: inferred
    UInt16 m_dataLen;   // 04. Name src: inferred
    UInt16 m_bufLen;    // 06. Name src: inferred
};

// Value reset used by the Gamebryo DFALL list allocator for string elements.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTListClearValue(BSStringT<char>& value) { value.Free(); }

#endif
