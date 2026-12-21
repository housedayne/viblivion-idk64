// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSShaderProperty.h).
#ifndef GAMEBRYO_BSSHADERPROPERTY_H
#define GAMEBRYO_BSSHADERPROPERTY_H

#include "BSShared/BSTPersistentList.h"
#include "OblivionVersion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "TESShared/BSTaskManager.h"

class NiGeometry;
class NiSourceTexture;
class ShadowSceneLight;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
class GrassLoadTask;
#endif
class BSShaderLightingProperty;

class NiBound;

// Shader pass enum. Name src: FNV PDB (BSShaderManager::eBSSMPassEnum); enumerator names src: EXE.
// Type location src: inferred.
enum eBSSMPassEnum
{
#ifdef XENON
    BSSM_ZONLY = 0,
    BSSM_ZONLY_At = 1,
    BSSM_ZONLY_S = 2,
    BSSM_AMBIENT_OCCLUSION = 3,
    BSSM_3XZONLY = 4,
    BSSM_3XZONLY_S = 5,
    BSSM_DEPTHMAP = 6,
    BSSM_DEPTHMAP_At = 7,
    BSSM_DEPTHMAP_S = 8,
    BSSM_DEPTHMAP_SAt = 9,
    BSSM_GRASS_NOALPHABLEND = 10,
    BSSM_GRASSPT_NOALPHABLEND = 11,
    BSSM_LEAVES = 12,
    BSSM_FRONDS = 13,
    BSSM_LANDAD = 14,
    BSSM_LANDAD_Shp = 15,
    BSSM_AD2 = 16,
    BSSM_AD2_G = 17,
    BSSM_AD2_Px = 18,
    BSSM_AD2_GPx = 19,
    BSSM_AD2_Fg = 20,
    BSSM_AD2_S = 21,
    BSSM_AD2_SPx = 22,
    BSSM_AD2_SG = 23,
    BSSM_AD2_SGPx = 24,
    BSSM_AD2_SFg = 25,
    BSSM_AD2_Sb = 26,
    BSSM_AD2_Shp = 27,
    BSSM_AD2_GShp = 28,
    BSSM_AD2_PxShp = 29,
    BSSM_AD2_GPxShp = 30,
    BSSM_AD2_FgShp = 31,
    BSSM_AD2_SShp = 32,
    BSSM_AD2_SPxShp = 33,
    BSSM_AD2_SGShp = 34,
    BSSM_AD2_SGPxShp = 35,
    BSSM_AD2_SFgShp = 36,
    BSSM_AD2_SbShp = 37,
    BSSM_AD3 = 38,
    BSSM_AD3_G = 39,
    BSSM_AD3_Px = 40,
    BSSM_AD3_GPx = 41,
    BSSM_AD3_Fg = 42,
    BSSM_AD3_S = 43,
    BSSM_AD3_SPx = 44,
    BSSM_AD3_SG = 45,
    BSSM_AD3_SGPx = 46,
    BSSM_AD3_SFg = 47,
    BSSM_AD3_Sb = 48,
    BSSM_AD3_Shp = 49,
    BSSM_AD3_GShp = 50,
    BSSM_AD3_PxShp = 51,
    BSSM_AD3_GPxShp = 52,
    BSSM_AD3_FgShp = 53,
    BSSM_AD3_SShp = 54,
    BSSM_AD3_SPxShp = 55,
    BSSM_AD3_SGShp = 56,
    BSSM_AD3_SGPxShp = 57,
    BSSM_AD3_SFgShp = 58,
    BSSM_AD3_SbShp = 59,
    BSSM_ADT = 60,
    BSSM_ADT_Mn = 61,
    BSSM_ADT_G = 62,
    BSSM_ADT_Fg = 63,
    BSSM_ADT_Px = 64,
    BSSM_ADT_GPx = 65,
    BSSM_ADT_H = 66,
    BSSM_ADT_S = 67,
    BSSM_ADT_SG = 68,
    BSSM_ADT_SFg = 69,
    BSSM_ADT_SPx = 70,
    BSSM_ADT_SGPx = 71,
    BSSM_ADT_Sb = 72,
    BSSM_ADT_SH = 73,
    BSSM_ADT_Shp = 74,
    BSSM_ADT_MnShp = 75,
    BSSM_ADT_GShp = 76,
    BSSM_ADT_FgShp = 77,
    BSSM_ADT_PxShp = 78,
    BSSM_ADT_GPxShp = 79,
    BSSM_ADT_HShp = 80,
    BSSM_ADT_SShp = 81,
    BSSM_ADT_SGShp = 82,
    BSSM_ADT_SFgShp = 83,
    BSSM_ADT_SPxShp = 84,
    BSSM_ADT_SGPxShp = 85,
    BSSM_ADT_SbShp = 86,
    BSSM_ADT_SHShp = 87,
    BSSM_ADT2 = 88,
    BSSM_ADT2_G = 89,
    BSSM_ADT2_Fg = 90,
    BSSM_ADT2_Px = 91,
    BSSM_ADT2_GPx = 92,
    BSSM_ADT2_H = 93,
    BSSM_ADT2_S = 94,
    BSSM_ADT2_SG = 95,
    BSSM_ADT2_SFg = 96,
    BSSM_ADT2_SPx = 97,
    BSSM_ADT2_SGPx = 98,
    BSSM_ADT2_Sb = 99,
    BSSM_ADT2_SH = 100,
    BSSM_ADT2_Shp = 101,
    BSSM_ADT2_GShp = 102,
    BSSM_ADT2_FgShp = 103,
    BSSM_ADT2_PxShp = 104,
    BSSM_ADT2_GPxShp = 105,
    BSSM_ADT2_HShp = 106,
    BSSM_ADT2_SShp = 107,
    BSSM_ADT2_SGShp = 108,
    BSSM_ADT2_SFgShp = 109,
    BSSM_ADT2_SPxShp = 110,
    BSSM_ADT2_SGPxShp = 111,
    BSSM_ADT2_SbShp = 112,
    BSSM_ADT2_SHShp = 113,
    BSSM_ADTS = 114,
    BSSM_ADTS_G = 115,
    BSSM_ADTS_H = 116,
    BSSM_ADTS_Fg = 117,
    BSSM_ADTS_Px = 118,
    BSSM_ADTS_GPx = 119,
    BSSM_ADTS_S = 120,
    BSSM_ADTS_SH = 121,
    BSSM_ADTS_SG = 122,
    BSSM_ADTS_SFg = 124,
    BSSM_ADTS_SPx = 125,
    BSSM_ADTS_SGPx = 126,
    BSSM_ADTS_Sb = 127,
    BSSM_ADTS_Shp = 128,
    BSSM_ADTS_GShp = 129,
    BSSM_ADTS_HShp = 130,
    BSSM_ADTS_FgShp = 131,
    BSSM_ADTS_PxShp = 132,
    BSSM_ADTS_GPxShp = 133,
    BSSM_ADTS_SShp = 134,
    BSSM_ADTS_SGShp = 135,
    BSSM_ADTS_SHShp = 136,
    BSSM_ADTS_SFgShp = 137,
    BSSM_ADTS_SPxShp = 138,
    BSSM_ADTS_SGPxShp = 139,
    BSSM_ADTS_SbShp = 140,
    BSSM_ADTS2 = 141,
    BSSM_ADTS2_G = 142,
    BSSM_ADTS2_H = 143,
    BSSM_ADTS2_Fg = 144,
    BSSM_ADTS2_Px = 145,
    BSSM_ADTS2_GPx = 146,
    BSSM_ADTS2_S = 147,
    BSSM_ADTS2_SG = 148,
    BSSM_ADTS2_SH = 149,
    BSSM_ADTS2_SFg = 150,
    BSSM_ADTS2_SPx = 151,
    BSSM_ADTS2_SGPx = 152,
    BSSM_ADTS2_Sb = 153,
    BSSM_ADTS2_Shp = 154,
    BSSM_ADTS2_GShp = 155,
    BSSM_ADTS2_HShp = 156,
    BSSM_ADTS2_FgShp = 157,
    BSSM_ADTS2_PxShp = 158,
    BSSM_ADTS2_GPxShp = 159,
    BSSM_ADTS2_SShp = 160,
    BSSM_ADTS2_SGShp = 161,
    BSSM_ADTS2_SHShp = 162,
    BSSM_ADTS2_SFgShp = 163,
    BSSM_ADTS2_SPxShp = 164,
    BSSM_ADTS2_SGPxShp = 165,
    BSSM_ADTS2_SbShp = 166,
    BSSM_ADTS_ONELIGHT = 167,
    BSSM_ADTS_DIRANDPT = 168,
    BSSM_DIFFUSEPT2 = 169,
    BSSM_DIFFUSEPT2_Fg = 170,
    BSSM_DIFFUSEPT2_Px = 171,
    BSSM_DIFFUSEPT2_S = 172,
    BSSM_DIFFUSEPT2_SFg = 173,
    BSSM_DIFFUSEPT2_SPx = 174,
    BSSM_DIFFUSEPT2_Sb = 175,
    BSSM_DIFFUSEPT2_Shp = 176,
    BSSM_DIFFUSEPT2_FgShp = 177,
    BSSM_DIFFUSEPT2_PxShp = 178,
    BSSM_DIFFUSEPT2_SShp = 179,
    BSSM_DIFFUSEPT2_SFgShp = 180,
    BSSM_DIFFUSEPT2_SPxShp = 181,
    BSSM_DIFFUSEPT2_SbShp = 182,
    BSSM_DIFFUSEPT3 = 183,
    BSSM_DIFFUSEPT3_Fg = 184,
    BSSM_DIFFUSEPT3_Px = 185,
    BSSM_DIFFUSEPT3_S = 186,
    BSSM_DIFFUSEPT3_SFg = 187,
    BSSM_DIFFUSEPT3_SPx = 188,
    BSSM_DIFFUSEPT3_Sb = 189,
    BSSM_DIFFUSEPT3_Shp = 190,
    BSSM_DIFFUSEPT3_FgShp = 191,
    BSSM_DIFFUSEPT3_PxShp = 192,
    BSSM_DIFFUSEPT3_SShp = 193,
    BSSM_DIFFUSEPT3_SFgShp = 194,
    BSSM_DIFFUSEPT3_SPxShp = 195,
    BSSM_DIFFUSEPT3_SbShp = 196,
    BSSM_TEXTURE = 197,
    BSSM_TEXTURE_Fg = 198,
    BSSM_TEXTURE_H = 199,
    BSSM_TEXTURE_S = 200,
    BSSM_TEXTURE_Vc = 201,
    BSSM_TEXTURE_SVc = 202,
    BSSM_TEXTURE_SFg = 203,
    BSSM_TEXTURE_Sb = 204,
    BSSM_TEXTURE_SH = 205,
    BSSM_TEXTURE_Px = 206,
    BSSM_TEXTURE_SPx = 207,
    BSSM_2x_SPECULARDIR = 208,
    BSSM_2x_SPECULARDIR_H = 209,
    BSSM_2x_SPECULARDIR_Px = 210,
    BSSM_2x_SPECULARDIR_S = 211,
    BSSM_2x_SPECULARDIR_SH = 212,
    BSSM_2x_SPECULARDIR_SPx = 213,
    BSSM_2x_SPECULARDIR_Sb = 214,
    BSSM_2x_SPECULARDIR_Shp = 215,
    BSSM_2x_SPECULARDIR_HShp = 216,
    BSSM_2x_SPECULARDIR_PxShp = 217,
    BSSM_2x_SPECULARDIR_SShp = 218,
    BSSM_2x_SPECULARDIR_SHShp = 219,
    BSSM_2x_SPECULARDIR_SPxShp = 220,
    BSSM_2x_SPECULARDIR_SbShp = 221,
    BSSM_2x_SPECULARPT = 222,
    BSSM_2x_SPECULARPT_H = 223,
    BSSM_2x_SPECULARPT_Px = 224,
    BSSM_2x_SPECULARPT_S = 225,
    BSSM_2x_SPECULARPT_SH = 226,
    BSSM_2x_SPECULARPT_SPx = 227,
    BSSM_2x_SPECULARPT_Sb = 228,
    BSSM_3XOCCLUSION = 229,
    BSSM_3XLIGHTING = 232,
    BSSM_3XLIGHTING_S = 233,
    BSSM_3XLIGHTING_HAIR = 234,
    BSSM_3XLIGHTING_Px = 235,
    BSSM_3XLIGHTING_Fg = 236,
    BSSM_3XLIGHTING_SFg = 237,
    BSSM_3XLIGHTING_G = 238,
    BSSM_3XLIGHTING_SG = 239,
    BSSM_3XLIGHTING_Vc = 240,
    BSSM_3XLIGHTING_VcS = 241,
    BSSM_3XLIGHTING_VcPx = 242,
    BSSM_3XLIGHTING_VcG = 243,
    BSSM_3XLIGHTING_VcSG = 244,
    BSSM_3XLIGHTING_Shp = 245,
    BSSM_3XLIGHTING_SShp = 246,
    BSSM_3XLIGHTING_HAIRShp = 247,
    BSSM_3XLIGHTING_PxShp = 248,
    BSSM_3XLIGHTING_FgShp = 249,
    BSSM_3XLIGHTING_SFgShp = 250,
    BSSM_3XLIGHTING_GShp = 251,
    BSSM_3XLIGHTING_SGShp = 252,
    BSSM_3XLIGHTING_VcShp = 253,
    BSSM_3XLIGHTING_VcSShp = 254,
    BSSM_3XLIGHTING_VcPxShp = 255,
    BSSM_3XLIGHTING_VcGShp = 256,
    BSSM_3XLIGHTING_VcSGShp = 257,
    BSSM_3XENVMAP = 258,
    BSSM_3XENVMAP_W = 259,
    BSSM_3XENVMAP_Vc = 260,
    BSSM_3XENVMAP_WVc = 261,
    BSSM_3XENVMAP_S = 262,
    BSSM_3XENVMAP_SVc = 263,
    BSSM_3XENVMAP_EYE = 264,
    BSSM_3XLIGHTING_SIMPLESHADOW = 265,
    BSSM_3XLIGHTING_SIMPLESHADOW_Vc = 266,
    BSSM_3XLIGHTING_SIMPLESHADOW_S = 267,
    BSSM_3XLIGHTING_SIMPLESHADOW_VcS = 268,
    BSSM_3XDECAL = 269,
    BSSM_3XDECAL_A = 270,
    BSSM_3XDEPTHMAP = 271,
    BSSM_3XDEPTHMAP_S = 272,
    BSSM_3XRENDERNORMALS = 273,
    BSSM_3XRENDERNORMALS_S = 274,
    BSSM_3XRENDERNORMALS_FIRE = 275,
    BSSM_3XRENDERNORMALS_CLEAR = 276,
    BSSM_3XRENDERNORMALS_CLEAR_S = 277,
    BSSM_3XLOCALMAP = 278,
    BSSM_3XLOCALMAP_S = 279,
    BSSM_3XLOCALMAP_CLEAR = 280,
    BSSM_3XTEXEFFECT = 281,
    BSSM_3XTEXEFFECT_S = 282,
    BSSM_RENDERNORMALS = 283,
    BSSM_RENDERNORMALS_S = 284,
    BSSM_RENDERNORMALS_FIRE = 285,
    BSSM_RENDERNORMALS_CLEAR = 286,
    BSSM_RENDERNORMALS_CLEAR_S = 287,
    BSSM_LOCALMAP = 288,
    BSSM_LOCALMAP_S = 289,
    BSSM_LOCALMAP_CLEAR = 290,
    BSSM_LAND2xDIFF = 291,
    BSSM_LAND2xSPECDIR = 292,
    BSSM_LAND2xSPECDIR_Shp = 293,
    BSSM_LAND2xSPEC = 294,
    BSSM_LAND_G = 295,
    BSSM_LANDAD_A = 296,
    BSSM_LANDAD_AShp = 297,
    BSSM_LAND_GA = 298,
    BSSM_LAND2xDIFF_A = 299,
    BSSM_LAND2xSPECDIR_A = 300,
    BSSM_LAND2xSPEC_A = 301,
    BSSM_LAND2xSPECDIR_AShp = 302,
    BSSM_LANDLO_A = 303,
    BSSM_2x_SIMPLESHADOW = 304,
    BSSM_2x_SIMPLESHADOW_S = 305,
    BSSM_2x_SIMPLESHADOW_LAND = 306,
    BSSM_2x_SIMPLESHADOW_Sb = 307,
    BSSM_ADT_Sbb = 308,
    BSSM_WATER_LOD = 309,
    BSSM_SKYBASEPRE = 310,
    BSSM_PARTICLE = 311,
    BSSM_BOLT = 312,
    BSSM_2x_ENVMAP = 313,
    BSSM_2x_ENVMAP_S = 314,
    BSSM_2x_ENVMAP_W = 315,
    BSSM_2x_ENVMAP_EYE = 316,
    BSSM_GEOMDECAL = 317,
    BSSM_GEOMDECAL_S = 318,
    BSSM_DECAL = 319,
    BSSM_DECAL_A = 320,
    BSSM_2x_TEXEFFECT = 321,
    BSSM_2x_TEXEFFECT_S = 322,
    BSSM_FOG = 323,
    BSSM_FOG_A = 324,
    BSSM_FOG_S = 325,
    BSSM_FOG_SA = 326,
    BSSM_FOG_Sb = 327,
    BSSM_GRASS = 328,
    BSSM_GRASSPT = 329,
    BSSM_GRASS_SIMPLESHADOW = 330,
    BSSM_WATER_WADING = 331,
    BSSM_WATER = 332,
    BSSM_WATER_LAVA = 333,
    BSSM_PRECIPITATION_RAIN = 334,
    BSSM_SKYBASEPOST = 335,
    BSSM_SHADOWVOLUME_BACK = 336,
    BSSM_SHADOWVOLUME_FRONT = 337,
    BSSM_SHADOWVOLUME_WIRE = 338,
    BSSM_AMBIENT = 339,
    BSSM_AMBIENT_G = 340,
    BSSM_AMBIENT_At = 341,
    BSSM_AMBIENT_GAt = 342,
    BSSM_AMBIENT_S = 343,
    BSSM_AMBIENT_SG = 344,
    BSSM_AMBIENT_SAt = 345,
    BSSM_AMBIENT_SGAt = 346,
    BSSM_AMBIENT_Sb = 347,
    BSSM_ENVMAP = 348,
    BSSM_ENVMAP_Vc = 349,
    BSSM_ENVMAP_S = 350,
    BSSM_ENVMAP_SVc = 351,
    BSSM_DIFFUSEDIR = 352,
    BSSM_DIFFUSEPT = 353,
    BSSM_DIFFUSEDIR_S = 354,
    BSSM_DIFFUSEPT_S = 355,
    BSSM_DIFFUSEDIR_Sb = 356,
    BSSM_DIFFUSEPT_Sb = 357,
    BSSM_SPECULARDIR = 360,
    BSSM_SPECULARPT = 361,
    BSSM_SPECULARDIR_S = 362,
    BSSM_SPECULARPT_S = 363,
    BSSM_AMBDIFFTEX = 366,
    BSSM_AMBDIFFTEX_Vc = 367,
    BSSM_AMBDIFFTEX_F = 368,
    BSSM_AMBDIFFTEX_FVc = 369,
    BSSM_AMBDIFFTEX_G = 370,
    BSSM_AMBDIFFTEX_GVc = 371,
    BSSM_AMBDIFFTEX_FG = 372,
    BSSM_AMBDIFFTEX_FGVc = 373,
    BSSM_AMBDIFFTEX_Fg = 374,
    BSSM_AMBDIFFTEX_A = 375,
    BSSM_AMBDIFFTEX_AVc = 376,
    BSSM_AMBDIFFTEX_FA = 377,
    BSSM_AMBDIFFTEX_FAVc = 378,
    BSSM_AMBDIFFTEX_GA = 379,
    BSSM_AMBDIFFTEX_GAVc = 380,
    BSSM_AMBDIFFTEX_FgA = 381,
    BSSM_AMBDIFFTEX_FFg = 382,
    BSSM_AMBDIFFTEX_FGA = 383,
    BSSM_AMBDIFFTEX_FGAVc = 384,
    BSSM_AMBDIFFTEX_GFgA = 385,
    BSSM_AMBDIFFTEX_FGFgA = 386,
    BSSM_AMBDIFFTEX_S = 387,
    BSSM_AMBDIFFTEX_SVc = 388,
    BSSM_AMBDIFFTEX_SF = 389,
    BSSM_AMBDIFFTEX_SFVc = 390,
    BSSM_AMBDIFFTEX_SG = 391,
    BSSM_AMBDIFFTEX_SGVc = 392,
    BSSM_AMBDIFFTEX_SFG = 393,
    BSSM_AMBDIFFTEX_SFGVc = 394,
    BSSM_AMBDIFFTEX_SFg = 395,
    BSSM_AMBDIFFTEX_SFFg = 396,
    BSSM_AMBDIFFTEX_SFA = 397,
    BSSM_AMBDIFFTEX_SFAVc = 398,
    BSSM_AMBDIFFTEX_SGA = 399,
    BSSM_AMBDIFFTEX_SGAVc = 400,
    BSSM_AMBDIFFTEX_SFgA = 401,
    BSSM_AMBDIFFTEX_SFGA = 402,
    BSSM_AMBDIFFTEX_SFGAVc = 403,
    BSSM_AMBDIFFTEX_SGFgA = 404,
    BSSM_AMBDIFFTEX_SFGFgA = 405,
    BSSM_AMBDIFFTEX_Sb = 406,
    BSSM_AMBDIFFTEX_SbF = 407,
    BSSM_AMBDIFFDIRANDPT = 408,
    BSSM_AMBDIFFDIRANDPT_S = 409,
    BSSM_AMBDIFFDIRANDPT_Sb = 410,
    BSSM_TEXEFFECT = 411,
    BSSM_TEXEFFECT_S = 412,
    BSSM_LANDDIFF = 413,
    BSSM_LANDDIFF_A = 414,
    BSSM_SELFILLUMALPHA = 415,
    BSSM_SELFILLUMALPHA_S = 416,
    BSSM_SELFILLUM_SKY = 417,
    BSSM_AMBDIFFTEX_SA = 418,
    BSSM_AMBDIFFTEX_SAVc = 419,
    BSSM_SELFILLUMALPHABLOCK = 420,
    BSSM_SELFILLUMALPHABLOCK_S = 421,
#else
    BSSM_ZONLY = 0,
    BSSM_ZONLY_At = 1,
    BSSM_ZONLY_S = 2,
    BSSM_AMBIENT_OCCLUSION = 3,
    BSSM_3XZONLY = 4,
    BSSM_3XZONLY_S = 5,
    BSSM_DEPTHMAP = 6,
    BSSM_DEPTHMAP_At = 7,
    BSSM_DEPTHMAP_S = 8,
    BSSM_DEPTHMAP_SAt = 9,
    BSSM_SELFILLUMALPHABLOCK = 10,
    BSSM_SELFILLUMALPHABLOCK_S = 11,
    BSSM_GRASS_NOALPHABLEND = 12,
    BSSM_GRASSPT_NOALPHABLEND = 13,
    BSSM_LEAVES = 14,
    BSSM_FRONDS = 15,
    BSSM_AMBIENT = 16,
    BSSM_AMBIENT_G = 17,
    BSSM_AMBIENT_At = 18,
    BSSM_AMBIENT_GAt = 19,
    BSSM_AMBIENT_S = 20,
    BSSM_AMBIENT_SG = 21,
    BSSM_AMBIENT_SAt = 22,
    BSSM_AMBIENT_SGAt = 23,
    BSSM_AMBIENT_Sb = 24,
    BSSM_AMBDIFFTEX = 25,
    BSSM_AMBDIFFTEX_Vc = 26,
    BSSM_AMBDIFFTEX_G = 27,
    BSSM_AMBDIFFTEX_GVc = 28,
    BSSM_AMBDIFFTEX_Fg = 29,
    BSSM_AMBDIFFTEX_A = 30,
    BSSM_AMBDIFFTEX_AVc = 31,
    BSSM_AMBDIFFTEX_GA = 32,
    BSSM_AMBDIFFTEX_GAVc = 33,
    BSSM_AMBDIFFTEX_FgA = 34,
    BSSM_AMBDIFFTEX_GFgA = 35,
    BSSM_AMBDIFFTEX_S = 36,
    BSSM_AMBDIFFTEX_SVc = 37,
    BSSM_AMBDIFFTEX_SG = 38,
    BSSM_AMBDIFFTEX_SGVc = 39,
    BSSM_AMBDIFFTEX_SFg = 40,
    BSSM_AMBDIFFTEX_SA = 41,
    BSSM_AMBDIFFTEX_SAVc = 42,
    BSSM_AMBDIFFTEX_SGA = 43,
    BSSM_AMBDIFFTEX_SGAVc = 44,
    BSSM_AMBDIFFTEX_SFgA = 45,
    BSSM_AMBDIFFTEX_SGFgA = 46,
    BSSM_AMBDIFFTEX_Sb = 47,
    BSSM_AMBDIFFTEX_SbF = 48,
    BSSM_AMBDIFFDIRANDPT = 49,
    BSSM_AMBDIFFDIRANDPT_S = 50,
    BSSM_AMBDIFFDIRANDPT_Sb = 51,
    BSSM_AMBDIFFTEX_F = 52,
    BSSM_AMBDIFFTEX_FVc = 53,
    BSSM_AMBDIFFTEX_FG = 54,
    BSSM_AMBDIFFTEX_FGVc = 55,
    BSSM_AMBDIFFTEX_FA = 56,
    BSSM_AMBDIFFTEX_FAVc = 57,
    BSSM_AMBDIFFTEX_FFg = 58,
    BSSM_AMBDIFFTEX_FGA = 59,
    BSSM_AMBDIFFTEX_FGAVc = 60,
    BSSM_AMBDIFFTEX_FGFgA = 61,
    BSSM_AMBDIFFTEX_SF = 62,
    BSSM_AMBDIFFTEX_SFVc = 63,
    BSSM_AMBDIFFTEX_SFG = 64,
    BSSM_AMBDIFFTEX_SFGVc = 65,
    BSSM_AMBDIFFTEX_SFA = 66,
    BSSM_AMBDIFFTEX_SFAVc = 67,
    BSSM_AMBDIFFTEX_SFFg = 68,
    BSSM_AMBDIFFTEX_SFGA = 69,
    BSSM_AMBDIFFTEX_SFGAVc = 70,
    BSSM_AMBDIFFTEX_SFGFgA = 71,
    BSSM_LANDAD = 72,
    BSSM_LANDAD_Shp = 73,
    BSSM_AD2 = 74,
    BSSM_AD2_G = 75,
    BSSM_AD2_Px = 76,
    BSSM_AD2_GPx = 77,
    BSSM_AD2_Fg = 78,
    BSSM_AD2_S = 79,
    BSSM_AD2_SPx = 80,
    BSSM_AD2_SG = 81,
    BSSM_AD2_SGPx = 82,
    BSSM_AD2_SFg = 83,
    BSSM_AD2_Sb = 84,
    BSSM_AD2_Shp = 85,
    BSSM_AD2_GShp = 86,
    BSSM_AD2_PxShp = 87,
    BSSM_AD2_GPxShp = 88,
    BSSM_AD2_FgShp = 89,
    BSSM_AD2_SShp = 90,
    BSSM_AD2_SPxShp = 91,
    BSSM_AD2_SGShp = 92,
    BSSM_AD2_SGPxShp = 93,
    BSSM_AD2_SFgShp = 94,
    BSSM_AD2_SbShp = 95,
    BSSM_AD3 = 96,
    BSSM_AD3_G = 97,
    BSSM_AD3_Px = 98,
    BSSM_AD3_GPx = 99,
    BSSM_AD3_Fg = 100,
    BSSM_AD3_S = 101,
    BSSM_AD3_SPx = 102,
    BSSM_AD3_SG = 103,
    BSSM_AD3_SGPx = 104,
    BSSM_AD3_SFg = 105,
    BSSM_AD3_Sb = 106,
    BSSM_AD3_Shp = 107,
    BSSM_AD3_GShp = 108,
    BSSM_AD3_PxShp = 109,
    BSSM_AD3_GPxShp = 110,
    BSSM_AD3_FgShp = 111,
    BSSM_AD3_SShp = 112,
    BSSM_AD3_SPxShp = 113,
    BSSM_AD3_SGShp = 114,
    BSSM_AD3_SGPxShp = 115,
    BSSM_AD3_SFgShp = 116,
    BSSM_AD3_SbShp = 117,
    BSSM_ADT = 118,
    BSSM_ADT_Mn = 119,
    BSSM_ADT_G = 120,
    BSSM_ADT_Fg = 121,
    BSSM_ADT_Px = 122,
    BSSM_ADT_GPx = 123,
    BSSM_ADT_H = 124,
    BSSM_ADT_S = 125,
    BSSM_ADT_SG = 126,
    BSSM_ADT_SFg = 127,
    BSSM_ADT_SPx = 128,
    BSSM_ADT_SGPx = 129,
    BSSM_ADT_Sb = 130,
    BSSM_ADT_SH = 131,
    BSSM_ADT_Shp = 132,
    BSSM_ADT_MnShp = 133,
    BSSM_ADT_GShp = 134,
    BSSM_ADT_FgShp = 135,
    BSSM_ADT_PxShp = 136,
    BSSM_ADT_GPxShp = 137,
    BSSM_ADT_HShp = 138,
    BSSM_ADT_SShp = 139,
    BSSM_ADT_SGShp = 140,
    BSSM_ADT_SFgShp = 141,
    BSSM_ADT_SPxShp = 142,
    BSSM_ADT_SGPxShp = 143,
    BSSM_ADT_SbShp = 144,
    BSSM_ADT_SHShp = 145,
    BSSM_ADT2 = 146,
    BSSM_ADT2_G = 147,
    BSSM_ADT2_Fg = 148,
    BSSM_ADT2_Px = 149,
    BSSM_ADT2_GPx = 150,
    BSSM_ADT2_H = 151,
    BSSM_ADT2_S = 152,
    BSSM_ADT2_SG = 153,
    BSSM_ADT2_SFg = 154,
    BSSM_ADT2_SPx = 155,
    BSSM_ADT2_SGPx = 156,
    BSSM_ADT2_Sb = 157,
    BSSM_ADT2_SH = 158,
    BSSM_ADT2_Shp = 159,
    BSSM_ADT2_GShp = 160,
    BSSM_ADT2_FgShp = 161,
    BSSM_ADT2_PxShp = 162,
    BSSM_ADT2_GPxShp = 163,
    BSSM_ADT2_HShp = 164,
    BSSM_ADT2_SShp = 165,
    BSSM_ADT2_SGShp = 166,
    BSSM_ADT2_SFgShp = 167,
    BSSM_ADT2_SPxShp = 168,
    BSSM_ADT2_SGPxShp = 169,
    BSSM_ADT2_SbShp = 170,
    BSSM_ADT2_SHShp = 171,
    BSSM_ADTS = 172,
    BSSM_ADTS_G = 173,
    BSSM_ADTS_H = 174,
    BSSM_ADTS_Fg = 175,
    BSSM_ADTS_Px = 176,
    BSSM_ADTS_GPx = 177,
    BSSM_ADTS_S = 178,
    BSSM_ADTS_SG = 179,
    BSSM_ADTS_SH = 180,
    BSSM_ADTS_SFg = 181,
    BSSM_ADTS_SPx = 182,
    BSSM_ADTS_SGPx = 183,
    BSSM_ADTS_Sb = 184,
    BSSM_ADTS_Shp = 185,
    BSSM_ADTS_GShp = 186,
    BSSM_ADTS_HShp = 187,
    BSSM_ADTS_FgShp = 188,
    BSSM_ADTS_PxShp = 189,
    BSSM_ADTS_GPxShp = 190,
    BSSM_ADTS_SShp = 191,
    BSSM_ADTS_SGShp = 192,
    BSSM_ADTS_SHShp = 193,
    BSSM_ADTS_SFgShp = 194,
    BSSM_ADTS_SPxShp = 195,
    BSSM_ADTS_SGPxShp = 196,
    BSSM_ADTS_SbShp = 197,
    BSSM_ADTS2 = 198,
    BSSM_ADTS2_G = 199,
    BSSM_ADTS2_H = 200,
    BSSM_ADTS2_Fg = 201,
    BSSM_ADTS2_Px = 202,
    BSSM_ADTS2_GPx = 203,
    BSSM_ADTS2_S = 204,
    BSSM_ADTS2_SG = 205,
    BSSM_ADTS2_SH = 206,
    BSSM_ADTS2_SFg = 207,
    BSSM_ADTS2_SPx = 208,
    BSSM_ADTS2_SGPx = 209,
    BSSM_ADTS2_Sb = 210,
    BSSM_ADTS2_Shp = 211,
    BSSM_ADTS2_GShp = 212,
    BSSM_ADTS2_HShp = 213,
    BSSM_ADTS2_FgShp = 214,
    BSSM_ADTS2_PxShp = 215,
    BSSM_ADTS2_GPxShp = 216,
    BSSM_ADTS2_SShp = 217,
    BSSM_ADTS2_SGShp = 218,
    BSSM_ADTS2_SHShp = 219,
    BSSM_ADTS2_SFgShp = 220,
    BSSM_ADTS2_SPxShp = 221,
    BSSM_ADTS2_SGPxShp = 222,
    BSSM_ADTS2_SbShp = 223,
    BSSM_ADTS_ONELIGHT = 224,
    BSSM_ADTS_DIRANDPT = 225,
    BSSM_DIFFUSEDIR = 226,
    BSSM_DIFFUSEPT = 227,
    BSSM_DIFFUSEDIR_S = 228,
    BSSM_DIFFUSEPT_S = 229,
    BSSM_DIFFUSEDIR_Sb = 230,
    BSSM_DIFFUSEPT_Sb = 231,
    BSSM_DIFFUSEPT2 = 232,
    BSSM_DIFFUSEPT2_Fg = 233,
    BSSM_DIFFUSEPT2_Px = 234,
    BSSM_DIFFUSEPT2_S = 235,
    BSSM_DIFFUSEPT2_SFg = 236,
    BSSM_DIFFUSEPT2_SPx = 237,
    BSSM_DIFFUSEPT2_Sb = 238,
    BSSM_DIFFUSEPT2_Shp = 239,
    BSSM_DIFFUSEPT2_FgShp = 240,
    BSSM_DIFFUSEPT2_PxShp = 241,
    BSSM_DIFFUSEPT2_SShp = 242,
    BSSM_DIFFUSEPT2_SFgShp = 243,
    BSSM_DIFFUSEPT2_SPxShp = 244,
    BSSM_DIFFUSEPT2_SbShp = 245,
    BSSM_DIFFUSEPT3 = 246,
    BSSM_DIFFUSEPT3_Fg = 247,
    BSSM_DIFFUSEPT3_Px = 248,
    BSSM_DIFFUSEPT3_S = 249,
    BSSM_DIFFUSEPT3_SFg = 250,
    BSSM_DIFFUSEPT3_SPx = 251,
    BSSM_DIFFUSEPT3_Sb = 252,
    BSSM_DIFFUSEPT3_Shp = 253,
    BSSM_DIFFUSEPT3_FgShp = 254,
    BSSM_DIFFUSEPT3_PxShp = 255,
    BSSM_DIFFUSEPT3_SShp = 256,
    BSSM_DIFFUSEPT3_SFgShp = 257,
    BSSM_DIFFUSEPT3_SPxShp = 258,
    BSSM_DIFFUSEPT3_SbShp = 259,
    BSSM_TEXTURE = 260,
    BSSM_TEXTURE_Fg = 261,
    BSSM_TEXTURE_H = 262,
    BSSM_TEXTURE_S = 263,
    BSSM_TEXTURE_Vc = 264,
    BSSM_TEXTURE_SVc = 265,
    BSSM_TEXTURE_SFg = 266,
    BSSM_TEXTURE_Sb = 267,
    BSSM_TEXTURE_SH = 268,
    BSSM_TEXTURE_Px = 269,
    BSSM_TEXTURE_SPx = 270,
    BSSM_SPECULARDIR = 271,
    BSSM_SPECULARPT = 272,
    BSSM_SPECULARDIR_S = 273,
    BSSM_SPECULARPT_S = 274,
    BSSM_2x_SPECULARDIR = 277,
    BSSM_2x_SPECULARDIR_H = 278,
    BSSM_2x_SPECULARDIR_Px = 279,
    BSSM_2x_SPECULARDIR_S = 280,
    BSSM_2x_SPECULARDIR_SH = 281,
    BSSM_2x_SPECULARDIR_SPx = 282,
    BSSM_2x_SPECULARDIR_Sb = 283,
    BSSM_2x_SPECULARDIR_Shp = 284,
    BSSM_2x_SPECULARDIR_HShp = 285,
    BSSM_2x_SPECULARDIR_PxShp = 286,
    BSSM_2x_SPECULARDIR_SShp = 287,
    BSSM_2x_SPECULARDIR_SHShp = 288,
    BSSM_2x_SPECULARDIR_SPxShp = 289,
    BSSM_2x_SPECULARDIR_SbShp = 290,
    BSSM_2x_SPECULARPT = 291,
    BSSM_2x_SPECULARPT_H = 292,
    BSSM_2x_SPECULARPT_Px = 293,
    BSSM_2x_SPECULARPT_S = 294,
    BSSM_2x_SPECULARPT_SH = 295,
    BSSM_2x_SPECULARPT_SPx = 296,
    BSSM_2x_SPECULARPT_Sb = 297,
    BSSM_3XOCCLUSION = 298,
    BSSM_3XLIGHTING = 301,
    BSSM_3XLIGHTING_S = 302,
    BSSM_3XLIGHTING_HAIR = 303,
    BSSM_3XLIGHTING_Px = 304,
    BSSM_3XLIGHTING_Fg = 305,
    BSSM_3XLIGHTING_SFg = 306,
    BSSM_3XLIGHTING_G = 307,
    BSSM_3XLIGHTING_SG = 308,
    BSSM_3XLIGHTING_Vc = 309,
    BSSM_3XLIGHTING_VcS = 310,
    BSSM_3XLIGHTING_VcPx = 311,
    BSSM_3XLIGHTING_VcG = 312,
    BSSM_3XLIGHTING_VcSG = 313,
    BSSM_3XLIGHTING_Shp = 314,
    BSSM_3XLIGHTING_SShp = 315,
    BSSM_3XLIGHTING_HAIRShp = 316,
    BSSM_3XLIGHTING_PxShp = 317,
    BSSM_3XLIGHTING_FgShp = 318,
    BSSM_3XLIGHTING_SFgShp = 319,
    BSSM_3XLIGHTING_GShp = 320,
    BSSM_3XLIGHTING_SGShp = 321,
    BSSM_3XLIGHTING_VcShp = 322,
    BSSM_3XLIGHTING_VcSShp = 323,
    BSSM_3XLIGHTING_VcPxShp = 324,
    BSSM_3XLIGHTING_VcGShp = 325,
    BSSM_3XLIGHTING_VcSGShp = 326,
    BSSM_3XENVMAP = 327,
    BSSM_3XENVMAP_W = 328,
    BSSM_3XENVMAP_Vc = 329,
    BSSM_3XENVMAP_WVc = 330,
    BSSM_3XENVMAP_S = 331,
    BSSM_3XENVMAP_SVc = 332,
    BSSM_3XENVMAP_EYE = 333,
    BSSM_3XLIGHTING_SIMPLESHADOW = 334,
    BSSM_3XLIGHTING_SIMPLESHADOW_Vc = 335,
    BSSM_3XLIGHTING_SIMPLESHADOW_S = 336,
    BSSM_3XLIGHTING_SIMPLESHADOW_VcS = 337,
    BSSM_3XDECAL = 338,
    BSSM_3XDECAL_A = 339,
    BSSM_3XDEPTHMAP = 340,
    BSSM_3XDEPTHMAP_S = 341,
    BSSM_3XRENDERNORMALS = 342,
    BSSM_3XRENDERNORMALS_S = 343,
    BSSM_3XRENDERNORMALS_FIRE = 344,
    BSSM_3XRENDERNORMALS_CLEAR = 345,
    BSSM_3XRENDERNORMALS_CLEAR_S = 346,
    BSSM_3XLOCALMAP = 347,
    BSSM_3XLOCALMAP_S = 348,
    BSSM_3XLOCALMAP_CLEAR = 349,
    BSSM_3XTEXEFFECT = 350,
    BSSM_3XTEXEFFECT_S = 351,
    BSSM_RENDERNORMALS = 352,
    BSSM_RENDERNORMALS_S = 353,
    BSSM_RENDERNORMALS_FIRE = 354,
    BSSM_RENDERNORMALS_CLEAR = 355,
    BSSM_RENDERNORMALS_CLEAR_S = 356,
    BSSM_LOCALMAP = 357,
    BSSM_LOCALMAP_S = 358,
    BSSM_LOCALMAP_CLEAR = 359,
    BSSM_LANDDIFF = 360,
    BSSM_LAND2xDIFF = 361,
    BSSM_LAND2xSPECDIR = 362,
    BSSM_LAND2xSPECDIR_Shp = 363,
    BSSM_LAND2xSPEC = 364,
    BSSM_LAND_G = 365,
    BSSM_LANDAD_A = 366,
    BSSM_LANDAD_AShp = 367,
    BSSM_LAND_GA = 368,
    BSSM_LANDDIFF_A = 369,
    BSSM_LAND2xDIFF_A = 370,
    BSSM_LAND2xSPECDIR_A = 371,
    BSSM_LAND2xSPEC_A = 372,
    BSSM_LAND2xSPECDIR_AShp = 373,
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.0/1.1 have no LANDLO_A pass; the passes after it count on from it.
    BSSM_LANDLO_A = 374,
#endif
    BSSM_2x_SIMPLESHADOW,
    BSSM_2x_SIMPLESHADOW_S,
    BSSM_2x_SIMPLESHADOW_LAND,
    BSSM_2x_SIMPLESHADOW_Sb,
    BSSM_ADT_Sbb,
    BSSM_WATER_LOD,
    BSSM_SKYBASEPRE,
    BSSM_PARTICLE,
    BSSM_BOLT,
    BSSM_ENVMAP,
    BSSM_ENVMAP_Vc,
    BSSM_ENVMAP_S,
    BSSM_ENVMAP_SVc,
    BSSM_2x_ENVMAP,
    BSSM_2x_ENVMAP_S,
    BSSM_2x_ENVMAP_W,
    BSSM_2x_ENVMAP_EYE,
    BSSM_GEOMDECAL,
    BSSM_GEOMDECAL_S,
    BSSM_DECAL,
    BSSM_DECAL_A,
    BSSM_TEXEFFECT,
    BSSM_TEXEFFECT_S,
    BSSM_2x_TEXEFFECT,
    BSSM_2x_TEXEFFECT_S,
    BSSM_FOG,
    BSSM_FOG_A,
    BSSM_FOG_S,
    BSSM_FOG_SA,
    BSSM_FOG_Sb,
    BSSM_GRASS,
    BSSM_GRASSPT,
    BSSM_GRASS_SIMPLESHADOW,
    BSSM_WATER_WADING,
    BSSM_WATER,
    BSSM_WATER_LAVA,
    BSSM_PRECIPITATION_RAIN,
    BSSM_SKYBASEPOST,
    BSSM_SELFILLUM_SKY,
    BSSM_SELFILLUMALPHA,
    BSSM_SELFILLUMALPHA_S,
    BSSM_SHADOWVOLUME_BACK,
    BSSM_SHADOWVOLUME_FRONT,
    BSSM_SHADOWVOLUME_WIRE,
#endif
};
// Entries of the ShadowLightShader pass array (and the clear/release loops over it): the Xbox enum has
// three more passes.
#ifdef XENON
#define BSSM_SHADOWLIGHT_PASS_COUNT 422
#elif OBLIVION_VERSION >= OBLIVION_1_2_0214
#define BSSM_SHADOWLIGHT_PASS_COUNT 419
#else
// 1.2 change: pass 0x176 (BSSM_LANDLO_A) was added.
#define BSSM_SHADOWLIGHT_PASS_COUNT 418
#endif

