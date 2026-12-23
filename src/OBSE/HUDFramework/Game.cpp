#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Game.h"
#include "OBSE/HUDFramework/Util.h"

#include "OBSE/GameAPI.h"
#include "OBSE/GameObjects.h"
#include "OBSE/Hooks_Input.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESRace.h"

#include <algorithm>

namespace hfw { namespace game {

static TESNPC* PlayerBase() {
    return pPlayer ? dynamic_cast<TESNPC*>((TESForm*)pPlayer->GetObjectReference()) : nullptr;
}

bool HasPlayer() { return PlayerBase() != nullptr; }

std::string PlayerName() {
    TESNPC* base = PlayerBase();
    const char* name = base ? base->GetFullName() : nullptr;
    return name ? name : "";
}

SpellItem* LookupSpell(uint32_t formID) {
    return formID ? dynamic_cast<SpellItem*>(LookupFormByID(formID)) : nullptr;
}

uint32_t FormID(SpellItem* spell) { return spell ? spell->GetFormID() : 0; }

std::string SpellName(SpellItem* spell) {
    const char* name = spell ? spell->GetFullName() : nullptr;
    return name ? name : "";
}

float SpellCost(SpellItem* spell) { return spell && pPlayer ? spell->GetCost(pPlayer) : 0.0f; }

std::vector<std::string> SpellIconPaths(SpellItem* spell) {
    std::vector<std::string> out;
    for (BSSimpleList<EffectItem*>* e = spell; e && e->m_item; e = e->m_pkNext) {
        EffectSetting* setting = e->m_item->GetEffectSetting();
        std::string path = setting ? setting->GetTextureName() : "";
        if (!path.empty() && std::find(out.begin(), out.end(), path) == out.end()) out.push_back(path);
    }
    return out;
}

SpellItem* ActiveSpell() {
    // The chosen spell itself: GetSelectedSpell answers Heal Minor Wounds when nothing is chosen, and comparing with
    // that stand-in made Heal Minor Wounds impossible to store. A scroll's or staff's enchantment is no spell.
    MagicItem* item = pPlayer ? pPlayer->GetChosenSpell() : nullptr;
    if (!item) return nullptr;
    return dynamic_cast<SpellItem*>(item);
}

bool SetActiveSpell(SpellItem* spell) {
    // The game reads the costliest effect's icon: a spell without effects would crash it.
    if (!pPlayer || !spell || !spell->GetCostliestEffect((MagicSystem::Range)3, false)) return false;
    pPlayer->SetSelectedSpell(spell);
    return ActiveSpell() == spell;
}

bool TapCast() {
    static const int kCast = 7;
    if (!g_inputGlobal) return false;
    UInt8 key = g_inputGlobal->KeyboardInputControls[kCast];
    if (key != 0xFF) {
        g_inputGlobal->SetTap(key);
        return true;
    }
    key = g_inputGlobal->MouseInputControls[kCast];
    if (key >= 8) return false;
    g_inputGlobal->SetTap(key + 256);
    return true;
}

template <class F>
static SpellItem* FindKnown(F&& match) {
    TESNPC* base = PlayerBase();
    if (!base) return nullptr;
    TESRace* race = base->GetRace();
    for (BSSimpleList<SpellItem*>* list : {base->GetSpellList(), race ? race->GetSpellList() : nullptr})
        for (; list && list->m_item; list = list->m_pkNext)
            if (match(list->m_item)) return list->m_item;
    return nullptr;
}

bool PlayerKnowsSpell(SpellItem* spell) {
    return spell && FindKnown([&](SpellItem* s) { return s == spell; });
}

SpellItem* FindKnownSpellByName(const std::string& name) {
    return name.empty() ? nullptr : FindKnown([&](SpellItem* s) { return SpellName(s) == name; });
}

bool ActorValue(int av, float& cur, float& max) {
    if (!pPlayer || av < 0 || av > 32) return false;
    ::ActorValue::Index index = (::ActorValue::Index)av;
    cur = (float)pPlayer->GetActorValue(index);
    max = (float)pPlayer->GetBaseActorValue(index) + pPlayer->GetModifier(PlayerCharacter::MAGIC, index);
    if (max < 1.0f) max = 1.0f;
    return true;
}

int PlayerLevel() { return pPlayer ? pPlayer->GetLevel() : 0; }

bool Skill(int av, int& level, float& progress) {
    level = 0;
    progress = 0;
    if (!pPlayer || av < 12 || av > 32) return false;
    ::ActorValue::Index index = (::ActorValue::Index)av;
    level = (int)pPlayer->GetBaseActorValue(index);
    progress = pPlayer->GetSkillProgression(index);
    if (!(progress >= 0)) progress = 0;   // NaN too
    if (progress > 1) progress = 1;
    return true;
}

std::string SkillName(int av) {
    const char* name = av >= 12 && av <= 32 ? ::ActorValue::GetActorValueName((::ActorValue::Index)av) : nullptr;
    return name ? name : "";
}

float CurrentMagicka() { return pPlayer ? (float)pPlayer->GetActorValue(::ActorValue::MAGICKA) : 0.0f; }

bool IsKeyDown(uint16_t dxScanCode) { return g_inputGlobal && g_inputGlobal->IsKeyPressedReal(dxScanCode); }

void HideKey(uint16_t dxScanCode, bool hide) {
    if (hide) PluginAPI::DisableKey(dxScanCode);
    else PluginAPI::EnableKey(dxScanCode);
}

std::string KeyName(int code) {
    switch (code) {
    case 0: return "None";
    case 42: return "Shift";
    case 29: return "Ctrl";
    case 56: return "Alt";
    }
    if (code >= 2 && code <= 11) return std::string(1, "1234567890"[code - 2]);
    if (code == 258) return "Middle mouse";
    if (code > 258 && code < 264) return "Mouse " + std::to_string(code - 255);
    return ToUtf8(OBSEKeyName((UInt32)code));
}

bool InCombat() { return pPlayer && pPlayer->IsPlayerCharacterInCombat(true); }

}} // namespace hfw::game
