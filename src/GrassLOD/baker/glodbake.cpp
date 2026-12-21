// glodbake: reads Oblivion's .esm/.esp files and bakes where grass grows in
// every exterior cell into .glod grass maps for the GrassLOD plugin.
//
// Uses the same inputs the engine uses: landscape heights (LAND/VHGT), texture
// layers (BTXT/ATXT/VTXT), vertex colours (VCLR), the grass lists of landscape
// textures (LTEX/GNAM), grass rules (GRAS/DATA) and cell water (CELL/XCLW).

#include <zlib.h>
#include <sys/stat.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "../glod_format.h"
#include "assets.h"
#include "platform.h"

using namespace glodfmt;

static const char* kToolVersion = "glodbake 0.6";
static bool g_verbose = false;

// ---------------------------------------------------------------------------
// Small helpers

static std::string Lower(std::string s)
{
    for (auto& c : s)
        c = char(std::tolower((unsigned char)c));
    return s;
}
static std::string Trim(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
static bool ReadFile(const std::string& path, std::vector<uint8_t>& out)
{
    FILE* f = fopen(path.c_str(), "rb");
    if (!f)
        return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    out.resize(size_t(n));
    bool ok = n == 0 || fread(out.data(), 1, size_t(n), f) == size_t(n);
    fclose(f);
    return ok;
}
template <class T> static T Get(const uint8_t* p)
{
    T v;
    memcpy(&v, p, sizeof v);
    return v;
}
static bool IsDir(const std::string& p)
{
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
static bool IsFile(const std::string& p)
{
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
static long long MTime(const std::string& p)
{
    struct stat st;
    return stat(p.c_str(), &st) == 0 ? (long long)st.st_mtime : 0;
}

// Case-insensitive lookup of a file name inside a directory (Linux file
// systems are case-sensitive, plugin lists are not).
static std::string FindInDir(const std::string& dir, const std::string& name);

#include <dirent.h>
static std::string FindInDir(const std::string& dir, const std::string& name)
{
    std::string direct = dir + "/" + name;
    if (IsFile(direct))
        return direct;
    DIR* d = opendir(dir.c_str());
    if (!d)
        return "";
    std::string want = Lower(name), found;
    while (dirent* e = readdir(d))
    {
        if (Lower(e->d_name) == want)
        {
            found = dir + "/" + e->d_name;
            break;
        }
    }
    closedir(d);
    return found;
}

// Deterministic hash for placement choices.
static uint32_t Hash(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t h = 2166136261u;
    for (uint32_t v : {a, b, c, d})
    {
        h ^= v;
        h *= 16777619u;
        h ^= h >> 15;
        h *= 0x2c1b3c6dU;
        h ^= h >> 12;
    }
    return h;
}

// ---------------------------------------------------------------------------
// Record data collected from all plugins (latest in load order wins).

struct GrassInfo
{
    uint32_t formID = 0;
    std::string editorID;
    uint8_t density = 0, minSlope = 0, maxSlope = 0, flags = 0;
    uint16_t waterAmount = 0;
    uint32_t waterType = 0;
    float positionRange = 0, heightRange = 0, colorRange = 0, wavePeriod = 0;
    std::string model;
    uint8_t rgb[3] = {0, 0, 0};
    bool hasColor = false;
    float height = 0;
};

struct WorldInfo
{
    uint32_t formID = 0;
    std::string editorID;
};

struct CellInfo
{
    uint32_t formID = 0, world = 0;
    int32_t x = 0, y = 0;
    bool hasGrid = false;
    uint8_t flags = 0;
    bool hasWaterHeight = false;
    float waterHeight = 0;
    int loadIndex = -1;
};

struct Layer
{
    uint32_t texture = 0;
    int quadrant = 0;
    int layer = 0;
    float opacity[17 * 17] = {};
};

struct LandInfo
{
    uint32_t formID = 0, cell = 0;
    int loadIndex = -1;
    bool hasHeights = false;
    float heights[kVerts * kVerts] = {};
    bool hasColors = false;
    uint8_t colors[kVerts * kVerts * 3] = {};
    uint32_t baseTexture[4] = {0, 0, 0, 0};
    std::vector<Layer> layers;
};

struct Database
{
    std::map<uint32_t, GrassInfo> grass;
    std::map<uint32_t, std::vector<uint32_t>> ltexGrass;  // LTEX -> GRAS list
    std::map<uint32_t, WorldInfo> worlds;
    std::unordered_map<uint32_t, CellInfo> cells;
    std::unordered_map<uint32_t, std::unique_ptr<LandInfo>> landByCell;  // cell formID -> LAND
    size_t landRecords = 0, compressedRecords = 0;
};

// ---------------------------------------------------------------------------
// Plugin reading

struct PluginFile
{
    std::string name, path;
    bool isMaster = false;
    long long mtime = 0;
    std::vector<std::string> masters;
    int loadIndex = -1;
};

static bool ReadHeader(PluginFile& pf, std::string& err)
{
    std::ifstream f(pf.path, std::ios::binary);
    if (!f)
    {
        err = "cannot open";
        return false;
    }
    uint8_t hdr[20];
    if (!f.read((char*)hdr, 20) || memcmp(hdr, "TES4", 4) != 0)
    {
        err = "not an Oblivion plugin (no TES4 header)";
        return false;
    }
    uint32_t size = Get<uint32_t>(hdr + 4), flags = Get<uint32_t>(hdr + 8);
    pf.isMaster = (flags & 1) != 0;
    std::vector<uint8_t> data(size);
    if (size && !f.read((char*)data.data(), size))
    {
        err = "truncated header";
        return false;
    }
    for (size_t p = 0; p + 6 <= data.size();)
    {
        uint16_t len = Get<uint16_t>(&data[p + 4]);
        if (memcmp(&data[p], "MAST", 4) == 0 && p + 6 + len <= data.size())
            pf.masters.push_back(std::string((const char*)&data[p + 6], strnlen((const char*)&data[p + 6], len)));
        p += 6 + len;
    }
    return true;
}

class PluginReader
{
public:
    PluginReader(Database& db, const PluginFile& pf, const std::map<std::string, int>& loadIndexByName) : db(db), pf(pf)
    {
        for (const auto& m : pf.masters)
        {
            auto it = loadIndexByName.find(Lower(m));
            masterIdx.push_back(it == loadIndexByName.end() ? -1 : it->second);
        }
    }

    bool Run(std::string& err)
    {
        if (!ReadFile(pf.path, buf))
        {
            err = "cannot read";
            return false;
        }
        size_t p = 0;
        while (p + 20 <= buf.size())
        {
            size_t next;
            if (!Item(p, next, 0, 0, err))
                return false;
            p = next;
        }
        return true;
    }

private:
    Database& db;
    const PluginFile& pf;
    std::vector<int> masterIdx;
    std::vector<uint8_t> buf;
    uint32_t lastCell = 0;

    uint32_t Remap(uint32_t id) const
    {
        if (id == 0)
            return 0;
        uint32_t mod = id >> 24;
        int idx = mod < masterIdx.size() ? masterIdx[mod] : pf.loadIndex;
        if (idx < 0)
            return 0;  // missing master
        return (uint32_t(idx) << 24) | (id & 0xFFFFFF);
    }

    bool Item(size_t p, size_t& next, uint32_t world, uint32_t cell, std::string& err)
    {
        if (memcmp(&buf[p], "GRUP", 4) == 0)
        {
            uint32_t size = Get<uint32_t>(&buf[p + 4]);
            if (size < 20 || p + size > buf.size())
            {
                err = "bad group size";
                return false;
            }
            uint32_t label = Get<uint32_t>(&buf[p + 8]);
            int32_t gtype = Get<int32_t>(&buf[p + 12]);
            uint32_t w = world, c = cell;
            if (gtype == 1)
                w = Remap(label);
            else if (gtype == 6 || gtype == 8 || gtype == 9 || gtype == 10)
                c = Remap(label);
            // Skip groups we never need (dialogue, interiors) quickly.
            if (gtype == 0)
            {
                char lab[5] = {0};
                memcpy(lab, &buf[p + 8], 4);
                static const std::set<std::string> want = {"WRLD", "LTEX", "GRAS"};
                if (!want.count(lab))
                {
                    next = p + size;
                    return true;
                }
            }
            if (gtype == 2 || gtype == 3 || gtype == 7)
            {
                next = p + size;
                return true;
            }
            size_t q = p + 20, end = p + size;
            while (q + 20 <= end)
            {
                size_t n;
                if (!Item(q, n, w, c, err))
                    return false;
                q = n;
            }
            next = end;
            return true;
        }
        uint32_t size = Get<uint32_t>(&buf[p + 4]);
        if (p + 20 + size > buf.size())
        {
            err = "bad record size";
            return false;
        }
        next = p + 20 + size;
        char type[5] = {0};
        memcpy(type, &buf[p], 4);
        uint32_t flags = Get<uint32_t>(&buf[p + 8]);
        uint32_t formID = Remap(Get<uint32_t>(&buf[p + 12]));
        bool want = !strcmp(type, "WRLD") || !strcmp(type, "LTEX") || !strcmp(type, "GRAS") ||
                    (world && (!strcmp(type, "CELL") || !strcmp(type, "LAND")));
        if (!want)
            return true;
        if (flags & 0x20)
            return true;  // deleted record
        std::vector<uint8_t> data;
        const uint8_t* d = &buf[p + 20];
        size_t n = size;
        if (flags & 0x00040000)
        {
            if (size < 4)
            {
                err = "bad compressed record";
                return false;
            }
            uLongf outLen = Get<uint32_t>(d);
            data.resize(outLen);
            if (uncompress(data.data(), &outLen, d + 4, size - 4) != Z_OK)
            {
                fprintf(stderr, "  warning: %s: could not decompress %s %08X, skipped\n", pf.name.c_str(), type,
                        formID);
                return true;
            }
            data.resize(outLen);
            d = data.data();
            n = data.size();
            ++db.compressedRecords;
        }
        Record(type, formID, d, n, world, cell);
        return true;
    }

    template <class F> void Subrecords(const uint8_t* d, size_t n, F f)
    {
        size_t p = 0;
        uint32_t bigSize = 0;
        while (p + 6 <= n)
        {
            char t[5] = {0};
            memcpy(t, d + p, 4);
            uint32_t len = Get<uint16_t>(d + p + 4);
            p += 6;
            if (!strcmp(t, "XXXX"))
            {
                bigSize = Get<uint32_t>(d + p);
                p += len;
                continue;
            }
            if (bigSize)
            {
                len = bigSize;
                bigSize = 0;
            }
            if (p + len > n)
                break;
            f(t, d + p, len);
            p += len;
        }
    }

    void Record(const char* type, uint32_t id, const uint8_t* d, size_t n, uint32_t world, uint32_t cell)
    {
        if (!strcmp(type, "GRAS"))
        {
            GrassInfo g;
            g.formID = id;
            Subrecords(d, n, [&](const char* t, const uint8_t* s, uint32_t len) {
                if (!strcmp(t, "EDID"))
                    g.editorID.assign((const char*)s, strnlen((const char*)s, len));
                else if (!strcmp(t, "MODL"))
                    g.model.assign((const char*)s, strnlen((const char*)s, len));
                else if (!strcmp(t, "DATA") && len >= 32)
                {
                    g.density = s[0];
                    g.minSlope = s[1];
                    g.maxSlope = s[2];
                    g.waterAmount = Get<uint16_t>(s + 4);
                    g.waterType = Get<uint32_t>(s + 8);
                    g.positionRange = Get<float>(s + 12);
                    g.heightRange = Get<float>(s + 16);
                    g.colorRange = Get<float>(s + 20);
                    g.wavePeriod = Get<float>(s + 24);
                    g.flags = s[28];
                }
            });
            db.grass[id] = g;
        }
        else if (!strcmp(type, "LTEX"))
        {
            std::vector<uint32_t> list;
            Subrecords(d, n, [&](const char* t, const uint8_t* s, uint32_t len) {
                if (!strcmp(t, "GNAM") && len >= 4)
                    list.push_back(Remap(Get<uint32_t>(s)));
            });
            db.ltexGrass[id] = list;
        }
        else if (!strcmp(type, "WRLD"))
        {
            WorldInfo w;
            w.formID = id;
            Subrecords(d, n, [&](const char* t, const uint8_t* s, uint32_t len) {
                if (!strcmp(t, "EDID"))
                    w.editorID.assign((const char*)s, strnlen((const char*)s, len));
            });
            db.worlds[id] = w;
        }
        else if (!strcmp(type, "CELL"))
        {
            CellInfo c;
            c.formID = id;
            c.world = world;
            c.loadIndex = pf.loadIndex;
            Subrecords(d, n, [&](const char* t, const uint8_t* s, uint32_t len) {
                if (!strcmp(t, "DATA") && len >= 1)
                    c.flags = s[0];
                else if (!strcmp(t, "XCLC") && len >= 8)
                {
                    c.x = Get<int32_t>(s);
                    c.y = Get<int32_t>(s + 4);
                    c.hasGrid = true;
                }
                else if (!strcmp(t, "XCLW") && len >= 4)
                {
                    c.waterHeight = Get<float>(s);
                    c.hasWaterHeight = true;
                }
            });
            if (!(c.flags & 1))
            {  // exterior only
                auto it = db.cells.find(id);
                // An override without XCLC keeps the original grid position.
                if (it != db.cells.end() && !c.hasGrid)
                {
                    c.x = it->second.x;
                    c.y = it->second.y;
                    c.hasGrid = it->second.hasGrid;
                }
                db.cells[id] = c;
            }
            lastCell = id;
        }
        else if (!strcmp(type, "LAND"))
        {
            uint32_t owner = cell ? cell : lastCell;
            if (!owner)
                return;
            ++db.landRecords;
            auto land = std::make_unique<LandInfo>();
            land->formID = id;
            land->cell = owner;
            land->loadIndex = pf.loadIndex;
            Layer* current = nullptr;
            Subrecords(d, n, [&](const char* t, const uint8_t* s, uint32_t len) {
                if (!strcmp(t, "VHGT") && len >= 4 + kVerts * kVerts)
                {
                    float offset = Get<float>(s);
                    const int8_t* delta = (const int8_t*)(s + 4);
                    float rowStart = offset;
                    for (int r = 0; r < kVerts; ++r)
                    {
                        rowStart += delta[r * kVerts];
                        float h = rowStart;
                        land->heights[r * kVerts] = h * 8.f;
                        for (int c = 1; c < kVerts; ++c)
                        {
                            h += delta[r * kVerts + c];
                            land->heights[r * kVerts + c] = h * 8.f;
                        }
                    }
                    land->hasHeights = true;
                }
                else if (!strcmp(t, "VCLR") && len >= kVerts * kVerts * 3)
                {
                    memcpy(land->colors, s, sizeof land->colors);
                    land->hasColors = true;
                }
                else if (!strcmp(t, "BTXT") && len >= 8)
                {
                    int q = s[4] & 3;
                    land->baseTexture[q] = Remap(Get<uint32_t>(s));
                    current = nullptr;
                }
                else if (!strcmp(t, "ATXT") && len >= 8)
                {
                    land->layers.emplace_back();
                    current = &land->layers.back();
                    current->texture = Remap(Get<uint32_t>(s));
                    current->quadrant = s[4] & 3;
                    current->layer = Get<uint16_t>(s + 6);
                }
                else if (!strcmp(t, "VTXT") && current)
                {
                    for (uint32_t i = 0; i + 8 <= len; i += 8)
                    {
                        uint16_t pos = Get<uint16_t>(s + i);
                        float op = Get<float>(s + i + 4);
                        if (pos < 17 * 17)
                            current->opacity[pos] = std::max(0.f, std::min(1.f, op));
                    }
                }
            });
            auto& slot = db.landByCell[owner];
            if (!slot || slot->loadIndex <= land->loadIndex)
                slot = std::move(land);
        }
    }
};

// ---------------------------------------------------------------------------
// Placement

struct BakeStats
{
    size_t cells = 0, grassCells = 0, points = 0;
};

// Texture weights at one landscape vertex (global vertex coords 0..32).
static void VertexWeights(const LandInfo& L, int c, int r, std::vector<std::pair<uint32_t, float>>& w)
{
    w.clear();
    int q = (r > 16 ? 2 : 0) + (c > 16 ? 1 : 0);
    int lc = c - ((q & 1) ? 16 : 0), lr = r - ((q & 2) ? 16 : 0);
    int pos = lr * 17 + lc;
    w.push_back({L.baseTexture[q], 1.f});
    // Layers in ascending layer order, alpha-blended over what is below.
    std::vector<const Layer*> ls;
    for (const auto& l : L.layers)
        if (l.quadrant == q)
            ls.push_back(&l);
    std::stable_sort(ls.begin(), ls.end(), [](const Layer* a, const Layer* b) { return a->layer < b->layer; });
    for (const Layer* l : ls)
    {
        float a = l->opacity[pos];
        if (a <= 0)
            continue;
        for (auto& e : w)
            e.second *= (1 - a);
        w.push_back({l->texture, a});
    }
}

static float HeightAt(const float* h, float lx, float ly)
{
    // lx, ly in cell-local units (0..4096)
    float fx = std::max(0.f, std::min(31.999f, lx / 128.f)), fy = std::max(0.f, std::min(31.999f, ly / 128.f));
    int ix = int(fx), iy = int(fy);
    float tx = fx - ix, ty = fy - iy;
    float a = h[iy * kVerts + ix], b = h[iy * kVerts + ix + 1];
    float c = h[(iy + 1) * kVerts + ix], d = h[(iy + 1) * kVerts + ix + 1];
    return (a * (1 - tx) + b * tx) * (1 - ty) + (c * (1 - tx) + d * tx) * ty;
}

static bool WaterOK(const GrassInfo& g, float h, bool hasWater, float water)
{
    if (!hasWater)
    {
        // No water in the cell: "below water" grasses can't grow, others can.
        return g.waterType != 2 && g.waterType != 3;
    }
    float amt = g.waterAmount, above = h - water;
    switch (g.waterType)
    {
        case 0: return above >= amt;                      // above, at least
        case 1: return above >= 0 && above <= amt;        // above, at most
        case 2: return -above >= amt;                     // below, at least
        case 3: return above <= 0 && -above <= amt;       // below, at most
        case 4: return std::fabs(above) >= amt;           // either, at least
        case 5: return std::fabs(above) <= amt;           // either, at most
        case 6: return above < 0 || above <= amt;         // either, at most above
        case 7: return above > 0 || -above <= amt;        // either, at most below
        default: return true;
    }
}

struct WorldBake
{
    FileHeader header{};
    std::vector<TypeEntry> types;
    std::vector<std::pair<std::pair<int, int>, CellBlock>> cells;  // (y,x) sort key
};

static bool BakeWorld(const Database& db, const WorldInfo& world, WorldBake& out, BakeStats& st)
{
    std::map<uint32_t, uint8_t> typeIndex;
    std::vector<std::pair<uint32_t, float>> w, sum;
    int minX = INT32_MAX, minY = INT32_MAX, maxX = INT32_MIN, maxY = INT32_MIN;

    for (const auto& kv : db.cells)
    {
        const CellInfo& c = kv.second;
        if (c.world != world.formID || !c.hasGrid)
            continue;
        auto lit = db.landByCell.find(c.formID);
        if (lit == db.landByCell.end() || !lit->second->hasHeights)
            continue;
        const LandInfo& L = *lit->second;
        ++st.cells;

        std::unique_ptr<CellBlock> blk(new CellBlock());
        memset(blk.get(), 0, sizeof(CellBlock));
        bool hasWater = (c.flags & 2) != 0;
        float water = c.hasWaterHeight ? c.waterHeight : 0.f;
        blk->hasWater = hasWater;
        blk->waterHeight = water;
        float hmin = 1e30f, hmax = -1e30f;
        for (float h : L.heights)
        {
            hmin = std::min(hmin, h);
            hmax = std::max(hmax, h);
        }
        blk->heightBase = std::floor(hmin);
        for (int i = 0; i < kVerts * kVerts; ++i)
            blk->heights[i] = uint16_t(std::min(65535.f, std::max(0.f, std::round(L.heights[i] - blk->heightBase))));

        int points = 0;
        for (int j = 0; j < kGrid; ++j)
        {
            for (int i = 0; i < kGrid; ++i)
            {
                int idx = j * kGrid + i;
                blk->type[idx] = kNoGrass;
                // Average texture weights of the 4 surrounding vertices.
                sum.clear();
                for (int dy = 0; dy < 2; ++dy)
                    for (int dx = 0; dx < 2; ++dx)
                    {
                        VertexWeights(L, i + dx, j + dy, w);
                        for (auto& e : w)
                        {
                            auto it = std::find_if(sum.begin(), sum.end(), [&](auto& s) { return s.first == e.first; });
                            if (it == sum.end())
                                sum.push_back({e.first, e.second * 0.25f});
                            else
                                it->second += e.second * 0.25f;
                        }
                    }
                // Pick a texture in proportion to its weight (deterministic).
                float total = 0;
                for (auto& s : sum)
                    total += s.second;
                if (total <= 0)
                    continue;
                float rnd = (Hash(world.formID, uint32_t(c.x) * 33 + i, uint32_t(c.y) * 33 + j, 1) & 0xFFFFFF) /
                            float(0x1000000) * total;
                uint32_t tex = sum.back().first;
                for (auto& s : sum)
                {
                    if (rnd < s.second)
                    {
                        tex = s.first;
                        break;
                    }
                    rnd -= s.second;
                }
                auto lt = db.ltexGrass.find(tex);
                if (tex == 0 || lt == db.ltexGrass.end() || lt->second.empty())
                    continue;
                const auto& list = lt->second;
                uint32_t gid =
                    list[Hash(world.formID, uint32_t(c.x) * 33 + i, uint32_t(c.y) * 33 + j, 2) % list.size()];
                auto git = db.grass.find(gid);
                if (git == db.grass.end() || git->second.density == 0)
                    continue;
                const GrassInfo& g = git->second;

                float lx = (i + 0.5f) * 128.f, ly = (j + 0.5f) * 128.f;
                float h = HeightAt(L.heights, lx, ly);
                // Slope from the surrounding vertices.
                float h00 = L.heights[j * kVerts + i], h10 = L.heights[j * kVerts + i + 1];
                float h01 = L.heights[(j + 1) * kVerts + i], h11 = L.heights[(j + 1) * kVerts + i + 1];
                float gx = ((h10 - h00) + (h11 - h01)) / (2 * 128.f), gy = ((h01 - h00) + (h11 - h10)) / (2 * 128.f);
                float slope = std::atan(std::sqrt(gx * gx + gy * gy)) * 57.29578f;
                int maxSlope = g.maxSlope ? g.maxSlope : 90;
                if (slope < g.minSlope || slope > maxSlope)
                    continue;
                if (!WaterOK(g, h, hasWater, water))
                    continue;

                auto ti = typeIndex.find(gid);
                uint8_t t;
                if (ti == typeIndex.end())
                {
                    if (out.types.size() >= 254)
                        continue;
                    t = uint8_t(out.types.size());
                    typeIndex[gid] = t;
                    TypeEntry e{};
                    e.formID = gid;
                    strncpy(e.editorID, g.editorID.c_str(), sizeof e.editorID - 1);
                    e.density = g.density;
                    e.minSlope = g.minSlope;
                    e.maxSlope = g.maxSlope;
                    e.flags = g.flags;
                    e.positionRange = g.positionRange;
                    e.heightRange = g.heightRange;
                    e.colorRange = g.colorRange;
                    e.wavePeriod = g.wavePeriod;
                    e.colorR = g.rgb[0];
                    e.colorG = g.rgb[1];
                    e.colorB = g.rgb[2];
                    e.hasColor = g.hasColor;
                    e.modelHeight = g.height;
                    out.types.push_back(e);
                }
                else
                {
                    t = ti->second;
                }
                blk->type[idx] = t;
                blk->density[idx] = std::min<uint8_t>(100, g.density);
                // Vertex colour, averaged over the 4 vertices.
                uint32_t rgb[3] = {255, 255, 255};
                if (L.hasColors)
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        uint32_t s = 0;
                        for (int dy = 0; dy < 2; ++dy)
                            for (int dx = 0; dx < 2; ++dx)
                                s += L.colors[((j + dy) * kVerts + i + dx) * 3 + k];
                        rgb[k] = s / 4;
                    }
                }
                blk->color[idx] = uint16_t(((rgb[0] >> 3) << 11) | ((rgb[1] >> 2) << 5) | (rgb[2] >> 3));
                ++points;
            }
        }
        if (!points)
            continue;
        ++st.grassCells;
        st.points += size_t(points);
        minX = std::min(minX, c.x);
        maxX = std::max(maxX, c.x);
        minY = std::min(minY, c.y);
        maxY = std::max(maxY, c.y);
        out.cells.push_back({{c.y, c.x}, *blk});
    }
    std::sort(out.cells.begin(), out.cells.end(), [](auto& a, auto& b) { return a.first < b.first; });
    FileHeader& h = out.header;
    memcpy(h.magic, kMagic, 4);
    h.version = glodfmt::kVersion;
    h.worldFormID = world.formID;
    strncpy(h.editorID, world.editorID.c_str(), sizeof h.editorID - 1);
    h.minX = minX;
    h.minY = minY;
    h.maxX = maxX;
    h.maxY = maxY;
    h.grid = kGrid;
    h.numTypes = uint32_t(out.types.size());
    h.numCells = uint32_t(out.cells.size());
    return !out.cells.empty();
}

// Written to a temporary file and renamed, so a cancelled or failed bake
// never leaves a half-written map behind for the game.
static bool WriteWorld(const WorldBake& b, const std::string& path, uint32_t loadOrderHash)
{
    const std::string tmp = path + ".tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f)
        return false;
    FileHeader h = b.header;
    h.loadOrderHash = loadOrderHash;
    fwrite(&h, sizeof h, 1, f);
    if (!b.types.empty())
        fwrite(b.types.data(), sizeof(TypeEntry), b.types.size(), f);
    uint32_t offset = uint32_t(sizeof h + sizeof(TypeEntry) * b.types.size() + sizeof(CellIndex) * b.cells.size());
    for (const auto& c : b.cells)
    {
        CellIndex ci{int16_t(c.first.second), int16_t(c.first.first), offset};
        fwrite(&ci, sizeof ci, 1, f);
        offset += sizeof(CellBlock);
    }
    for (const auto& c : b.cells)
        fwrite(&c.second, sizeof(CellBlock), 1, f);
    bool ok = !ferror(f);
    ok = (fclose(f) == 0) && ok;
    if (ok)
        ok = plat::MoveReplacing(tmp, path);
    if (!ok)
        remove(tmp.c_str());
    return ok;
}

// Grass map file names are the worldspace FormID: 8 hex digits + ".glod".
static bool IsMapName(const std::string& n)
{
    if (n.size() != 13 || Lower(n.substr(8)) != ".glod")
        return false;
    for (int i = 0; i < 8; ++i)
        if (!isxdigit((unsigned char)n[i]))
            return false;
    return true;
}

// ---------------------------------------------------------------------------
// Load order

static std::vector<std::string> ReadPluginsTxt(const std::string& path)
{
    std::vector<std::string> out;
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line))
    {
        line = Trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';')
            continue;
        if (line[0] == '*')
            line = line.substr(1);  // newer-style active marker
        std::string lo = Lower(line);
        if (lo.size() > 4 && (lo.substr(lo.size() - 4) == ".esp" || lo.substr(lo.size() - 4) == ".esm"))
            out.push_back(line);
    }
    return out;
}

