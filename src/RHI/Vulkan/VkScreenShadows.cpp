// Vulkan RHI backend: screen-space ambient occlusion and sun contact shadows, from the scene's depth buffer.
//
// Three full-screen passes at the target's size, inside the scene's viewport:
//   1. occlusion (r) and contact shadow (g) per pixel into an R8G8 image: view-space position from depth, a normal
//      from the nearer neighbours, 12 taps in a rotated spiral for the occlusion, a 16-step march towards the sun for
//      the shadow (a pixel whose ray passes just behind the depth buffer is in shadow);
//   2. a depth-aware blur across;
//   3. the same blur down, multiplied into the colour target (blend ZERO / SRC_COLOR), every sample of it.
// Multisampled depth is read at sample 0. Both effects fade out with distance; the sky (depth 1) is left alone.
#include "RHI/Vulkan/VkDevice.h"

#include <stdio.h>
#include <string.h>

namespace rhi
{
namespace vk
{

extern std::atomic<uint32_t> g_aStatPasses;

// clang-format off: GLSL source, one statement per line
static const char kSsVS[] =
    "#version 450\n"
    "void main() {\n"
    "    vec2 p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);\n"
    "    gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);\n"
    "}\n";

static const char kSsCommon[] =
    "#ifdef MSDEPTH\n"
    "layout(set = 0, binding = 0) uniform sampler2DMS depthTex;\n"
    "#else\n"
    "layout(set = 0, binding = 0) uniform sampler2D depthTex;\n"
    "#endif\n"
    "layout(set = 0, binding = 1) uniform sampler2D aoTex;\n"
    "layout(set = 0, binding = 2) uniform sampler2D sunTex;\n"
    // ray: left, right - left, bottom, top - bottom; clip: near, far, AO radius, AO strength;
    // sun: direction (view space), contact strength; cs: contact length, fade start, fade end, pixels per unit at 1;
    // vp: viewport x, y, width, height in pixels; dir: blur step; lm0-2: view space -> sun map clip space;
    // sunp: sun shadow strength, map texel, depth per unit, 0
    "layout(push_constant) uniform P { vec4 ray, clip, sun, cs, vp, dir, lm0, lm1, lm2, sunp; } pc;\n"
    "layout(location = 0) out vec4 o;\n"
    "float RawDepth(ivec2 p) {\n"
    "    p = clamp(p, ivec2(pc.vp.xy), ivec2(pc.vp.xy + pc.vp.zw) - 1);\n"
    "    return texelFetch(depthTex, p, 0).r;\n"
    "}\n"
    "float ViewZ(float d) { return pc.clip.x * pc.clip.y / (pc.clip.y - d * (pc.clip.y - pc.clip.x)); }\n"
    "vec3 ViewPos(vec2 px, float z) {\n"
    "    vec2 uv = (px - pc.vp.xy) / pc.vp.zw;\n"
    "    return vec3((pc.ray.x + uv.x * pc.ray.y) * z, (pc.ray.z + (1.0 - uv.y) * pc.ray.w) * z, z);\n"
    "}\n"
    "vec3 PosAt(ivec2 p) { return ViewPos(vec2(p) + 0.5, ViewZ(RawDepth(p))); }\n";

static const char kSsMain[] =
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy);\n"
    "    float d = RawDepth(p);\n"
    "    if (d >= 0.99999) { o = vec4(1.0); return; }\n"
    "    vec3 P = ViewPos(gl_FragCoord.xy, ViewZ(d));\n"
    "    vec3 px1 = PosAt(p + ivec2(1, 0)), px0 = PosAt(p - ivec2(1, 0));\n"
    "    vec3 py1 = PosAt(p + ivec2(0, 1)), py0 = PosAt(p - ivec2(0, 1));\n"
    "    vec3 dx = abs(px1.z - P.z) < abs(P.z - px0.z) ? px1 - P : P - px0;\n"
    "    vec3 dy = abs(py1.z - P.z) < abs(P.z - py0.z) ? py1 - P : P - py0;\n"
    "    vec3 N = normalize(cross(dx, dy));\n"
    "    if (dot(N, P) > 0.0) N = -N;\n"
    "    float fade = 1.0 - smoothstep(pc.cs.y, pc.cs.z, P.z);\n"
    "    float ao = 1.0, sh = 1.0;\n"
    "    float noise = fract(52.9829189 * fract(dot(vec2(p), vec2(0.06711056, 0.00583715))));\n"
    "    if (fade > 0.0 && pc.clip.w > 0.0) {\n"
    "        float rad = pc.clip.z;\n"
    "        float rpx = min(rad * pc.cs.w / P.z, 100.0);\n"
    "        if (rpx > 1.0) {\n"
    "            float occ = 0.0;\n"
    "            for (int i = 0; i < 12; ++i) {\n"
    "                float t = (float(i) + 0.5) / 12.0;\n"
    "                float a = noise * 6.2831853 + float(i) * 2.3999632;\n"
    "                vec2 off = vec2(cos(a), sin(a)) * rpx * t;\n"
    "                vec3 Q = PosAt(p + ivec2(round(off)));\n"
    "                vec3 v = Q - P;\n"
    "                float vv = dot(v, v);\n"
    "                float vn = dot(v, N) * inversesqrt(vv + 1e-4);\n"
    "                occ += max(vn - 0.15, 0.0) * clamp(1.0 - vv / (rad * rad), 0.0, 1.0);\n"
    "            }\n"
    "            ao = clamp(1.0 - pc.clip.w * occ / 12.0 * 2.0, 0.0, 1.0);\n"
    "        }\n"
    "    }\n"
    // the sun shadow map: 3x3 comparisons, a bias growing as the surface turns from the sun, fading at its edge
    "    float ndl = dot(N, pc.sun.xyz);\n"
    "    if (pc.sunp.x > 0.0 && ndl > 0.0) {\n"
    "        vec4 Pv = vec4(P, 1.0);\n"
    "        vec3 L = vec3(dot(pc.lm0, Pv), dot(pc.lm1, Pv), dot(pc.lm2, Pv));\n"
    "        vec2 uv = vec2(L.x * 0.5 + 0.5, 0.5 - L.y * 0.5);\n"
    "        float edge = clamp((1.0 - max(abs(L.x), abs(L.y))) * 10.0, 0.0, 1.0);\n"
    "        if (edge > 0.0 && L.z > 0.0 && L.z < 1.0) {\n"
    "            float bias = (4.0 + 0.004 * P.z + 12.0 * (1.0 - ndl)) * pc.sunp.z;\n"
    "            float lit = 0.0;\n"
    "            for (int y = -1; y <= 1; ++y)\n"
    "                for (int x = -1; x <= 1; ++x)\n"
    "                    lit += L.z - bias > texture(sunTex, uv + vec2(x, y) * pc.sunp.y).r ? 0.0 : 1.0;\n"
    "            float k = (1.0 - lit / 9.0) * edge * clamp(ndl * 4.0, 0.0, 1.0);\n"
    "            sh = 1.0 - pc.sunp.x * k;\n"
    "        }\n"
    "    }\n"
    "    if (fade > 0.0 && pc.sun.w > 0.0 && ndl > 0.02) {\n"
    "        float len = pc.cs.x;\n"
    "        for (int i = 0; i < 16; ++i) {\n"
    "            float t = (float(i) + noise) / 16.0;\n"
    "            vec3 R = P + N * (0.5 + 0.002 * P.z) + pc.sun.xyz * len * t;\n"
    "            if (R.z <= pc.clip.x) break;\n"
    "            vec2 uv = vec2((R.x / R.z - pc.ray.x) / pc.ray.y, 1.0 - (R.y / R.z - pc.ray.z) / pc.ray.w);\n"
    "            if (any(lessThan(uv, vec2(0.0))) || any(greaterThan(uv, vec2(1.0)))) break;\n"
    "            float zs = ViewZ(RawDepth(ivec2(pc.vp.xy + uv * pc.vp.zw)));\n"
    "            float dz = R.z - zs;\n"
    "            if (dz > 0.5 + 0.002 * R.z && dz < max(30.0, len * 0.5)) {\n"
    "                sh = min(sh, 1.0 - pc.sun.w * (1.0 - t * t));\n"
    "                break;\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "    o = vec4(mix(1.0, ao, fade), sh, 0.0, 1.0);\n"
    "}\n";

static const char kSsBlur[] =
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy);\n"
    "    float z0 = ViewZ(RawDepth(p));\n"
    "    vec2 sum = vec2(0.0);\n"
    "    float wsum = 0.0;\n"
    "    for (int k = -4; k <= 4; ++k) {\n"
    "        ivec2 q = clamp(p + ivec2(pc.dir.xy * float(k)), ivec2(pc.vp.xy), ivec2(pc.vp.xy + pc.vp.zw) - 1);\n"
    "        float z = ViewZ(RawDepth(q));\n"
    "        float w = exp(-float(k * k) / 8.0) * exp(-abs(z - z0) / (0.02 * z0 + 2.0));\n"
    "        sum += texelFetch(aoTex, q, 0).rg * w;\n"
    "        wsum += w;\n"
    "    }\n"
    "    vec2 r = sum / max(wsum, 1e-4);\n"
    "#ifdef COMPOSITE\n"
    "    float m = r.x * r.y;\n"
    "    o = vec4(m, m, m, 1.0);\n"
    "#else\n"
    "    o = vec4(r, 0.0, 1.0);\n"
    "#endif\n"
    "}\n";
