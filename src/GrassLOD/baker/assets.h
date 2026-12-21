// Game asset access for glodbake: BSA archives + loose files, NIF texture
// lookup and DDS average colour. Header-only, included by glodbake.cpp.
#pragma once
#include <zlib.h>
#include <dirent.h>
#include <sys/stat.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace assets
{

inline std::string Lower(std::string s)
{
    for (auto& c : s)
        c = char(std::tolower((unsigned char)c));
    return s;
}
// Normalises a game path: lower case, backslashes, no leading separators.
inline std::string NormPath(std::string p)
{
    p = Lower(p);
    std::replace(p.begin(), p.end(), '/', '\\');
    while (!p.empty() && (p[0] == '\\' || p[0] == '.'))
        p.erase(0, 1);
    if (p.compare(0, 5, "data\\") == 0)
        p.erase(0, 5);
    return p;
}

class AssetStore
{
public:
    explicit AssetStore(const std::string& dataDir) : roots{dataDir} {}
    // Several data roots, lowest priority first (e.g. the game's Data folder,
    // then Mod Organizer mods in priority order, then MO2's overwrite folder).
    explicit AssetStore(const std::vector<std::string>& r) : roots(r) {}

    // Indexes every .bsa in every root. Later roots win; within a root,
    // later file dates win.
    int IndexArchives(std::vector<std::string>& warnings)
    {
        int ok = 0;
        for (const auto& root : roots)
        {
            std::vector<std::pair<long long, std::string>> bsas;
            if (DIR* d = opendir(root.c_str()))
            {
                while (dirent* e = readdir(d))
                {
                    std::string n = e->d_name;
                    if (n.size() > 4 && Lower(n.substr(n.size() - 4)) == ".bsa")
                    {
                        std::string p = root + "/" + n;
                        struct stat st;
                        if (stat(p.c_str(), &st) == 0)
                            bsas.push_back({(long long)st.st_mtime, p});
                    }
                }
                closedir(d);
            }
            std::sort(bsas.begin(), bsas.end());
            for (auto& b : bsas)
            {
                std::string err;
                if (IndexBsa(b.second, err))
                    ++ok;
                else
                    warnings.push_back(b.second + ": " + err);
            }
        }
        return ok;
    }

    // Reads a file by game path (e.g. "meshes\plants\grass01.nif").
    bool Read(const std::string& gamePath, std::vector<uint8_t>& out, std::string* source = nullptr)
    {
        std::string key = NormPath(gamePath);
        std::string loose = ResolveLoose(key);
        if (!loose.empty())
        {
            if (ReadAll(loose, out))
            {
                if (source)
                    *source = roots.size() > 1 ? "loose file in " + LooseRootName(loose) : "loose file";
                return true;
            }
        }
        auto it = index.find(key);
        if (it == index.end())
            return false;
        const Entry& e = it->second;
        FILE* f = fopen(archives[e.archive].c_str(), "rb");
        if (!f)
            return false;
        std::vector<uint8_t> raw(e.size);
        bool ok = fseek(f, long(e.offset), SEEK_SET) == 0 && (e.size == 0 || fread(raw.data(), 1, e.size, f) == e.size);
        fclose(f);
        if (!ok)
            return false;
        if (e.compressed)
        {
            if (raw.size() < 4)
                return false;
            uint32_t n;
            memcpy(&n, raw.data(), 4);
            out.resize(n);
            uLongf len = n;
            if (uncompress(out.data(), &len, raw.data() + 4, uLong(raw.size() - 4)) != Z_OK)
                return false;
            out.resize(len);
        }
        else
        {
            out.swap(raw);
        }
        if (source)
            *source = archives[e.archive].substr(archives[e.archive].find_last_of('/') + 1);
        return true;
    }

    size_t IndexedFiles() const { return index.size(); }

private:
    struct Entry
    {
        int archive;
        uint32_t offset, size;
        bool compressed;
    };
    std::vector<std::string> roots;
    std::vector<std::string> archives;
    std::map<std::string, Entry> index;
    std::map<std::string, std::string> looseCache;

    static bool ReadAll(const std::string& p, std::vector<uint8_t>& out)
    {
        FILE* f = fopen(p.c_str(), "rb");
        if (!f)
            return false;
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        out.resize(size_t(n > 0 ? n : 0));
        bool ok = n <= 0 || fread(out.data(), 1, size_t(n), f) == size_t(n);
        fclose(f);
        return ok;
    }

    std::string LooseRootName(const std::string& path) const
    {
        for (auto it = roots.rbegin(); it != roots.rend(); ++it)
            if (path.compare(0, it->size(), *it) == 0)
                return it->substr(it->find_last_of('/') + 1);
        return "?";
    }

    // Case-insensitive walk of the loose-file path, highest-priority root first.
    std::string ResolveLoose(const std::string& key)
    {
        auto c = looseCache.find(key);
        if (c != looseCache.end())
            return c->second;
        std::string result;
        for (auto r = roots.rbegin(); r != roots.rend() && result.empty(); ++r)
        {
            std::string cur = *r, rest = key;
            bool ok = true;
            while (ok && !rest.empty())
            {
                size_t s = rest.find('\\');
                std::string part = rest.substr(0, s);
                rest = s == std::string::npos ? "" : rest.substr(s + 1);
                std::string found;
                if (DIR* d = opendir(cur.c_str()))
                {
                    while (dirent* e = readdir(d))
                        if (Lower(e->d_name) == part)
                        {
                            found = e->d_name;
                            break;
                        }
                    closedir(d);
                }
                if (found.empty())
                    ok = false;
                else
                    cur += "/" + found;
            }
            struct stat st;
            if (ok && stat(cur.c_str(), &st) == 0 && S_ISREG(st.st_mode))
                result = cur;
        }
        looseCache[key] = result;
        return result;
    }

    bool IndexBsa(const std::string& path, std::string& err)
    {
        FILE* f = fopen(path.c_str(), "rb");
        if (!f)
        {
            err = "cannot open";
            return false;
        }
        auto rd = [&](void* p, size_t n) { return fread(p, 1, n, f) == n; };
        uint8_t h[36];
        if (!rd(h, 36) || memcmp(h, "BSA\0", 4) != 0)
        {
            fclose(f);
            err = "not a BSA";
            return false;
        }
        uint32_t version, folderOff, flags, folderCount, fileCount, folderNameLen, fileNameLen;
        memcpy(&version, h + 4, 4);
        memcpy(&folderOff, h + 8, 4);
        memcpy(&flags, h + 12, 4);
        memcpy(&folderCount, h + 16, 4);
        memcpy(&fileCount, h + 20, 4);
        memcpy(&folderNameLen, h + 24, 4);
        memcpy(&fileNameLen, h + 28, 4);
        if (version != 103)
        {
            fclose(f);
            err = "unsupported BSA version " + std::to_string(version);
            return false;
        }
        if (!(flags & 1) || !(flags & 2))
        {
            fclose(f);
            err = "BSA without file names";
            return false;
        }
        fseek(f, long(folderOff), SEEK_SET);
        std::vector<uint32_t> counts(folderCount);
        for (uint32_t i = 0; i < folderCount; ++i)
        {
            uint8_t r[16];
            if (!rd(r, 16))
            {
                fclose(f);
                err = "truncated folder records";
                return false;
            }
            memcpy(&counts[i], r + 8, 4);
        }
        struct Pending
        {
            std::string folder;
            uint32_t size, offset;
        };
        std::vector<Pending> files;
        files.reserve(fileCount);
        for (uint32_t i = 0; i < folderCount; ++i)
        {
            uint8_t len;
            if (!rd(&len, 1))
            {
                fclose(f);
                err = "truncated folder name";
                return false;
            }
            std::string name(len, '\0');
            if (len && !rd(&name[0], len))
            {
                fclose(f);
                err = "truncated folder name";
                return false;
            }
            name = name.c_str();
            for (uint32_t k = 0; k < counts[i]; ++k)
            {
                uint8_t r[16];
                if (!rd(r, 16))
                {
                    fclose(f);
                    err = "truncated file records";
                    return false;
                }
                uint32_t size, off;
                memcpy(&size, r + 8, 4);
                memcpy(&off, r + 12, 4);
                files.push_back({name, size, off});
            }
        }
        std::vector<char> names(fileNameLen);
        if (fileNameLen && !rd(names.data(), fileNameLen))
        {
            fclose(f);
            err = "truncated file names";
            return false;
        }
        fclose(f);
        int archive = int(archives.size());
        archives.push_back(path);
        size_t p = 0;
        for (auto& pf : files)
        {
            if (p >= names.size())
                break;
            std::string fn = &names[p];
            p += fn.size() + 1;
            bool toggled = (pf.size & 0x40000000u) != 0;
            Entry e{archive, pf.offset, pf.size & 0x3FFFFFFFu, bool(flags & 4) != toggled};
            index[NormPath(pf.folder + "\\" + fn)] = e;
        }
        return true;
    }
};

// First texture path stored in a NIF (NiSourceTexture file names are
// length-prefixed strings ending in .dds).
inline std::string NifTexture(const std::vector<uint8_t>& nif)
{
    for (size_t i = 0; i + 8 < nif.size(); ++i)
    {
        uint32_t len;
        memcpy(&len, &nif[i], 4);
        if (len < 5 || len > 260 || i + 4 + len > nif.size())
            continue;
        const char* s = reinterpret_cast<const char*>(&nif[i + 4]);
        if (Lower(std::string(s + len - 4, 4)) != ".dds")
            continue;
        bool printable = true;
        for (uint32_t k = 0; k < len; ++k)
            if ((unsigned char)s[k] < 32 || (unsigned char)s[k] > 126)
            {
                printable = false;
                break;
            }
        if (!printable)
            continue;
        std::string t = NormPath(std::string(s, len));
        if (t.compare(0, 9, "textures\\") != 0)
            t = "textures\\" + t;
        return t;
    }
    return "";
}

// Height (max Z - min Z) of all geometry in a NIF, found by scanning for
// NiTriShapeData/NiTriStripsData vertex arrays (NIF 20.0.0.x layout: groupID,
// numVertices, keepFlags, compressFlags, hasVertices, vertices, uvFlags,
// hasNormals, normals) and checking that the normals are unit length.
inline bool NifHeight(const std::vector<uint8_t>& nif, float& height, int* shapes = nullptr)
{
    float zmin = 1e30f, zmax = -1e30f;
    int found = 0;
    auto f3 = [&](size_t o, float q[3]) { memcpy(q, &nif[o], 12); };
    // Checks a candidate vertex array of n vertices at offset v. On success
    // returns the offset just past the vertex data and the Z range.
    auto tryGeom = [&](size_t v, uint16_t n, float& lz, float& hz) -> size_t {
        size_t after = v + size_t(n) * 12;
        if (n < 3 || after + 3 > nif.size())
            return 0;
        uint8_t hasNormals = nif[after + 2];
        if (hasNormals > 1)
            return 0;
        size_t sphere = after + 3 + (hasNormals ? size_t(n) * 12 : 0);
        if (sphere + 16 > nif.size())
            return 0;
        lz = 1e30f;
        hz = -1e30f;
        for (size_t k = 0; k < n; ++k)
        {
            float q[3];
            f3(v + k * 12, q);
            for (float c : q)
                if (!(c > -20000.f && c < 20000.f))
                    return 0;
            lz = std::min(lz, q[2]);
            hz = std::max(hz, q[2]);
        }
        // Evidence 1: unit-length normals.
        bool normalsOk = false;
        if (hasNormals)
        {
            normalsOk = true;
            size_t nn = std::min<size_t>(n, 16);
            for (size_t k = 0; k < nn && normalsOk; ++k)
            {
                float q[3];
                f3(after + 3 + k * 12, q);
                float len = q[0] * q[0] + q[1] * q[1] + q[2] * q[2];
                if (!(len > 0.9f && len < 1.1f))
                    normalsOk = false;
            }
        }
        // Evidence 2: the bounding sphere stored after the normals encloses
        // the vertices snugly.
        bool sphereOk = false;
        float c[3], r;
        f3(sphere, c);
        memcpy(&r, &nif[sphere + 12], 4);
        if (r > 0.01f && r < 20000.f)
        {
            float maxd = 0;
            for (size_t k = 0; k < n; ++k)
            {
                float q[3];
                f3(v + k * 12, q);
                float dx = q[0] - c[0], dy = q[1] - c[1], dz = q[2] - c[2];
                maxd = std::max(maxd, std::sqrt(dx * dx + dy * dy + dz * dz));
            }
            sphereOk = maxd <= r * 1.05f + 0.5f && maxd >= r * 0.4f;
        }
        return (normalsOk || sphereOk) ? after : 0;
    };
    for (size_t i = 0; i + 12 < nif.size(); ++i)
    {
        float lz, hz;
        size_t end = 0;
        uint16_t n;
        // NIF 10.1+ (most Oblivion meshes): groupID, numVertices, keepFlags,
        // compressFlags, hasVertices, vertices...
        int32_t group;
        memcpy(&group, &nif[i], 4);
        memcpy(&n, &nif[i + 4], 2);
        if (group == 0 && nif[i + 8] == 1 && nif[i + 6] <= 1)
            end = tryGeom(i + 9, n, lz, hz);
        // NIF 10.0.1.x (some older grass meshes): numVertices, hasVertices, vertices...
        if (!end)
        {
            memcpy(&n, &nif[i], 2);
            if (nif[i + 2] == 1)
                end = tryGeom(i + 3, n, lz, hz);
        }
        if (!end)
            continue;
        zmin = std::min(zmin, lz);
        zmax = std::max(zmax, hz);
        ++found;
        i = end;  // skip past this vertex array
    }
    if (shapes)
        *shapes = found;
    if (!found || zmax - zmin < 1.f)
        return false;
    height = zmax - zmin;
    return true;
}

// Average colour of the visible (alpha >= 50%) pixels of a DDS texture.
inline bool DdsAverage(const std::vector<uint8_t>& d, uint8_t rgb[3], std::string& err)
{
    if (d.size() < 128 || memcmp(d.data(), "DDS ", 4) != 0)
    {
        err = "not a DDS file";
        return false;
    }
    auto U32 = [&](size_t o) {
        uint32_t v;
        memcpy(&v, &d[o], 4);
        return v;
    };
    uint32_t h = U32(12), w = U32(16), pfFlags = U32(80), fourcc = U32(84), bits = U32(88);
    uint32_t rm = U32(92), gm = U32(96), bm = U32(100), am = U32(104);
    if (!w || !h)
    {
        err = "empty texture";
        return false;
    }
    double sum[3] = {0, 0, 0}, all[3] = {0, 0, 0};
    double n = 0, nall = 0;
    auto add = [&](int r, int g, int b, int a) {
        all[0] += r;
        all[1] += g;
        all[2] += b;
        nall += 1;
        if (a >= 128)
        {
            sum[0] += r;
            sum[1] += g;
            sum[2] += b;
            n += 1;
        }
    };
    auto c565 = [](uint16_t c, int out[3]) {
        out[0] = ((c >> 11) & 31) * 255 / 31;
        out[1] = ((c >> 5) & 63) * 255 / 63;
        out[2] = (c & 31) * 255 / 31;
    };
    const uint8_t* p = d.data() + 128;
    size_t avail = d.size() - 128;
    bool dxt = (pfFlags & 4) != 0;
    if (dxt)
    {
        int kind = fourcc == 0x31545844 ? 1 : fourcc == 0x33545844 ? 3 : fourcc == 0x35545844 ? 5 : 0;
        if (!kind)
        {
            err = "unsupported compression";
            return false;
        }
        size_t bsize = kind == 1 ? 8 : 16;
        uint32_t bw = (w + 3) / 4, bh = (h + 3) / 4;
        if (avail < size_t(bw) * bh * bsize)
        {
            err = "truncated texture";
            return false;
        }
        for (uint32_t by = 0; by < bh; ++by)
            for (uint32_t bx = 0; bx < bw; ++bx)
            {
                const uint8_t* b = p + (size_t(by) * bw + bx) * bsize;
                int alpha[16];
                for (int& a : alpha)
                    a = 255;
                const uint8_t* cb = b;
                if (kind == 3)
                {
                    for (int i = 0; i < 16; ++i)
                        alpha[i] = ((b[i / 2] >> ((i & 1) * 4)) & 15) * 17;
                    cb = b + 8;
                }
                else if (kind == 5)
                {
                    int a0 = b[0], a1 = b[1], pal[8];
                    pal[0] = a0;
                    pal[1] = a1;
                    if (a0 > a1)
                        for (int i = 1; i < 7; ++i)
                            pal[i + 1] = ((7 - i) * a0 + i * a1) / 7;
                    else
                    {
                        for (int i = 1; i < 5; ++i)
                            pal[i + 1] = ((5 - i) * a0 + i * a1) / 5;
                        pal[6] = 0;
                        pal[7] = 255;
                    }
                    uint64_t bitsA = 0;
                    for (int i = 0; i < 6; ++i)
                        bitsA |= uint64_t(b[2 + i]) << (8 * i);
                    for (int i = 0; i < 16; ++i)
                        alpha[i] = pal[(bitsA >> (3 * i)) & 7];
                    cb = b + 8;
                }
                uint16_t c0 = uint16_t(cb[0] | (cb[1] << 8)), c1 = uint16_t(cb[2] | (cb[3] << 8));
                uint32_t idx =
                    uint32_t(cb[4]) | (uint32_t(cb[5]) << 8) | (uint32_t(cb[6]) << 16) | (uint32_t(cb[7]) << 24);
                int col[4][3], a3 = 255;
                c565(c0, col[0]);
                c565(c1, col[1]);
                if (kind != 1 || c0 > c1)
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        col[2][k] = (2 * col[0][k] + col[1][k]) / 3;
                        col[3][k] = (col[0][k] + 2 * col[1][k]) / 3;
                    }
                }
                else
                {
                    for (int k = 0; k < 3; ++k)
                    {
                        col[2][k] = (col[0][k] + col[1][k]) / 2;
                        col[3][k] = 0;
                    }
                    a3 = 0;
                }
                for (int i = 0; i < 16; ++i)
                {
                    if (bx * 4 + (i & 3) >= w || by * 4 + (i >> 2) >= h)
                        continue;
                    int ci = (idx >> (2 * i)) & 3;
                    int a = alpha[i];
                    if (kind == 1 && ci == 3 && a3 == 0)
                        a = 0;
                    add(col[ci][0], col[ci][1], col[ci][2], a);
                }
            }
    }
    else if ((pfFlags & 0x40) && (bits == 32 || bits == 24))
    {
        size_t bpp = bits / 8;
        if (avail < size_t(w) * h * bpp)
        {
            err = "truncated texture";
            return false;
        }
        auto ch = [](uint32_t v, uint32_t m) -> int {
            if (!m)
                return 255;
            int sh = 0;
            while (!((m >> sh) & 1))
                ++sh;
            uint32_t max = m >> sh;
            return int(((v & m) >> sh) * 255 / max);
        };
        for (size_t i = 0; i < size_t(w) * h; ++i)
        {
            uint32_t v = 0;
            memcpy(&v, p + i * bpp, bpp);
            int a = (pfFlags & 1) ? ch(v, am) : 255;
            add(ch(v, rm), ch(v, gm), ch(v, bm), a);
        }
    }
    else
    {
        err = "unsupported pixel format";
        return false;
    }
    double* s = n > 0 ? sum : all;
    double cnt = n > 0 ? n : nall;
    if (cnt <= 0)
    {
        err = "no pixels";
        return false;
    }
    for (int k = 0; k < 3; ++k)
        rgb[k] = uint8_t(std::min(255.0, s[k] / cnt + 0.5));
    return true;
}

}  // namespace assets
