#include "glod_grass.h"

#include <algorithm>
#include <cmath>
#include <cstring>

using namespace glodfmt;

namespace glod
{

bool GrassMap::Open(const std::string& path, std::string& err)
{
    Close();
    f = fopen(path.c_str(), "rb");
    if (!f)
    {
        err = "file not found";
        return false;
    }
    if (fread(&header, sizeof header, 1, f) != 1 || memcmp(header.magic, kMagic, 4) != 0)
    {
        err = "not a GrassLOD grass map";
        Close();
        return false;
    }
    if (header.version != kVersion || header.grid != uint32_t(kGrid))
    {
        err = "grass map from a different version; re-run glodbake";
        Close();
        return false;
    }
    if (header.numTypes > 255 || header.numCells > 1000000)
    {
        err = "corrupt header";
        Close();
        return false;
    }
    types.resize(header.numTypes);
    if (header.numTypes && fread(types.data(), sizeof(TypeEntry), header.numTypes, f) != header.numTypes)
    {
        err = "truncated type table";
        Close();
        return false;
    }
    std::vector<CellIndex> idx(header.numCells);
    if (header.numCells && fread(idx.data(), sizeof(CellIndex), header.numCells, f) != header.numCells)
    {
        err = "truncated cell index";
        Close();
        return false;
    }
    index.reserve(idx.size());
    for (const auto& c : idx)
        index[CellKey(c.x, c.y)] = c.offset;
    return true;
}

void GrassMap::Close()
{
    if (f)
        fclose(f);
    f = nullptr;
    index.clear();
    types.clear();
}

bool GrassMap::LoadCell(int x, int y, CellBlock& out) const
{
    auto it = index.find(CellKey(x, y));
    if (it == index.end() || !f)
        return false;
    if (fseek(f, long(it->second), SEEK_SET) != 0)
        return false;
    return fread(&out, sizeof out, 1, f) == 1;
}

float CellHeight(const CellBlock& c, float lx, float ly)
{
    float fx = (std::max)(0.f, (std::min)(31.999f, lx / 128.f)), fy = (std::max)(0.f, (std::min)(31.999f, ly / 128.f));
    int ix = int(fx), iy = int(fy);
    float tx = fx - ix, ty = fy - iy;
    auto H = [&](int x, int y) { return float(c.heights[y * kVerts + x]); };
    float h = (H(ix, iy) * (1 - tx) + H(ix + 1, iy) * tx) * (1 - ty) +
              (H(ix, iy + 1) * (1 - tx) + H(ix + 1, iy + 1) * tx) * ty;
    return h + c.heightBase;
}

void CellNormal(const CellBlock& c, float lx, float ly, float n[3])
{
    const float d = 64.f;
    float hx = CellHeight(c, lx + d, ly) - CellHeight(c, lx - d, ly);
    float hy = CellHeight(c, lx, ly + d) - CellHeight(c, lx, ly - d);
    float x = -hx / (2 * d), y = -hy / (2 * d), z = 1.f;
    float len = std::sqrt(x * x + y * y + z * z);
    n[0] = x / len;
    n[1] = y / len;
    n[2] = z / len;
}

namespace
{
uint32_t Fmix(uint32_t h)
{
    h ^= h >> 16;
    h *= 0x85EBCA6Bu;
    h ^= h >> 13;
    h *= 0xC2B2AE35u;
    h ^= h >> 16;
    return h;
}
uint32_t Hash(uint32_t a, uint32_t b, uint32_t c)
{
    return Fmix(Fmix(Fmix(a + 0x9E3779B9u) ^ (b * 0x85EBCA77u + 0x165667B1u)) ^ (c * 0xC2B2AE3Du + 0x27D4EB2Fu));
}
float U(uint32_t h) { return (h & 0xFFFFFF) / float(0x1000000); }

uint32_t Pack(float r, float g, float b)
{
    auto c = [](float v) { return uint32_t((std::max)(0.f, (std::min)(255.f, v * 255.f + 0.5f))); };
    return 0xFF000000u | (c(r) << 16) | (c(g) << 8) | c(b);
}
}  // namespace

// A single camera-facing card covers about as much as a crossed pair of the
// same width seen from a random angle when it is this much wider.
static const float kBillboardWidth = 1.25f;

void BuildCell(const CellBlock& cell, int cellX, int cellY, const std::vector<TypeEntry>& types, const CardParams& p,
               int lodLevel, float margin, BuiltCell& out)
{
    lodLevel = (std::max)(0, (std::min)(2, lodLevel));
    const int s = 1 << lodLevel;
    const float ox = cellX * kCellSize, oy = cellY * kCellSize;
    const float baseR = ((p.baseColor >> 16) & 0xFF) / 255.f, baseG = ((p.baseColor >> 8) & 0xFF) / 255.f,
                baseB = (p.baseColor & 0xFF) / 255.f;
    const float lt = (std::max)(0.f, (std::min)(1.f, p.landTint));
    out.x = cellX;
    out.y = cellY;
    out.lod = lodLevel;
    out.verts.clear();
    out.cards = 0;
    float bmin[3] = {1e30f, 1e30f, 1e30f}, bmax[3] = {-1e30f, -1e30f, -1e30f};

    for (int j = 0; j < kGrid; j += s)
    {
        for (int i = 0; i < kGrid; i += s)
        {
            // Coverage of this s x s patch, and a representative grass sample.
            int sumDensity = 0, pick = -1, pickCount = 0;
            for (int dj = 0; dj < s; ++dj)
                for (int di = 0; di < s; ++di)
                {
                    int idx = (j + dj) * kGrid + (i + di);
                    if (cell.type[idx] == kNoGrass)
                        continue;
                    sumDensity += cell.density[idx];
                    ++pickCount;  // reservoir pick: every sample has an equal chance
                    if (Hash(uint32_t(cellX * 977 + idx), uint32_t(cellY), 11) % uint32_t(pickCount) == 0)
                        pick = idx;
                }
            if (pick < 0)
                continue;
            float coverage = sumDensity / 100.f / float(s * s) * p.densityScale;
            uint32_t h0 = Hash(uint32_t(cellX * 32 + i), uint32_t(cellY * 32 + j), uint32_t(lodLevel));
            if (U(h0) >= (std::min)(1.f, coverage))
                continue;
            if (out.cards >= p.maxCardsPerCell)
                continue;

            const TypeEntry* t = cell.type[pick] < types.size() ? &types[cell.type[pick]] : nullptr;
            float heightRange = t ? (std::min)(0.8f, (std::max)(0.f, t->heightRange)) : 0.3f;
            float colorRange = t ? (std::min)(0.6f, (std::max)(0.f, t->colorRange)) : 0.2f;

            uint32_t h1 = Hash(h0, 1, 2), h2 = Hash(h0, 3, 4), h4 = Hash(h0, 7, 8);
            float lx = (i + U(h1) * s) * 128.f, ly = (j + U(h2) * s) * 128.f;
            float gz = CellHeight(cell, lx, ly);
            float sizeK = 1.f + (U(h4) * 2 - 1) * heightRange;
            float typeK = 1.f;
            if (p.referenceHeight > 0 && t && t->modelHeight > 0)
                typeK = (std::max)(0.5f, (std::min)(2.5f, t->modelHeight / p.referenceHeight));
            float height = p.cardHeight * typeK * sizeK * (1.f + 0.15f * lodLevel);
            float halfW = 0.5f * p.cardWidth * kBillboardWidth * s * (0.6f + 0.6f * U(Hash(h0, 9, 10)));
            halfW = (std::max)(1.f, (std::min)(16000.f, halfW));

            // Colour: the grass type's texture colour (or the default), tinted
            // by the landscape colour and a little per-card variation.
            uint16_t c565 = cell.color[pick];
            float vr = ((c565 >> 11) & 31) / 31.f, vg = ((c565 >> 5) & 63) / 63.f, vb = (c565 & 31) / 31.f;
            vr = 1 + (vr - 1) * lt;
            vg = 1 + (vg - 1) * lt;
            vb = 1 + (vb - 1) * lt;
            float tint = 1.f + (U(Hash(h0, 12, 13)) * 2 - 1) * colorRange * 0.5f;
            float cr = baseR, cg = baseG, cb = baseB;
            if (p.useTypeColors && t && t->hasColor)
            {
                cr = t->colorR / 255.f * p.typeColorGain;
                cg = t->colorG / 255.f * p.typeColorGain;
                cb = t->colorB / 255.f * p.typeColorGain;
            }
            // Flowers (a texture more red than green): seen from afar their colour stands out as bands along the
            // card rows, so it is drawn most of the way towards the default grass colour.
            const float ft = (std::max)(0.f, (std::min)(1.f, p.flowerTone));
            if (ft > 0 && cr > cg)
            {
                const float k = ft * (std::min)(1.f, (cr - cg) * 4.f);
                cr += (baseR - cr) * k;
                cg += (baseG - cg) * k;
                cb += (baseB - cb) * k;
            }
            uint32_t color = Pack(cr * vr * tint, cg * vg * tint, cb * vb * tint);

            // Terrain normal under the card. Very steep slopes are limited so
            // the shader's slope (-n.xy / n.z) stays sensible.
            float n[3];
            CellNormal(cell, lx, ly, n);
            if (n[2] < 0.3f)
            {
                float k = std::sqrt((1 - 0.09f) / (std::max)(1e-6f, n[0] * n[0] + n[1] * n[1]));
                n[0] *= k;
                n[1] *= k;
                n[2] = 0.3f;
            }
            auto b8 = [](float v) {
                return uint32_t((std::max)(0.f, (std::min)(255.f, (v * 0.5f + 0.5f) * 255.f + 0.5f)));
            };
            uint32_t key = 1 + Hash(h0, 21, 22) % 254;  // fade threshold, never 0 or 255
            uint32_t normalKey = (key << 24) | (b8(n[0]) << 16) | (b8(n[1]) << 8) | b8(n[2]);
            int16_t hw = int16_t(halfW + 0.5f), col = int16_t(Hash(h0, 14, 15) & 1);

            float cx = ox + lx, cy = oy + ly;
            const int16_t corner[4][2] = {{-1, 0}, {1, 0}, {1, 1}, {-1, 1}};
            for (const auto& c : corner)
                out.verts.push_back(GrassVertex{cx, cy, gz, height, normalKey, color, c[0], c[1], hw, col});
            ++out.cards;

            // Bounds: the card can face any direction, and its bottom edge
            // follows the slope by up to halfWidth * slope.
            float slope = std::sqrt(n[0] * n[0] + n[1] * n[1]) / n[2];
            float r = halfW + margin;
            bmin[0] = (std::min)(bmin[0], cx - r);
            bmax[0] = (std::max)(bmax[0], cx + r);
            bmin[1] = (std::min)(bmin[1], cy - r);
            bmax[1] = (std::max)(bmax[1], cy + r);
            bmin[2] = (std::min)(bmin[2], gz - halfW * slope - 50.f);
            bmax[2] = (std::max)(bmax[2], gz + halfW * slope + height + 10.f);
        }
    }
    if (out.cards == 0)
        for (int k = 0; k < 3; ++k)
            bmin[k] = bmax[k] = 0;
    for (int k = 0; k < 3; ++k)
    {
        out.bmin[k] = bmin[k];
        out.bmax[k] = bmax[k];
    }
}

float TypicalModelHeight(const std::vector<TypeEntry>& types)
{
    // Median rather than mean: a few very tall types (cattails, ~255 units)
    // would otherwise make every ordinary grass look short.
    std::vector<float> h;
    for (const auto& t : types)
        if (t.modelHeight > 0 && t.modelHeight < 2000)
            h.push_back(t.modelHeight);
    if (h.empty())
        return 0.f;
    std::sort(h.begin(), h.end());
    size_t n = h.size();
    return n % 2 ? h[n / 2] : 0.5f * (h[n / 2 - 1] + h[n / 2]);
}

void MakeGrassTexture(int W, int H, uint32_t seed, GrassTexture& tex)
{
    tex.width = W;
    tex.height = H;
    tex.levels.clear();
    std::vector<float> alpha(size_t(W) * H, 0.f), bright(size_t(W) * H, 0.f);
    int blades = W / 3;
    for (int k = 0; k < blades; ++k)
    {
        uint32_t h = Hash(seed, uint32_t(k), 77);
        float bx = U(h) * W;
        float bh = H * (0.45f + 0.55f * U(Hash(h, 1, 1)));
        float bw = 1.5f + 2.5f * U(Hash(h, 2, 2));
        float lean = (U(Hash(h, 3, 3)) * 2 - 1) * W * 0.12f;
        float br = 0.75f + 0.25f * U(Hash(h, 4, 4));
        for (int y = 0; y < H; ++y)
        {
            float t = (H - 1 - y) / float(H);  // 0 at bottom row, 1 at top
            if (t * H > bh)
                continue;
            float f = t * H / bh;              // 0..1 along the blade
            float cxp = bx + lean * f * f;
            float half = bw * (1.f - f) * 0.5f + 0.35f;
            for (int dx = -int(half) - 1; dx <= int(half) + 1; ++dx)
            {
                int x = (int(std::floor(cxp)) + dx + W) % W;
                float d = std::fabs((std::floor(cxp) + dx + 0.5f) - cxp);
                float cov = (std::max)(0.f, (std::min)(1.f, half - d + 0.5f));
                size_t idx = size_t(y) * W + x;
                if (cov > alpha[idx])
                {
                    alpha[idx] = cov;
                    bright[idx] = br;
                }
            }
        }
    }
    // Level 0
    std::vector<float> a = alpha, c = bright;
    int w = W, hgt = H, level = 0;
    for (;;)
    {
        std::vector<uint8_t> px(size_t(w) * hgt * 4);
        float boost = 1.f + 0.35f * level;  // keep thin blades from vanishing under alpha test
        for (size_t i = 0; i < size_t(w) * hgt; ++i)
        {
            uint8_t v = uint8_t((std::min)(255.f, c[i] * 255.f));
            px[i * 4 + 0] = v;  // B
            px[i * 4 + 1] = v;  // G
            px[i * 4 + 2] = v;  // R
            px[i * 4 + 3] = uint8_t((std::min)(255.f, a[i] * boost * 255.f));
        }
        tex.levels.push_back(std::move(px));
        if (w == 1 && hgt == 1)
            break;
        int nw = (std::max)(1, w / 2), nh = (std::max)(1, hgt / 2);
        std::vector<float> na(size_t(nw) * nh), nc(size_t(nw) * nh);
        for (int y = 0; y < nh; ++y)
            for (int x = 0; x < nw; ++x)
            {
                float sa = 0, sc = 0;
                int n = 0;
                for (int dy = 0; dy < 2; ++dy)
                    for (int dx = 0; dx < 2; ++dx)
                    {
                        int sx = (std::min)(w - 1, x * 2 + dx), sy = (std::min)(hgt - 1, y * 2 + dy);
                        sa += a[size_t(sy) * w + sx];
                        sc += c[size_t(sy) * w + sx] * a[size_t(sy) * w + sx];
                        ++n;
                    }
                na[size_t(y) * nw + x] = sa / n;
                nc[size_t(y) * nw + x] = sa > 0 ? sc / sa : 0.8f;
            }
        a.swap(na);
        c.swap(nc);
        w = nw;
        hgt = nh;
        ++level;
    }
}

}  // namespace glod