static std::string GuessPluginsTxt(const std::string& dataDir)
{
    // Steam + Proton layout: <library>/steamapps/common/Oblivion/Data and
    // <library>/steamapps/compatdata/22330/pfx/.../AppData/Local/Oblivion/Plugins.txt
    std::string d = dataDir;
    while (!d.empty() && d.back() == '/')
        d.pop_back();
    size_t s = d.rfind("/steamapps/");
    if (s == std::string::npos)
        return "";
    std::string base = d.substr(0, s) + "/steamapps/compatdata/22330/pfx/drive_c/users/steamuser/";
    for (const char* rel :
         {"AppData/Local/Oblivion/Plugins.txt", "Local Settings/Application Data/Oblivion/Plugins.txt"})
    {
        std::string p = base + rel;
        std::string dir = p.substr(0, p.rfind('/'));
        std::string f = FindInDir(dir, "Plugins.txt");
        if (!f.empty())
            return f;
    }
    return "";
}

// ---------------------------------------------------------------------------
// Mod Organizer 2: build the same layered Data folder the game sees when MO2
// launches it (game Data + enabled mods in priority order + overwrite).

struct Mo2Setup
{
    std::string instance, profile, profileDir, modsDir, overwriteDir, gameData;
    std::vector<std::string> enabledMods;  // lowest priority first
    std::vector<std::string> roots;        // lowest priority first
};

