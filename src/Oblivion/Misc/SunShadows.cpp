#include "Oblivion/Misc/SunShadows.h"

#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeLeafShaderProperty.h"
#include "BSShader/LandFuseShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/WorldSnap.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/TES.h"
#include <chrono>
#include <math.h>
#include <stdio.h>
#include <vector>

SettingT<INISettingCollection> bSunShadows("bSunShadows:Display", true);
SettingT<INISettingCollection> fSunShadowStrength("fSunShadowStrength:Display", 0.55f);
SettingT<INISettingCollection> fSunShadowDistance("fSunShadowDistance:Display", 4000.0f);
SettingT<INISettingCollection> iSunShadowResolution("iSunShadowResolution:Display", 4096);
// smaller things are left to the contact shadows: each caster is a draw
SettingT<INISettingCollection> fSunShadowMinSize("fSunShadowMinSize:Display", 40.0f);
// the map is drawn every this many frames (the world doesn't move much in between); 1 is every frame
SettingT<INISettingCollection> iSunShadowInterval("iSunShadowInterval:Display", 2);
// casters further than this from the camera are left out: distant buildings are crude stand-ins whose shadows stretch
// across the land at sunset
SettingT<INISettingCollection> fSunShadowReach("fSunShadowReach:Display", 12000.0f);

void RtHoldUntilMainWaits(NiRefObject* apObject);   // Main.cpp
extern D3DXMATRIX g_akShaderSlotMatrices[4];          // SpeedTreeBranchShader.cpp: the trees' wind

