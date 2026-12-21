// The launcher's look, made from noise and simple shapes.
#include "Art.h"

#include <SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace art
{
static SDL_Texture* s_pStone;
static SDL_Texture* s_pParchment;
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

static const int kStoneW = 512, kStoneH = 320;

    // Five courses of uneven blocks; the tile repeats in both directions.
static SDL_Texture* MakeStone(SDL_Renderer* apRenderer)
{
    static const int kaJoints[5][4] = {
        {0, 148, 262, 402}, {60, 190, 330, 452}, {18, 120, 286, 380}, {84, 226, 344, 480}, {40, 170, 300, 420}};
    const int kCourse = kStoneH / 5;
    std::vector<uint32_t> k(kStoneW * kStoneH);
    for (int y = 0; y < kStoneH; ++y)
        for (int x = 0; x < kStoneW; ++x)
        {
            float fWobble = 5.0f * (Layers(x / 32.0f, y / 32.0f, 16, 10, 2) - 0.5f);
            int iRow = y / kCourse, iBlock = 3;
            float fUp = (float)(y % kCourse) + fWobble, fLeft = 1e9f, fRight = 1e9f;
            for (int i = 0; i < 4; ++i)
            {
                float fFrom = (float)((x - kaJoints[iRow][i] + kStoneW) % kStoneW);
                float fTo = (float)((kaJoints[iRow][i] - x + kStoneW) % kStoneW);
                if (fFrom < fLeft)
                {
                    fLeft = fFrom;
                    iBlock = i;
                }
                fRight = std::min(fRight, fTo);
            }
            fLeft += fWobble;
            fRight -= fWobble;
            float fDown = (float)kCourse - fUp;
            float fEdge = std::min(std::min(fUp, fDown), std::min(fLeft, fRight));
            float fFace = Clamp((fEdge - 1.5f) / 4.0f);
            float fRough = Layers(x / 16.0f, y / 16.0f, 32, 20, 4);
            float fShade = 0.62f + 0.55f * (fRough - 0.5f) * 1.6f + 0.22f * (Hash(iRow * 7 + 3, iBlock) - 0.5f);
            if (std::min(fUp, fLeft) < 8)
                fShade += 0.10f; // light from above, on the left
            if (std::min(fDown, fRight) < 8)
                fShade -= 0.12f;
            fShade = Mix(0.16f, fShade, fFace);
            k[y * kStoneW + x] = Pixel(0.33f * fShade, 0.295f * fShade, 0.27f * fShade, 1);
        }
    return Texture(apRenderer, k, kStoneW, kStoneH);
}

static SDL_Texture* MakeParchment(SDL_Renderer* apRenderer)
{
    const int kW = 1024, kH = 800;
    std::vector<uint32_t> k(kW * kH);
    for (int y = 0; y < kH; ++y)
        for (int x = 0; x < kW; ++x)
        {
            float fEdge = (float)std::min(std::min(x, kW - 1 - x), std::min(y, kH - 1 - y));
            fEdge -= 13.0f * Layers(x / 40.0f, y / 40.0f, 64, 64, 4); // worn, uneven rim
            float fStain = Layers(x / 170.0f, y / 170.0f, 64, 64, 4);
            float fGrain = Layers(x / 5.0f, y / 3.0f, 512, 512, 2);
            float fAge = Clamp(1.0f - fEdge / 60.0f);
            float fShade = 1.0f + 0.16f * (fStain - 0.5f) + 0.05f * (fGrain - 0.5f) - 0.30f * fAge * fAge;
            k[y * kW + x] = Pixel(0.875f * fShade, (0.795f - 0.05f * fAge) * fShade, (0.635f - 0.12f * fAge) * fShade,
                                  Clamp(fEdge / 1.5f));
        }
    return Texture(apRenderer, k, kW, kH);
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
    s_pStone = MakeStone(apRenderer);
    s_pParchment = MakeParchment(apRenderer);
    s_pGlow = MakeGlow(apRenderer);
}

bool LoadBanner(SDL_Renderer* apRenderer, const char* apFile)
{
    SDL_Surface* pImage = SDL_LoadBMP(apFile);
    if (!pImage)
        return false;
    s_pBanner = SDL_CreateTextureFromSurface(apRenderer, pImage);
    SDL_FreeSurface(pImage);
    if (s_pBanner)
        SDL_SetTextureScaleMode(s_pBanner, SDL_ScaleModeLinear);
    return s_pBanner != nullptr;
}

static void Glow(ImDrawList* apDraw, ImVec2 akCenter, float afRadius, ImU32 auiColor)
{
    apDraw->AddImage(Id(s_pGlow), {akCenter.x - afRadius, akCenter.y - afRadius},
                     {akCenter.x + afRadius, akCenter.y + afRadius}, {0, 0}, {1, 1}, auiColor);
}

void Wall(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float fW = roundf(kStoneW * afScale), fH = roundf(kStoneH * afScale);
    for (float y = akMin.y; y < akMax.y; y += fH)
        for (float x = akMin.x; x < akMax.x; x += fW)
            apDraw->AddImage(Id(s_pStone), {x, y}, {x + fW, y + fH});
    const ImU32 kDark = IM_COL32(8, 6, 5, 190), kClear = IM_COL32(8, 6, 5, 0);
    float fShadow = 90 * afScale;
    apDraw->AddRectFilledMultiColor(akMin, {akMax.x, akMin.y + fShadow}, kDark, kDark, kClear, kClear);
    apDraw->AddRectFilledMultiColor({akMin.x, akMax.y - fShadow}, akMax, kClear, kClear, kDark, kDark);
}

    // A keep on a hill at nightfall, or the player's own picture.
void Banner(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float fWidth = akMax.x - akMin.x, fHeight = akMax.y - akMin.y;
    if (s_pBanner)
    {
        int iWidth, iHeight;
        SDL_QueryTexture(s_pBanner, nullptr, nullptr, &iWidth, &iHeight);
        float fShown = fHeight / fWidth * iWidth / iHeight;         // part of the picture's height that fits
        float fTop = std::max(0.0f, 1.0f - fShown) * 0.15f;         // 0 shows its top, 1 its bottom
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
        ImDrawListFlags iFlags = apDraw->Flags; // smoothing would leave seams between the columns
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

static void Rivet(ImDrawList* apDraw, ImVec2 akCenter, float afRadius)
{
    apDraw->AddCircleFilled({akCenter.x + afRadius * 0.3f, akCenter.y + afRadius * 0.4f}, afRadius * 1.1f,
                            IM_COL32(0, 0, 0, 130), 16);
    apDraw->AddCircleFilled(akCenter, afRadius, IM_COL32(92, 86, 82, 255), 16);
    apDraw->AddCircleFilled({akCenter.x - afRadius * 0.3f, akCenter.y - afRadius * 0.3f}, afRadius * 0.45f,
                            IM_COL32(168, 156, 144, 255), 12);
}

void Beam(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    const ImU32 kUp = IM_COL32(74, 68, 64, 255), kDown = IM_COL32(34, 30, 29, 255);
    apDraw->AddRectFilledMultiColor(akMin, akMax, kUp, kUp, kDown, kDown);
    apDraw->AddLine(akMin, {akMax.x, akMin.y}, IM_COL32(122, 112, 104, 255), afScale);
    apDraw->AddLine({akMin.x, akMax.y}, akMax, IM_COL32(8, 7, 7, 255), 2 * afScale);
    float fStep = 80 * afScale, fMiddle = (akMin.y + akMax.y) / 2;
    for (float x = akMin.x + fStep / 2; x < akMax.x; x += fStep)
        Rivet(apDraw, {x, fMiddle}, 3 * afScale);
}

void Parchment(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float f = 5 * afScale;
    apDraw->AddImage(Id(s_pParchment), {akMin.x + f, akMin.y + f}, {akMax.x + f, akMax.y + f}, {0, 0}, {1, 1},
                     IM_COL32(0, 0, 0, 130));
    apDraw->AddImage(Id(s_pParchment), akMin, akMax);
}

void Torch(ImDrawList* apDraw, ImVec2 akFoot, float afScale)
{
    float s = afScale;
    ImVec2 kFire(akFoot.x, akFoot.y - 62 * s);
    Glow(apDraw, kFire, 230 * s, IM_COL32(255, 140, 50, 80));
    Glow(apDraw, kFire, 90 * s, IM_COL32(255, 170, 80, 110));
        // Bracket, shaft and basket.
    const ImU32 kIron = IM_COL32(28, 25, 24, 255), kEdge = IM_COL32(104, 82, 62, 255);
    apDraw->AddRectFilled({akFoot.x - 9 * s, akFoot.y - 22 * s}, {akFoot.x + 9 * s, akFoot.y - 4 * s}, kIron, 2 * s);
    apDraw->AddQuadFilled({akFoot.x - 4 * s, akFoot.y - 42 * s}, {akFoot.x + 4 * s, akFoot.y - 42 * s},
                          {akFoot.x + 2.5f * s, akFoot.y}, {akFoot.x - 2.5f * s, akFoot.y}, IM_COL32(58, 38, 25, 255));
    Rivet(apDraw, {akFoot.x, akFoot.y - 13 * s}, 2.6f * s);
    auto Flame = [&](float w, float h, float lean, ImU32 auiColor) {
        float y = akFoot.y - 46 * s;
        apDraw->PathLineTo({akFoot.x, y});
        apDraw->PathBezierCubicCurveTo({akFoot.x - w * 1.3f * s, y - h * 0.1f * s},
                                       {akFoot.x - w * 0.9f * s, y - h * 0.55f * s}, {akFoot.x + lean * s, y - h * s},
                                       20);
        apDraw->PathBezierCubicCurveTo({akFoot.x + w * 0.5f * s, y - h * 0.6f * s},
                                       {akFoot.x + w * 1.5f * s, y - h * 0.25f * s}, {akFoot.x, y}, 20);
        apDraw->PathFillConcave(auiColor);
    };
    Flame(13, 46, 3, IM_COL32(214, 82, 24, 235));
    Flame(9, 33, 1, IM_COL32(246, 152, 46, 245));
    Flame(5, 19, 0, IM_COL32(255, 226, 150, 255));
    apDraw->AddQuadFilled({akFoot.x - 11 * s, akFoot.y - 52 * s}, {akFoot.x + 11 * s, akFoot.y - 52 * s},
                          {akFoot.x + 6 * s, akFoot.y - 38 * s}, {akFoot.x - 6 * s, akFoot.y - 38 * s}, kIron);
    apDraw->AddLine({akFoot.x - 11 * s, akFoot.y - 52 * s}, {akFoot.x + 11 * s, akFoot.y - 52 * s}, kEdge, 1.5f * s);
}

void Plate(ImDrawList* apDraw, ImVec2 akMin, ImVec2 akMax, float afScale)
{
    float s = afScale, f = 4 * s;
    apDraw->AddRect({akMin.x - f, akMin.y - f}, {akMax.x + f, akMax.y + f}, IM_COL32(10, 8, 8, 255), 4 * s, 0, 3 * s);
    apDraw->AddRect({akMin.x - f / 2, akMin.y - f / 2}, {akMax.x + f / 2, akMax.y + f / 2}, IM_COL32(66, 60, 57, 255),
                    3 * s, 0, 5 * s);
    apDraw->AddLine({akMin.x - f, akMin.y - f}, {akMax.x + f, akMin.y - f}, IM_COL32(128, 116, 106, 255), s);
    apDraw->AddRect({akMin.x + 4 * s, akMin.y + 4 * s}, {akMax.x - 4 * s, akMax.y - 4 * s}, IM_COL32(236, 170, 96, 90),
                    2 * s, 0, s);
    for (ImVec2 k : {akMin, ImVec2(akMax.x, akMin.y), ImVec2(akMin.x, akMax.y), akMax})
        Rivet(apDraw, k, 4.5f * s);
}

void Rule(ImDrawList* apDraw, ImVec2 akStart, float afWidth, float afScale)
{
    const ImU32 kLine = IM_COL32(112, 40, 26, 170), kFade = IM_COL32(112, 40, 26, 0);
    float s = afScale;
    apDraw->AddQuadFilled({akStart.x + 4 * s, akStart.y - 3 * s}, {akStart.x + 8 * s, akStart.y},
                          {akStart.x + 4 * s, akStart.y + 3 * s}, {akStart.x, akStart.y}, kLine);
    apDraw->AddRectFilledMultiColor({akStart.x + 11 * s, akStart.y - 0.5f * s},
                                    {akStart.x + afWidth, akStart.y + 0.5f * s}, kLine, kFade, kFade, kLine);
}
}  // namespace art