// Entries of the ShadowLightShader pixel shader table (ShadowLightShader::pPixelShader).
#ifdef XENON
// Xbox 360 only: four fewer pixel shaders.
#define SHADOWLIGHT_PIXEL_SHADER_COUNT 125
#else
#define SHADOWLIGHT_PIXEL_SHADER_COUNT 129
#endif

// First pass of the lit (blended second-pass) range tested by ParallaxShader::UpdatePipeline; the range
// ends at BSSM_FOG_S on both, but the Xbox enum orders the passes differently.
#ifdef XENON
#define BSSM_LIT_PASS_FIRST BSSM_LANDAD_Shp
#else
#define BSSM_LIT_PASS_FIRST BSSM_AMBDIFFDIRANDPT_Sb
#endif

// Bethesda's shader-property hierarchy.
// Type location src: FNV PDB.
// CLASS BSShaderProperty. Name src: EXE
class BSShaderProperty : public NiShadeProperty
{
    friend class BSShaderPPLightingProperty;
    friend class QueuedTree;
    friend class BSTreeModel;
    friend class BSFaceGenManager;
    friend class BipedAnim;
    friend class MiddleHighProcess;
    friend class BSShaderAccumulator;
    friend class DistantLODGroup;
    friend class DistantLODShader;
    friend class HairShader;
    friend class Lighting30Shader;
    friend class NiBSLODNode;
    friend class ParallaxShader;
    friend class PrecipitationShader;
    friend class ShadowLightShader;
    friend class ShadowSceneLight;
    friend class ShadowSceneNode;
    friend class SpeedTreeBranchShader;
    friend class TallGrassGroup;
    friend class TallGrassShader;
    friend class TerrainLODQuadLoadTask;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    friend class TESTerrainLODQuad; // 1.0/1.1 BuildMesh sets up the quad mesh itself
#endif
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E2430 XB1.2.1 ? PC1.2 0x007F1430 PC1.1 0x008865A0 PC1.0 0x00888110 XB1.0 ?.
    void SetAlpha(float afAlpha);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum EShaderPropertyFlag
    {
        BSSP_SPECULAR = 1,
        BSSP_SKINNED = 2,
        BSSP_LOWDETAIL = 4,
        BSSP_MULTITEXTURE = 8,
        BSSP_MULTISPECULAR = 16,
        BSSP_SINGLEPASS = 32,
        BSSP_ALPHA = 64,
        BSSP_ENVMAP = 128,
        BSSP_ALPHATEX = 256,
        BSSP_GROUPALPHA = 512,
        BSSP_FREEFLAG = 10,
        BSSP_SCENEGRAPH = 16777216,
    };
    // One draw of a geometry with a pass enum and its lights.
    // Type location src: FNV PDB.
    // CLASS BSShaderProperty::RenderPass. Name src: EXE
    class RenderPass
    {
    public:
        // Variadic: the light pointers follow the max-light count.
        // FUNCTION PC1.2.1 0x007E2370 XB1.2.1 0x826FD508 PC1.2 0x007F1370 PC1.1 0x00886500 PC1.0 0x00888070 XB1.0 ?.
        RenderPass(NiGeometry* apGeometry, UInt16 ausPassEnum, UInt8 aucAccumulationHint,
            UInt8 aucMaxNumLights, ...);
        // FUNCTION PC1.2.1 0x007E2400 XB1.2.1 0x826FD5A0 PC1.2 0x007F1400 PC1.1 0x00886570 PC1.0 0x008880E0 XB1.0 ?.
        ~RenderPass();

