// Distant grass, built in from GrassLOD 1.0.1 (its author's own mod). The map reading, cell streaming and card
// building are GrassLOD's (glod_*.cpp), as are its shaders; this file reads the game's state from the engine instead
// of from memory addresses, draws through the engine's device at the end of the world pass instead of hooking
// Direct3D 9, and puts back every device state it changes.

#include "GrassLOD/GrassLod.h"

#include "GrassLOD/glod_core.h"
#include "GrassLOD/glod_field.h"
#include "GrassLOD/glod_grass.h"
#include "GrassLOD/glod_shaders.h"

#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Interface/Interface.h"
#include "RHI/RHI.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWorldSpace.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/HUDFramework/Game.h"
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

extern SettingT<INISettingCollection> fGrassEndDistance;
extern SettingT<INISettingCollection> fGrassStartFadeDistance;
extern SettingT<INISettingCollection> fGrassWindMagnitudeMax;

static SettingT<INISettingCollection> bGrassLOD("bGrassLOD:Grass", true);

namespace grasslod
{
using namespace glod;

static const char* const kPluginDir = "Data\\OBSE\\Plugins\\";

// ------------------------------------------------------------------ log

static FILE* s_pLog;
static void Log(const char* apFormat, ...)
{
    if (!s_pLog)
        s_pLog = fopen((std::string(kPluginDir) + "GrassLOD.log").c_str(), "w");
    if (!s_pLog)
        return;
    va_list ap;
    va_start(ap, apFormat);
    vfprintf(s_pLog, apFormat, ap);
    va_end(ap);
    fputc('\n', s_pLog);
    fflush(s_pLog);
}

// ------------------------------------------------------------------ settings (GrassLOD.ini, as in the mod)

struct Settings
{
    bool grass = true;
    FieldSettings field;
    int uploadsPerFrame = 4;
    CardParams card;
    bool typeHeights = true;
    float brightness = 0.9f, sunWeight = 1.0f, uprightNormal = 0.25f;
    float bottomBrightness = 0.85f, topBrightness = 1.05f, translucency = 0.25f;
    float nearStart = 0, fadeLength = 1500.f, fadeOffset = 0.f, farFadeLength = 3000.f;
    int alphaRef = 110;
    bool fog = true;
    float fogScale = 1.0f, windStrength = 8.f, windSpeed = 0.3f;
};
static Settings s_cfg;

static void LoadConfig()
{
    Ini ini;
    if (!ini.Load(std::string(kPluginDir) + "GrassLOD.ini"))
        Log("No GrassLOD.ini found, using defaults");
    Settings c;
    c.grass = ini.GetInt("Grass", "bEnabled", 1) != 0;
    c.field.maxDistanceCells = (std::max)(2, (std::min)(32, ini.GetInt("Grass", "iMaxDistanceCells", 8)));
    c.field.coarseFrom = (std::max)(1, ini.GetInt("Grass", "iCoarseFromCells", 5));
    c.field.veryCoarseFrom = (std::max)(c.field.coarseFrom + 1, ini.GetInt("Grass", "iVeryCoarseFromCells", 10));
    c.uploadsPerFrame = (std::max)(1, (std::min)(64, ini.GetInt("Grass", "iCellsBuiltPerFrame", 4)));
    c.card.densityScale = (std::max)(0.05f, ini.GetFloat("Grass", "fDensity", 1.9f));
    c.card.cardWidth = (std::max)(10.f, ini.GetFloat("Grass", "fCardWidth", 180.f));
    c.card.cardHeight = (std::max)(5.f, ini.GetFloat("Grass", "fCardHeight", 60.f));
    c.typeHeights = ini.GetInt("Grass", "bTypeHeights", 1) != 0;
    c.card.useTypeColors = ini.GetInt("Grass", "bTextureColors", 1) != 0;
    c.card.typeColorGain = ini.GetFloat("Grass", "fTextureColorGain", 1.0f);
    c.card.landTint = ini.GetFloat("Grass", "fLandscapeTint", 0.5f);
    c.card.flowerTone = ini.GetFloat("Grass", "fFlowerTone", 0.6f);
    c.card.baseColor = 0xFF000000u | (uint32_t(ini.GetInt("Grass", "iColorR", 110) & 255) << 16) |
                       (uint32_t(ini.GetInt("Grass", "iColorG", 140) & 255) << 8) |
                       uint32_t(ini.GetInt("Grass", "iColorB", 60) & 255);
    c.brightness = ini.GetFloat("Grass", "fBrightness", 0.9f);
    c.sunWeight = ini.GetFloat("Grass", "fSunWeight", 1.0f);
    c.uprightNormal = ini.GetInt("Grass", "bSlopeLighting", 1) ? ini.GetFloat("Grass", "fNormalUpBlend", 0.25f) : 1.f;
    c.bottomBrightness = ini.GetFloat("Grass", "fBottomBrightness", 0.85f);
    c.topBrightness = ini.GetFloat("Grass", "fTopBrightness", 1.05f);
    // sunlight through the blades when looking towards the sun; without it backlit grass is darker than the ground
    c.translucency = (std::max)(0.f, (std::min)(2.f, ini.GetFloat("Grass", "fTranslucency", 0.25f)));
    c.nearStart = ini.GetFloat("Grass", "fStartDistance", 0.f);
    c.fadeLength = (std::max)(100.f, ini.GetFloat("Grass", "fFadeLength", 1500.f));
    c.fadeOffset = ini.GetFloat("Grass", "fFadeOffset", 0.f);
    c.farFadeLength = (std::max)(100.f, ini.GetFloat("Grass", "fFarFadeLength", 3000.f));
    c.alphaRef = (std::max)(1, (std::min)(254, ini.GetInt("Grass", "iAlphaRef", 110)));
    c.fog = ini.GetInt("Grass", "bFog", 1) != 0;
    c.fogScale = (std::max)(0.1f, ini.GetFloat("Grass", "fFogScale", 1.0f));
    c.windStrength = (std::max)(0.f, (std::min)(60.f, ini.GetFloat("Grass", "fWindStrength", 8.f)));
    c.windSpeed = (std::max)(0.f, (std::min)(5.f, ini.GetFloat("Grass", "fWindSpeed", 0.3f)));
    s_cfg = c;
    Log("Settings: distance %d cells (coarser from %d and %d), density %.2f, card %.0fx%.0f, brightness %.2f, fog %d, "
        "wind %.0f",
        c.field.maxDistanceCells, c.field.coarseFrom, c.field.veryCoarseFrom, c.card.densityScale, c.card.cardWidth,
        c.card.cardHeight, c.brightness, (int)c.fog, c.windStrength);
}

// ------------------------------------------------------------------ the next frame, read on main

struct Frame
{
    bool draw = false;
    uint32_t world = 0;
    float player[3] = {0, 0, 0};
    float nearStart = 0, nearEnd = 0;
    float ambient[3] = {0.5f, 0.5f, 0.5f}, sun[3] = {0, 0, 0}, toSun[3] = {0, 0, 1}, sunUp = 0;
    bool hasSun = false;
    float sunPos[3] = {0, 0, 0};
    bool fog = false;
    float fogStart = 0, fogEnd = 1, fogColor[3] = {0, 0, 0};
    float wind = 0, time = 0;
    bool reload = false;
};
static Frame s_frame;
static bool s_on = true;     // Shift+F9
static bool s_loaded;
static bool s_reloadAsked;

static double Seconds()
{
    using namespace std::chrono;
    static const steady_clock::time_point s_start = steady_clock::now();
    return duration<double>(steady_clock::now() - s_start).count();
}

static void NearFade(float& start, float& end)
{
    if (s_cfg.nearStart > 0)
    {
        start = s_cfg.nearStart;
        end = s_cfg.nearStart + s_cfg.fadeLength;
    }
    else
    {
        end = fGrassEndDistance.uValue.f;
        if (!(end >= 100.f && end <= 1e6f))
            end = 8000.f;
        start = fGrassStartFadeDistance.uValue.f;
        if (!(start >= 100.f && start <= 1e6f))
            start = end - 1000.f;
        if (start > end - 200.f)
            start = (std::max)(500.f, end - 1000.f);
    }
    start = (std::max)(500.f, start + s_cfg.fadeOffset);
    end = (std::max)(start + 100.f, end + s_cfg.fadeOffset);
}

static void SkyLight(Frame& f)
{
    Sky* sky = Sky::GetInstance();
    Sun* sun = sky ? sky->GetSun() : nullptr;
    NiDirectionalLight* light = sun ? sun->GetSunLight() : nullptr;
    if (!light)
    {
        for (int i = 0; i < 3; ++i)
            f.ambient[i] = 0.6f, f.sun[i] = 0;
        return;
    }
    const NiColor& a = light->GetAmbientColor();
    const NiColor& d = light->GetDiffuseColor();
    f.ambient[0] = a.r, f.ambient[1] = a.g, f.ambient[2] = a.b;
    f.sun[0] = d.r, f.sun[1] = d.g, f.sun[2] = d.b;
    // The sun sits in the sky dome around the camera: (sun - camera) is its direction, worked out in Draw.
    NiAVObject* node = (NiAVObject*)sun->GetSunBaseNode();
    f.hasSun = node != nullptr;
    if (node)
    {
        const NiPoint3& p = node->GetWorldTranslate();
        f.sunPos[0] = p.x, f.sunPos[1] = p.y, f.sunPos[2] = p.z;
    }
}

// Below the horizon too; the light itself fades out there.
static void SunDirection(Frame& f, const float cam[3])
{
    float up = -2;
    if (f.hasSun)
    {
        const float v[3] = {f.sunPos[0] - cam[0], f.sunPos[1] - cam[1], f.sunPos[2] - cam[2]};
        const float len = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (len > 1.f)
        {
            for (int i = 0; i < 3; ++i)
                f.toSun[i] = v[i] / len;
            up = f.toSun[2];
        }
    }
    if (up < -1.5f)
    {
        f.toSun[0] = 0, f.toSun[1] = 0, f.toSun[2] = 1;
        up = 0;
    }
    f.sunUp = up;
    const float k = (std::max)(0.f, (std::min)(1.f, up / 0.08f));
    for (int i = 0; i < 3; ++i)
        f.sun[i] *= k;
    if (f.toSun[2] < 0.05f)
    {
        f.toSun[2] = 0.05f;
        const float l = std::sqrt(f.toSun[0] * f.toSun[0] + f.toSun[1] * f.toSun[1] + f.toSun[2] * f.toSun[2]);
        for (int i = 0; i < 3; ++i)
            f.toSun[i] /= l;
    }
}

static bool SkyFog(float rgb[3], float& start, float& end)
{
    Sky* sky = Sky::GetInstance();
    Atmosphere* atmosphere = sky ? sky->GetAtmosphere() : nullptr;
    BSFogProperty* fog = atmosphere ? atmosphere->GetFog() : nullptr;
    if (!fog)
        return false;
    const NiColor& c = fog->GetFogColor();
    rgb[0] = (std::max)(0.f, (std::min)(1.f, c.r));
    rgb[1] = (std::max)(0.f, (std::min)(1.f, c.g));
    rgb[2] = (std::max)(0.f, (std::min)(1.f, c.b));
    start = fog->Start;
    end = fog->End;
    return end > start && end > 0 && end < 1e7f;
}

#ifdef VIBLIVION_OBSE
static bool KeyDown(int key) { return hfw::game::IsKeyDown((uint16_t)key); }
#endif

void Prepare()
{
    s_frame.draw = false;
    if (!s_loaded)
    {
        s_loaded = true;
        Log("GrassLOD 1.0.1, built into idk64");
        LoadConfig();
    }
#ifdef VIBLIVION_OBSE
    static bool s_wasF9, s_wasF5;
    const bool shift = KeyDown(0x2A) || KeyDown(0x36), f9 = shift && KeyDown(0x43), f5 = shift && KeyDown(0x3F);
    if (f9 && !s_wasF9)
    {
        s_on = !s_on;
        Interface::ShowText(s_on ? "Distant grass on" : "Distant grass off", 0, 1, -1.0f);
    }
    if (f5 && !s_wasF5)
    {
        LoadConfig();
        s_reloadAsked = true;
        Interface::ShowText("Distant grass: settings and grass map reloaded", 0, 1, -1.0f);
    }
    s_wasF9 = f9, s_wasF5 = f5;
#endif
    if (!bGrassLOD.uValue.b || !s_on || !s_cfg.grass || !pPlayer || Interface::GetMenuMode())
        return;
    TESObjectCELL* cell = pPlayer->GetParentCell();
    TESWorldSpace* world = cell ? cell->GetWorldSpace() : nullptr;
    if (!world || cell->GetInterior())
        return;   // interiors have no distant grass

    Frame f;
    f.world = world->GetFormID();
    const NiPoint3& pos = pPlayer->GetLocationOnReference();
    f.player[0] = pos.x, f.player[1] = pos.y, f.player[2] = pos.z;
    NearFade(f.nearStart, f.nearEnd);
    SkyLight(f);
    for (int i = 0; i < 3; ++i)
    {
        f.ambient[i] *= s_cfg.brightness;
        f.sun[i] *= s_cfg.brightness * s_cfg.sunWeight;
    }
    float fs = 0, fe = 0;
    if (s_cfg.fog && SkyFog(f.fogColor, fs, fe))
    {
        f.fog = true;
        f.fogStart = fs * s_cfg.fogScale;
        f.fogEnd = (std::max)(f.fogStart + 1.f, fe * s_cfg.fogScale);
    }
    float windMax = fGrassWindMagnitudeMax.uValue.f;
    if (!(windMax >= 0.f && windMax <= 10000.f))
        windMax = 125.f;
    f.wind = s_cfg.windStrength * (std::min)(4.f, windMax / 125.f);
    // The sway repeats every 1/speed seconds: one wrapped cycle is seamless and keeps the float precise.
    f.time = s_cfg.windSpeed > 0 ? float(std::fmod(Seconds() * s_cfg.windSpeed, 1.0) / s_cfg.windSpeed) : 0.f;
    f.reload = s_reloadAsked;
    s_reloadAsked = false;
    f.draw = true;
    s_frame = f;
}

// ------------------------------------------------------------------ drawing through the engine's device

static const int kMaxCardsPerCell = 1024;

class Renderer : public GpuCells
{
public:
    bool Init(rhi::Device* d, std::string& err);
    bool Ready() const { return dev != nullptr; }
    void* Upload(const BuiltCell& c) override;
    void Release(void* h) override
    {
        if (h)
            static_cast<rhi::VertexBuffer*>(h)->Release();
    }
    int Draw(const float vp[4][4], const Frame& f, const float cam[3], const std::vector<DrawCell>& cells);

private:
    rhi::Device* dev = nullptr;
    rhi::VertexShader* vs = nullptr;
    rhi::PixelShader* ps = nullptr;
    rhi::VertexDeclaration* decl = nullptr;
    rhi::Texture* tex = nullptr;
    rhi::IndexBuffer* ib = nullptr;
};

bool Renderer::Init(rhi::Device* d, std::string& err)
{
    if (FAILED(d->CreateVertexShader(reinterpret_cast<const DWORD*>(kGrassVS), &vs)) || !vs)
    {
        err = "the vertex shader could not be made";
        return false;
    }
    if (FAILED(d->CreatePixelShader(reinterpret_cast<const DWORD*>(kGrassPS), &ps)) || !ps)
    {
        err = "the pixel shader could not be made";
        return false;
    }
    const D3DVERTEXELEMENT9 elems[] = {{0, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
                                       {0, 16, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
                                       {0, 20, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
                                       {0, 24, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
                                       D3DDECL_END()};
    if (FAILED(d->CreateVertexDeclaration(elems, &decl)) || !decl)
    {
        err = "the vertex layout could not be made";
        return false;
    }
    GrassTexture t;
    MakeGrassTexture(128, 64, 1234, t);
    if (FAILED(d->CreateTexture(UINT(t.width), UINT(t.height), UINT(t.levels.size()), 0, D3DFMT_A8R8G8B8,
                                D3DPOOL_MANAGED, &tex, nullptr)) ||
        !tex)
    {
        err = "the blade texture could not be made";
        return false;
    }
    int w = t.width, h = t.height;
    for (size_t l = 0; l < t.levels.size(); ++l)
    {
        D3DLOCKED_RECT lr;
        if (SUCCEEDED(tex->LockRect(UINT(l), &lr, nullptr, 0)))
        {
            for (int y = 0; y < h; ++y)
                memcpy(static_cast<uint8_t*>(lr.pBits) + y * lr.Pitch, &t.levels[l][size_t(y) * w * 4], size_t(w) * 4);
            tex->UnlockRect(UINT(l));
        }
        w = (std::max)(1, w / 2);
        h = (std::max)(1, h / 2);
    }
    const UINT n = UINT(kMaxCardsPerCell) * 6;
    uint16_t* idx = nullptr;
    if (FAILED(d->CreateIndexBuffer(n * sizeof(uint16_t), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, &ib,
                                    nullptr)) ||
        !ib || FAILED(ib->Lock(0, 0, reinterpret_cast<void**>(&idx), 0)) || !idx)
    {
        err = "the index buffer could not be made";
        return false;
    }
    for (int q = 0; q < kMaxCardsPerCell; ++q)
    {
        const uint16_t b = uint16_t(q * 4);
        uint16_t* o = idx + q * 6;
        o[0] = b, o[1] = uint16_t(b + 1), o[2] = uint16_t(b + 2);
        o[3] = b, o[4] = uint16_t(b + 2), o[5] = uint16_t(b + 3);
    }
    ib->Unlock();
    dev = d;
    return true;
}

void* Renderer::Upload(const BuiltCell& c)
{
    if (!dev || c.cards <= 0 || c.cards > kMaxCardsPerCell)
        return nullptr;
    const UINT bytes = UINT(c.verts.size() * sizeof(GrassVertex));
    rhi::VertexBuffer* vb = nullptr;
    if (FAILED(dev->CreateVertexBuffer(bytes, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, &vb, nullptr)) || !vb)
        return nullptr;
    void* p = nullptr;
    if (FAILED(vb->Lock(0, 0, &p, 0)) || !p)
    {
        vb->Release();
        return nullptr;
    }
    memcpy(p, c.verts.data(), bytes);
    vb->Unlock();
    return vb;
}

// The states the grass sets, saved first and put back after.
static const DWORD kRenderStates[] = {D3DRS_ZENABLE,         D3DRS_ZWRITEENABLE,       D3DRS_ZFUNC,
                                      D3DRS_CULLMODE,        D3DRS_FILLMODE,           D3DRS_ALPHABLENDENABLE,
                                      D3DRS_ALPHATESTENABLE, D3DRS_ALPHAREF,           D3DRS_ALPHAFUNC,
                                      D3DRS_STENCILENABLE,   D3DRS_SCISSORTESTENABLE,  D3DRS_COLORWRITEENABLE,
                                      D3DRS_CLIPPLANEENABLE, D3DRS_SRGBWRITEENABLE,    D3DRS_FOGENABLE,
                                      D3DRS_DEPTHBIAS,       D3DRS_SLOPESCALEDEPTHBIAS};
static const DWORD kSamplerStates[] = {D3DSAMP_ADDRESSU,      D3DSAMP_ADDRESSV,   D3DSAMP_MINFILTER,
                                       D3DSAMP_MAGFILTER,     D3DSAMP_MIPFILTER,  D3DSAMP_MAXMIPLEVEL,
                                       D3DSAMP_MIPMAPLODBIAS, D3DSAMP_SRGBTEXTURE};
static const UINT kVSConstants = 14;

int Renderer::Draw(const float vp[4][4], const Frame& f, const float cam[3], const std::vector<DrawCell>& cells)
{
    if (!dev || cells.empty())
        return 0;
    rhi::Device* d = dev;
    rhi::ScopedEvent event("Distant grass");

    // Save.
    DWORD render[sizeof(kRenderStates) / sizeof(DWORD)], sampler[sizeof(kSamplerStates) / sizeof(DWORD)];
    for (size_t i = 0; i < sizeof(kRenderStates) / sizeof(DWORD); ++i)
        d->GetRenderState((D3DRENDERSTATETYPE)kRenderStates[i], &render[i]);
    for (size_t i = 0; i < sizeof(kSamplerStates) / sizeof(DWORD); ++i)
        d->GetSamplerState(0, (D3DSAMPLERSTATETYPE)kSamplerStates[i], &sampler[i]);
    rhi::VertexShader* oldVS = nullptr;
    rhi::PixelShader* oldPS = nullptr;
    rhi::VertexDeclaration* oldDecl = nullptr;
    rhi::BaseTexture* oldTex = nullptr;
    rhi::VertexBuffer* oldVB = nullptr;
    rhi::IndexBuffer* oldIB = nullptr;
    UINT oldOffset = 0, oldStride = 0;
    DWORD oldFVF = 0;
    float oldVSC[kVSConstants][4], oldPSC[4];
    d->GetVertexShader(&oldVS);
    d->GetPixelShader(&oldPS);
    d->GetVertexDeclaration(&oldDecl);
    d->GetFVF(&oldFVF);
    d->GetTexture(0, &oldTex);
    d->GetStreamSource(0, &oldVB, &oldOffset, &oldStride);
    d->GetIndices(&oldIB);
    d->GetVertexShaderConstantF(0, &oldVSC[0][0], kVSConstants);
    d->GetPixelShaderConstantF(0, oldPSC, 1);

    // Set, as GrassLOD's SetStates.
    d->SetVertexShader(vs);
    d->SetPixelShader(ps);
    d->SetVertexDeclaration(decl);
    d->SetIndices(ib);
    d->SetTexture(0, tex);
    d->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    d->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    d->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(0, D3DSAMP_MAXMIPLEVEL, 0);
    d->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, 0);
    d->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);
    d->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
    d->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    d->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    d->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    d->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    d->SetRenderState(D3DRS_ALPHAREF, DWORD((std::max)(1, (std::min)(254, s_cfg.alphaRef))));
    d->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    d->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    d->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF);
    d->SetRenderState(D3DRS_CLIPPLANEENABLE, 0);
    d->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
    d->SetRenderState(D3DRS_FOGENABLE, FALSE);   // fog is done in the shader
    d->SetRenderState(D3DRS_DEPTHBIAS, 0);
    d->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);

    // Constants: see shaders/grass.vsh.
    float c[kVSConstants][4] = {};
    for (int col = 0; col < 4; ++col)
        for (int row = 0; row < 4; ++row)
            c[col][row] = vp[row][col];
    auto set = [&](int i, float a, float b, float x, float w) { c[i][0] = a, c[i][1] = b, c[i][2] = x, c[i][3] = w; };
    const float nearLen = (std::max)(1.f, f.nearEnd - f.nearStart);
    const float farEnd = (float(s_cfg.field.maxDistanceCells) - 0.5f) * 4096.f;
    const float farLen = (std::max)(1.f, (std::min)(s_cfg.farFadeLength, farEnd * 0.5f));
    const float fogLen = (std::max)(1.f, f.fogEnd - f.fogStart);
    set(4, cam[0], cam[1], cam[2], f.time);
    set(5, f.nearStart, 1.f / nearLen, farEnd, 1.f / farLen);
    set(6, f.toSun[0], f.toSun[1], f.toSun[2], (std::max)(0.f, (std::min)(1.f, s_cfg.uprightNormal)));
    set(7, f.sun[0], f.sun[1], f.sun[2], s_cfg.bottomBrightness);
    set(8, f.ambient[0], f.ambient[1], f.ambient[2], s_cfg.topBrightness);
    set(9, f.wind * 0.8f, f.wind * 0.6f, s_cfg.windSpeed, 6.f);
    set(10, 0, 1, 2, 3);
    set(11, f.fogStart, 1.f / fogLen, f.fog ? 1.f : 0.f, 0);
    set(12, 0.000173f, 0.000127f, 0.25f, 0.5f);   // the wind's phase changes over about 6000 units
    set(13, -s_cfg.translucency, 0, 0, 0);
    d->SetVertexShaderConstantF(0, &c[0][0], kVSConstants);
    const float fogColor[4] = {f.fogColor[0], f.fogColor[1], f.fogColor[2], 1.f};
    d->SetPixelShaderConstantF(0, fogColor, 1);

    int calls = 0;
    for (const DrawCell& cell : cells)
    {
        d->SetStreamSource(0, static_cast<rhi::VertexBuffer*>(cell.handle), 0, sizeof(GrassVertex));
        d->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, UINT(cell.cards * 4), 0, UINT(cell.cards * 2));
        ++calls;
    }

