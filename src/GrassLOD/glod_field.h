// Streaming of distant-grass cells: a background thread that reads and builds
// cells, and the bookkeeping of which cells are wanted, pending, uploaded and
// drawn. Platform-neutral; GPU uploads go through the GpuCells interface.
#pragma once
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "glod_core.h"
#include "glod_grass.h"

namespace glod
{

struct BuildJob
{
    uint32_t gen = 0;
    int x = 0, y = 0, lod = 0;
};

struct BuildResult
{
    uint32_t gen = 0;
    bool found = false;  // false: the cell isn't in the map
    BuiltCell cell;
};

// Reads cells from its own copy of the grass map and builds their cards on a
// background thread, so the game's render thread only uploads finished data.
class CellBuilder
{
public:
    ~CellBuilder() { Stop(); }
    void Start();
    void Stop();
    // Switches to a new map and/or card settings. Jobs and results of older
    // generations are dropped.
    void Configure(uint32_t gen, const std::string& mapPath, const CardParams& p, float margin);
    void Submit(const std::vector<BuildJob>& jobs);
    // Non-blocking: takes one finished result, if any.
    bool Pop(std::unique_ptr<BuildResult>& out);
    // Blocks until the queue is empty and the worker is idle (tests).
    void WaitIdle();
    uint32_t CellsBuilt() const { return built; }
    double BuildMilliseconds() const { return buildMs; }

private:
    void Loop();
    std::thread thread;
    std::mutex m;
    std::condition_variable cv, idleCv;
    bool stop = false, busy = false;
    std::deque<BuildJob> jobs;
    std::deque<std::unique_ptr<BuildResult>> results;
    // Configuration (guarded by m), copied by the worker when gen changes.
    uint32_t cfgGen = 0;
    std::string cfgPath;
    CardParams cfgParams;
    float cfgMargin = 0;
    // Worker-only state.
    uint32_t workerGen = 0xFFFFFFFF;
    GrassMap map;
    CardParams params;
    float margin = 0;
    uint32_t built = 0;
    double buildMs = 0;
};

// What the renderer needs to create and free one cell's GPU buffer.
class GpuCells
{
public:
    virtual ~GpuCells() {}
    virtual void* Upload(const BuiltCell& c) = 0;  // nullptr on failure
    virtual void Release(void* handle) = 0;
};

struct FieldSettings
{
    int maxDistanceCells = 8;  // cells around the player cell
    int coarseFrom = 5;        // LOD 1 from this distance (cells)
    int veryCoarseFrom = 10;   // LOD 2 from this distance (cells)
    int maxPending = 12;       // jobs in flight
};

struct DrawCell
{
    void* handle;
    int cards;
    float minDepth;  // nearest view depth of the cell's bounds
};

struct FieldStats
{
    uint32_t cellsResident = 0, cardsResident = 0, pending = 0;
    uint32_t uploads = 0, uploadFailures = 0, discarded = 0;
    size_t bytesResident = 0;
};

class GrassField
{
public:
    FieldSettings settings;

    // New map / generation: frees everything.
    void Reset(GpuCells& gpu, uint32_t gen);
    // Frees GPU buffers only (device lost); cells are rebuilt afterwards.
    void DropGpu(GpuCells& gpu);
    // Per frame. playerCell decides the LOD rings and what to keep; the
    // camera position and nearStart decide which cells are entirely inside
    // the game's own grass (not needed). Returns new jobs, nearest first.
    void Update(const GrassMap& map, GpuCells& gpu, int playerCellX, int playerCellY, float camX, float camY,
                float nearStart, std::vector<BuildJob>& jobs);
    // A finished cell. Returns true if it was uploaded.
    bool Accept(GpuCells& gpu, const BuildResult& r);
    // Visible cells in front-to-back order. Cells entirely beyond maxDepth
    // (e.g. fully fogged) are skipped.
    void Collect(const Mat4& viewProj, float maxDepth, std::vector<DrawCell>& out) const;
    const FieldStats& Stats() const { return stats; }
    // Wanted cells (in range, in the map, beyond the game's own grass), and
    // how many of them are built at the LOD they want.
    size_t WantedCount() const { return wanted.size(); }
    size_t WantedReady() const;
    int WantedLod(int dx, int dy) const;

private:
    struct Cell
    {
        void* handle = nullptr;
        int lod = -1, cards = 0;
        size_t bytes = 0;
        float bmin[3] = {0, 0, 0}, bmax[3] = {0, 0, 0};
    };
    void Free(GpuCells& gpu, Cell& c);
    uint32_t gen = 0;
    int pcx = 0, pcy = 0;
    std::unordered_map<uint64_t, Cell> cells;
    std::unordered_map<uint64_t, int> pending;  // key -> lod requested
    std::vector<std::pair<int, uint64_t>> wanted;  // (distance^2, key), nearest first
    FieldStats stats;
};

}  // namespace glod
