// port 8501: the drawing layer's Vulkan backend (ps2x_gfx_vk.h).
#include "ps2x_gfx_vk.h"
#include "ps2x_glgpu_shader.h"
#include "ps2x_vk.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace vk = ps2x::vk;
using ps2x::vk::f;

namespace
{
// ---- the GL values the drawing layer passes (it was written for OpenGL; they are plain numbers here)
enum : int
{
    kZero = 0, kOne = 1, kSrcColor = 0x0300, kOneMinusSrcColor, kSrcAlpha, kOneMinusSrcAlpha, kDstAlpha, kOneMinusDstAlpha,
    kDstColor, kOneMinusDstColor, kSrcAlphaSaturate,
    kFuncAdd = 0x8006, kMin = 0x8007, kMax = 0x8008, kFuncSubtract = 0x800A, kFuncReverseSubtract = 0x800B,
    kNever = 0x0200, kLess, kEqual, kLequal, kGreater, kNotequal, kGequal, kAlways,
    kFront = 0x0404, kBack = 0x0405, kFrontAndBack = 0x0408,
    kFramebuffer = 0x8D40, kReadFramebuffer = 0x8CA8, kDrawFramebuffer = 0x8CA9,
    kColorBit = 0x4000, kDepthBit = 0x0100,
    kMagFilter = 0x2800, kMinFilter = 0x2801, kWrapS = 0x2802, kWrapT = 0x2803,
    kNearest = 0x2600, kLinear = 0x2601, kNearestMipNearest = 0x2700, kLinearMipNearest = 0x2701, kNearestMipLinear = 0x2702,
    kLinearMipLinear = 0x2703, kRepeat = 0x2901, kClampToEdge = 0x812F, kMirroredRepeat = 0x8370, kMirrorClampToEdge = 0x8742,
    kAnisotropic = 12288, kMipBias = 16384,
};
// the drawing layer's own numbers (ps2x_gfx.h)
enum : int
{
    kRlLines = 1, kRlTriangles = 4, kRlQuads = 7,
    kUniFloat = 0, kUniVec2, kUniVec3, kUniVec4, kUniInt, kUniIvec2, kUniIvec3, kUniIvec4, kUniUint, kUniUvec2, kUniUvec3, kUniUvec4,
    kUniSampler = 12,
    kFmtGray = 1, kFmtGrayAlpha, kFmtR5G6B5, kFmtR8G8B8, kFmtR5G5B5A1, kFmtR4G4B4A4, kFmtR8G8B8A8, kFmtR32, kFmtR32G32B32,
    kFmtR32G32B32A32, kFmtR16, kFmtR16G16B16, kFmtR16G16B16A16,
    kAttachColor0 = 0, kAttachColor7 = 7, kAttachDepth = 100, kAttachTexture = 100, kAttachRenderbuffer = 200,
    kLocMvp = 6, kLocView = 7, kLocProjection = 8, kLocModel = 9, kLocNormal = 10, kLocColorDiffuse = 12, kLocMapDiffuse = 15,
};
constexpr VkFormat kDepthFormat = VK_FORMAT_D32_SFLOAT;

void say(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void say(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    std::fputs("[gfx] port 8501: ", stderr);
    std::vfprintf(stderr, fmt, a);
    std::fputc('\n', stderr);
    va_end(a);
}
void sayOnce(const char *what)
{
    static std::vector<std::string> said;
    if (std::find(said.begin(), said.end(), what) != said.end())
        return;
    said.push_back(what);
    say("%s", what);
}

// ---------------------------------------------------------------- objects
struct Tex
{
    vk::Image img;
    VkImageView view = VK_NULL_HANDLE; // (with the grey formats' swizzle; else img.view)
    int format = kFmtR8G8B8A8;
    int w = 0, h = 0;
    bool depth = false;
    int minF = kNearest, magF = kNearest, wrapS = kRepeat, wrapT = kRepeat;
    float aniso = 1.0f, lodBias = 0.0f;
    uint64_t usedFrame = 0; // frame whose command buffer reads or draws it
};

struct Fbo
{
    unsigned color = 0;      // texture id
    unsigned depth = 0;      // texture or renderbuffer id
    bool depthIsRb = false;
};

struct ShaderObj
{
    std::string code;
    bool vertex = true;
};

struct UEntry
{
    std::string name;
    int vs = -1, fs = -1, vsSampler = -1, fsSampler = -1;
    uint32_t arraySize = 1;
};

struct Prog
{
    ps2x::glgpu::Program p;
    std::vector<UEntry> entries;
    std::vector<uint8_t> vsBlock, fsBlock;
    std::vector<int> vsUnit, fsUnit; // each sampler's texture unit
    VkShaderModule vs = VK_NULL_HANDLE, fs = VK_NULL_HANDLE;
    VkDescriptorSetLayout sets[4] = {};
    VkPipelineLayout layout = VK_NULL_HANDLE;
    uint32_t serial = 0;
};

struct PipeKey
{
    uint32_t serial;
    uint8_t topology, blendOn, colorMask, depthTest, depthWrite, cullOn, flip, hasDepth;
    int32_t cullFace, depthFunc, src, dst, srcA, dstA, eq, eqA;
    VkFormat color;
    bool operator==(const PipeKey &o) const { return std::memcmp(this, &o, sizeof *this) == 0; }
};
struct PipeHash
{
    size_t operator()(const PipeKey &k) const
    {
        uint64_t h = 1469598103934665603ull;
        const auto *p = reinterpret_cast<const uint8_t *>(&k);
        for (size_t i = 0; i < sizeof k; ++i)
            h = (h ^ p[i]) * 1099511628211ull;
        return static_cast<size_t>(h);
    }
};

struct State
{
    bool on = false;
    SDL_Window *window = nullptr;
    unsigned nextTex = 1, nextFbo = 1, nextRb = 1, nextShader = 1;
    std::unordered_map<unsigned, Tex> tex, rb;
    struct KeptBuffer
    {
        vk::Buffer b;
        uint64_t usedFrame = 0;
    };
    std::unordered_map<unsigned, KeptBuffer> bufs; // meshes' vertices / indices
    unsigned nextBuf = 1;
    std::unordered_map<unsigned, Fbo> fbo;
    std::unordered_map<unsigned, ShaderObj> shaders;
    std::unordered_map<unsigned, std::unique_ptr<Prog>> progs;
    unsigned program = 0;
    uint32_t progSerial = 0;
    std::unordered_map<PipeKey, VkPipeline, PipeHash> pipes;
    std::map<std::vector<int>, VkSampler> samplers;

    // GL state
    unsigned drawFbo = 0, readFbo = 0;
    int vpX = 0, vpY = 0, vpW = 1, vpH = 1;
    bool blend = false, depthTest = false, depthWrite = true, cull = false;
    int cullFace = kBack, depthFunc = kLess;
    int src = kOne, dst = kZero, srcA = kOne, dstA = kZero, eq = kFuncAdd, eqA = kFuncAdd;
    uint8_t colorMask = 0xF;
    float clear[4] = {0, 0, 0, 0};

    // the window's depth (OpenGL's default framebuffer has one)
    vk::Image windowDepth;
    bool windowDepthFresh = false;

    // the frame
    bool frameOk = false;  // the frame has a window picture to draw on
    bool passOpen = false;
    VkImage passColor = VK_NULL_HANDLE;
    VkImage passDepth = VK_NULL_HANDLE;
    unsigned passFbo = ~0u;
    std::vector<VkDescriptorPool> pools[vk::kFramesInFlight];
    size_t poolAt[vk::kFramesInFlight] = {};
    uint64_t poolsFrame[vk::kFramesInFlight] = {};
    vk::Buffer quadIndex;   // 0,1,2,0,2,3 for each quad of the batch
    vk::Buffer zeros;       // vertex inputs the batch has no array for
    VkImageLayout windowLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    bool vsync = true;
} S;

// ---------------------------------------------------------------- helpers
VkBlendFactor bf(int g)
{
    switch (g)
    {
    case kZero: return VK_BLEND_FACTOR_ZERO;
    case kOne: return VK_BLEND_FACTOR_ONE;
    case kSrcColor: return VK_BLEND_FACTOR_SRC_COLOR;
    case kOneMinusSrcColor: return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
    case kSrcAlpha: return VK_BLEND_FACTOR_SRC_ALPHA;
    case kOneMinusSrcAlpha: return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    case kDstAlpha: return VK_BLEND_FACTOR_DST_ALPHA;
    case kOneMinusDstAlpha: return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
    case kDstColor: return VK_BLEND_FACTOR_DST_COLOR;
    case kOneMinusDstColor: return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
    case kSrcAlphaSaturate: return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
    default: return VK_BLEND_FACTOR_ONE;
    }
}
VkBlendOp bop(int g)
{
    switch (g)
    {
    case kFuncSubtract: return VK_BLEND_OP_SUBTRACT;
    case kFuncReverseSubtract: return VK_BLEND_OP_REVERSE_SUBTRACT;
    case kMin: return VK_BLEND_OP_MIN;
    case kMax: return VK_BLEND_OP_MAX;
    default: return VK_BLEND_OP_ADD;
    }
}
VkCompareOp cmp(int g)
{
    switch (g)
    {
    case kNever: return VK_COMPARE_OP_NEVER;
    case kLess: return VK_COMPARE_OP_LESS;
    case kEqual: return VK_COMPARE_OP_EQUAL;
    case kLequal: return VK_COMPARE_OP_LESS_OR_EQUAL;
    case kGreater: return VK_COMPARE_OP_GREATER;
    case kNotequal: return VK_COMPARE_OP_NOT_EQUAL;
    case kGequal: return VK_COMPARE_OP_GREATER_OR_EQUAL;
    default: return VK_COMPARE_OP_ALWAYS;
    }
}

// where a picture format lives on the GPU, and how many bytes one pixel is there
struct FmtInfo
{
    VkFormat vk;
    int gpuBytes;
    VkComponentMapping swizzle;
};
FmtInfo fmtInfo(int format)
{
    const VkComponentMapping id{VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY};
    switch (format)
    {
    case kFmtGray: return {VK_FORMAT_R8_UNORM, 1, {VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_ONE}};
    case kFmtGrayAlpha: return {VK_FORMAT_R8G8_UNORM, 2, {VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G}};
    case kFmtR32: return {VK_FORMAT_R32_SFLOAT, 4, id};
    case kFmtR32G32B32:
    case kFmtR32G32B32A32: return {VK_FORMAT_R32G32B32A32_SFLOAT, 16, id};
    case kFmtR16: return {VK_FORMAT_R16_SFLOAT, 2, id};
    case kFmtR16G16B16:
    case kFmtR16G16B16A16: return {VK_FORMAT_R16G16B16A16_SFLOAT, 8, id};
    default: return {VK_FORMAT_R8G8B8A8_UNORM, 4, id}; // (R8G8B8, the 16-bit packed ones: widened to RGBA8)
    }
}
int cpuBytes(int format)
{
    switch (format)
    {
    case kFmtGray: return 1;
    case kFmtGrayAlpha: case kFmtR5G6B5: case kFmtR5G5B5A1: case kFmtR4G4B4A4: case kFmtR16: return 2;
    case kFmtR8G8B8: return 3;
    case kFmtR16G16B16: return 6;
    case kFmtR16G16B16A16: return 8;
    case kFmtR32G32B32: return 12;
    case kFmtR32G32B32A32: return 16;
    default: return 4;
    }
}
inline uint8_t ex(uint32_t v, int bits) { return static_cast<uint8_t>((v * 255 + ((1u << bits) - 1) / 2) / ((1u << bits) - 1)); }

// pixels as the game has them -> as the GPU keeps them
std::vector<uint8_t> toGpu(int format, int w, int h, const void *src)
{
    const size_t n = static_cast<size_t>(w) * h;
    const FmtInfo fi = fmtInfo(format);
    std::vector<uint8_t> out(n * static_cast<size_t>(fi.gpuBytes));
    if (!src)
        return out;
    const auto *s = static_cast<const uint8_t *>(src);
    switch (format)
    {
    case kFmtR8G8B8:
        for (size_t i = 0; i < n; ++i)
        {
            std::memcpy(&out[i * 4], s + i * 3, 3);
            out[i * 4 + 3] = 255;
        }
        return out;
    case kFmtR5G6B5: case kFmtR5G5B5A1: case kFmtR4G4B4A4:
        for (size_t i = 0; i < n; ++i)
        {
            uint16_t v;
            std::memcpy(&v, s + i * 2, 2);
            uint8_t *o = &out[i * 4];
            if (format == kFmtR5G6B5)
                o[0] = ex(v >> 11, 5), o[1] = ex((v >> 5) & 63, 6), o[2] = ex(v & 31, 5), o[3] = 255;
            else if (format == kFmtR5G5B5A1)
                o[0] = ex(v >> 11, 5), o[1] = ex((v >> 6) & 31, 5), o[2] = ex((v >> 1) & 31, 5), o[3] = (v & 1) ? 255 : 0;
            else
                o[0] = ex(v >> 12, 4), o[1] = ex((v >> 8) & 15, 4), o[2] = ex((v >> 4) & 15, 4), o[3] = ex(v & 15, 4);
        }
        return out;
    case kFmtR32G32B32:
        for (size_t i = 0; i < n; ++i)
        {
            const float one = 1.0f;
            std::memcpy(&out[i * 16], s + i * 12, 12);
            std::memcpy(&out[i * 16 + 12], &one, 4);
        }
        return out;
    case kFmtR16G16B16:
        for (size_t i = 0; i < n; ++i)
        {
            const uint16_t one = 0x3C00;
            std::memcpy(&out[i * 8], s + i * 6, 6);
            std::memcpy(&out[i * 8 + 6], &one, 2);
        }
        return out;
    default:
        std::memcpy(out.data(), s, out.size());
        return out;
    }
}

// as the GPU keeps them -> as the game has them (read-backs)
void fromGpu(int format, int w, int h, const uint8_t *g, uint8_t *out)
{
    const size_t n = static_cast<size_t>(w) * h;
    switch (format)
    {
    case kFmtR8G8B8:
        for (size_t i = 0; i < n; ++i)
            std::memcpy(out + i * 3, g + i * 4, 3);
        return;
    case kFmtR5G6B5: case kFmtR5G5B5A1: case kFmtR4G4B4A4:
        for (size_t i = 0; i < n; ++i)
        {
            const uint8_t *p = g + i * 4;
            uint16_t v;
            if (format == kFmtR5G6B5)
                v = static_cast<uint16_t>((p[0] >> 3) << 11 | (p[1] >> 2) << 5 | (p[2] >> 3));
            else if (format == kFmtR5G5B5A1)
                v = static_cast<uint16_t>((p[0] >> 3) << 11 | (p[1] >> 3) << 6 | (p[2] >> 3) << 1 | (p[3] >= 128));
            else
                v = static_cast<uint16_t>((p[0] >> 4) << 12 | (p[1] >> 4) << 8 | (p[2] >> 4) << 4 | (p[3] >> 4));
            std::memcpy(out + i * 2, &v, 2);
        }
        return;
    case kFmtR32G32B32:
        for (size_t i = 0; i < n; ++i)
            std::memcpy(out + i * 12, g + i * 16, 12);
        return;
    case kFmtR16G16B16:
        for (size_t i = 0; i < n; ++i)
            std::memcpy(out + i * 6, g + i * 8, 6);
        return;
    default:
        std::memcpy(out, g, n * static_cast<size_t>(cpuBytes(format)));
        return;
    }
}

Tex *texOf(unsigned id)
{
    auto it = S.tex.find(id);
    return it == S.tex.end() ? nullptr : &it->second;
}

VkSampler samplerFor(const Tex &t)
{
    const std::vector<int> key{t.minF, t.magF, t.wrapS, t.wrapT, static_cast<int>(t.aniso * 100), static_cast<int>(t.lodBias * 100), t.img.levels > 1};
    auto it = S.samplers.find(key);
    if (it != S.samplers.end())
        return it->second;
    auto wrap = [](int w) {
        switch (w)
        {
        case kClampToEdge: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        case kMirroredRepeat: return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
        case kMirrorClampToEdge: return VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
        default: return VK_SAMPLER_ADDRESS_MODE_REPEAT;
        }
    };
    VkSamplerCreateInfo ci{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    ci.magFilter = t.magF == kLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    const bool minLinear = t.minF == kLinear || t.minF == kLinearMipNearest || t.minF == kLinearMipLinear;
    const bool mips = t.minF >= kNearestMipNearest && t.minF <= kLinearMipLinear;
    ci.minFilter = minLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    ci.mipmapMode = (t.minF == kNearestMipLinear || t.minF == kLinearMipLinear) ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    ci.addressModeU = wrap(t.wrapS);
    ci.addressModeV = wrap(t.wrapT);
    ci.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    ci.mipLodBias = t.lodBias;
    ci.anisotropyEnable = t.aniso > 1.0f ? VK_TRUE : VK_FALSE;
    ci.maxAnisotropy = std::min(t.aniso, vk::properties().limits.maxSamplerAnisotropy);
    ci.minLod = 0.0f;
    ci.maxLod = mips ? VK_LOD_CLAMP_NONE : 0.25f; // (OpenGL: no mip filter = level 0 only)
    VkSampler s = VK_NULL_HANDLE;
    f.vkCreateSampler(vk::device(), &ci, nullptr, &s);
    S.samplers[key] = s;
    return s;
}

// ---------------------------------------------------------------- frames and passes
void endPass()
{
    if (S.passOpen)
    {
        f.vkCmdEndRendering(vk::cmd());
        S.passOpen = false;
    }
}

bool ensureFrame()
{
    if (!S.on)
        return false;
    if (vk::inFrame())
        return S.frameOk;
    S.frameOk = vk::beginFrame();
    if (!S.frameOk)
        return false;
    S.windowLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    S.passFbo = ~0u;
    const int slot = vk::frameSlot();
    if (S.poolsFrame[slot] != vk::frameNumber())
    {
        for (VkDescriptorPool p : S.pools[slot])
            f.vkResetDescriptorPool(vk::device(), p, 0);
        S.poolAt[slot] = 0;
        S.poolsFrame[slot] = vk::frameNumber();
    }
    // the window's depth follows its size
    const VkExtent2D e = vk::windowExtent();
    if (S.windowDepth.width != e.width || S.windowDepth.height != e.height)
    {
        vk::freeImage(S.windowDepth);
        vk::makeImage(S.windowDepth, kDepthFormat, e.width, e.height, 1, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT);
    }
    return true;
}

void layoutWindow(VkImageLayout to) // the window picture's layout (its own tracking: swapchain images aren't ours)
{
    if (S.windowLayout == to)
        return;
    vk::Image tmp;
    tmp.image = vk::windowImage();
    tmp.format = vk::windowFormat();
    tmp.levels = 1;
    tmp.layout = S.windowLayout;
    vk::transition(vk::cmd(), tmp, to);
    S.windowLayout = to;
}

// the colour and depth pictures a framebuffer draws to
struct Target
{
    VkImage color = VK_NULL_HANDLE, depth = VK_NULL_HANDLE;
    VkImageView colorView = VK_NULL_HANDLE, depthView = VK_NULL_HANDLE;
    VkFormat colorFormat = VK_FORMAT_UNDEFINED;
    uint32_t w = 0, h = 0;
    Tex *colorTex = nullptr;
    vk::Image *depthImg = nullptr;
    bool window = false;
};
Target targetOf(unsigned fboId)
{
    Target t;
    if (fboId == 0)
    {
        t.window = true;
        t.color = vk::windowImage();
        t.colorView = vk::windowView();
        t.colorFormat = vk::windowFormat();
        t.w = vk::windowExtent().width;
        t.h = vk::windowExtent().height;
        if (S.windowDepth.image)
        {
            t.depth = S.windowDepth.image;
            t.depthView = S.windowDepth.view;
            t.depthImg = &S.windowDepth;
        }
        return t;
    }
    auto it = S.fbo.find(fboId);
    if (it == S.fbo.end())
        return t;
    if (Tex *c = texOf(it->second.color))
    {
        t.colorTex = c;
        t.color = c->img.image;
        t.colorView = c->img.view;
        t.colorFormat = c->img.format;
        t.w = c->img.width;
        t.h = c->img.height;
    }
    auto &depths = it->second.depthIsRb ? S.rb : S.tex;
    auto d = depths.find(it->second.depth);
    if (it->second.depth && d != depths.end())
    {
        t.depthImg = &d->second.img;
        t.depth = d->second.img.image;
        t.depthView = d->second.img.view;
        if (!t.color)
        {
            t.w = d->second.img.width;
            t.h = d->second.img.height;
        }
    }
    return t;
}

void beginPass()
{
    if (S.passOpen && S.passFbo == S.drawFbo)
        return;
    endPass();
    Target t = targetOf(S.drawFbo);
    if (!t.color && !t.depth)
        return;
    const VkCommandBuffer c = vk::cmd();
    if (t.window)
        layoutWindow(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    else if (t.colorTex)
    {
        vk::transition(c, t.colorTex->img, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        t.colorTex->usedFrame = vk::frameNumber();
    }
    if (t.depthImg)
        vk::transition(c, *t.depthImg, VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL);
    VkRenderingAttachmentInfo ca{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    ca.imageView = t.colorView;
    ca.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    ca.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    ca.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingAttachmentInfo da{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    da.imageView = t.depthView;
    da.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
    da.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    da.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo ri{VK_STRUCTURE_TYPE_RENDERING_INFO};
    ri.renderArea = {{0, 0}, {t.w, t.h}};
    ri.layerCount = 1;
    ri.colorAttachmentCount = t.color ? 1 : 0;
    ri.pColorAttachments = &ca;
    ri.pDepthAttachment = t.depth ? &da : nullptr;
    f.vkCmdBeginRendering(c, &ri);
    S.passOpen = true;
    S.passFbo = S.drawFbo;
    S.passColor = t.color;
    S.passDepth = t.depth;
}

// ---------------------------------------------------------------- pipelines
VkPipeline pipelineFor(Prog &p, VkPrimitiveTopology topo, const Target &t)
{
    PipeKey k{};
    k.serial = p.serial;
    k.topology = static_cast<uint8_t>(topo);
    k.blendOn = S.blend;
    k.colorMask = S.colorMask;
    k.depthTest = S.depthTest && t.depth;
    k.depthWrite = S.depthWrite && S.depthTest && t.depth; // (OpenGL: no depth test = no depth writes)
    k.cullOn = S.cull;
    k.flip = t.window;
    k.hasDepth = t.depth != VK_NULL_HANDLE;
    k.cullFace = S.cull ? S.cullFace : 0;
    k.depthFunc = k.depthTest ? S.depthFunc : 0;
    if (S.blend)
    {
        k.src = S.src, k.dst = S.dst, k.srcA = S.srcA, k.dstA = S.dstA, k.eq = S.eq, k.eqA = S.eqA;
    }
    k.color = t.color ? t.colorFormat : VK_FORMAT_UNDEFINED;
    auto it = S.pipes.find(k);
    if (it != S.pipes.end())
        return it->second;

    VkPipelineShaderStageCreateInfo st[2]{};
    st[0] = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
    st[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    st[0].module = p.vs;
    st[0].pName = "main";
    st[1] = st[0];
    st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    st[1].module = p.fs;
    // the arrays by raylib's slots: 0 position, 1 texcoord, 2 normal, 3 colour, 4 tangent, 5 texcoord2, 7 bone ids, 8 bone weights
    std::vector<VkVertexInputBindingDescription> binds;
    std::vector<VkVertexInputAttributeDescription> attrs;
    for (const auto &[name, loc] : p.p.inputs)
    {
        (void)name;
        const uint32_t b = static_cast<uint32_t>(binds.size());
        VkFormat fmt = VK_FORMAT_R32G32B32A32_SFLOAT;
        uint32_t stride = 0;
        // (the stride is set per draw, vkCmdBindVertexBuffers2: 0 for an input with no array, which reads a default)
        switch (loc)
        {
        case 0: fmt = VK_FORMAT_R32G32B32_SFLOAT; break;
        case 1: fmt = VK_FORMAT_R32G32_SFLOAT; break;
        case 2: fmt = VK_FORMAT_R32G32B32_SFLOAT; break;
        case 3: fmt = VK_FORMAT_R8G8B8A8_UNORM; break;
        case 4: fmt = VK_FORMAT_R32G32B32A32_SFLOAT; break; // tangents
        case 5: fmt = VK_FORMAT_R32G32_SFLOAT; break;       // texcoords2
        case 7: fmt = VK_FORMAT_R8G8B8A8_USCALED; break;    // bone ids (OpenGL: bytes as whole numbers)
        case 8: fmt = VK_FORMAT_R32G32B32A32_SFLOAT; break; // bone weights
        default: break;
        }
        binds.push_back({b, stride, VK_VERTEX_INPUT_RATE_VERTEX});
        attrs.push_back({static_cast<uint32_t>(loc), b, fmt, 0});
    }
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vi.vertexBindingDescriptionCount = static_cast<uint32_t>(binds.size());
    vi.pVertexBindingDescriptions = binds.data();
    vi.vertexAttributeDescriptionCount = static_cast<uint32_t>(attrs.size());
    vi.pVertexAttributeDescriptions = attrs.data();
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = topo;
    VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vp.viewportCount = 1;
    vp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = !S.cull ? VK_CULL_MODE_NONE
                  : S.cullFace == kFront ? VK_CULL_MODE_FRONT_BIT
                  : S.cullFace == kFrontAndBack ? VK_CULL_MODE_FRONT_AND_BACK
                                                : VK_CULL_MODE_BACK_BIT;
    // OpenGL's front = counter-clockwise in its y-up window. Offscreen pictures keep OpenGL's rows (shader turn +
    // turned viewport cancel out), which Vulkan counts as clockwise; the window is turned once, so counter-clockwise
    rs.frontFace = t.window ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE;
    rs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    ds.depthTestEnable = k.depthTest;
    ds.depthWriteEnable = k.depthWrite;
    ds.depthCompareOp = cmp(S.depthFunc);
    VkPipelineColorBlendAttachmentState cb{};
    cb.blendEnable = S.blend;
    cb.srcColorBlendFactor = bf(S.src);
    cb.dstColorBlendFactor = bf(S.dst);
    cb.colorBlendOp = bop(S.eq);
    cb.srcAlphaBlendFactor = bf(S.srcA);
    cb.dstAlphaBlendFactor = bf(S.dstA);
    cb.alphaBlendOp = bop(S.eqA);
    cb.colorWriteMask = S.colorMask;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    cbs.attachmentCount = t.color ? 1 : 0;
    cbs.pAttachments = &cb;
    const VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE};
    VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    dy.dynamicStateCount = static_cast<uint32_t>(sizeof dyn / sizeof dyn[0]);
    dy.pDynamicStates = dyn;
    VkPipelineRenderingCreateInfo rinfo{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rinfo.colorAttachmentCount = t.color ? 1 : 0;
    rinfo.pColorAttachmentFormats = &k.color;
    rinfo.depthAttachmentFormat = t.depth ? kDepthFormat : VK_FORMAT_UNDEFINED;
    VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    ci.pNext = &rinfo;
    ci.stageCount = 2;
    ci.pStages = st;
    ci.pVertexInputState = &vi;
    ci.pInputAssemblyState = &ia;
    ci.pViewportState = &vp;
    ci.pRasterizationState = &rs;
    ci.pMultisampleState = &ms;
    ci.pDepthStencilState = &ds;
    ci.pColorBlendState = &cbs;
    ci.pDynamicState = &dy;
    ci.layout = p.layout;
    VkPipeline pipe = VK_NULL_HANDLE;
    if (f.vkCreateGraphicsPipelines(vk::device(), vk::pipelineCache(), 1, &ci, nullptr, &pipe) != VK_SUCCESS)
        say("a pipeline couldn't be made (program %u)", p.serial);
    S.pipes[k] = pipe;
    return pipe;
}

VkDescriptorSet newSet(VkDescriptorSetLayout layout)
{
    const int slot = vk::frameSlot();
    auto &pools = S.pools[slot];
    for (;;)
    {
        if (S.poolAt[slot] >= pools.size())
        {
            const VkDescriptorPoolSize sizes[] = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 4096}, {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 4096}};
            VkDescriptorPoolCreateInfo ci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
            ci.maxSets = 4096;
            ci.poolSizeCount = 2;
            ci.pPoolSizes = sizes;
            VkDescriptorPool p = VK_NULL_HANDLE;
            if (f.vkCreateDescriptorPool(vk::device(), &ci, nullptr, &p) != VK_SUCCESS)
                return VK_NULL_HANDLE;
            pools.push_back(p);
        }
        VkDescriptorSetAllocateInfo ai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        ai.descriptorPool = pools[S.poolAt[slot]];
        ai.descriptorSetCount = 1;
        ai.pSetLayouts = &layout;
        VkDescriptorSet set = VK_NULL_HANDLE;
        if (f.vkAllocateDescriptorSets(vk::device(), &ai, &set) == VK_SUCCESS)
            return set;
        ++S.poolAt[slot]; // (this one is full: the next)
    }
}

// a texture the draw reads, ready to be read (may end the pass: layout changes can't happen inside one). A texture
// that is also the picture being drawn on is read from a copy made just before (as 6631 did for SDL_GPU)
struct Bound
{
    VkImageView view;
    VkSampler sampler;
};
std::unordered_map<unsigned, vk::Image> g_feedback; // per texture: its copy
Bound prepareTexture(unsigned id)
{
    Tex *t = texOf(id);
    if (!t || !t->img.image)
        t = texOf(1); // (the default white texture)
    if (!t)
        return {VK_NULL_HANDLE, VK_NULL_HANDLE};
    const VkCommandBuffer c = vk::cmd();
    t->usedFrame = vk::frameNumber();
    const Target cur = targetOf(S.drawFbo);
    if (cur.colorTex == t) // reads its own target
    {
        vk::Image &copy = g_feedback[id];
        if (copy.width != t->img.width || copy.height != t->img.height || copy.format != t->img.format)
        {
            vk::freeImage(copy);
            vk::makeImage(copy, t->img.format, t->img.width, t->img.height, 1, VK_IMAGE_USAGE_SAMPLED_BIT);
        }
        endPass();
        vk::transition(c, t->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        vk::transition(c, copy, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageCopy r{};
        r.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        r.dstSubresource = r.srcSubresource;
        r.extent = {t->img.width, t->img.height, 1};
        f.vkCmdCopyImage(c, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, copy.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        vk::transition(c, copy, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        static int told = 0;
        if (told++ < 3)
            say("a draw reads its own target: it reads a copy made just before");
        return {copy.view, samplerFor(*t)};
    }
    const VkImageLayout want = t->depth ? VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    if (t->img.layout != want)
    {
        endPass();
        vk::transition(c, t->img, want);
    }
    return {t->view ? t->view : t->img.view, samplerFor(*t)};
}

void setViewport(const Target &t)
{
    VkViewport v{};
    v.x = static_cast<float>(S.vpX);
    v.width = static_cast<float>(S.vpW);
    // the shaders turn y over (gl_Position.y = -y, see ps2x_glgpu_shader.cpp), so the window (top row first in Vulkan,
    // bottom row first in OpenGL) takes a plain viewport, and pictures drawn offscreen (same row order as OpenGL's)
    // take one turned back over
    if (t.window)
    {
        v.y = static_cast<float>(static_cast<int>(t.h) - S.vpY - S.vpH);
        v.height = static_cast<float>(S.vpH);
    }
    else
    {
        v.y = static_cast<float>(S.vpY + S.vpH);
        v.height = -static_cast<float>(S.vpH);
    }
    v.minDepth = 0.0f;
    v.maxDepth = 1.0f;
    f.vkCmdSetViewport(vk::cmd(), 0, 1, &v);
    const VkRect2D sc{{0, 0}, {t.w, t.h}};
    f.vkCmdSetScissor(vk::cmd(), 0, 1, &sc);
}

// one draw with the current program and state. arrays: positions/texcoords/normals/colors slices (any may be empty)
constexpr int kSlots = 9; // raylib's vertex input slots (0..8)
uint32_t strideOf(int loc)
{
    static const uint32_t s[kSlots] = {12, 8, 12, 4, 16, 8, 0, 4, 16};
    return loc >= 0 && loc < kSlots ? s[loc] : 0;
}
// where an input with no array reads its value from (OpenGL's attribute values as raylib leaves them: a mesh's missing
// normal (1,1,1) and colour white, tangent / texcoord2 / bone ids 0; anything else OpenGL's (0,0,0,1))
VkDeviceSize defaultOf(int loc)
{
    switch (loc)
    {
    case 2: return 16;
    case 3: return 32;
    case 4: case 5: case 7: return 48;
    default: return 0;
    }
}
// arrays: kSlots slices by input slot (a null buffer = none). units: texture units 1..unitCount. indexBuf: 16-bit
// indices (count of them), else count vertices from first
void drawNow(Prog &p, VkPrimitiveTopology topo, const vk::Slice *arrays, uint32_t first, uint32_t count, bool quads, unsigned tex0, const unsigned *units,
             int unitCount = 4, VkBuffer indexBuf = VK_NULL_HANDLE)
{
    // textures first (their layout changes end the pass)
    std::vector<Bound> vsTex(p.p.vs.samplers.size()), fsTex(p.p.fs.samplers.size());
    auto unitTex = [&](int unit) -> unsigned { return unit <= 0 ? tex0 : (unit <= unitCount && units ? units[unit - 1] : 0); };
    for (size_t i = 0; i < vsTex.size(); ++i)
        vsTex[i] = prepareTexture(unitTex(p.vsUnit[i]));
    for (size_t i = 0; i < fsTex.size(); ++i)
        fsTex[i] = prepareTexture(unitTex(p.fsUnit[i]));
    beginPass();
    if (!S.passOpen)
        return;
    const Target t = targetOf(S.drawFbo);
    VkPipeline pipe = pipelineFor(p, topo, t);
    if (!pipe)
        return;
    const VkCommandBuffer c = vk::cmd();
    f.vkCmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
    setViewport(t);
    // descriptor sets: 0 vertex textures, 1 vertex uniforms, 2 fragment textures, 3 fragment uniforms
    const VkDeviceSize uboAlign = vk::properties().limits.minUniformBufferOffsetAlignment;
    auto texSet = [&](int set, const std::vector<Bound> &b) {
        if (b.empty())
            return;
        VkDescriptorSet ds = newSet(p.sets[set]);
        std::vector<VkDescriptorImageInfo> ii(b.size());
        std::vector<VkWriteDescriptorSet> w(b.size());
        for (size_t i = 0; i < b.size(); ++i)
        {
            ii[i] = {b[i].sampler, b[i].view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
            w[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            w[i].dstSet = ds;
            w[i].dstBinding = static_cast<uint32_t>(i);
            w[i].descriptorCount = 1;
            w[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            w[i].pImageInfo = &ii[i];
        }
        f.vkUpdateDescriptorSets(vk::device(), static_cast<uint32_t>(w.size()), w.data(), 0, nullptr);
        f.vkCmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, p.layout, static_cast<uint32_t>(set), 1, &ds, 0, nullptr);
    };
    auto uboSet = [&](int set, const std::vector<uint8_t> &block, uint32_t count) {
        if (block.empty() || count == 0)
            return;
        const vk::Slice s = vk::stream(block.size(), uboAlign);
        std::memcpy(s.ptr, block.data(), block.size());
        VkDescriptorSet ds = newSet(p.sets[set]);
        VkDescriptorBufferInfo bi{s.buffer, s.offset, block.size()};
        VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        w.dstSet = ds;
        w.dstBinding = 0;
        w.descriptorCount = 1;
        w.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        w.pBufferInfo = &bi;
        f.vkUpdateDescriptorSets(vk::device(), 1, &w, 0, nullptr);
        f.vkCmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, p.layout, static_cast<uint32_t>(set), 1, &ds, 0, nullptr);
    };
    texSet(0, vsTex);
    uboSet(1, p.vsBlock, p.p.vs.uniformSize);
    texSet(2, fsTex);
    uboSet(3, p.fsBlock, p.p.fs.uniformSize);
    // vertex arrays, in the order the pipeline lists the program's inputs
    std::vector<VkBuffer> bufs;
    std::vector<VkDeviceSize> offs, strides;
    for (const auto &[name, loc] : p.p.inputs)
    {
        (void)name;
        if (loc >= 0 && loc < kSlots && arrays[loc].buffer)
        {
            bufs.push_back(arrays[loc].buffer);
            offs.push_back(arrays[loc].offset);
            strides.push_back(strideOf(loc));
        }
        else
        {
            bufs.push_back(S.zeros.buffer);
            offs.push_back(defaultOf(loc));
            strides.push_back(0);
        }
    }
    if (!bufs.empty())
        f.vkCmdBindVertexBuffers2(c, 0, static_cast<uint32_t>(bufs.size()), bufs.data(), offs.data(), nullptr, strides.data());
    if (indexBuf)
    {
        f.vkCmdBindIndexBuffer(c, indexBuf, 0, VK_INDEX_TYPE_UINT16);
        f.vkCmdDrawIndexed(c, count, 1, 0, 0, 0);
    }
    else if (quads)
    {
        f.vkCmdBindIndexBuffer(c, S.quadIndex.buffer, 0, VK_INDEX_TYPE_UINT32);
        f.vkCmdDrawIndexed(c, count / 4 * 6, 1, first / 4 * 6, 0, 0);
    }
    else
        f.vkCmdDraw(c, count, 1, first, 0);
}

void writeUniform(Prog &p, int location, int comps, int cols, const void *v, int count, ps2x::glgpu::UKind kind)
{
    if (location < 0)
        return;
    const int ei = location >> 8, elem = location & 0xFF;
    if (ei >= static_cast<int>(p.entries.size()))
        return;
    const UEntry &e = p.entries[ei];
    if (e.vsSampler >= 0 || e.fsSampler >= 0) // a texture uniform: its unit
    {
        const int unit = *static_cast<const int *>(v);
        if (e.vsSampler >= 0)
            p.vsUnit[e.vsSampler] = unit;
        if (e.fsSampler >= 0)
            p.fsUnit[e.fsSampler] = unit;
        return;
    }
    auto put = [&](std::vector<uint8_t> &blk, const ps2x::glgpu::UMember &m) {
        const auto *src = static_cast<const uint8_t *>(v);
        for (int i = 0; i < count; ++i)
        {
            const uint32_t el = static_cast<uint32_t>(elem + i);
            if (el >= m.arraySize)
                break;
            const uint32_t base = m.offset + el * m.arrayStride;
            for (int col = 0; col < cols; ++col)
            {
                const uint32_t at = base + (cols > 1 ? static_cast<uint32_t>(col) * m.matrixStride : 0);
                const size_t n = static_cast<size_t>(comps) * 4;
                if (at + n <= blk.size())
                {
                    if (kind == ps2x::glgpu::UKind::Bool || m.kind == ps2x::glgpu::UKind::Bool)
                        for (int k = 0; k < comps; ++k)
                        {
                            uint32_t b;
                            std::memcpy(&b, src + k * 4, 4);
                            b = b != 0;
                            std::memcpy(blk.data() + at + k * 4, &b, 4);
                        }
                    else
                        std::memcpy(blk.data() + at, src, n);
                }
                src += comps * 4;
            }
        }
    };
    if (e.vs >= 0)
        put(p.vsBlock, p.p.vs.members[static_cast<size_t>(e.vs)]);
    if (e.fs >= 0)
        put(p.fsBlock, p.p.fs.members[static_cast<size_t>(e.fs)]);
}

Prog *progOf(unsigned id)
{
    auto it = S.progs.find(id);
    return it == S.progs.end() ? nullptr : it->second.get();
}

void destroyProg(Prog &p)
{
    struct Dead
    {
        VkShaderModule vs, fs;
        VkDescriptorSetLayout sets[4];
        VkPipelineLayout layout;
        std::vector<VkPipeline> pipes;
    };
    auto *d = new Dead{p.vs, p.fs, {p.sets[0], p.sets[1], p.sets[2], p.sets[3]}, p.layout, {}};
    for (auto it = S.pipes.begin(); it != S.pipes.end();)
        if (it->first.serial == p.serial)
        {
            d->pipes.push_back(it->second);
            it = S.pipes.erase(it);
        }
        else
            ++it;
    vk::later(
        [](void *a) {
            auto *x = static_cast<Dead *>(a);
            for (VkPipeline q : x->pipes)
                f.vkDestroyPipeline(vk::device(), q, nullptr);
            f.vkDestroyPipelineLayout(vk::device(), x->layout, nullptr);
            for (VkDescriptorSetLayout l : x->sets)
                f.vkDestroyDescriptorSetLayout(vk::device(), l, nullptr);
            f.vkDestroyShaderModule(vk::device(), x->vs, nullptr);
            f.vkDestroyShaderModule(vk::device(), x->fs, nullptr);
            delete x;
        },
        d);
}

void destroyTex(Tex &t)
{
    if (t.view && t.view != t.img.view)
    {
        struct V
        {
            VkImageView v;
        };
        vk::later([](void *a) { f.vkDestroyImageView(vk::device(), static_cast<V *>(a)->v, nullptr), delete static_cast<V *>(a); }, new V{t.view});
    }
    vk::freeImage(t.img);
    t = Tex{};
}

bool flagOn(const char *name)
{
    const char *e = std::getenv(name);
    return e && *e == '1';
}
} // namespace

namespace ps2x::gfxvk
{
bool wanted()
{
    if (flagOn("PS2X_8501_OFF"))
        return false;
    if (flagOn("PS2X_8501_NATIVE"))
        return true;
    // sho_pc.ini vulkan_native=1 (read by the game at start: ps2_runtime.cpp sets PS2X_8501_NATIVE from it)
    return false;
}

bool start(SDL_Window *window, bool vsync)
{
    S = State{};
    S.window = window;
    S.vsync = vsync;
    vk::Options o;
    o.vsync = vsync;
    o.validation = flagOn("PS2X_8501_VALIDATE");
    if (const char *base = SDL_GetPrefPath(nullptr, nullptr)) // (unused when the game gives a folder)
        SDL_free(const_cast<char *>(base));
    if (const char *dir = std::getenv("PS2X_8501_CACHE_DIR"))
        o.pipelineCacheFile = std::string(dir) + "/vk_pipelines_8501.bin";
    if (const char *v = std::getenv("PS2X_8501_GPU")) // "vvvv:dddd:n" (the GPU line's choice, set by the game)
    {
        unsigned ven = 0, dev = 0;
        int idx = 0;
        if (std::sscanf(v, "%x:%x:%d", &ven, &dev, &idx) >= 2)
            o.vendor = ven, o.device = dev, o.index = idx;
    }
    if (!vk::start(window, o))
        return false;
    S.on = true;
    // the quads' index list and an array of zeros
    std::vector<uint32_t> idx(8192 * 6);
    for (uint32_t q = 0; q < 8192; ++q)
    {
        const uint32_t v[6] = {4 * q, 4 * q + 1, 4 * q + 2, 4 * q, 4 * q + 2, 4 * q + 3};
        std::memcpy(&idx[q * 6], v, sizeof v);
    }
    vk::makeBuffer(S.quadIndex, idx.size() * 4, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, true);
    std::memcpy(S.quadIndex.mem.mapped, idx.data(), idx.size() * 4);
    vk::makeBuffer(S.zeros, 64, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, true);
    { // (defaultOf: 0 = (0,0,0,1) floats, 16 = (1,1,1,1) floats, 32 = white bytes, 48 = zeros)
        const float d[8] = {0, 0, 0, 1, 1, 1, 1, 1};
        std::memset(S.zeros.mem.mapped, 0, 64);
        std::memcpy(S.zeros.mem.mapped, d, sizeof d);
        std::memset(static_cast<uint8_t *>(S.zeros.mem.mapped) + 32, 0xFF, 4);
    }
    S.vpW = static_cast<int>(vk::windowExtent().width);
    S.vpH = static_cast<int>(vk::windowExtent().height);
    say("the drawing layer draws with Vulkan itself (no OpenGL, no SDL_GPU)");
    return true;
}

bool on() { return S.on; }

void stop()
{
    if (!S.on)
        return;
    f.vkDeviceWaitIdle(vk::device());
    for (auto &[id, p] : S.progs)
        destroyProg(*p);
    for (auto &[id, t] : S.tex)
        destroyTex(t);
    for (auto &[id, t] : S.rb)
        destroyTex(t);
    for (auto &[id, kb] : S.bufs)
        vk::freeBuffer(kb.b);
    for (auto &[id, img] : g_feedback)
        vk::freeImage(img);
    g_feedback.clear();
    vk::freeImage(S.windowDepth);
    vk::freeBuffer(S.quadIndex);
    vk::freeBuffer(S.zeros);
    for (auto &[k, s] : S.samplers)
        f.vkDestroySampler(vk::device(), s, nullptr);
    for (auto &pools : S.pools)
        for (VkDescriptorPool p : pools)
            f.vkDestroyDescriptorPool(vk::device(), p, nullptr);
    S.progs.clear();
    vk::stop();
    S = State{};
}

void setVsync(bool on) { vk::setVsync(on); }
void windowResized(int, int) { vk::windowResized(); }

void present()
{
    if (!S.on)
        return;
    if (!vk::inFrame())
        ensureFrame(); // (a frame with nothing drawn still goes to the window)
    if (!vk::inFrame())
        return;
    endPass();
    layoutWindow(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    vk::endFrame();
    S.frameOk = false;
}

// ---- shaders
unsigned compile(const char *code, bool vertex)
{
    const unsigned id = S.nextShader++;
    S.shaders[id] = ShaderObj{code ? code : "", vertex};
    return id;
}
void deleteShader(unsigned id) { S.shaders.erase(id); }

unsigned link(unsigned vsId, unsigned fsId)
{
    auto vs = S.shaders.find(vsId), fs = S.shaders.find(fsId);
    if (vs == S.shaders.end() || fs == S.shaders.end())
        return 0;
    auto p = std::make_unique<Prog>();
    const std::vector<std::pair<std::string, int>> attribs = {{"vertexPosition", 0}, {"vertexTexCoord", 1}, {"vertexNormal", 2}, {"vertexColor", 3},
                                                             {"vertexTangent", 4}, {"vertexTexCoord2", 5}, {"vertexBoneIds", 7}, {"vertexBoneWeights", 8}};
    std::string log;
    if (!ps2x::glgpu::compileProgram(vs->second.code, fs->second.code, attribs, p->p, log))
    {
        say("a shader didn't build: %s", log.c_str());
        return 0;
    }
    auto module = [](const std::vector<uint32_t> &spv) {
        VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        ci.codeSize = spv.size() * 4;
        ci.pCode = spv.data();
        VkShaderModule m = VK_NULL_HANDLE;
        f.vkCreateShaderModule(vk::device(), &ci, nullptr, &m);
        return m;
    };
    p->vs = module(p->p.vs.spirv);
    p->fs = module(p->p.fs.spirv);
    auto setLayout = [](uint32_t n, VkDescriptorType type, VkShaderStageFlags stage) {
        std::vector<VkDescriptorSetLayoutBinding> b(n);
        for (uint32_t i = 0; i < n; ++i)
            b[i] = {i, type, 1, stage, nullptr};
        VkDescriptorSetLayoutCreateInfo ci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        ci.bindingCount = n;
        ci.pBindings = b.data();
        VkDescriptorSetLayout l = VK_NULL_HANDLE;
        f.vkCreateDescriptorSetLayout(vk::device(), &ci, nullptr, &l);
        return l;
    };
    p->sets[0] = setLayout(static_cast<uint32_t>(p->p.vs.samplers.size()), VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_VERTEX_BIT);
    p->sets[1] = setLayout(p->p.vs.uniformSize ? 1u : 0u, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_VERTEX_BIT);
    p->sets[2] = setLayout(static_cast<uint32_t>(p->p.fs.samplers.size()), VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT);
    p->sets[3] = setLayout(p->p.fs.uniformSize ? 1u : 0u, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_FRAGMENT_BIT);
    if (!p->p.vs.blocks.empty() || !p->p.fs.blocks.empty())
        sayOnce("a drawing-layer shader has its own uniform blocks: not done on Vulkan yet");
    VkPipelineLayoutCreateInfo pl{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    pl.setLayoutCount = 4;
    pl.pSetLayouts = p->sets;
    f.vkCreatePipelineLayout(vk::device(), &pl, nullptr, &p->layout);
    p->vsBlock.assign(p->p.vs.uniformSize, 0);
    p->fsBlock.assign(p->p.fs.uniformSize, 0);
    auto entry = [&](const std::string &name) -> UEntry & {
        for (UEntry &e : p->entries)
            if (e.name == name)
                return e;
        p->entries.push_back(UEntry{name});
        return p->entries.back();
    };
    for (size_t i = 0; i < p->p.vs.members.size(); ++i)
    {
        UEntry &e = entry(p->p.vs.members[i].name);
        e.vs = static_cast<int>(i);
        e.arraySize = p->p.vs.members[i].arraySize;
    }
    for (size_t i = 0; i < p->p.fs.members.size(); ++i)
    {
        UEntry &e = entry(p->p.fs.members[i].name);
        e.fs = static_cast<int>(i);
        e.arraySize = p->p.fs.members[i].arraySize;
    }
    for (const auto &[name, slot] : p->p.vs.samplers)
        entry(name).vsSampler = static_cast<int>(slot);
    for (const auto &[name, slot] : p->p.fs.samplers)
        entry(name).fsSampler = static_cast<int>(slot);
    p->vsUnit.assign(p->p.vs.samplers.size(), 0);
    p->fsUnit.assign(p->p.fs.samplers.size(), 0);
    p->serial = ++S.progSerial;
    const unsigned id = S.nextShader++; // (programs share the shaders' numbering, as in OpenGL)
    S.progs[id] = std::move(p);
    return id;
}

void deleteProgram(unsigned id)
{
    auto it = S.progs.find(id);
    if (it == S.progs.end())
        return;
    destroyProg(*it->second);
    S.progs.erase(it);
}

int attribLocation(unsigned program, const char *name)
{
    Prog *p = progOf(program);
    if (!p || !name)
        return -1;
    for (const auto &[n, loc] : p->p.inputs)
        if (n == name)
            return loc;
    return -1;
}

int uniformLocation(unsigned program, const char *name)
{
    Prog *p = progOf(program);
    if (!p || !name)
        return -1;
    std::string n = name;
    int elem = 0;
    const size_t br = n.find('[');
    if (br != std::string::npos)
    {
        elem = std::atoi(n.c_str() + br + 1);
        n.resize(br);
    }
    for (size_t i = 0; i < p->entries.size(); ++i)
        if (p->entries[i].name == n && elem < static_cast<int>(p->entries[i].arraySize) && elem < 256)
            return static_cast<int>(i << 8 | static_cast<size_t>(elem));
    return -1;
}

void useProgram(unsigned program) { S.program = program; }

void uniform(int location, int rlType, int count, const void *value)
{
    Prog *p = progOf(S.program);
    if (!p)
        return;
    using ps2x::glgpu::UKind;
    switch (rlType)
    {
    case kUniFloat: writeUniform(*p, location, 1, 1, value, count, UKind::Float); break;
    case kUniVec2: writeUniform(*p, location, 2, 1, value, count, UKind::Float); break;
    case kUniVec3: writeUniform(*p, location, 3, 1, value, count, UKind::Float); break;
    case kUniVec4: writeUniform(*p, location, 4, 1, value, count, UKind::Float); break;
    case kUniInt: case kUniSampler: writeUniform(*p, location, 1, 1, value, count, UKind::Int); break;
    case kUniIvec2: writeUniform(*p, location, 2, 1, value, count, UKind::Int); break;
    case kUniIvec3: writeUniform(*p, location, 3, 1, value, count, UKind::Int); break;
    case kUniIvec4: writeUniform(*p, location, 4, 1, value, count, UKind::Int); break;
    case kUniUint: writeUniform(*p, location, 1, 1, value, count, UKind::UInt); break;
    case kUniUvec2: writeUniform(*p, location, 2, 1, value, count, UKind::UInt); break;
    case kUniUvec3: writeUniform(*p, location, 3, 1, value, count, UKind::UInt); break;
    case kUniUvec4: writeUniform(*p, location, 4, 1, value, count, UKind::UInt); break;
    default: break;
    }
}

void uniformMatrix(int location, const float *m16, int count)
{
    if (Prog *p = progOf(S.program))
        writeUniform(*p, location, 4, 4, m16, count, ps2x::glgpu::UKind::Float);
}

// ---- textures
unsigned loadTexture(const void *data, int width, int height, int format, int mipmaps)
{
    if (!S.on || width <= 0 || height <= 0 || format >= 14)
        return 0;
    const FmtInfo fi = fmtInfo(format);
    Tex t;
    t.format = format;
    t.w = width;
    t.h = height;
    VkImageUsageFlags use = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if (fi.vk == VK_FORMAT_R8G8B8A8_UNORM || fi.vk == VK_FORMAT_R16G16B16A16_SFLOAT || fi.vk == VK_FORMAT_R32G32B32A32_SFLOAT)
        use |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (!vk::makeImage(t.img, fi.vk, static_cast<uint32_t>(width), static_cast<uint32_t>(height), static_cast<uint32_t>(std::max(mipmaps, 1)), use))
        return 0;
    if (fi.swizzle.r != VK_COMPONENT_SWIZZLE_IDENTITY)
    {
        VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vi.image = t.img.image;
        vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vi.format = fi.vk;
        vi.components = fi.swizzle;
        vi.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, t.img.levels, 0, 1};
        f.vkCreateImageView(vk::device(), &vi, nullptr, &t.view);
    }
    if (mipmaps > 1)
    {
        t.magF = kLinear;
        t.minF = kLinearMipLinear;
    }
    const unsigned id = S.nextTex++;
    Tex &kept = S.tex[id] = t;
    // the pixels (each level after the one before, as raylib packs them); none: cleared to transparent black
    const auto *src = static_cast<const uint8_t *>(data);
    int w = width, h = height;
    if (!src) // (a render target: nothing to put in; drawn on before it is read)
        return id;
    for (int level = 0; level < std::max(mipmaps, 1); ++level)
    {
        // (inside a frame too: uploads run before the frame's drawing, and nothing has drawn with this one yet)
        const std::vector<uint8_t> px = toGpu(format, w, h, src);
        vk::uploadImage(kept.img, static_cast<uint32_t>(level), 0, 0, static_cast<uint32_t>(w), static_cast<uint32_t>(h), px.data(), px.size());
        src += static_cast<size_t>(w) * h * static_cast<size_t>(cpuBytes(format));
        w = std::max(1, w / 2);
        h = std::max(1, h / 2);
    }
    return id;
}

unsigned loadDepth(int width, int height, bool renderbuffer)
{
    if (!S.on)
        return 0;
    Tex t;
    t.depth = true;
    t.w = width;
    t.h = height;
    t.minF = t.magF = kNearest;
    t.wrapS = t.wrapT = kClampToEdge;
    if (!vk::makeImage(t.img, kDepthFormat, static_cast<uint32_t>(width), static_cast<uint32_t>(height), 1,
                       VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | (renderbuffer ? 0 : VK_IMAGE_USAGE_SAMPLED_BIT)))
        return 0;
    if (renderbuffer)
    {
        const unsigned id = S.nextRb++;
        S.rb[id] = t;
        return id;
    }
    const unsigned id = S.nextTex++;
    S.tex[id] = t;
    return id;
}

void deleteTexture(unsigned id)
{
    auto it = S.tex.find(id);
    if (it == S.tex.end())
        return;
    destroyTex(it->second);
    S.tex.erase(it);
    auto fb = g_feedback.find(id);
    if (fb != g_feedback.end())
    {
        vk::freeImage(fb->second);
        g_feedback.erase(fb);
    }
}

void textureParameter(unsigned id, int param, int value)
{
    Tex *t = texOf(id);
    if (!t)
        return;
    switch (param)
    {
    case kWrapS: t->wrapS = value; break;
    case kWrapT: t->wrapT = value; break;
    case kMagFilter: t->magF = value; break;
    case kMinFilter: t->minF = value; break;
    case kAnisotropic: t->aniso = static_cast<float>(value); break;
    case kMipBias: t->lodBias = static_cast<float>(value) / 100.0f; break;
    default: break;
    }
}

void updateTexture(unsigned id, int width, int height, int format, const void *pixels)
{
    Tex *t = texOf(id);
    if (!t || !pixels || width <= 0 || height <= 0)
        return;
    const std::vector<uint8_t> px = toGpu(format, width, height, pixels);
    if (vk::inFrame() && t->usedFrame == vk::frameNumber())
    {
        // already read or drawn this frame: the copy goes in the frame's own command buffer, in order
        endPass();
        const vk::Slice s = vk::stream(px.size(), 16);
        std::memcpy(s.ptr, px.data(), px.size());
        vk::transition(vk::cmd(), t->img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkBufferImageCopy r{};
        r.bufferOffset = s.offset;
        r.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        r.imageExtent = {static_cast<uint32_t>(width), static_cast<uint32_t>(height), 1};
        f.vkCmdCopyBufferToImage(vk::cmd(), s.buffer, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        vk::transition(vk::cmd(), t->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        return;
    }
    vk::uploadImage(t->img, 0, 0, 0, static_cast<uint32_t>(width), static_cast<uint32_t>(height), px.data(), px.size());
}

void generateMipmaps(unsigned id)
{
    Tex *t = texOf(id);
    if (!t || !ensureFrame())
        return;
    // (images are made with one level unless asked; the game asks for mipmaps on finished pictures only)
    if (t->img.levels < 2)
    {
        const uint32_t levels = 1 + static_cast<uint32_t>(std::floor(std::log2(std::max(t->w, t->h))));
        vk::Image bigger;
        if (!vk::makeImage(bigger, t->img.format, t->img.width, t->img.height, levels,
                           VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT))
            return;
        endPass();
        const VkCommandBuffer c = vk::cmd();
        vk::transition(c, t->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        vk::transition(c, bigger, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageCopy r{};
        r.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        r.dstSubresource = r.srcSubresource;
        r.extent = {t->img.width, t->img.height, 1};
        f.vkCmdCopyImage(c, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, bigger.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        const VkImageView swz = t->view;
        t->view = VK_NULL_HANDLE;
        Tex old = *t;
        old.view = swz;
        destroyTex(old);
        t->img = bigger;
        if (swz) // (grey formats: their view again, with every level)
        {
            VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
            vi.image = t->img.image;
            vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
            vi.format = t->img.format;
            vi.components = fmtInfo(t->format).swizzle;
            vi.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, levels, 0, 1};
            f.vkCreateImageView(vk::device(), &vi, nullptr, &t->view);
        }
    }
    endPass();
    const VkCommandBuffer c = vk::cmd();
    vk::transition(c, t->img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    int w = t->w, h = t->h;
    for (uint32_t level = 1; level < t->img.levels; ++level)
    {
        VkImageMemoryBarrier2 b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
        b.srcStageMask = b.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        b.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
        b.dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;
        b.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
        b.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.image = t->img.image;
        b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, level - 1, 1, 0, 1};
        VkDependencyInfo d{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        d.imageMemoryBarrierCount = 1;
        d.pImageMemoryBarriers = &b;
        f.vkCmdPipelineBarrier2(c, &d);
        const int nw = std::max(1, w / 2), nh = std::max(1, h / 2);
        VkImageBlit bl{};
        bl.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level - 1, 0, 1};
        bl.srcOffsets[1] = {w, h, 1};
        bl.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level, 0, 1};
        bl.dstOffsets[1] = {nw, nh, 1};
        f.vkCmdBlitImage(c, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &bl, VK_FILTER_LINEAR);
        w = nw;
        h = nh;
    }
    // (every level but the last is TRANSFER_SRC now; one barrier puts them all back together)
    VkImageMemoryBarrier2 b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    b.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
    b.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_TRANSFER_READ_BIT;
    b.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    b.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    b.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    b.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = t->img.image;
    b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, t->img.levels - 1, 0, 1};
    VkDependencyInfo d{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    d.imageMemoryBarrierCount = 1;
    d.pImageMemoryBarriers = &b;
    f.vkCmdPipelineBarrier2(c, &d);
    t->img.layout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    vk::transition(c, t->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    t->usedFrame = vk::frameNumber();
}

// copies an image (level 0) into memory we can read, and waits for it
static std::vector<uint8_t> readBack(VkImage image, vk::Image *tracked, VkImageLayout *windowLayoutOrNull, uint32_t w, uint32_t h, int bytesPerPixel)
{
    std::vector<uint8_t> out;
    if (!ensureFrame())
        return out;
    vk::Buffer buf;
    const VkDeviceSize size = static_cast<VkDeviceSize>(w) * h * static_cast<VkDeviceSize>(bytesPerPixel);
    if (!vk::makeBuffer(buf, size, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true))
        return out;
    endPass();
    const VkCommandBuffer c = vk::cmd();
    if (tracked)
        vk::transition(c, *tracked, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    else if (windowLayoutOrNull)
        layoutWindow(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    VkBufferImageCopy r{};
    r.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    r.imageExtent = {w, h, 1};
    f.vkCmdCopyImageToBuffer(c, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buf.buffer, 1, &r);
    vk::flushFrame();
    out.assign(static_cast<uint8_t *>(buf.mem.mapped), static_cast<uint8_t *>(buf.mem.mapped) + size);
    vk::freeBuffer(buf);
    return out;
}

void *readTexture(unsigned id, int width, int height, int format)
{
    Tex *t = texOf(id);
    if (!t || t->depth)
        return nullptr;
    const FmtInfo fi = fmtInfo(format);
    const uint32_t w = std::min<uint32_t>(static_cast<uint32_t>(width), t->img.width), h = std::min<uint32_t>(static_cast<uint32_t>(height), t->img.height);
    const std::vector<uint8_t> g = readBack(t->img.image, &t->img, nullptr, w, h, fi.gpuBytes);
    if (g.empty())
        return nullptr;
    void *out = std::malloc(static_cast<size_t>(w) * h * static_cast<size_t>(cpuBytes(format)));
    fromGpu(format, static_cast<int>(w), static_cast<int>(h), g.data(), static_cast<uint8_t *>(out));
    return out;
}

unsigned char *readScreen(int width, int height)
{
    const VkExtent2D e = vk::windowExtent();
    const uint32_t w = std::min<uint32_t>(static_cast<uint32_t>(width), e.width), h = std::min<uint32_t>(static_cast<uint32_t>(height), e.height);
    VkImageLayout dummy{};
    std::vector<uint8_t> g = readBack(vk::windowImage(), nullptr, &dummy, w, h, 4);
    auto *out = static_cast<unsigned char *>(std::calloc(static_cast<size_t>(width) * height * 4, 1));
    if (g.empty())
        return out;
    const bool bgra = vk::windowFormat() == VK_FORMAT_B8G8R8A8_UNORM || vk::windowFormat() == VK_FORMAT_B8G8R8A8_SRGB;
    // (the window picture is top row first; glReadPixels gives the bottom row first)
    for (uint32_t y = 0; y < h; ++y)
    {
        const uint8_t *src = &g[static_cast<size_t>(h - 1 - y) * w * 4];
        uint8_t *dst = out + static_cast<size_t>(y) * static_cast<size_t>(width) * 4;
        for (uint32_t x = 0; x < w; ++x)
        {
            dst[x * 4 + 0] = src[x * 4 + (bgra ? 2 : 0)];
            dst[x * 4 + 1] = src[x * 4 + 1];
            dst[x * 4 + 2] = src[x * 4 + (bgra ? 0 : 2)];
            dst[x * 4 + 3] = src[x * 4 + 3];
        }
    }
    return out;
}

// ---- framebuffers
unsigned loadFramebuffer()
{
    const unsigned id = S.nextFbo++;
    S.fbo[id] = Fbo{};
    return id;
}
void attach(unsigned fboId, unsigned id, int attachType, int texType)
{
    auto it = S.fbo.find(fboId);
    if (it == S.fbo.end())
        return;
    if (attachType >= kAttachColor0 && attachType <= kAttachColor7)
    {
        if (attachType == kAttachColor0)
            it->second.color = id;
        else
            sayOnce("a render target with more than one colour picture: only the first is drawn");
    }
    else if (attachType == kAttachDepth)
    {
        it->second.depth = id;
        it->second.depthIsRb = texType == kAttachRenderbuffer;
    }
    if (S.passOpen && S.passFbo == fboId)
        endPass();
}
bool framebufferComplete(unsigned fboId)
{
    auto it = S.fbo.find(fboId);
    return it != S.fbo.end() && (it->second.color || it->second.depth);
}
void unloadFramebuffer(unsigned fboId)
{
    auto it = S.fbo.find(fboId);
    if (it == S.fbo.end())
        return;
    if (S.passOpen && S.passFbo == fboId)
        endPass();
    if (it->second.depth)
    {
        auto &m = it->second.depthIsRb ? S.rb : S.tex;
        auto d = m.find(it->second.depth);
        if (d != m.end())
        {
            destroyTex(d->second);
            m.erase(d);
        }
    }
    S.fbo.erase(it);
    if (S.drawFbo == fboId)
        S.drawFbo = 0;
    if (S.readFbo == fboId)
        S.readFbo = 0;
}
void bindFramebuffer(int glTarget, unsigned fboId)
{
    if (glTarget == kFramebuffer || glTarget == kDrawFramebuffer)
        S.drawFbo = fboId;
    if (glTarget == kFramebuffer || glTarget == kReadFramebuffer)
        S.readFbo = fboId;
}
unsigned boundFramebuffer() { return S.drawFbo; }

void blit(int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, int glMask)
{
    if (!ensureFrame())
        return;
    Target src = targetOf(S.readFbo), dst = targetOf(S.drawFbo);
    endPass();
    const VkCommandBuffer c = vk::cmd();
    auto flipY = [](const Target &t, int &y0, int &y1) {
        if (t.window)
        {
            y0 = static_cast<int>(t.h) - y0;
            y1 = static_cast<int>(t.h) - y1;
        }
    };
    flipY(src, sy0, sy1);
    flipY(dst, dy0, dy1);
    if ((glMask & kColorBit) && src.color && dst.color)
    {
        if (src.window && dst.window)
            return; // (window to itself: nothing the game does)
        if (src.window)
            layoutWindow(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        else
            vk::transition(c, src.colorTex->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        if (dst.window)
            layoutWindow(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        else
            vk::transition(c, dst.colorTex->img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageBlit b{};
        b.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        b.srcOffsets[0] = {sx0, sy0, 0};
        b.srcOffsets[1] = {sx1, sy1, 1};
        b.dstSubresource = b.srcSubresource;
        b.dstOffsets[0] = {dx0, dy0, 0};
        b.dstOffsets[1] = {dx1, dy1, 1};
        f.vkCmdBlitImage(c, src.color, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst.color, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b, VK_FILTER_NEAREST);
        if (dst.colorTex)
            dst.colorTex->usedFrame = vk::frameNumber();
        if (src.colorTex)
            src.colorTex->usedFrame = vk::frameNumber();
    }
    if ((glMask & kDepthBit) && src.depthImg && dst.depthImg)
    {
        vk::transition(c, *src.depthImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        vk::transition(c, *dst.depthImg, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkImageBlit b{};
        b.srcSubresource = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 0, 1};
        b.srcOffsets[0] = {sx0, sy0, 0};
        b.srcOffsets[1] = {sx1, sy1, 1};
        b.dstSubresource = b.srcSubresource;
        b.dstOffsets[0] = {dx0, dy0, 0};
        b.dstOffsets[1] = {dx1, dy1, 1};
        f.vkCmdBlitImage(c, src.depth, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst.depth, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b, VK_FILTER_NEAREST);
    }
}

// ---- state
void viewport(int x, int y, int w, int h) { S.vpX = x, S.vpY = y, S.vpW = w, S.vpH = h; }
void blend(bool on) { S.blend = on; }
void depthTest(bool on) { S.depthTest = on; }
void depthMask(bool on) { S.depthWrite = on; }
void depthFunc(int glFunc) { S.depthFunc = glFunc; }
void cull(bool on) { S.cull = on; }
void cullFace(int glFace) { S.cullFace = glFace; }
void colorMask(bool r, bool g, bool b, bool a) { S.colorMask = static_cast<uint8_t>((r ? 1 : 0) | (g ? 2 : 0) | (b ? 4 : 0) | (a ? 8 : 0)); }
void blendFunc(int src, int dst) { S.src = S.srcA = src, S.dst = S.dstA = dst; }
void blendFuncSeparate(int srcRgb, int dstRgb, int srcA, int dstA) { S.src = srcRgb, S.dst = dstRgb, S.srcA = srcA, S.dstA = dstA; }
void blendEquation(int eq) { S.eq = S.eqA = eq; }
void blendEquationSeparate(int eqRgb, int eqA) { S.eq = eqRgb, S.eqA = eqA; }
void clearColor(float r, float g, float b, float a) { S.clear[0] = r, S.clear[1] = g, S.clear[2] = b, S.clear[3] = a; }

void clear(bool color, bool depth)
{
    if (!ensureFrame())
        return;
    beginPass();
    if (!S.passOpen)
        return;
    const Target t = targetOf(S.drawFbo);
    VkClearAttachment a[2]{};
    uint32_t n = 0;
    if (color && t.color && S.colorMask)
    {
        a[n].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        a[n].colorAttachment = 0;
        for (int i = 0; i < 4; ++i)
            a[n].clearValue.color.float32[i] = std::clamp(S.clear[i], 0.0f, 1.0f);
        ++n;
        if (S.colorMask != 0xF)
            sayOnce("a clear with some colours masked: cleared whole on Vulkan");
    }
    if (depth && t.depth && S.depthWrite)
    {
        a[n].aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        a[n].clearValue.depthStencil = {1.0f, 0};
        ++n;
    }
    if (!n)
        return;
    VkClearRect r{};
    r.rect = {{0, 0}, {t.w, t.h}};
    r.layerCount = 1;
    f.vkCmdClearAttachments(vk::cmd(), n, a, 1, &r);
}

// ---- the batch
void drawBatch(const BatchView &b)
{
    if (b.vertexCount <= 0 || !ensureFrame())
        return;
    Prog *p = progOf(b.program);
    if (!p)
        return;
    // the matrices into the program's uniforms (as drawBatch does on OpenGL)
    const unsigned keep = S.program;
    S.program = b.program;
    const int *l = b.locs;
    if (l)
    {
        uniformMatrix(l[kLocMvp], b.mvp);
        if (l[kLocProjection] != -1)
            uniformMatrix(l[kLocProjection], b.projection);
        if (l[kLocView] != -1)
            uniformMatrix(l[kLocView], b.view);
        if (l[kLocModel] != -1)
            uniformMatrix(l[kLocModel], b.model);
        if (l[kLocNormal] != -1)
            uniformMatrix(l[kLocNormal], b.normal);
        const float white[4] = {1, 1, 1, 1};
        uniform(l[kLocColorDiffuse], kUniVec4, 1, white);
        const int zero = 0;
        uniform(l[kLocMapDiffuse], kUniInt, 1, &zero);
    }
    S.program = keep;
    // this batch's vertices into the frame's stream (one copy per array)
    const size_t n = static_cast<size_t>(b.vertexCount);
    vk::Slice arrays[kSlots];
    auto put = [&](int i, const void *src, size_t bytes) {
        if (!src)
            return;
        arrays[i] = vk::stream(bytes, 16);
        if (arrays[i].ptr)
            std::memcpy(arrays[i].ptr, src, bytes);
    };
    put(0, b.positions, n * 12);
    put(1, b.texcoords, n * 8);
    put(2, b.normals, n * 12);
    put(3, b.colors, n * 4);
    for (int i = 0, offset = 0; i < b.drawCount; ++i)
    {
        const BatchDraw &d = b.draws[i];
        if (d.vertexCount > 0)
        {
            const bool quads = d.mode != kRlLines && d.mode != kRlTriangles;
            const VkPrimitiveTopology topo = d.mode == kRlLines ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
            drawNow(*p, topo, arrays, static_cast<uint32_t>(offset), static_cast<uint32_t>(d.vertexCount), quads, d.textureId, b.units);
        }
        offset += d.vertexCount + d.vertexAlignment;
    }
}

// ---- kept buffers (meshes)
unsigned loadBuffer(const void *data, size_t bytes)
{
    if (!S.on || bytes == 0)
        return 0;
    State::KeptBuffer kb;
    if (!vk::makeBuffer(kb.b, (bytes + 3) & ~static_cast<size_t>(3), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, false))
        return 0;
    if (data)
        vk::uploadBuffer(kb.b, 0, data, bytes); // (new: nothing has drawn from it, so before the frame's drawing)
    const unsigned id = S.nextBuf++;
    S.bufs[id] = kb;
    return id;
}
void updateBuffer(unsigned id, const void *data, size_t bytes, size_t offset)
{
    auto it = S.bufs.find(id);
    if (it == S.bufs.end() || !data || bytes == 0)
        return;
    if (vk::inFrame() && it->second.usedFrame == vk::frameNumber())
    {
        // already drawn from this frame (a posed model drawn again with new positions): in order, in the frame
        endPass();
        vk::uploadBuffer(it->second.b, offset, data, bytes, vk::cmd());
        return;
    }
    vk::uploadBuffer(it->second.b, offset, data, bytes);
}
void deleteBuffer(unsigned id)
{
    auto it = S.bufs.find(id);
    if (it == S.bufs.end())
        return;
    vk::freeBuffer(it->second.b);
    S.bufs.erase(it);
}
void drawMesh(const unsigned *vbo, int vertexCount, unsigned index, int indexCount, const unsigned *maps, int mapCount)
{
    if (!ensureFrame())
        return;
    Prog *p = progOf(S.program);
    if (!p)
        return;
    vk::Slice arrays[kSlots];
    for (int i = 0; i < kSlots; ++i)
    {
        auto it = vbo && vbo[i] ? S.bufs.find(vbo[i]) : S.bufs.end();
        if (it == S.bufs.end())
            continue;
        arrays[i].buffer = it->second.b.buffer;
        it->second.usedFrame = vk::frameNumber();
    }
    VkBuffer ib = VK_NULL_HANDLE;
    if (index)
    {
        auto it = S.bufs.find(index);
        if (it == S.bufs.end())
            return;
        ib = it->second.b.buffer;
        it->second.usedFrame = vk::frameNumber();
    }
    const uint32_t count = static_cast<uint32_t>(ib ? indexCount : vertexCount);
    if (count == 0 || !arrays[0].buffer)
        return;
    const unsigned tex0 = mapCount > 0 && maps ? maps[0] : 0;
    drawNow(*p, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, arrays, 0, count, false, tex0, maps && mapCount > 1 ? maps + 1 : nullptr,
            mapCount - 1, ib);
}
} // namespace ps2x::gfxvk