    // Put back.
    for (size_t i = 0; i < sizeof(kRenderStates) / sizeof(DWORD); ++i)
        d->SetRenderState((D3DRENDERSTATETYPE)kRenderStates[i], render[i]);
    for (size_t i = 0; i < sizeof(kSamplerStates) / sizeof(DWORD); ++i)
        d->SetSamplerState(0, (D3DSAMPLERSTATETYPE)kSamplerStates[i], sampler[i]);
    d->SetVertexShaderConstantF(0, &oldVSC[0][0], kVSConstants);
    d->SetPixelShaderConstantF(0, oldPSC, 1);
    d->SetStreamSource(0, oldVB, oldOffset, oldStride);
    d->SetIndices(oldIB);
    d->SetTexture(0, oldTex);
    if (oldFVF)
        d->SetFVF(oldFVF);
    else
        d->SetVertexDeclaration(oldDecl);
    d->SetVertexShader(oldVS);
    d->SetPixelShader(oldPS);
    for (rhi::Unknown* p : std::initializer_list<rhi::Unknown*>{oldVS, oldPS, oldDecl, oldTex, oldVB, oldIB})
        if (p)
            p->Release();
    return calls;
}

// ------------------------------------------------------------------ streaming, as GrassLOD's DrawGrass

// Never destroyed: at exit the device and the builder thread are already gone.
static Renderer* s_renderer = new Renderer();
static CellBuilder* s_builder = new CellBuilder();
static GrassField* s_field = new GrassField();
static GrassMap s_map;
static uint32_t s_mapWorld = 0xFFFFFFFF, s_gen;
static bool s_failed, s_started;
static std::vector<BuildJob> s_jobs;
static std::vector<DrawCell> s_draw;

