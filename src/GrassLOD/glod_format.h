// .glod grass map format, shared by the baker (writer) and the plugin (reader).
// One file per worldspace: Data/GrassLOD/<WORLD FORMID>.glod, little-endian.
//
//   FileHeader
//   TypeEntry[numTypes]
//   CellIndex[numCells]          (sorted by y, then x)
//   CellBlock ... at CellIndex::offset
#pragma once
#include <cstdint>

namespace glodfmt
{

static const char kMagic[4] = {'G', 'L', 'O', 'D'};
static const uint32_t kVersion = 3;
static const int kGrid = 32;           // grass samples per cell side (128 units each)
static const int kVerts = 33;          // landscape height samples per cell side
static const float kCellSize = 4096.f;
static const uint8_t kNoGrass = 0xFF;

#pragma pack(push, 1)
struct FileHeader
{
    char magic[4];
    uint32_t version;
    uint32_t worldFormID;     // load-order form ID, as the game sees it
    char editorID[64];
    int32_t minX, minY, maxX, maxY;
    uint32_t grid;            // kGrid
    uint32_t numTypes;
    uint32_t numCells;
    uint32_t loadOrderHash;   // so the plugin can warn when the load order changed
};

struct TypeEntry
{
    uint32_t formID;
    char editorID[48];
    uint8_t density;          // 0..100
    uint8_t minSlope, maxSlope;
    uint8_t flags;
    float positionRange, heightRange, colorRange, wavePeriod;
    uint8_t colorR, colorG, colorB;   // average colour of the grass texture
    uint8_t hasColor;                 // 0 if the texture couldn't be found/read
    float modelHeight;                // height of the grass model, 0 if unknown
};

struct CellIndex
{
    int16_t x, y;
    uint32_t offset;
};

struct CellBlock
{
    float heightBase;                 // heights[i] * 1.0 + heightBase = world Z
    float waterHeight;
    uint8_t hasWater;
    uint8_t pad[3];
    uint16_t heights[kVerts * kVerts];  // row-major, row 0 = south edge, col 0 = west edge
    uint8_t type[kGrid * kGrid];        // TypeEntry index or kNoGrass
    uint8_t density[kGrid * kGrid];     // 0..100
    uint16_t color[kGrid * kGrid];      // landscape vertex colour, RGB565
};
#pragma pack(pop)

static_assert(sizeof(FileHeader) == 108, "header layout");
static_assert(sizeof(TypeEntry) == 80, "type layout");
static_assert(sizeof(CellIndex) == 8, "index layout");

}  // namespace glodfmt
