// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Font.h).
#ifndef OBLIVION_INTERFACE_FONT_H
#define OBLIVION_INTERFACE_FONT_H

#include <string>
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

class NiNode;
class NiAVObject;
class NiTriShape;

// Enum src: OR PDB.
// Type location src: inferred.
enum FONTS
{
    FONT_NONE = -1,
    FONT_1 = 0,
    FONT_2 = 1,
    FONT_3 = 2,
    FONT_4 = 3,
    FONT_5 = 4,
    FONT_COUNT = 5,
#ifdef VIBLIVION
    FONT_SLOTS = 31,   // numbers 7 to 31 hold the fonts of Data\Fonts\Extra
#else
    FONT_SLOTS = FONT_COUNT,
#endif
};

// One loaded font.
// CLASS Font. Name src: OR PDB
// Texture coordinate of a letter corner.
// Type location src: FNV PDB.
// CLASS UVMap. Name src: OR PDB
struct UVMap
{
    float fU;                   // 00. Name src: OR PDB
    float fV;                   // 04. Name src: OR PDB
};

// One letter of a font file.
// Type location src: FNV PDB.
// CLASS FontLetter. Name src: OR PDB
struct FontLetter
{
    SInt32 iTextureIndex;       // 00. Name src: OR PDB
    UVMap pMapping[4];          // 04. Name src: OR PDB
    float fWidth;               // 24. Name src: OR PDB
    float fHeight;              // 28. Name src: OR PDB
    float fLeadingEdge;         // 2C. Name src: OR PDB
    float fSpacing;             // 30. Name src: OR PDB
    float fTopEdge;             // 34. Name src: OR PDB
};

// A texture named by a font file.
// Type location src: FNV PDB.
// CLASS TextureFile. Name src: OR PDB
struct TextureFile
{
    SInt32 iType;               // 00. Name src: OR PDB
    char pFilename[0x20];       // 04. Name src: OR PDB
};

// Contents of a font file.
// Type location src: FNV PDB.
// CLASS FontData. Name src: OR PDB
struct FontData
{
    float fBaseLine;                    // 000. Name src: OR PDB
    SInt32 iTextureCount;               // 004. Name src: OR PDB
    TextureFile pTextureFiles[8];       // 008. Name src: OR PDB
    FontLetter pFontLetters[256];       // 128. Name src: OR PDB
#ifdef XENON
    // Byte-swaps the little-endian font file after it is read.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x822CDCC8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian();
#endif
};

// Type location src: OR PDB.
class Font
{
public:
    // Layout of one Font::PrepText call: the text in, the wrapped text and its measures out.
    // Type location src: OR PDB.
    // CLASS Font::TextData. Name src: OR PDB
    class TextData
    {
    public:
        // FUNCTION PC1.2.1 0x00575610 XB1.2.1 ? PC1.2 0x00575510 PC1.1 0x00568480 PC1.0 0x00568680 XB1.0 ?.
        TextData(SInt32 aiWidth, SInt32 aiHeight, SInt32 aiLineStart, SInt32 aiLineEnd, char acLineSep);
        // FUNCTION PC1.2.1 0x005756A0 XB1.2.1 ? PC1.2 0x005755A0 PC1.1 0x00568500 PC1.0 0x00568700 XB1.0 ?.
        ~TextData();

        // Width of a laid out line, -1 when out of range.
        // Name src: inferred.
        // FUNCTION PC1.2.1 0x00573D20 XB1.2.1 ? PC1.2 0x00573C20 PC1.1 0x00566E60 PC1.0 0x00567040 XB1.0 ?.
        SInt32 FindLineWidth(SInt32 aiLine);
        // Inlined copy of the same lookup.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        inline SInt32 GetLineWidth(SInt32 aiLine)
        {
            BSSimpleList<SInt32>* pNode = &xLineWidths;
            for (SInt32 i = 0; i < aiLine; i++)
            {
                if (!pNode)
                    return -1;
                pNode = pNode->m_pkNext;
            }
            if (pNode)
                return pNode->m_item;
            return -1;
        }

