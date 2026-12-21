#include "glod_core.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace glod
{

Mat4 Mat4::Identity()
{
    Mat4 r{};
    for (int i = 0; i < 4; ++i)
        r.m[i][i] = 1.f;
    return r;
}

Mat4 Mul(const Mat4& a, const Mat4& b)
{
    Mat4 r{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
        {
            float s = 0;
            for (int k = 0; k < 4; ++k)
                s += a.m[i][k] * b.m[k][j];
            r.m[i][j] = s;
        }
    return r;
}

void TransformPoint(const Mat4& M, const float p[3], float out[4])
{
    for (int j = 0; j < 4; ++j)
        out[j] = p[0] * M.m[0][j] + p[1] * M.m[1][j] + p[2] * M.m[2][j] + M.m[3][j];
}

Mat4 BuildView(const CameraIn& c)
{
    // Axes are the columns of the world rotation.
    float dir[3], up[3], right[3];
    for (int i = 0; i < 3; ++i)
    {
        dir[i] = c.rot[i][0];
        up[i] = c.rot[i][1];
        right[i] = c.rot[i][2];
    }
    Mat4 v{};
    for (int i = 0; i < 3; ++i)
    {
        v.m[i][0] = right[i];
        v.m[i][1] = up[i];
        v.m[i][2] = dir[i];
    }
    auto dot = [&](const float* a) { return a[0] * c.pos[0] + a[1] * c.pos[1] + a[2] * c.pos[2]; };
    v.m[3][0] = -dot(right);
    v.m[3][1] = -dot(up);
    v.m[3][2] = -dot(dir);
    v.m[3][3] = 1.f;
    return v;
}

Mat4 BuildProj(const CameraIn& c)
{
    Mat4 p{};
    const float rl = c.r - c.l, tb = c.t - c.b, fn = c.f - c.n;
    if (!c.ortho)
    {
        p.m[0][0] = 2.f / rl;
        p.m[2][0] = -(c.r + c.l) / rl;
        p.m[1][1] = 2.f / tb;
        p.m[2][1] = -(c.t + c.b) / tb;
        p.m[2][2] = c.f / fn;
        p.m[3][2] = -c.n * c.f / fn;
        p.m[2][3] = 1.f;
    }
    else
    {
        p.m[0][0] = 2.f / rl;
        p.m[3][0] = -(c.r + c.l) / rl;
        p.m[1][1] = 2.f / tb;
        p.m[3][1] = -(c.t + c.b) / tb;
        p.m[2][2] = 1.f / fn;
        p.m[3][2] = -c.n / fn;
        p.m[3][3] = 1.f;
    }
    return p;
}

// ---------------------------------------------------------------------------

const char* EvName(Ev e)
{
    switch (e)
    {
        case Ev::BeginScene: return "BeginScene";
        case Ev::EndScene: return "EndScene";
        case Ev::SetRT: return "SetRenderTarget";
        case Ev::SetDS: return "SetDepthStencil";
        case Ev::Clear: return "Clear";
        case Ev::Present: return "Present";
        case Ev::Inject: return "^ GrassLOD drew";
    }
    return "?";
}

void FrameTracker::Push(Ev t, uint32_t a, uint32_t b, uint32_t c, int bnd)
{
    if (tracing)
    {
        TraceEvent e;
        e.type = t;
        e.a = a;
        e.b = b;
        e.c = c;
        e.drawsBefore = drawsSinceEvent;
        e.boundary = bnd;
        events.push_back(e);
    }
    drawsSinceEvent = 0;
}

void FrameTracker::OnEvent(Ev type, uint32_t a, uint32_t b, uint32_t c) { Push(type, a, b, c); }

bool FrameTracker::OnDepthClear(uint32_t flags)
{
    bool full = rtW == bbW && rtH == bbH && bbW != 0;
    bool draw = autoMode && !injectedThisFrame && !fullPassSeen && full && hasDepth && drawsInRT >= minWorldDraws;
    Push(Ev::Clear, flags, 0, 0);
    return draw;
}

bool FrameTracker::OnBoundary(Ev type, uint32_t slot, uint32_t newW, uint32_t newH)
{
    int idx = boundary++;
    bool draw = false;
    bool full = rtW == bbW && rtH == bbH && bbW != 0;
    if (autoMode)
    {
        // The first backbuffer-sized pass of the frame with lots of draws and a
        // depth buffer is the world. Draw at its end (before the RT switches
        // away, or before its EndScene), once per frame.
        if (!injectedThisFrame && !fullPassSeen && full && hasDepth && drawsInRT >= minWorldDraws)
            draw = true;
        if (type == Ev::SetRT && full && drawsInRT > 0)
            fullPassSeen = true;
    }
    else if (idx == injectIndex && !injectedThisFrame)
    {
        bool sizeOk = !requireFullRT || full;
        bool depthOk = !requireDepth || hasDepth;
        draw = sizeOk && depthOk;
    }
    if (type == Ev::SetRT)
        Push(type, slot, newW, newH, idx);
    else
        Push(type, rtW, rtH, 0, idx);
    return draw;
}

bool FrameTracker::OnPresent()
{
    Push(Ev::Present, 0, 0, 0);
    bool done = false;
    if (tracing)
    {
        traceText = Format();
        tracing = false;
        done = true;
    }
    if (traceRequested)
    {
        traceRequested = false;
        tracing = true;
        events.clear();
    }
    lastBoundaries = boundary;
    injectedLastFrame = injectedThisFrame;
    injectedAtLast = injectedThisFrame ? injectedAt : -1;
    injectedAt = -1;
    fullPassSeen = false;
    drawsInRT = 0;
    boundary = 0;
    injectedThisFrame = false;
    drawsThisFrame = 0;
    ++frame;
    return done;
}

std::string FrameTracker::Format() const
{
    std::ostringstream o;
    o << "Frame trace (frame " << frame << ", backbuffer " << bbW << "x" << bbH << ", hook point ";
    if (autoMode)
        o << "auto";
    else
        o << injectIndex;
    o << ")\n";
    o << "  #   event              args                 draws-before\n";
    int n = 0;
    for (const auto& e : events)
    {
        char buf[200];
        char args[80] = "";
        switch (e.type)
        {
            case Ev::SetRT: snprintf(args, sizeof args, "slot %u -> %ux%u", e.a, e.b, e.c); break;
            case Ev::SetDS: snprintf(args, sizeof args, "%ux%u%s", e.a, e.b, e.c ? "" : " (none)"); break;
            case Ev::Clear: snprintf(args, sizeof args, "flags 0x%X", e.a); break;
            case Ev::EndScene: snprintf(args, sizeof args, "rt %ux%u", e.a, e.b); break;
            default: break;
        }
        char bnd[16] = "";
        if (e.boundary >= 0)
            snprintf(bnd, sizeof bnd, "[P%d]", e.boundary);
        snprintf(buf, sizeof buf, "  %-3d %-6s%-18s %-20s %u\n", n++, bnd, EvName(e.type), args, e.drawsBefore);
        o << buf;
    }
    return o.str();
}

// ---------------------------------------------------------------------------

namespace
{
std::string Trim(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
std::string Lower(std::string s)
{
    for (auto& ch : s)
        ch = char(std::tolower((unsigned char)ch));
    return s;
}
}  // namespace

bool Ini::Load(const std::string& path)
{
    FILE* f = fopen(path.c_str(), "rb");  // through the game's file layer: mod folders and Windows paths
    if (!f)
        return false;
    std::string text;
    char buf[4096];
    for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;)
        text.append(buf, n);
    fclose(f);
    Parse(text);
    return true;
}

void Ini::Parse(const std::string& text)
{
    std::istringstream in(text);
    std::string line, section;
    while (std::getline(in, line))
    {
        size_t c = line.find_first_of(";#");
        if (c != std::string::npos)
            line = line.substr(0, c);
        line = Trim(line);
        if (line.empty())
            continue;
        if (line.front() == '[' && line.back() == ']')
        {
            section = Lower(Trim(line.substr(1, line.size() - 2)));
            continue;
        }
        size_t eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        entries.push_back({section, Lower(Trim(line.substr(0, eq))), Trim(line.substr(eq + 1))});
    }
}

const Ini::Entry* Ini::Find(const char* section, const char* key) const
{
    std::string s = Lower(section), k = Lower(key);
    const Entry* found = nullptr;
    for (const auto& e : entries)
        if (e.section == s && e.key == k)
            found = &e;  // last one wins
    return found;
}

int Ini::GetInt(const char* s, const char* k, int def) const
{
    const Entry* e = Find(s, k);
    if (!e)
        return def;
    char* end = nullptr;
    long v = std::strtol(e->value.c_str(), &end, 0);
    return end == e->value.c_str() ? def : int(v);
}

float Ini::GetFloat(const char* s, const char* k, float def) const
{
    const Entry* e = Find(s, k);
    if (!e)
        return def;
    char* end = nullptr;
    float v = std::strtof(e->value.c_str(), &end);
    return end == e->value.c_str() ? def : v;
}

std::string Ini::GetStr(const char* s, const char* k, const char* def) const
{
    const Entry* e = Find(s, k);
    return e ? e->value : std::string(def);
}

}  // namespace glod
