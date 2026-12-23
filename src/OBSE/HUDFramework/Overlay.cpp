#include "OBSE/obse_prefix.h"
#include "OBSE/HUDFramework/Overlay.h"

#include "OBSE/HUDFramework/Editor.h"
#include "OBSE/HUDFramework/Game.h"
#include "OBSE/HUDFramework/GameHud.h"
#include "OBSE/HUDFramework/LayoutRuntime.h"
#include "OBSE/HUDFramework/Placement.h"
#include "OBSE/HUDFramework/Skills.h"
#include "OBSE/HUDFramework/SpellBar.h"
#include "OBSE/HUDFramework/Util.h"
#include "OBSE/HUDFramework/WidgetManager.h"
#include "OBSE/Hooks_HUDFramework.h"

#include "Launcher/Fonts/Fonts.h"
#include "Oblivion/Interface/Interface.h"
#include "RHI/RHI.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/Renderer.h"

#include <algorithm>
#include <cfloat>
#include <chrono>
#include <cmath>
#include <map>
#include <unordered_map>
#include <vector>

extern bool bMenusOn;   // the console's ToggleMenus

namespace hfw { namespace overlay {

// ------------------------------------------------------------------ fonts

static std::map<int, ImFont*> s_fonts;      // by size in pixels
static std::vector<int> s_wanted;           // sizes asked for that aren't there yet
static std::vector<uint8_t> s_fontFile;
static rhi::Texture* s_fontTexture;
static std::string s_fontName;
static float s_textScale = 1;               // the piece laid out now is resized afterwards

ImFont* FontAt(float size) {
    int px = (std::max)(6, (std::min)(128, (int)std::lround(size * s_textScale)));
    auto it = s_fonts.find(px);
    if (it != s_fonts.end()) return it->second;
    if (std::find(s_wanted.begin(), s_wanted.end(), px) == s_wanted.end()) s_wanted.push_back(px);
    ImFont* best = nullptr;
    int gap = 1000;
    for (auto& kv : s_fonts)
        if (std::abs(kv.first - px) < gap) {
            gap = std::abs(kv.first - px);
            best = kv.second;
        }
    return best;
}

static void ReadFontFile() {
    s_fontName = GetConfig().fontFile;
    s_fontFile.clear();
    std::string data;
    if (!s_fontName.empty() && ReadFile(FullPath(s_fontName), data) && data.size() > 1000) {
        s_fontFile.assign(data.begin(), data.end());
        Log("Font: %s", s_fontName.c_str());
    }
}

static bool BuildFonts(rhi::Device* device) {
    static const ImWchar kRanges[] = {0x20, 0x17F, 0x2013, 0x2026, 0};
    static const ImWchar kFileRanges[] = {0x20, 0x17F, 0x400, 0x4FF, 0x2013, 0x2026, 0};
    if (s_fonts.size() + s_wanted.size() > 24) s_fonts.clear();   // sizes no longer in use after many changes
    std::vector<int> sizes = s_wanted;
    for (auto& kv : s_fonts) sizes.push_back(kv.first);
    if (sizes.empty()) sizes.push_back(20);
    s_wanted.clear();
    s_fonts.clear();

    ImFontAtlas* atlas = ImGui::GetIO().Fonts;
    atlas->Clear();
    for (int px : sizes) {
        ImFont* font = nullptr;
        if (!s_fontFile.empty()) {
            ImFontConfig cfg;
            cfg.FontDataOwnedByAtlas = false;
            font = atlas->AddFontFromMemoryTTF(s_fontFile.data(), (int)s_fontFile.size(), (float)px, &cfg, kFileRanges);
        }
        if (!font)
            font = atlas->AddFontFromMemoryCompressedTTF(BoldFont_compressed_data, BoldFont_compressed_size, (float)px,
                                                         nullptr, kRanges);
        s_fonts[px] = font;
    }
    unsigned char* pixels = nullptr;
    int w = 0, h = 0;
    atlas->GetTexDataAsRGBA32(&pixels, &w, &h);
    if (s_fontTexture) s_fontTexture->Release();
    s_fontTexture = nullptr;
    D3DLOCKED_RECT lock;
    if (!pixels || FAILED(device->CreateTexture(w, h, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &s_fontTexture, nullptr)) ||
        FAILED(s_fontTexture->LockRect(0, &lock, nullptr, 0))) {
        Log("Can't make the font texture (%dx%d)", w, h);
        return false;
    }
    for (int y = 0; y < h; ++y)   // white with alpha: red and blue need no swap
        memcpy((char*)lock.pBits + (size_t)y * lock.Pitch, pixels + (size_t)y * w * 4, (size_t)w * 4);
    s_fontTexture->UnlockRect(0);
    atlas->SetTexID((ImTextureID)(intptr_t)s_fontTexture);
    atlas->ClearTexData();
    return true;
}

// ------------------------------------------------------------------ game textures

struct Entry {
    rhi::Texture* texture = nullptr;
    DWORD nextTry = 0;
};
static std::unordered_map<std::string, Entry> s_textures;

static bool ReadGameFile(const std::string& path, std::string& out) {
    BSFile* file = FileFinder::GetBSFile(path.c_str(), NiFile::READ_ONLY, 0x2800, ARCHIVE_TYPE_ALL);   // 0x80 was fonts only
    bool read = file && (bool)*file;
    if (read) {
        out.resize(file->GetSize());
        if (!out.empty()) file->ReadBytes(&out[0], (UInt32)out.size());
    }
    delete file;
    return read && !out.empty();
}

rhi::Texture* Texture(const std::string& path) {
    if (path.empty() || !rhi::g_pActiveDevice) return nullptr;
    std::string key;
    for (char c : path) key += c == '/' ? '\\' : (char)tolower((unsigned char)c);
    if (key.compare(0, 5, "data\\") == 0) key = key.substr(5);
    Entry& e = s_textures[key];
    if (e.texture) return e.texture;
    DWORD now = GetTickCount();
    if (e.nextTry && (int)(now - e.nextTry) < 0) return nullptr;

    std::vector<std::string> candidates;
    if (key.compare(0, 9, "textures\\") == 0) candidates.push_back(key);
    candidates.push_back("textures\\menus\\icons\\" + key);
    candidates.push_back("textures\\menus\\" + key);
    candidates.push_back("textures\\" + key);
    size_t slash = key.find_last_of('\\');
    if (slash != std::string::npos)   // some mods keep effect icons directly in icons\magic
        candidates.push_back("textures\\menus\\icons\\magic\\" + key.substr(slash + 1));
    for (const std::string& c : candidates) {
        std::string data;
        if (ReadGameFile("Data\\" + c, data) &&
            SUCCEEDED(rhi::g_pActiveDevice->CreateTextureFromFileInMemory(data.data(), (UINT)data.size(), &e.texture)) &&
            e.texture)
            return e.texture;
        e.texture = nullptr;
    }
    if (!e.nextTry) Log("No texture '%s'", path.c_str());
    e.nextTry = now + 30000;   // a file won't usually appear, but look again now and then
    if (!e.nextTry) e.nextTry = 1;
    return nullptr;
}

// ------------------------------------------------------------------ widgets

static ImU32 Col(const Color& c, float alpha) {
    return IM_COL32(c.r, c.g, c.b, static_cast<int>(c.a * Clamp01(alpha) + 0.5f));
}

static void DrawText(ImDrawList* dl, float size, ImVec2 pos, const Color& color, const Color& outline,
                     bool drawOutline, float alpha, float scale, const char* text) {
    ImFont* font = FontAt(size);
    if (drawOutline) {
        float o = (std::max)(1.0f, std::floor(scale + 0.5f));
        ImU32 oc = Col(outline, alpha);
        static const float dirs[8][2] = {{-1,-1},{0,-1},{1,-1},{-1,0},{1,0},{-1,1},{0,1},{1,1}};
        for (const auto& d : dirs)
            dl->AddText(font, size, ImVec2(pos.x + d[0] * o, pos.y + d[1] * o), oc, text);
    }
    dl->AddText(font, size, pos, Col(color, alpha), text);
}

static void DrawWidget(ImDrawList* dl, const Widget& w, float sw, float sh, float scale) {
    float fx, fy;
    AnchorFactors(w.anchor, fx, fy);

    float ww = w.w * scale, hh = w.h * scale;
    float fontPx = (std::max)(6.0f, std::floor(w.fontSize * scale + 0.5f));
    if (w.type == WidgetType::Text) {
        if (w.text.empty()) return;
        ImVec2 ts = FontAt(fontPx)->CalcTextSizeA(fontPx, FLT_MAX, 0.0f, w.text.c_str());
        ww = ts.x; hh = ts.y;
    }

    float px = std::floor(fx * sw + w.x * scale - fx * ww + 0.5f);
    float py = std::floor(fy * sh + w.y * scale - fy * hh + 0.5f);
    ImVec2 mn(px, py), mx(px + ww, py + hh);
    const float a = w.alpha;

    switch (w.type) {
    case WidgetType::Rect:
        dl->AddRectFilled(mn, mx, Col(w.color, a));
        break;

    case WidgetType::Bar: {
        dl->AddRectFilled(mn, mx, Col(w.bgColor, a));
        float v = Clamp01(w.displayValue);
        if (v > 0.0f) {
            ImVec2 fmn = mn, fmx = mx;
            switch (w.direction) {
            case BarDir::LeftToRight: fmx.x = mn.x + ww * v; break;
            case BarDir::RightToLeft: fmn.x = mx.x - ww * v; break;
            case BarDir::BottomToTop: fmn.y = mx.y - hh * v; break;
            case BarDir::TopToBottom: fmx.y = mn.y + hh * v; break;
            }
            dl->AddRectFilled(fmn, fmx, Col(w.color, a));
        }
        if (w.showNumbers) {
            char buf[64];
            if (w.maximum > 0.0f) snprintf(buf, sizeof(buf), "%.0f / %.0f", w.current, w.maximum);
            else                  snprintf(buf, sizeof(buf), "%.0f%%", w.value * 100.0f);
            float size = (std::max)(8.0f, std::floor(hh * 0.85f));
            ImVec2 ts = FontAt(size)->CalcTextSizeA(size, FLT_MAX, 0.0f, buf);
            ImVec2 tp(std::floor(mn.x + (ww - ts.x) * 0.5f), std::floor(mn.y + (hh - ts.y) * 0.5f));
            DrawText(dl, size, tp, Color{255, 255, 255, 255}, Color{0, 0, 0, 255}, true, a, scale, buf);
        }
        break;
    }

    case WidgetType::Text:
        DrawText(dl, fontPx, mn, w.color, w.borderColor, w.outline, a, scale, w.text.c_str());
        return; // text uses borderColor as outline colour, no box border
    }

    if (w.borderThickness > 0.0f)
        dl->AddRect(mn, mx, Col(w.borderColor, a), 0.0f, 0, w.borderThickness * scale);
}

// ------------------------------------------------------------------ moved pieces

// Lays a piece out where it was made, then takes it to where the player put it.
template <class F>
static void Placed(ImDrawList* dl, const std::string& id, const std::string& label, float sw, float sh, F&& layOut) {
    const Placement* place = placement::Find(id);
    const bool editing = editor::Editing(), hidden = place && place->hidden;
    if (hidden && !editing) return;
    const Transform t = place ? placement::ToPixels(*place, sw, sh) : Transform();
    const int first = dl->VtxBuffer.Size;
    s_textScale = t.scale;
    layOut();
    s_textScale = 1;
    ImVec2 mn(FLT_MAX, FLT_MAX), mx(-FLT_MAX, -FLT_MAX);
    for (int i = first; i < dl->VtxBuffer.Size; ++i) {
        ImDrawVert& v = dl->VtxBuffer[i];
        v.pos = ImVec2(v.pos.x * t.scale + t.x, v.pos.y * t.scale + t.y);
        if (hidden) v.col = (v.col & ~IM_COL32_A_MASK) | (v.col >> IM_COL32_A_SHIFT) * 2 / 5 << IM_COL32_A_SHIFT;
        mn = ImVec2((std::min)(mn.x, v.pos.x), (std::min)(mn.y, v.pos.y));
        mx = ImVec2((std::max)(mx.x, v.pos.x), (std::max)(mx.y, v.pos.y));
    }
    if (editing) editor::AddPiece(id, label, mn.x, mn.y, mx.x, mx.y);
}

// A mod's widgets move together, those of HUDFramework_Layout.ini one by one.
static void PlacedWidget(ImDrawList* dl, const Widget& w, float sw, float sh, float scale) {
    std::string id = w.id, label;
    if (id.compare(0, 7, "Layout.") == 0) label = id.substr(7);
    else {
        label = id.substr(0, id.find('.'));
        id = "Widget." + label;
    }
    Placed(dl, id, label, sw, sh, [&] { DrawWidget(dl, w, sw, sh, scale); });
}

// ------------------------------------------------------------------ from main to the render thread

// What HUDPrepare made for the next frame. Main writes it while the render thread is idle, so it needs no lock.
struct Vertex {
    float x, y, z, rhw;
    DWORD color;
    float u, v;
};
struct Command {
    rhi::Texture* texture;
    UINT firstVertex, vertices, firstIndex, triangles;
    RECT clip;
};
static std::vector<Vertex> s_vertices;
static std::vector<UInt32> s_indices;
static std::vector<Command> s_commands;
static bool s_fresh;    // not drawn yet: menus also draw frames of their own (loading screens), which get nothing old

static void Keep(const ImDrawData* data) {
    for (int n = 0; n < data->CmdListsCount; ++n) {
        const ImDrawList* list = data->CmdLists[n];
        for (const ImDrawCmd& cmd : list->CmdBuffer) {
            if (cmd.UserCallback || cmd.ElemCount < 3) continue;
            RECT clip = {(LONG)(std::max)(0.0f, cmd.ClipRect.x), (LONG)(std::max)(0.0f, cmd.ClipRect.y),
                         (LONG)(std::min)(data->DisplaySize.x, cmd.ClipRect.z),
                         (LONG)(std::min)(data->DisplaySize.y, cmd.ClipRect.w)};
            if (clip.right <= clip.left || clip.bottom <= clip.top) continue;
            const ImDrawIdx* idx = list->IdxBuffer.Data + cmd.IdxOffset;
            UInt32 low = ~0u, high = 0;
            for (unsigned i = 0; i < cmd.ElemCount; ++i) {
                low = (std::min)(low, (UInt32)idx[i]);
                high = (std::max)(high, (UInt32)idx[i]);
            }
            Command c = {(rhi::Texture*)(intptr_t)cmd.GetTexID(), (UINT)s_vertices.size(), high - low + 1,
                         (UINT)s_indices.size(), cmd.ElemCount / 3, clip};
            for (unsigned i = 0; i < cmd.ElemCount; ++i) s_indices.push_back(idx[i] - low);
            for (UInt32 i = low; i <= high; ++i) {
                const ImDrawVert& v = list->VtxBuffer[(int)(cmd.VtxOffset + i)];
                // Pre-transformed vertices have pixel centres on whole numbers, ImGui has them half a pixel on.
                Vertex o = {v.pos.x - 0.5f, v.pos.y - 0.5f, 0.0f, 1.0f,
                            (v.col & 0xFF00FF00u) | (v.col & 0xFF) << 16 | (v.col >> 16 & 0xFF), v.uv.x, v.uv.y};
                s_vertices.push_back(o);
            }
            s_commands.push_back(c);
        }
    }
}

static void Prepare() {
    s_vertices.clear();
    s_indices.clear();
    s_commands.clear();
    s_fresh = false;
    ReloadConfigIfChanged();
    const Config& cfg = GetConfig();
    rhi::Device* device = rhi::g_pActiveDevice;
    if (!cfg.enabled || !device) {
        spellbar::Stop();
        editor::Close();
        gamehud::Tick(true);
        return;
    }

    // Widgets last for one play session.
    static bool s_mainMenu = true;
    bool mainMenu = Interface::IsMenuIDVisible(Interface::eMainMenu, 0);
    if (mainMenu && !s_mainMenu) OnGameReset();
    s_mainMenu = mainMenu;

    static std::chrono::steady_clock::time_point s_last;
    auto now = std::chrono::steady_clock::now();
    float dt = std::chrono::duration<float>(now - s_last).count();
    s_last = now;

    const bool menuMode = Interface::GetMenuMode() || Interface::GetLoadingMenuVisible();
    editor::Tick(!menuMode && !mainMenu && bMenusOn && game::HasPlayer());
    gamehud::Tick(menuMode);
    layoutrt::Tick(menuMode);
    spellbar::Tick(menuMode);
    skills::Tick(menuMode);

    WidgetManager& wm = WidgetManager::Get();
    wm.Update(dt);
    const bool visible = wm.IsGlobalVisible(), bar = visible && spellbar::WantsDraw(menuMode), editing = editor::Editing();
    const bool levelUp = visible && skills::WantsLevelUp(menuMode), progress = visible && skills::WantsProgress(menuMode);
    if ((!editing && !bar && !levelUp && !progress && !(visible && wm.Count())) || !bMenusOn || mainMenu ||
        Interface::GetLoadingMenuVisible())
        return;

    if (!ImGui::GetCurrentContext()) {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.LogFilename = nullptr;
        io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    }
    if (s_fonts.empty() || s_fontName != cfg.fontFile) {
        ReadFontFile();
        if (s_wanted.empty() && s_fonts.empty()) s_wanted.push_back(20);
        if (!BuildFonts(device)) return;
    } else if (!s_wanted.empty() && !BuildFonts(device))
        return;

    ImGuiIO& io = ImGui::GetIO();
    const float sw = (float)Renderer::GetScreenWidth(), sh = (float)Renderer::GetScreenHeight();
    if (sw < 1 || sh < 1) return;
    io.DisplaySize = ImVec2(sw, sh);
    io.DeltaTime = dt > 0.0f && dt < 1.0f ? dt : 1.0f / 60.0f;
    editor::FeedMouse(sw, sh);
    ImGui::NewFrame();
    const float scale = sh / cfg.referenceHeight * cfg.uiScale;
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    dl->PushClipRect(ImVec2(-1e6f, -1e6f), ImVec2(1e6f, 1e6f));   // text off the screen may be moved onto it
    wm.ForEachDrawable(menuMode, [&](const Widget& w) { PlacedWidget(dl, w, sw, sh, scale); });
    if (bar) Placed(dl, "SpellBar", "Spell bar", sw, sh, [&] { spellbar::Draw(dl, sw, sh, scale); });
    if (progress) Placed(dl, "SkillProgress", "Skill progress", sw, sh, [&] { skills::DrawProgress(dl, sw, sh, scale); });
    if (levelUp) Placed(dl, "SkillLevelUp", "Skill increased", sw, sh, [&] { skills::DrawLevelUp(dl, sw, sh, scale); });
    dl->PopClipRect();
    editor::Draw(dl, sw, sh);
    ImGui::Render();
    Keep(ImGui::GetDrawData());
    s_fresh = true;
}

// ------------------------------------------------------------------ drawing

struct State { DWORD type, value; };

static const State kRenderStates[] = {
    {D3DRS_ZENABLE, FALSE}, {D3DRS_ZWRITEENABLE, FALSE}, {D3DRS_FILLMODE, D3DFILL_SOLID},
    {D3DRS_SHADEMODE, D3DSHADE_GOURAUD}, {D3DRS_ALPHATESTENABLE, FALSE}, {D3DRS_ALPHABLENDENABLE, TRUE},
    {D3DRS_SEPARATEALPHABLENDENABLE, FALSE}, {D3DRS_BLENDOP, D3DBLENDOP_ADD}, {D3DRS_SRCBLEND, D3DBLEND_SRCALPHA},
    {D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA}, {D3DRS_CULLMODE, D3DCULL_NONE}, {D3DRS_LIGHTING, FALSE},
    {D3DRS_SPECULARENABLE, FALSE}, {D3DRS_FOGENABLE, FALSE}, {D3DRS_STENCILENABLE, FALSE}, {D3DRS_CLIPPING, TRUE},
    {D3DRS_CLIPPLANEENABLE, 0}, {D3DRS_SCISSORTESTENABLE, TRUE}, {D3DRS_SRGBWRITEENABLE, FALSE},
    {D3DRS_COLORWRITEENABLE, 0xF},
};
static const State kStageStates[] = {
    {D3DTSS_COLOROP, D3DTOP_MODULATE}, {D3DTSS_COLORARG1, D3DTA_TEXTURE}, {D3DTSS_COLORARG2, D3DTA_DIFFUSE},
    {D3DTSS_ALPHAOP, D3DTOP_MODULATE}, {D3DTSS_ALPHAARG1, D3DTA_TEXTURE}, {D3DTSS_ALPHAARG2, D3DTA_DIFFUSE},
    {D3DTSS_TEXCOORDINDEX, 0}, {D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE},
};
static const State kSecondStageStates[] = {{D3DTSS_COLOROP, D3DTOP_DISABLE}, {D3DTSS_ALPHAOP, D3DTOP_DISABLE}};
static const State kSamplerStates[] = {
    {D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP}, {D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP}, {D3DSAMP_MINFILTER, D3DTEXF_LINEAR},
    {D3DSAMP_MAGFILTER, D3DTEXF_LINEAR}, {D3DSAMP_MIPFILTER, D3DTEXF_LINEAR}, {D3DSAMP_MIPMAPLODBIAS, 0},
    {D3DSAMP_MAXMIPLEVEL, 0}, {D3DSAMP_SRGBTEXTURE, FALSE},
};

// Sets a table of states and puts the old ones back at the end: Gamebryo keeps track of the device's state and would not
// notice the change.
template <size_t N, class Get, class Set>
struct Swapped {
    const State (&states)[N];
    DWORD old[N];
    Set set;
    Swapped(const State (&s)[N], Get get, Set st) : states(s), set(st) {
        for (size_t i = 0; i < N; ++i) {
            old[i] = 0;
            get(states[i].type, &old[i]);
            set(states[i].type, states[i].value);
        }
    }
    ~Swapped() {
        for (size_t i = 0; i < N; ++i) set(states[i].type, old[i]);
    }
    Swapped(const Swapped&) = delete;
};
template <size_t N, class Get, class Set>
static Swapped<N, Get, Set> Swap(const State (&states)[N], Get get, Set set) { return {states, get, set}; }

static void Draw() {
    rhi::Device* d = rhi::g_pActiveDevice;
    if (!s_fresh || !d) return;
    s_fresh = false;
    rhi::ScopedEvent event("HUD Framework");

    rhi::VertexShader* vs = nullptr;
    rhi::PixelShader* ps = nullptr;
    rhi::VertexDeclaration* decl = nullptr;
    rhi::BaseTexture* texture = nullptr;
    DWORD fvf = 0;
    D3DVIEWPORT9 viewport;
    d->GetVertexShader(&vs);
    d->GetPixelShader(&ps);
    d->GetVertexDeclaration(&decl);
    d->GetFVF(&fvf);
    d->GetTexture(0, &texture);
    d->GetViewport(&viewport);
    {
        auto&& render = Swap(kRenderStates, [=](DWORD t, DWORD* v) { d->GetRenderState((D3DRENDERSTATETYPE)t, v); },
                             [=](DWORD t, DWORD v) { d->SetRenderState((D3DRENDERSTATETYPE)t, v); });
        auto&& stage = Swap(kStageStates,
                            [=](DWORD t, DWORD* v) { d->GetTextureStageState(0, (D3DTEXTURESTAGESTATETYPE)t, v); },
                            [=](DWORD t, DWORD v) { d->SetTextureStageState(0, (D3DTEXTURESTAGESTATETYPE)t, v); });
        auto&& second = Swap(kSecondStageStates,
                             [=](DWORD t, DWORD* v) { d->GetTextureStageState(1, (D3DTEXTURESTAGESTATETYPE)t, v); },
                             [=](DWORD t, DWORD v) { d->SetTextureStageState(1, (D3DTEXTURESTAGESTATETYPE)t, v); });
        auto&& sampler = Swap(kSamplerStates,
                              [=](DWORD t, DWORD* v) { d->GetSamplerState(0, (D3DSAMPLERSTATETYPE)t, v); },
                              [=](DWORD t, DWORD v) { d->SetSamplerState(0, (D3DSAMPLERSTATETYPE)t, v); });
        (void)render, (void)stage, (void)second, (void)sampler;

        D3DVIEWPORT9 whole = {0, 0, (DWORD)Renderer::GetScreenWidth(), (DWORD)Renderer::GetScreenHeight(), 0.0f, 1.0f};
        d->SetViewport(&whole);
        d->SetVertexShader(nullptr);
        d->SetPixelShader(nullptr);
        d->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        for (const Command& c : s_commands) {
            d->SetTexture(0, c.texture);
            d->SetScissorRect(&c.clip);
            d->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, c.vertices, c.triangles, &s_indices[c.firstIndex],
                                      D3DFMT_INDEX32, &s_vertices[c.firstVertex], sizeof(Vertex));
        }
    }
    d->SetViewport(&viewport);
    d->SetTexture(0, texture);
    if (fvf) d->SetFVF(fvf);
    else d->SetVertexDeclaration(decl);
    d->SetVertexShader(vs);
    d->SetPixelShader(ps);
    if (texture) texture->Release();
    if (decl) decl->Release();
    if (vs) vs->Release();
    if (ps) ps->Release();
}

}} // namespace hfw::overlay

void OBSEHooks::HUDPrepare() { hfw::overlay::Prepare(); }
void OBSEHooks::HUDDraw() { hfw::overlay::Draw(); }
