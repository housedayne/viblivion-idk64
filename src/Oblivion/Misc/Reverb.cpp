#include "Oblivion/Misc/Reverb.h"

#include "Oblivion/AI/PlayerCharacter.h"
#include "Port/Platform.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWorldSpace.h"
#include <ctype.h>
#include <string.h>
#include <string>

SettingT<INISettingCollection> bReverb("bReverb:Audio", true);
SettingT<INISettingCollection> fReverbOutdoors("fReverbOutdoors:Audio", 0.3f);
SettingT<INISettingCollection> fReverbCity("fReverbCity:Audio", 0.4f);
SettingT<INISettingCollection> fReverbHouse("fReverbHouse:Audio", 0.6f);
SettingT<INISettingCollection> fReverbHall("fReverbHall:Audio", 0.8f);
SettingT<INISettingCollection> fReverbDungeon("fReverbDungeon:Audio", 0.8f);
SettingT<INISettingCollection> fReverbCave("fReverbCave:Audio", 1.0f);
SettingT<INISettingCollection> fReverbSewer("fReverbSewer:Audio", 0.9f);

#ifdef VIBLIVION_SDL
namespace
{
TESObjectCELL* s_pCell = 0;
int s_iKind = port::REVERB_OUTDOORS;

bool Has(const std::string& akText, const char* const* apWords)
{
    for (; *apWords; ++apWords)
        if (akText.find(*apWords) != std::string::npos)
            return true;
    return false;
}

std::string Lower(const char* apText)
{
    std::string k = apText ? apText : "";
    for (char& c : k)
        c = (char)tolower((unsigned char)c);
    return k;
}

// From the cell's editor ID and name, and whether the game plays dungeon music there.
int Classify(TESObjectCELL* apCell)
{
    if (!apCell->GetInterior())
    {
        // the cities are worldspaces of their own; Tamriel and the Shivering Isles are the open land
        TESWorldSpace* pWorld = apCell->GetWorldSpace();
        const std::string kWorld = Lower(pWorld ? pWorld->GetFormEditorID() : "");
        static const char* const kaOpen[] = {"tamriel", "seworld", "oblivion", 0};
        return kWorld.empty() || Has(kWorld, kaOpen) ? port::REVERB_OUTDOORS : port::REVERB_CITY;
    }
    const std::string kName = Lower(apCell->GetFormEditorID()) + " " + Lower(apCell->GetFullName());
    static const char* const kaSewer[] = {"sewer", 0};
    static const char* const kaCave[] = {"cave", "mine", "grotto", "cavern", "lair", "burrow", 0};
    static const char* const kaHall[] = {"castle", "palace", "chapel", "cathedral", "temple", "arena", "cloister",
                                         "priory", "hall", 0};
    static const char* const kaStone[] = {"fort", "ruin", "ayleid", "vault", "crypt", "tomb", "catacomb", "barrow",
                                          "dungeon", "prison", "jail", "undercroft", 0};
    if (Has(kName, kaSewer))
        return port::REVERB_SEWER;
    if (Has(kName, kaCave))
        return port::REVERB_CAVE;
    if (Has(kName, kaStone))
        return port::REVERB_DUNGEON;
    if (Has(kName, kaHall))
        return port::REVERB_HALL;
    NiPoint3 kWhere = pPlayer->GetLocationOnReference();
    if (apCell->GetMusicType(&kWhere) == CMT_DUNGEON)
        return port::REVERB_DUNGEON;
    return port::REVERB_HOUSE;
}

float Strength(int aiKind)
{
    SettingT<INISettingCollection>* const apSettings[port::REVERB_COUNT] = {
        &fReverbOutdoors, &fReverbCity, &fReverbHouse, &fReverbHall, &fReverbDungeon, &fReverbCave, &fReverbSewer};
    return apSettings[aiKind]->uValue.f;
}
}   // namespace
#endif

void reverb::Update()
{
#ifdef VIBLIVION_SDL
    if (!pPlayer)
        return;
    TESObjectCELL* pCell = pPlayer->GetParentCell();
    if (pCell && pCell != s_pCell)
    {
        s_pCell = pCell;
        s_iKind = Classify(pCell);
    }
    port::AudioSetReverb(s_iKind, bReverb.uValue.b ? Strength(s_iKind) : 0.0f);
#endif
}
