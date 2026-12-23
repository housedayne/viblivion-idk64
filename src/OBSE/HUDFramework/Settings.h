#pragma once
// HUD Framework - [HUD] in Oblivion.ini, set in the launcher and in the HUD editor. HUDFramework.ini has the rest.

#include "TESShared/Settings/XINISetting.h"

namespace hfw { namespace ini {

typedef SettingT<INISettingCollection> IniSetting;

extern IniSetting iHUDEditKey;            // DirectInput codes, 256 and up are mouse buttons; 0 for none
extern IniSetting bSpellBarTapCasts;      // false: a tap only selects the spell
extern IniSetting iSpellBarShow;          // ShowWhen
extern IniSetting iSpellBarSlots;
extern IniSetting bSpellBarVertical;
extern IniSetting fSpellBarOpacity;
extern IniSetting bSpellBarCosts, bSpellBarKeys, bSpellBarRowNames;
extern IniSetting aRowKeys[3];            // 0: no such row
extern IniSetting aSlotKeys[10];
extern IniSetting bSkillLevelUp;          // the animated notice when a skill rises
extern IniSetting bSkillProgress;         // a used skill's bar toward its next level

enum ShowWhen { kAlways, kInCombat, kWhileKeyHeld };

void Save(Setting& setting);              // to Oblivion.ini, and applies it

}} // namespace hfw::ini