        NiGeometry* pGeometry;          // 00. Name src: FNV PDB
        UInt16 usPassEnum;              // 04. Name src: FNV PDB
        UInt8 eAccumulationHint;       // 06. Name src: FNV PDB
        bool bFirstPass;                  // 07. Name src: FNV PDB
        UInt8 ucMaxNumLights;           // 08. Name src: FNV PDB
        UInt8 ucNumLights;              // 09. Name src: FNV PDB
        UInt8 ucPad0A;                  // 0A. Name src: inferred
        UInt8 ucExtraParam;                  // 0B. Name src: FNV PDB
        ShadowSceneLight** ppSceneLights; // 0C. Name src: FNV PDB
    };
    typedef NiTPointerList<RenderPass*> RenderPassList;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E26F0 XB1.2.1 0x826FD968 PC1.2 0x007F1710 PC1.1 0x008868E0 PC1.0 0x00888450 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007E27F0 XB1.2.1 0x826FDA38 PC1.2 0x007F1810 PC1.1 0x008867F0 PC1.0 0x00888550 XB1.0 ?.
    BSShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E2CB0 XB1.2.1 0x826FE0E0 PC1.2 0x007F1CD0 PC1.1 0x00886AE0 PC1.0 0x00888A60 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E28E0 XB1.2.1 0x826FDB50 PC1.2 0x007F1900 PC1.1 0x00886B90 PC1.0 0x00888660 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Whether the property carries lighting state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType() { return 0; }
    // Prepares the property for a geometry it was attached to.
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry) { return false; }
    // Builds (once per mode and key) and returns the passes to draw.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E2700 XB1.2.1 0x826FD978 PC1.2 0x007F1720 PC1.1 0x008869F0 PC1.0 0x00888460 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeometry, SInt32 aiEnabledPasses, UInt32* apuiPassCount,
        bool abUpdateList);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B22E0 XB1.2.1 ? PC1.2 0x007C0E80 PC1.1 0x0084CDB0 PC1.0 0x008561B0 XB1.0 ?.
    virtual UInt16 GetNumberofPasses(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007B22F0 XB1.2.1 ? PC1.2 F0x004B9C00 PC1.1 F0x004B11E0 PC1.0 F0x004B1380 XB1.0 ?.
    virtual RenderPassList* GetSIBlockRenderPasses() { return &pSIBlockRenderPassList; }
    // FUNCTION PC1.2.1 0x007E2650 XB1.2.1 0x826FD8D0 PC1.2 0x007F1670 PC1.1 0x00886900 PC1.0 0x00888360 XB1.0 ?.
    virtual ~BSShaderProperty();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E24C0 XB1.2.1 0x826FD680 PC1.2 0x007F14E0 PC1.1 0x00886640 PC1.0 0x008881B0 XB1.0 ?.
    void ClearRenderPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFlag(UInt32 auiMask) { return (ulFlags & auiMask) > 0; }
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00434980 XB1.2.1 ? PC1.2 0x00434850 PC1.1 0x004325F0 PC1.0 0x004326A0 XB1.0 ?.
    void SetFlag(UInt32 aiFlag, bool abSetFlag)
    {
        if (abSetFlag)
            ulFlags |= aiFlag;
        else
            ulFlags &= ~aiFlag;
        iLastRenderPassState = 0;
    }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085AAC0 XB1.2.1 0x82763FF8 PC1.2 0x00869EF0 PC1.1 0x009007B0 PC1.0 0x00900590 XB1.0 ?.
    void AddDepthMapPass_2x(NiGeometry* apGeometry, bool abFirst, bool abSecond);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085ABD0 XB1.2.1 0x82764148 PC1.2 0x0086A000 PC1.1 0x009008E0 PC1.0 0x009006C0 XB1.0 ?.
    void AddLocalMapPass_2x(NiGeometry* apGeometry, bool abFirst, bool abSecond);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00853580 XB1.2.1 0x8275C310 PC1.2 0x008629B0 PC1.1 0x00902CE0 PC1.0 0x00902B10 XB1.0 ?.
    void AddAmbDiffDirAndPtPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abTreeBranch);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00853720 XB1.2.1 0x8275C478 PC1.2 0x00862B50 PC1.1 0x00902E80 PC1.0 0x00902CB0 XB1.0 ?.
    void AddDiffusePass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abPointLight, bool abMultitexture, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00853DC0 XB1.2.1 0x8275CAD0 PC1.2 0x008631F0 PC1.1 0x00903540 PC1.0 0x00903370 XB1.0 ?.
    void AddSpecularPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abPointLight, UInt32 abMultitexture, UInt32 abBaseSpecular, UInt32 abDecalSpecular, UInt32 abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00853F80 XB1.2.1 0x8275CC80 PC1.2 0x008633B0 PC1.1 0x00903700 PC1.0 0x00903530 XB1.0 ?.
    void AddEnvmapPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abVertexColors);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00854190 XB1.2.1 0x8275CE28 PC1.2 0x008635C0 PC1.1 0x00903900 PC1.0 0x00903730 XB1.0 ?.
    void AddFogPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abTreeBranch, bool abAlphaBlend);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00854CD0 XB1.2.1 0x8275D918 PC1.2 0x00864100 PC1.1 0x00904430 PC1.0 0x00904260 XB1.0 ?.
    void AddRenderNormalsPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abRefractionFire);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00854E90 XB1.2.1 0x8275DA70 PC1.2 0x008642C0 PC1.1 0x009045E0 PC1.0 0x00904410 XB1.0 ?.
    void AddZOnlyPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00854FF0 XB1.2.1 0x8275DB70 PC1.2 0x00864420 PC1.1 0x00904730 PC1.0 0x00904560 XB1.0 ?.
    void AddSelfIllumAlphaPass(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, bool abAlt, UInt32 auiUnused);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00853970 XB1.2.1 0x8275C6D8 PC1.2 0x00862DA0 PC1.1 0x009030C0 PC1.0 0x00902EF0 XB1.0 ?.
    void AddTexturePass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abMultitexture, bool abFacegenBlend, bool abVertexColors, bool abTreeBranch, bool abHair);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00859720 XB1.2.1 0x82762A40 PC1.2 0x00868B50 PC1.1 0x008FF4D0 PC1.0 0x008FF2B0 XB1.0 ?.
    void AddTexturePass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abMultitexture, bool abFacegenBlend, bool abVertexColors, bool abTreeBranch, bool abProjShadow, bool abParallax, bool abHair);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085A010 XB1.2.1 ? PC1.2 0x00869440 PC1.1 0x008FFDA0 PC1.0 0x008FFB80 XB1.0 ?.
    void AddEnvmapPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abEyeReflect, bool abWindowReflect);
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 0x0085A200 XB1.2.1 0x82763568 PC1.2 0x00869630 PC1.1 0x008FFF70 PC1.0 0x008FFD50 XB1.0 ?.
    void AddDecalPasses(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abAlphaTest, SInt32 aiRepeat);
    // Name src: FNV PDB. Args src: inferred.
    // FUNCTION PC1.2.1 0x00855170 XB1.2.1 ? PC1.2 0x008645A0 PC1.1 0x009048B0 PC1.0 0x009046E0 XB1.0 ?.
    void AddSelfIllumAlphaBlockPass(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, bool abSkinned);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00859160 XB1.2.1 0x82762460 PC1.2 0x00868590 PC1.1 0x008FEF20 PC1.0 0x008FED00 XB1.0 ?.
    void AddDiffusePt2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abFacegenBlend, bool abMultitexture, bool abParallax, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00859430 XB1.2.1 0x82762740 PC1.2 0x00868860 PC1.1 0x008FF1E0 PC1.0 0x008FEFC0 XB1.0 ?.
    void AddDiffusePt3Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, ShadowSceneLight* apLight3, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abFacegenBlend, bool abMultitexture, bool abParallax, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085ACC0 XB1.2.1 0x82764240 PC1.2 0x0086A0F0 PC1.1 0x009009F0 PC1.0 0x009007D0 XB1.0 ?.
    void AddTextureEffectPass_2x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00852150 XB1.2.1 0x8275AAF8 PC1.2 0x00861580 PC1.1 0x00901930 PC1.0 0x00901760 XB1.0 ?.
    void AddAmbientPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abAlphaTest, bool abGlowMap, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00852470 XB1.2.1 0x8275AE60 PC1.2 0x008618A0 PC1.1 0x00901C30 PC1.0 0x00901A60 XB1.0 ?.
    void AddAmbDiffTexPass_1x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abAlphaTest, bool abGlowMap, bool abFacegenBlend, bool abFog, bool abVertexColors, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00855E80 XB1.2.1 0x8275EEC0 PC1.2 0x008652B0 PC1.1 0x008FBD40 PC1.0 0x008FBB20 XB1.0 ?.
    void AddAmbDiff2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00856510 XB1.2.1 0x8275F530 PC1.2 0x00865940 PC1.1 0x008FC3A0 PC1.0 0x008FC180 XB1.0 ?.
    void AddAmbDiff3Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, ShadowSceneLight* apLight3, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00856D60 XB1.2.1 0x8275FD20 PC1.2 0x00866190 PC1.1 0x008FCBC0 PC1.0 0x008FC9A0 XB1.0 ?.
    void AddAmbDiffTexPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abModelSpaceNormals, bool abTreeBranch, bool abTreeBillboard, bool abHair);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00857750 XB1.2.1 0x82760808 PC1.2 0x00866B80 PC1.1 0x008FD580 PC1.0 0x008FD360 XB1.0 ?.
    void AddAmbDiffTex2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008580E0 XB1.2.1 0x82761240 PC1.2 0x00867510 PC1.1 0x008FDEE0 PC1.0 0x008FDCC0 XB1.0 ?.
    void AddAmbDiffTexSpecularPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008588E0 XB1.2.1 0x82761B28 PC1.2 0x00867D10 PC1.1 0x008FE6C0 PC1.0 0x008FE4A0 XB1.0 ?.
    void AddAmbDiffTexSpecular2Pass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, ShadowSceneLight* apLight2, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abGlowMap, bool abFacegenBlend, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00859880 XB1.2.1 0x82762B70 PC1.2 0x00868CB0 PC1.1 0x008FF620 PC1.0 0x008FF400 XB1.0 ?.
    void AddSpecularPass_2x(NiGeometry* apGeometry, ShadowSceneLight* apLight1, UInt16* apCount, bool abAdd, UInt8* apHint, bool abSkinned, bool abMultitexture, bool abProjShadow, bool abParallax, bool abTreeBranch, bool abHair);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00854B70 XB1.2.1 0x8275D818 PC1.2 0x00863FA0 PC1.1 0x009042D0 PC1.0 0x00904100 XB1.0 ?.
    void AddTextureEffectPass_1x(NiGeometry* apGeometry, UInt16* apCount, bool abAdd, UInt8* apFlag, bool abAlt);

