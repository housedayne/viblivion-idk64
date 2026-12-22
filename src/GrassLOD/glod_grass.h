// Distant grass: reading .glod grass maps and building grass cards.
// Platform-neutral (no Windows/D3D types) so it can be tested natively.
#pragma once
#include <cstdint>
#include <cstdio>
#include <string>
#include <unordered_map>
#include <vector>

#include "glod_format.h"

namespace glod
{

inline uint64_t CellKey(int x, int y) { return (uint64_t(uint32_t(x)) << 32) | uint32_t(y); }

// Read access to one worldspace's grass map. Not thread-safe: give each
// thread its own instance.
class GrassMap
{
public:
    ~GrassMap() { Close(); }
    bool Open(const std::string& path, std::string& err);
    void Close();
    bool IsOpen() const { return f != nullptr; }
    bool HasCell(int x, int y) const { return index.count(CellKey(x, y)) != 0; }
    bool LoadCell(int x, int y, glodfmt::CellBlock& out) const;
    const glodfmt::FileHeader& Header() const { return header; }
    const std::vector<glodfmt::TypeEntry>& Types() const { return types; }
    size_t CellCount() const { return index.size(); }

private:
    FILE* f = nullptr;
    glodfmt::FileHeader header{};
    std::vector<glodfmt::TypeEntry> types;
    std::unordered_map<uint64_t, uint32_t> index;
};

// One grass card = one camera-facing quad = 4 of these vertices. Turning
// the card towards the camera, fading, swaying and lighting all happen in the
// vertex shader (shaders/grass.vsh). D3D9 vertex declaration, 32 bytes:
//   offset  0  FLOAT4   TEXCOORD0  centre x, centre y, ground z, card height
//   offset 16  D3DCOLOR NORMAL     terrain normal (xyz*0.5+0.5), fade key (A)
//   offset 20  D3DCOLOR COLOR0     grass colour (rgb)
//   offset 24  SHORT4   TEXCOORD1  side (-1/+1), up (0/1), half width, texture column (0/1)
#pragma pack(push, 1)
struct GrassVertex
{
    float cx, cy, gz, height;
    uint32_t normalKey;  // D3DCOLOR: R=nx, G=ny, B=nz, A=fade key (1..254)
    uint32_t color;      // D3DCOLOR: R,G,B
    int16_t side, up, halfWidth, column;
};
#pragma pack(pop)
static_assert(sizeof(GrassVertex) == 32, "vertex layout");

struct CardParams
{
    float densityScale = 1.6f;     // multiplies GRAS density
    float cardWidth = 220.f;       // world units, at LOD level 0
    float cardHeight = 60.f;       // for a grass type of referenceHeight
    uint32_t baseColor = 0xFF6E8C3C;  // colour for grass types without a texture colour (ARGB)
    int maxCardsPerCell = 1024;
    bool useTypeColors = true;     // colour from the grass texture (baked)
    float typeColorGain = 1.0f;
    float landTint = 0.5f;         // how much the landscape vertex colour tints the grass (0..1)
    float flowerTone = 0.6f;       // how far flower colours (more red than green) are drawn towards the grass colour
    // Per-type height: cardHeight is used for a grass type of referenceHeight;
    // other types scale with their model height. 0 = same height for all.
    float referenceHeight = 0.f;
};

// A cell's cards, ready to upload, plus what is needed to cull and draw them.
struct BuiltCell
{
    int x = 0, y = 0, lod = 0;
    std::vector<GrassVertex> verts;  // 4 per card
    int cards = 0;
    float bmin[3] = {0, 0, 0}, bmax[3] = {0, 0, 0};  // conservative world bounds
};

// Builds the grass cards of one cell. lodLevel 0 = one card per 128-unit
// grass sample, 1 = per 2x2 samples (cards twice as wide), 2 = per 4x4.
// margin pads the bounds (e.g. for wind sway).
void BuildCell(const glodfmt::CellBlock& cell, int cellX, int cellY, const std::vector<glodfmt::TypeEntry>& types,
               const CardParams& p, int lodLevel, float margin, BuiltCell& out);

// Height and terrain normal of a cell's landscape at cell-local coordinates (0..4096).
float CellHeight(const glodfmt::CellBlock& cell, float lx, float ly);
void CellNormal(const glodfmt::CellBlock& cell, float lx, float ly, float n[3]);

// Typical (median) model height of the grass types that have one (0 if none).
float TypicalModelHeight(const std::vector<glodfmt::TypeEntry>& types);

// Procedural grass-blade texture (two columns of blades side by side):
// BGRA8 levels from width x height down to 1x1.
struct GrassTexture
{
    int width = 0, height = 0;
    std::vector<std::vector<uint8_t>> levels;
};
void MakeGrassTexture(int width, int height, uint32_t seed, GrassTexture& out);

}  // namespace glod
