// port 8501: the drawing layer's Vulkan backend (ps2x_gfx_vk.h).
#include "ps2x_gfx_vk.h"
#include "ps2x_glgpu_shader.h"
#include "ps2x_vk.h"
#include "../native/ps2x_render.h" // port 8502
#include "ps2x_gfx.h" // port 10501: ExportImage
std::string ps2xUserDir(); // ps2_runtime.cpp (0112): sho.exe's folder, ends with a separator (port 10501)
#include <SDL3/SDL.h>
#include <algorithm>
#include <array> // (port 9999d)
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
    kClampToBorder = 0x812D,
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
    // port 8503: as an OpenGL texture object (librw, ps2x_librw_draw.cpp): its internal format, whole-number pixels
    // (R8UI palettes: usampler2D / texelFetch, never filtered), the levels given so far, its swizzle
    unsigned glFormat = 0;
    bool isInt = false;
    int definedLevels = 1, maxLevel = 1000;
    VkComponentMapping swz{VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY, VK_COMPONENT_SWIZZLE_IDENTITY};
    // port 8502: made through the shared base (ps2x_render.h): its PxrFormat (0: a drawing-layer texture), a 2D array's layers
    int pxrFormat = 0;
    int layers = 0;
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
    uint64_t src9999k = 0; // port 9999k: its shaders' code, as a number (the same in every run)
    VkPipeline vsLib10529 = VK_NULL_HANDLE, fsLib10529[2] = {}; // port 10529: its shaders, built once (fs: without / with depth)
    // port 8503: as an OpenGL program object
    std::vector<unsigned> attached;
    std::vector<std::pair<std::string, int>> boundAttribs;
    bool linked = false;
    std::string log;
    std::vector<std::string> blockNames; // its uniform blocks (both stages, each name once): OpenGL's block indices
    std::vector<int> blockBinding;       // each one's binding point (glUniformBlockBinding; else its layout(binding) or 0)
};

struct PipeKey
{
    uint32_t serial;
    uint8_t topology, blendOn, colorMask, depthTest, depthWrite, cullOn, flip, hasDepth;
    int32_t cullFace, depthFunc, src, dst, srcA, dstA, eq, eqA;
    VkFormat color;
    uint64_t vfmt;                    // port 8503: the vertex inputs' formats
    uint8_t frontCW, depthBias, pad8503[6];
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
    // port 8503: OpenGL state the drawing layer never sets (librw / ps2x_librw_draw.cpp do)
    bool frontCW = false, scissorOn = false, polyOffset = false;
    int scX = 0, scY = 0, scW = 0, scH = 0;
    float polyFactor = 0.0f, polyUnits = 0.0f;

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
    // port 8502: what OpenGL samples where no texture is bound ((0, 0, 0, 1)), plain and as a 1 x 1 x 1 array (9951's
    // array slots with no array bound), and the shared base's buffers
    Tex black2d, blackArr;
    struct PBuf
    {
        std::vector<uint8_t> data; // (the CPU copy: OpenGL's buffer as the game last wrote it)
        vk::Buffer gpu;
        size_t lo = SIZE_MAX, hi = 0; // the bytes the GPU copy doesn't have yet
        uint64_t usedFrame = 0;
        vk::Slice slice; // this frame's copy in the stream (changed after a draw of this frame read it)
        uint64_t sliceFrame = 0;
        bool sliceFresh = false;
    };
    std::unordered_map<unsigned, PBuf> pbufs;
    unsigned nextPBuf = 1;
    unsigned clearProg = 0; // (a clear with some colours masked: drawn)
} S;
bool g_shared8502 = false; // port 8502: the game's OpenGL drawing goes through the shared base (pxrVulkan asked for)
template <class Fn>
Fn shared8502(const char *name)
{
    return g_shared8502 ? reinterpret_cast<Fn>(pxrGlProc(name)) : nullptr;
}
using F1u8502 = void (*)(unsigned);
// port 9999d (log only, the first 20 s of a native VULKAN run; 12-18: black screen with 9999/9999c): where the
// draws go, per picture target (0 = the window): base (librw) draws drawn, the drawing layer's own draws drawn,
// clears, draws left out and why, blits into it; once a second at the present, and at 2, 5 and 10 s the window's
// pixels read back (how many aren't black, their mean) and the busiest offscreen target's too. PS2X_9999D_OFF=1: off
struct Diag9999d
{
    bool on = true;
    uint64_t t0 = 0, lastLog = 0;
    int presents = 0, shots = 0;
    std::map<unsigned, std::array<int, 8>> perTarget; // drawn base, drawn layer, clears, left out (no program / count / buffers), left out (no pass), left out (no pipeline), blits into, reads
    bool dumped = false;
    bool meshDumped = false; // port 9999g: one depth-writing draw (a level / model mesh) a second
    uint64_t secs = 20000;   // port 9999g: how long (PS2X_9999D_SECS; 120 s by default, so play reaches it)
};
Diag9999d g_d9999d;
bool diag9999d()
{
    Diag9999d &d = g_d9999d;
    if (!d.on)
        return false;
    const uint64_t now = SDL_GetTicks();
    if (!d.t0)
    {
        const char *e = std::getenv("PS2X_9999D_OFF");
        if (e && e[0] == '1')
            return d.on = false;
        // port 10535 (12-20, Vulkan autotest run 008: ~70 ms hitches at 2, 5, 10, 20, 40, 60 and 90 s, each right after a
        // "port 9999d" line: its window / busiest picture check reads the whole picture back and waits for the GPU):
        // a diagnostic, so OFF by default now (12-19: source diagnostics off, with a toggle). On with
        // sho_pc.ini vulkanpicturetest=1 (PS2X_10518_ON=1) or PS2X_9999D_ON=1. PS2X_10535_OFF=1: on, as before
        {
            const char *off10535 = std::getenv("PS2X_10535_OFF"), *on = std::getenv("PS2X_9999D_ON"), *pic = std::getenv("PS2X_10518_ON");
            const bool asked = (on && on[0] == '1') || (pic && pic[0] == '1') || (off10535 && off10535[0] == '1');
            say("port 10535: the native VULKAN draw count and picture check (9999d) %s", asked ? "on" : "off (vulkanpicturetest=1 or PS2X_9999D_ON=1: on)");
            if (!asked)
                return d.on = false;
        }
        d.t0 = d.lastLog = now;
        // port 9999g (12-18: after 9999e the menus show, but in play only the film grain; the 20 s log ended
        // before play began): the log runs 120 s (PS2X_9999D_SECS=N), with pixels at 2, 5, 10, 20, 40, 60, 90 s
        const char *n = std::getenv("PS2X_9999D_SECS");
        d.secs = 1000ull * static_cast<uint64_t>(n && std::atoi(n) > 0 ? std::atoi(n) : 120);
    }
    if (now - d.t0 > d.secs)
        d.on = false;
    return d.on;
}
void count9999d(unsigned fbo, int k)
{
    if (diag9999d())
        ++g_d9999d.perTarget[fbo][k];
}
using F2u8502 = void (*)(unsigned, unsigned);
using F4u8502 = void (*)(unsigned, unsigned, unsigned, unsigned);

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
    const int given = t.glFormat ? std::min(t.definedLevels, static_cast<int>(t.img.levels)) : static_cast<int>(t.img.levels); // port 8503
    const int top = std::max(0, std::min(t.maxLevel, given - 1));
    const std::vector<int> key{t.minF, t.magF, t.wrapS, t.wrapT, static_cast<int>(t.aniso * 100), static_cast<int>(t.lodBias * 100), t.img.levels > 1, t.isInt, top};
    auto it = S.samplers.find(key);
    if (it != S.samplers.end())
        return it->second;
    auto wrap = [](int w) {
        switch (w)
        {
        case kClampToEdge: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        case kMirroredRepeat: return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
        case kMirrorClampToEdge: return VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
        case kClampToBorder: return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER; // port 8502 (OpenGL's border: transparent black)
        default: return VK_SAMPLER_ADDRESS_MODE_REPEAT;
        }
    };
    VkSamplerCreateInfo ci{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    ci.magFilter = t.magF == kLinear && !t.isInt ? VK_FILTER_LINEAR : VK_FILTER_NEAREST; // (whole numbers: never filtered)
    const bool minLinear = !t.isInt && (t.minF == kLinear || t.minF == kLinearMipNearest || t.minF == kLinearMipLinear);
    const bool mips = t.minF >= kNearestMipNearest && t.minF <= kLinearMipLinear;
    ci.minFilter = minLinear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
    ci.mipmapMode = !t.isInt && (t.minF == kNearestMipLinear || t.minF == kLinearMipLinear) ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    ci.addressModeU = wrap(t.wrapS);
    ci.addressModeV = wrap(t.wrapT);
    ci.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    ci.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    ci.mipLodBias = t.lodBias;
    ci.anisotropyEnable = t.aniso > 1.0f && !t.isInt ? VK_TRUE : VK_FALSE;
    ci.maxAnisotropy = std::min(t.aniso, vk::properties().limits.maxSamplerAnisotropy);
    ci.minLod = 0.0f;
    ci.maxLod = mips ? static_cast<float>(top) : 0.25f; // (OpenGL: no mip filter = level 0 only; else the levels it has)
    VkSampler s = VK_NULL_HANDLE;
    f.vkCreateSampler(vk::device(), &ci, nullptr, &s);
    S.samplers[key] = s;
    return s;
}