        BSStringT<char> xNewText;             // 00. Name src: OR PDB
        SInt32 iWidth;                  // 08 limit in, widest line out. Name src: OR PDB
        SInt32 iHeight;                 // 0C limit in, total height out. Name src: OR PDB
        SInt32 iLineStart;              // 10. Name src: OR PDB
        SInt32 iLineEnd;                // 14 limit in, line count out. Name src: OR PDB
        SInt32 iCharCount;              // 18. Name src: OR PDB
        char cLineSep;                  // 1C. Name src: OR PDB
        UInt8 pad1D;                    // 1D. Name src: inferred
        UInt16 pad1E;                   // 1E. Name src: inferred
        BSSimpleList<SInt32> xLineWidths; // 20. Name src: OR PDB
    };
    // Folds the curly quote characters to plain ones.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ConvertCharacter(char& acChar);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005757A0 XB1.2.1 0x822CBC70 PC1.2 0x005756A0 PC1.1 0x00567B30 PC1.0 0x00567CE0 XB1.0 ?.
    Font(SInt32 aiFontNum, char* apFilename, bool abLoad);
    // FUNCTION PC1.2.1 0x00573E70 XB1.2.1 ? PC1.2 0x00573D70 PC1.1 0x00567BF0 PC1.0 0x00567DA0 XB1.0 ?.
    ~Font();
    // Loads the font file.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005744E0 XB1.2.1 0x822CDDA0 PC1.2 0x005743E0 PC1.1 0x00567230 PC1.0 0x00567410 XB1.0 ?.
    void Load();
    // Builds the geometry for a string of text.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00576670 XB1.2.1 0x822CC5E0 PC1.2 0x00576570 PC1.1 0x00569D20 PC1.0 0x00569F20 XB1.0 ?.
    NiAVObject* CreateText(BSStringT<char>& axTextString, SInt32& aiWidth, SInt32& aiHeight, SInt32 aiLineStart, SInt32 aiLineEnd,
                             SInt32 aiFlags, char aiLineBreakChar, const NiColorA& axFontColor, bool apUpperLeftCorner);
    // Breaks a text into lines of at most *apWidth pixels by replacing spaces with acBreak; returns the line
    // count and reports the widest line and the total height.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00574A80 XB1.2.1 0x822CE2A0 PC1.2 0x00574980 PC1.1 0x00567F40 PC1.0 0x005680F0 XB1.0 ?.
    SInt32 LineBreakText(BSStringT<char>& axTextString, SInt32& aiWidth, SInt32& aiHeight, bool abSkipHyperLinkedCharacters, char acEolChar);
protected:
    // Computes the x offset of a text for its justification.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00573C10 XB1.2.1 0x822CC198 PC1.2 0x00573B30 PC1.1 0x00566C20 PC1.0 0x00566E00 XB1.0 ?.
    void GetLineOffsets(const char* apTextString, float& afX, float& afY, SInt32 aiFlags, UInt32 aiStart);
public:
    // Builds a text object for a string at a position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00575870 XB1.2.1 0x822CC230 PC1.2 0x00575770 PC1.1 0x00568690 PC1.0 0x00568890 XB1.0 ?.
    NiAVObject* MakeString(float afStartX, float afStartY, float afZ, BSStringT<char>& apTextString, SInt32& aiWidth, SInt32 aiFlags,
        const NiColorA& axFontColor, bool abUpperLeftCorner);
    // Creates the geometry for a number of characters.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00574200 XB1.2.1 0x822CD940 PC1.2 0x00574100 PC1.1 0x00567C80 PC1.0 0x00567E30 XB1.0 ?.
    NiTriShape* MakeTriShape(SInt32 aiCount, const NiColorA& apColor);
    // Writes one character quad into the geometry.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00573F10 XB1.2.1 0x822CD5B0 PC1.2 0x00573E10 PC1.1 0x00566F00 PC1.0 0x005670E0 XB1.0 ?.
    void AddChar(FontLetter* apLetter, SInt32 aiVert, NiTriShape* apShape, NiPoint3& axPos, const NiColorA* apColor);