#ifndef _WIN32
// The Wine or Proton prefix MO2 runs in (the folder holding drive_c), found from MO2's own folder; empty outside one.
static std::string g_prefix;
static void FindPrefix(const std::string& instance)
{
    size_t at = instance.find("/drive_c/");
    if (at == std::string::npos && instance.size() >= 8 && instance.compare(instance.size() - 8, 8, "/drive_c") == 0)
        at = instance.size() - 8;
    g_prefix = at == std::string::npos ? std::string() : instance.substr(0, at);
}
#endif

// MO2 stores Windows paths, e.g. @ByteArray(Z:\\home\\me\\Oblivion) or Z:/home/me.
static std::string Mo2Path(std::string v, const std::string& baseDir)
{
    v = Trim(v);
    if (v.compare(0, 11, "@ByteArray(") == 0 && v.back() == ')')
        v = v.substr(11, v.size() - 12);
    if (v.size() >= 2 && v.front() == '"' && v.back() == '"')
        v = v.substr(1, v.size() - 2);
    std::string out;
    for (size_t i = 0; i < v.size(); ++i)
    {
        if (v[i] == '\\')
        {
            if (i + 1 < v.size() && v[i + 1] == '\\')
                ++i;
            out += '/';
        }
        else
            out += v[i];
    }
    size_t b = out.find("%BASE_DIR%");
    if (b != std::string::npos)
        out.replace(b, 10, baseDir);
#ifndef _WIN32
    if (out.size() >= 2 && (out[0] == 'Z' || out[0] == 'z') && out[1] == ':')
        out = out.substr(2);  // Wine's Z: = /
    else if (out.size() >= 2 && out[1] == ':' && isalpha((unsigned char)out[0]) && !g_prefix.empty())
    {
        // C: is the prefix's own drive; other letters are Wine's links in dosdevices
        const char drive = (char)tolower((unsigned char)out[0]);
        out = (drive == 'c' ? g_prefix + "/drive_c" : g_prefix + "/dosdevices/" + drive + ":") + out.substr(2);
    }
    // Windows ignores case, so MO2's paths may not match the folders' own: find each one as it is on disk.
    if (!out.empty() && out[0] == '/' && !IsDir(out))
    {
        std::string real;
        size_t i = 1;
        while (i <= out.size())
        {
            size_t j = out.find('/', i);
            if (j == std::string::npos)
                j = out.size();
            const std::string part = out.substr(i, j - i);
            if (!part.empty())
            {
                std::string found = FindInDir(real.empty() ? "/" : real, part);
                if (found.empty())
                {
                    real += "/" + out.substr(i);
                    break;
                }
                real = found[0] == '/' && found[1] == '/' ? found.substr(1) : found;
            }
            i = j + 1;
        }
        if (!real.empty())
            out = real;
    }
#endif
    while (out.size() > 1 && out.back() == '/')
        out.pop_back();
    return out;
}