static void StartMapFor(uint32_t world)
{
    ++s_gen;
    s_field->Reset(*s_renderer, s_gen);
    s_map.Close();
    s_mapWorld = world;
    s_field->settings = s_cfg.field;
    char name[32];
    snprintf(name, sizeof name, "%08X.glod", world);
    const std::string path = std::string("Data\\GrassLOD\\") + name;
    std::string err;
    if (!s_map.Open(path, err))
    {
        Log("No grass map for worldspace %08X (%s: %s)", world, path.c_str(), err.c_str());
        return;
    }
    CardParams cp = s_cfg.card;
    cp.referenceHeight = s_cfg.typeHeights ? TypicalModelHeight(s_map.Types()) : 0.f;
    s_builder->Configure(s_gen, path, cp, s_cfg.windStrength * 1.5f + 8.f);
    Log("Grass map %s: worldspace %s, %u cells, %u grass types, typical model height %.1f", name,
        s_map.Header().editorID, s_map.Header().numCells, s_map.Header().numTypes, cp.referenceHeight);
}

void Draw(NiCamera* apCamera)
{
    Frame f = s_frame;
    if (!f.draw || s_failed || !apCamera || !rhi::g_pActiveDevice)
        return;
    const NiFrustum& fr = apCamera->GetViewFrustum();
    if (fr.m_bOrtho || fr.m_fNear <= 0 || fr.m_fFar <= fr.m_fNear || fr.m_fRight == fr.m_fLeft ||
        fr.m_fTop == fr.m_fBottom)
        return;
    if (!s_renderer->Ready())
    {
        std::string err;
        if (!s_renderer->Init(rhi::g_pActiveDevice, err))
        {
            s_failed = true;
            Log("Distant grass is off: %s", err.c_str());
            return;
        }
        Log("Renderer ready");
    }
    if (!s_started)
    {
        s_started = true;
        s_builder->Start();
    }
    if (f.world != s_mapWorld || f.reload)
        StartMapFor(f.world);
    if (!s_map.IsOpen())
        return;

    CameraIn c{};
    const NiMatrix3& rot = apCamera->GetWorldRotate();
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k)
            c.rot[r][k] = rot.GetEntry(r, k);
    const NiPoint3& pos = apCamera->GetWorldTranslate();
    c.pos[0] = pos.x, c.pos[1] = pos.y, c.pos[2] = pos.z;
    c.l = fr.m_fLeft, c.r = fr.m_fRight, c.t = fr.m_fTop, c.b = fr.m_fBottom, c.n = fr.m_fNear, c.f = fr.m_fFar;
    const Mat4 view = BuildView(c), proj = BuildProj(c), vp = Mul(view, proj);
    SunDirection(f, c.pos);

    const int pcx = int(std::floor(f.player[0] / 4096.f)), pcy = int(std::floor(f.player[1] / 4096.f));
    s_field->Update(s_map, *s_renderer, pcx, pcy, c.pos[0], c.pos[1], f.nearStart, s_jobs);
    if (!s_jobs.empty())
        s_builder->Submit(s_jobs);
    std::unique_ptr<BuildResult> res;
    for (int i = 0; i < s_cfg.uploadsPerFrame && s_builder->Pop(res); ++i)
        s_field->Accept(*s_renderer, *res);

    s_field->Collect(vp, f.fog ? f.fogEnd : 1e30f, s_draw);   // cells all in fog aren't drawn
    static bool s_first;
    const int calls = s_renderer->Draw(vp.m, f, c.pos, s_draw);
    if (!s_first && calls)
    {
        s_first = true;
        Log("First grass drawn: %d cells", calls);
    }
}

}  // namespace grasslod