protected:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E2490 XB1.2.1 0x826FD630 PC1.2 0x007F1490 PC1.1 0x00886600 PC1.0 0x00888170 XB1.0 ?.
    void CopyMembers(BSShaderProperty* apDest, NiCloningProcess& arCloning);

    UInt32 ulFlags;                     // 1C. Name src: OR PDB
    float fAlpha;                       // 20. Name src: OR PDB
public:
    SInt32 iLastRenderPassState;       // 24 (mode << 8) | key. Name src: EXE
    RenderPassList pRenderPassList;     // 28. Name src: FNV PDB
    RenderPassList pDepthMapRenderPassList;     // 38 mode 5. Name src: FNV PDB
    RenderPassList pLocalMapRenderPassList;     // 48 mode 6. Name src: FNV PDB
    RenderPassList pSIBlockRenderPassList;     // 58. Name src: FNV PDB
    UInt32 uiObjectType;                     // 68. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAlpha() const { return fAlpha; }
};

// A projected decal on a lit geometry.
// Type location src: inferred.
// CLASS DECAL_DATA. Name src: OR PDB
struct DECAL_DATA
{
    // FUNCTION PC1.2.1 0x0056C0F0 XB1.2.1 0x822C5CD0 PC1.2 0x0056C010 PC1.1 0x0055F690 PC1.0 0x0055FC80 XB1.0 ?.
    ~DECAL_DATA();

