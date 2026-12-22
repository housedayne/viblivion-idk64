// The Oblivion.ini settings the launcher shows, by page.
#pragma once

struct Setting
{
    enum Type
    {
        TOGGLE,
        WHOLE,  // slider
        NUMBER, // slider with decimals
        CHOICE, // apChoices, separated by '|'; stores aiValues[index]
        PIXELS, // typed in
        KEY,    // a DirectInput key code
        COLOR   // 0xRRGGBB
    };
    const char* pGroup; // heading shown above the first setting of the group
    Type eType;
    const char* pSection;
    const char* pKey;
    const char* pLabel;
    const char* pHelp;
    float fDefault; // the game's own default when the ini has no such line
    float fMin = 0.0f;
    float fMax = 0.0f;
    const char* pFormat = nullptr;
    const char* pChoices = nullptr;
    int aiValues[8] = {};
    const char* pNeeds = nullptr;    // key of the setting that must be on for this one to matter
    int iNeedsValue = 1;
};

struct Page
{
    const char* pName;
    const Setting* pSettings;
    int iCount;
    int iCategory; // the heading it is listed under, in kaCategoryNames; 1 is idk64-additions, the fork's own
};

extern const char* const kaCategoryNames[];
extern const int kiCategoryCount;
extern const Page kaPages[];
extern const int kiPageCount;

// DirectInput code of an SDL scancode, 0 when it has none, and its name for display.
int DirectInputCode(int aiScancode);
const char* DirectInputName(int aiCode);