// clang-format on

enum SsStage
{
    SS_MAIN,
    SS_BLUR,
    SS_COMPOSITE,
    SS_STAGES
};

struct SsPipe
{
    int stage;
    bool ms;
    VkFormat format;
    uint32_t samples;
    VkPipeline pipe;
};

struct SsState
{
    bool failed = false;
    VkDescriptorSetLayout set = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkShaderModule vs = VK_NULL_HANDLE;
    VkShaderModule fs[SS_STAGES][2] = {};  // by stage and multisampled depth
    VkSampler sampler = VK_NULL_HANDLE;
    std::vector<SsPipe> pipes;
    GpuImage ao[2];
};

static VkShaderModule SsModule(VulkanDevice* d, const std::string& kGlsl, bool bPixel, const char* pName)
{
    ShaderModule m;
    if (!d->CompileModule(kGlsl, bPixel, pName, m, false))
        return VK_NULL_HANDLE;
    return m.module;
}

bool VulkanDevice::SsInit()
{
    if (m_pSs)
        return !m_pSs->failed;
    m_pSs = new SsState();
    SsState& s = *m_pSs;
    s.failed = true;
    if (m_kProps.limits.maxPushConstantsSize < 160)
    {
        Log("Vulkan: screen-space shadows need 160 bytes of push constants, the device has %u",
            m_kProps.limits.maxPushConstantsSize);
        return false;
    }
    VkDescriptorSetLayoutBinding akBinding[3] = {
        {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0}};
    VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
    kSet.bindingCount = 3;
    kSet.pBindings = akBinding;
    if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &s.set) != VK_SUCCESS)
        return false;
    VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 160};
    VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    kLayout.setLayoutCount = 1;
    kLayout.pSetLayouts = &s.set;
    kLayout.pushConstantRangeCount = 1;
    kLayout.pPushConstantRanges = &kRange;
    if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &s.layout) != VK_SUCCESS)
        return false;
    VkSamplerCreateInfo kSampler = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    kSampler.magFilter = kSampler.minFilter = VK_FILTER_NEAREST;
    kSampler.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    kSampler.addressModeU = kSampler.addressModeV = kSampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (vkCreateSampler(m_hDevice, &kSampler, 0, &s.sampler) != VK_SUCCESS)
        return false;
    s.vs = SsModule(this, kSsVS, false, "ss_vs");
    if (!s.vs)
        return false;
    for (int iStage = 0; iStage < SS_STAGES; ++iStage)
        for (int iMs = 0; iMs < 2; ++iMs)
        {
            std::string k = "#version 450\n";
            if (iMs)
                k += "#define MSDEPTH 1\n";
            if (iStage == SS_COMPOSITE)
                k += "#define COMPOSITE 1\n";
            k += kSsCommon;
            k += iStage == SS_MAIN ? kSsMain : kSsBlur;
            s.fs[iStage][iMs] = SsModule(this, k, true, "ss_fs");
            if (!s.fs[iStage][iMs])
                return false;
        }
    s.failed = false;
    Log("Vulkan: screen-space shadows ready");
    return true;
}