// ---------------------------------------------------------------- port 10500: GPU queries
// 12-18 (native VULKAN): "the glow when facing the camera is still a diamond". The torch flare (sho patch 0284)
// counts the torch point's pixels that pass the depth test with an occlusion query and sets the glow's strength from
// that share; the shared base had no queries, so the game fell back to its old way (the glow only inside the test
// quad: the diamond). Now it has them: a count is the sum over every render pass the query was open in (Vulkan can't
// keep one open across passes), taken when the GPU has finished that frame (when the frame's slot comes round again:
// nothing waits). GPU timestamps the same way (6004 / 3200's step times). PS2X_10500_OFF=1: no queries (as before)
bool off10500()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10500_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
struct Query10500
{
    bool alive = false, ready = false;
    uint64_t value = 0;
    uint32_t gen = 0;
    int open = 0; // pieces (passes, or the timestamp) not read back yet
};
struct Use10500
{
    uint32_t id, gen;
};
struct Pool10500
{
    VkQueryPool occ = VK_NULL_HANDLE, ts = VK_NULL_HANDLE;
    std::vector<Use10500> occUse, tsUse; // what each used index belongs to
};
constexpr uint32_t kOcc10500 = 512, kTs10500 = 256;
struct Queries10500
{
    std::vector<Query10500> q; // (id - 1)
    std::vector<uint32_t> freeIds;
    Pool10500 pool[vk::kFramesInFlight];
    uint32_t active = 0; // the samples query begun
    bool segOpen = false;
    uint32_t segIndex = 0;
    int segSlot = 0;
    bool precise = false, made = false;
    double period = 1.0;
} Q9;
Query10500 *query10500(uint32_t id) { return id && id <= Q9.q.size() && Q9.q[id - 1].alive ? &Q9.q[id - 1] : nullptr; }
void make10500()
{
    if (Q9.made || off10500())
        return;
    Q9.made = true;
    VkPhysicalDeviceFeatures2 have{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    f.vkGetPhysicalDeviceFeatures2(vk::physicalDevice(), &have);
    Q9.precise = have.features.occlusionQueryPrecise == VK_TRUE;
    Q9.period = static_cast<double>(vk::properties().limits.timestampPeriod);
    const bool stamps = vk::properties().limits.timestampComputeAndGraphics == VK_TRUE;
    for (Pool10500 &p : Q9.pool)
    {
        VkQueryPoolCreateInfo ci{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        ci.queryType = VK_QUERY_TYPE_OCCLUSION;
        ci.queryCount = kOcc10500;
        f.vkCreateQueryPool(vk::device(), &ci, nullptr, &p.occ);
        if (stamps)
        {
            ci.queryType = VK_QUERY_TYPE_TIMESTAMP;
            ci.queryCount = kTs10500;
            f.vkCreateQueryPool(vk::device(), &ci, nullptr, &p.ts);
        }
    }
    std::fprintf(stderr, "[vulkan] port 10500: GPU queries: occlusion counts %s, timestamps %s\n", Q9.precise ? "exact" : "NOT exact (seen / not seen)",
                 stamps ? "yes" : "no");
}
// the results of a slot's last frame (the GPU has finished it: beginFrame waited for the slot), to their queries
void collect10500(Pool10500 &p, VkQueryPool pool, std::vector<Use10500> &use, bool stamp)
{
    if (use.empty() || pool == VK_NULL_HANDLE)
        return;
    std::vector<uint64_t> r(use.size() * 2u, 0u);
    f.vkGetQueryPoolResults(vk::device(), pool, 0, static_cast<uint32_t>(use.size()), r.size() * sizeof(uint64_t), r.data(), 2u * sizeof(uint64_t),
                            VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WITH_AVAILABILITY_BIT);
    for (size_t i = 0; i < use.size(); ++i)
    {
        Query10500 *q = query10500(use[i].id);
        if (!q || q->gen != use[i].gen)
            continue;
        const uint64_t v = r[i * 2u + 1u] ? r[i * 2u] : 0u; // (not there: counted as 0)
        if (stamp)
            q->value = static_cast<uint64_t>(static_cast<double>(v) * Q9.period);
        else
            q->value += v;
        if (q->open > 0 && --q->open == 0 && Q9.active != use[i].id)
            q->ready = true;
    }
    use.clear();
    (void)p;
}
// a new frame on this slot (before any pass): last time's results taken, the pools started again
void frame10500()
{
    make10500();
    if (!Q9.made)
        return;
    Pool10500 &p = Q9.pool[vk::frameSlot()];
    collect10500(p, p.occ, p.occUse, false);
    collect10500(p, p.ts, p.tsUse, true);
    if (p.occ)
        f.vkCmdResetQueryPool(vk::cmd(), p.occ, 0, kOcc10500);
    if (p.ts)
        f.vkCmdResetQueryPool(vk::cmd(), p.ts, 0, kTs10500);
    Q9.segOpen = false;
}
void segOpen10500() // (a pass began while a samples query is open)
{
    Query10500 *q = query10500(Q9.active);
    if (!q || Q9.segOpen || !vk::inFrame())
        return;
    Pool10500 &p = Q9.pool[vk::frameSlot()];
    if (!p.occ || p.occUse.size() >= kOcc10500)
    {
        sayOnce("port 10500: more occlusion counts in a frame than kept: the rest not counted");
        return;
    }
    Q9.segIndex = static_cast<uint32_t>(p.occUse.size());
    Q9.segSlot = vk::frameSlot();
    p.occUse.push_back({Q9.active, q->gen});
    f.vkCmdBeginQuery(vk::cmd(), p.occ, Q9.segIndex, Q9.precise ? VK_QUERY_CONTROL_PRECISE_BIT : 0);
    Q9.segOpen = true;
    ++q->open;
}
void segClose10500() // (before a pass ends)
{
    if (!Q9.segOpen)
        return;
    f.vkCmdEndQuery(vk::cmd(), Q9.pool[Q9.segSlot].occ, Q9.segIndex);
    Q9.segOpen = false;
}

// ---------------------------------------------------------------- frames and passes
void endPass()
{
    if (S.passOpen)
    {
        segClose10500(); // (port 10500)
        f.vkCmdEndRendering(vk::cmd());
        S.passOpen = false;
    }
}

void frame10505Begin(double waitMs); // (port 10505)
void frame10505End(double handMs);
bool ensureFrame()
{
    if (!S.on)
        return false;
    if (vk::inFrame())
        return S.frameOk;
    const uint64_t t10505 = SDL_GetTicksNS();
    S.frameOk = vk::beginFrame();
    frame10505Begin(static_cast<double>(SDL_GetTicksNS() - t10505) / 1e6); // (port 10505)
    if (!S.frameOk)
        return false;
    S.windowLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    S.passFbo = ~0u;
    frame10500(); // port 10500: the queries of this slot's last frame read, the pools started again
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
bool off9999j()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_9999J_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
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
        else if (!off9999j() && (d->second.img.width < t.w || d->second.img.height < t.h))
        {
            // port 9999j (12-18: native VULKAN froze at the start of play after 9999i, the GPU lost: VkResult -4
            // from then on): a colour picture with a smaller depth picture on it (the picture made bigger, its depth
            // not: 1440 -> 1600 rows when play starts). OpenGL draws and clears only where both are; Vulkan's pass and
            // clears covered the colour's size, past the end of the depth picture -- harmless while 9999i's bug kept
            // the depth from ever being cleared, the GPU lost once it was. Now the target's size is where both are.
            // PS2X_9999J_OFF=1: as before
            t.w = std::min(t.w, d->second.img.width);
            t.h = std::min(t.h, d->second.img.height);
            sayOnce("port 9999j: a picture's depth is smaller than its colour: drawn and cleared only where both are");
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
    segOpen10500(); // (port 10500: a samples query open: counted in this pass too)
}

// ---------------------------------------------------------------- pipelines
VkFormat rlFormat(int loc)
{
    switch (loc)
    {
    case 0: return VK_FORMAT_R32G32B32_SFLOAT;
    case 1: return VK_FORMAT_R32G32_SFLOAT;
    case 2: return VK_FORMAT_R32G32B32_SFLOAT;
    case 3: return VK_FORMAT_R8G8B8A8_UNORM;
    case 4: return VK_FORMAT_R32G32B32A32_SFLOAT; // tangents
    case 5: return VK_FORMAT_R32G32_SFLOAT;       // texcoords2
    case 7: return VK_FORMAT_R8G8B8A8_USCALED;    // bone ids (OpenGL: bytes as whole numbers)
    case 8: return VK_FORMAT_R32G32B32A32_SFLOAT; // bone weights
    default: return VK_FORMAT_R32G32B32A32_SFLOAT;
    }
}
// fmts: each program input's format, in p.p.inputs' order (null: the drawing layer's, by raylib's slots)
// port 9999m (12-18, native VULKAN hitches; 9999k's log: one new pipeline of the 3D programs (23, 24, 25) took
// 2.6 s each to make, 17.6 s in one run): Vulkan made a whole pipeline for each mix of cull, front face, depth test /
// writes / compare and depth bias, as OpenGL's state changes, so each new mix built the big 3D shader again. Those are
// now set per draw (Vulkan 1.3's dynamic state, which the device already needs), so a program has far fewer pipelines.
// The pictures are the same. PS2X_9999M_OFF=1: as before (each mix its own pipeline)
bool dyn9999m()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_9999M_OFF");
        return !(e && e[0] == '1');
    }();
    return on;
}

// port 9999k (12-18, native VULKAN: "shader compilation happening during gameplay ... when new things happen";
// log: the pipeline cache grew 583 KB -> 2189 KB in one run, and 6 frames took 0.9-3.6 s with the game waiting):
// Vulkan makes a pipeline for each program + drawing state the first time it is drawn, which OpenGL drivers hide.
// Each pipeline made is now written to a list (vk_pipelist_9999k.bin beside vk_pipelines_8501.bin) and, in the next
// runs, made ahead when its program is linked (the shader warm-up at boot, 9300 / 7608), so not in play. Pipelines
// made while drawing are timed in the log. PS2X_9999K_OFF=1: as before
bool off9999k()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_9999K_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
struct Rec9999k
{
    uint64_t src;
    PipeKey k; // (serial 0: the program by src)
    uint32_t n;
    VkFormat fmts[16];
};
struct List9999k
{
    bool loaded = false;
    std::string path;
    std::unordered_multimap<uint64_t, Rec9999k> recs;
    unsigned ahead = 0, aheadLines = 0, inPlay = 0, inPlayLines = 0;
    double aheadMs = 0.0, inPlayMs = 0.0;
};
List9999k &list9999k()
{
    static List9999k l;
    if (!l.loaded)
    {
        l.loaded = true;
        const char *dir = std::getenv("PS2X_8501_CACHE_DIR");
        if (!dir || !*dir)
            return l;
        l.path = std::string(dir) + "/vk_pipelist_9999k.bin";
        if (FILE *fp = std::fopen(l.path.c_str(), "rb"))
        {
            char magic[8] = {};
            uint32_t size = 0;
            if (std::fread(magic, 1, 8, fp) == 8 && std::memcmp(magic, "PXK9999k", 8) == 0 && std::fread(&size, 4, 1, fp) == 1 &&
                size == sizeof(Rec9999k))
            {
                Rec9999k r{};
                while (std::fread(&r, sizeof r, 1, fp) == 1)
                    if (r.n <= 16)
                        l.recs.emplace(r.src, r);
            }
            std::fclose(fp);
        }
        say("port 9999k: %u pipelines on the list to make ahead (%s)", static_cast<unsigned>(l.recs.size()), l.path.c_str());
    }
    return l;
}
void note9999k(const Prog &p, const PipeKey &k, const VkFormat *fmts, double ms)
{
    List9999k &l = list9999k();
    ++l.inPlay;
    l.inPlayMs += ms;
    if (l.inPlayLines < 60 && (ms >= 4.0 || l.inPlayLines < 20))
    {
        ++l.inPlayLines;
        say("port 9999k: a pipeline made while drawing: %.1f ms (program %u; %u so far, %.0f ms)", ms, p.serial, l.inPlay, l.inPlayMs);
    }
    if (l.path.empty() || p.p.inputs.size() > 16)
        return;
    Rec9999k r{};
    r.src = p.src9999k;
    r.k = k;
    r.k.serial = 0;
    r.n = static_cast<uint32_t>(p.p.inputs.size());
    for (uint32_t i = 0; i < r.n; ++i)
        r.fmts[i] = fmts[i];
    l.recs.emplace(r.src, r);
    FILE *fp = std::fopen(l.path.c_str(), "r+b");
    bool fresh = false;
    if (!fp)
        fp = std::fopen(l.path.c_str(), "wb"), fresh = true;
    if (!fp)
        return;
    std::fseek(fp, 0, SEEK_END);
    if (fresh || std::ftell(fp) < 12)
    {
        std::fseek(fp, 0, SEEK_SET);
        const uint32_t size = sizeof(Rec9999k);
        std::fwrite("PXK9999k", 1, 8, fp);
        std::fwrite(&size, 4, 1, fp);
    }
    std::fwrite(&r, sizeof r, 1, fp);
    std::fclose(fp);
}

// port 10505 (12-18: "AMD seems to build shaders regardless of renderer when it's the APU. That is what we want to
// fix"; the Ally's Vulkan log had two ~200 ms frames while our own list made only 2 pipelines in play). Measures:
// (1) for every pipeline, the driver's own answer (VK_EXT_pipeline_creation_feedback, core in 1.3): from the saved
// pipeline cache or compiled, and the ms; (2) every frame that takes 50 ms or more: the wait for the frame slot + window
// picture, the hand-over to the driver (submit + show, where a driver may compile late), and the pipelines made in it;
// (3) every 30 s a sum. Log only. PS2X_10505_OFF=1: none
struct Diag10505
{
    uint64_t t0 = 0, lastPresent = 0;
    double beginMs = 0, endMs = 0;               // this frame's start wait, last frame's hand-over
    unsigned framePipes = 0, frameMisses = 0;    // pipelines made since the last present
    double framePipeMs = 0;
    unsigned pipes = 0, hits = 0, misses = 0, unknown = 0, slow = 0, lines = 0; // since the last 30 s sum
    double pipeMs = 0, worstMs = 0;
    uint64_t lastSum = 0;
};
Diag10505 g_d10505;
bool off10505()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10505_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
double secs10505()
{
    Diag10505 &d = g_d10505;
    const uint64_t now = SDL_GetTicks();
    if (!d.t0)
        d.t0 = now;
    return static_cast<double>(now - d.t0) / 1000.0;
}
void pipe10505(unsigned prog, const VkPipelineCreationFeedback &fb, double ms)
{
    Diag10505 &d = g_d10505;
    const bool valid = (fb.flags & VK_PIPELINE_CREATION_FEEDBACK_VALID_BIT) != 0;
    const bool hit = valid && (fb.flags & VK_PIPELINE_CREATION_FEEDBACK_APPLICATION_PIPELINE_CACHE_HIT_BIT) != 0;
    ++d.pipes, ++d.framePipes;
    d.pipeMs += ms, d.framePipeMs += ms;
    if (!valid)
        ++d.unknown;
    else if (hit)
        ++d.hits;
    else
        ++d.misses, ++d.frameMisses;
    if (d.lines < 400)
    {
        ++d.lines;
        say("port 10505: %.1f s: pipeline of program %u %s, %.1f ms (driver says %.1f ms)", secs10505(), prog,
            !valid ? "(the driver gives no answer)" : hit ? "FROM THE SAVED CACHE" : "COMPILED", ms, static_cast<double>(fb.duration) / 1e6);
    }
}
void frame10505Begin(double waitMs)
{
    if (!off10505())
        g_d10505.beginMs = waitMs;
}
void frame10505End(double handMs)
{
    if (off10505())
        return;
    Diag10505 &d = g_d10505;
    const uint64_t now = SDL_GetTicksNS();
    const double gap = d.lastPresent ? static_cast<double>(now - d.lastPresent) / 1e6 : 0.0;
    d.lastPresent = now;
    d.worstMs = std::max(d.worstMs, gap);
    if (gap >= 50.0)
    {
        ++d.slow;
        if (d.lines < 400)
        {
            ++d.lines;
            say("port 10505: %.1f s: SLOW FRAME %.0f ms (waiting for the frame slot + window picture %.1f ms, handing it to the driver %.1f ms; "
                "pipelines made in it %u, %u compiled, %.1f ms)",
                secs10505(), gap, d.beginMs, handMs, d.framePipes, d.frameMisses, d.framePipeMs);
        }
    }
    d.framePipes = d.frameMisses = 0;
    d.framePipeMs = 0;
    const uint64_t ms = SDL_GetTicks();
    if (!d.lastSum)
        d.lastSum = ms;
    if (ms - d.lastSum >= 30000)
    {
        // port 10506 (12-18: "Vulkan is still slower than opengl"; the logs: ~0.9 ms before each picture on
        // Vulkan, 0.08 on OpenGL): per picture over the last 30 s, the wait for the frame slot (the GPU finishing the
        // picture before last), the window picture, the hand-over, the show, and mid-frame read backs (each waits for
        // the GPU to finish everything). PS2X_10505_OFF=1 turns it off with 10505
        static vk::Stats last10506{};
        const vk::Stats now10506 = vk::stats();
        const double fr = static_cast<double>(std::max<uint64_t>(1, now10506.frames - last10506.frames));
        say("port 10506: %.1f s: last 30 s, %.0f pictures; per picture: wait for the frame slot %.3f ms, window picture %.3f ms, "
            "hand-over %.3f ms, show %.3f ms; read backs %llu (%.2f per picture, %.1f ms in all)",
            secs10505(), fr, (now10506.slotWaitNs - last10506.slotWaitNs) / 1e6 / fr, (now10506.acquireNs - last10506.acquireNs) / 1e6 / fr,
            (now10506.submitNs - last10506.submitNs) / 1e6 / fr, (now10506.presentNs - last10506.presentNs) / 1e6 / fr,
            static_cast<unsigned long long>(now10506.flushes - last10506.flushes), (now10506.flushes - last10506.flushes) / fr,
            (now10506.flushNs - last10506.flushNs) / 1e6);
        last10506 = now10506;
        say("port 10505: %.1f s: last 30 s: %u pipelines made (%u from the saved cache, %u compiled, %u no answer; %.0f ms), "
            "%u frames of 50 ms or more, worst %.0f ms", secs10505(), d.pipes, d.hits, d.misses, d.unknown, d.pipeMs, d.slow, d.worstMs);
        d.pipes = d.hits = d.misses = d.unknown = d.slow = 0;
        d.pipeMs = d.worstMs = 0;
        d.lastSum = ms;
    }
}

// port 10529 (12-19, native VULKAN "still drops frames on new things"; run 1219a: 18.9 s of pipelines built while
// playing, almost all the big 3D programs 23/24/25, 1-5 s EACH, every time one of them met a new mix of the settings
// a pipeline still holds: blend, colour mask, picture format, vertex formats, primitive type). With the driver's
// VK_EXT_graphics_pipeline_library a pipeline is joined from four parts: the vertex shader and the pixel shader (each
// built ONCE per program, when it is linked: the shader warm-up at boot), the vertex input setup and the output
// setup (blend / mask / format; tiny, shared by every program). A new mix then only joins parts (well under a
// millisecond), nothing compiled again. Only with 9999m's dynamic state (cull / depth set per draw). The pictures are
// the same. PS2X_10529_OFF=1: whole pipelines, as before
struct Gpl10529
{
    std::unordered_map<uint64_t, VkPipeline> vi, fo; // the shared parts by their settings
    unsigned joined = 0, lines = 0;
    double joinMs = 0.0, libMs = 0.0;
};
Gpl10529 g_gpl10529;
uint64_t fnv10529(uint64_t h, const void *data, size_t n)
{
    const auto *b = static_cast<const uint8_t *>(data);
    for (size_t i = 0; i < n; ++i)
        h = (h ^ b[i]) * 1099511628211ull;
    return h;
}
VkPipeline lib10529(VkGraphicsPipelineCreateInfo &ci, VkGraphicsPipelineLibraryFlagsEXT part, VkPipelineRenderingCreateInfo &rinfo)
{
    VkGraphicsPipelineLibraryCreateInfoEXT li{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_LIBRARY_CREATE_INFO_EXT};
    li.flags = part;
    li.pNext = &rinfo;
    ci.pNext = &li;
    ci.flags |= VK_PIPELINE_CREATE_LIBRARY_BIT_KHR;
    VkPipeline out = VK_NULL_HANDLE;
    const uint64_t t0 = SDL_GetTicksNS();
    if (f.vkCreateGraphicsPipelines(vk::device(), vk::pipelineCache(), 1, &ci, nullptr, &out) != VK_SUCCESS)
        out = VK_NULL_HANDLE;
    const double ms = static_cast<double>(SDL_GetTicksNS() - t0) / 1e6;
    g_gpl10529.libMs += ms;
    if (ms >= 30.0)
        vk::cacheDirty10529();
    return out;
}
// the program's two shader parts (vertex: the pre-rasterisation part; pixel: by depth attachment or not)
bool shaders10529(Prog &p, bool hasDepth)
{
    VkPipelineShaderStageCreateInfo st{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
    st.pName = "main";
    VkPipelineRenderingCreateInfo rinfo{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    if (!p.vsLib10529)
    {
        st.stage = VK_SHADER_STAGE_VERTEX_BIT;
        st.module = p.vs;
        VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vp.viewportCount = 1;
        vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.polygonMode = VK_POLYGON_MODE_FILL;
        rs.lineWidth = 1.0f;
        const VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_CULL_MODE,
                                      VK_DYNAMIC_STATE_FRONT_FACE, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dy.dynamicStateCount = 6;
        dy.pDynamicStates = dyn;
        VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        ci.stageCount = 1;
        ci.pStages = &st;
        ci.pViewportState = &vp;
        ci.pRasterizationState = &rs;
        ci.pDynamicState = &dy;
        ci.layout = p.layout;
        p.vsLib10529 = lib10529(ci, VK_GRAPHICS_PIPELINE_LIBRARY_PRE_RASTERIZATION_SHADERS_BIT_EXT, rinfo);
    }
    VkPipeline &fsLib = p.fsLib10529[hasDepth ? 1 : 0];
    if (!fsLib)
    {
        st.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        st.module = p.fs;
        rinfo.depthAttachmentFormat = hasDepth ? kDepthFormat : VK_FORMAT_UNDEFINED;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        ds.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
        const VkDynamicState dyn[] = {VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE, VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dy.dynamicStateCount = 3;
        dy.pDynamicStates = dyn;
        VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        ci.stageCount = 1;
        ci.pStages = &st;
        ci.pMultisampleState = &ms;
        ci.pDepthStencilState = &ds;
        ci.pDynamicState = &dy;
        ci.layout = p.layout;
        fsLib = lib10529(ci, VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_SHADER_BIT_EXT, rinfo);
    }
    return p.vsLib10529 && fsLib;
}
VkPipeline join10529(Prog &p, const PipeKey &k, const VkFormat *fmts)
{
    if (!shaders10529(p, k.hasDepth != 0))
        return VK_NULL_HANDLE;
    // the vertex input part: the inputs' slots + formats and the primitive type
    std::vector<VkVertexInputBindingDescription> binds;
    std::vector<VkVertexInputAttributeDescription> attrs;
    for (const auto &[name, loc] : p.p.inputs)
    {
        (void)name;
        const uint32_t b = static_cast<uint32_t>(binds.size());
        binds.push_back({b, 0, VK_VERTEX_INPUT_RATE_VERTEX});
        attrs.push_back({static_cast<uint32_t>(loc), b, fmts[b], 0});
    }
    uint64_t hv = fnv10529(1469598103934665603ull, &k.topology, 1);
    for (const auto &a : attrs)
        hv = fnv10529(hv, &a, sizeof a);
    VkPipeline &vi = g_gpl10529.vi[hv];
    if (!vi)
    {
        VkPipelineVertexInputStateCreateInfo vis{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        vis.vertexBindingDescriptionCount = static_cast<uint32_t>(binds.size());
        vis.pVertexBindingDescriptions = binds.data();
        vis.vertexAttributeDescriptionCount = static_cast<uint32_t>(attrs.size());
        vis.pVertexAttributeDescriptions = attrs.data();
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = static_cast<VkPrimitiveTopology>(k.topology);
        const VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE};
        VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dy.dynamicStateCount = 1;
        dy.pDynamicStates = dyn;
        VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        ci.pVertexInputState = &vis;
        ci.pInputAssemblyState = &ia;
        ci.pDynamicState = &dy;
        VkPipelineRenderingCreateInfo rinfo{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
        vi = lib10529(ci, VK_GRAPHICS_PIPELINE_LIBRARY_VERTEX_INPUT_INTERFACE_BIT_EXT, rinfo);
    }
    // the output part: blend, colour mask, the picture's formats
    VkPipelineColorBlendAttachmentState cb{};
    cb.blendEnable = k.blendOn;
    cb.srcColorBlendFactor = bf(k.src);
    cb.dstColorBlendFactor = bf(k.dst);
    cb.colorBlendOp = bop(k.eq);
    cb.srcAlphaBlendFactor = bf(k.srcA);
    cb.dstAlphaBlendFactor = bf(k.dstA);
    cb.alphaBlendOp = bop(k.eqA);
    cb.colorWriteMask = k.colorMask;
    uint64_t ho = fnv10529(1469598103934665603ull, &cb, sizeof cb);
    ho = fnv10529(ho, &k.color, sizeof k.color);
    ho = fnv10529(ho, &k.hasDepth, 1);
    VkPipeline &fo = g_gpl10529.fo[ho];
    VkPipelineRenderingCreateInfo rinfo{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rinfo.colorAttachmentCount = k.color != VK_FORMAT_UNDEFINED ? 1 : 0;
    rinfo.pColorAttachmentFormats = &k.color;
    rinfo.depthAttachmentFormat = k.hasDepth ? kDepthFormat : VK_FORMAT_UNDEFINED;
    if (!fo)
    {
        VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cbs.attachmentCount = rinfo.colorAttachmentCount;
        cbs.pAttachments = &cb;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        ci.pColorBlendState = &cbs;
        ci.pMultisampleState = &ms;
        fo = lib10529(ci, VK_GRAPHICS_PIPELINE_LIBRARY_FRAGMENT_OUTPUT_INTERFACE_BIT_EXT, rinfo);
    }
    if (!vi || !fo)
        return VK_NULL_HANDLE;
    // joined (no link-time optimisation: that would compile again)
    const VkPipeline libs[4] = {vi, p.vsLib10529, p.fsLib10529[k.hasDepth ? 1 : 0], fo};
    VkPipelineLibraryCreateInfoKHR lci{VK_STRUCTURE_TYPE_PIPELINE_LIBRARY_CREATE_INFO_KHR};
    lci.libraryCount = 4;
    lci.pLibraries = libs;
    VkPipelineCreationFeedback fb10505{};
    VkPipelineCreationFeedbackCreateInfo fci10505{VK_STRUCTURE_TYPE_PIPELINE_CREATION_FEEDBACK_CREATE_INFO};
    fci10505.pPipelineCreationFeedback = &fb10505;
    if (!off10505())
        lci.pNext = &fci10505;
    VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    ci.pNext = &lci;
    ci.layout = p.layout;
    const uint64_t t0 = SDL_GetTicksNS();
    VkPipeline pipe = VK_NULL_HANDLE;
    if (f.vkCreateGraphicsPipelines(vk::device(), vk::pipelineCache(), 1, &ci, nullptr, &pipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    const double ms = static_cast<double>(SDL_GetTicksNS() - t0) / 1e6;
    if (!off10505())
        pipe10505(p.serial, fb10505, ms);
    Gpl10529 &g = g_gpl10529;
    ++g.joined;
    g.joinMs += ms;
    if (g.lines < 40 && (g.lines < 10 || ms >= 5.0))
    {
        ++g.lines;
        say("port 10529: pipeline of program %u joined from built parts: %.2f ms (%u joined, %.0f ms; parts %.0f ms in all)", p.serial, ms, g.joined,
            g.joinMs, g.libMs);
    }
    return pipe;
}

VkPipeline makePipe9999k(Prog &p, const PipeKey &k, const VkFormat *fmts)
{
    if (k.pad8503[0] == 1 && vk::gpl10529()) // port 10529: joined from parts (whole, below, if that fails)
        if (VkPipeline j = join10529(p, k, fmts))
        {
            S.pipes[k] = j;
            return j;
        }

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
        VkFormat fmt = fmts[b];
        uint32_t stride = 0;
        // (the stride is set per draw, vkCmdBindVertexBuffers2: 0 for an input with no array, which reads a default)
        binds.push_back({b, stride, VK_VERTEX_INPUT_RATE_VERTEX});
        attrs.push_back({static_cast<uint32_t>(loc), b, fmt, 0});
    }
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    vi.vertexBindingDescriptionCount = static_cast<uint32_t>(binds.size());
    vi.pVertexBindingDescriptions = binds.data();
    vi.vertexAttributeDescriptionCount = static_cast<uint32_t>(attrs.size());
    vi.pVertexAttributeDescriptions = attrs.data();
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = static_cast<VkPrimitiveTopology>(k.topology);
    VkPipelineViewportStateCreateInfo vp{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vp.viewportCount = 1;
    vp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = !k.cullOn ? VK_CULL_MODE_NONE
                  : k.cullFace == kFront ? VK_CULL_MODE_FRONT_BIT
                  : k.cullFace == kFrontAndBack ? VK_CULL_MODE_FRONT_AND_BACK
                                                : VK_CULL_MODE_BACK_BIT;
    // OpenGL's front = counter-clockwise in its y-up window. Offscreen pictures keep OpenGL's rows (shader turn +
    // turned viewport cancel out), which Vulkan counts as clockwise; the window is turned once, so counter-clockwise
    rs.frontFace = ((k.flip != 0) != (k.frontCW != 0)) ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE; // (port 8503: glFrontFace(GL_CW) turns it over)
    rs.depthBiasEnable = k.depthBias; // port 8503: glPolygonOffset (the amounts set per draw)
    rs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    ds.depthTestEnable = k.depthTest;
    ds.depthWriteEnable = k.depthWrite;
    ds.depthCompareOp = cmp(k.depthFunc);
    VkPipelineColorBlendAttachmentState cb{};
    cb.blendEnable = k.blendOn;
    cb.srcColorBlendFactor = bf(k.src);
    cb.dstColorBlendFactor = bf(k.dst);
    cb.colorBlendOp = bop(k.eq);
    cb.srcAlphaBlendFactor = bf(k.srcA);
    cb.dstAlphaBlendFactor = bf(k.dstA);
    cb.alphaBlendOp = bop(k.eqA);
    cb.colorWriteMask = k.colorMask;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    cbs.attachmentCount = k.color != VK_FORMAT_UNDEFINED ? 1 : 0;
    cbs.pAttachments = &cb;
    const VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE, VK_DYNAMIC_STATE_DEPTH_BIAS,
                                  VK_DYNAMIC_STATE_CULL_MODE, VK_DYNAMIC_STATE_FRONT_FACE, VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE, // (port 9999m)
                                  VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE};
    VkPipelineDynamicStateCreateInfo dy{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    dy.dynamicStateCount = k.pad8503[0] == 1 ? 10u : 4u; // (port 9999m: the last 6 set per draw)
    dy.pDynamicStates = dyn;
    VkPipelineRenderingCreateInfo rinfo{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rinfo.colorAttachmentCount = k.color != VK_FORMAT_UNDEFINED ? 1 : 0;
    rinfo.pColorAttachmentFormats = &k.color;
    rinfo.depthAttachmentFormat = k.hasDepth ? kDepthFormat : VK_FORMAT_UNDEFINED;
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
    // port 10505: the driver says whether it took the pipeline from the saved cache or compiled it (and how long)
    VkPipelineCreationFeedback fb10505{}, fbStages10505[2]{};
    VkPipelineCreationFeedbackCreateInfo fci10505{VK_STRUCTURE_TYPE_PIPELINE_CREATION_FEEDBACK_CREATE_INFO};
    fci10505.pPipelineCreationFeedback = &fb10505;
    fci10505.pipelineStageCreationFeedbackCount = 2;
    fci10505.pPipelineStageCreationFeedbacks = fbStages10505;
    if (!off10505())
        rinfo.pNext = &fci10505;
    const uint64_t t10505 = SDL_GetTicksNS();
    VkPipeline pipe = VK_NULL_HANDLE;
    if (f.vkCreateGraphicsPipelines(vk::device(), vk::pipelineCache(), 1, &ci, nullptr, &pipe) != VK_SUCCESS)
        say("a pipeline couldn't be made (program %u)", p.serial);
    const double ms10529 = static_cast<double>(SDL_GetTicksNS() - t10505) / 1e6;
    if (!off10505())
        pipe10505(p.serial, fb10505, ms10529);
    if (ms10529 >= 30.0) // port 10529: saved to disk soon, not only at exit
        vk::cacheDirty10529();
    S.pipes[k] = pipe;
    return pipe;
}

VkPipeline pipelineFor(Prog &p, VkPrimitiveTopology topo, const Target &t, const VkFormat *fmts = nullptr)
{
    PipeKey k{};
    {
        uint64_t h = 1469598103934665603ull;
        for (size_t i = 0; i < p.p.inputs.size(); ++i)
            h = (h ^ static_cast<uint64_t>(fmts ? fmts[i] : rlFormat(p.p.inputs[i].second))) * 1099511628211ull;
        // (port 9999k: the formats themselves are kept too, for the list of pipelines to make ahead)
        k.vfmt = h;
    }
    k.frontCW = S.frontCW;
    k.depthBias = S.polyOffset;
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
    if (dyn9999m()) // port 9999m: set per draw (setViewport), not kept in the pipeline
    {
        k.cullOn = k.flip = k.depthTest = k.depthWrite = k.depthBias = k.frontCW = 0;
        k.cullFace = k.depthFunc = 0;
        k.pad8503[0] = 1; // (a 9999m pipeline: 9999k's list keeps it apart from the older ones)
    }
    auto it = S.pipes.find(k);
    if (it != S.pipes.end())
        return it->second;
    std::vector<VkFormat> f9999k(p.p.inputs.size());
    for (size_t i = 0; i < f9999k.size(); ++i)
        f9999k[i] = fmts ? fmts[i] : rlFormat(p.p.inputs[i].second);
    const uint64_t t0 = SDL_GetTicksNS();
    VkPipeline pipe = makePipe9999k(p, k, f9999k.data());
    if (!off9999k())
        note9999k(p, k, f9999k.data(), static_cast<double>(SDL_GetTicksNS() - t0) / 1e6);
    return pipe;
}

// port 9999k: the pipelines on the list for this program, made now (when it is linked: the shader warm-up at boot)
void ahead9999k(Prog &p)
{
    if (off9999k())
        return;
    List9999k &l = list9999k();
    auto range = l.recs.equal_range(p.src9999k);
    if (range.first == range.second)
        return;
    const uint64_t t0 = SDL_GetTicksNS();
    unsigned n = 0;
    std::vector<Rec9999k> todo;
    for (auto it = range.first; it != range.second; ++it)
        todo.push_back(it->second);
    for (const Rec9999k &r : todo)
    {
        if (r.n != p.p.inputs.size() || (r.k.pad8503[0] == 1) != dyn9999m()) // (port 9999m: only this kind)
            continue;
        PipeKey k = r.k;
        k.serial = p.serial;
        if (S.pipes.count(k))
            continue;
        makePipe9999k(p, k, r.fmts);
        ++n;
    }
    const double ms = static_cast<double>(SDL_GetTicksNS() - t0) / 1e6;
    l.ahead += n;
    l.aheadMs += ms;
    if (n && l.aheadLines < 150)
    {
        ++l.aheadLines;
        say("port 9999k: %u pipelines made ahead for program %u (%.1f ms; %u so far, %.0f ms)", n, p.serial, ms, l.ahead, l.aheadMs);
    }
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
Bound prepareTexture(unsigned id, bool arr = false, bool glDefault = false)
{
    Tex *t = texOf(id);
    // port 8502: a sampler2DArray reads the unit's array (none: a black one); a plain sampler never reads an array.
    // Through the shared base, a unit with nothing on it reads black (0, 0, 0, 1), as OpenGL does
    if (t && t->img.image && t->img.arrayed != arr)
        t = nullptr;
    if (!t || !t->img.image)
    {
        if (arr)
            t = &S.blackArr;
        else
            t = glDefault ? &S.black2d : texOf(1); // (the drawing layer's: its default white texture)
    }
    if (!t || !t->img.image)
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
            if (t->view && t->view != t->img.view) // port 8502: the copy read through the texture's own swizzle
                sayOnce("a draw reads its own target through a swizzle: the copy is read without it");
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
    VkRect2D sc{{0, 0}, {t.w, t.h}};
    if (S.scissorOn) // port 8503: glScissor (OpenGL's box counts rows from the bottom, as the viewport)
    {
        int x0 = std::max(0, S.scX), x1 = std::min(static_cast<int>(t.w), S.scX + S.scW);
        int y0 = S.scY, y1 = S.scY + S.scH;
        if (t.window)
        {
            const int a = static_cast<int>(t.h) - y1, b = static_cast<int>(t.h) - y0;
            y0 = a, y1 = b;
        }
        y0 = std::max(0, y0), y1 = std::min(static_cast<int>(t.h), y1);
        sc.offset = {x0, y0};
        sc.extent = {static_cast<uint32_t>(std::max(0, x1 - x0)), static_cast<uint32_t>(std::max(0, y1 - y0))};
    }
    f.vkCmdSetScissor(vk::cmd(), 0, 1, &sc);
    f.vkCmdSetDepthBias(vk::cmd(), S.polyUnits, 0.0f, S.polyFactor);
    if (dyn9999m()) // port 9999m: what the pipeline kept before (the same values pipelineFor put in it)
    {
        const VkCommandBuffer c = vk::cmd();
        f.vkCmdSetCullMode(c, !S.cull ? VK_CULL_MODE_NONE
                              : S.cullFace == kFront ? VK_CULL_MODE_FRONT_BIT
                              : S.cullFace == kFrontAndBack ? VK_CULL_MODE_FRONT_AND_BACK
                                                            : VK_CULL_MODE_BACK_BIT);
        f.vkCmdSetFrontFace(c, (t.window != S.frontCW) ? VK_FRONT_FACE_COUNTER_CLOCKWISE : VK_FRONT_FACE_CLOCKWISE);
        const bool test = S.depthTest && t.depth;
        f.vkCmdSetDepthTestEnable(c, test ? VK_TRUE : VK_FALSE);
        f.vkCmdSetDepthWriteEnable(c, (test && S.depthWrite) ? VK_TRUE : VK_FALSE);
        f.vkCmdSetDepthCompareOp(c, cmp(test ? S.depthFunc : 0));
        f.vkCmdSetDepthBiasEnable(c, S.polyOffset ? VK_TRUE : VK_FALSE);
    }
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
// one draw with the current program and state (port 8503: the general form, for OpenGL's draws too)
struct In // a vertex input, in the order of the program's inputs
{
    VkBuffer buf = VK_NULL_HANDLE; // (null: a default value from S.zeros at defOffset)
    VkDeviceSize off = 0;
    uint32_t stride = 0;
    VkFormat fmt = VK_FORMAT_R32G32B32A32_SFLOAT;
};
struct DrawArgs
{
    VkPrimitiveTopology topo = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    uint32_t first = 0, count = 0;
    bool quads = false;                     // (the batch's quads: the shared quad index list)
    VkBuffer ib = VK_NULL_HANDLE;           // indexed draw
    VkDeviceSize ibOff = 0;
    VkIndexType ibType = VK_INDEX_TYPE_UINT16;
};
// unitTex(unit): the texture on that unit. block(stage, name, info): an explicit uniform block's bytes (false: zeros)
template <class UnitTex, class Block>
void drawCore(Prog &p, const DrawArgs &a, const std::vector<In> &in, const UnitTex &unitTex, const Block &block, bool glDefaults = false)
{
    // textures first (their layout changes end the pass). port 8502: each slot's kind (9951's sampler2DArray)
    std::vector<Bound> vsTex(p.p.vs.samplers.size()), fsTex(p.p.fs.samplers.size());
    auto isArr = [](const ps2x::glgpu::Stage &st, size_t i) { return i < st.samplerIsArr9951.size() && st.samplerIsArr9951[i]; };
    for (size_t i = 0; i < vsTex.size(); ++i)
        vsTex[i] = prepareTexture(unitTex(p.vsUnit[i], isArr(p.p.vs, i)), isArr(p.p.vs, i), glDefaults);
    for (size_t i = 0; i < fsTex.size(); ++i)
        fsTex[i] = prepareTexture(unitTex(p.fsUnit[i], isArr(p.p.fs, i)), isArr(p.p.fs, i), glDefaults);
    beginPass();
    if (!S.passOpen)
    {
        count9999d(S.drawFbo, 4); // (port 9999d)
        return;
    }
    const Target t = targetOf(S.drawFbo);
    std::vector<VkFormat> fmts(in.size());
    for (size_t i = 0; i < in.size(); ++i)
        fmts[i] = in[i].fmt;
    VkPipeline pipe = pipelineFor(p, a.topo, t, fmts.data());
    if (!pipe)
    {
        count9999d(S.drawFbo, 5); // (port 9999d)
        return;
    }
    count9999d(S.drawFbo, glDefaults ? 0 : 1); // (port 9999d)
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
    // binding 0: the loose uniforms; 1..: the stage's uniform blocks (port 8503)
    auto uboSet = [&](int set, const std::vector<uint8_t> &loose, const ps2x::glgpu::Stage &st, bool vertex) {
        const uint32_t n = std::max(st.numUniformBuffers, st.uniformSize ? 1u : 0u);
        if (n == 0)
            return;
        std::vector<VkDescriptorBufferInfo> bi(n);
        auto zeros = [&](VkDeviceSize size) {
            const vk::Slice z = vk::stream(std::max<VkDeviceSize>(size, 16), uboAlign);
            if (z.ptr)
                std::memset(z.ptr, 0, std::max<VkDeviceSize>(size, 16));
            return VkDescriptorBufferInfo{z.buffer, z.offset, std::max<VkDeviceSize>(size, 16)};
        };
        if (!loose.empty())
        {
            const vk::Slice s = vk::stream(loose.size(), uboAlign);
            std::memcpy(s.ptr, loose.data(), loose.size());
            bi[0] = {s.buffer, s.offset, loose.size()};
        }
        else
            bi[0] = zeros(16);
        for (uint32_t i = 1; i < n; ++i)
            bi[i] = zeros(16);
        for (const ps2x::glgpu::UBlock &bl : st.blocks)
            if (bl.slot < n)
            {
                VkDescriptorBufferInfo got{};
                if (block(vertex, bl, got) && got.buffer)
                    bi[bl.slot] = got;
                else
                    bi[bl.slot] = zeros(bl.size);
            }
        VkDescriptorSet ds = newSet(p.sets[set]);
        std::vector<VkWriteDescriptorSet> w(n);
        for (uint32_t i = 0; i < n; ++i)
        {
            w[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            w[i].dstSet = ds;
            w[i].dstBinding = i;
            w[i].descriptorCount = 1;
            w[i].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            w[i].pBufferInfo = &bi[i];
        }
        f.vkUpdateDescriptorSets(vk::device(), n, w.data(), 0, nullptr);
        f.vkCmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, p.layout, static_cast<uint32_t>(set), 1, &ds, 0, nullptr);
    };
    texSet(0, vsTex);
    uboSet(1, p.vsBlock, p.p.vs, true);
    texSet(2, fsTex);
    uboSet(3, p.fsBlock, p.p.fs, false);
    // vertex arrays, in the order the pipeline lists the program's inputs
    std::vector<VkBuffer> bufs(in.size());
    std::vector<VkDeviceSize> offs(in.size()), strides(in.size());
    for (size_t i = 0; i < in.size(); ++i)
    {
        bufs[i] = in[i].buf ? in[i].buf : S.zeros.buffer;
        offs[i] = in[i].off;
        strides[i] = in[i].buf ? in[i].stride : 0;
    }
    if (!bufs.empty())
        f.vkCmdBindVertexBuffers2(c, 0, static_cast<uint32_t>(bufs.size()), bufs.data(), offs.data(), nullptr, strides.data());
    if (a.ib)
    {
        f.vkCmdBindIndexBuffer(c, a.ib, a.ibOff, a.ibType);
        f.vkCmdDrawIndexed(c, a.count, 1, a.first, 0, 0);
    }
    else if (a.quads)
    {
        f.vkCmdBindIndexBuffer(c, S.quadIndex.buffer, 0, VK_INDEX_TYPE_UINT32);
        f.vkCmdDrawIndexed(c, a.count / 4 * 6, 1, a.first / 4 * 6, 0, 0);
    }
    else
        f.vkCmdDraw(c, a.count, 1, a.first, 0);
}

// the drawing layer's draws: arrays by raylib's slots (kSlots slices, a null buffer = none), units 1..unitCount,
// indexBuf: 16-bit indices (count of them), else count vertices from first
void drawNow(Prog &p, VkPrimitiveTopology topo, const vk::Slice *arrays, uint32_t first, uint32_t count, bool quads, unsigned tex0, const unsigned *units,
             int unitCount = 4, VkBuffer indexBuf = VK_NULL_HANDLE)
{
    // port 9999n (LOG ONLY, 12-18 native VULKAN: the chest glow a diamond, the STATUS still and the loading
    // screen's picture missing): each small texture the drawing layer draws, once, with how it is read
    if (tex0 && !std::getenv("PS2X_9999N_OFF"))
    {
        static std::vector<unsigned> seen9999n;
        if (seen9999n.size() < 150 && std::find(seen9999n.begin(), seen9999n.end(), tex0) == seen9999n.end())
            if (const Tex *t = texOf(tex0); t && t->w <= 256 && t->h <= 256)
            {
                seen9999n.push_back(tex0);
                say("port 9999n: 2D texture %u %dx%d format %d (base %d, gl 0x%x) levels %d: filters 0x%x/0x%x, wrap 0x%x/0x%x, into %u",
                    tex0, t->w, t->h, t->format, t->pxrFormat, t->glFormat, t->definedLevels, t->minF, t->magF, t->wrapS, t->wrapT, S.drawFbo);
            }
    }
    std::vector<In> in;
    in.reserve(p.p.inputs.size());
    for (const auto &[name, loc] : p.p.inputs)
    {
        (void)name;
        In x;
        x.fmt = rlFormat(loc);
        if (loc >= 0 && loc < kSlots && arrays[loc].buffer)
            x.buf = arrays[loc].buffer, x.off = arrays[loc].offset, x.stride = strideOf(loc);
        else
            x.off = defaultOf(loc);
        in.push_back(x);
    }
    DrawArgs a;
    a.topo = topo;
    a.first = indexBuf ? 0 : first;
    a.count = count;
    a.quads = quads;
    a.ib = indexBuf;
    auto unitTex = [&](int unit, bool) -> unsigned { return unit <= 0 ? tex0 : (unit <= unitCount && units ? units[unit - 1] : 0); };
    auto noBlock = [](bool, const ps2x::glgpu::UBlock &, VkDescriptorBufferInfo &) { return false; };
    drawCore(p, a, in, unitTex, noBlock);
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
    for (VkPipeline lib : {p.vsLib10529, p.fsLib10529[0], p.fsLib10529[1]}) // port 10529
        if (lib)
            d->pipes.push_back(lib);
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

namespace
{
namespace gfxvk8502
{
bool readRegion(VkImage image, vk::Image *tracked, bool window, int level, int layer, int x, int y, int w, int h, int bpp, uint8_t *out); // (port 9999d)
void takeState(const PxrState *s); // (port 9999i)
void clearByDraw(PxrTarget fb, const PxrState *s, const float rgba[4], int depth, float z); // (port 10504)
}
} // namespace

namespace ps2x::gfxvk
{
static bool g_base10514 = false; // port 10514 (see layer() below)
bool wanted()
{
    if (flagOn("PS2X_8501_OFF"))
        return false;
    if (flagOn("PS2X_8501_NATIVE"))
        return true;
    // sho_pc.ini vulkan_native=1 (read by the game at start: ps2_runtime.cpp sets PS2X_8501_NATIVE from it)
    // port 8503: librw draws through the shared renderer base now, so RENDERER VULKAN is native by default;
    // vulkan_native=0 (PS2X_8501_NATIVE=0) or PS2X_8503_OFF=1: the older way (OpenGL answered on SDL_GPU)
    if (pxrOff8503())
        return false;
    // port 9999d (12-18): back to a test switch until native VULKAN shows a picture on the laptop (it was black):
    // RENDERER VULKAN goes through SDL_GPU again by default; vulkan_native=1 (PS2X_8501_NATIVE=1) for the native path
    // port 10507 (12-18 4:44 AM CT: "make it the default" once it works; 12-18 7:38 AM CT on the Ally: "The renderers
    // look like each other now"; 10503 flip, 10504 STATUS / loading screen confirmed): RENDERER VULKAN is the game's own
    // Vulkan code by default again. vulkan_native=0 in sho_pc.ini (PS2X_8501_NATIVE=0): the older way (OpenGL answered on
    // SDL_GPU). PS2X_10507_OFF=1: as 9999d (native only with vulkan_native=1)
    if (const char *n = std::getenv("PS2X_8501_NATIVE"); n && n[0] == '0')
        return false;
    return !flagOn("PS2X_10507_OFF");
}

bool start(SDL_Window *window, bool vsync)
{
    S = State{};
    g_base10514 = false;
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
    { // port 8502: OpenGL's (0, 0, 0, 1) where no texture is bound, plain and as a texture array
        const uint8_t black[4] = {0, 0, 0, 255};
        const VkImageUsageFlags use = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
        if (vk::makeImage(S.black2d.img, VK_FORMAT_R8G8B8A8_UNORM, 1, 1, 1, use))
            vk::uploadImage(S.black2d.img, 0, 0, 0, 1, 1, black, 4);
        if (vk::makeImage(S.blackArr.img, VK_FORMAT_R8G8B8A8_UNORM, 1, 1, 1, use, 1))
            vk::uploadImage(S.blackArr.img, 0, 0, 0, 1, 1, black, 4);
        S.black2d.minF = S.blackArr.minF = kNearest;
    }
    say("the drawing layer draws with Vulkan itself (no OpenGL, no SDL_GPU)");
    if (!pxrOff8503()) // port 8503: the shared renderer base on this device: librw's OpenGL answered there
    {
        pxrUse(pxrVulkan());
        say("port 8503: the shared renderer base runs on Vulkan: librw draws the 3D here (PS2X_8503_OFF=1: off)");
        g_base10514 = !flagOn("PS2X_10514_OFF");
        say(g_base10514 ? "port 10514: the drawing layer goes through the shared base too (PS2X_10514_OFF=1: its own Vulkan path)"
                        : "port 10514: the drawing layer on its own Vulkan path (PS2X_10514_OFF=1)");
    }
    return true;
}

bool on() { return S.on; }

// port 10514 (12-18 1:08 AM CT: game code and features call only the universal calls; each renderer only
// answers them): the drawing layer (menus, 2D, its pictures, the window paste) had its own Vulkan path here, the last
// renderer-specific drawing above the base. Now it goes through the shared base's OpenGL front end onto this
// device's base backend, as on OPENGL (10510) and DIRECTX 9 (10513): one path for every renderer. PS2X_10514_OFF=1
// (or PS2X_8503_OFF=1): the drawing layer's own Vulkan path, as before
bool layer() { return S.on && !g_base10514; }
bool layerOnBase10514() { return S.on && g_base10514; }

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
    for (auto &[id, pb] : S.pbufs) // port 8502
        vk::freeBuffer(pb.gpu);
    vk::freeImage(S.black2d.img);
    vk::freeImage(S.blackArr.img);
    if (g_shared8502)
    {
        pxrUse(nullptr);
        pxrGlForget();
        g_shared8502 = false;
    }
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
    for (Pool10500 &p : Q9.pool) // port 10500
    {
        if (p.occ)
            f.vkDestroyQueryPool(vk::device(), p.occ, nullptr);
        if (p.ts)
            f.vkDestroyQueryPool(vk::device(), p.ts, nullptr);
    }
    Q9 = Queries10500{};
    for (auto *m : {&g_gpl10529.vi, &g_gpl10529.fo}) // port 10529: the shared parts
        for (auto &[h, lib] : *m)
            if (lib)
                f.vkDestroyPipeline(vk::device(), lib, nullptr);
    g_gpl10529 = Gpl10529{};
    S.progs.clear();
    vk::stop();
    S = State{};
}

void setVsync(bool on) { vk::setVsync(on); }
void windowResized(int, int) { vk::windowResized(); }

// port 9999d: once a second at the present: the counts per target; at 2, 5 and 10 s the pixels of the window and of
// the busiest offscreen target (how many aren't black, their mean colour)
// port 10501 (12-18, native VULKAN on the Ally: "straight up until about half of the screen then it flips"; he
// can't take F9 captures and the log's numbers can't show a picture): at 10, 40 and 90 s of the run, the window as shown
// and the busiest offscreen picture are saved as PNGs, the right way up, in logs\ (vk_10501_window_10s.png,
// vk_10501_target_10s.png ...; the same names every run, so they never pile up). PS2X_10501_OFF=1: none
// port 10518 (12-19): OFF by default now; sho_pc.ini vulkanpicturetest=1 (PS2X_10518_ON=1) turns the pictures on
void shot10501(const char *what, unsigned fbo, const Target &t, const std::vector<uint8_t> &px)
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10501_OFF");
        const char *on = std::getenv("PS2X_10518_ON");
        const bool picOff = !(on && on[0] == '1');
        if (!picOff)
            say("port 10518: vulkanpicturetest=1: the window pictures (vk_10501_*.png) are saved at 10, 40 and 90 s");
        return (e && e[0] == '1') || picOff;
    }();
    const int secs = static_cast<int>((SDL_GetTicks() - g_d9999d.t0) / 1000);
    if (off || (!(secs >= 10 && secs < 12) && !(secs >= 40 && secs < 42) && !(secs >= 90 && secs < 92)))
        return;
    const int w = static_cast<int>(t.w), h = static_cast<int>(t.h);
    std::vector<uint8_t> out(px.size());
    const bool bgra = t.colorFormat == VK_FORMAT_B8G8R8A8_UNORM || t.colorFormat == VK_FORMAT_B8G8R8A8_SRGB;
    for (int y = 0; y < h; ++y)
    {
        // the window reads top row first (Vulkan's order); an offscreen picture bottom row first (OpenGL's)
        const uint8_t *src = px.data() + static_cast<size_t>(t.window ? y : h - 1 - y) * w * 4;
        uint8_t *dst = out.data() + static_cast<size_t>(y) * w * 4;
        for (int x = 0; x < w; ++x)
        {
            dst[x * 4 + 0] = src[x * 4 + (bgra ? 2 : 0)];
            dst[x * 4 + 1] = src[x * 4 + 1];
            dst[x * 4 + 2] = src[x * 4 + (bgra ? 0 : 2)];
            dst[x * 4 + 3] = 255;
        }
    }
    ps2x::gfx::Image img{};
    img.data = out.data();
    img.width = w;
    img.height = h;
    img.mipmaps = 1;
    img.format = ps2x::gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    const std::string name = ::ps2xUserDir() + "logs/vk_10501_" + (fbo == 0 ? "window_" : "target_") + std::to_string(secs < 40 ? 10 : secs < 90 ? 40 : 90) + "s.png";
    const bool ok = ps2x::gfx::ExportImage(img, name.c_str());
    say("port 10501: %s %u (%dx%d) saved as %s%s", what, fbo, w, h, name.c_str(), ok ? "" : " (FAILED)");
}
void pixels9999d(const char *what, unsigned fbo)
{
    const Target t = targetOf(fbo);
    if (!t.color || !t.w || !t.h)
        return;
    std::vector<uint8_t> px(static_cast<size_t>(t.w) * t.h * 4);
    if (!gfxvk8502::readRegion(t.color, t.window ? nullptr : (t.colorTex ? &t.colorTex->img : nullptr), t.window, 0, 0, 0, 0, static_cast<int>(t.w), static_cast<int>(t.h), 4, px.data()))
    {
        say("port 9999d: %s %u: couldn't read it back", what, fbo);
        return;
    }
    size_t lit = 0;
    double sum[4] = {0, 0, 0, 0};
    for (size_t i = 0; i < px.size(); i += 4)
    {
        if (px[i] > 8 || px[i + 1] > 8 || px[i + 2] > 8)
            ++lit;
        for (int k = 0; k < 4; ++k)
            sum[k] += px[i + k];
    }
    const double n = static_cast<double>(px.size() / 4);
    say("port 9999d: %s %u (%ux%u, format %d): %llu of %.0f pixels not black, mean %.0f %.0f %.0f alpha %.0f", what, fbo, t.w, t.h,
        static_cast<int>(t.colorFormat), static_cast<unsigned long long>(lit), n, sum[0] / n, sum[1] / n, sum[2] / n, sum[3] / n);
    shot10501(what, fbo, t, px);
}
void report9999d()
{
    if (!diag9999d())
        return;
    Diag9999d &d = g_d9999d;
    ++d.presents;
    const uint64_t now = SDL_GetTicks();
    if (now - d.lastLog < 1000)
        return;
    d.lastLog = now;
    std::string line;
    unsigned busiest = 0;
    int most = -1;
    for (const auto &[fbo, c] : d.perTarget)
    {
        const Target t = targetOf(fbo);
        char b[200];
        std::snprintf(b, sizeof b, " | %u%s %ux%u: base %d, layer %d, clears %d, out(prog/count %d, pass %d, pipeline %d), blits in %d", fbo,
                      fbo == 0 ? " window" : "", t.w, t.h, c[0], c[1], c[2], c[3], c[4], c[5], c[6]);
        line += b;
        if (fbo != 0 && c[0] + c[1] > most)
            most = c[0] + c[1], busiest = fbo;
    }
    say("port 9999d: %.1f s, %d presents%s", (now - d.t0) / 1000.0, d.presents, line.c_str());
    d.perTarget.clear();
    d.presents = 0;
    d.dumped = false;
    d.meshDumped = false; // (port 9999g)
    const double secs = (now - d.t0) / 1000.0;
    static const double kShots9999g[] = {2.0, 5.0, 10.0, 20.0, 40.0, 60.0, 90.0}; // (port 9999g)
    if (d.shots < 7 && secs >= kShots9999g[d.shots])
    {
        ++d.shots;
        pixels9999d("window", 0);
        if (busiest)
            pixels9999d("busiest offscreen target", busiest);
    }
}

void present()
{
    if (!S.on)
        return;
    if (!vk::inFrame())
        ensureFrame(); // (a frame with nothing drawn still goes to the window)
    if (!vk::inFrame())
        return;
    report9999d(); // (port 9999d)
    endPass();
    layoutWindow(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    const uint64_t t10505 = SDL_GetTicksNS();
    vk::endFrame();
    frame10505End(static_cast<double>(SDL_GetTicksNS() - t10505) / 1e6); // (port 10505)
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

// builds p from the two stages' texts (port 8503: shared by the drawing layer's link and glLinkProgram)
bool linkInto(Prog *p, const std::string &vsCode, const std::string &fsCode, const std::vector<std::pair<std::string, int>> &attribs)
{
    std::string log;
    if (!ps2x::glgpu::compileProgram(vsCode, fsCode, attribs, p->p, log))
    {
        p->log = log;
        say("a shader didn't build: %s", log.c_str());
        return false;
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
    p->sets[1] = setLayout(std::max(p->p.vs.numUniformBuffers, p->p.vs.uniformSize ? 1u : 0u), VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_VERTEX_BIT);
    p->sets[2] = setLayout(static_cast<uint32_t>(p->p.fs.samplers.size()), VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT);
    p->sets[3] = setLayout(std::max(p->p.fs.numUniformBuffers, p->p.fs.uniformSize ? 1u : 0u), VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_FRAGMENT_BIT);
    for (const auto *st : {&p->p.vs, &p->p.fs}) // port 8503: the uniform blocks, each name once (OpenGL's block indices)
        for (const ps2x::glgpu::UBlock &b : st->blocks)
            if (std::find(p->blockNames.begin(), p->blockNames.end(), b.name) == p->blockNames.end())
            {
                p->blockNames.push_back(b.name);
                p->blockBinding.push_back(b.glBinding >= 0 ? b.glBinding : 0);
            }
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
    p->linked = true;
    { // port 9999k: the program's shaders' code as a number (FNV-1a over both SPIR-V codes) and its pipelines made ahead
        uint64_t h = 1469598103934665603ull;
        for (const auto *code : {&p->p.vs.spirv, &p->p.fs.spirv})
        {
            const auto *b = reinterpret_cast<const uint8_t *>(code->data());
            for (size_t i = 0; i < code->size() * sizeof((*code)[0]); ++i)
                h = (h ^ b[i]) * 1099511628211ull;
            h = (h ^ 0xFFu) * 1099511628211ull;
        }
        p->src9999k = h;
        if (dyn9999m() && vk::gpl10529()) // port 10529: its shaders built now (the warm-up), once
            shaders10529(*p, true);
        ahead9999k(*p);
    }
    return true;
}

unsigned link(unsigned vsId, unsigned fsId)
{
    auto vs = S.shaders.find(vsId), fs = S.shaders.find(fsId);
    if (vs == S.shaders.end() || fs == S.shaders.end())
        return 0;
    auto p = std::make_unique<Prog>();
    const std::vector<std::pair<std::string, int>> attribs = {{"vertexPosition", 0}, {"vertexTexCoord", 1}, {"vertexNormal", 2}, {"vertexColor", 3},
                                                             {"vertexTangent", 4}, {"vertexTexCoord2", 5}, {"vertexBoneIds", 7}, {"vertexBoneWeights", 8}};
    if (!linkInto(p.get(), vs->second.code, fs->second.code, attribs))
        return 0;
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
    if (auto fn = shared8502<F2u8502>("glBindFramebuffer")) // port 8502 (one context: the same framebuffer numbers)
        fn(static_cast<unsigned>(glTarget), fboId);
}
unsigned boundFramebuffer() { return S.drawFbo; }

void blit(int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, int glMask, bool linear)
{
    count9999d(S.drawFbo, 6); // (port 9999d)
    if (!ensureFrame())
        return;
    Target src = targetOf(S.readFbo), dst = targetOf(S.drawFbo);
    { // port 9999n (LOG ONLY): the first picture copies
        static int n9999n = 0;
        if (n9999n < 80 && !std::getenv("PS2X_9999N_OFF"))
        {
            ++n9999n;
            say("port 9999n: copy %u (%ux%u%s%s) -> %u (%ux%u%s%s): (%d,%d)-(%d,%d) -> (%d,%d)-(%d,%d) mask 0x%x %s",
                S.readFbo, src.w, src.h, src.window ? " window" : "", src.color ? "" : " NO COLOUR", S.drawFbo, dst.w, dst.h,
                dst.window ? " window" : "", dst.color ? "" : " NO COLOUR", sx0, sy0, sx1, sy1, dx0, dy0, dx1, dy1, glMask, linear ? "smooth" : "nearest");
        }
    }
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
        f.vkCmdBlitImage(c, src.color, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst.color, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b,
                         linear ? VK_FILTER_LINEAR : VK_FILTER_NEAREST); // (port 8502: GL_LINEAR blits)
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

// ---- state. port 8502: while the game's OpenGL drawing goes through the shared base (8503), the drawing layer's
// state changes go into the base's OpenGL state too: one state, as one OpenGL context (ps2x_librw_draw.cpp puts back
// what it found, and each base draw hands its state to the drawing layer's next draws)
void capShared8502(unsigned cap, bool on)
{
    if (auto fn = shared8502<F1u8502>(on ? "glEnable" : "glDisable"))
        fn(cap);
}
void viewport(int x, int y, int w, int h)
{
    S.vpX = x, S.vpY = y, S.vpW = w, S.vpH = h;
    if (auto fn = shared8502<void (*)(int, int, int, int)>("glViewport"))
        fn(x, y, w, h);
}
void blend(bool on) { S.blend = on, capShared8502(0x0BE2, on); }
void depthTest(bool on) { S.depthTest = on, capShared8502(0x0B71, on); }
void depthMask(bool on)
{
    S.depthWrite = on;
    if (auto fn = shared8502<void (*)(unsigned char)>("glDepthMask"))
        fn(on ? 1 : 0);
}
void depthFunc(int glFunc)
{
    S.depthFunc = glFunc;
    if (auto fn = shared8502<F1u8502>("glDepthFunc"))
        fn(static_cast<unsigned>(glFunc));
}
void cull(bool on) { S.cull = on, capShared8502(0x0B44, on); }
void cullFace(int glFace)
{
    S.cullFace = glFace;
    if (auto fn = shared8502<F1u8502>("glCullFace"))
        fn(static_cast<unsigned>(glFace));
}
void colorMask(bool r, bool g, bool b, bool a)
{
    S.colorMask = static_cast<uint8_t>((r ? 1 : 0) | (g ? 2 : 0) | (b ? 4 : 0) | (a ? 8 : 0));
    if (auto fn = shared8502<void (*)(unsigned char, unsigned char, unsigned char, unsigned char)>("glColorMask"))
        fn(r, g, b, a);
}
void blendFunc(int src, int dst) { blendFuncSeparate(src, dst, src, dst); }
void blendFuncSeparate(int srcRgb, int dstRgb, int srcA, int dstA)
{
    S.src = srcRgb, S.dst = dstRgb, S.srcA = srcA, S.dstA = dstA;
    if (auto fn = shared8502<F4u8502>("glBlendFuncSeparate"))
        fn(static_cast<unsigned>(srcRgb), static_cast<unsigned>(dstRgb), static_cast<unsigned>(srcA), static_cast<unsigned>(dstA));
}
void blendEquation(int eq) { blendEquationSeparate(eq, eq); }
void blendEquationSeparate(int eqRgb, int eqA)
{
    S.eq = eqRgb, S.eqA = eqA;
    if (auto fn = shared8502<F2u8502>("glBlendEquationSeparate"))
        fn(static_cast<unsigned>(eqRgb), static_cast<unsigned>(eqA));
}
void clearColor(float r, float g, float b, float a)
{
    S.clear[0] = r, S.clear[1] = g, S.clear[2] = b, S.clear[3] = a;
    if (auto fn = shared8502<void (*)(float, float, float, float)>("glClearColor"))
        fn(r, g, b, a);
}

// port 9999i (12-18: native VULKAN in play: only the film grain; 9999g/h: the levels and models drawn into the
// 3D picture with depth test LEQUAL, given the right values, yet the picture stays black): the drawing layer kept its
// own copy of the state (S), taken from the base only at each base draw. ps2x_librw_draw.cpp puts back what it found
// after its draws (depth writes on again ...) through the base, which the drawing layer didn't see: its next clear
// read depth writes off from the last base draw (the window copy) and left the 3D picture's depth uncleared (never
// cleared, so nothing passed the depth test), and its draws could take other stale state. On OpenGL there is one
// state; now the drawing layer takes the base's state (and its bound framebuffer) before each of its clears and
// draws. PS2X_9999I_OFF=1: as before
void syncShared9999i()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_9999I_OFF");
        return e && e[0] == '1';
    }();
    if (!g_shared8502 || off)
        return;
    gfxvk8502::takeState(pxrGlState());
    S.drawFbo = pxrGlDrawTarget();
}

void clear(bool color, bool depth)
{
    if (!ensureFrame())
        return;
    syncShared9999i(); // (port 9999i)
    beginPass();
    if (!S.passOpen)
        return;
    const Target t = targetOf(S.drawFbo);
    count9999d(S.drawFbo, 2); // (port 9999d)
    // port 10504 (12-18, native VULKAN: "STATUS ... just doesn't have the in-game picture"): the STATUS still is the
    // game picture copied into its own target, then its alpha alone set to 128 (colour mask alpha only, clear 0 0 0 128,
    // ps2_runtime's 4833 stills). Vulkan's clears write every colour, so the picture was wiped black. A clear with some
    // colours masked is now drawn as a triangle with that mask (as the shared base's clears already were, clearByDraw),
    // and the drawing layer's state is put back after it. PS2X_10504_OFF=1: cleared whole, as before
    static const bool off10504 = [] {
        const char *e = std::getenv("PS2X_10504_OFF");
        return e && e[0] == '1';
    }();
    if (color && t.color && S.colorMask && S.colorMask != 0xF && !off10504)
    {
        PxrState st{};
        st.blend = S.blend, st.depthTest = S.depthTest, st.depthWrite = S.depthWrite, st.cull = S.cull;
        st.cullFace = S.cullFace, st.depthFunc = S.depthFunc;
        st.src = S.src, st.dst = S.dst, st.srcA = S.srcA, st.dstA = S.dstA, st.eq = S.eq, st.eqA = S.eqA;
        st.colorMask = S.colorMask, st.frontCW = S.frontCW;
        st.scissorTest = S.scissorOn, st.scissor[0] = S.scX, st.scissor[1] = S.scY, st.scissor[2] = S.scW, st.scissor[3] = S.scH;
        st.polyOffset = S.polyOffset, st.polyFactor = S.polyFactor, st.polyUnits = S.polyUnits;
        st.viewport[0] = S.vpX, st.viewport[1] = S.vpY, st.viewport[2] = S.vpW, st.viewport[3] = S.vpH;
        const PxrState keep = st;
        const unsigned keepFbo = S.drawFbo;
        float rgba[4];
        for (int i = 0; i < 4; ++i)
            rgba[i] = std::clamp(S.clear[i], 0.0f, 1.0f);
        static int s_logs10504 = 0;
        if (s_logs10504++ < 8)
            say("port 10504: a clear of target %u with colour mask %x (%.2f %.2f %.2f %.2f) drawn with the mask", keepFbo, S.colorMask, rgba[0], rgba[1], rgba[2], rgba[3]);
        gfxvk8502::clearByDraw(keepFbo, &st, rgba, 0, 1.0f);
        gfxvk8502::takeState(&keep);
        S.drawFbo = keepFbo;
        color = false; // (the depth part, if asked, below)
        beginPass();
        if (!S.passOpen)
            return;
    }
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
    syncShared9999i(); // (port 9999i)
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
    syncShared9999i(); // (port 9999i)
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

// ================================================================ port 8502: the shared renderer base's Vulkan side
// (ps2x_render.h). What the game's OpenGL drawing asks for (through 8503's OpenGL front end, ps2x_render_glapi.c) and
// what drawing code written against the base asks for, on the same objects as the drawing layer above: textures,
// framebuffers and programs share their numbers with it (one context, as in OpenGL). Buffers are kept as OpenGL keeps
// them (a CPU copy too) and put on the GPU before the frame's drawing; one changed again after a draw of the same
// frame read it is read from a copy in the frame's stream (up to 1 MB) or gets a new GPU copy, so the frame never
// waits. Textures: uploads before the frame's drawing, or in order inside the frame once the frame has used them.
namespace
{
namespace gfxvk8502
{
using namespace ps2x::gfxvk;

// port 10500: a texture's PxrFormat from its picture's format (a drawing-layer texture has none of its own: glapi
// took each one as RGBA8, so a float picture's format read back as 0 (2160 / 2161) and a copy took it for 8-bit)
int pxrOfVk10500(VkFormat f)
{
    switch (f)
    {
    case VK_FORMAT_R8G8B8A8_UNORM: return PXR_RGBA8;
    case VK_FORMAT_R8_UNORM: return PXR_R8;
    case VK_FORMAT_R8G8_UNORM: return PXR_RG8;
    case VK_FORMAT_R8_UINT: return PXR_R8_WHOLE;
    case VK_FORMAT_R16_SFLOAT: return PXR_R16F;
    case VK_FORMAT_R32_SFLOAT: return PXR_R32F;
    case VK_FORMAT_R16G16B16A16_SFLOAT: return PXR_RGBA16F;
    case VK_FORMAT_R32G32B32A32_SFLOAT: return PXR_RGBA32F;
    case VK_FORMAT_D32_SFLOAT: return PXR_DEPTH;
    default: return 0;
    }
}
VkFormat vkFormatOf(int pf)
{
    switch (pf)
    {
    case PXR_R8:
    case PXR_R8_WHOLE: return VK_FORMAT_R8_UNORM; // (whole numbers: read as 6632's rewrite reads them, never filtered)
    case PXR_RG8: return VK_FORMAT_R8G8_UNORM;
    case PXR_R16F: return VK_FORMAT_R16_SFLOAT;
    case PXR_R32F: return VK_FORMAT_R32_SFLOAT;
    case PXR_RGBA16F: return VK_FORMAT_R16G16B16A16_SFLOAT;
    case PXR_RGBA32F: return VK_FORMAT_R32G32B32A32_SFLOAT;
    case PXR_DEPTH:
    case PXR_DEPTH24: return kDepthFormat;
    default: return VK_FORMAT_R8G8B8A8_UNORM;
    }
}
int levelsFor(int w, int h)
{
    int n = 1;
    while ((w >> n) > 0 || (h >> n) > 0)
        ++n;
    return n;
}
// the view a draw reads (the texture's swizzle; else the image's own)
void remakeView(Tex &t)
{
    if (t.view && t.view != t.img.view)
    {
        struct V
        {
            VkImageView v;
        };
        vk::later([](void *a) { f.vkDestroyImageView(vk::device(), static_cast<V *>(a)->v, nullptr), delete static_cast<V *>(a); }, new V{t.view});
    }
    t.view = VK_NULL_HANDLE;
    const bool ident = t.swz.r == VK_COMPONENT_SWIZZLE_IDENTITY && t.swz.g == VK_COMPONENT_SWIZZLE_IDENTITY && t.swz.b == VK_COMPONENT_SWIZZLE_IDENTITY &&
                       t.swz.a == VK_COMPONENT_SWIZZLE_IDENTITY;
    if (ident || !t.img.image || t.depth)
        return;
    VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    vi.image = t.img.image;
    vi.viewType = t.img.arrayed ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
    vi.format = t.img.format;
    vi.components = t.swz;
    vi.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, t.img.levels, 0, t.img.layers};
    f.vkCreateImageView(vk::device(), &vi, nullptr, &t.view);
}
// a texture's pixels changed at (level, layer, rect): before the frame's drawing, or in order in the frame once the
// frame has read or drawn it
void putPixels(Tex &t, int level, int layer, int x, int y, int w, int h, const void *px)
{
    const size_t bytes = static_cast<size_t>(w) * h * static_cast<size_t>(pxrFormatBytes(t.pxrFormat));
    if (vk::inFrame() && t.usedFrame == vk::frameNumber())
    {
        endPass();
        const vk::Slice s = vk::stream(bytes, 16);
        if (!s.ptr)
            return;
        std::memcpy(s.ptr, px, bytes);
        vk::transition(vk::cmd(), t.img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        VkBufferImageCopy r{};
        r.bufferOffset = s.offset;
        r.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, static_cast<uint32_t>(level), static_cast<uint32_t>(layer), 1};
        r.imageOffset = {x, y, 0};
        r.imageExtent = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1};
        f.vkCmdCopyBufferToImage(vk::cmd(), s.buffer, t.img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
        vk::transition(vk::cmd(), t.img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        return;
    }
    vk::uploadImage(t.img, static_cast<uint32_t>(level), x, y, static_cast<uint32_t>(w), static_cast<uint32_t>(h), px, bytes, static_cast<uint32_t>(layer));
}
// copies a region of an image (one level / layer) to memory we can read, and waits for it
bool readRegion(VkImage image, vk::Image *tracked, bool window, int level, int layer, int x, int y, int w, int h, int bpp, uint8_t *out)
{
    if (!ensureFrame() || w <= 0 || h <= 0)
        return false;
    vk::Buffer buf;
    const VkDeviceSize size = static_cast<VkDeviceSize>(w) * h * static_cast<VkDeviceSize>(bpp);
    if (!vk::makeBuffer(buf, size, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true))
        return false;
    endPass();
    const VkCommandBuffer c = vk::cmd();
    if (tracked)
        vk::transition(c, *tracked, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    else if (window)
        layoutWindow(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    VkBufferImageCopy r{};
    r.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, static_cast<uint32_t>(level), static_cast<uint32_t>(layer), 1};
    r.imageOffset = {x, y, 0};
    r.imageExtent = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1};
    f.vkCmdCopyImageToBuffer(c, image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buf.buffer, 1, &r);
    vk::flushFrame();
    std::memcpy(out, buf.mem.mapped, size);
    vk::freeBuffer(buf);
    return true;
}

// ---- buffers
State::PBuf *pbufOf(unsigned id)
{
    auto it = S.pbufs.find(id);
    return it == S.pbufs.end() ? nullptr : &it->second;
}
constexpr size_t kStreamWhole = 1u << 20;
// where a draw reads buffer b from this frame
// port 10503 (12-18, native VULKAN on the Ally's AMD chip: "straight up until about half of the screen then it
// flips"; 10502's log: the right numbers, but the window quad's last corner read its picture place as 0 0). Each vertex
// input gets its own binding, started at the input's offset into the buffer (texcoords: 28 of a 36-byte vertex). AMD
// counts what a binding may read in WHOLE vertices from there (216 - 28 = 188 bytes = 5 vertices of 36), so the 6th
// vertex's texcoord counted as outside the buffer and read 0 (the spec allows the read; other drivers do it). A buffer's
// GPU copy now has 4 KB spare at its end (more than any stride), so every input's last vertex is whole. For every GPU.
// PS2X_10503_OFF=1: as before (exact size)
size_t pad10503()
{
    static const size_t pad = [] {
        const char *e = std::getenv("PS2X_10503_OFF");
        return e && e[0] == '1' ? static_cast<size_t>(0) : static_cast<size_t>(4096);
    }();
    return pad;
}
bool resolve(State::PBuf &b, VkBuffer &buf, VkDeviceSize &base)
{
    if (b.data.empty())
        return false;
    const uint64_t fr = vk::frameNumber();
    if (b.hi > b.lo)
    {
        if (b.usedFrame == fr && b.data.size() <= kStreamWhole) // (changed after this frame drew from it: a copy in the frame)
        {
            if (!(b.sliceFrame == fr && b.sliceFresh))
            {
                b.slice = vk::stream(b.data.size() + pad10503(), 256); // (port 10503: spare at the end too)
                if (!b.slice.ptr)
                    return false;
                std::memcpy(b.slice.ptr, b.data.data(), b.data.size());
                b.sliceFrame = fr;
                b.sliceFresh = true;
            }
            buf = b.slice.buffer;
            base = b.slice.offset;
            return true;
        }
        if (b.usedFrame == fr || !b.gpu.buffer || b.gpu.size < b.data.size() + pad10503()) // (a new GPU copy: earlier draws keep the old)
        {
            vk::freeBuffer(b.gpu);
            if (!vk::makeBuffer(b.gpu, b.data.size() + pad10503(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                                false))
                return false;
            b.lo = 0, b.hi = b.data.size();
        }
        vk::uploadBuffer(b.gpu, b.lo, b.data.data() + b.lo, b.hi - b.lo); // (before the frame's drawing)
        b.lo = SIZE_MAX, b.hi = 0;
        b.sliceFresh = false;
    }
    if (b.sliceFrame == fr && b.sliceFresh) // (this frame reads its stream copy, which has the latest bytes)
    {
        buf = b.slice.buffer;
        base = b.slice.offset;
        return true;
    }
    b.usedFrame = fr;
    buf = b.gpu.buffer;
    base = 0;
    return buf != VK_NULL_HANDLE;
}
PxrBuf bufCreate()
{
    const unsigned id = S.nextPBuf++;
    S.pbufs[id] = State::PBuf{};
    return id;
}
void bufData(PxrBuf id, size_t bytes, const void *data)
{
    State::PBuf *b = pbufOf(id);
    if (!b)
        return;
    if (bytes != b->data.size() && b->gpu.buffer) // (another size: a new GPU copy when next drawn)
        vk::freeBuffer(b->gpu);
    b->data.assign(bytes, 0);
    if (data && bytes)
        std::memcpy(b->data.data(), data, bytes);
    b->lo = 0, b->hi = bytes;
    b->sliceFresh = false;
}
void bufSubData(PxrBuf id, size_t off, size_t bytes, const void *data)
{
    State::PBuf *b = pbufOf(id);
    if (!b || !data || off + bytes > b->data.size())
        return;
    std::memcpy(b->data.data() + off, data, bytes);
    b->lo = std::min(b->lo, off), b->hi = std::max(b->hi, off + bytes);
    b->sliceFresh = false;
}
void bufDelete(PxrBuf id)
{
    auto it = S.pbufs.find(id);
    if (it == S.pbufs.end())
        return;
    vk::freeBuffer(it->second.gpu);
    S.pbufs.erase(it);
}

// ---- textures
PxrTex texCreate()
{
    if (!S.on)
        return 0;
    const unsigned id = S.nextTex++;
    Tex t;
    t.minF = kNearestMipLinear; // (OpenGL's starting values)
    t.magF = kLinear;
    t.maxLevel = 1000;
    S.tex[id] = t;
    return id;
}
void texImage(PxrTex id, int format, int w, int h, int layers, int levels)
{
    Tex *t = texOf(id);
    if (!t || w <= 0 || h <= 0)
        return;
    if (levels <= 0)
        levels = levelsFor(w, h);
    const bool depth = format == PXR_DEPTH || format == PXR_DEPTH24;
    const bool same = t->img.image && t->pxrFormat == format && t->w == w && t->h == h && t->layers == layers;
    if (same && static_cast<int>(t->img.levels) == levels)
        return;
    const VkFormat vf = vkFormatOf(format);
    VkImageUsageFlags use = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    use |= depth ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    vk::Image n;
    vk::vramSkip10509(true); // (port 10509: the OpenGL front end counts these itself)
    const bool made = vk::makeImage(n, vf, static_cast<uint32_t>(w), static_cast<uint32_t>(h), static_cast<uint32_t>(levels), use, static_cast<uint32_t>(layers));
    vk::vramSkip10509(false);
    if (!made)
        return;
    if (same && levels > static_cast<int>(t->img.levels) && ensureFrame()) // (room for more levels: the ones given are kept)
    {
        endPass();
        const VkCommandBuffer c = vk::cmd();
        vk::transition(c, t->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
        vk::transition(c, n, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        std::vector<VkImageCopy> rs;
        for (uint32_t l = 0; l < t->img.levels; ++l)
        {
            VkImageCopy r{};
            r.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, l, 0, t->img.layers};
            r.dstSubresource = r.srcSubresource;
            r.extent = {std::max(1u, t->img.width >> l), std::max(1u, t->img.height >> l), 1};
            rs.push_back(r);
        }
        f.vkCmdCopyImage(c, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, n.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, static_cast<uint32_t>(rs.size()),
                         rs.data());
        vk::transition(c, n, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        t->usedFrame = vk::frameNumber();
    }
    if (S.passOpen && (S.passColor == t->img.image || S.passDepth == t->img.image))
        endPass();
    const VkImageView keepView = t->view;
    t->view = VK_NULL_HANDLE;
    if (keepView && keepView != t->img.view)
    {
        struct V
        {
            VkImageView v;
        };
        vk::later([](void *a) { f.vkDestroyImageView(vk::device(), static_cast<V *>(a)->v, nullptr), delete static_cast<V *>(a); }, new V{keepView});
    }
    vk::freeImage(t->img);
    t->img = n;
    t->pxrFormat = format;
    t->w = w, t->h = h, t->layers = layers;
    t->depth = depth;
    t->isInt = format == PXR_R8_WHOLE;
    remakeView(*t);
    auto fb = g_feedback.find(id);
    if (fb != g_feedback.end())
    {
        vk::freeImage(fb->second);
        g_feedback.erase(fb);
    }
}
void texUpload(PxrTex id, int level, int layer, int x, int y, int w, int h, const void *px)
{
    Tex *t = texOf(id);
    if (!t || !t->img.image || !px || w <= 0 || h <= 0 || t->depth || level >= static_cast<int>(t->img.levels) || layer >= static_cast<int>(t->img.layers))
        return;
    putPixels(*t, level, layer, x, y, w, h, px);
}
void texParams(PxrTex id, int minF, int magF, int wrapS, int wrapT, int maxLevel, float aniso, float lodBias)
{
    Tex *t = texOf(id);
    if (!t)
        return;
    t->minF = minF, t->magF = magF, t->wrapS = wrapS, t->wrapT = wrapT, t->maxLevel = maxLevel;
    t->aniso = aniso, t->lodBias = lodBias;
}
void texSwizzle(PxrTex id, const int rgba[4])
{
    Tex *t = texOf(id);
    if (!t)
        return;
    auto one = [](int g, VkComponentSwizzle self) {
        switch (g)
        {
        case 0x1903: return self == VK_COMPONENT_SWIZZLE_R ? VK_COMPONENT_SWIZZLE_IDENTITY : VK_COMPONENT_SWIZZLE_R; // RED
        case 0x1904: return self == VK_COMPONENT_SWIZZLE_G ? VK_COMPONENT_SWIZZLE_IDENTITY : VK_COMPONENT_SWIZZLE_G;
        case 0x1905: return self == VK_COMPONENT_SWIZZLE_B ? VK_COMPONENT_SWIZZLE_IDENTITY : VK_COMPONENT_SWIZZLE_B;
        case 0x1906: return self == VK_COMPONENT_SWIZZLE_A ? VK_COMPONENT_SWIZZLE_IDENTITY : VK_COMPONENT_SWIZZLE_A;
        case 0: return VK_COMPONENT_SWIZZLE_ZERO;
        case 1: return VK_COMPONENT_SWIZZLE_ONE;
        default: return VK_COMPONENT_SWIZZLE_IDENTITY;
        }
    };
    t->swz = {one(rgba[0], VK_COMPONENT_SWIZZLE_R), one(rgba[1], VK_COMPONENT_SWIZZLE_G), one(rgba[2], VK_COMPONENT_SWIZZLE_B), one(rgba[3], VK_COMPONENT_SWIZZLE_A)};
    remakeView(*t);
}
void texMipmaps(PxrTex id)
{
    Tex *t = texOf(id);
    if (!t || !t->img.image || t->img.levels < 2 || t->img.arrayed || t->depth)
        return;
    const VkImageView v = t->view; // (generateMipmaps keeps the image: the view stays right)
    generateMipmaps(id);
    t->view = v;
}
int texRead(PxrTex id, int level, int layer, int x, int y, int w, int h, void *out)
{
    Tex *t = texOf(id);
    if (!t || !t->img.image || t->depth)
        return 0;
    return readRegion(t->img.image, &t->img, false, level, layer, x, y, w, h, pxrFormatBytes(t->pxrFormat ? t->pxrFormat : PXR_RGBA8), static_cast<uint8_t *>(out)) ? 1 : 0;
}
void texCopyFromTarget(PxrTex id, int level, int layer, int dx, int dy, PxrTarget src, int sx, int sy, int w, int h)
{
    Tex *t = texOf(id);
    if (!t || !t->img.image || !ensureFrame())
        return;
    Target s = targetOf(src);
    if (!s.color)
        return;
    // (clipped to the source, as OpenGL reads nothing outside it)
    const int x0 = std::max(sx, 0), y0 = std::max(sy, 0);
    const int cw = std::min(w - (x0 - sx), static_cast<int>(s.w) - x0), ch = std::min(h - (y0 - sy), static_cast<int>(s.h) - y0);
    if (cw <= 0 || ch <= 0)
        return;
    dx += x0 - sx, dy += y0 - sy;
    endPass();
    const VkCommandBuffer c = vk::cmd();
    if (s.window)
        layoutWindow(VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    else
        vk::transition(c, s.colorTex->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    vk::transition(c, t->img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    if (!s.window && s.colorFormat == t->img.format)
    {
        VkImageCopy r{};
        r.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        r.srcOffset = {x0, y0, 0};
        r.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, static_cast<uint32_t>(level), static_cast<uint32_t>(layer), 1};
        r.dstOffset = {dx, dy, 0};
        r.extent = {static_cast<uint32_t>(cw), static_cast<uint32_t>(ch), 1};
        f.vkCmdCopyImage(c, s.color, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
    }
    else // (the window: top row first, so turned over to OpenGL's rows; or another format: drawn across)
    {
        VkImageBlit b{};
        b.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        if (s.window)
        {
            b.srcOffsets[0] = {x0, static_cast<int>(s.h) - y0, 0};
            b.srcOffsets[1] = {x0 + cw, static_cast<int>(s.h) - y0 - ch, 1};
        }
        else
        {
            b.srcOffsets[0] = {x0, y0, 0};
            b.srcOffsets[1] = {x0 + cw, y0 + ch, 1};
        }
        b.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, static_cast<uint32_t>(level), static_cast<uint32_t>(layer), 1};
        b.dstOffsets[0] = {dx, dy, 0};
        b.dstOffsets[1] = {dx + cw, dy + ch, 1};
        f.vkCmdBlitImage(c, s.color, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, t->img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b, VK_FILTER_NEAREST);
    }
    vk::transition(c, t->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    t->usedFrame = vk::frameNumber();
    if (s.colorTex)
        s.colorTex->usedFrame = vk::frameNumber();
}
void texCopy(PxrTex srcId, int srcLevel, int sx, int sy, int sLayer, PxrTex dstId, int dstLevel, int dx, int dy, int dLayer, int w, int h, int layers)
{
    Tex *s = texOf(srcId), *d = texOf(dstId);
    if (!s || !d || !s->img.image || !d->img.image || s == d || w <= 0 || h <= 0 || layers <= 0 || !ensureFrame())
        return;
    endPass();
    const VkCommandBuffer c = vk::cmd();
    vk::transition(c, s->img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    vk::transition(c, d->img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkImageCopy r{};
    const VkImageAspectFlags asp = s->depth ? VK_IMAGE_ASPECT_DEPTH_BIT : VK_IMAGE_ASPECT_COLOR_BIT;
    r.srcSubresource = {asp, static_cast<uint32_t>(srcLevel), static_cast<uint32_t>(sLayer), static_cast<uint32_t>(layers)};
    r.srcOffset = {sx, sy, 0};
    r.dstSubresource = {asp, static_cast<uint32_t>(dstLevel), static_cast<uint32_t>(dLayer), static_cast<uint32_t>(layers)};
    r.dstOffset = {dx, dy, 0};
    r.extent = {static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1};
    f.vkCmdCopyImage(c, s->img.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, d->img.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &r);
    vk::transition(c, d->img, s->depth ? VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    s->usedFrame = d->usedFrame = vk::frameNumber();
}
void texDelete(PxrTex id) { deleteTexture(id); }
void texInfo(PxrTex id, int *format, int *w, int *h, int *layers, int *levels)
{
    const Tex *t = texOf(id);
    if (format)
        *format = t ? (t->pxrFormat || off10500() ? t->pxrFormat : pxrOfVk10500(t->img.format)) : 0;
    if (w)
        *w = t ? t->w : 0;
    if (h)
        *h = t ? t->h : 0;
    if (layers)
        *layers = t ? t->layers : 0;
    if (levels)
        *levels = t ? static_cast<int>(t->img.levels) : 0;
}

// ---- targets
PxrTarget targetCreate() { return loadFramebuffer(); }
void targetAttach(PxrTarget id, PxrTex color, PxrTex depth)
{
    auto it = S.fbo.find(id);
    if (it == S.fbo.end())
        return;
    if (S.passOpen && S.passFbo == id)
        endPass();
    if (color != PXR_KEEP)
        it->second.color = color;
    if (depth != PXR_KEEP)
    {
        it->second.depth = depth;
        it->second.depthIsRb = false;
    }
}
void targetDelete(PxrTarget id)
{
    auto it = S.fbo.find(id);
    if (it == S.fbo.end())
        return;
    if (S.passOpen && S.passFbo == id)
        endPass();
    S.fbo.erase(it); // (its textures are the caller's: kept, unlike unloadFramebuffer)
    if (S.drawFbo == id)
        S.drawFbo = 0;
    if (S.readFbo == id)
        S.readFbo = 0;
}
void targetInfo(PxrTarget id, int *w, int *h, int *colorFormat, int *hasDepth)
{
    *w = *h = *colorFormat = *hasDepth = 0;
    if (!S.on)
        return;
    const Target t = targetOf(id);
    *w = static_cast<int>(t.w), *h = static_cast<int>(t.h);
    if (t.window)
        *colorFormat = PXR_RGBA8;
    else if (t.colorTex)
        *colorFormat = t.colorTex->pxrFormat ? t.colorTex->pxrFormat
                       : t.colorTex->img.format == VK_FORMAT_R32G32B32A32_SFLOAT ? PXR_RGBA32F
                       : t.colorTex->img.format == VK_FORMAT_R16G16B16A16_SFLOAT ? PXR_RGBA16F
                                                                                  : PXR_RGBA8;
    *hasDepth = t.depth != VK_NULL_HANDLE;
}
void takeState(const PxrState *s) // (the base's state is the one state: the drawing layer reads it too, as in OpenGL)
{
    S.blend = s->blend, S.depthTest = s->depthTest, S.depthWrite = s->depthWrite, S.cull = s->cull;
    S.cullFace = s->cullFace, S.depthFunc = s->depthFunc;
    S.src = s->src, S.dst = s->dst, S.srcA = s->srcA, S.dstA = s->dstA, S.eq = s->eq, S.eqA = s->eqA;
    S.colorMask = s->colorMask;
    S.frontCW = s->frontCW;
    S.scissorOn = s->scissorTest;
    S.scX = s->scissor[0], S.scY = s->scissor[1], S.scW = s->scissor[2], S.scH = s->scissor[3];
    S.polyOffset = s->polyOffset;
    S.polyFactor = s->polyFactor, S.polyUnits = s->polyUnits;
    S.vpX = s->viewport[0], S.vpY = s->viewport[1], S.vpW = s->viewport[2], S.vpH = s->viewport[3];
}
void drawFor(PxrTarget f, const PxrState *s, const PxrDraw *d);
// a clear with some colours masked off (Vulkan's clears write every colour): a triangle over the target, drawn with
// the colour mask (6628's way on SDL_GPU)
void clearByDraw(PxrTarget fb, const PxrState *s, const float rgba[4], int depth, float z)
{
    if (!S.clearProg)
    {
        S.clearProg = S.nextShader++;
        auto p = std::make_unique<Prog>();
        const char *vs = "#version 330\nuniform float uZ8502;\nvoid main()\n{\n    gl_Position = vec4(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0, uZ8502 * 2.0 - 1.0, 1.0);\n}\n";
        const char *fs = "#version 330\nuniform vec4 uColor8502;\nout vec4 o8502;\nvoid main()\n{\n    o8502 = uColor8502;\n}\n";
        if (!linkInto(p.get(), vs, fs, {}))
            return;
        S.progs[S.clearProg] = std::move(p);
    }
    Prog *p = progOf(S.clearProg);
    if (!p)
        return;
    writeUniform(*p, uniformLocation(S.clearProg, "uZ8502"), 1, 1, &z, 1, ps2x::glgpu::UKind::Float);
    writeUniform(*p, uniformLocation(S.clearProg, "uColor8502"), 4, 1, rgba, 1, ps2x::glgpu::UKind::Float);
    PxrState st = *s;
    st.blend = 0, st.cull = 0, st.polyOffset = 0;
    st.depthTest = depth ? 1 : 0;
    st.depthFunc = kAlways;
    st.depthWrite = depth ? 1 : 0;
    int w = 0, h = 0, cf = 0, hd = 0;
    targetInfo(fb, &w, &h, &cf, &hd);
    st.viewport[0] = st.viewport[1] = 0, st.viewport[2] = w, st.viewport[3] = h;
    PxrAttrib none[PXR_ATTRIBS] = {};
    PxrDraw d{};
    d.prog = S.clearProg;
    d.mode = 4; // TRIANGLES
    d.count = 3;
    d.attribs = none;
    drawFor(fb, &st, &d);
}
void clearTarget(PxrTarget fb, const PxrState *s, int color, const float rgba[4], int depth, float z)
{
    if (!ensureFrame())
        return;
    if (color && s->colorMask != 0xF)
    {
        clearByDraw(fb, s, rgba, depth && s->depthWrite, z);
        return;
    }
    takeState(s);
    S.drawFbo = fb;
    beginPass();
    if (!S.passOpen)
        return;
    const Target t = targetOf(fb);
    count9999d(fb, 2); // (port 9999d)
    VkClearAttachment a[2]{};
    uint32_t n = 0;
    if (color && t.color)
    {
        a[n].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        for (int i = 0; i < 4; ++i)
            a[n].clearValue.color.float32[i] = t.colorFormat == VK_FORMAT_R8G8B8A8_UNORM || t.window ? std::clamp(rgba[i], 0.0f, 1.0f) : rgba[i];
        ++n;
    }
    if (depth && t.depth)
    {
        a[n].aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        a[n].clearValue.depthStencil = {std::clamp(z, 0.0f, 1.0f), 0};
        ++n;
    }
    if (!n)
        return;
    // inside the scissor box when the scissor test is on (rows from the bottom; the window is top row first)
    int x0 = 0, y0 = 0, x1 = static_cast<int>(t.w), y1 = static_cast<int>(t.h);
    if (s->scissorTest)
    {
        x0 = std::max(x0, s->scissor[0]), x1 = std::min(x1, s->scissor[0] + s->scissor[2]);
        y0 = std::max(y0, s->scissor[1]), y1 = std::min(y1, s->scissor[1] + s->scissor[3]);
        if (t.window)
        {
            const int a0 = static_cast<int>(t.h) - y1, a1 = static_cast<int>(t.h) - y0;
            y0 = a0, y1 = a1;
        }
    }
    if (x1 <= x0 || y1 <= y0)
        return;
    VkClearRect r{};
    r.rect = {{x0, y0}, {static_cast<uint32_t>(x1 - x0), static_cast<uint32_t>(y1 - y0)}};
    r.layerCount = 1;
    f.vkCmdClearAttachments(vk::cmd(), n, a, 1, &r);
}
void blitTargets(PxrTarget src, PxrTarget dst, const int s[4], const int d[4], int color, int depth, int linear)
{
    count9999d(dst, 6); // (port 9999d)
    const unsigned rf = S.readFbo, df = S.drawFbo;
    S.readFbo = src, S.drawFbo = dst;
    blit(s[0], s[1], s[2], s[3], d[0], d[1], d[2], d[3], (color ? kColorBit : 0) | (depth ? kDepthBit : 0), linear != 0);
    S.readFbo = rf, S.drawFbo = df;
}
int readPixels(PxrTarget fb, int x, int y, int w, int h, void *out)
{
    // port 10514: the whole window read between frames (after the swap: F12 screenshot, a test's picture) gives the
    // picture just shown, as the drawing layer's own read (gfxvk::readScreen) did, not the next frame's empty one
    if (fb == 0 && !vk::inFrame() && x == 0 && y == 0 && w == static_cast<int>(vk::windowExtent().width) &&
        h == static_cast<int>(vk::windowExtent().height))
    {
        unsigned char *px = ps2x::gfxvk::readScreen(w, h);
        if (!px)
            return 0;
        std::memcpy(out, px, static_cast<size_t>(w) * h * 4);
        std::free(px);
        return 1;
    }
    if (!ensureFrame())
        return 0;
    Target t = targetOf(fb);
    if (!t.color)
        return 0;
    // (clipped to the picture; pixels outside stay as they were)
    const int x0 = std::max(x, 0), y0 = std::max(y, 0);
    const int cw = std::min(w - (x0 - x), static_cast<int>(t.w) - x0), ch = std::min(h - (y0 - y), static_cast<int>(t.h) - y0);
    if (cw <= 0 || ch <= 0)
        return 1;
    int cf = 0, ww = 0, hh = 0, hd = 0;
    targetInfo(fb, &ww, &hh, &cf, &hd);
    const int bpp = pxrFormatBytes(cf);
    std::vector<uint8_t> g(static_cast<size_t>(cw) * ch * static_cast<size_t>(bpp));
    if (t.window)
    {
        // the window picture is top row first: rows (h - y0 - ch) .. (h - y0), turned over, BGRA made RGBA
        if (!readRegion(t.color, nullptr, true, 0, 0, x0, static_cast<int>(t.h) - y0 - ch, cw, ch, 4, g.data()))
            return 0;
        const bool bgra = vk::windowFormat() == VK_FORMAT_B8G8R8A8_UNORM || vk::windowFormat() == VK_FORMAT_B8G8R8A8_SRGB;
        for (int r = 0; r < ch; ++r)
        {
            const uint8_t *sr = &g[static_cast<size_t>(ch - 1 - r) * cw * 4];
            uint8_t *dr = static_cast<uint8_t *>(out) + (static_cast<size_t>(r + y0 - y) * w + static_cast<size_t>(x0 - x)) * 4;
            for (int i = 0; i < cw; ++i)
            {
                dr[i * 4 + 0] = sr[i * 4 + (bgra ? 2 : 0)];
                dr[i * 4 + 1] = sr[i * 4 + 1];
                dr[i * 4 + 2] = sr[i * 4 + (bgra ? 0 : 2)];
                dr[i * 4 + 3] = sr[i * 4 + 3];
            }
        }
        return 1;
    }
    if (!readRegion(t.color, &t.colorTex->img, false, 0, 0, x0, y0, cw, ch, bpp, g.data()))
        return 0;
    for (int r = 0; r < ch; ++r)
        std::memcpy(static_cast<uint8_t *>(out) + (static_cast<size_t>(r + y0 - y) * w + static_cast<size_t>(x0 - x)) * bpp, &g[static_cast<size_t>(r) * cw * bpp],
                    static_cast<size_t>(cw) * bpp);
    return 1;
}

// ---- programs
PxrProg progCreate()
{
    if (!S.on)
        return 0;
    const unsigned id = S.nextShader++;
    S.progs[id] = std::make_unique<Prog>();
    return id;
}
int progLink(PxrProg id, const char *vs, const char *fs, const char *const *names, const int *locs, int n)
{
    auto it = S.progs.find(id);
    if (it == S.progs.end())
        return 0;
    if (it->second->linked || it->second->layout) // (linked again: made anew)
    {
        destroyProg(*it->second);
        it->second = std::make_unique<Prog>();
    }
    std::vector<std::pair<std::string, int>> attribs;
    for (int i = 0; i < n; ++i)
        attribs.push_back({names[i], locs[i]});
    return linkInto(it->second.get(), vs ? vs : "", fs ? fs : "", attribs) ? 1 : 0;
}
const char *progLog(PxrProg id)
{
    const Prog *p = progOf(id);
    return p ? p->log.c_str() : "";
}
uint32_t uniformType(const ps2x::glgpu::UMember &m)
{
    using ps2x::glgpu::UKind;
    if (m.matrixStride)
        return m.columns == 4 ? 0x8B5C : m.columns == 3 ? 0x8B5B : 0x8B5A;
    static const uint32_t fl[] = {0x1406, 0x8B50, 0x8B51, 0x8B52}, in[] = {0x1404, 0x8B53, 0x8B54, 0x8B55}, ui[] = {0x1405, 0x8DC6, 0x8DC7, 0x8DC8},
                          bo[] = {0x8B56, 0x8B57, 0x8B58, 0x8B59};
    const int k = std::clamp(static_cast<int>(m.rows), 1, 4) - 1;
    return m.kind == UKind::Int ? in[k] : m.kind == UKind::UInt ? ui[k] : m.kind == UKind::Bool ? bo[k] : fl[k];
}
void putName(const std::string &s, char *name, int max)
{
    if (!name || max <= 0)
        return;
    const size_t k = std::min(s.size(), static_cast<size_t>(max - 1));
    std::memcpy(name, s.data(), k);
    name[k] = 0;
}
int progUniformInfo(PxrProg id, int index, char *name, int max, int *size, uint32_t *type)
{
    const Prog *p = progOf(id);
    if (!p || !p->linked || index < 0 || index >= static_cast<int>(p->entries.size()))
        return 0;
    const UEntry &e = p->entries[static_cast<size_t>(index)];
    uint32_t t = 0x1406;
    if (e.fsSampler >= 0 || e.vsSampler >= 0)
    {
        const ps2x::glgpu::Stage &st = e.fsSampler >= 0 ? p->p.fs : p->p.vs;
        const size_t slot = static_cast<size_t>(e.fsSampler >= 0 ? e.fsSampler : e.vsSampler);
        const bool arr = slot < st.samplerIsArr9951.size() && st.samplerIsArr9951[slot];
        const bool isInt = slot < st.samplerIsInt.size() && st.samplerIsInt[slot];
        t = arr ? 0x8DC1 /* SAMPLER_2D_ARRAY */ : isInt ? 0x8DD2 /* UNSIGNED_INT_SAMPLER_2D */ : 0x8B5E /* SAMPLER_2D */;
    }
    else if (e.vs >= 0)
        t = uniformType(p->p.vs.members[static_cast<size_t>(e.vs)]);
    else if (e.fs >= 0)
        t = uniformType(p->p.fs.members[static_cast<size_t>(e.fs)]);
    *size = static_cast<int>(e.arraySize);
    *type = t;
    putName(e.arraySize > 1 ? e.name + "[0]" : e.name, name, max);
    return 1;
}
int progAttribInfo(PxrProg id, int index, char *name, int max, int *size, uint32_t *type)
{
    const Prog *p = progOf(id);
    if (!p || !p->linked || index < 0 || index >= static_cast<int>(p->p.inputs.size()))
        return 0;
    *size = 1;
    *type = 0x8B52; // (FLOAT_VEC4, as SDL_GPU's layer says)
    putName(p->p.inputs[static_cast<size_t>(index)].first, name, max);
    return 1;
}
void progDelete(PxrProg id)
{
    if (id == S.program)
        S.program = 0;
    deleteProgram(id);
}
int uniformLoc(PxrProg id, const char *name)
{
    const Prog *p = progOf(id);
    return p && p->linked ? uniformLocation(id, name) : -1;
}
int attribLoc(PxrProg id, const char *name)
{
    const Prog *p = progOf(id);
    return p && p->linked ? attribLocation(id, name) : -1;
}
void setUniform(PxrProg id, int loc, int kind, int comps, int cols, int count, const void *v)
{
    Prog *p = progOf(id);
    if (!p || !p->linked)
        return;
    using ps2x::glgpu::UKind;
    writeUniform(*p, loc, comps, cols, v, count, kind == PXR_INT ? UKind::Int : kind == PXR_UINT ? UKind::UInt : UKind::Float);
}
void getUniform(PxrProg id, int location, void *out)
{
    const Prog *p = progOf(id);
    if (!p || !p->linked || location < 0)
        return;
    const int ei = location >> 8, elem = location & 0xFF;
    if (ei >= static_cast<int>(p->entries.size()))
        return;
    const UEntry &e = p->entries[static_cast<size_t>(ei)];
    if (e.fsSampler >= 0 || e.vsSampler >= 0)
    {
        const int unit = e.fsSampler >= 0 ? p->fsUnit[static_cast<size_t>(e.fsSampler)] : p->vsUnit[static_cast<size_t>(e.vsSampler)];
        std::memcpy(out, &unit, 4);
        return;
    }
    const std::vector<uint8_t> &blk = e.vs >= 0 ? p->vsBlock : p->fsBlock;
    const ps2x::glgpu::UMember &m = e.vs >= 0 ? p->p.vs.members[static_cast<size_t>(e.vs)] : p->p.fs.members[static_cast<size_t>(e.fs)];
    const uint32_t base = m.offset + static_cast<uint32_t>(elem) * m.arrayStride;
    auto *o = static_cast<uint8_t *>(out);
    for (uint32_t c = 0; c < m.columns; ++c)
    {
        const uint32_t at = base + (m.matrixStride ? c * m.matrixStride : 0);
        if (at + m.rows * 4 <= blk.size())
            std::memcpy(o + c * m.rows * 4, blk.data() + at, m.rows * 4);
    }
}
int blockIndex(PxrProg id, const char *name)
{
    const Prog *p = progOf(id);
    if (!p || !name)
        return -1;
    for (size_t i = 0; i < p->blockNames.size(); ++i)
        if (p->blockNames[i] == name)
            return static_cast<int>(i);
    return -1;
}
void blockBinding(PxrProg id, int index, int binding)
{
    Prog *p = progOf(id);
    if (p && index >= 0 && index < static_cast<int>(p->blockBinding.size()))
        p->blockBinding[static_cast<size_t>(index)] = binding;
}

// ---- draws
VkFormat vertexFormat(uint16_t type, int size, bool norm)
{
    size = std::clamp(size, 1, 4);
    static const VkFormat fl[] = {VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32B32_SFLOAT, VK_FORMAT_R32G32B32A32_SFLOAT};
    static const VkFormat hf[] = {VK_FORMAT_R16_SFLOAT, VK_FORMAT_R16G16_SFLOAT, VK_FORMAT_R16G16B16_SFLOAT, VK_FORMAT_R16G16B16A16_SFLOAT};
    static const VkFormat ubn[] = {VK_FORMAT_R8_UNORM, VK_FORMAT_R8G8_UNORM, VK_FORMAT_R8G8B8_UNORM, VK_FORMAT_R8G8B8A8_UNORM};
    static const VkFormat ubs[] = {VK_FORMAT_R8_USCALED, VK_FORMAT_R8G8_USCALED, VK_FORMAT_R8G8B8_USCALED, VK_FORMAT_R8G8B8A8_USCALED};
    static const VkFormat sbn[] = {VK_FORMAT_R8_SNORM, VK_FORMAT_R8G8_SNORM, VK_FORMAT_R8G8B8_SNORM, VK_FORMAT_R8G8B8A8_SNORM};
    static const VkFormat sbs[] = {VK_FORMAT_R8_SSCALED, VK_FORMAT_R8G8_SSCALED, VK_FORMAT_R8G8B8_SSCALED, VK_FORMAT_R8G8B8A8_SSCALED};
    static const VkFormat usn[] = {VK_FORMAT_R16_UNORM, VK_FORMAT_R16G16_UNORM, VK_FORMAT_R16G16B16_UNORM, VK_FORMAT_R16G16B16A16_UNORM};
    static const VkFormat uss[] = {VK_FORMAT_R16_USCALED, VK_FORMAT_R16G16_USCALED, VK_FORMAT_R16G16B16_USCALED, VK_FORMAT_R16G16B16A16_USCALED};
    static const VkFormat ssn[] = {VK_FORMAT_R16_SNORM, VK_FORMAT_R16G16_SNORM, VK_FORMAT_R16G16B16_SNORM, VK_FORMAT_R16G16B16A16_SNORM};
    static const VkFormat sss[] = {VK_FORMAT_R16_SSCALED, VK_FORMAT_R16G16_SSCALED, VK_FORMAT_R16G16B16_SSCALED, VK_FORMAT_R16G16B16A16_SSCALED};
    const VkFormat *t = fl;
    switch (type)
    {
    case 0x1401: t = norm ? ubn : ubs; break; // UNSIGNED_BYTE
    case 0x1400: t = norm ? sbn : sbs; break; // BYTE
    case 0x1403: t = norm ? usn : uss; break; // UNSIGNED_SHORT
    case 0x1402: t = norm ? ssn : sss; break; // SHORT
    case 0x140B: t = hf; break;               // HALF_FLOAT
    case 0x1406: t = fl; break;               // FLOAT
    default: sayOnce("port 8502: a vertex input of 32-bit whole numbers (read as floats)"); break;
    }
    VkFormat want = t[size - 1];
    // a 3-part 8 / 16-bit format the GPU can't read vertices in: read as 4 parts (the 4th is the next byte, not 1)
    static std::unordered_map<int, bool> canRead;
    auto it = canRead.find(want);
    if (it == canRead.end())
    {
        VkFormatProperties fp{};
        f.vkGetPhysicalDeviceFormatProperties(vk::physicalDevice(), want, &fp);
        it = canRead.emplace(want, (fp.bufferFeatures & VK_FORMAT_FEATURE_VERTEX_BUFFER_BIT) != 0).first;
    }
    if (!it->second && size == 3)
    {
        sayOnce("port 8502: a 3-part vertex input the GPU can't read is read as 4 parts");
        return t[3];
    }
    return want;
}
uint32_t typeBytes(uint16_t type)
{
    switch (type)
    {
    case 0x1400: case 0x1401: return 1;
    case 0x1402: case 0x1403: case 0x140B: return 2;
    default: return 4;
    }
}
VkPrimitiveTopology topologyOf(uint32_t mode, bool &ok)
{
    ok = true;
    switch (mode)
    {
    case 0: return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    case 1: return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
    case 3: return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
    case 5: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
    case 6: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
    case 4: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    default: ok = false; return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    }
}
// port 9999h (log only; 12-18: native VULKAN in play shows only the film grain, the 3D target mean 8 8 8): the
// mesh draw's values as its program holds them (each uniform's first values, each texture's unit and size) and the
// first values of each uniform block's buffer, to see what the lit draws are given (matrices, lights, fog)
void uniforms9999h(const Prog &p, const PxrDraw *d)
{
    std::string line;
    char b[256];
    for (size_t i = 0; i < p.entries.size() && line.size() < 6000; ++i)
    {
        const UEntry &e = p.entries[i];
        if (e.fsSampler >= 0 || e.vsSampler >= 0)
        {
            const int unit = e.fsSampler >= 0 ? p.fsUnit[static_cast<size_t>(e.fsSampler)] : p.vsUnit[static_cast<size_t>(e.vsSampler)];
            const unsigned id = d->units && unit >= 0 && unit < PXR_UNITS ? d->units[unit] : 0;
            int tf = 0, tw = 0, th = 0, tl = 0, tv = 0;
            texInfo(id, &tf, &tw, &th, &tl, &tv);
            std::snprintf(b, sizeof b, " %s=unit %d tex %u %dx%d;", e.name.c_str(), unit, id, tw, th);
            line += b;
            continue;
        }
        const ps2x::glgpu::UMember &m = e.vs >= 0 ? p.p.vs.members[static_cast<size_t>(e.vs)] : p.p.fs.members[static_cast<size_t>(e.fs)];
        float v[16] = {};
        getUniform(d->prog, static_cast<int>(i << 8), v);
        const int n = std::min(16, static_cast<int>(m.rows * m.columns));
        std::snprintf(b, sizeof b, " %s%s=", e.name.c_str(), e.arraySize > 1 ? "[0]" : "");
        line += b;
        for (int k = 0; k < n; ++k)
        {
            std::snprintf(b, sizeof b, k ? ",%.3g" : "%.3g", v[k]);
            line += b;
        }
        line += ";";
    }
    say("port 9999h: prog %u values:%s", d->prog, line.c_str());
    line.clear();
    for (size_t k = 0; k < p.blockNames.size(); ++k)
    {
        const int bind = k < p.blockBinding.size() ? p.blockBinding[k] : 0;
        const PxrUbo *u = d->ubos && bind >= 0 && bind < PXR_UBOS ? &d->ubos[bind] : nullptr;
        State::PBuf *pb = u && u->buf ? pbufOf(u->buf) : nullptr;
        std::snprintf(b, sizeof b, " %s (binding %d, buf %u, offset %llu, %llu bytes):", p.blockNames[k].c_str(), bind, u ? u->buf : 0u,
                      static_cast<unsigned long long>(u ? u->offset : 0), static_cast<unsigned long long>(pb ? pb->data.size() : 0));
        line += b;
        for (int j = 0; pb && j < 40; ++j)
        {
            const size_t at = (u ? u->offset : 0) + static_cast<size_t>(j) * 4;
            if (at + 4 > pb->data.size())
                break;
            float f4;
            std::memcpy(&f4, &pb->data[at], 4);
            std::snprintf(b, sizeof b, j ? ",%.3g" : "%.3g", f4);
            line += b;
        }
        line += ";";
    }
    say("port 9999h: prog %u blocks:%s", d->prog, line.c_str());
}

void drawFor(PxrTarget fb, const PxrState *s, const PxrDraw *d)
{
    if (!ensureFrame())
        return;
    Prog *p = progOf(d->prog);
    if (!p || !p->linked || d->count == 0)
    {
        count9999d(fb, 3); // (port 9999d)
        return;
    }
    bool topoOk = true;
    DrawArgs a;
    a.topo = topologyOf(d->mode, topoOk);
    if (!topoOk)
    {
        sayOnce("port 8502: a draw mode Vulkan hasn't (line loop / quads): not drawn");
        return;
    }
    takeState(s);
    S.drawFbo = fb;
    const bool mesh9999g = diag9999d() && !g_d9999d.meshDumped && s->depthTest && s->depthWrite; // port 9999g: a mesh's too
    if (mesh9999g || (diag9999d() && !g_d9999d.dumped && (fb == 0 || g_d9999d.perTarget[fb][0] == 0))) // port 9999d: one draw's state per target a second
    {
        if (mesh9999g)
            g_d9999d.meshDumped = true;
        else
            g_d9999d.dumped = fb == 0;
        const Target t = targetOf(fb);
        float v0[4] = {0, 0, 0, 0};
        const PxrAttrib &a0 = d->attribs[0];
        if (State::PBuf *b = a0.buf ? pbufOf(a0.buf) : nullptr)
        {
            size_t at = a0.offset + (d->index ? 0 : static_cast<size_t>(d->first) * (a0.stride ? a0.stride : 12));
            if (a0.type == 0x1406 && at + 12 <= b->data.size())
                std::memcpy(v0, &b->data[at], 12);
        }
        int tf = 0, tw = 0, th = 0, tl = 0, tv = 0;
        const unsigned u0 = d->units ? d->units[0] : 0;
        texInfo(u0, &tf, &tw, &th, &tl, &tv);
        say("port 9999d: draw into %u (%ux%u%s): prog %u mode %u count %u index %u; viewport %d %d %d %d scissor %d (%d %d %d %d); colours %x blend %d (%x %x) depth test %d func %x write %d cull %d; unit0 tex %u (%dx%d fmt %d); attrib0 buf %u type %x size %d: %.1f %.1f %.1f",
            fb, t.w, t.h, t.window ? " window" : "", d->prog, d->mode, d->count, d->index, s->viewport[0], s->viewport[1], s->viewport[2],
            s->viewport[3], s->scissorTest, s->scissor[0], s->scissor[1], s->scissor[2], s->scissor[3], s->colorMask, s->blend, s->src, s->dst,
            s->depthTest, s->depthFunc, s->depthWrite, s->cull, u0, tw, th, tf, a0.buf, a0.type, a0.size, v0[0], v0[1], v0[2]);
        if (mesh9999g)
            uniforms9999h(*p, d);
    }
    // vertex inputs, in the order of the program's inputs
    std::vector<In> in;
    in.reserve(p->p.inputs.size());
    for (const auto &[name, loc] : p->p.inputs)
    {
        (void)name;
        In x;
        const PxrAttrib *at = loc >= 0 && loc < PXR_ATTRIBS ? &d->attribs[loc] : nullptr;
        State::PBuf *b = at && at->buf ? pbufOf(at->buf) : nullptr;
        VkBuffer vb = VK_NULL_HANDLE;
        VkDeviceSize base = 0;
        if (b && resolve(*b, vb, base))
        {
            x.buf = vb;
            x.off = base + at->offset;
            x.fmt = vertexFormat(at->type, at->size, at->norm != 0);
            x.stride = at->stride ? at->stride : typeBytes(at->type) * at->size;
        }
        else // (no array: every vertex reads the input's value)
        {
            const vk::Slice v = vk::stream(16, 16);
            if (!v.ptr)
                return;
            static const float none[4] = {0, 0, 0, 1};
            std::memcpy(v.ptr, at ? at->value : none, 16);
            x.buf = v.buffer;
            x.off = v.offset;
            x.stride = 0;
            x.fmt = VK_FORMAT_R32G32B32A32_SFLOAT;
        }
        in.push_back(x);
    }
    a.first = d->first;
    a.count = d->count;
    if (d->index)
    {
        State::PBuf *ib = pbufOf(d->index);
        if (!ib)
            return;
        const uint32_t isz = d->indexType == 0x1405 ? 4 : d->indexType == 0x1403 ? 2 : 1;
        if (d->indexOffset + static_cast<size_t>(d->count) * isz > ib->data.size())
            return;
        if (isz == 1) // (8-bit indices: Vulkan may have none; made 16-bit in the frame's stream)
        {
            const vk::Slice v = vk::stream(static_cast<VkDeviceSize>(d->count) * 2, 4);
            if (!v.ptr)
                return;
            for (uint32_t i = 0; i < d->count; ++i)
                static_cast<uint16_t *>(v.ptr)[i] = ib->data[d->indexOffset + i];
            a.ib = v.buffer, a.ibOff = v.offset, a.ibType = VK_INDEX_TYPE_UINT16;
        }
        else
        {
            VkBuffer buf = VK_NULL_HANDLE;
            VkDeviceSize base = 0;
            if (!resolve(*ib, buf, base))
                return;
            a.ib = buf, a.ibOff = base + d->indexOffset, a.ibType = isz == 4 ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16;
        }
        a.first = 0;
    }
    auto unitTex = [&](int unit, bool arr) -> unsigned {
        if (unit < 0 || unit >= PXR_UNITS)
            return 0;
        return arr ? (d->arrays ? d->arrays[unit] : 0) : (d->units ? d->units[unit] : 0);
    };
    // a program's uniform block: the buffer on its binding point (glUniformBlockBinding / its layout(binding))
    auto block = [&](bool, const ps2x::glgpu::UBlock &bl, VkDescriptorBufferInfo &out) -> bool {
        if (!d->ubos)
            return false;
        int binding = bl.glBinding >= 0 ? bl.glBinding : 0;
        for (size_t i = 0; i < p->blockNames.size(); ++i)
            if (p->blockNames[i] == bl.name)
                binding = p->blockBinding[i];
        if (binding < 0 || binding >= PXR_UBOS || !d->ubos[binding].buf)
            return false;
        State::PBuf *b = pbufOf(d->ubos[binding].buf);
        VkBuffer buf = VK_NULL_HANDLE;
        VkDeviceSize base = 0;
        if (!b || !resolve(*b, buf, base) || d->ubos[binding].offset >= b->data.size())
            return false;
        const size_t left = b->data.size() - d->ubos[binding].offset;
        size_t range = d->ubos[binding].size ? d->ubos[binding].size : left;
        range = std::min(range, left);
        if (range < bl.size)
            sayOnce("port 8502: a uniform block bound smaller than the shader's block");
        out = {buf, base + d->ubos[binding].offset, range};
        return true;
    };
    drawCore(*p, a, in, unitTex, block, true);
}
void finishAll()
{
    if (S.on && vk::inFrame())
    {
        endPass();
        vk::flushFrame();
    }
}

// port 10500: the base's queries (above, beside the passes)
uint32_t queryCreate()
{
    if (off10500())
        return 0;
    uint32_t id = 0;
    if (!Q9.freeIds.empty())
    {
        id = Q9.freeIds.back();
        Q9.freeIds.pop_back();
    }
    else
    {
        Q9.q.emplace_back();
        id = static_cast<uint32_t>(Q9.q.size());
    }
    Query10500 &q = Q9.q[id - 1];
    const uint32_t gen = q.gen + 1;
    q = Query10500{};
    q.alive = true;
    q.gen = gen;
    return id;
}
void queryEnd(uint32_t id)
{
    if (Q9.active != id)
        return;
    segClose10500();
    Q9.active = 0;
    Query10500 *q = query10500(id);
    if (q && q->open == 0)
        q->ready = true; // (no pass while it was open: nothing drawn, 0)
}
void queryDelete(uint32_t id)
{
    Query10500 *q = query10500(id);
    if (!q)
        return;
    queryEnd(id);
    q->alive = false;
    ++q->gen;
    Q9.freeIds.push_back(id);
}
void queryBegin(uint32_t id)
{
    Query10500 *q = query10500(id);
    if (!q)
        return;
    if (Q9.active)
        queryEnd(Q9.active);
    ++q->gen;
    q->ready = false;
    q->value = 0;
    q->open = 0;
    Q9.active = id;
    if (S.passOpen)
        segOpen10500();
}
void queryTimestamp(uint32_t id)
{
    Query10500 *q = query10500(id);
    if (!q || !ensureFrame() || !Q9.made)
        return;
    ++q->gen;
    q->ready = false;
    q->value = 0;
    Pool10500 &p = Q9.pool[vk::frameSlot()];
    if (!p.ts || p.tsUse.size() >= kTs10500)
    {
        q->open = 0;
        q->ready = true;
        return;
    }
    const uint32_t at = static_cast<uint32_t>(p.tsUse.size());
    p.tsUse.push_back({id, q->gen});
    f.vkCmdWriteTimestamp(vk::cmd(), VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, p.ts, at);
    q->open = 1;
}
int queryResult(uint32_t id, uint64_t *value)
{
    const Query10500 *q = query10500(id);
    if (!q)
        return -1;
    if (!q->ready)
        return 0;
    if (value)
        *value = q->value;
    return 1;
}

PxrBackend g_backend = {"Vulkan", bufCreate, bufData, bufSubData, bufDelete, texCreate, texImage, texUpload, texParams, texSwizzle,
                        texMipmaps, texRead, texCopyFromTarget, texCopy, texDelete, texInfo, targetCreate, targetAttach, targetDelete,
                        targetInfo, clearTarget, blitTargets, readPixels, progCreate, progLink, progLog, progUniformInfo, progAttribInfo,
                        progDelete, uniformLoc, attribLoc, setUniform, getUniform, blockIndex, blockBinding, drawFor, finishAll, 0, 0.0f,
                        queryCreate, queryDelete, queryBegin, queryEnd, queryTimestamp, queryResult}; // (port 10500: queries)
} // namespace gfxvk8502
} // namespace

extern "C" const PxrBackend *pxrVulkan(void)
{
    if (!S.on)
        return nullptr;
    g_shared8502 = true; // (asked for: the game's OpenGL drawing goes through the base from now)
    gfxvk8502::g_backend.maxTextureSize = static_cast<int>(vk::properties().limits.maxImageDimension2D);
    gfxvk8502::g_backend.maxAnisotropy = vk::properties().limits.maxSamplerAnisotropy;
    return &gfxvk8502::g_backend;
}
