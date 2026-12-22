// Terrain parallax: the land layer shaders (LANDAD, LANDAD_A and the LandFuse shaders standing in for runs of
// LANDAD_A) shift each layer's texture coordinates by the height in its diffuse texture's alpha, as terrain parallax
// texture packs store it (the same place TES4AutoParallaxer and Oblivion Reloaded read).
//
// The game's land vertex shader has no eye position, only ModelViewProj (c0-c3). The eye is the point the
// projection sends to clip x = y = w = 0, so in model space it is the 4D cross product of rows 0, 1 and 3; the
// extended vertex shader works it out per vertex and writes the eye vector in tangent space to oT4.
// The pixel shaders read the layer's height h at t0 and sample both textures at
//   t0 + normalize(t4).xy * (h * scale - scale / 2)
// (parallax with offset limiting: no divide by the view's z, so grazing views don't smear).
#pragma once

#include "BSShader/LandFuseShader.h"
#include <vector>

namespace LandParallax
{
using namespace LandFuseShader;

enum : UInt32 { kTexCrdOut = 6, OpMov = 1, OpAdd = 2, OpMad = 4, OpMul = 5, OpRcp = 6, OpDp3 = 8, OpDcl = 31,
                  OpCrs = 33, OpNrm = 36, OpTexld = 66, OpDef = 81 };

inline void Op(std::vector<UInt32>& v, UInt32 auiOp, std::initializer_list<UInt32> akArgs)
{
    v.push_back(auiOp | ((UInt32)akArgs.size() << 24));
    v.insert(v.end(), akArgs);
}

inline UInt32 FloatBits(float af)
{
    UInt32 u;
    memcpy(&u, &af, 4);
    return u;
}

// Where the instructions start (after the version token and the constant table comment).
inline UInt32 BodyStart(const std::vector<UInt32>& akCode)
{
    UInt32 i = 1;
    if (akCode.size() > 1 && (akCode[1] & 0xFFFF) == 0xFFFE)
        i += 1 + (akCode[1] >> 16);
    return i;
}

// Whether temp register r<auiNum> appears anywhere in the shader's instructions.
inline bool UsesTemp(const std::vector<UInt32>& akCode, UInt32 auiNum)
{
    std::vector<UInt32> kStart;
    const UInt32 i0 = BodyStart(akCode);
    if (!Instructions(akCode.data() + i0, (UInt32)akCode.size() - i0, kStart))
        return true;
    for (UInt32 s : kStart)
    {
        const UInt32 t = akCode[i0 + s];
        if ((t & 0xFFFF) == OpDef || (t & 0xFFFF) == OpDcl)
            continue;
        for (UInt32 a = 1; a <= ((t >> 24) & 0xF); ++a)
            if ((akCode[i0 + s + a] & 0x70001FFFu) == (0x00000000u | auiNum))   // type 0 (temp), number
                return true;
    }
    return false;
}

// The game's land vertex shader (vs_2_0, inputs v0 position, v1 tangent, v2 binormal, v3 normal, ModelViewProj in
// c0-c3, only r0 used) with the tangent-space eye vector added to oT4. False if it isn't of that form.
inline bool BuildVertex(const std::vector<UInt32>& akRetail, std::vector<UInt32>& akOut)
{
    if (akRetail.size() < 8 || akRetail[0] != 0xFFFE0200 || akRetail.back() != 0x0000FFFF)
        return false;
    for (UInt32 r = 1; r <= 6; ++r)
        if (UsesTemp(akRetail, r))
            return false;
    const UInt32 i0 = BodyStart(akRetail);
    akOut.assign(akRetail.begin(), akRetail.begin() + i0);
    // def c5, -1, 1, -1, 0: the signs of the eye's coordinates below
    Op(akOut, OpDef, {Dst(kConst, 5, 15), FloatBits(-1.0f), FloatBits(1.0f), FloatBits(-1.0f), 0});
    akOut.insert(akOut.end(), akRetail.begin() + i0, akRetail.end() - 1);
    const UInt32 kX = 1, kY = 2, kZ = 4, kW = 8, kXyz = 7;
    // r5 = the 4D cross product of rows c0, c1, c3, one 3x3 determinant per column left out
    const UInt32 kaSwz[4] = {0xF9 /* yzww */, 0xF8 /* xzww */, 0xF4 /* xyww */, 0xA4 /* xyzz */};
    const UInt32 kaMask[4] = {kX, kY, kZ, kW};
    for (int c = 0; c < 4; ++c)
    {
        Op(akOut, OpCrs, {Dst(kTemp, 1, kXyz), Src(kConst, 1, kaSwz[c]), Src(kConst, 3, kaSwz[c])});
        Op(akOut, OpDp3, {Dst(kTemp, 5, kaMask[c]), Src(kConst, 0, kaSwz[c]), Src(kTemp, 1)});
    }
    // r6 = eye - position, in model space
    Op(akOut, OpRcp, {Dst(kTemp, 6, kW), Src(kTemp, 5, Rep(3))});
    Op(akOut, OpMul, {Dst(kTemp, 6, kXyz), Src(kTemp, 5), Src(kTemp, 6, Rep(3))});
    Op(akOut, OpMul, {Dst(kTemp, 6, kXyz), Src(kTemp, 6), Src(kConst, 5)});
    Op(akOut, OpAdd, {Dst(kTemp, 6, kXyz), Src(kTemp, 6), Src(kInput, 0, 0xE4, 1)});
    // oT4 = it in tangent space
    for (UInt32 c = 0; c < 3; ++c)
        Op(akOut, OpDp3, {Dst(kTexCrdOut, 4, 1u << c), Src(kInput, 1 + c), Src(kTemp, 6)});
    akOut.push_back(0x0000FFFF);
    return true;
}

// The dcl for t4 and the def of c30 (scale, bias).
inline void PixelHeader(std::vector<UInt32>& v, float afScale)
{
    Op(v, OpDcl, {0x80000000u, Dst(kTex, 4, 7)});
    Op(v, OpDef, {Dst(kConst, 30, 15), FloatBits(afScale), FloatBits(-0.5f * afScale), 0, 0});
}

// r<auiCoord>.xy = the layer's shifted coordinates; r<auiScratch> is overwritten. r<auiEye>.xyz must hold
// normalize(t4). Diffuse in s<auiDiffuse>.
inline void ShiftedCoords(std::vector<UInt32>& v, UInt32 auiCoord, UInt32 auiScratch, UInt32 auiEye, UInt32 auiDiffuse)
{
    Op(v, OpTexld, {Dst(kTemp, auiScratch, 15), Src(kTex, 0), Src(kSampler, auiDiffuse)});
    Op(v, OpMad, {Dst(kTemp, auiScratch, 8), Src(kTemp, auiScratch, Rep(3)), Src(kConst, 30, Rep(0)),
                  Src(kConst, 30, Rep(1))});
    Op(v, OpMad, {Dst(kTemp, auiCoord, 3), Src(kTemp, auiEye), Src(kTemp, auiScratch, Rep(3)), Src(kTex, 0)});
}

// The game's LANDAD or LANDAD_A pixel shader with parallax: its first two instructions (texld r1, t1, s1 and
// texld_pp r0, t0, s0) sample at the shifted coordinates instead. Needs r3 free. False if it isn't of that form.
inline bool BuildPixel(const std::vector<UInt32>& akRetail, float afScale, std::vector<UInt32>& akOut)
{
    if (akRetail.size() < 8 || (akRetail[0] & 0xFFFFFF00u) != 0xFFFF0200u || UsesTemp(akRetail, 3))
        return false;
    const UInt32 i0 = BodyStart(akRetail);
    std::vector<UInt32> kStart;
    if (!Instructions(akRetail.data() + i0, (UInt32)akRetail.size() - i0, kStart))
        return false;
    // the first instruction after the def and dcl block must be the two samples
    UInt32 uiFirst = 0;
    while (uiFirst < kStart.size() && ((akRetail[i0 + kStart[uiFirst]] & 0xFFFF) == OpDef ||
                                       (akRetail[i0 + kStart[uiFirst]] & 0xFFFF) == OpDcl))
        ++uiFirst;
    static const UInt32 kaSamples[8] = {0x03000042, 0x800F0001, 0xB0E40001, 0xA0E40801,
                                        0x03000042, 0x802F0000, 0xB0E40000, 0xA0E40800};
    if (uiFirst + 2 > kStart.size())
        return false;
    const UInt32 uiAt = i0 + kStart[uiFirst];
    if (uiAt + 8 > akRetail.size() || memcmp(&akRetail[uiAt], kaSamples, sizeof(kaSamples)))
        return false;
    akOut.assign(akRetail.begin(), akRetail.begin() + i0);
    PixelHeader(akOut, afScale);
    akOut.insert(akOut.end(), akRetail.begin() + i0, akRetail.begin() + uiAt);
    // r2.xyz = normalize(t4) (r2 is written again right after); r3.xy = shifted coordinates; r1 scratch
    Op(akOut, OpNrm, {Dst(kTemp, 2, 7), Src(kTex, 4)});
    ShiftedCoords(akOut, 3, 1, 2, 0);
    Op(akOut, OpTexld, {Dst(kTemp, 1, 15), Src(kTemp, 3), Src(kSampler, 1)});
    Op(akOut, OpTexld, {0x802F0000u, Src(kTemp, 3), Src(kSampler, 0)});
    akOut.insert(akOut.end(), akRetail.begin() + uiAt + 8, akRetail.end());
    return true;
}
}  // namespace LandParallax