void VulkanDevice::SsDestroy()
{
    if (!m_pSs)
        return;
    SsState& s = *m_pSs;
    for (SsPipe& p : s.pipes)
        vkDestroyPipeline(m_hDevice, p.pipe, 0);
    for (GpuImage& k : s.ao)
        DestroyImage(k);
    if (s.vs)
        vkDestroyShaderModule(m_hDevice, s.vs, 0);
    for (auto& a : s.fs)
        for (VkShaderModule h : a)
            if (h)
                vkDestroyShaderModule(m_hDevice, h, 0);
    if (s.sampler)
        vkDestroySampler(m_hDevice, s.sampler, 0);
    if (s.layout)
        vkDestroyPipelineLayout(m_hDevice, s.layout, 0);
    if (s.set)
        vkDestroyDescriptorSetLayout(m_hDevice, s.set, 0);
    delete m_pSs;
    m_pSs = nullptr;
}

static VkPipeline SsPipeline(VulkanDevice* d, SsState& s, int iStage, bool bMs, VkFormat eFormat, uint32_t uiSamples)
{
    for (SsPipe& p : s.pipes)
        if (p.stage == iStage && p.ms == bMs && p.format == eFormat && p.samples == uiSamples)
            return p.pipe;
    VkPipelineShaderStageCreateInfo akStages[2] = {{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO},
                                                   {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO}};
    akStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    akStages[0].module = s.vs;
    akStages[0].pName = "main";
    akStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    akStages[1].module = s.fs[iStage][bMs];
    akStages[1].pName = "main";
    VkPipelineVertexInputStateCreateInfo kVi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo kIa = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    kIa.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPipelineViewportStateCreateInfo kVp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    kVp.viewportCount = kVp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo kRs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    kRs.polygonMode = VK_POLYGON_MODE_FILL;
    kRs.cullMode = VK_CULL_MODE_NONE;
    kRs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo kMs = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    kMs.rasterizationSamples = (VkSampleCountFlagBits)uiSamples;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
    if (iStage == SS_COMPOSITE)
    {
        // colour *= the shader's output; alpha kept
        kAtt.blendEnable = VK_TRUE;
        kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_SRC_COLOR;
        kAtt.colorBlendOp = VK_BLEND_OP_ADD;
        kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
        kAtt.colorWriteMask = 0x7;
    }
    else
        kAtt.colorWriteMask = 0xF;
    VkPipelineColorBlendStateCreateInfo kCb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    kCb.attachmentCount = 1;
    kCb.pAttachments = &kAtt;
    VkDynamicState aeDyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo kDyn = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    kDyn.dynamicStateCount = 2;
    kDyn.pDynamicStates = aeDyn;
    VkPipelineRenderingCreateInfo kRendering = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    kRendering.colorAttachmentCount = 1;
    kRendering.pColorAttachmentFormats = &eFormat;
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &kRendering;
    kInfo.stageCount = 2;
    kInfo.pStages = akStages;
    kInfo.pVertexInputState = &kVi;
    kInfo.pInputAssemblyState = &kIa;
    kInfo.pViewportState = &kVp;
    kInfo.pRasterizationState = &kRs;
    kInfo.pMultisampleState = &kMs;
    kInfo.pDepthStencilState = &kDs;
    kInfo.pColorBlendState = &kCb;
    kInfo.pDynamicState = &kDyn;
    kInfo.layout = s.layout;
    VkPipeline h = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(d->m_hDevice, d->m_hPipelineCache, 1, &kInfo, 0, &h) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    s.pipes.push_back({iStage, bMs, eFormat, uiSamples, h});
    return h;
}