    NiPointer<NiSourceTexture> spDecalTexture;  // 00. Name src: OR PDB
    SInt32 iGeometryIndex;                      // 04. Name src: OR PDB
    NiTransform pProjection;                    // 08. Name src: OR PDB
    UInt32 iDestFormID;                         // 3C reference the decal is on. Name src: OR PDB
    float fTimer;                               // 40. Name src: OR PDB
    UInt8 cSubTexture;                          // 44. Name src: OR PDB
    UInt8 pad45[3];                             // 45. Name src: inferred
    NiPointer<BSShaderLightingProperty> spShaderProp; // 48. Name src: OR PDB
};

// Type location src: inferred.
// CLASS BSShaderLightingProperty. Name src: EXE
class BSShaderLightingProperty : public BSShaderProperty
{
public:
    // GLOBAL PC1.2.1 0x00B4616C XB1.2.1 ? PC1.2 0x00BA1CEC PC1.1 0x00B6C220 PC1.0 0x00B52268 XB1.0 ?. Name src: OR PDB
    static NiColorA pHairTint;
    // GLOBAL PC1.2.1 0x00B46498 XB1.2.1 0x82A8A910 PC1.2 0x00BA2018 PC1.1 0x00B6C248 PC1.0 0x00B52290 XB1.0 ?. Name src: FNV PDB
    static NiColorA pShaderLightConstants[35];
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007EE4E0 XB1.2.1 0x82706BD0 PC1.2 0x007FD730 PC1.1 0x0088F820 PC1.0 0x008804A0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007EE440 XB1.2.1 0x82706B40 PC1.2 0x007FD690 PC1.1 0x0088F780 PC1.0 0x00880400 XB1.0 ?.
    BSShaderLightingProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ECB10 XB1.2.1 0x82704F80 PC1.2 0x007FBD10 PC1.1 0x0088DE00 PC1.0 0x0087EA80 XB1.0 ?.
    void CopyMembers(BSShaderLightingProperty* apDest, NiCloningProcess& arCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED640 XB1.2.1 0x82705088 PC1.2 0x007FC840 PC1.1 0x0088EBB0 PC1.0 0x0087F870 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EE5D0 XB1.2.1 0x82706BE0 PC1.2 0x007FD820 PC1.1 0x0088F940 PC1.0 0x008805C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType() { return 1; }
    // Counts the lights whose state word is not 0xFF.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED5D0 XB1.2.1 0x82704FF0 PC1.2 0x007FC7D0 PC1.1 0x0088EB40 PC1.0 0x0087F800 XB1.0 ?.
    UInt16 GetNumberofActiveLights();
    // Counts the lights that have a shadow slot and are not shadow casters.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED600 XB1.2.1 0x82705038 PC1.2 0x007FC800 PC1.1 0x0088EB70 PC1.0 0x0087F830 XB1.0 ?.
    UInt16 GetNumberofActiveNonShadowLights();
    // Rewinds the decal iteration and returns the first decal (or 0).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007EE1D0 XB1.2.1 0x827051D0 PC1.2 0x007FD3D0 PC1.1 0x0088F5D0 PC1.0 0x00880290 XB1.0 ?.
    DECAL_DATA* GetFirstDecal();
    // Returns the decal under the cursor and advances it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007EE1F0 XB1.2.1 ? PC1.2 0x007FD3F0 PC1.1 0x0088F600 PC1.0 0x008802C0 XB1.0 ?.
    DECAL_DATA* GetNextDecal();
    // Removes a light and clears the cached pass state.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EE720 XB1.2.1 0x82706D98 PC1.2 0x007FD970 PC1.1 0x0088FAC0 PC1.0 0x00880740 XB1.0 ?.
    void RemoveLight(ShadowSceneLight* apSSLight);
    // Removes a decal and clears the cached pass state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007EE740 XB1.2.1 0x82706E58 PC1.2 0x007FD990 PC1.1 0x0088FAF0 PC1.0 0x00880770 XB1.0 ?.
    void RemoveDecal(DECAL_DATA* apDecal);
    // Light sorting helper; see the definition.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ECC60 XB1.2.1 0x82705228 PC1.2 0x007FBE60 PC1.1 0x0088E1A0 PC1.0 0x0087EE60 XB1.0 ?.
    bool IsAttachedToLight(ShadowSceneLight* apTarget, const NiBound* apSphere, NiTListItem<ShadowSceneLight*>** appFarther);
    // Inserts a light into the distance-sorted list.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007EE330 XB1.2.1 0x82706008 PC1.2 0x007FD530 PC1.1 0x0088F660 PC1.0 0x008802E0 XB1.0 ?.
    void AttachLight(ShadowSceneLight* apLight, const NiBound* apSphere);
    // Appends a decal to the decal list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007EE3E0 XB1.2.1 0x82706A88 PC1.2 0x007FD5E0 PC1.1 0x0088F730 PC1.0 0x008803B0 XB1.0 ?.
    void AddDecal(DECAL_DATA* apDecal);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ECEC0 XB1.2.1 0x82705500 PC1.2 0x007FC0C0 PC1.1 0x0088E3B0 PC1.0 0x0087F070 XB1.0 ?.
    void ResortLights(NiBound* apSphere);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007ED160 XB1.2.1 0x82704F88 PC1.2 0x007FC360 PC1.1 0x0088E620 PC1.0 0x0087F2E0 XB1.0 ?.
    ShadowSceneLight* GetFirstLight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007ED180 XB1.2.1 ? PC1.2 0x007FC380 PC1.1 0x0088E650 PC1.0 0x0087F310 XB1.0 ?.
    ShadowSceneLight* GetNextLight();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED5C0 XB1.2.1 0x82704FE0 PC1.2 0x007FC7C0 PC1.1 0x0088EB30 PC1.0 0x0087F7F0 XB1.0 ?.
    UInt16 GetNumberofLights();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED2A0 XB1.2.1 0x82705A30 PC1.2 0x007FC4A0 PC1.1 0x0088E7A0 PC1.0 0x0087F460 XB1.0 ?.
    ShadowSceneLight* GetFirstActiveNonShadowLight();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED1A0 XB1.2.1 0x82705878 PC1.2 0x007FC3A0 PC1.1 0x0088E670 PC1.0 0x0087F330 XB1.0 ?.
    ShadowSceneLight* GetFirstActiveLight();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED3B0 XB1.2.1 0x82705C00 PC1.2 0x007FC5B0 PC1.1 0x0088E8E0 PC1.0 0x0087F5A0 XB1.0 ?.
    ShadowSceneLight* GetNextActiveLight();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED4B0 XB1.2.1 0x82705DF8 PC1.2 0x007FC6B0 PC1.1 0x0088EA00 PC1.0 0x0087F6C0 XB1.0 ?.
    ShadowSceneLight* GetNextActiveNonShadowLight();
    // FUNCTION PC1.2.1 0x007EE4F0 XB1.2.1 0x82706F20 PC1.2 0x007FD740 PC1.1 0x0088F830 PC1.0 0x008804B0 XB1.0 ?.
    virtual ~BSShaderLightingProperty();

    NiTPointerList<ShadowSceneLight*> kLights;  // 6C. Name src: inferred
    NiTListItem<ShadowSceneLight*>* pLightIter; // 7C. Name src: inferred
    NiTPointerList<DECAL_DATA*> kDecals;        // 80. Name src: inferred
    NiTListItem<DECAL_DATA*>* pDecalIter;       // 90 (name inferred; decal counterpart of pLightIter). Name src: inferred
    float fForcedDarkness;                               // 94. Name src: FNV PDB
    UInt32 uiReferenceID;                       // 98. Name src: FNV PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetReferenceID() const { return uiReferenceID; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ED6C0 XB1.2.1 0x82706078 PC1.2 0x007FC8C0 PC1.1 0x0088EC20 PC1.0 0x0087F8E0 XB1.0 ?.
    static void SetLight1x2x(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale);
};

// CLASS BSShaderPPLightingProperty. Name src: EXE
class NiAdditionalGeometryData;
// Type location src: inferred.
class BSShaderPPLightingProperty : public BSShaderLightingProperty
{
public:
    // Script refraction power, clamped to 0..10 and normalized.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C8480 XB1.2.1 ? PC1.2 0x007D71A0 PC1.1 0x00870B00 PC1.0 0x008708F0 XB1.0 ?.
    float GetRefractionPower();
#ifdef VIBLIVION
    bool WantsAutoParallax(NiGeometry* apGeometry, const char* apMaterial);
#endif
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum EPPShaderPropertyFlag
    {
        PPLSP_FLAG_FACEGENBLEND = 1024,
        PPLSP_FLAG_PARALLAX = 2048,
        PPLSP_FLAG_MODELSPACENORMALS = 4096,
        PPLSP_FLAG_NOPROJSHADOW = 8192,
        PPLSP_FLAG_LANDSCAPE = 16384,
        PPLSP_FLAG_REFRACTION = 32768,
        PPLSP_FLAG_REFRACTION_FIRE = 65536,
        PPLSP_FLAG_EYEREFLECT = 131072,
        PPLSP_FLAG_HAIR = 262144,
        PPLSP_FLAG_DYNAMICALPHA = 524288,
        PPLSP_FLAG_LOCALMAP_CLEAR = 1048576,
        PPLSP_FLAG_ARMORREFLECT = 2097152,
        PPLSP_FLAG_BILLBOARDTREE = 4194304,
        PPLSP_FLAG_SHADOWFRUSTUM = 8388608,
        PPLSP_FREEFLAG = 24,
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007D7710 XB1.2.1 0x826F30D8 PC1.2 0x007E6740 PC1.1 0x0087B850 PC1.0 0x0087B680 XB1.0 ?.
    NiDeclareRTTI;
    // Fill/rim colour state for texture effects.
    // Type location src: inferred.
    // CLASS BSShaderPPLightingProperty::TextureEffectData. Name src: OR PDB
    class TextureEffectData : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 0x007D78A0 XB1.2.1 ? PC1.2 0x007E68E0 PC1.1 0x0087B9C0 PC1.0 0x0087B7F0 XB1.0 ?.
        TextureEffectData();
        // FUNCTION PC1.2.1 0x007D79C0 XB1.2.1 0x826F2D90 PC1.2 0x007E6A00 PC1.1 0x0087BAD0 PC1.0 0x0087B900 XB1.0 ?.
        virtual ~TextureEffectData();

        // Field names inferred from the blend states they feed;
        NiPointer<NiTexture> spTexture;     // 08. Name src: FNV PDB
        NiColorA CurrentFillColor;          // 0C. Name src: OR PDB
        NiColorA CurrentRimColor;           // 1C. Name src: OR PDB
        NiColorA FillColor;                 // 2C. Name src: OR PDB
        NiColorA RimColor;                  // 3C. Name src: OR PDB
        float fTextureUOffset;      // 4C. Name src: FNV PDB
        float fTextureVOffset;      // 50. Name src: FNV PDB
        float fEdgeExponent;        // 54. Name src: FNV PDB
        float fBoundDiameter;       // 58. Name src: FNV PDB
        UInt32 eSrcBlendMode;                  // 5C. Name src: FNV PDB
        UInt32 eDestBlendMode;                 // 60. Name src: FNV PDB
        UInt32 eBlendOperation;                   // 64. Name src: FNV PDB
        UInt32 eZTestFunction;                     // 68. Name src: FNV PDB
    };

    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7A70 XB1.2.1 0x826F35B8 PC1.2 0x007E6AB0 PC1.1 0x0087BB70 PC1.0 0x0087B9A0 XB1.0 ?.
    void SetTextureEffectData(TextureEffectData* apData);