namespace
{
const float kDepthHalf = 30000.0f;   // the box reaches this far towards and away from the sun

struct Frame
{
    bool bOn = false;
    float fRadius = 4000.0f;
    float afX[3], afY[3], afF[3];   // light space axes: across, up the map, along the light
    float afCenter[3];
    float fStrength = 0.0f;
};
Frame s_kFrame;
// the sky and the sun's disc: they sit between the camera and the sun, and shaded a disc that followed it around
NiAVObject* s_pSkip = 0;
NiAVObject* s_pSkipSun = 0;
float s_afCam[3];
struct Caster
{
    NiGeometry* pGeom;
    NiTexture* pAlphaTex;   // cut out by this texture's alpha (leaves, fences), or 0: solid
    float fAlphaRef;
    SpeedTreeLeafShaderProperty* pLeaf;   // tree leaves: drawn with the game's own leaf vertex shader
};
std::vector<Caster> s_kCasters;   // held by RtHoldUntilMainWaits until main's next wait, after this frame
bool s_bRedraw = false;    // this frame draws the map (else the last one is used)
bool s_bHaveMap = false;
float s_afL[3][4];         // world -> light clip space of the map as drawn
float s_afLastF[3] = {0, 0, 0};
UInt32 s_uiFrame = 0;

rhi::VertexShader* s_pVS = 0;
rhi::PixelShader* s_pPS = 0;
rhi::VertexShader* s_pVSAlpha = 0;
rhi::PixelShader* s_pPSAlpha = 0;
rhi::PixelShader* s_pPSLeaf = 0;   // the cut-out pixel shader with the coordinates in t0, as the leaf shader puts them
rhi::Texture* s_pMap = 0;
rhi::Surface* s_pMapSurface = 0;
rhi::Surface* s_pDepth = 0;
UInt32 s_uiSize = 0;
bool s_bFailed = false;

float Dot(const float* a, const float* b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

void Release() { s_kCasters.clear(); }

void Walk(NiAVObject* apObject)
{
    if (!apObject || apObject->GetAppCulled() || apObject == s_pSkip || apObject == s_pSkipSun)
        return;
    const Frame& f = s_kFrame;
    const NiBound& kBound = apObject->GetWorldBound();
    const float fR = kBound.GetRadius();
    if (fR > 20000.0f && !apObject->IsNode())
        return;   // the sky and the like
    // anything holding the camera: a dome or billboard around it can't cast a sensible shadow from the sun
    {
        const NiPoint3& c0 = kBound.GetCenter();
        const float dx = c0.x - s_afCam[0], dy = c0.y - s_afCam[1], dz = c0.z - s_afCam[2];
        if (!apObject->IsNode() && dx * dx + dy * dy + dz * dz < fR * fR * 0.25f && fR > 2000.0f)
            return;
    }
    const NiPoint3& c = kBound.GetCenter();
    const float d[3] = {c.x - f.afCenter[0], c.y - f.afCenter[1], c.z - f.afCenter[2]};
    if (fR < 1e6f && (fabsf(Dot(d, f.afX)) > f.fRadius + fR || fabsf(Dot(d, f.afY)) > f.fRadius + fR ||
                      fabsf(Dot(d, f.afF)) > kDepthHalf + fR))
        return;
    if (NiNode* pNode = apObject->IsNode())
    {
        for (UInt32 i = 0; i < pNode->GetArrayCount(); ++i)
            Walk(pNode->GetAt(i));
        return;
    }
    NiTriBasedGeom* pTri = apObject->IsTriBasedGeom();
    if (!pTri)
        return;
    NiGeometry* pGeom = pTri;
    if (pGeom->GetSkinInstance() || pGeom->GetConsistency() == NiGeometryData::VOLATILE ||
        fR < fSunShadowMinSize.uValue.f)
        return;   // characters have the game's own shadows; small things the contact shadows
    {
        const float dx = c.x - s_afCam[0], dy = c.y - s_afCam[1], dz = c.z - s_afCam[2];
        const float fReach = fSunShadowReach.uValue.f + fR;
        if (dx * dx + dy * dy + dz * dz > fReach * fReach)
            return;
    }
    BSShaderProperty* pShade = (BSShaderProperty*)pGeom->GetProperty(NiProperty::SHADE);
    if (pShade && pShade->GetShaderPropertyType() == 9)
    {
        // tree leaves: cards the leaf shader turns about their cluster's centre; it is used here too, turned to the sun
        SpeedTreeLeafShaderProperty* pLeaf = (SpeedTreeLeafShaderProperty*)pShade;
        NiGeometryData* pData = pGeom->GetModelData();
        NiGeometryBufferData* pBuff = pData ? (NiGeometryBufferData*)pData->GetRendererData() : 0;
        if (!pBuff || !pBuff->GetVertexDeclaration() || !pLeaf->GetBaseTexture() || !pLeaf->GetLeafMaps() ||
            !pLeaf->GetLeafData())
            return;
        SnapGeometry(pGeom);
        RtHoldUntilMainWaits(pGeom);
        s_kCasters.push_back({pGeom, pLeaf->GetBaseTexture(), 0.5f, pLeaf});
        return;
    }
    NiAlphaProperty* pAlpha = (NiAlphaProperty*)pGeom->GetProperty(NiProperty::ALPHA);
    if (pAlpha && pAlpha->GetAlphaBlending() && !pAlpha->GetAlphaTesting())
        return;   // glass, water, smoke: see-through, no shadow
    NiTexture* pAlphaTex = 0;
    if (pAlpha && (pAlpha->GetAlphaTesting() || pAlpha->GetAlphaBlending()))
    {
        // leaves, fences, banners: cut out by the diffuse texture's alpha
        NiTexturingProperty* pTex = (NiTexturingProperty*)pGeom->GetProperty(NiProperty::TEXTURING);
        pAlphaTex = pTex ? pTex->GetBaseTexture() : 0;
        if (!pAlphaTex)
            return;
    }
    NiGeometryData* pData = pGeom->GetModelData();
    NiGeometryBufferData* pBuff = pData ? (NiGeometryBufferData*)pData->GetRendererData() : 0;
    if (!pBuff || !pBuff->GetVertexDeclaration() || !pBuff->GetStreamCount() || !pData->GetActiveVertexCount())
        return;   // not drawn yet anywhere
    SnapGeometry(pGeom);
    RtHoldUntilMainWaits(pGeom);
    float fRef = pAlpha && pAlpha->GetAlphaTesting() ? pAlpha->GetTestRef() / 255.0f : 0.5f;
    s_kCasters.push_back({pGeom, pAlphaTex, fRef < 0.1f ? 0.1f : fRef, 0});
}

// vs_2_0: oPos = c0-c3 * position, oT0.x = depth. ps_2_0: the depth.
bool MakeShaders(rhi::Device* d)
{
    using namespace LandFuseShader;
    enum : UInt32 { kRastOut = 4, kTexCrdOut = 6, kColorOutReg = 8 };
    std::vector<UInt32> v = {0xFFFE0200};
    auto op = [&](std::vector<UInt32>& c, UInt32 o, std::initializer_list<UInt32> a) {
        c.push_back(o | ((UInt32)a.size() << 24));
        c.insert(c.end(), a);
    };
    op(v, 31, {0x80000000u, Dst(kInput, 0, 15)});   // dcl_position v0
    for (UInt32 i = 0; i < 4; ++i)
        op(v, 9, {Reg(kRastOut, 0) | ((1u << i) << 16), Src(kInput, 0), Src(kConst, i)});   // dp4 oPos.?
    op(v, 9, {Dst(kTexCrdOut, 0, 1), Src(kInput, 0), Src(kConst, 2)});
    v.push_back(0x0000FFFF);
    std::vector<UInt32> p = {0xFFFF0200};
    op(p, 31, {0x80000000u, Dst(kTex, 0, 1)});   // dcl t0.x
    op(p, 1, {Dst(kColorOutReg, 0, 15), Src(kTex, 0, Rep(0))});
    p.push_back(0x0000FFFF);
    // the cut-out pair: oT1 = the texture coordinates; the pixel is dropped where alpha < c0.x
    std::vector<UInt32> va = {0xFFFE0200};
    op(va, 31, {0x80000000u, Dst(kInput, 0, 15)});   // dcl_position v0
    op(va, 31, {0x80000005u, Dst(kInput, 1, 15)});   // dcl_texcoord v1
    for (UInt32 i = 0; i < 4; ++i)
        op(va, 9, {Reg(kRastOut, 0) | ((1u << i) << 16), Src(kInput, 0), Src(kConst, i)});
    op(va, 9, {Dst(kTexCrdOut, 0, 1), Src(kInput, 0), Src(kConst, 2)});
    op(va, 1, {Dst(kTexCrdOut, 1, 3), Src(kInput, 1)});
    va.push_back(0x0000FFFF);
    std::vector<UInt32> pa = {0xFFFF0200};
    op(pa, 31, {0x80000000u, Dst(kTex, 0, 1)});    // dcl t0.x
    op(pa, 31, {0x80000000u, Dst(kTex, 1, 3)});    // dcl t1.xy
    op(pa, 31, {0x90000000u, Dst(kSampler, 0, 15)});   // dcl_2d s0
    op(pa, 66, {Dst(kTemp, 0, 15), Src(kTex, 1), Src(kSampler, 0)});   // texld r0, t1, s0
    op(pa, 2, {Dst(kTemp, 0, 8), Src(kTemp, 0, Rep(3)), Src(kConst, 0, Rep(0), 1)});   // add r0.w, r0.w, -c0.x
    op(pa, 65, {Dst(kTemp, 0, 8)});   // texkill r0.w
    op(pa, 1, {Dst(kColorOutReg, 0, 15), Src(kTex, 0, Rep(0))});
    pa.push_back(0x0000FFFF);
    std::vector<UInt32> pl = {0xFFFF0200};
    op(pl, 31, {0x80000000u, Dst(kTex, 0, 3)});    // dcl t0.xy
    op(pl, 31, {0x90000000u, Dst(kSampler, 0, 15)});   // dcl_2d s0
    op(pl, 66, {Dst(kTemp, 0, 15), Src(kTex, 0), Src(kSampler, 0)});
    op(pl, 2, {Dst(kTemp, 0, 8), Src(kTemp, 0, Rep(3)), Src(kConst, 0, Rep(0), 1)});
    op(pl, 65, {Dst(kTemp, 0, 8)});
    op(pl, 1, {Dst(kColorOutReg, 0, 15), Src(kTemp, 0)});
    pl.push_back(0x0000FFFF);
    return SUCCEEDED(d->CreatePixelShader((const DWORD*)pl.data(), &s_pPSLeaf)) && s_pPSLeaf &&
           SUCCEEDED(d->CreateVertexShader((const DWORD*)v.data(), &s_pVS)) && s_pVS &&
           SUCCEEDED(d->CreatePixelShader((const DWORD*)p.data(), &s_pPS)) && s_pPS &&
           SUCCEEDED(d->CreateVertexShader((const DWORD*)va.data(), &s_pVSAlpha)) && s_pVSAlpha &&
           SUCCEEDED(d->CreatePixelShader((const DWORD*)pa.data(), &s_pPSAlpha)) && s_pPSAlpha;
}

bool MakeTargets(rhi::Device* d, UInt32 auiSize)
{
    if (s_pMap && s_uiSize == auiSize)
        return true;
    if (s_pMapSurface)
        s_pMapSurface->Release();
    if (s_pMap)
        s_pMap->Release();
    if (s_pDepth)
        s_pDepth->Release();
    s_pMapSurface = 0, s_pMap = 0, s_pDepth = 0;
    s_uiSize = auiSize;
    if (FAILED(d->CreateTexture(auiSize, auiSize, 1, D3DUSAGE_RENDERTARGET, D3DFMT_R32F, D3DPOOL_DEFAULT, &s_pMap, 0)) ||
        !s_pMap || FAILED(s_pMap->GetSurfaceLevel(0, &s_pMapSurface)) || !s_pMapSurface ||
        FAILED(d->CreateDepthStencilSurface(auiSize, auiSize, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, TRUE, &s_pDepth, 0)) ||
        !s_pDepth)
        return false;
    return true;
}
void DrawMap(rhi::Device* d, UInt32 kuiRes)
{
    const auto kStart = std::chrono::steady_clock::now();
    const Frame& f = s_kFrame;
    const float(&L)[3][4] = s_afL;
    rhi::ScopedEvent kEvent("Sun shadow map");
    // save
    static const D3DRENDERSTATETYPE kaStates[] = {D3DRS_ZENABLE, D3DRS_ZWRITEENABLE, D3DRS_ZFUNC, D3DRS_CULLMODE,
                                                  D3DRS_FILLMODE, D3DRS_ALPHABLENDENABLE, D3DRS_ALPHATESTENABLE,
                                                  D3DRS_STENCILENABLE, D3DRS_SCISSORTESTENABLE, D3DRS_COLORWRITEENABLE,
                                                  D3DRS_CLIPPLANEENABLE, D3DRS_SRGBWRITEENABLE, D3DRS_FOGENABLE,
                                                  D3DRS_DEPTHBIAS, D3DRS_SLOPESCALEDEPTHBIAS};
    const UInt32 kuiStates = sizeof(kaStates) / sizeof(kaStates[0]);
    DWORD adwStates[kuiStates];
    for (UInt32 i = 0; i < kuiStates; ++i)
        d->GetRenderState(kaStates[i], &adwStates[i]);
    rhi::Surface* pOldRT = 0;
    rhi::Surface* pOldDS = 0;
    rhi::VertexShader* pOldVS = 0;
    rhi::PixelShader* pOldPS = 0;
    rhi::VertexDeclaration* pOldDecl = 0;
    rhi::IndexBuffer* pOldIB = 0;
    rhi::VertexBuffer* apOldVB[4] = {};
    UINT auiOldOffset[4] = {}, auiOldStride[4] = {};
    DWORD dwOldFVF = 0;
    D3DVIEWPORT9 kOldVp;
    float afOldC[82][4];   // up to the leaf shader's leaf tables
    d->GetRenderTarget(0, &pOldRT);
    d->GetDepthStencilSurface(&pOldDS);
    d->GetViewport(&kOldVp);
    d->GetVertexShader(&pOldVS);
    d->GetPixelShader(&pOldPS);
    d->GetVertexDeclaration(&pOldDecl);
    d->GetFVF(&dwOldFVF);
    d->GetIndices(&pOldIB);
    for (UINT s = 0; s < 4; ++s)
        d->GetStreamSource(s, &apOldVB[s], &auiOldOffset[s], &auiOldStride[s]);
    d->GetVertexShaderConstantF(0, &afOldC[0][0], 82);
    float afOldPC[4];
    d->GetPixelShaderConstantF(0, afOldPC, 1);
    rhi::BaseTexture* pOldTex = 0;
    d->GetTexture(0, &pOldTex);
    static const D3DSAMPLERSTATETYPE kaSamp[] = {D3DSAMP_ADDRESSU, D3DSAMP_ADDRESSV, D3DSAMP_MINFILTER,
                                                 D3DSAMP_MAGFILTER, D3DSAMP_MIPFILTER, D3DSAMP_SRGBTEXTURE};
    const UInt32 kuiSamp = sizeof(kaSamp) / sizeof(kaSamp[0]);
    DWORD adwSamp[kuiSamp];
    for (UInt32 i = 0; i < kuiSamp; ++i)
        d->GetSamplerState(0, kaSamp[i], &adwSamp[i]);
    NiDX9Renderer* pRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();
    NiDX9TextureManager* pTexMan = pRenderer ? pRenderer->GetTextureManager() : 0;

    // draw
    d->SetRenderTarget(0, s_pMapSurface);
    d->SetDepthStencilSurface(s_pDepth);
    D3DVIEWPORT9 kVp = {0, 0, kuiRes, kuiRes, 0.0f, 1.0f};
    d->SetViewport(&kVp);
    d->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFFFFFFFF, 1.0f, 0);
    d->SetVertexShader(s_pVS);
    d->SetPixelShader(s_pPS);
    d->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
    d->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    d->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    d->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    d->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    d->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    d->SetRenderState(D3DRS_COLORWRITEENABLE, 0);   // the depth buffer is the map
    d->SetRenderState(D3DRS_CLIPPLANEENABLE, 0);
    d->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
    d->SetRenderState(D3DRS_FOGENABLE, FALSE);
    d->SetRenderState(D3DRS_DEPTHBIAS, 0);
    d->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
    d->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    d->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
    d->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);
    UInt32 uiDrawn = 0, uiCut = 0, uiLeaves = 0;
    int iBound = 0;   // 0 solid, 1 cut out, 2 leaves
    BSShaderManager::SDInfo* pLeafInfo = BSShaderManager::GetSDInfo(6);
    SpeedTreeLeafShader* pLeafShader = pLeafInfo ? (SpeedTreeLeafShader*)(NiD3DShader*)pLeafInfo->spShader : 0;
    rhi::VertexShader* pLeafVS = pLeafShader && pLeafShader->pVertexShader[0]
                                     ? pLeafShader->pVertexShader[0]->GetShaderHandle()
                                     : 0;
    if (pLeafVS)
    {
        // turned to the sun, still (no rock or rustle), in the trees' current wind
        const float afAxes[2][4] = {{f.afX[0], f.afX[1], f.afX[2], 0.0f}, {f.afY[0], f.afY[1], f.afY[2], 0.0f}};
        d->SetVertexShaderConstantF(13, &afAxes[0][0], 2);
        NiColorA akWind[2] = {SpeedTreeLeafShader::pGroupedVertexConstants[4], SpeedTreeLeafShader::pGroupedVertexConstants[5]};
        akWind[0].b = akWind[1].b = 0.0f;
        d->SetVertexShaderConstantF(15, &akWind[0].r, 2);
        d->SetVertexShaderConstantF(18, (const float*)g_akShaderSlotMatrices, 16);
    }
    for (const Caster& kC : s_kCasters)
    {
        NiGeometry* pGeom = kC.pGeom;
        // cut-out casters read their texture's alpha; the rest draw solid
        rhi::BaseTexture* pTex = 0;
        if (kC.pAlphaTex)
        {
            bool bChanged, bMip, bNonPow2;
            pTex = pTexMan ? (rhi::BaseTexture*)pTexMan->PrepareTextureForRendering(kC.pAlphaTex, &bChanged, &bMip,
                                                                                     &bNonPow2)
                           : 0;
            if (!pTex)
                continue;
        }
        if (kC.pLeaf && !pLeafVS)
            continue;
        const int iWant = kC.pLeaf ? 2 : (pTex ? 1 : 0);
        if (iWant != iBound)
        {
            iBound = iWant;
            d->SetVertexShader(iBound == 2 ? pLeafVS : (iBound == 1 ? s_pVSAlpha : s_pVS));
            d->SetPixelShader(iBound == 2 ? s_pPSLeaf : (iBound == 1 ? s_pPSAlpha : s_pPS));
        }
        if (kC.pLeaf)
        {
            const float afTree[4] = {0.0f, kC.pLeaf->GetLeafData()->fCurveScalar, 0.0f, 0.0f};
            d->SetVertexShaderConstantF(17, afTree, 1);
            d->SetVertexShaderConstantF(34, (const float*)kC.pLeaf->GetLeafMaps(), 48);
            ++uiLeaves;
        }
        if (pTex)
        {
            d->SetTexture(0, pTex);
            const float afRef[4] = {kC.fAlphaRef, 0, 0, 0};
            d->SetPixelShaderConstantF(0, afRef, 1);
            ++uiCut;
        }
        NiGeometryData* pData = pGeom->GetModelData();
        NiGeometryBufferData* b = pData ? (NiGeometryBufferData*)pData->GetRendererData() : 0;
        if (!b || !b->GetVertexDeclaration() || !b->GetStreamCount())
            continue;
        // c0-c3 = L * world (rotation and scale, then translation)
        const NiTransform& w = SnapWorld(pGeom);
        float c[4][4];
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
                c[i][j] = (L[i][0] * w.m_Rotate.GetEntry(0, j) + L[i][1] * w.m_Rotate.GetEntry(1, j) +
                           L[i][2] * w.m_Rotate.GetEntry(2, j)) * w.m_fScale;
            c[i][3] = L[i][0] * w.m_Translate.x + L[i][1] * w.m_Translate.y + L[i][2] * w.m_Translate.z + L[i][3];
        }
        c[3][0] = c[3][1] = c[3][2] = 0.0f, c[3][3] = 1.0f;
        d->SetVertexShaderConstantF(0, &c[0][0], 4);
        d->SetVertexDeclaration(b->GetVertexDeclaration());
        for (UInt32 s = 0; s < b->GetStreamCount(); ++s)
            d->SetStreamSource(s, b->GetVBChip(s) ? (rhi::VertexBuffer*)b->GetVBChip(s)->GetVB() : 0, 0,
                               b->GetVertexStride(s));
        if (b->GetIB())
        {
            d->SetIndices(b->GetIB());
            UInt32 uiStart = 0;
            for (UInt32 i = 0; i < b->GetNumArrays(); ++i)
            {
                const UInt32 uiCount = b->GetArrayLengths() ? b->GetArrayLengths()[i] - 2 : b->GetTriCount();
                d->DrawIndexedPrimitive(b->GetType(), b->GetBaseVertexIndex(), 0, b->GetVertCount(), uiStart, uiCount);
                uiStart += uiCount + 2;
            }
        }
        else
            d->DrawPrimitive(b->GetType(), b->GetBaseVertexIndex(), b->GetTriCount());
        ++uiDrawn;
    }

    // put back
    d->SetTexture(0, pOldTex);
    for (UInt32 i = 0; i < kuiSamp; ++i)
        d->SetSamplerState(0, kaSamp[i], adwSamp[i]);
    d->SetPixelShaderConstantF(0, afOldPC, 1);
    if (pOldTex)
        pOldTex->Release();
    d->SetRenderTarget(0, pOldRT);
    d->SetDepthStencilSurface(pOldDS);
    d->SetViewport(&kOldVp);
    for (UInt32 i = 0; i < kuiStates; ++i)
        d->SetRenderState(kaStates[i], adwStates[i]);
    d->SetVertexShaderConstantF(0, &afOldC[0][0], 82);
    for (UINT s = 0; s < 4; ++s)
        d->SetStreamSource(s, apOldVB[s], auiOldOffset[s], auiOldStride[s]);
    d->SetIndices(pOldIB);
    if (dwOldFVF)
        d->SetFVF(dwOldFVF);
    else
        d->SetVertexDeclaration(pOldDecl);
    d->SetVertexShader(pOldVS);
    d->SetPixelShader(pOldPS);
    for (rhi::Unknown* p : std::initializer_list<rhi::Unknown*>{pOldRT, pOldDS, pOldVS, pOldPS, pOldDecl, pOldIB,
                                                                 apOldVB[0], apOldVB[1], apOldVB[2], apOldVB[3]})
        if (p)
            p->Release();
    static UInt32 s_uiLog = 0;
    static double s_dMs = 0.0;
    s_dMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - kStart).count();
    if (++s_uiLog % 500 == 0)   // now and then, to see what a scene costs
    {
        fprintf(stderr,
                "SunShadows: %u casters (%u cut out, %u of them tree leaves) drawn into a %ux%u map over %.0f units, "
                "%.2f ms to record a redraw, strength %.2f\n",
                uiDrawn, uiCut, uiLeaves, kuiRes, kuiRes, 2.0f * f.fRadius, s_dMs / 500.0, f.fStrength);
        s_dMs = 0.0;
    }

}
}  // namespace