static std::map<std::string, std::string> ReadIniFlat(const std::string& path)
{
    std::map<std::string, std::string> kv;  // "section/key" (lower case) -> value
    std::ifstream f(path);
    std::string line, sec;
    while (std::getline(f, line))
    {
        line = Trim(line);
        if (line.empty() || line[0] == ';' || line[0] == '#')
            continue;
        if (line[0] == '[' && line.back() == ']')
        {
            sec = Lower(line.substr(1, line.size() - 2));
            continue;
        }
        size_t eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        kv[sec + "/" + Lower(Trim(line.substr(0, eq)))] = Trim(line.substr(eq + 1));
    }
    return kv;
}

static bool LoadMo2(const std::string& instance, const std::string& profileArg, const std::string& dataArg, Mo2Setup& m,
                    std::string& err)
{
    m.instance = instance;
    while (m.instance.size() > 1 && m.instance.back() == '/')
        m.instance.pop_back();
#ifndef _WIN32
    FindPrefix(m.instance);
#endif
    std::string iniPath = FindInDir(m.instance, "ModOrganizer.ini");
    if (iniPath.empty())
    {
        err = "ModOrganizer.ini not found in " + m.instance;
        return false;
    }
    auto ini = ReadIniFlat(iniPath);
    auto get = [&](const char* k) {
        auto it = ini.find(k);
        return it == ini.end() ? std::string() : it->second;
    };
    std::string base = get("settings/base_directory");
    base = base.empty() ? m.instance : Mo2Path(base, m.instance);
    auto dir = [&](const char* key, const char* def) {
        std::string v = get(key);
        return v.empty() ? base + "/" + def : Mo2Path(v, base);
    };
    m.modsDir = dir("settings/mod_directory", "mods");
    m.overwriteDir = dir("settings/overwrite_directory", "overwrite");
    std::string profilesDir = dir("settings/profiles_directory", "profiles");
    m.profile = profileArg.empty() ? Mo2Path(get("general/selected_profile"), base) : profileArg;
    if (m.profile.empty())
        m.profile = "Default";
    m.profileDir = profilesDir + "/" + m.profile;
    if (!IsDir(m.profileDir))
    {
        err = "MO2 profile folder not found: " + m.profileDir;
        return false;
    }
    m.gameData = dataArg;
    if (m.gameData.empty())
    {
        std::string game = Mo2Path(get("general/gamepath"), base);
        if (!game.empty())
        {
            std::string d = FindInDir(game, "Data");
            m.gameData = d.empty() ? game + "/Data" : d;
        }
    }
    if (m.gameData.empty() || !IsDir(m.gameData))
    {
        err = "game Data folder not found (" + m.gameData + "); pass --data";
        return false;
    }
    // modlist.txt: highest priority first; "+" enabled, "-" disabled, "*" unmanaged.
    std::ifstream ml(m.profileDir + "/modlist.txt");
    if (!ml)
    {
        err = "modlist.txt not found in " + m.profileDir;
        return false;
    }
    std::vector<std::string> mods;
    std::string line;
    while (std::getline(ml, line))
    {
        line = Trim(line);
        if (line.size() < 2 || line[0] != '+')
            continue;
        std::string name = line.substr(1);
        if (name.size() > 10 && name.compare(name.size() - 10, 10, "_separator") == 0)
            continue;
        std::string path = m.modsDir + "/" + name;
        if (!IsDir(path))
        {
            fprintf(stderr, "  warning: MO2 mod folder missing, skipped: %s\n", path.c_str());
            continue;
        }
        mods.push_back(name);
    }
    std::reverse(mods.begin(), mods.end());
    m.enabledMods = mods;
    m.roots.push_back(m.gameData);
    for (const auto& n : mods)
        m.roots.push_back(m.modsDir + "/" + n);
    if (IsDir(m.overwriteDir))
        m.roots.push_back(m.overwriteDir);
    return true;
}

