#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/GameHud.h"

#include "OBSE/HUDFramework/Editor.h"
#include "OBSE/HUDFramework/Placement.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "TESShared/Renderer.h"

#include <algorithm>
#include <unordered_map>
#include <vector>

namespace hfw { namespace gamehud {

// The tiles the game looks for by id. Mods rebuild the file but keep these; everything else goes with the one it overlaps.
enum { kBars, kWeapon, kSpell, kCompass, kEffects, kLevelUp, kGroups };
struct GroupInfo {
    const char* id;
    const char* label;
    int tiles[6];
};
static const GroupInfo kInfo[kGroups] = {
    {"Game.Bars", "Health, magicka, fatigue", {2, 3, 4, 9}},
    {"Game.Weapon", "Weapon", {5, 10}},
    {"Game.Spell", "Spell", {6, 11}},
    {"Game.Compass", "Compass", {7, 14, 20, 12}},
    {"Game.Effects", "Active effects", {16}},
    {"Game.LevelUp", "Level up sign", {18}},
};

struct Box {
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    bool Empty() const { return x1 <= x0 || y1 <= y0; }
    void Add(const Box& b) {
        if (b.Empty()) return;
        x0 = (std::min)(x0, b.x0); y0 = (std::min)(y0, b.y0);
        x1 = (std::max)(x1, b.x1); y1 = (std::max)(y1, b.y1);
    }
    float Overlap(const Box& b) const {
        float w = (std::min)(x1, b.x1) - (std::max)(x0, b.x0), h = (std::min)(y1, b.y1) - (std::max)(y0, b.y0);
        return w > 0 && h > 0 ? w * h : 0;
    }
};

struct Piece {
    Tile* tile;
    unsigned groups;
    Box box;           // where the menu file puts what shows of it, in menu units
    Box all;           // with what is hidden now
};

enum { kUnknown = -1, kAlone = -2, kStays = -3 };
static std::unordered_map<Tile*, int> s_group;   // of the pieces with no id of their own, once they were seen
static Tile* s_hud;
static bool s_placed;                            // some piece may be moved now

static unsigned GroupsOf(Tile* tile) {
    unsigned mask = 0;
    int id = (int)tile->GetFloat(Tile::eID);
    for (int g = 0; id > 0 && g < kGroups; ++g)
        for (int t : kInfo[g].tiles)
            if (t == id) mask |= 1u << g;
    for (NiTListItem<Tile*>* n = tile->xChildren.m_pkHead; n; n = n->m_pkNext)
        if (n->m_element) mask |= GroupsOf(n->m_element);
    return mask;
}

static bool IsPicture(Tile* tile) {
    const char* file = tile->GetType() == Tile::eImage ? tile->GetString(Tile::eFilename) : 0;
    return file && *file && tile->GetFloat(Tile::eWidth) > 0.0f && tile->GetFloat(Tile::eHeight) > 0.0f;
}

static void Collect(Tile* tile, std::vector<Piece>& out) {
    for (NiTListItem<Tile*>* n = tile->xChildren.m_pkHead; n; n = n->m_pkNext) {
        Tile* child = n->m_element;
        if (!child || child->IsReleased()) continue;
        unsigned groups = GroupsOf(child);
        // One that holds several isn't moved, they are; unless it is a picture itself, the frame around them.
        if (groups & (groups - 1) && !IsPicture(child)) Collect(child, out);
        else out.push_back(Piece{child, groups, Box(), Box()});
    }
}

// What the pictures and texts of the tile and all in it cover.
static void AddTile(Tile* tile, Box& box, bool hiddenToo) {
    if (!hiddenToo && (tile->GetFloat(Tile::eVisible) == 1.0f || tile->GetFloat(Tile::eListClip) == 2.0f)) return;
    float x, y;
    tile->GetParentOrigin(x, y);
    Box own;
    own.x0 = x + tile->GetFloat(Tile::eX);
    own.y0 = y + tile->GetFloat(Tile::eY);
    own.x1 = own.x0 + tile->GetFloat(Tile::eWidth);
    own.y1 = own.y0 + tile->GetFloat(Tile::eHeight);
    if (tile->GetFloat(Tile::eClipWindow) == 2.0f) {   // what sticks out isn't shown
        box.Add(own);
        return;
    }
    const bool text = tile->GetType() == Tile::eText;
    if ((text || IsPicture(tile)) && (hiddenToo || tile->GetFloat(Tile::eAlpha) > 0.0f)) {
        if (text) {   // x is the middle or the right end when justified
            float justify = tile->GetFloat(Tile::eJustify), w = own.x1 - own.x0;
            float shift = justify == 2.0f ? w / 2 : justify == 4.0f ? w : 0;
            own.x0 -= shift;
            own.x1 -= shift;
        }
        box.Add(own);
    }
    for (NiTListItem<Tile*>* n = tile->xChildren.m_pkHead; n; n = n->m_pkNext)
        if (n->m_element) AddTile(n->m_element, box, hiddenToo);
}

static std::string PrettyName(const char* name) {
    std::string out;
    for (const char* p = name; *p; ++p) out += *p == '_' ? ' ' : *p;
    return out;
}

void Tick(bool inMenuMode) {
    Tile* hud = (Tile*)Tile::GetMenuByClass(Interface::eHUDMainMenu);
    if (hud != s_hud) {
        s_hud = hud;
        s_group.clear();
        s_placed = false;
    }
    const bool editing = editor::Editing();
    if (!hud || !hud->GetMenu() || hud->IsMenuDeleting()) return;
    const bool wanted = !inMenuMode && (editing || placement::Any("Game."));
    if (!wanted && !s_placed) return;
    s_placed = wanted;

    std::vector<Piece> pieces;
    Collect(hud, pieces);
    if (!wanted) {
        s_group.clear();
        for (Piece& p : pieces) p.tile->SetPlacement(nullptr);
        return;
    }

    Box groupBox[kGroups];
    const float uiW = InterfaceManager::GetScreenWidth(), uiH = InterfaceManager::GetScreenHeight();
    for (Piece& p : pieces) {
        AddTile(p.tile, p.box, false);
        AddTile(p.tile, p.all, true);
        for (int g = 0; g < kGroups; ++g)
            if (p.groups & 1u << g) groupBox[g].Add(p.all);
    }
    const float pxW = (float)Renderer::GetScreenWidth(), pxH = (float)Renderer::GetScreenHeight();
    const float unitX = pxW / uiW, unitY = pxH / uiH;
    for (Piece& p : pieces) {
        int group = p.groups & (p.groups - 1) ? kAlone : kUnknown;
        for (int g = 0; g < kGroups && group == kUnknown; ++g)
            if (p.groups & 1u << g) group = g;
        if (group == kUnknown) {
            auto it = s_group.find(p.tile);
            if (it != s_group.end()) group = it->second;
            else if (!p.all.Empty()) {   // a frame, a glow, a text: goes with what it is drawn on
                float best = 0;
                if ((p.all.x1 - p.all.x0) > uiW * 0.7f && (p.all.y1 - p.all.y0) > uiH * 0.7f) group = kStays;   // a full-screen effect
                else {
                    group = kAlone;
                    for (int g = 0; g < kGroups; ++g) {
                        float area = p.all.Overlap(groupBox[g]);
                        if (area > best) {
                            best = area;
                            group = g;
                        }
                    }
                }
                s_group[p.tile] = group;
            }
        }
        if (group == kUnknown || group == kStays) {
            p.tile->SetPlacement(nullptr);
            continue;
        }
        const char* name = p.tile->GetName();
        if (group == kAlone && (!name || !*name)) continue;
        std::string id = group >= 0 ? kInfo[group].id : std::string("Game.") + name;
        const Placement* place = placement::Find(id);
        Transform t;
        if (place) {
            t = placement::ToPixels(*place, pxW, pxH);
            Tile::Placement to = {t.scale, t.x / unitX, t.y / unitY};
            if (place->hidden && !editing) to.fX = to.fY = -100000.0f;   // off the screen
            p.tile->SetPlacement(place->Same() ? nullptr : &to);
        } else
            p.tile->SetPlacement(nullptr);
        if (editing && !p.box.Empty())
            editor::AddPiece(id, group >= 0 ? kInfo[group].label : PrettyName(name), p.box.x0 * unitX * t.scale + t.x,
                             p.box.y0 * unitY * t.scale + t.y, p.box.x1 * unitX * t.scale + t.x, p.box.y1 * unitY * t.scale + t.y);
    }
}

}} // namespace hfw::gamehud