void sunshadows::Collect(NiCamera* apCamera, NiNode* apScene, Sun* apSun)
{
    Release();
    Frame& f = s_kFrame;
    f.bOn = false;
    s_bRedraw = false;
    if (!bSunShadows.uValue.b || fSunShadowStrength.uValue.f <= 0.0f || !apCamera || !apScene || !apSun || s_bFailed)
        return;
    NiAVObject* pNode = (NiAVObject*)apSun->GetSunBaseNode();
    NiDirectionalLight* pLight = apSun->GetSunLight();
    if (!pNode || !pLight)
        return;
    const NiPoint3 kCam = apCamera->GetWorldLocation();
    NiPoint3 kTo = pNode->GetWorldTranslate() - kCam;
    float fLen = sqrtf(kTo.x * kTo.x + kTo.y * kTo.y + kTo.z * kTo.z);
    if (fLen < 1e-3f)
        return;
    kTo = kTo * (1.0f / fLen);
    // by day only, fading in as the sun clears the horizon
    const NiColor& kC = pLight->GetDiffuseColor();
    const float fLight = 0.3f * kC.r + 0.6f * kC.g + 0.1f * kC.b;
    const float fUp = kTo.z <= 0.05f ? 0.0f : (kTo.z >= 0.2f ? 1.0f : (kTo.z - 0.05f) / 0.15f);
    // moonlight is too faint for shadows worth their cost: they fade out as the light dims at dusk
    const float fBright = fLight <= 0.3f ? 0.0f : (fLight >= 0.5f ? 1.0f : (fLight - 0.3f) / 0.2f);
    f.fStrength = fSunShadowStrength.uValue.f * (fLight > 1.0f ? 1.0f : fLight) * fUp * fBright;
    if (f.fStrength <= 0.01f)
    {
        s_bHaveMap = false;
        return;
    }
    // light space: F along the light (away from the sun), X and Y across
    f.afF[0] = -kTo.x, f.afF[1] = -kTo.y, f.afF[2] = -kTo.z;
    const float afUp[3] = {0.0f, 0.0f, 1.0f};
    float afX[3] = {f.afF[1] * afUp[2] - f.afF[2] * afUp[1], f.afF[2] * afUp[0] - f.afF[0] * afUp[2],
                    f.afF[0] * afUp[1] - f.afF[1] * afUp[0]};
    float fX = sqrtf(Dot(afX, afX));
    if (fX < 1e-3f)
        afX[0] = 1.0f, afX[1] = afX[2] = 0.0f, fX = 1.0f;
    for (int i = 0; i < 3; ++i)
        f.afX[i] = afX[i] / fX;
    f.afY[0] = f.afF[1] * f.afX[2] - f.afF[2] * f.afX[1];
    f.afY[1] = f.afF[2] * f.afX[0] - f.afF[0] * f.afX[2];
    f.afY[2] = f.afF[0] * f.afX[1] - f.afF[1] * f.afX[0];
    f.fRadius = fSunShadowDistance.uValue.f < 500.0f ? 500.0f : fSunShadowDistance.uValue.f;
    // the centre moves in whole texels across the map, so the shadows' edges don't crawl as the camera moves
    const UInt32 kuiRes = iSunShadowResolution.uValue.i < 512 ? 512 : (iSunShadowResolution.uValue.i > 8192 ? 8192 : iSunShadowResolution.uValue.i);
    const float fTexel = 2.0f * f.fRadius / kuiRes;
    const float afCam[3] = {kCam.x, kCam.y, kCam.z};
    const float fCx = floorf(Dot(afCam, f.afX) / fTexel) * fTexel, fCy = floorf(Dot(afCam, f.afY) / fTexel) * fTexel;
    const float fCf = Dot(afCam, f.afF);
    for (int i = 0; i < 3; ++i)
        f.afCenter[i] = f.afX[i] * fCx + f.afY[i] * fCy + f.afF[i] * fCf;
    // redrawn every iSunShadowInterval frames, and at once when the sun has moved
    const UInt32 kuiInterval = iSunShadowInterval.uValue.i < 1 ? 1 : (iSunShadowInterval.uValue.i > 8 ? 8 : iSunShadowInterval.uValue.i);
    s_bRedraw = !s_bHaveMap || ++s_uiFrame % kuiInterval == 0 || Dot(f.afF, s_afLastF) < 0.99995f;
    f.bOn = true;
    if (!s_bRedraw)
        return;
    s_pSkip = tes && tes->GetSky() ? (NiAVObject*)tes->GetSky()->GetRoot() : 0;
    s_pSkipSun = pNode;
    s_afCam[0] = kCam.x, s_afCam[1] = kCam.y, s_afCam[2] = kCam.z;
    for (UInt32 i = 0; i < apScene->GetArrayCount(); ++i)
        Walk(apScene->GetAt(i));
}