// Finds a file by name in the highest-priority root that has it.
static std::string FindInRoots(const std::vector<std::string>& roots, const std::string& name)
{
    for (auto it = roots.rbegin(); it != roots.rend(); ++it)
    {
        std::string f = FindInDir(*it, name);
        if (!f.empty())
            return f;
    }
    return "";
}

static void Usage()
{
    printf("%s - bakes distant-grass maps for the GrassLOD Oblivion plugin\n\n"
           "Usage: glodbake --data <Oblivion/Data folder> [options]\n"
           "       glodbake --mo2 <Mod Organizer 2 folder> [options]\n"
           "       glodbake          (no folder: next to ModOrganizer.ini, in the\n"
           "                          Oblivion or Data folder, or the installed game)\n\n"
           "Options:\n"
           "  --data DIR        Oblivion's Data folder (required without --mo2)\n"
           "  --mo2 DIR         Read mods the way Mod Organizer 2 shows them to the\n"
           "                    game: game Data + enabled mods by priority + overwrite,\n"
           "                    with the MO2 profile's plugin list and load order.\n"
           "                    Output goes to MO2's overwrite folder.\n"
           "  --profile NAME    MO2 profile (default: the one selected in MO2).\n"
           "  --plugins FILE    Plugins.txt listing active plugins. If omitted, the\n"
           "                    game's own (Windows: %%LOCALAPPDATA%%\\Oblivion, Linux:\n"
           "                    Steam/Proton) is used; otherwise only Oblivion.esm.\n"
           "  --listed-order    Use the order in Plugins.txt instead of file dates\n"
           "                    (Oblivion itself orders plugins by file date).\n"
           "  --world NAME      Only bake this worldspace (editor ID, e.g. Tamriel).\n"
           "  --out DIR         Output folder (default: <data>/GrassLOD).\n"
           "  -v                Verbose.\n",
           kToolVersion);
}