    // Decodes entities and breaks a text into lines.
    void PrepText(BSStringT<char>& apOrigString, TextData& axData);
    // Measures a string; returns the number of lines.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005739C0 XB1.2.1 0x822CBF20 PC1.2 0x005738E0 PC1.1 0x005669F0 PC1.0 0x00566BD0 XB1.0 ?.
    SInt32 GetStringDimensions(const char* apTextString, float& afX, float& afY, SInt32 aiCharsToDo, float afMaxWidth, bool abUseParagraphHeight, UInt32 aiStart);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00573950 XB1.2.1 ? PC1.2 0x00573870 PC1.1 0x00566E90 PC1.0 0x00567070 XB1.0 ?.
    void KillData();

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetFontHeight() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetMaxDrop() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetBaseLine() { return pFontData ? pFontData->fBaseLine : 0.0f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetRefCount() { return iRefCount; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFilename() { return pFontFile; }
#ifdef VIBLIVION
    bool IsLoaded() { return iRefCount > 0; }
#endif

private:
    UInt16 iRefCount;           // 00. Name src: OR PDB
public:
    UInt8 pad02[2];             // 02. Name src: inferred
private:
    char* pFontFile;                // 04. Name src: OR PDB
    SInt32 iFontNum;                // 08. Name src: OR PDB
    NiPointer<NiTexturingProperty> pTextureData[8]; // 0C. Name src: OR PDB
    float fFontHeight;               // 2C. Name src: OR PDB
    float fMaxDrop;               // 30. Name src: OR PDB
    SInt32 iLineOverlap;        // 34. Name src: OR PDB
public:
    FontData* pFontData;        // 38. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS FontManager. Name src: EXE
class FontManager
{
public:
    class TextData;

    // GLOBAL PC1.2.1 0x00B12E3C XB1.2.1 ? PC1.2 0x00B12E3C PC1.1 0x00AFA950 PC1.0 0x00AE1400 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFont_5_Filename;
    // GLOBAL PC1.2.1 0x00B12E34 XB1.2.1 ? PC1.2 0x00B12E34 PC1.1 0x00AFA930 PC1.0 0x00AE13E0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFont_4_Filename;
    // GLOBAL PC1.2.1 0x00B12E2C XB1.2.1 ? PC1.2 0x00B12E2C PC1.1 0x00AFA948 PC1.0 0x00AE13F8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFont_3_Filename;
    // GLOBAL PC1.2.1 0x00B12E24 XB1.2.1 ? PC1.2 0x00B12E24 PC1.1 0x00AFA97C PC1.0 0x00AE142C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFont_2_Filename;
    // GLOBAL PC1.2.1 0x00B12E1C XB1.2.1 ? PC1.2 0x00B12E1C PC1.1 0x00AFA974 PC1.0 0x00AE1424 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> sFont_1_Filename;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumCharTypes
    {
        eSTART_TAG = 1,
        eEND_TAG = 2,
        eWHITESPACE = 4,
        eQUOTE = 8,
        eEQUAL = 16,
        eEOF = 32,
    };
    // Type location src: OR PDB.
    // CLASS FontManager::CharData. Name src: OR PDB
    class CharData
    {
    public:
        // FUNCTION PC1.2.1 0x00576F30 XB1.2.1 0x822D2320 PC1.2 0x00576E30 PC1.1 0x00569A80 PC1.0 0x00569C80 XB1.0 ?.
        CharData(SInt32 aiFont, char aucChar, NiColorA aColor, SInt32 auiArg);
        // Name & locals src: OR PDB.
        // FUNCTION PC1.2.1 0x00577060 XB1.2.1 0x822D2210 PC1.2 0x00576F60 PC1.1 0x00569BB0 PC1.0 0x00569DB0 XB1.0 ?.
        CharData* Copy();
        // Sets the character and refreshes its metrics.
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00577120 XB1.2.1 0x822D2120 PC1.2 0x00577020 PC1.1 0x00569C70 PC1.0 0x00569E70 XB1.0 ?.
        void SetChar(char aucChar);
        // Switches to another font and refreshes the metrics of the character.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFont(SInt32 auiFont) { iFontIndex = auiFont; SetChar(cChar); }
        // Resets to a space in the default colour.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 0x00577690 XB1.2.1 0x822D2070 PC1.2 0x00577590 PC1.1 0x0056A9D0 PC1.0 0x0056ABD0 XB1.0 ?.
        void RevertToDefault();

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsCharacter() { return !(const char*)xFilename || !xFilename[0u]; }

        SInt32 iFontIndex;              // 00. Name src: OR PDB
        char cChar;               // 04. Name src: OR PDB
        UInt8 pad05, pad06, pad07;  // 05 scalars: arrays give locals a /GS cookie. Name src: inferred
        NiColorA xColor;             // 08. Name src: OR PDB
        SInt32 iJustification;               // 18. Name src: OR PDB
        BSStringT<char> xFilename;           // 1C. Name src: OR PDB
        SInt32 iWidth;         // 24. Name src: OR PDB
        SInt32 iRise;        // 28. Name src: OR PDB
        SInt32 iDrop;        // 2C. Name src: OR PDB
        SInt32 iLeadingEdge;               // 30. Name src: OR PDB
        SInt32 iX;                  // 34. Name src: OR PDB
    };

    class TextPage;
    class TextDoc;
    // One line of laid out text.
    // Type location src: OR PDB.
    // CLASS FontManager::TextLine. Name src: OR PDB
    class TextLine
    {
    public:
        // FUNCTION PC1.2.1 0x00577710 XB1.2.1 0x822D1CA8 PC1.2 0x00577610 PC1.1 0x00568530 PC1.0 0x00568730 XB1.0 ?.
        TextLine(TextPage* apPage, CharData* apChar, SInt32 auiArg, SInt32 aiMaxWidth);
        // FUNCTION PC1.2.1 0x005771C0 XB1.2.1 ? PC1.2 0x005770C0 PC1.1 0x0056AA50 PC1.0 0x0056AC50 XB1.0 ?.
        ~TextLine();
        // Adds a character at the tail (or the head when abHead) and returns the new line when it wrapped.
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x005772A0 XB1.2.1 0x822D0BF8 PC1.2 0x005771A0 PC1.1 0x0056A580 PC1.0 0x0056A780 XB1.0 ?.
        TextLine* AddChar(CharData* apChar, bool abHead);

        NiTList<CharData*> xChars;  // 00. Name src: OR PDB
        SInt32 iWidth;              // 10. Name src: OR PDB
        SInt32 iNextSpacing;               // 14. Name src: OR PDB
        SInt32 iRise;             // 18. Name src: OR PDB
        SInt32 iDrop;               // 1C. Name src: OR PDB
        SInt32 iSkippedSpace;            // 20. Name src: OR PDB
        SInt32 iJustify;            // 24. Name src: OR PDB
        SInt32 iPageWidth;           // 28. Name src: OR PDB
        SInt32 iY;               // 2C. Name src: OR PDB
        TextPage* pPage;            // 30. Name src: OR PDB
    };

    // One page of laid out text.
    // Type location src: OR PDB.
    // CLASS FontManager::TextPage. Name src: OR PDB
    class TextPage
    {
    public:
        // FUNCTION PC1.2.1 0x00577A10 XB1.2.1 ? PC1.2 0x00577910 PC1.1 0x0056AD10 PC1.0 0x0056AF10 XB1.0 ?.
        TextPage(TextDoc* apDoc, CharData* apChar, SInt32 aiWidth, SInt32 aiPageHeight);
        // Starts a page with an already laid out line.
        // FUNCTION PC1.2.1 0x005765B0 XB1.2.1 ? PC1.2 0x005764B0 PC1.1 0x005685B0 PC1.0 0x005687B0 XB1.0 ?.
        TextPage(TextDoc* apDoc, TextLine* apLine, SInt32 aiWidth, SInt32 aiPageHeight);
        // FUNCTION PC1.2.1 0x005777A0 XB1.2.1 0x822D1F48 PC1.2 0x005776A0 PC1.1 0x0056AF00 PC1.0 0x0056B100 XB1.0 ?.
        ~TextPage();
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00577840 XB1.2.1 0x822D0918 PC1.2 0x00577740 PC1.1 0x0056AB30 PC1.0 0x0056AD30 XB1.0 ?.
        TextPage* AddChar(CharData* apChar, SInt32 aiArg);
        // Name src: OR PDB. Args src: FNV PDB.
        // FUNCTION PC1.2.1 0x00574FB0 XB1.2.1 ? PC1.2 0x00574EB0 PC1.1 0x005678E0 PC1.0 0x00567AC0 XB1.0 ?.
        SInt32 GetCharCountForFont(SInt32 aiFont);

        NiTList<TextLine*> xLines;  // 00. Name src: OR PDB
        SInt32 iWidth;              // 10. Name src: OR PDB
        SInt32 iHeight;               // 14. Name src: OR PDB
        SInt32 iPageWidth;           // 18. Name src: OR PDB
        SInt32 iPageHeight;               // 1C. Name src: OR PDB
        SInt32 iLastFontHeight;         // 20. Name src: OR PDB
        SInt32 pCharsPerFont[FONT_SLOTS];    // 24. Name src: OR PDB
        TextDoc* pDoc;             // 38. Name src: OR PDB
    };

    // Laid out paged text. Only the members used so far are declared.
    // Type location src: OR PDB.
    // CLASS FontManager::TextDoc. Name src: OR PDB
    class TextDoc
    {
    public:
        // Name src: OR PDB
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        TextDoc(SInt32 aiWidth, SInt32 auiArg, SInt32 auiPage) : iPageWidth(aiWidth), iPageHeight(auiArg), iPageNum(auiPage) {}
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00576AB0 XB1.2.1 0x822D0168 PC1.2 0x005769B0 PC1.1 0x0056A0C0 PC1.0 0x0056A2C0 XB1.0 ?.
        void Render(NiNode* apNode, TextData* apParams);
        // FUNCTION PC1.2.1 0x00577AA0 XB1.2.1 ? PC1.2 0x005779A0 PC1.1 0x0056ADA0 PC1.0 0x0056AFA0 XB1.0 ?.
        ~TextDoc();
        // Adds a character to the last page, or to a new page.
        // Name & args & locals src: OR PDB.
        // FUNCTION PC1.2.1 0x00577B40 XB1.2.1 0x822D0800 PC1.2 0x00577A40 PC1.1 0x0056AE40 PC1.0 0x0056B040 XB1.0 ?.
        void AddChar(CharData* apChar, SInt32 aiArg, bool abNewPage);
        // Page shown now; 0 when the index is past the last page.
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        TextPage* CurrentPage();

        NiTList<TextPage*> xPages;  // 00. Name src: OR PDB
        SInt32 iPageWidth;              // 10. Name src: OR PDB
        SInt32 iPageHeight;               // 14. Name src: OR PDB
        SInt32 iPageNum;       // 18. Name src: OR PDB
    };

    // FUNCTION PC1.2.1 0x00576420 XB1.2.1 0x822CE7B8 PC1.2 0x00576320 PC1.1 0x00568310 PC1.0 0x005684C0 XB1.0 ?.
    FontManager();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00576A30 XB1.2.1 0x822CE758 PC1.2 0x00576930 PC1.1 0x00569260 PC1.0 0x00569460 XB1.0 ?.
    static FontManager* Instance();
    // Returns a cached layout of the text.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00577C10 XB1.2.1 0x822CECE0 PC1.2 0x00577B10 PC1.1 0x0056AFA0 PC1.0 0x0056B1A0 XB1.0 ?.
    TextDoc* PrepHypertext(BSStringT<char>& axTextString, TextData& axData);
    // Lays out a text into pages.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00578960 XB1.2.1 0x822CFCC8 PC1.2 0x00578860 PC1.1 0x0056BCB0 PC1.0 0x0056BEB0 XB1.0 ?.
    TextDoc* PrepText(BSStringT<char>& arText, TextData& arParams);
    // Builds paged text geometry into a node.
    // Name src: FNV PDB. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00578C10 XB1.2.1 0x822D0040 PC1.2 0x00578B10 PC1.1 0x0056BF70 PC1.0 0x0056C170 XB1.0 ?.
    bool CreateText(BSStringT<char> aText, TextData& arParams, NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00575000 XB1.2.1 0x822D1170 PC1.2 0x00574F00 PC1.1 0x00569490 PC1.0 0x00569690 XB1.0 ?.
    NiTriShape* MakeImage(BSStringT<char> axFilename, NiPoint3 axPos, SInt32 aiWidth, SInt32 aiHeight);

    // FUNCTION PC1.2.1 0x00576570 XB1.2.1 ? PC1.2 0x00576470 PC1.1 0x005692D0 PC1.0 0x005694D0 XB1.0 ?.
    ~FontManager();
    // Deletes the font manager. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00577270 XB1.2.1 ? PC1.2 0x00577170 PC1.1 0x0056AB00 PC1.0 0x0056AD00 XB1.0 ?.
    static void Free();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef VIBLIVION
    // A number no font has shows the first one, as when a menu asks for an extra font that isn't installed.
    Font* GetFont(SInt32 aiFont) { return aiFont >= 0 && aiFont < FONT_SLOTS && pFont[aiFont] ? pFont[aiFont] : pFont[0]; }
    // A font file's name without folder and extension; empty for a free number. Numbers count from 1.
    std::string GetFontName(SInt32 aiNumber);
    // 0 when there is none of that name.
    SInt32 GetFontNumber(const char* apName);
private:
    void LoadExtraFonts();
public:
#else
    Font* GetFont(SInt32 aiFont) { return pFont[aiFont]; }
#endif

    Font* pFont[FONT_SLOTS];            // 00. Name src: OR PDB
    bool bUseNewFonts;                  // 14. Name src: OR PDB
    UInt8 pad15[3];                 // 15. Name src: inferred
    // GLOBAL PC1.2.1 0x00B3A6BC XB1.2.1 0x82AF153C PC1.2 0x00B3A6BC PC1.1 0x00AFA904 PC1.0 0x00AE13B4 XB1.0 ?. Name src: OR PDB
    static FontManager* pInstance;
    // Token class bits of a character (1 open, 2 close, 4 space, 8 quote, 0x10 equals, 0x20 end).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00573760 XB1.2.1 0x822CE928 PC1.2 0x00573680 PC1.1 0x00566CB0 PC1.0 0x00566E90 XB1.0 ?.
    SInt32 GetCharType(char acchar);
    // Reads characters from apSource at aiIndex up to a token whose class matches aebfMatches.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00574E00 XB1.2.1 0x822CEB80 PC1.2 0x00574D00 PC1.1 0x00569300 PC1.0 0x00569500 XB1.0 ?.
    BSStringT<char> CollectTo(char* apSource, SInt32& aiIndex, SInt32 aebfMatches, SInt32 aebfInvMatches, SInt32& aeResultMatch,
        char& acResultChar, bool bKeep);
};

// Layout parameters for building text geometry.
// CLASS FontManager::TextData. Name src: OR PDB
class FontManager::TextData
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TextData()
    {
        cLineSep = 10;
        iNumPages = 0;
        iNumLines = 0;
    }
    ~TextData();

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetWidth() { return iWidth; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetHeight() { return iHeight; }

    SInt32 iDefaultFont;                  // 00. Name src: OR PDB
    SInt32 iJustification;                // 04. Name src: OR PDB
    NiColorA xColor;                // 08. Name src: OR PDB
    char cLineSep;                   // 18. Name src: OR PDB
    SInt32 iWidth;              // 1C. Name src: OR PDB
    SInt32 iHeight;             // 20. Name src: OR PDB
    SInt32 iPageNum;                  // 24. Name src: OR PDB
    SInt32 iLines;                  // 28. Name src: OR PDB
    SInt32 iNumPages;                  // 2C. Name src: OR PDB
    SInt32 iNumLines;                   // 30. Name src: OR PDB
    bool bIsHypertext;                   // 34. Name src: OR PDB
    BSStringT<char> xNewText;               // 38. Name src: OR PDB
};

// Page shown now; 0 when the index is past the last page.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline FontManager::TextPage* FontManager::TextDoc::CurrentPage()
{
    NiTListItem<TextPage*>* pPageItem = xPages.m_pkHead;
    SInt32 iPage = iPageNum;
    if (!pPageItem)
        return 0;
    do
    {
        if (!iPage--)
            break;
        pPageItem = pPageItem->m_pkNext;
    } while (pPageItem);
    return pPageItem ? pPageItem->m_element : 0;
}

// FUNCTION PC1.2.1 0x00576F30 XB1.2.1 0x822D2320 PC1.2 0x00576E30 PC1.1 0x00569A80 PC1.0 0x00569C80 XB1.0 ?.
inline FontManager::CharData::CharData(SInt32 aiFontIndex, char acChar, NiColorA axColor, SInt32 aiJustification)
{
#ifdef VIBLIVION
    iFontIndex = aiFontIndex >= 0 && aiFontIndex < FONT_SLOTS && FontManager::Instance()->pFont[aiFontIndex] ? aiFontIndex : 0;
#else
    iFontIndex = aiFontIndex < 5 ? (aiFontIndex < 0 ? 0 : aiFontIndex) : 5;
#endif
    cChar = acChar;
    xColor = axColor;
    iJustification = aiJustification;
    xFilename.Free();
    UInt32 uiIndex = iFontIndex;
    FontLetter* pGlyph = &FontManager::Instance()->GetFont(uiIndex)->pFontData->pFontLetters[(UInt8)cChar];
    iWidth = (SInt32)(0.0f != pGlyph->fWidth + pGlyph->fWidth ? pGlyph->fSpacing + pGlyph->fLeadingEdge : 0.0f);
    uiIndex = iFontIndex;
    iRise = (SInt32)FontManager::Instance()->GetFont(uiIndex)->pFontData->fBaseLine;
    iDrop = (SInt32)(pGlyph->fHeight - pGlyph->fTopEdge);
    iLeadingEdge = 0;
    iX = 0;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00577060 XB1.2.1 0x822D2210 PC1.2 0x00576F60 PC1.1 0x00569BB0 PC1.0 0x00569DB0 XB1.0 ?.
inline FontManager::CharData* FontManager::CharData::Copy()
{
    CharData* pnew = new CharData(iFontIndex, cChar, xColor, iJustification);
    pnew->xFilename = xFilename;
    pnew->iWidth = iWidth;
    pnew->iRise = iRise;
    pnew->iDrop = iDrop;
    pnew->iX = iX;
    pnew->iLeadingEdge = 0;
    return pnew;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00577120 XB1.2.1 0x822D2120 PC1.2 0x00577020 PC1.1 0x00569C70 PC1.0 0x00569E70 XB1.0 ?.
inline void FontManager::CharData::SetChar(char acChar)
{
    cChar = acChar;
    if (IsCharacter())
    {
        UInt32 uiIndex = iFontIndex;
        FontLetter* pGlyph = &FontManager::Instance()->GetFont(uiIndex)->pFontData->pFontLetters[(UInt8)cChar];
        iWidth = (SInt32)((pGlyph->fWidth != 0.0f ? pGlyph->fSpacing + pGlyph->fLeadingEdge : 0.0f) + pGlyph->fWidth);
        uiIndex = iFontIndex;
        iRise = (SInt32)FontManager::Instance()->GetFont(uiIndex)->pFontData->fBaseLine;
        uiIndex = iFontIndex;
        iDrop = (SInt32)-FontManager::Instance()->GetFont(uiIndex)->GetMaxDrop();
        iLeadingEdge = 0;
    }
    iX = 0;
}

// FUNCTION PC1.2.1 0x00577710 XB1.2.1 0x822D1CA8 PC1.2 0x00577610 PC1.1 0x00568530 PC1.0 0x00568730 XB1.0 ?.
inline FontManager::TextLine::TextLine(TextPage* apPage, CharData* apChar, SInt32 aiSkippedSpace, SInt32 aiPageWidth)
{
    iWidth = 0;
    iJustify = apChar->iJustification;
    iPageWidth = aiPageWidth;
    pPage = apPage;
    iNextSpacing = 0;
    iRise = 0;
    iDrop = 0;
    iSkippedSpace = aiSkippedSpace;
    AddChar(apChar, false);
}

// FUNCTION PC1.2.1 0x005777A0 XB1.2.1 0x822D1F48 PC1.2 0x005776A0 PC1.1 0x0056AF00 PC1.0 0x0056B100 XB1.0 ?.
inline FontManager::TextPage::~TextPage()
{
    while (xLines.GetSize())
    {
        TextLine* pLine = xLines.RemoveHead();
        delete pLine;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00592370 XB1.2.1 ? PC1.2 0x005922E0 PC1.1 0x005852B0 PC1.0 0x00585460 XB1.0 ?.
inline FontManager::TextData::~TextData()
{
}

// FUNCTION PC1.2.1 0x005756A0 XB1.2.1 ? PC1.2 0x005755A0 PC1.1 0x00568500 PC1.0 0x00568700 XB1.0 ?.
inline Font::TextData::~TextData()
{
    xLineWidths.RemoveAll();
}

#endif