rhi::Surface* sunshadows::Draw(NiCamera* apCamera, rhi::Device::ScreenShadowParams& k)
{
    const Frame& f = s_kFrame;
    rhi::Device* d = rhi::g_pActiveDevice;
    if (!f.bOn || !d || !apCamera)
        return 0;
    if (!s_pVS && !MakeShaders(d))
    {
        s_bFailed = true;
        fprintf(stderr, "SunShadows: shaders could not be made\n");
        return 0;
    }
    const UInt32 kuiRes = iSunShadowResolution.uValue.i < 512 ? 512 : (iSunShadowResolution.uValue.i > 8192 ? 8192 : iSunShadowResolution.uValue.i);
    if (!MakeTargets(d, kuiRes))
    {
        s_bFailed = true;
        fprintf(stderr, "SunShadows: the %ux%u shadow map could not be made\n", kuiRes, kuiRes);
        return 0;
    }
    if (s_bRedraw)
    {
        // light clip space: x, y across the box (-1..1), z along it (0..1)
        for (int i = 0; i < 3; ++i)
        {
            const float* a = i == 0 ? f.afX : (i == 1 ? f.afY : f.afF);
            const float s = i < 2 ? 1.0f / f.fRadius : 0.5f / kDepthHalf;
            for (int j = 0; j < 3; ++j)
                s_afL[i][j] = a[j] * s;
            s_afL[i][3] = -Dot(a, f.afCenter) * s + (i == 2 ? 0.5f : 0.0f);
        }
        DrawMap(d, kuiRes);
        s_bHaveMap = true;
        for (int i = 0; i < 3; ++i)
            s_afLastF[i] = f.afF[i];
    }
    const float(&L)[3][4] = s_afL;

    // view space -> light clip space, for the screen pass
    const NiPoint3 kR = apCamera->GetWorldRightVector(), kU = apCamera->GetWorldUpVector(),
                   kD = apCamera->GetWorldDirection(), kP = apCamera->GetWorldLocation();
    for (int i = 0; i < 3; ++i)
    {
        k.afViewToLight[i * 4 + 0] = L[i][0] * kR.x + L[i][1] * kR.y + L[i][2] * kR.z;
        k.afViewToLight[i * 4 + 1] = L[i][0] * kU.x + L[i][1] * kU.y + L[i][2] * kU.z;
        k.afViewToLight[i * 4 + 2] = L[i][0] * kD.x + L[i][1] * kD.y + L[i][2] * kD.z;
        k.afViewToLight[i * 4 + 3] = L[i][0] * kP.x + L[i][1] * kP.y + L[i][2] * kP.z + L[i][3];
    }
    k.fSunShadow = f.fStrength;
    k.fSunTexel = 1.0f / kuiRes;
    k.fSunDepthScale = 0.5f / kDepthHalf;
    // the screen pass needs the sun's direction even when contact shadows are off
    const float afTo[3] = {-f.afF[0], -f.afF[1], -f.afF[2]};
    k.afSunView[0] = afTo[0] * kR.x + afTo[1] * kR.y + afTo[2] * kR.z;
    k.afSunView[1] = afTo[0] * kU.x + afTo[1] * kU.y + afTo[2] * kU.z;
    k.afSunView[2] = afTo[0] * kD.x + afTo[1] * kD.y + afTo[2] * kD.z;
    return s_pDepth;   // the light-space depth, read by the screen pass
}