// Without --data/--mo2: look where glodbake was put, then for the installed game.
static void AutoDetect(std::string& dataDir, std::string& mo2Dir)
{
    std::string exe = plat::ExeDir();
    if (!FindInDir(exe, "ModOrganizer.ini").empty())
    {
        mo2Dir = exe;
        printf("Found Mod Organizer 2 next to glodbake: %s\n", exe.c_str());
        return;
    }
    for (const std::string& d : {exe + "/Data", exe, plat::RegistryGameDir() + "/Data"})
    {
        if (d.size() > 5 && !FindInDir(d, "Oblivion.esm").empty())
        {
            dataDir = d;
            printf("Using the Oblivion Data folder %s\n", d.c_str());
            return;
        }
    }
}

static int Run(int argc, char** argv)
{
    std::string dataDir, pluginsTxt, onlyWorld, outDir, mo2Dir, mo2Profile;
    bool listedOrder = false;
    for (int i = 1; i < argc; ++i)
    {
        std::string a = argv[i];
        auto val = [&](std::string& dst) {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "%s needs a value\n", a.c_str());
                exit(2);
            }
            dst = argv[++i];
        };
        if (a == "--data")
            val(dataDir);
        else if (a == "--plugins")
            val(pluginsTxt);
        else if (a == "--world")
            val(onlyWorld);
        else if (a == "--out")
            val(outDir);
        else if (a == "--listed-order")
            listedOrder = true;
        else if (a == "--mo2")
            val(mo2Dir);
        else if (a == "--profile")
            val(mo2Profile);
        else if (a == "-v")
            g_verbose = true;
        else if (a == "-h" || a == "--help")
        {
            Usage();
            return 0;
        }
        else
        {
            fprintf(stderr, "Unknown option %s\n\n", a.c_str());
            Usage();
            return 2;
        }
    }
    printf("%s\n", kToolVersion);
    for (std::string* p : {&dataDir, &pluginsTxt, &outDir, &mo2Dir})
        if (!p->empty())
            *p = plat::NormDir(*p);
    if (dataDir.empty() && mo2Dir.empty())
    {
        AutoDetect(dataDir, mo2Dir);
        if (dataDir.empty() && mo2Dir.empty())
        {
            printf("\nOblivion not found. Put glodbake in your Oblivion folder (or Mod Organizer 2\n"
                   "folder) and run it again, or tell it where the game is:\n\n");
            Usage();
            return 2;
        }
    }
    std::vector<std::string> roots;  // data folders, lowest priority first
    std::vector<std::string> active;
    if (!mo2Dir.empty())
    {
        Mo2Setup m;
        std::string err;
        if (!LoadMo2(mo2Dir, mo2Profile, dataDir, m, err))
        {
            fprintf(stderr, "Mod Organizer 2: %s\n", err.c_str());
            return 1;
        }
        dataDir = m.gameData;
        roots = m.roots;
        printf("Mod Organizer 2 profile \"%s\": game Data + %zu enabled mod(s)%s\n", m.profile.c_str(),
               m.enabledMods.size(), IsDir(m.overwriteDir) ? " + overwrite" : "");
        if (g_verbose)
            for (auto it = m.enabledMods.rbegin(); it != m.enabledMods.rend(); ++it)
                printf("    mod: %s\n", it->c_str());
        if (outDir.empty())
            outDir = m.overwriteDir + "/GrassLOD";
        // MO2 keeps the active plugins and their order in the profile.
        std::string pl = pluginsTxt.empty() ? FindInDir(m.profileDir, "plugins.txt") : pluginsTxt;
        if (pl.empty())
        {
            fprintf(stderr, "plugins.txt not found in %s\n", m.profileDir.c_str());
            return 1;
        }
        active = ReadPluginsTxt(pl);
        std::string lo = FindInDir(m.profileDir, "loadorder.txt");
        if (!lo.empty())
        {
            std::vector<std::string> order = ReadPluginsTxt(lo);
            std::set<std::string> on;
            for (auto& a : active)
                on.insert(Lower(a));
            std::vector<std::string> sorted;
            for (auto& o : order)
                if (on.count(Lower(o)))
                {
                    sorted.push_back(o);
                    on.erase(Lower(o));
                }
            for (auto& a : active)
                if (on.count(Lower(a)))
                    sorted.push_back(a);  // active but not in loadorder.txt
            active = sorted;
        }
        listedOrder = true;
        printf("Active plugins from %s%s\n", pl.c_str(), lo.empty() ? "" : " (order from loadorder.txt)");
    }
    else
    {
        if (dataDir.empty())
        {
            Usage();
            return 2;
        }
        while (dataDir.size() > 1 && dataDir.back() == '/')
            dataDir.pop_back();
        if (!IsDir(dataDir))
        {
            fprintf(stderr, "Data folder not found: %s\n", dataDir.c_str());
            return 1;
        }
        roots.push_back(dataDir);
        if (outDir.empty())
            outDir = dataDir + "/GrassLOD";
        if (pluginsTxt.empty())
            pluginsTxt = GuessPluginsTxt(dataDir);
        if (pluginsTxt.empty() && !plat::GameAppDataDir().empty())
            pluginsTxt = FindInDir(plat::GameAppDataDir(), "Plugins.txt");
        if (!pluginsTxt.empty())
        {
            if (!IsFile(pluginsTxt))
            {
                fprintf(stderr, "Plugins.txt not found: %s\n", pluginsTxt.c_str());
                return 1;
            }
            active = ReadPluginsTxt(pluginsTxt);
            printf("Active plugins from %s\n", pluginsTxt.c_str());
        }
        else
        {
            printf("No Plugins.txt found; using Oblivion.esm only (pass --plugins to include mods)\n");
        }
    }
    if (std::none_of(active.begin(), active.end(), [](const std::string& s) { return Lower(s) == "oblivion.esm"; }))
        active.insert(active.begin(), "Oblivion.esm");

    std::vector<PluginFile> plugins;
    std::set<std::string> seen;
    for (const auto& name : active)
    {
        if (!seen.insert(Lower(name)).second)
        {
            fprintf(stderr, "  note: %s is listed twice in Plugins.txt; using it once\n", name.c_str());
            continue;
        }
        PluginFile pf;
        pf.name = name;
        pf.path = FindInRoots(roots, name);
        if (pf.path.empty())
        {
            fprintf(stderr, "  warning: %s is listed but not in the Data folder, skipped\n", name.c_str());
            continue;
        }
        std::string err;
        if (!ReadHeader(pf, err))
        {
            fprintf(stderr, "  warning: %s: %s, skipped\n", name.c_str(), err.c_str());
            continue;
        }
        pf.mtime = MTime(pf.path);
        plugins.push_back(pf);
    }
    if (plugins.empty())
    {
        fprintf(stderr, "Oblivion.esm not found in %s\n", dataDir.c_str());
        return 1;
    }
    // Oblivion: masters (ESM flag) first, then by file date.
    std::stable_sort(plugins.begin(), plugins.end(), [&](const PluginFile& a, const PluginFile& b) {
        if (a.isMaster != b.isMaster)
            return a.isMaster;
        if (listedOrder)
            return false;
        return a.mtime < b.mtime;
    });
    if (plugins.size() > 255)
    {
        fprintf(stderr, "More than 255 plugins\n");
        return 1;
    }
    std::map<std::string, int> loadIndexByName;
    uint32_t loadOrderHash = 2166136261u;
    for (size_t i = 0; i < plugins.size(); ++i)
    {
        plugins[i].loadIndex = int(i);
        loadIndexByName[Lower(plugins[i].name)] = int(i);
        for (char ch : Lower(plugins[i].name))
        {
            loadOrderHash ^= uint8_t(ch);
            loadOrderHash *= 16777619u;
        }
        loadOrderHash ^= 0xFF;
        loadOrderHash *= 16777619u;
    }

    Database db;
    printf("Reading %zu plugin(s):\n", plugins.size());
    for (const auto& pf : plugins)
    {
        bool missing = false;
        for (const auto& m : pf.masters)
            if (!loadIndexByName.count(Lower(m)) || loadIndexByName[Lower(m)] >= pf.loadIndex)
            {
                fprintf(stderr, "  warning: %s needs master %s, which is missing or loads after it; skipped\n",
                        pf.name.c_str(), m.c_str());
                missing = true;
            }
        if (missing)
            continue;
        printf("  [%02X] %s\n", pf.loadIndex, pf.name.c_str());
        PluginReader r(db, pf, loadIndexByName);
        std::string err;
        if (!r.Run(err))
            fprintf(stderr, "  warning: %s: %s (stopped reading this file)\n", pf.name.c_str(), err.c_str());
    }
    printf(
        "Found %zu worldspaces, %zu exterior cells, %zu landscape records, %zu landscape textures, %zu grass types\n",
        db.worlds.size(), db.cells.size(), db.landRecords, db.ltexGrass.size(), db.grass.size());

    // Grass colours from the real grass textures (BSA archives + loose files).
    {
        assets::AssetStore store(roots);
        std::vector<std::string> warn;
        int nb = store.IndexArchives(warn);
        for (auto& w : warn)
            fprintf(stderr, "  warning: %s\n", w.c_str());
        printf("Indexed %d archive(s), %zu files\n", nb, store.IndexedFiles());
        int found = 0, total = 0, heights = 0;
        for (auto& kv : db.grass)
        {
            GrassInfo& g = kv.second;
            ++total;
            std::string why;
            std::vector<uint8_t> nif, dds;
            std::string mesh = "meshes\\" + assets::NormPath(g.model), tex, src;
            if (g.model.empty())
                why = "no model";
            else if (!store.Read(mesh, nif))
                why = "model not found: " + mesh;
            else if (assets::NifHeight(nif, g.height), (tex = assets::NifTexture(nif)).empty())
                why = "no texture in " + mesh;  // (height is measured either way)
            else if (!store.Read(tex, dds, &src))
                why = "texture not found: " + tex;
            else if (!assets::DdsAverage(dds, g.rgb, why))
                why = tex + ": " + why;
            else
            {
                g.hasColor = true;
                ++found;
            }
            if (g.height > 0)
                ++heights;
            if (g_verbose)
            {
                if (g.hasColor)
                    printf("    %-28s %3d %3d %3d  height %5.1f  %s (%s)\n", g.editorID.c_str(), g.rgb[0], g.rgb[1],
                           g.rgb[2], g.height, tex.c_str(), src.c_str());
                else
                    printf("    %-28s no colour: %s\n", g.editorID.c_str(), why.c_str());
            }
        }
        printf("Grass colours read from textures for %d of %d grass types%s\n", found, total,
               found < total ? " (others use the default green; -v lists them)" : "");
        printf("Grass heights read from models for %d of %d grass types\n", heights, total);
    }

    if (!plat::MakeDir(outDir) && !IsDir(outDir))
    {
        fprintf(stderr, "Cannot create %s\n", outDir.c_str());
        return 1;
    }

    int written = 0;
    std::set<std::string> writtenNames;
    for (const auto& kv : db.worlds)
    {
        const WorldInfo& w = kv.second;
        if (!onlyWorld.empty() && Lower(onlyWorld) != Lower(w.editorID))
            continue;
        WorldBake b;
        BakeStats st;
        if (!BakeWorld(db, w, b, st))
        {
            if (g_verbose)
                printf("  %-28s no grass (%zu landscape cells)\n", w.editorID.c_str(), st.cells);
            continue;
        }
        char fname[32];
        snprintf(fname, sizeof fname, "%08X.glod", w.formID);
        std::string path = outDir + "/" + fname;
        if (!WriteWorld(b, path, loadOrderHash))
        {
            fprintf(stderr, "Cannot write %s\n", path.c_str());
            return 1;
        }
        double mb = (sizeof(FileHeader) + b.cells.size() * (sizeof(CellBlock) + sizeof(CellIndex))) / 1048576.0;
        printf("  %-28s %5zu cells with grass of %5zu, %2u grass types, %.1f MB -> %s\n", w.editorID.c_str(),
               st.grassCells, st.cells, b.header.numTypes, mb, fname);
        ++written;
        writtenNames.insert(Lower(fname));
    }
    // Maps of worldspaces that no longer have grass (a mod was removed) would
    // still be drawn; remove them. Only on full bakes, and only map files.
    if (written && onlyWorld.empty())
        if (DIR* d = opendir(outDir.c_str()))
        {
            while (dirent* e = readdir(d))
            {
                std::string n = e->d_name;
                if (!IsMapName(n) || writtenNames.count(Lower(n)))
                    continue;
                if (remove((outDir + "/" + n).c_str()) == 0)
                    printf("  removed old map %s (no grass there any more)\n", n.c_str());
            }
            closedir(d);
        }
    if (!written)
    {
        fprintf(stderr, "No grass maps written%s\n", onlyWorld.empty() ? "" : " (check --world)");
        return 1;
    }
    printf("Done. %d grass map(s) in %s\n", written, outDir.c_str());
    printf("Re-run this tool after changing mods that edit landscape or grass.\n");
    return 0;
}

int main(int argc, char** argv)
{
    plat::InitConsole();
    int r = Run(argc, argv);
    fflush(stdout);
    fflush(stderr);
    if (plat::OwnConsole())
        plat::WaitForEnter();  // double-clicked: keep the window open
    return r;
}