    // Tangent and binormal streams kept for a geometry.
    // Type location src: inferred.
    // CLASS BSShaderPPLightingProperty::TangentSpaceData. Name src: OR PDB
    class TangentSpaceData : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 0x007D7310 XB1.2.1 ? PC1.2 0x007E6340 PC1.1 0x0087B460 PC1.0 0x0087B290 XB1.0 ?.
        TangentSpaceData(bool abOwnsMemory);
        // FUNCTION PC1.2.1 0x007D7350 XB1.2.1 0x826F2BA0 PC1.2 0x007E6380 PC1.1 0x0087B4A0 PC1.0 0x0087B2D0 XB1.0 ?.
        virtual ~TangentSpaceData();

        bool bOwnsMemory;                   // 08. Name src: OR PDB
        NiPoint3* pTangentExtraData;        // 0C. Name src: OR PDB
        NiPoint3* pBinormalExtraData;       // 10. Name src: OR PDB
    };

    // FUNCTION PC1.2.1 0x007D94B0 XB1.2.1 0x826F2EB8 PC1.2 0x007E84F0 PC1.1 0x0087D580 PC1.0 0x0087D3B0 XB1.0 ?.
    BSShaderPPLightingProperty();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00550430 XB1.2.1 ? PC1.2 0x005506C0 PC1.1 0x00542E20 PC1.0 0x00543540 XB1.0 ?.
    void StoreExtraDataPointers(TangentSpaceData* aspTangentSpaceData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TangentSpaceData* GetExtraDataPointers() const;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D9810 XB1.2.1 0x826F59A0 PC1.2 0x007E8850 PC1.1 0x0087D8D0 PC1.0 0x0087D700 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D9890 XB1.2.1 0x826F4FF8 PC1.2 0x007E88D0 PC1.1 0x0087D940 PC1.0 0x0087D770 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType() { return 5; }
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DA220 XB1.2.1 0x826F59F0 PC1.2 0x007E9260 PC1.1 0x0087E2B0 PC1.0 0x0087E0E0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D85D0 XB1.2.1 0x826F40C0 PC1.2 0x007E7610 PC1.1 0x0087C6B0 PC1.0 0x0087C4E0 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeometry, SInt32 aiEnabledPasses, UInt32* apuiPassCount,
        bool abUpdateList);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D8B40 XB1.2.1 0x826F4750 PC1.2 0x007E7B80 PC1.1 0x0087CC80 PC1.0 0x0087CAB0 XB1.0 ?.
    virtual UInt16 GetNumberofPasses(NiGeometry* apGeometry);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7F80 XB1.2.1 0x826F3988 PC1.2 0x007E6FC0 PC1.1 0x0087C030 PC1.0 0x0087BE60 XB1.0 ?.
    virtual NiAdditionalGeometryData* CreateRendererSpecificProperty(NiGeometry* apGeometry);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007D8160 XB1.2.1 0x826F3BC0 PC1.2 0x007E71A0 PC1.1 0x0087C220 PC1.0 0x0087C050 XB1.0 ?.
    virtual void LoadTextures(const char* apDiffuse, bool abLoad, const char* apGlow);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0055CEF0 XB1.2.1 ? PC1.2 F0x007E6750 PC1.1 F0x00551470 PC1.0 F0x00895BD0 XB1.0 ?.
    virtual UInt32 GetClampD3D() { return TextureClampMode; }
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7720 XB1.2.1 ? PC1.2 0x007E6760 PC1.1 0x0087B870 PC1.0 0x0087B6A0 XB1.0 ?.
    virtual void SetClampD3D(UInt32 value);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D73B0 XB1.2.1 0x826F2A88 PC1.2 0x007E63E0 PC1.1 0x0087B500 PC1.0 0x0087B330 XB1.0 ?.
    virtual UInt32 GetClampNI();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D73D0 XB1.2.1 ? PC1.2 0x007E6400 PC1.1 0x0087B520 PC1.0 0x0087B350 XB1.0 ?.
    virtual void SetClampNI(NiTexturingProperty::ClampMode aeClampMode);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7730 XB1.2.1 0x826F30F8 PC1.2 0x007E6770 PC1.1 0x0087B880 PC1.0 0x0087B6B0 XB1.0 ?.
    virtual void SetDiffuseTexture(UInt32 auiIndex, NiTexture* apTexture);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7790 XB1.2.1 0x826F3110 PC1.2 0x007E67D0 PC1.1 0x0087B8D0 PC1.0 0x0087B700 XB1.0 ?.
    virtual void SetNormalTexture(UInt32 auiIndex, NiTexture* apTexture);
#ifdef XENON
    // Xenon-only fourth texture set (Xbox vtable slot 34, array at C8).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826F3128 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual void SetXenonTexture(UInt32 auiIndex, NiTexture* apTexture);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D77F0 XB1.2.1 0x826F3140 PC1.2 0x007E6830 PC1.1 0x0087B920 PC1.0 0x0087B750 XB1.0 ?.
    virtual NiTexture* GetDiffuseTexture(UInt32 aiIndex);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D7800 XB1.2.1 0x826F3150 PC1.2 0x007E6840 PC1.1 0x0087B930 PC1.0 0x0087B760 XB1.0 ?.
    virtual NiTexture* GetNormalTexture(UInt32 aiIndex);
#ifdef XENON
    // Xbox vtable slot 37.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826F3160 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual NiTexture* GetXenonTexture(UInt32 auiIndex);
#endif
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7810 XB1.2.1 0x826F3170 PC1.2 0x007E6850 PC1.1 0x0087B940 PC1.0 0x0087B770 XB1.0 ?.
    virtual NiTexture* GetGlowTexture(UInt32 aiIndex);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetLandscapeTexture(UInt16 ausIndex) { return pspDiffuseTextures[ausIndex + 1]; }
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7820 XB1.2.1 0x826F3180 PC1.2 0x007E6860 PC1.1 0x0087B950 PC1.0 0x0087B780 XB1.0 ?.
    virtual void SetGlowTexture(UInt32 auiIndex, NiTexture* apTexture);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00855240 XB1.2.1 0x8275DD60 PC1.2 0x00864670 PC1.1 0x00904980 PC1.0 0x009047B0 XB1.0 ?.
    virtual void GetRenderPasses_1x(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt16* apusCount, bool abBuild) throw();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085AE20 XB1.2.1 0x82764340 PC1.2 0x0086A250 PC1.1 0x00900B50 PC1.0 0x00900930 XB1.0 ?.
    virtual void GetRenderPasses_2x(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt16* apusCount, bool abBuild);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00854380 XB1.2.1 0x8275D030 PC1.2 0x008637B0 PC1.1 0x00903AE0 PC1.0 0x00903910 XB1.0 ?.
    void AddLandscapePasses_1x(NiGeometry* apGeom, ShadowSceneLight* apSunlight, UInt16* asCount, bool abUpdateList, UInt8* abFirst, bool abProjShadow);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0085A390 XB1.2.1 0x827636A8 PC1.2 0x008697C0 PC1.1 0x00900110 PC1.0 0x008FFEF0 XB1.0 ?.
    void AddLandscapePasses_2x(NiGeometry* apGeom, ShadowSceneLight* apSunlight, UInt16* asCount, bool abUpdateList, UInt8* abFirst, UInt32 abSpecular, bool abProjShadow);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7400 XB1.2.1 0x826F2AD0 PC1.2 0x007E6430 PC1.1 0x0087B550 PC1.0 0x0087B380 XB1.0 ?.
    void SetLandscapeSpecularExponents(SInt32 aucDefSpec, SInt32 aucSpec0, SInt32 aucSpec1, SInt32 aucSpec2, SInt32 aucSpec3, SInt32 aucSpec4, SInt32 aucSpec5, SInt32 aucSpec6, SInt32 aucSpec7, SInt32 aucSpec8);
    // Sets the nine landscape diffuse textures and loads their _n/_g companions.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D93E0 XB1.2.1 0x826F4E78 PC1.2 0x007E8420 PC1.1 0x0087D4B0 PC1.0 0x0087D2E0 XB1.0 ?.
    static void SetFlagRecurse(NiAVObject* apObject, UInt32 auiFlags, bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D8BA0 XB1.2.1 0x826F47F0 PC1.2 0x007E7BE0 PC1.1 0x0087CCE0 PC1.0 0x0087CB10 XB1.0 ?.
    void SetLandscapeTextures(NiTexture* apTex0, NiTexture* apTex1, NiTexture* apTex2, NiTexture* apTex3, NiTexture* apTex4, NiTexture* apTex5, NiTexture* apTex6, NiTexture* apTex7, NiTexture* apTex8);
    // FUNCTION PC1.2.1 0x007D7490 XB1.2.1 0x826F3198 PC1.2 0x007E64C0 PC1.1 0x0087B5E0 PC1.0 0x0087B410 XB1.0 ?.
    virtual ~BSShaderPPLightingProperty();

protected:
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7AD0 XB1.2.1 0x826F35F0 PC1.2 0x007E6B10 PC1.1 0x0087BBD0 PC1.0 0x0087BA00 XB1.0 ?.
    void CopyMembers(BSShaderPPLightingProperty* apDest, NiCloningProcess& arCloning);

public:
    float fWaterDepthCameraOffset;                               // 9C. Name src: OR PDB
    float fWaterDepth;                               // A0. Name src: inferred
    float fEnvMapLODFade;                               // A4. Name src: inferred
    NiColorA pHairTintColor;                    // A8. Name src: OR PDB
    UInt16 iTextureCount;                    // B8. Name src: FNV PDB
    UInt16 usPadBA;  // Name src: inferred
    NiPointer<NiTexture>* pspDiffuseTextures;   // BC. Name src: inferred
    NiPointer<NiTexture>* pspNormalTextures;    // C0. Name src: inferred
    NiPointer<NiTexture>* pspTexturesC4;        // C4. Name src: inferred
#ifdef XENON
    NiPointer<NiTexture>* pspTexturesC8;        // C8 (Xbox only; the members below sit 4 bytes higher there). Name src: inferred
#endif
    UInt8* pSpecularExponent;                // C8 (30 each). Name src: FNV PDB
    UInt16 usLandscapeTextures;  // CC. Name src: FNV PDB
    UInt16 usPadCE;  // Name src: inferred
    UInt8* pbGlossMap;  // D0. Name src: FNV PDB
    NiPointer<TangentSpaceData> spTangentSpaceData; // D4. Name src: FNV PDB
    float* pTextureSplatVertexData;              // D8. Name src: FNV PDB
    UInt32 TextureClampMode;                       // DC. Name src: FNV PDB
    NiPointer<TextureEffectData> spTexEffectData; // E0. Name src: FNV PDB
    bool bRefractionOverride;                   // E4 (set by the actor refraction script). Name src: inferred
    UInt8 aucPadE5[3];  // Name src: inferred
    float fRefractionPower;  // E8. Name src: FNV PDB
    SInt32 iRefractionFirePeriod;  // EC. Name src: FNV PDB
    typedef NiPointer<BSShaderPPLightingProperty::TextureEffectData> TextureEffectDataPtr;
public:
    // Name src: FNV PDB. Args src: inferred.
    // FUNCTION PC1.2.1 0x007D92C0 XB1.2.1 0x826F4CF0 PC1.2 0x007E8300 PC1.1 0x0087D3B0 PC1.0 0x0087D1E0 XB1.0 ?.
    static void SetRefractionRecurse(NiNode* node, bool on, float alpha, bool abSetFirePeriod, float afFirePeriod);
};

class DistantLODGroup;
class TallGrassGroup;
class NiNode;
// Type location src: inferred.
// CLASS DistantLODShaderProperty. Name src: EXE
class DistantLODShaderProperty : public BSShaderLightingProperty
{
public:
    // Packs two signed 16-bit cell coordinates into one chunk key.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B2110 XB1.2.1 ? PC1.2 0x007C0CB0 PC1.1 0x0084CBA0 PC1.0 0x00855F60 XB1.0 ?.
    static UInt32 CalcCellChunk(SInt16 asX, SInt16 asY);
    // Tree model a distant LOD group instances.
    // Type location src: inferred.
    // CLASS DistantLODShaderProperty::DistantLODParam. Name src: OR PDB
    class DistantLODParam
    {
    public:
        // Name src: OR PDB
        // FUNCTION PC1.2.1 0x007B20B0 XB1.2.1 0x826EB088 PC1.2 0x007C0C40 PC1.1 F0x00937960 PC1.0 0x00855EF0 XB1.0 ?.
        DistantLODParam();

