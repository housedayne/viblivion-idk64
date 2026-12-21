// GrassLOD - platform-neutral core: matrices, frame tracing, INI reading.
// Kept free of Windows/D3D types so it can be unit-tested natively.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace glod
{

// Row-vector, left-handed matrices, same layout as D3DMATRIX (m[row][col]).
struct Mat4
{
    float m[4][4];
    static Mat4 Identity();
};
Mat4 Mul(const Mat4& a, const Mat4& b);
// Transforms (x,y,z,1) by M; returns clip-space x,y,z,w.
void TransformPoint(const Mat4& M, const float p[3], float out[4]);

// Gamebryo camera: world rotation (row-major 3x3, columns are camera axes:
// col0 = view direction, col1 = up, col2 = right) and world position.
struct CameraIn
{
    float rot[3][3];
    float pos[3];
    // NiFrustum: planes at unit distance for perspective cameras.
    float l, r, t, b, n, f;
    bool ortho;
};
Mat4 BuildView(const CameraIn& c);
Mat4 BuildProj(const CameraIn& c);

// ---------------------------------------------------------------------------
// Frame tracing / injection point selection.
enum class Ev : uint8_t
{
    BeginScene,
    EndScene,
    SetRT,
    SetDS,
    Clear,
    Present,
    Inject
};

struct TraceEvent
{
    Ev type;
    uint32_t a = 0, b = 0, c = 0;   // SetRT: index, w, h; SetDS: w, h; Clear: flags
    uint32_t drawsBefore = 0;       // draw calls since previous event
    int boundary = -1;              // boundary number if this event is one
};

class FrameTracker
{
public:
    // Settings
    int injectIndex = 0;        // which boundary to draw before (manual mode)
    bool autoMode = true;       // find the end of the main world pass automatically
    uint32_t minWorldDraws = 100;  // draws a full-screen pass needs to count as the world pass
    bool requireFullRT = true;  // only draw into a backbuffer-sized target
    bool requireDepth = true;

    void SetBackbufferSize(uint32_t w, uint32_t h)
    {
        bbW = w;
        bbH = h;
    }
    void OnDraw()
    {
        ++drawsSinceEvent;
        ++drawsThisFrame;
        ++drawsInRT;
    }
    // Called *before* forwarding a boundary event (SetRenderTarget slot 0 or
    // EndScene). Returns true if the plugin should draw now.
    bool OnBoundary(Ev type, uint32_t slot, uint32_t newW, uint32_t newH);
    void OnEvent(Ev type, uint32_t a = 0, uint32_t b = 0, uint32_t c = 0);
    // A depth clear in the middle of the world pass (Oblivion does this before
    // drawing first-person hands/weapon). Returns true if we should draw now,
    // before the clear wipes the world's depth.
    bool OnDepthClear(uint32_t flags);
    void NoteRenderTarget(uint32_t w, uint32_t h)
    {
        rtW = w;
        rtH = h;
        drawsInRT = 0;
    }
    void NoteDepth(bool bound, uint32_t w = 0, uint32_t h = 0)
    {
        hasDepth = bound;
        dsW = w;
        dsH = h;
    }
    void NoteInjected()
    {
        injectedThisFrame = true;
        injectedAt = boundary - 1;
        Push(Ev::Inject, injectIndex, 0, 0);
    }
    int InjectedAtLastFrame() const { return injectedAtLast; }
    int CurrentBoundary() const { return boundary - 1; }
    // Called at Present: finishes the frame. Returns true if a trace was
    // completed this frame (then TraceText() holds it).
    bool OnPresent();

    void RequestTrace() { traceRequested = true; }
    const std::string& TraceText() const { return traceText; }
    int LastFrameBoundaries() const { return lastBoundaries; }
    bool InjectedLastFrame() const { return injectedLastFrame; }
    bool InjectedThisFrame() const { return injectedThisFrame; }
    uint32_t FrameNumber() const { return frame; }
    uint32_t CurRTW() const { return rtW; }
    uint32_t CurRTH() const { return rtH; }

private:
    void Push(Ev t, uint32_t a, uint32_t b, uint32_t c, int boundary = -1);
    std::string Format() const;

    uint32_t bbW = 0, bbH = 0, rtW = 0, rtH = 0, dsW = 0, dsH = 0;
    bool hasDepth = false;
    int boundary = 0;
    int lastBoundaries = 0;
    bool injectedThisFrame = false, injectedLastFrame = false;
    uint32_t drawsSinceEvent = 0, drawsThisFrame = 0, drawsInRT = 0;
    bool fullPassSeen = false;
    int injectedAt = -1, injectedAtLast = -1;
    uint32_t frame = 0;
    bool traceRequested = false, tracing = false;
    std::vector<TraceEvent> events;
    std::string traceText;
};

const char* EvName(Ev e);

// Tiny INI reader: section/key lookups, case-insensitive keys.
class Ini
{
public:
    bool Load(const std::string& path);
    void Parse(const std::string& text);
    int GetInt(const char* section, const char* key, int def) const;
    float GetFloat(const char* section, const char* key, float def) const;
    std::string GetStr(const char* section, const char* key, const char* def) const;

private:
    struct Entry
    {
        std::string section, key, value;
    };
    std::vector<Entry> entries;
    const Entry* Find(const char* section, const char* key) const;
};

}  // namespace glod
