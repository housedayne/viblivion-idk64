// The launcher's look, made from noise and simple shapes.
#include "Art.h"

#include <SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_ONLY_BMP
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#if defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include <stb_image.h>
#if defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace art
{
static SDL_Texture* s_pMetal;
static SDL_Texture* s_pGlow;
static SDL_Texture* s_pBanner;

static ImTextureID Id(SDL_Texture* apTexture) { return (ImTextureID)(intptr_t)apTexture; }
static float Clamp(float af) { return std::min(1.0f, std::max(0.0f, af)); }
static float Mix(float afA, float afB, float afT) { return afA + (afB - afA) * afT; }

static float Hash(int aiX, int aiY)
{
    uint32_t ui = (uint32_t)aiX * 374761393u + (uint32_t)aiY * 668265263u;
    ui = (ui ^ (ui >> 13)) * 1274126177u;
    return (float)((ui ^ (ui >> 16)) & 0xFFFF) / 65535.0f;
}

    // Smooth noise from 0 to 1 that repeats every aiPeriod cells.
static float Noise(float afX, float afY, int aiPeriodX, int aiPeriodY)
{
    int iX = (int)floorf(afX), iY = (int)floorf(afY);
    float x = afX - (float)iX, y = afY - (float)iY;
    x = x * x * (3 - 2 * x);
    y = y * y * (3 - 2 * y);
    auto At = [&](int i, int j) { return Hash((iX + i) % aiPeriodX, (iY + j) % aiPeriodY); };
    return Mix(Mix(At(0, 0), At(1, 0), x), Mix(At(0, 1), At(1, 1), x), y);
}

static float Layers(float afX, float afY, int aiPeriodX, int aiPeriodY, int aiCount)
{
    float fSum = 0, fTotal = 0, fPart = 1;
    for (int i = 0; i < aiCount; ++i, fPart *= 0.5f)
    {
        fSum += fPart * Noise(afX, afY, aiPeriodX, aiPeriodY);
        fTotal += fPart;
        afX *= 2;
        afY *= 2;
        aiPeriodX *= 2;
        aiPeriodY *= 2;
    }
    return fSum / fTotal;
}

static uint32_t Pixel(float afR, float afG, float afB, float afA)
{
    auto Byte = [](float af) { return (uint32_t)(Clamp(af) * 255.0f + 0.5f); };
    return Byte(afA) << 24 | Byte(afR) << 16 | Byte(afG) << 8 | Byte(afB);
}

static SDL_Texture* Texture(SDL_Renderer* apRenderer, const std::vector<uint32_t>& akPixels, int aiW, int aiH)
{
    SDL_Texture* p = SDL_CreateTexture(apRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, aiW, aiH);
    if (p)
    {
        SDL_UpdateTexture(p, nullptr, akPixels.data(), aiW * 4);
        SDL_SetTextureBlendMode(p, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(p, SDL_ScaleModeLinear);
    }
    return p;
}

// Long, fine scratches along x.
static SDL_Texture* MakeMetal(SDL_Renderer* apRenderer)
{
    const int kSize = 1024;
    std::vector<uint32_t> k(kSize * kSize);
    for (int y = 0; y < kSize; ++y)
        for (int x = 0; x < kSize; ++x)
        {
            float fScratch =
                0.6f * Noise(x / 90.0f, (float)y, 4096, 4096) + 0.4f * Noise(x / 23.0f, y + 2048.0f, 4096, 4096);
            float fSheen = Layers(x / 400.0f, y / 260.0f, 64, 64, 2);
            float f = 0.690f + 0.075f * (fScratch - 0.5f) + 0.09f * (fSheen - 0.5f);
            k[y * kSize + x] = Pixel(f * 0.965f, f * 1.0f, f * 1.055f, 1);
        }
    return Texture(apRenderer, k, kSize, kSize);
}

static SDL_Texture* MakeGlow(SDL_Renderer* apRenderer)
{
    const int kSize = 256;
    std::vector<uint32_t> k(kSize * kSize);
    for (int y = 0; y < kSize; ++y)
        for (int x = 0; x < kSize; ++x)
        {
            float fX = (x + 0.5f) / kSize * 2 - 1, fY = (y + 0.5f) / kSize * 2 - 1;
            float f = Clamp(1.0f - sqrtf(fX * fX + fY * fY));
            k[y * kSize + x] = Pixel(1, 1, 1, f * f * (3 - 2 * f));
        }
    return Texture(apRenderer, k, kSize, kSize);
}

void Create(SDL_Renderer* apRenderer)
{
    s_pMetal = MakeMetal(apRenderer);
    s_pGlow = MakeGlow(apRenderer);
}

bool LoadBanner(SDL_Renderer* apRenderer, const char* apFile)
{
    int iWidth, iHeight, iKind;
    stbi_uc* pImage = stbi_load(apFile, &iWidth, &iHeight, &iKind, 3);
    if (!pImage)
        return false;
    // Averaged down to about the size it is shown at, which also keeps huge pictures within what a texture can be.
    int iStep = std::max(1, std::max(iWidth / 2048, iHeight / 4096) + (iWidth > 2048 || iHeight > 4096));
    int iW = std::max(1, iWidth / iStep), iH = std::max(1, iHeight / iStep);
    std::vector<uint32_t> k((size_t)iW * iH);
    for (int y = 0; y < iH; ++y)
        for (int x = 0; x < iW; ++x)
        {
            uint32_t aui[3] = {}, uiCount = 0;
            for (int j = y * iStep; j < std::min(iHeight, (y + 1) * iStep); ++j)
                for (int i = x * iStep; i < std::min(iWidth, (x + 1) * iStep); ++i, ++uiCount)
                    for (int c = 0; c < 3; ++c)
                        aui[c] += pImage[((size_t)j * iWidth + i) * 3 + c];
            k[(size_t)y * iW + x] = 0xFF000000u | aui[0] / uiCount << 16 | aui[1] / uiCount << 8 | aui[2] / uiCount;
        }
    stbi_image_free(pImage);
    SDL_Texture* p = Texture(apRenderer, k, iW, iH);
    if (!p)
        return false;
    DropBanner();
    s_pBanner = p;
    return true;
}

void DropBanner()
{
    if (s_pBanner)
        SDL_DestroyTexture(s_pBanner);
    s_pBanner = nullptr;
}

bool HasBanner() { return s_pBanner != nullptr; }

static void Glow(ImDrawList* apDraw, ImVec2 akCenter, float afRadius, ImU32 auiColor)
{
    apDraw->AddImage(Id(s_pGlow), {akCenter.x - afRadius, akCenter.y - afRadius},
                     {akCenter.x + afRadius, akCenter.y + afRadius}, {0, 0}, {1, 1}, auiColor);
}

// A keep on a hill at nightfall, or the player's own picture.
static void Picture(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float fWidth = akMax.x - akMin.x, fHeight = akMax.y - akMin.y;
    if (s_pBanner)
    {
        int iWidth, iHeight;
        SDL_QueryTexture(s_pBanner, nullptr, nullptr, &iWidth, &iHeight);
        float fShown = fHeight / fWidth * iWidth / iHeight;  // part of the picture's height that fits
        float fTop = std::max(0.0f, 1.0f - fShown) * 0.15f;  // 0 shows its top, 1 its bottom
        float fSide = std::max(0.0f, 1.0f - 1.0f / fShown) * 0.5f;  // for one flatter than the banner
        apDraw->AddImage(Id(s_pBanner), akMin, akMax, {fSide, fTop}, {1 - fSide, fTop + std::min(1.0f, fShown)});
        return;
    }
    apDraw->PushClipRect(akMin, akMax, true);
    const ImU32 kTop = IM_COL32(13, 15, 24, 255), kMid = IM_COL32(56, 36, 40, 255), kLow = IM_COL32(196, 98, 42, 255);
    float fMid = akMin.y + fHeight * 0.5f;
    apDraw->AddRectFilledMultiColor(akMin, {akMax.x, fMid}, kTop, kTop, kMid, kMid);
    apDraw->AddRectFilledMultiColor({akMin.x, fMid}, akMax, kMid, kMid, kLow, kLow);
    for (int i = 0; i < 90; ++i)
    {
        float x = akMin.x + Hash(i, 1) * fWidth, y = akMin.y + Hash(i, 2) * fHeight * 0.5f;
        apDraw->AddCircleFilled({x, y}, (0.6f + 0.7f * Hash(i, 3)) * afScale,
                                IM_COL32(240, 226, 200, 50 + (int)(150 * Hash(i, 4))), 8);
    }

    auto Ridge = [&](float afBase, float afSwing, float afLength, float afPhase, ImU32 auiColor) {
        auto Top = [&](float x) {
            float t = x / (afLength * afScale) + afPhase;
            return akMin.y + fHeight * (afBase - afSwing * (0.65f * sinf(t) + 0.25f * sinf(t * 2.3f + 1) +
                                                            0.10f * sinf(t * 6.1f)));
        };
        ImDrawListFlags iFlags = apDraw->Flags;  // smoothing would leave seams between the columns
        for (float x = 0; x < fWidth; x += 4)
        {
            ImVec2 kLeft(akMin.x + x, Top(x)), kRight(akMin.x + x + 4, Top(x + 4));
            apDraw->Flags = iFlags & ~ImDrawListFlags_AntiAliasedFill;
            apDraw->AddQuadFilled(kLeft, kRight, {kRight.x, akMax.y}, {kLeft.x, akMax.y}, auiColor);
            apDraw->Flags = iFlags;
            apDraw->AddLine(kLeft, kRight, auiColor, 2);
        }
    };
    Ridge(0.74f, 0.09f, 230, 0.4f, IM_COL32(74, 44, 38, 255));

    // The keep, in tenths of the banner's height around its middle.
    float u = fHeight / 10, cx = akMin.x + fWidth * 0.5f, cy = akMin.y + fHeight * 0.86f;
    const ImU32 kKeep = IM_COL32(26, 19, 20, 255), kLit = IM_COL32(255, 190, 96, 255);
    Glow(apDraw, {cx, cy - u}, u * 9, IM_COL32(230, 120, 50, 90));
    auto Tower = [&](float x, float w, float h, int aiTeeth) {
        float x0 = cx + (x - w / 2) * u, x1 = cx + (x + w / 2) * u, y = cy - h * u;
        apDraw->AddRectFilled({x0, y}, {x1, cy + 2 * u}, kKeep);
        float fTooth = (x1 - x0) / (float)(aiTeeth * 2 - 1);
        for (int i = 0; i < aiTeeth; ++i)
            apDraw->AddRectFilled({x0 + fTooth * 2 * i, y - 0.35f * u}, {x0 + fTooth * (2 * i + 1), y + 1}, kKeep);
    };
    auto Spire = [&](float x, float w, float h, float r) {
        float y = cy - h * u;
        apDraw->AddRectFilled({cx + (x - w / 2) * u, y}, {cx + (x + w / 2) * u, cy + 2 * u}, kKeep);
        apDraw->AddTriangleFilled({cx + x * u, y - r * u}, {cx + (x + w * 0.72f) * u, y}, {cx + (x - w * 0.72f) * u, y},
                                  kKeep);
    };
    auto Window = [&](float x, float h) {
        ImVec2 k(cx + x * u, cy - h * u);
        Glow(apDraw, k, 0.7f * u, IM_COL32(255, 160, 70, 130));
        apDraw->AddRectFilled({k.x - 0.09f * u, k.y - 0.2f * u}, {k.x + 0.09f * u, k.y + 0.2f * u}, kLit, 0.09f * u);
    };
    Tower(0, 13, 1.3f, 15);
    Tower(-5.8f, 1.7f, 2.8f, 4);
    Tower(6.0f, 1.9f, 2.4f, 4);
    Tower(0.6f, 3.6f, 3.6f, 6);
    Spire(-1.7f, 1.1f, 5.0f, 1.7f);
    Spire(2.7f, 0.9f, 3.9f, 1.4f);
    Window(-1.7f, 4.3f);
    Window(0.2f, 2.7f);
    Window(1.2f, 2.7f);
    Window(-5.8f, 1.9f);
    Window(6.0f, 1.5f);
    Ridge(0.90f, 0.07f, 150, 3.6f, IM_COL32(17, 13, 13, 255));
    apDraw->PopClipRect();
}

void Shade(ImDrawList* apDraw, int aiStart, float afTop, float afBottom, ImU32 auiTop, ImU32 auiBottom)
{
    ImVec4 kTop = ImGui::ColorConvertU32ToFloat4(auiTop), kBottom = ImGui::ColorConvertU32ToFloat4(auiBottom);
    for (int i = aiStart; i < apDraw->VtxBuffer.Size; ++i)
    {
        ImDrawVert& r = apDraw->VtxBuffer[i];
        float t = Clamp((r.pos.y - afTop) / std::max(1.0f, afBottom - afTop));
        float fOwn = (float)(r.col >> IM_COL32_A_SHIFT) / 255.0f;  // 0 on smoothed edges
        r.col = ImGui::ColorConvertFloat4ToU32({Mix(kTop.x, kBottom.x, t), Mix(kTop.y, kBottom.y, t),
                                                Mix(kTop.z, kBottom.z, t), Mix(kTop.w, kBottom.w, t) * fOwn});
    }
}

void Fade(ImDrawList* apDraw, int aiStart, float afAlpha)
{
    if (afAlpha >= 1)
        return;
    for (int i = aiStart; i < apDraw->VtxBuffer.Size; ++i)
    {
        ImU32& r = apDraw->VtxBuffer[i].col;
        ImU32 uiAlpha = (ImU32)((float)(r >> IM_COL32_A_SHIFT) * afAlpha);
        r = (r & ~IM_COL32_A_MASK) | uiAlpha << IM_COL32_A_SHIFT;
    }
}

static float Line(float afScale) { return std::max(1.0f, floorf(afScale + 0.25f)); }

static ImU32 Tint(ImU32 auiColor, float afWhite)  // towards white, or black below 0
{
    ImVec4 k = ImGui::ColorConvertU32ToFloat4(auiColor);
    float fTo = afWhite > 0 ? 1.0f : 0.0f, t = fabsf(afWhite);
    return ImGui::ColorConvertFloat4ToU32({Mix(k.x, fTo, t), Mix(k.y, fTo, t), Mix(k.z, fTo, t), k.w});
}

// A frame of one line, lit from the top left.
static void Edge(ImDrawList* apDraw, ImVec2 a, ImVec2 b, float s, ImU32 auiLit, ImU32 auiDark)
{
    apDraw->AddRectFilled({a.x, a.y}, {b.x, a.y + s}, auiLit);
    apDraw->AddRectFilled({a.x, a.y + s}, {a.x + s, b.y - s}, auiLit);
    apDraw->AddRectFilled({a.x, b.y - s}, {b.x, b.y}, auiDark);
    apDraw->AddRectFilled({b.x - s, a.y + s}, {b.x, b.y - s}, auiDark);
}

static const ImU32 kLight = IM_COL32(255, 255, 255, 255), kShadow = IM_COL32(126, 134, 146, 255),
                   kOutline = IM_COL32(58, 66, 78, 255);

void Banner(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float s = Line(afScale), f = 5 * s;
    Raised(apDraw, akMin, akMax, afScale, IM_COL32(232, 236, 241, 255), IM_COL32(150, 158, 170, 255));
    ImVec2 a(akMin.x + f, akMin.y + f), b(akMax.x - f, akMax.y - f);
    Edge(apDraw, {a.x - s, a.y - s}, {b.x + s, b.y + s}, s, kShadow, kLight);
    apDraw->AddRectFilled(a, b, IM_COL32(10, 12, 16, 255));
    Picture(apDraw, {a.x + s, a.y + s}, {b.x - s, b.y - s}, afScale);

    // Glass over it.
    apDraw->PushClipRect(a, b, true);
    int iStart = apDraw->VtxBuffer.Size;
    float fHeight = b.y - a.y, fWidth = b.x - a.x;
    ImVec2 ak[] = {a, {a.x + fWidth * 0.62f, a.y}, {a.x + fWidth * 0.62f - fHeight * 0.55f, b.y}, {a.x, b.y}};
    apDraw->AddConvexPolyFilled(ak, 4, kLight);
    Shade(apDraw, iStart, a.y, b.y, IM_COL32(255, 255, 255, 62), IM_COL32(255, 255, 255, 6));
    apDraw->PopClipRect();
}

void Metal(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax)
{
    ImVec2 kPart(std::min(1.0f, (akMax.x - akMin.x) / 1024), std::min(1.0f, (akMax.y - akMin.y) / 1024));
    apDraw->AddImage(Id(s_pMetal), akMin, akMax, {0, 0}, kPart);
    const ImU32 kUp = IM_COL32(255, 255, 255, 70), kNone = IM_COL32(255, 255, 255, 0);
    float fEnd = akMin.y + (akMax.y - akMin.y) * 0.3f;
    apDraw->AddRectFilledMultiColor(akMin, {akMax.x, fEnd}, kUp, kUp, kNone, kNone);
}

void Raised(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiTop, ImU32 auiBottom)
{
    float s = Line(afScale);
    apDraw->AddRectFilledMultiColor(akMin, akMax, auiTop, auiTop, auiBottom, auiBottom);
    Edge(apDraw, akMin, akMax, s, kOutline, kOutline);
    Edge(apDraw, {akMin.x + s, akMin.y + s}, {akMax.x - s, akMax.y - s}, s, kLight, kShadow);
}

void Sunken(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiFill)
{
    float s = Line(afScale);
    apDraw->AddRectFilled(akMin, akMax, auiFill);
    Edge(apDraw, akMin, akMax, s, kShadow, kLight);
    Edge(apDraw, {akMin.x + s, akMin.y + s}, {akMax.x - s, akMax.y - s}, s, kOutline, IM_COL32(205, 210, 218, 255));
}

void Groove(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, float afGapStart, float afGapEnd)
{
    float s = Line(afScale);
    auto Frame = [&](ImVec2 a, ImVec2 b, ImU32 auiColor) {
        apDraw->AddRectFilled(a, {afGapStart, a.y + s}, auiColor);
        apDraw->AddRectFilled({afGapEnd, a.y}, {b.x, a.y + s}, auiColor);
        apDraw->AddRectFilled({a.x, a.y + s}, {a.x + s, b.y - s}, auiColor);
        apDraw->AddRectFilled({b.x - s, a.y + s}, {b.x, b.y - s}, auiColor);
        apDraw->AddRectFilled({a.x, b.y - s}, b, auiColor);
    };
    Frame({akMin.x + s, akMin.y + s}, akMax, kLight);
    Frame(akMin, {akMax.x - s, akMax.y - s}, IM_COL32(150, 158, 170, 255));
}

void Tab(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, bool abOn, bool abHovered)
{
    float s = Line(afScale), r = 5 * s;
    const ImDrawFlags iTop = ImDrawFlags_RoundCornersTop;
    apDraw->AddRectFilled(akMin, akMax, kOutline, r, iTop);
    apDraw->AddRectFilled({akMin.x + s, akMin.y + s}, {akMax.x - s, akMax.y}, abOn ? kLight : kShadow, r - s, iTop);
    int iStart = apDraw->VtxBuffer.Size;
    apDraw->AddRectFilled({akMin.x + 2 * s, akMin.y + 2 * s}, {akMax.x - 2 * s, akMax.y}, kLight, r - 2 * s, iTop);
    ImU32 uiTop = abOn        ? IM_COL32(250, 251, 253, 255)
                  : abHovered ? IM_COL32(222, 228, 236, 255)
                              : IM_COL32(204, 210, 219, 255);
    ImU32 uiBottom = abOn        ? IM_COL32(226, 230, 236, 255)
                     : abHovered ? IM_COL32(184, 193, 206, 255)
                                 : IM_COL32(164, 172, 184, 255);
    Shade(apDraw, iStart, akMin.y, akMax.y, uiTop, uiBottom);
    if (abOn)
    {
        apDraw->AddRectFilled({akMin.x + r, akMin.y + s}, {akMax.x - r, akMin.y + 3 * s}, IM_COL32(255, 154, 32, 255));
        apDraw->AddRectFilled({akMin.x + r, akMin.y}, {akMax.x - r, akMin.y + s}, IM_COL32(196, 100, 8, 255));
    }
}

void Gel(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiColor, bool abDown)
{
    float s = Line(afScale), fHeight = akMax.y - akMin.y, r = fHeight * 0.5f;
    // The hole it sits in, its rim, then the gel: dark above, glowing below, with a shine on top.
    int iStart = apDraw->VtxBuffer.Size;
    float f = 3 * s;
    apDraw->AddRectFilled({akMin.x - f, akMin.y - f}, {akMax.x + f, akMax.y + f}, kLight, r + f);
    Shade(apDraw, iStart, akMin.y - f, akMax.y + f, IM_COL32(110, 118, 130, 255), IM_COL32(250, 251, 253, 255));
    apDraw->AddRectFilled({akMin.x - s, akMin.y - s}, {akMax.x + s, akMax.y + s}, Tint(auiColor, -0.72f), r + s);
    iStart = apDraw->VtxBuffer.Size;
    apDraw->AddRectFilled(akMin, akMax, kLight, r);
    Shade(apDraw, iStart, akMin.y, akMax.y, Tint(auiColor, abDown ? -0.5f : -0.35f),
          Tint(auiColor, abDown ? 0.1f : 0.3f));
    iStart = apDraw->VtxBuffer.Size;
    float x = r * 0.35f, fTop = akMin.y + 2 * s, fBottom = akMin.y + fHeight * 0.5f;
    apDraw->AddRectFilled({akMin.x + x, fTop}, {akMax.x - x, fBottom}, kLight, (fBottom - fTop) * 0.5f);
    Shade(apDraw, iStart, fTop, fBottom, IM_COL32(255, 255, 255, abDown ? 110 : 190), IM_COL32(255, 255, 255, 35));
}

void Lamp(ImDrawList* apDraw, ImVec2 akCenter, float afRadius, ImU32 auiColor)
{
    float r = afRadius;
    apDraw->AddCircleFilled(akCenter, r, Tint(auiColor, -0.6f), 24);
    int iStart = apDraw->VtxBuffer.Size;
    apDraw->AddCircleFilled(akCenter, r * 0.84f, kLight, 24);
    Shade(apDraw, iStart, akCenter.y - r, akCenter.y + r, Tint(auiColor, -0.15f), Tint(auiColor, 0.55f));
    iStart = apDraw->VtxBuffer.Size;
    apDraw->AddEllipseFilled({akCenter.x, akCenter.y - r * 0.38f}, {r * 0.52f, r * 0.34f}, kLight, 0, 20);
    Shade(apDraw, iStart, akCenter.y - r * 0.72f, akCenter.y, IM_COL32(255, 255, 255, 235),
          IM_COL32(255, 255, 255, 60));
}

void Lcd(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale, ImU32 auiLight)
{
    float s = Line(afScale), f = 5 * s;
    Raised(apDraw, akMin, akMax, afScale, IM_COL32(74, 80, 90, 255), IM_COL32(38, 42, 50, 255));
    Edge(apDraw, {akMin.x + s, akMin.y + s}, {akMax.x - s, akMax.y - s}, s, IM_COL32(138, 146, 158, 255),
         IM_COL32(20, 22, 28, 255));
    ImVec2 a(akMin.x + f, akMin.y + f), b(akMax.x - f, akMax.y - f);
    ImU32 uiUp = Tint(auiLight, -0.12f), uiDown = Tint(auiLight, 0.14f);
    apDraw->AddRectFilledMultiColor(a, b, uiUp, uiUp, uiDown, uiDown);
    apDraw->PushClipRect(a, b, true);
    Glow(apDraw, {(a.x + b.x) / 2, b.y}, (b.x - a.x) * 0.55f, IM_COL32(255, 255, 220, 90));
    apDraw->PopClipRect();
    const ImU32 kDark = IM_COL32(0, 0, 0, 110), kNone = IM_COL32(0, 0, 0, 0);
    apDraw->AddRectFilledMultiColor(a, {b.x, a.y + 5 * s}, kDark, kDark, kNone, kNone);
    apDraw->AddRectFilledMultiColor(a, {a.x + 4 * s, b.y}, kDark, kNone, kNone, kDark);
}

void LcdLines(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float s = Line(afScale), f = 5 * s;
    for (float y = akMin.y + f; y < akMax.y - f; y += 2 * s)
        apDraw->AddRectFilled({akMin.x + f, y}, {akMax.x - f, y + s}, IM_COL32(20, 40, 10, 16));
}
}  // namespace art