void VulkanDevice::W_ScreenShadows(Surface* pColor, Surface* pDepth, Surface* pSunMap, const ScreenShadowParams& k)
{
    VkSurfaceObj* c = static_cast<VkSurfaceObj*>(pColor);
    VkSurfaceObj* z = static_cast<VkSurfaceObj*>(pDepth);
    VkSurfaceObj* m = static_cast<VkSurfaceObj*>(pSunMap);
    GpuImage* pSun =
        m && m->m_pStorage->hasImage && m->m_pStorage->img.sampledView && k.fSunShadow > 0.0f ? &m->m_pStorage->img : 0;
    if (!c || !z || !c->m_pStorage->hasImage || !z->m_pStorage->hasImage || !SsInit())
        return;
    GpuImage& ci = c->m_pStorage->img;
    GpuImage& zi = z->m_pStorage->img;
    static bool s_bWarned = false;
    if (!zi.sampledView || zi.width != ci.width || zi.height != ci.height)
    {
        if (!s_bWarned)
            Log("Vulkan: screen-space shadows skipped: the depth buffer can't be read (%ux%u, %u samples, view %d)",
                zi.width, zi.height, zi.samples, zi.sampledView != VK_NULL_HANDLE);
        s_bWarned = true;
        return;
    }
    SsState& s = *m_pSs;
    const uint32_t uiW = ci.width, uiH = ci.height;
    for (GpuImage& a : s.ao)
        if (!a.image || a.width != uiW || a.height != uiH)
        {
            DestroyImage(a);
            VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
            kInfo.imageType = VK_IMAGE_TYPE_2D;
            kInfo.format = VK_FORMAT_R8G8_UNORM;
            kInfo.extent = {uiW, uiH, 1};
            kInfo.mipLevels = kInfo.arrayLayers = 1;
            kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
            kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
            kInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
            VmaAllocationCreateInfo kAlloc = {};
            kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
            if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &a.image, &a.alloc, 0) != VK_SUCCESS)
            {
                a = GpuImage();
                return;
            }
            a.format = kInfo.format;
            a.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
            a.usage = kInfo.usage;
            a.width = uiW;
            a.height = uiH;
            a.layout = VK_IMAGE_LAYOUT_UNDEFINED;
            a.sampledView = CreateView(a, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, true, 0);
            NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)a.image, "screen shadows");
        }
    const bool bMs = zi.samples > 1;
    VkPipeline hMain = SsPipeline(this, s, SS_MAIN, bMs, VK_FORMAT_R8G8_UNORM, 1);
    VkPipeline hBlur = SsPipeline(this, s, SS_BLUR, bMs, VK_FORMAT_R8G8_UNORM, 1);
    VkPipeline hComp = SsPipeline(this, s, SS_COMPOSITE, bMs, ci.format, ci.samples);
    if (!hMain || !hBlur || !hComp)
        return;
    // the scene's part of the target, in pixels
    float fX0 = k.fViewX0 * uiW, fY0 = k.fViewY0 * uiH;
    float fVW = (k.fViewX1 - k.fViewX0) * uiW, fVH = (k.fViewY1 - k.fViewY0) * uiH;
    if (fVW < 8.0f || fVH < 8.0f)
        return;
    float afPc[40] = {k.fLeft,
                      k.fRight - k.fLeft,
                      k.fBottom,
                      k.fTop - k.fBottom,
                      k.fNear,
                      k.fFar,
                      k.fAORadius,
                      k.fAO,
                      k.afSunView[0],
                      k.afSunView[1],
                      k.afSunView[2],
                      k.fSun,
                      k.fContactLength,
                      k.fFadeStart,
                      k.fFadeEnd,
                      fVW / (k.fRight - k.fLeft),
                      fX0,
                      fY0,
                      fVW,
                      fVH};
    memcpy(&afPc[24], k.afViewToLight, sizeof(k.afViewToLight));
    afPc[36] = pSun ? k.fSunShadow : 0.0f;
    afPc[37] = k.fSunTexel;
    afPc[38] = k.fSunDepthScale;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    Transition(hCmd, zi, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    zi.lastUse = zi.lastMainUse = m_uiSerial;
    if (pSun)
    {
        Transition(hCmd, *pSun, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        pSun->lastUse = pSun->lastMainUse = m_uiSerial;
    }
    auto Pass = [&](VkPipeline hPipe, GpuImage* pSrc, GpuImage& kDst, VkImageView hDstView, float fDirX, float fDirY) {
        if (pSrc)
        {
            Transition(hCmd, *pSrc, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            pSrc->lastUse = pSrc->lastMainUse = m_uiSerial;
        }
        Transition(hCmd, kDst, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        kDst.lastUse = kDst.lastMainUse = m_uiSerial;
        VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        kAtt.imageView = hDstView;
        kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        VkRenderingInfo kInfo = {VK_STRUCTURE_TYPE_RENDERING_INFO};
        kInfo.renderArea = {{0, 0}, {kDst.width, kDst.height}};
        kInfo.layerCount = 1;
        kInfo.colorAttachmentCount = 1;
        kInfo.pColorAttachments = &kAtt;
        vkCmdBeginRendering(hCmd, &kInfo);
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
        VkViewport kVp = {fX0, fY0, fVW, fVH, 0.0f, 1.0f};
        VkRect2D kSc = {{(int32_t)fX0, (int32_t)fY0}, {(uint32_t)fVW, (uint32_t)fVH}};
        vkCmdSetViewport(hCmd, 0, 1, &kVp);
        vkCmdSetScissor(hCmd, 0, 1, &kSc);
        // binding 1 is read by the blurs, 2 by the first pass when there is a sun shadow map
        const bool bSunHere = !pSrc && pSun;
        VkDescriptorImageInfo akImage[2] = {{s.sampler, zi.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
                                            {s.sampler,
                                             pSrc ? pSrc->sampledView : (bSunHere ? pSun->sampledView : zi.sampledView),
                                             VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL}};
        VkWriteDescriptorSet akWrite[2] = {{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET},
                                           {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}};
        for (int i = 0; i < 2; ++i)
        {
            akWrite[i].dstBinding = i == 0 ? 0 : (pSrc ? 1 : 2);
            akWrite[i].descriptorCount = 1;
            akWrite[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            akWrite[i].pImageInfo = &akImage[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, s.layout, 0, (pSrc || bSunHere) ? 2 : 1,
                                  akWrite);
        afPc[20] = fDirX;
        afPc[21] = fDirY;
        vkCmdPushConstants(hCmd, s.layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(afPc), afPc);
        vkCmdDraw(hCmd, 3, 1, 0, 0);
        vkCmdEndRendering(hCmd);
        g_aStatPasses.fetch_add(1, std::memory_order_relaxed);
    };
    Pass(hMain, 0, s.ao[0], s.ao[0].sampledView, 0, 0);
    Pass(hBlur, &s.ao[0], s.ao[1], s.ao[1].sampledView, 1, 0);
    Pass(hComp, &s.ao[1], ci, c->AttachmentView(), 0, 1);
    // The engine's draws rebind everything against their own layout.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = false;
    m_bPushValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_bKeyStateDirty = m_bDynDirty = true;
}

HRESULT VulkanDevice::ScreenShadows(Surface* pColor, Surface* pDepth, Surface* pSunMap, const ScreenShadowParams& k)
{
    if (!pColor || !pDepth)
        return D3DERR_INVALIDCALL;
    CsRef<Surface> kC(pColor), kZ(pDepth), kM(pSunMap);
    Emit([=]() { W_ScreenShadows(kC.p, kZ.p, kM.p, k); });
    return D3D_OK;
}

}  // namespace vk
}  // namespace rhi