        char* pcGeomFilename;           // 00. Name src: OR PDB
        NiNode* p3DData;                // 04. Name src: OR PDB
        UInt32 iBaseObjectID;           // 08. Name src: OR PDB
    };
    // Adds tree instances to the distant LOD groups of a cell.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B4010 XB1.2.1 0x826ECD70 PC1.2 0x007C2A80 PC1.1 0x0084EB00 PC1.0 0x00857FA0 XB1.0 ?.
    static void AddDistantLOD(UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apDistantLODNode, DistantLODParam* apDistantLODParam,
        NiPoint3* apPositions, float* afColors, UInt16 aiNumPositions);
    // Type location src: inferred.
    // CLASS DistantLODShaderProperty::CachedDistantLOD. Name src: EXE
    class CachedDistantLOD
    {
    public:
        // FUNCTION PC1.2.1 0x007B3B70 XB1.2.1 ? PC1.2 0x007C25E0 PC1.1 0x0084E6C0 PC1.0 0x00857B60 XB1.0 ?.
        CachedDistantLOD();
        // FUNCTION PC1.2.1 0x007B3940 XB1.2.1 0x826EB7C8 PC1.2 0x007C23B0 PC1.1 0x0084D1B0 PC1.0 0x00856650 XB1.0 ?.
        ~CachedDistantLOD();

        DistantLODParam kKey;           // 00. Name src: inferred
        NiTPointerList<DistantLODGroup*> kGroups; // 0C. Name src: inferred
        NiPointer<NiRefObject> spCachedGeometry; // 1C. Name src: FNV PDB
        NiTList<UInt32> kCellKeyList;         // 20. Name src: FNV PDB
    };
    // Type location src: inferred.
    // CLASS DistantLODShaderProperty::CachedGeometry. Name src: EXE
    class CachedGeometry : public NiRefObject
    {
    public:
        NiPointer<NiObject> spTriGeomData; // 08 NiTriShapeData or NiTriStripsData. Name src: FNV PDB
        bool bTristrip;                   // 0C. Name src: FNV PDB
        UInt8 pad0D[3];  // Name src: inferred
        float* pInstanceIndex;          // 10 per-vertex instance index. Name src: FNV PDB
        UInt32 iVertices;           // 14 vertices per instance. Name src: FNV PDB
        NiPointer<NiTexture> spBaseTexture; // 18. Name src: FNV PDB
        NiPointer<NiObject> spAlphaBlend;    // 1C. Name src: FNV PDB
        NiPointer<NiObject> spAlphaNoBlend; // 20 alpha property of the far pass. Name src: FNV PDB
        NiPointer<NiObject> spStencil;  // 24. Name src: FNV PDB
        float fBoundRadius;                  // 28 bound radius of the source geometry. Name src: FNV PDB
        UInt32 iMaxInstanceCount;                 // 2C instances in the batch. Name src: FNV PDB
        bool bBillboard;                // 30 model root is a billboard node. Name src: FNV PDB
        UInt8 pad31;                    // 31. Name src: inferred
        UInt16 usInstanceTriCount;               // 32 triangles (shapes) or strip indices per instance. Name src: FNV PDB
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007B2300 XB1.2.1 0x826EB150 PC1.2 0x007C0E90 PC1.1 0x0084CDD0 PC1.0 0x008561D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2900 XB1.2.1 0x826EB0A0 PC1.2 0x007C0C50 PC1.1 0x00860EF0 PC1.0 0x00855F00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B2800 XB1.2.1 0x826EB450 PC1.2 0x007C1270 PC1.1 0x0084D2C0 PC1.0 0x00856760 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B2310 XB1.2.1 0x8270C1D8 PC1.2 0x007C0EA0 PC1.1 F0x0061BF00 PC1.0 F0x00895B60 XB1.0 ?.
    virtual UInt32 GetClampD3D();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B2320 XB1.2.1 0x826EB160 PC1.2 0x007C0EB0 PC1.1 0x0084CDE0 PC1.0 0x008561E0 XB1.0 ?.
    virtual void SetClampD3D(UInt32 aClampMode);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B20C0 XB1.2.1 0x826EB0A8 PC1.2 0x007C0C60 PC1.1 0x0084CB50 PC1.0 0x00855F10 XB1.0 ?.
    virtual UInt32 GetClampNI();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B20E0 XB1.2.1 0x826EB0C8 PC1.2 0x007C0C80 PC1.1 0x0084CB70 PC1.0 0x00855F30 XB1.0 ?.
    virtual void SetClampNI(NiTexturingProperty::ClampMode aeClampMode);
    // FUNCTION PC1.2.1 0x007B2330 XB1.2.1 0x826EB168 PC1.2 0x007C0EC0 PC1.1 0x0084CE40 PC1.0 0x008561F0 XB1.0 ?.
    virtual ~DistantLODShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B2940 XB1.2.1 0x826EB8D0 PC1.2 0x007C13B0 PC1.1 0x0084D400 PC1.0 0x008568A0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007B23C0 XB1.2.1 ? PC1.2 0x007C0F50 PC1.1 0x0084CEC0 PC1.0 0x00856270 XB1.0 ?.
    void CopyMembers(DistantLODShaderProperty* pDest, NiCloningProcess& arCloneData);

    // FUNCTION PC1.2.1 0x007B22C0 XB1.2.1 0x826EB108 PC1.2 0x007C0E60 PC1.1 0x0084CD90 PC1.0 0x00856190 XB1.0 ?.
    DistantLODShaderProperty();

    DistantLODGroup* pGroup;            // 9C group whose batched geometry this property draws. Name src: inferred
    NiPointer<NiTexture> spBaseTexture; // A0. Name src: FNV PDB
    UInt32 TextureClampMode;               // A4. Name src: FNV PDB
    UInt32 uiPadA8;               // A8. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B3E60 XB1.2.1 0x826ECAA8 PC1.2 0x007C28D0 PC1.1 0x0084E7A0 PC1.0 0x00857C40 XB1.0 ?.
    static void ClearStaticMaps();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B2AA0 XB1.2.1 0x826EBAD8 PC1.2 0x007C1510 PC1.1 0x0084D540 PC1.0 0x008569E0 XB1.0 ?.
    static DistantLODShaderProperty::CachedGeometry* GetCachedGeometry(DistantLODShaderProperty::DistantLODParam* apDistantLODParam);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B3DB0 XB1.2.1 0x826EC9B8 PC1.2 0x007C2820 PC1.1 0x0084E6F0 PC1.0 0x00857B90 XB1.0 ?.
    static void RemoveAllDistantLOD();
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B3BE0 XB1.2.1 0x826EC788 PC1.2 0x007C2650 PC1.1 0x0084E940 PC1.0 0x00857DE0 XB1.0 ?.
    static UInt16 GetDistantLODGroup(DistantLODShaderProperty::DistantLODParam* apDistantLODParam, UInt32 aiCellChunk, DistantLODGroup** apDistantLODGroup, NiAVObject* apDistantLODNode);
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B2A00 XB1.2.1 0x826EB530 PC1.2 0x007C1470 PC1.1 0x0084D4B0 PC1.0 0x00856950 XB1.0 ?.
    static bool HasCachedGeometry(UInt32 aiFormID);
};

// Type location src: inferred.
// CLASS TallGrassShaderProperty. Name src: EXE
class TallGrassShaderProperty : public BSShaderLightingProperty
{
public:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2960 XB1.2.1 ? PC1.2 0x007D1350 PC1.1 0x00860F50 PC1.0 0x00860E20 XB1.0 ?.
    static void SetFadeParameters(float afStart0, float afEnd0, float afStart1, float afEnd1);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C2990 XB1.2.1 ? PC1.2 0x007D1380 PC1.1 0x00860F80 PC1.0 0x00860E50 XB1.0 ?.
    static long Hash_2DPosition(NiPoint3 akPos);
    // Settings of one grass type.
    // Type location src: inferred.
    // CLASS TallGrassShaderProperty::GrassParam. Name src: OR PDB
    class GrassParam
    {
    public:
        // FUNCTION PC1.2.1 0x007C28E0 XB1.2.1 ? PC1.2 0x007D12E0 PC1.1 0x00860ED0 PC1.0 0x00860DB0 XB1.0 ?.
        GrassParam();

        char* pcGeomFilename;           // 00. Name src: OR PDB
        UInt32 iGrassID;                // 04. Name src: OR PDB
        float fPositionRange;           // 08. Name src: OR PDB
        float fHeightRange;             // 0C. Name src: OR PDB
        float fColorRange;              // 10. Name src: OR PDB
        float fWaveOffsetRange;         // 14. Name src: OR PDB
        float fWavePeriod;              // 18. Name src: OR PDB
        bool bVertexLighting;           // 1C. Name src: OR PDB
        bool bUniformScaing;  // 1D. Name src: OR PDB
        bool bFitToSlope;               // 1E. Name src: OR PDB
    };
    // GLOBAL PC1.2.1 0x00B43344 XB1.2.1 0x82A87938 PC1.2 0x00B9EE84 PC1.1 0x00B69228 PC1.0 0x00B4F5A8 XB1.0 ?. Name src: OR PDB
    static bool bPointLighting;
    class CachedGrass;
    // Type location src: inferred.
    class CachedGeometry : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 0x007C3590 XB1.2.1 ? PC1.2 0x007D1FB0 PC1.1 0x008616E0 PC1.0 0x008615D0 XB1.0 ?.
        CachedGeometry();
        NiPointer<NiObject> spTriGeomData; // 08 NiTriShapeData or NiTriStripsData. Name src: FNV PDB
        float* pInstanceIndex;          // 0C per-vertex instance index. Name src: FNV PDB
        UInt32 iVertices;           // 10 vertices per instance. Name src: FNV PDB
        NiPointer<NiTexture> spBaseTexture; // 14. Name src: FNV PDB
        NiPointer<NiObject> spAlphaBlend;    // 18. Name src: FNV PDB
        NiPointer<NiObject> spAlphaNoBlend; // 1C alpha property of the far pass. Name src: FNV PDB
        NiPointer<NiObject> spStencil;  // 20. Name src: FNV PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1: a plain pointer.
        GrassLoadTask* spGrassLoadTask; // 24 GrassLoadTask. Name src: FNV PDB
#else
        NiPointer<BSTask<__int64> > spGrassLoadTask; // 24 GrassLoadTask. Name src: FNV PDB
#endif
        float fBoundRadius;                  // 28 bound radius of the source geometry. Name src: FNV PDB
        UInt32 iMaxInstanceCount;                 // 2C instances in the batch. Name src: FNV PDB
        bool bTristrip;                   // 30. Name src: FNV PDB
        bool bBillboard;                // 31 model root is a billboard node. Name src: FNV PDB
        bool bQueued;                  // 32 not built yet. Name src: FNV PDB
        UInt8 pad33;                    // 33. Name src: inferred
        UInt16 usInstanceTriCount;               // 34 triangles (shapes) or strip indices per instance. Name src: FNV PDB
        UInt8 pad36[2];                 // 36. Name src: inferred
    };
    // Grass groups built for one grass type, the shared geometry and the terrain chunks that use them.
    // Type location src: inferred.
    // CLASS TallGrassShaderProperty::CachedGrass. Name src: FNV PDB
    class CachedGrass
    {
    public:
        // FUNCTION PC1.2.1 0x007C3C10 XB1.2.1 ? PC1.2 0x007D2630 PC1.1 0x008634A0 PC1.0 0x00863370 XB1.0 ?.
        CachedGrass();
        // FUNCTION PC1.2.1 0x007C3850 XB1.2.1 0x826D5AF8 PC1.2 0x007D2270 PC1.1 0x00861BF0 PC1.0 0x00861A80 XB1.0 ?.
        ~CachedGrass();

