#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include "glod_field.h"

#include <algorithm>
#include <chrono>
#include <cmath>

namespace glod
{

// ---------------------------------------------------------------------------
// CellBuilder

void CellBuilder::Start()
{
    if (thread.joinable())
        return;
    stop = false;
    thread = std::thread(&CellBuilder::Loop, this);
}

void CellBuilder::Stop()
{
    {
        std::lock_guard<std::mutex> l(m);
        stop = true;
    }
    cv.notify_all();
    if (thread.joinable())
        thread.join();
}

void CellBuilder::Configure(uint32_t gen, const std::string& mapPath, const CardParams& p, float mg)
{
    std::lock_guard<std::mutex> l(m);
    cfgGen = gen;
    cfgPath = mapPath;
    cfgParams = p;
    cfgMargin = mg;
    jobs.erase(std::remove_if(jobs.begin(), jobs.end(), [&](const BuildJob& j) { return j.gen != gen; }), jobs.end());
    results.erase(std::remove_if(results.begin(), results.end(),
                                 [&](const std::unique_ptr<BuildResult>& r) { return r->gen != gen; }),
                  results.end());
}

void CellBuilder::Submit(const std::vector<BuildJob>& js)
{
    if (js.empty())
        return;
    {
        std::lock_guard<std::mutex> l(m);
        for (const auto& j : js)
            jobs.push_back(j);
    }
    cv.notify_one();
}

bool CellBuilder::Pop(std::unique_ptr<BuildResult>& out)
{
    std::lock_guard<std::mutex> l(m);
    if (results.empty())
        return false;
    out = std::move(results.front());
    results.pop_front();
    return true;
}

void CellBuilder::WaitIdle()
{
    std::unique_lock<std::mutex> l(m);
    idleCv.wait(l, [&] { return (jobs.empty() && !busy) || stop; });
}

void CellBuilder::Loop()
{
#ifdef _WIN32
    // Background work: never compete with the game's own threads.
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
#endif
    std::unique_ptr<glodfmt::CellBlock> block(new glodfmt::CellBlock());
    for (;;)
    {
        BuildJob job;
        {
            std::unique_lock<std::mutex> l(m);
            busy = false;
            idleCv.notify_all();
            cv.wait(l, [&] { return stop || !jobs.empty(); });
            if (stop)
                return;
            job = jobs.front();
            jobs.pop_front();
            if (job.gen != cfgGen)
                continue;  // stale
            busy = true;
            if (workerGen != cfgGen)
            {
                workerGen = cfgGen;
                params = cfgParams;
                margin = cfgMargin;
                std::string path = cfgPath, err;
                l.unlock();
                map.Close();
                if (!path.empty())
                    map.Open(path, err);
                l.lock();
            }
        }
        auto t0 = std::chrono::steady_clock::now();
        std::unique_ptr<BuildResult> r(new BuildResult());
        r->gen = job.gen;
        r->cell.x = job.x;
        r->cell.y = job.y;
        r->cell.lod = job.lod;
        if (map.IsOpen() && map.LoadCell(job.x, job.y, *block))
        {
            r->found = true;
            BuildCell(*block, job.x, job.y, map.Types(), params, job.lod, margin, r->cell);
        }
        double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        std::lock_guard<std::mutex> l(m);
        ++built;
        buildMs += ms;
        if (job.gen == cfgGen)
            results.push_back(std::move(r));
    }
}

// ---------------------------------------------------------------------------
// GrassField

void GrassField::Free(GpuCells& gpu, Cell& c)
{
    if (c.handle)
    {
        gpu.Release(c.handle);
        stats.bytesResident -= c.bytes;
        stats.cardsResident -= uint32_t(c.cards);
        --stats.cellsResident;
    }
    c.handle = nullptr;
    c.bytes = 0;
    c.cards = 0;
    c.lod = -1;
}

void GrassField::Reset(GpuCells& gpu, uint32_t g)
{
    for (auto& kv : cells)
        Free(gpu, kv.second);
    cells.clear();
    pending.clear();
    wanted.clear();
    gen = g;
    stats.pending = 0;
}

void GrassField::DropGpu(GpuCells& gpu)
{
    for (auto& kv : cells)
        Free(gpu, kv.second);
    cells.clear();
    // Pending jobs still arrive and are uploaded again.
}

int GrassField::WantedLod(int dx, int dy) const
{
    int d = (std::max)(std::abs(dx), std::abs(dy));
    if (d >= settings.veryCoarseFrom)
        return 2;
    if (d >= settings.coarseFrom)
        return 1;
    return 0;
}

void GrassField::Update(const GrassMap& map, GpuCells& gpu, int px, int py, float camX, float camY, float nearStart,
                        std::vector<BuildJob>& jobs)
{
    jobs.clear();
    pcx = px;
    pcy = py;
    const int D = (std::max)(1, settings.maxDistanceCells);

    // Free cells that are well out of range.
    for (auto it = cells.begin(); it != cells.end();)
    {
        int x = int(int32_t(it->first >> 32)), y = int(int32_t(it->first & 0xFFFFFFFFu));
        if ((std::max)(std::abs(x - px), std::abs(y - py)) > D + 1)
        {
            Free(gpu, it->second);
            it = cells.erase(it);
        }
        else
        {
            ++it;
        }
    }

    // Wanted cells: within a circle of D cells, in the map, and not entirely
    // inside the game's own grass range.
    wanted.clear();
    for (int dy = -D; dy <= D; ++dy)
        for (int dx = -D; dx <= D; ++dx)
        {
            if (dx * dx + dy * dy > D * D + D)
                continue;
            int x = px + dx, y = py + dy;
            if (!map.HasCell(x, y))
                continue;
            float x0 = x * 4096.f, y0 = y * 4096.f;
            float fx = (std::max)(std::fabs(camX - x0), std::fabs(camX - x0 - 4096.f));
            float fy = (std::max)(std::fabs(camY - y0), std::fabs(camY - y0 - 4096.f));
            if (fx * fx + fy * fy < nearStart * nearStart)
                continue;
            wanted.push_back({dx * dx + dy * dy, CellKey(x, y)});
        }
    std::sort(wanted.begin(), wanted.end());

    for (const auto& w : wanted)
    {
        if (int(pending.size()) >= settings.maxPending)
            break;
        int x = int(int32_t(w.second >> 32)), y = int(int32_t(w.second & 0xFFFFFFFFu));
        int lod = WantedLod(x - px, y - py);
        auto c = cells.find(w.second);
        if (c != cells.end() && c->second.lod == lod)
            continue;
        if (pending.count(w.second))
            continue;
        pending[w.second] = lod;
        jobs.push_back(BuildJob{gen, x, y, lod});
    }
    stats.pending = uint32_t(pending.size());
}

bool GrassField::Accept(GpuCells& gpu, const BuildResult& r)
{
    if (r.gen != gen)
    {
        ++stats.discarded;
        return false;
    }
    uint64_t key = CellKey(r.cell.x, r.cell.y);
    auto p = pending.find(key);
    if (p != pending.end() && p->second == r.cell.lod)
        pending.erase(p);
    stats.pending = uint32_t(pending.size());
    // Still wanted at this LOD?
    int dx = r.cell.x - pcx, dy = r.cell.y - pcy;
    if ((std::max)(std::abs(dx), std::abs(dy)) > settings.maxDistanceCells + 1 || WantedLod(dx, dy) != r.cell.lod)
    {
        ++stats.discarded;
        return false;
    }
    Cell& c = cells[key];
    Free(gpu, c);
    c.lod = r.cell.lod;  // remember the LOD even when the cell has no cards
    if (!r.found || r.cell.cards == 0)
        return false;
    void* h = gpu.Upload(r.cell);
    if (!h)
    {
        ++stats.uploadFailures;
        c.lod = -1;  // try again later
        return false;
    }
    c.handle = h;
    c.cards = r.cell.cards;
    c.bytes = r.cell.verts.size() * sizeof(GrassVertex);
    for (int k = 0; k < 3; ++k)
    {
        c.bmin[k] = r.cell.bmin[k];
        c.bmax[k] = r.cell.bmax[k];
    }
    ++stats.uploads;
    ++stats.cellsResident;
    stats.cardsResident += uint32_t(c.cards);
    stats.bytesResident += c.bytes;
    return true;
}

size_t GrassField::WantedReady() const
{
    size_t n = 0;
    for (const auto& w : wanted)
    {
        auto it = cells.find(w.second);
        int x = int(int32_t(w.second >> 32)), y = int(int32_t(w.second & 0xFFFFFFFFu));
        if (it != cells.end() && it->second.lod == WantedLod(x - pcx, y - pcy))
            ++n;
    }
    return n;
}

void GrassField::Collect(const Mat4& vp, float maxDepth, std::vector<DrawCell>& out) const
{
    out.clear();
    for (const auto& w : wanted)
    {
        auto it = cells.find(w.second);
        if (it == cells.end() || !it->second.handle)
            continue;
        const Cell& c = it->second;
        int outside[6] = {0, 0, 0, 0, 0, 0};
        float minW = 1e30f;
        for (int k = 0; k < 8; ++k)
        {
            float p[3] = {(k & 1) ? c.bmax[0] : c.bmin[0], (k & 2) ? c.bmax[1] : c.bmin[1],
                          (k & 4) ? c.bmax[2] : c.bmin[2]};
            float q[4];
            TransformPoint(vp, p, q);
            if (q[0] < -q[3])
                ++outside[0];
            if (q[0] > q[3])
                ++outside[1];
            if (q[1] < -q[3])
                ++outside[2];
            if (q[1] > q[3])
                ++outside[3];
            if (q[2] < 0)
                ++outside[4];
            if (q[2] > q[3])
                ++outside[5];
            minW = (std::min)(minW, q[3]);
        }
        bool culled = false;
        for (int i = 0; i < 6; ++i)
            if (outside[i] == 8)
                culled = true;
        if (culled || minW > maxDepth)
            continue;
        out.push_back(DrawCell{c.handle, c.cards, minW});
    }
}

}  // namespace glod