        GrassParam kGrassParam;                         // 00. Name src: FNV PDB
        NiTPointerList<TallGrassGroup*> pLowGrassGroupList; // 20. Name src: FNV PDB
        NiPointer<CachedGeometry> spCachedLowGeometry;     // 30. Name src: FNV PDB
        NiTList<long> kTerrainChunkList;                // 34. Name src: inferred
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C2CD0 XB1.2.1 0x826D5178 PC1.2 0x007D1650 PC1.1 0x00861480 PC1.0 0x00861310 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007C2C30 XB1.2.1 0x826D54E8 PC1.2 0x007D15B0 PC1.1 0x008613F0 PC1.0 0x00861280 XB1.0 ?.
    TallGrassShaderProperty();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C3240 XB1.2.1 0x826D5598 PC1.2 0x007D1C60 PC1.1 0x00861D30 PC1.0 0x00861BC0 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2CE0 XB1.2.1 0x8270C948 PC1.2 F0x00800DA0 PC1.1 F0x00557BB0 PC1.0 F0x00558240 XB1.0 ?.
    virtual UInt32 GetClampD3D();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2CF0 XB1.2.1 0x826D5188 PC1.2 0x007D1660 PC1.1 0x00861490 PC1.0 0x00861320 XB1.0 ?.
    virtual void SetClampD3D(UInt32 aClampMode);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2910 XB1.2.1 0x826D4ED8 PC1.2 0x007D1300 PC1.1 0x00860F00 PC1.0 0x00860DD0 XB1.0 ?.
    virtual UInt32 GetClampNI();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2930 XB1.2.1 0x826D4EF8 PC1.2 0x007D1320 PC1.1 0x00860F20 PC1.0 0x00860DF0 XB1.0 ?.
    virtual void SetClampNI(NiTexturingProperty::ClampMode aeClampMode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C2DF0 XB1.2.1 ? PC1.2 0x007D1760 PC1.1 0x00861580 PC1.0 0x008614B0 XB1.0 ?.
    void CopyMembers(TallGrassShaderProperty* pDest, NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C34D0 XB1.2.1 0x826D5C18 PC1.2 0x007D1EF0 PC1.1 0x00861FC0 PC1.0 0x00861E50 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // FUNCTION PC1.2.1 0x007C2D00 XB1.2.1 0x826D5078 PC1.2 0x007D1670 PC1.1 0x008614A0 PC1.0 0x008613D0 XB1.0 ?.
    virtual ~TallGrassShaderProperty();

    TallGrassGroup* pGroup;             // 9C group whose batched geometry this property draws. Name src: inferred
    NiPointer<NiRefObject> spTerrainChunk;   // A0. Name src: inferred
    NiPointer<NiTexture> spBaseTexture;   // A4. Name src: FNV PDB
    UInt32 TextureClampMode;               // A8. Name src: FNV PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0073DAA0 XB1.2.1 ? PC1.2 F0x00909940 PC1.1 F0x00418600 PC1.0 F0x008A6780 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
    UInt32 uiPadAC;               // AC. Name src: inferred
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007C2900 XB1.2.1 ? PC1.2 F0x007C0C50 PC1.1 F0x00860EF0 PC1.0 F0x00855F00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C4D90 XB1.2.1 0x826D6D50 PC1.2 0x007D37B0 PC1.1 0x00863590 PC1.0 0x00863460 XB1.0 ?.
    static void ClearStaticMaps();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C2EC0 XB1.2.1 0x826D5190 PC1.2 0x007D1830 PC1.1 0x00861650 PC1.0 0x00861580 XB1.0 ?.
    static bool ContainsChunk(UInt32 aiGrassID, long alTerrainChunkSeed);
    // Name src: OR PDB
    static bool ContainsChunk(TallGrassShaderProperty::GrassParam*, SInt32);
    // Name src: OR PDB. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C4CE0 XB1.2.1 0x826D6C60 PC1.2 0x007D3700 PC1.1 0x008634E0 PC1.0 0x008633B0 XB1.0 ?.
    static void RemoveAllGrass();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C3C50 XB1.2.1 0x826D5FB8 PC1.2 0x007D2670 PC1.1 0x00862030 PC1.0 0x00861F00 XB1.0 ?.
    static TallGrassShaderProperty::CachedGeometry* GetCachedGeometry(const TallGrassShaderProperty::GrassParam* apGrassParam);
public:
    // GLOBAL PC1.2.1 0x00B2CBC0 XB1.2.1 ? PC1.2 0x00B27A50 PC1.1 0x00AE7774 PC1.0 0x00AD2164 XB1.0 ?. Name src: FNV PDB
    static bool bUseBackgroundLoading;
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C4F50 XB1.2.1 0x826D6EB8 PC1.2 0x007D3970 PC1.1 0x00863930 PC1.0 0x00863800 XB1.0 ?.
    static void AddGrass(long alTerrainChunkSeed, UInt32 aiCellX, UInt32 aiCellY, NiNode* apGrassNode, const TallGrassShaderProperty::GrassParam* apGrassParam, const NiPoint3* apPositions, const float* afColors, UInt16 aiNumPositions);
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C4B50 XB1.2.1 0x826D69F8 PC1.2 0x007D3570 PC1.1 0x00863770 PC1.0 0x00863640 XB1.0 ?.
    static UInt16 GetGrassGroup(const TallGrassShaderProperty::GrassParam* apGrassParam, UInt32 aiCellX, UInt32 aiCellY, TallGrassGroup** apGrassGroup, NiNode* apGrassNode);
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C3980 XB1.2.1 0x826D5C98 PC1.2 0x007D23A0 PC1.1 0x00863200 PC1.0 0x008630D0 XB1.0 ?.
    static void RemoveFromTerrainChunk(long alTerrainChunkSeed);
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C3AB0 XB1.2.1 0x826D5E08 PC1.2 0x007D24D0 PC1.1 0x00863330 PC1.0 0x00863200 XB1.0 ?.
    static void RemoveFromCell(SInt32 aiCellX, SInt32 aiCellY);
};

// CLASS SpeedTreeShaderLightingProperty. Name src: EXE
class STSPData;
struct D3DXVECTOR4;
class STLSPData;
// Type location src: inferred.
class SpeedTreeShaderLightingProperty : public BSShaderLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F2680 XB1.2.1 0x8270C1B8 PC1.2 0x00801910 PC1.1 0x008966E0 PC1.0 0x00896460 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F25A0 XB1.2.1 0x8270C158 PC1.2 0x00801830 PC1.1 0x00896610 PC1.0 0x00896390 XB1.0 ?.
    SpeedTreeShaderLightingProperty(STSPData* apData);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007C2900 XB1.2.1 ? PC1.2 F0x007C0C50 PC1.1 F0x00860EF0 PC1.0 F0x00855F00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007B2310 XB1.2.1 ? PC1.2 F0x007C0EA0 PC1.1 F0x0061BF00 PC1.0 F0x00895B60 XB1.0 ?.
    virtual STSPData* GetData();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1A70 XB1.2.1 0x8270C1E0 PC1.2 0x00800CE0 PC1.1 0x00895E00 PC1.0 0x00895B70 XB1.0 ?.
    virtual D3DXVECTOR4* GetWindInfo();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1A90 XB1.2.1 0x8270C200 PC1.2 0x00800D00 PC1.1 0x00895E20 PC1.0 0x00895B90 XB1.0 ?.
    virtual UInt32 GetVertexCount();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1AB0 XB1.2.1 0x8270C220 PC1.2 0x00800D20 PC1.1 0x00895E40 PC1.0 0x00895BB0 XB1.0 ?.
    virtual void SetData(D3DXVECTOR4* apWindInfo, UInt16 aiWindInfoCount);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1AD0 XB1.2.1 0x8270C238 PC1.2 0x00800D40 PC1.1 F0x00551470 PC1.0 0x00895BD0 XB1.0 ?.
    virtual NiTexture* GetBaseTexture();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1AE0 XB1.2.1 ? PC1.2 0x00800D50 PC1.1 0x00895E60 PC1.0 0x00895BE0 XB1.0 ?.
    virtual void SetBaseTexture(NiTexture* apBaseTexture);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007EFA60 XB1.2.1 ? PC1.2 F0x00800CA0 PC1.1 F0x00893D40 PC1.0 F0x00893AB0 XB1.0 ?.
    virtual UInt32 GetClampD3D();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007F1A40 XB1.2.1 ? PC1.2 F0x007FECB0 PC1.1 F0x00893D50 PC1.0 F0x00893AC0 XB1.0 ?.
    virtual void SetClampD3D(UInt32 aClampMode);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F23B0 XB1.2.1 0x82709DF8 PC1.2 F0x007FEC40 PC1.1 0x008963E0 PC1.0 0x00896160 XB1.0 ?.
    virtual UInt32 GetClampNI();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007EF9E0 XB1.2.1 0x82709E18 PC1.2 0x00801630 PC1.1 0x00896400 PC1.0 0x00896180 XB1.0 ?.
    virtual void SetClampNI(NiTexturingProperty::ClampMode aeClampMode);
    // Vtable slot 0x24, _purecall here; the leaf property overrides it. Name src: EXE
    virtual SpeedTreeShaderLightingProperty* CreateCopy() = 0;
    // FUNCTION PC1.2.1 0x007F2690 XB1.2.1 0x8270C248 PC1.2 0x00801920 PC1.1 0x008966F0 PC1.0 0x00896470 XB1.0 ?.
    virtual ~SpeedTreeShaderLightingProperty();

    NiPointer<NiTexture> spBaseTexture; // 9C. Name src: FNV PDB
    UInt32 TextureClampMode;               // A0. Name src: FNV PDB
    NiPointer<STSPData> spDataA4;     // A4. Name src: inferred
};

// Type location src: inferred.
// CLASS SpeedTreeLeafShaderProperty. Name src: EXE
class SpeedTreeLeafShaderProperty : public SpeedTreeShaderLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F1A50 XB1.2.1 0x8270C930 PC1.2 0x00800CB0 PC1.1 0x00895DE0 PC1.0 0x00895B40 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1960 XB1.2.1 0x8270C8E0 PC1.2 0x00800BC0 PC1.1 0x00895CF0 PC1.0 0x00895A50 XB1.0 ?.
    SpeedTreeLeafShaderProperty(UInt16 usValue, STSPData* apData, STLSPData* apLeafData);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1910 XB1.2.1 0x8270C770 PC1.2 0x00800B70 PC1.1 0x00895CC0 PC1.0 0x00895A20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1CE0 XB1.2.1 0x8270CA30 PC1.2 0x00800F60 PC1.1 0x00896030 PC1.0 0x00895DB0 XB1.0 ?.
    virtual SpeedTreeLeafShaderProperty* CreateCopy();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1F00 XB1.2.1 0x8270CAF8 PC1.2 0x00801180 PC1.1 0x00896210 PC1.0 0x00895F90 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1DB0 XB1.2.1 0x8270CC60 PC1.2 0x00801030 PC1.1 0x008960E0 PC1.0 0x00895E60 XB1.0 ?.
    virtual void* CreateRendererSpecificProperty(UInt32 auiArg);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1E60 XB1.2.1 0x8270CD18 PC1.2 0x008010E0 PC1.1 0x00896180 PC1.0 0x00895F00 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F1C30 XB1.2.1 ? PC1.2 0x00800EB0 PC1.1 0x00895F80 PC1.0 0x00895D00 XB1.0 ?.
    void CopyMembers(SpeedTreeLeafShaderProperty* apDest, NiCloningProcess& arCloneData);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1A60 XB1.2.1 0x8270C940 PC1.2 0x00800CC0 PC1.1 0x00895DF0 PC1.0 0x00895B50 XB1.0 ?.
    virtual UInt16 GetLevel();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007C2CE0 XB1.2.1 ? PC1.2 0x00800DA0 PC1.1 F0x00557BB0 PC1.0 F0x00558240 XB1.0 ?.
    virtual STLSPData* GetLeafData();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1B30 XB1.2.1 0x8270C950 PC1.2 0x00800DB0 PC1.1 F0x00896500 PC1.0 F0x00896280 XB1.0 ?.
    virtual void* GetLeafMaps();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F1B50 XB1.2.1 0x8270C970 PC1.2 0x00800DD0 PC1.1 0x00895EB0 PC1.0 0x00895C30 XB1.0 ?.
    virtual void SetLeafMaps(const void* apSource, UInt32 uiCount);
    // FUNCTION PC1.2.1 0x007F1B70 XB1.2.1 0x8270C988 PC1.2 0x00800DF0 PC1.1 0x00895ED0 PC1.0 0x00895C50 XB1.0 ?.
    virtual ~SpeedTreeLeafShaderProperty();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007EB240 XB1.2.1 ? PC1.2 0x00800CD0 PC1.1 F0x00405350 PC1.0 F0x00802580 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    NiPointer<STLSPData> spLeafDataA8; // A8. Name src: inferred
    UInt16 sLevel;  // Name src: FNV PDB
    UInt16 usPadAE;  // Name src: inferred
};

// Type location src: inferred.
// CLASS SpeedTreeShaderPPLightingProperty. Name src: EXE
class SpeedTreeShaderPPLightingProperty : public BSShaderPPLightingProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F24D0 XB1.2.1 ? PC1.2 0x00801760 PC1.1 0x008964F0 PC1.0 0x00896270 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2420 XB1.2.1 0x8270BFE8 PC1.2 0x008016B0 PC1.1 0x00896450 PC1.0 0x008961D0 XB1.0 ?.
    SpeedTreeShaderPPLightingProperty(STSPData* apData);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F23A0 XB1.2.1 ? PC1.2 0x00801620 PC1.1 0x008963D0 PC1.0 0x00896150 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F20E0 XB1.2.1 0x822BE0B8 PC1.2 0x00801360 PC1.1 0x00895EA0 PC1.0 0x00895C20 XB1.0 ?.
    virtual STSPData* GetData();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F20F0 XB1.2.1 0x8270C058 PC1.2 0x00801370 PC1.1 0x00896500 PC1.0 0x00896280 XB1.0 ?.
    virtual D3DXVECTOR4* GetWindInfo();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2110 XB1.2.1 0x8270C078 PC1.2 0x00801390 PC1.1 0x00896520 PC1.0 0x008962A0 XB1.0 ?.
    virtual UInt32 GetVertexCount();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2130 XB1.2.1 0x8270C098 PC1.2 0x008013B0 PC1.1 0x00896540 PC1.0 0x008962C0 XB1.0 ?.
    virtual void SetData(D3DXVECTOR4* apWindInfo, UInt16 asVertexCount);
    // Vtable slot 0x2C, _purecall here; the branch property overrides it. Name src: EXE
    virtual SpeedTreeShaderPPLightingProperty* CreateCopy() = 0;
    // FUNCTION PC1.2.1 0x007F24E0 XB1.2.1 0x8270C0B0 PC1.2 0x00801770 PC1.1 0x00896560 PC1.0 0x008962E0 XB1.0 ?.
    virtual ~SpeedTreeShaderPPLightingProperty();

    NiPointer<STSPData> m_spData;       // F0. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EE390 XB1.2.1 0x82706DD8 PC1.2 0x007FD590 PC1.1 0x0088F700 PC1.0 0x00880380 XB1.0 ?.
void SetSceneLight(SInt32 aiSlot, ShadowSceneLight* apLight, float afScale);

extern bool g_bHDRPassSelect;

#endif
