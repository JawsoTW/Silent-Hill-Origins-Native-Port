/* port 10513 (12-18: "do the rest in cloud while I sleep": OpenGL, DirectX 9 and Vulkan all under the shared
 * renderer base): RENDERER DIRECTX 9 as the base's own backend, straight on Direct3D 9Ex. The game's drawing (the
 * drawing layer, librw, ps2x_librw_draw.cpp, the universal calls) goes through the base's OpenGL front end
 * (ps2x_render_glapi.c), as on OPENGL (10510) and native VULKAN, and lands here: no OpenGL layer on SDL_GPU's calls and
 * no SDL_GPU layer on Direct3D 9 in between any more (6622 / 6650 drew DIRECTX 9 as OpenGL -> SDL_GPU -> Direct3D 9).
 *
 * Written as plain C as far as Direct3D 9 (COM objects) and the shader tools (glslang, SPIRV-Cross: C++) let it: no
 * classes of its own, no templates, the objects in plain tables.
 *
 *  - Pictures keep OpenGL's row order: row k of a texture or target IS OpenGL's row k (row 0 = the bottom). The
 *    shaders already turn y over (6620's wrapper, for SDL_GPU), which on Direct3D 9 puts OpenGL's bottom row at the
 *    target's row 0, so uploads, read backs, copies, viewports and scissor boxes need no turning at all; the window
 *    is a target of our own, turned over once into the back buffer at present (as 6650 did).
 *  - Shaders: GLSL 330 -> SPIR-V (glslang, 6620) -> HLSL shader model 3 (SPIRV-Cross, 6650 / 6651 / 6652) ->
 *    vs_3_0 / ps_3_0 (d3dcompiler_47.dll, kept on disk by 6650 as gs_shaders\sm3_<hash>.bin). Loose uniforms are kept
 *    as each stage's std140 block (as 6620 lays it out) and put into the float registers at a draw when changed.
 *  - Texture arrays: none on Direct3D 9. The joined draws use port 9952's atlas instead (ps2x_librw_draw.cpp checks
 *    pxrD3d9On10513 as it checks DIRECTX 9 on SDL_GPU); an array made anyway is kept as its layer 0 (log once).
 *  - Off switch: PS2X_10513_OFF=1: DIRECTX 9 as before (OpenGL on SDL_GPU on Direct3D 9, 6622 / 6650). */
#include "../native/ps2x_render.h"

#if defined(_WIN32) && defined(PS2X_GLGPU) /* (built in every build; DIRECTX 9 needs 6650's shader tools) */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <d3d9.h>
#ifndef D3DPRESENT_FORCEIMMEDIATE /* port 10523 (Direct3D 9Ex; some headers lack it) */
#define D3DPRESENT_FORCEIMMEDIATE 0x00000100L
#endif

#include "ps2x_glgpu_hlsl.h"
#include "ps2x_glgpu_shader.h"

#include <SDL3/SDL_filesystem.h> /* port 10520 */
#include <SDL3/SDL_timer.h>      /* port 10520 */
#include <cctype>                /* port 10520 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>           /* port 10520 */
#include <unordered_map>
#include <vector>

using ps2x::glgpu::Program;
using ps2x::glgpu::Sm3Info;
using ps2x::glgpu::Stage;
using ps2x::glgpu::UKind;
using ps2x::glgpu::UMember;

namespace
{
/* OpenGL numbers the base speaks */
enum
{
    E_POINTS = 0, E_LINES = 1, E_LINE_STRIP = 3, E_TRIANGLES = 4, E_TRIANGLE_STRIP = 5, E_TRIANGLE_FAN = 6,
    E_BYTE = 0x1400, E_UNSIGNED_BYTE = 0x1401, E_SHORT = 0x1402, E_UNSIGNED_SHORT = 0x1403, E_UNSIGNED_INT = 0x1405, E_FLOAT = 0x1406,
    E_HALF_FLOAT = 0x140B,
    E_NEAREST = 0x2600, E_LINEAR = 0x2601, E_NEAREST_MIPMAP_NEAREST = 0x2700, E_LINEAR_MIPMAP_NEAREST = 0x2701, E_NEAREST_MIPMAP_LINEAR = 0x2702,
    E_LINEAR_MIPMAP_LINEAR = 0x2703,
    E_REPEAT = 0x2901, E_CLAMP_TO_EDGE = 0x812F, E_MIRRORED_REPEAT = 0x8370, E_CLAMP_TO_BORDER = 0x812D,
    E_FRONT = 0x404, E_BACK = 0x405, E_FRONT_AND_BACK = 0x408,
    E_RED = 0x1903, E_GREEN = 0x1904, E_BLUE = 0x1905, E_ALPHA = 0x1906,
    E_VENDOR = 0x1F00, E_RENDERER = 0x1F01, E_VERSION = 0x1F02,
    E_FLOAT_VEC2 = 0x8B50, E_FLOAT_VEC3, E_FLOAT_VEC4, E_INT_VEC2, E_INT_VEC3, E_INT_VEC4, E_BOOL, E_BOOL_VEC2, E_BOOL_VEC3, E_BOOL_VEC4,
    E_FLOAT_MAT2, E_FLOAT_MAT3, E_FLOAT_MAT4, E_SAMPLER_2D = 0x8B5E,
    E_INT = 0x1404, E_UNSIGNED_INT_VEC2 = 0x8DC6, E_UNSIGNED_INT_VEC3, E_UNSIGNED_INT_VEC4, E_UNSIGNED_INT_SAMPLER_2D = 0x8DD2,
    E_SAMPLER_2D_ARRAY = 0x8DC1
};

const D3DFORMAT kIntz = (D3DFORMAT)MAKEFOURCC('I', 'N', 'T', 'Z');

template <class T> void rel(T *&p)
{
    if (p)
        p->Release();
    p = nullptr;
}

/* ---------------------------------------------------------------- objects */
struct Buf
{
    std::vector<uint8_t> bytes; /* the whole buffer (vertex data goes up when changed; indices made 16 / 32-bit) */
    IDirect3DVertexBuffer9 *vb = nullptr;
    uint32_t vbSize = 0;
    bool vbFresh = false;
    IDirect3DIndexBuffer9 *ib[2] = {nullptr, nullptr}; /* 16-bit, 32-bit */
    uint32_t ibSize[2] = {0, 0};
    bool ibFresh[2] = {false, false};
    long long vram = 0;
};
struct Tex
{
    IDirect3DTexture9 *tex = nullptr;
    IDirect3DSurface9 *depthSurf = nullptr; /* a depth target that can't be read (no INTZ) */
    std::vector<IDirect3DSurface9 *> levels;
    int format = 0, w = 0, h = 0, layers = 0, nLevels = 0;
    D3DFORMAT fmt = D3DFMT_UNKNOWN;
    bool made = false, rt = false;
    int swz[4] = {E_RED, E_GREEN, E_BLUE, E_ALPHA};
    bool swzSet = false;
    /* port 10517: the swizzle the pixels already in the texture were given (OpenGL sets it after the upload) */
    int baked[4] = {E_RED, E_GREEN, E_BLUE, E_ALPHA};
    bool hasPixels = false;
    /* sampler */
    DWORD minF = D3DTEXF_POINT, magF = D3DTEXF_LINEAR, mipF = D3DTEXF_LINEAR, addrU = D3DTADDRESS_WRAP, addrV = D3DTADDRESS_WRAP, aniso = 1;
    float lodBias = 0;
    long long vram = 0;
};
struct Target
{
    uint32_t color = 0, depth = 0;
};
struct UEntry
{
    std::string name;
    int vs = -1, fs = -1;
    int vsSampler = -1, fsSampler = -1;
    uint32_t arraySize = 1;
};
struct Prog
{
    bool linked = false;
    std::string log;
    Program p;
    IDirect3DVertexShader9 *vs = nullptr;
    IDirect3DPixelShader9 *ps = nullptr;
    Sm3Info vsInfo, psInfo;
    std::vector<UEntry> entries;
    std::vector<uint8_t> vsBlock, fsBlock;
    std::vector<int> vsUnit, fsUnit;     /* each sampler slot's texture unit */
    std::vector<int> vsSizeAt, fsSizeAt; /* port 6651: each sampler's ps2x9Size_ uniform (bytes into the block; -1 none) */
    uint64_t vsGen = 1, fsGen = 1;
    std::vector<float> vsRegs, psRegs;
    uint64_t vsRegsGen = 0, psRegsGen = 0;
    uint32_t inputMask = 0; /* vertex inputs by location */
    /* where the shader compiler really put each register (its constant table): the block's registers, 6650's half pixel
     * and 6652's viewport fix, each sampler slot's sampler (-1: none) */
    int vsBase = 0, psBase = 0, hpReg = -1, vpReg = -1;
    std::vector<int> vsSamp, psSamp;
    /* port 10520: a big pixel shader made in versions, one per setting it branches on (see pickVar10520) */
    struct Var10520
    {
        bool ok = false;
        IDirect3DPixelShader9 *ps = nullptr;
        Sm3Info info;
        int base = 0;
        std::vector<int> samp;
    };
    bool var10520 = false;
    std::string vsSrc10520, fsSrc10520, list10520;
    std::vector<std::pair<std::string, int>> attribs10520;
    std::vector<std::pair<std::string, uint32_t>> switches10520; /* (name, bytes into the pixel shader's block) */
    std::map<std::vector<int32_t>, Var10520> vars10520;
    const Var10520 *cur10520 = nullptr;
};
struct Query
{
    IDirect3DQuery9 *q = nullptr;
    int timestamp = 0;
};

struct Dev
{
    HMODULE dll = nullptr;
    IDirect3D9Ex *d3d = nullptr;
    IDirect3DDevice9Ex *dev = nullptr;
    HWND hwnd = nullptr;
    D3DPRESENT_PARAMETERS pp{};
    D3DCAPS9 caps{};
    D3DADAPTER_IDENTIFIER9 id{};
    bool intz = false;
    char vendor[64] = {}, renderer[600] = {};
    /* objects (id = index + 1) */
    std::vector<Buf *> bufs;
    std::vector<Tex *> texs;
    std::vector<Target *> targets;
    std::vector<Prog *> progs;
    std::vector<Query *> queries;
    /* the window: a target of our own (OpenGL's rows), turned over into the back buffer at present */
    Tex win, winDepth;
    IDirect3DSurface9 *back = nullptr;
    /* helpers */
    IDirect3DVertexShader9 *quadVs = nullptr;
    IDirect3DPixelShader9 *quadPs = nullptr, *fillPs = nullptr;
    IDirect3DVertexDeclaration9 *quadDecl = nullptr;
    IDirect3DTexture9 *black = nullptr;
    IDirect3DVertexBuffer9 *constVb = nullptr; /* vertex inputs with one value for every vertex (stride 0) */
    float constVals[PXR_ATTRIBS][4];
    bool constValid = false;
    IDirect3DIndexBuffer9 *byteIb = nullptr; /* 8-bit indices made 16-bit */
    uint32_t byteIbSize = 0;
    std::unordered_map<uint64_t, IDirect3DSurface9 *> stage; /* system-memory surfaces by format and size */
    /* port 10526: system-memory surfaces let go of, freed only some pictures later (with the picture count then) */
    std::vector<std::pair<IDirect3DSurface9 *, uint64_t>> stageOld10526;
    uint64_t presents10526 = 0;
    std::vector<std::pair<IUnknown *, uint64_t>> dead10530; // port 10530: textures / surfaces let go of, freed 3 pictures later
    std::unordered_map<uint64_t, IDirect3DSurface9 *> dummy; /* colour targets for depth-only targets */
    std::unordered_map<std::string, IDirect3DVertexDeclaration9 *> decls;
    IDirect3DQuery9 *freqQ = nullptr;
    uint64_t freq = 0;
    /* what is set on the device (so a draw only changes what differs) */
    DWORD rs[256];
    bool rsKnown[256];
    IDirect3DSurface9 *curRt = nullptr, *curDs = nullptr;
    int rtW = 1, rtH = 1;
    IDirect3DVertexShader9 *curVs = nullptr;
    IDirect3DPixelShader9 *curPs = nullptr;
    const Prog *regsProgVs = nullptr, *regsProgPs = nullptr;
    uint64_t regsGenVs = 0, regsGenPs = 0;
    IDirect3DVertexDeclaration9 *curDecl = nullptr;
    IDirect3DBaseTexture9 *curTex[20] = {};
    DWORD ss[20][14];
    bool ssKnown[20][14];
    D3DVIEWPORT9 curVp{};
    float vpConst[8] = {};
    bool vpConstKnown = false;
    const void *vpProg = nullptr;
    RECT curSc{};
    bool inScene = false;
    uint64_t unsupported = 0, failedDraws = 0;
    bool vsync = true;
};
Dev *D = nullptr;
int g_on10513 = 0;

void warnOnce(const char *what)
{
    static std::vector<std::string> said;
    for (const std::string &s : said)
        if (s == what)
            return;
    said.emplace_back(what);
    std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9: %s\n", what);
}
void failed(const char *what, HRESULT hr)
{
    char b[256];
    std::snprintf(b, sizeof b, "%s failed (0x%08lx)", what, (unsigned long)hr);
    warnOnce(b);
}

/* port 10528 (12-19, DIRECTX 9: the crash going to the pause / main menu stays after 10526; the dump shows only
 * NVIDIA's own thread, reading a freed object, while ours waits in PresentEx): a recorder of the last 256 steps this
 * backend took (textures made / freed, pictures bound, programs made, draws, presents), written to the log when the
 * program crashes, so the step the driver trips on can be named. Off unless PS2X_10528_ON=1 (dx9_crashlog_10528.bat) */
struct Rec10528
{
    const char *op;
    uint64_t a, b, c, d;
    uint32_t frame;
};
Rec10528 g_rec10528[256];
volatile long g_recN10528 = 0;
uint32_t g_frame10528 = 0;
bool on10528()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_10528_ON");
        return e && e[0] == '1';
    }();
    return on;
}
void rec10528(const char *op, uint64_t a = 0, uint64_t b = 0, uint64_t c = 0, uint64_t d = 0)
{
    if (!on10528())
        return;
    Rec10528 &r = g_rec10528[g_recN10528 & 255];
    r.op = op, r.a = a, r.b = b, r.c = c, r.d = d, r.frame = g_frame10528;
    g_recN10528 = g_recN10528 + 1;
}
LONG CALLBACK crash10528(EXCEPTION_POINTERS *ep)
{
    if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION)
        return EXCEPTION_CONTINUE_SEARCH;
    /* (up to 4 times: a driver may catch an early one itself; the last print before the crash is the one) */
    static volatile LONG times = 0;
    if (InterlockedIncrement(&times) > 4)
        return EXCEPTION_CONTINUE_SEARCH;
    const long n = g_recN10528;
    std::fprintf(stderr, "[gfx] port 10528: DIRECTX 9: an access violation at %p (thread %lu); the backend's last %ld steps, oldest first:\n",
                 ep->ExceptionRecord->ExceptionAddress, (unsigned long)GetCurrentThreadId(), n < 256 ? n : 256L);
    for (long i = n < 256 ? 0 : n - 256; i < n; ++i)
    {
        const Rec10528 &r = g_rec10528[i & 255];
        std::fprintf(stderr, "[gfx] port 10528: #%ld picture %u %s %llx %llx %llx %llx\n", i, r.frame, r.op ? r.op : "?",
                     (unsigned long long)r.a, (unsigned long long)r.b, (unsigned long long)r.c, (unsigned long long)r.d);
    }
    std::fflush(stderr);
    return EXCEPTION_CONTINUE_SEARCH;
}

/* Direct3D 9 draws only between BeginScene and EndScene (6654); copies, read backs and present want none open */
void sceneOn()
{
    if (D->inScene)
        return;
    if (SUCCEEDED(D->dev->BeginScene()))
        D->inScene = true;
}
void sceneOff()
{
    if (!D->inScene)
        return;
    D->dev->EndScene();
    D->inScene = false;
}

/* ---------------------------------------------------------------- the device's state, through the kept copy */
void forgetState()
{
    std::memset(D->rsKnown, 0, sizeof D->rsKnown);
    std::memset(D->ssKnown, 0, sizeof D->ssKnown);
    for (int i = 0; i < 20; ++i)
        D->curTex[i] = (IDirect3DBaseTexture9 *)(uintptr_t)1; /* (unknown) */
    D->curRt = D->curDs = (IDirect3DSurface9 *)(uintptr_t)1;
    D->curVs = (IDirect3DVertexShader9 *)(uintptr_t)1;
    D->curPs = (IDirect3DPixelShader9 *)(uintptr_t)1;
    D->curDecl = (IDirect3DVertexDeclaration9 *)(uintptr_t)1;
    D->regsProgVs = D->regsProgPs = nullptr;
    D->vpConstKnown = false;
    D->curVp.Width = 0;
    D->curSc.right = -1;
    D->constValid = false;
}
void rs(D3DRENDERSTATETYPE s, DWORD v)
{
    if (D->rsKnown[s] && D->rs[s] == v)
        return;
    D->dev->SetRenderState(s, v);
    D->rs[s] = v;
    D->rsKnown[s] = true;
}
void ssSet(DWORD unit, int slot, D3DSAMPLERSTATETYPE s, DWORD v)
{
    if (D->ssKnown[slot][s] && D->ss[slot][s] == v)
        return;
    D->dev->SetSamplerState(unit, s, v);
    D->ss[slot][s] = v;
    D->ssKnown[slot][s] = true;
}
void texSet(DWORD unit, int slot, IDirect3DBaseTexture9 *t)
{
    if (D->curTex[slot] == t)
        return;
    rec10528("SetTexture unit/tex", unit, (uintptr_t)t);
    D->dev->SetTexture(unit, t);
    D->curTex[slot] = t;
}
void setRt(IDirect3DSurface9 *rt, IDirect3DSurface9 *ds, int w, int h)
{
    if (D->curRt != rt || D->curDs != ds)
        rec10528("SetTarget rt/ds/w/h", (uintptr_t)rt, (uintptr_t)ds, (uint64_t)w, (uint64_t)h);
    if (D->curRt != rt)
    {
        D->dev->SetRenderTarget(0, rt);
        D->curRt = rt;
        D->curVp.Width = 0; /* (SetRenderTarget sets the viewport and scissor box to the whole target) */
        D->curSc.right = -1;
    }
    if (D->curDs != ds)
    {
        D->dev->SetDepthStencilSurface(ds);
        D->curDs = ds;
    }
    D->rtW = w;
    D->rtH = h;
}
void baseStates()
{
    IDirect3DDevice9Ex *d = D->dev;
    d->SetRenderState(D3DRS_LIGHTING, FALSE);
    d->SetRenderState(D3DRS_FOGENABLE, FALSE);
    d->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    d->SetRenderState(D3DRS_CLIPPING, TRUE);
    d->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
    d->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    d->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
    d->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    d->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    d->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    forgetState();
}

/* ---------------------------------------------------------------- tables */
template <class T> T *get(std::vector<T *> &v, uint32_t id) { return id && id <= v.size() ? v[id - 1] : nullptr; }
template <class T> uint32_t put(std::vector<T *> &v, T *o)
{
    for (size_t i = 0; i < v.size(); ++i)
        if (!v[i])
        {
            v[i] = o;
            return (uint32_t)i + 1;
        }
    v.push_back(o);
    return (uint32_t)v.size();
}

/* ---------------------------------------------------------------- formats */
struct Fmt
{
    D3DFORMAT d3d;
    int inBpp, outBpp; /* bytes per pixel: as the base gives them / as Direct3D keeps them */
    int kind;          /* 0 as is, 1 RGBA8 (red / blue turned), 2 R8, 3 RG8 */
    bool depth;
};
Fmt fmtOf(int f)
{
    switch (f)
    {
    case PXR_RGBA8: return {D3DFMT_A8R8G8B8, 4, 4, 1, false};
    case PXR_R8:
    case PXR_R8_WHOLE: return {D3DFMT_A8R8G8B8, 1, 4, 2, false}; /* (reads (r, 0, 0, 1), as OpenGL) */
    case PXR_RG8: return {D3DFMT_A8R8G8B8, 2, 4, 3, false};
    case PXR_R16F: return {D3DFMT_R16F, 2, 2, 0, false};
    case PXR_R32F: return {D3DFMT_R32F, 4, 4, 0, false};
    case PXR_RGBA16F: return {D3DFMT_A16B16G16R16F, 8, 8, 0, false};
    case PXR_RGBA32F: return {D3DFMT_A32B32G32R32F, 16, 16, 0, false};
    case PXR_DEPTH:
    case PXR_DEPTH24: return {kIntz, 4, 4, 0, true};
    default: return {D3DFMT_UNKNOWN, 4, 4, 0, false};
    }
}
/* one 8-bit channel by the texture's swizzle (OpenGL RED .. ALPHA, ZERO, ONE) from the pixel's r g b a */
uint8_t pick(int sw, const uint8_t c[4])
{
    switch (sw)
    {
    case E_RED: return c[0];
    case E_GREEN: return c[1];
    case E_BLUE: return c[2];
    case E_ALPHA: return c[3];
    case 0: return 0;
    default: return 255;
    }
}
/* rows of the base's layout to Direct3D's */
void toD3d(const Tex &t, const uint8_t *src, uint8_t *dst, int dstPitch, int w, int h)
{
    const Fmt f = fmtOf(t.format);
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *s = src + (size_t)y * w * f.inBpp;
        uint8_t *d = dst + (size_t)y * dstPitch;
        if (f.kind == 0)
        {
            std::memcpy(d, s, (size_t)w * f.inBpp);
            continue;
        }
        for (int x = 0; x < w; ++x)
        {
            uint8_t c[4] = {0, 0, 0, 255};
            if (f.kind == 1)
                c[0] = s[x * 4], c[1] = s[x * 4 + 1], c[2] = s[x * 4 + 2], c[3] = s[x * 4 + 3];
            else if (f.kind == 2)
                c[0] = s[x];
            else
                c[0] = s[x * 2], c[1] = s[x * 2 + 1];
            if (t.swzSet)
            {
                const uint8_t o[4] = {c[0], c[1], c[2], c[3]};
                for (int k = 0; k < 4; ++k)
                    c[k] = pick(t.swz[k], o);
            }
            d[x * 4 + 0] = c[2]; /* (A8R8G8B8 is B G R A in memory) */
            d[x * 4 + 1] = c[1];
            d[x * 4 + 2] = c[0];
            d[x * 4 + 3] = c[3];
        }
    }
}
void fromD3d(int format, const uint8_t *src, int srcPitch, uint8_t *dst, int w, int h, bool window)
{
    const Fmt f = fmtOf(format);
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *s = src + (size_t)y * srcPitch;
        uint8_t *d = dst + (size_t)y * w * f.inBpp;
        if (f.kind == 0)
            std::memcpy(d, s, (size_t)w * f.inBpp);
        else if (f.kind == 1)
            for (int x = 0; x < w; ++x)
            {
                d[x * 4 + 0] = s[x * 4 + 2];
                d[x * 4 + 1] = s[x * 4 + 1];
                d[x * 4 + 2] = s[x * 4 + 0];
                d[x * 4 + 3] = window ? 255 : s[x * 4 + 3];
            }
        else if (f.kind == 2)
            for (int x = 0; x < w; ++x)
                d[x] = s[x * 4 + 2];
        else
            for (int x = 0; x < w; ++x)
                d[x * 2] = s[x * 4 + 2], d[x * 2 + 1] = s[x * 4 + 1];
    }
}
long long fmtBytes(const Tex &t)
{
    const Fmt f = fmtOf(t.format);
    long long n = 0;
    for (int l = 0; l < (t.nLevels ? t.nLevels : 1); ++l)
        n += (long long)(t.w >> l > 0 ? t.w >> l : 1) * (t.h >> l > 0 ? t.h >> l : 1) * f.outBpp;
    return n;
}

IDirect3DSurface9 *stageSurf(D3DFORMAT f, int w, int h)
{
    const uint64_t key = ((uint64_t)f << 40) ^ ((uint64_t)w << 20) ^ (uint64_t)h;
    auto it = D->stage.find(key);
    if (it != D->stage.end())
        return it->second;
    if (D->stage.size() > 64)
    {
        /* port 10526 (12-19, DIRECTX 9 on the laptop: a crash on one of NVIDIA's own driver threads, twice, each
         * right after the pause menu opened: its movie, its button pictures and the light picture made again at a new
         * size, all new upload sizes at once): past 64 sizes every system-memory upload surface was released at once,
         * while the driver's thread could still be copying from one an upload had just handed it (the window's thread
         * was waiting in PresentEx for that thread when it crashed reading a freed object). Now they're let go of
         * only 3 pictures later (pxrD3d9Present10513 frees them). PS2X_10526_OFF=1: released at once, as before */
        /* port 10532 (12-19: 10530 fixed the DIRECTX 9 crash; 10526 never fired, a guess that didn't help, so it
         * is undone): released at once again, as before 10526. PS2X_10532_OFF=1: 10526 back on (PS2X_10526_OFF still
         * wins) */
        static const bool off10526 = [] {
            const char *e = std::getenv("PS2X_10526_OFF");
            const char *u = std::getenv("PS2X_10532_OFF");
            return (e && e[0] == '1') || !(u && u[0] == '1');
        }();
        static int said10526;
        if (!off10526 && said10526 < 3)
        {
            ++said10526;
            std::fprintf(stderr, "[gfx] port 10526: DIRECTX 9: %zu upload surfaces let go of, freed 3 pictures later\n", D->stage.size());
        }
        for (auto &kv : D->stage)
            if (off10526)
                kv.second->Release();
            else
                D->stageOld10526.push_back({kv.second, D->presents10526});
        D->stage.clear();
    }
    IDirect3DSurface9 *s = nullptr;
    const HRESULT hr = D->dev->CreateOffscreenPlainSurface(w, h, f, D3DPOOL_SYSTEMMEM, &s, nullptr);
    if (FAILED(hr))
    {
        failed("a system-memory surface", hr);
        return nullptr;
    }
    D->stage[key] = s;
    return s;
}
IDirect3DSurface9 *levelSurf(Tex &t, int level)
{
    if (t.depthSurf)
        return t.depthSurf;
    if (!t.tex || level < 0 || level >= t.nLevels)
        return nullptr;
    if ((int)t.levels.size() < t.nLevels)
        t.levels.resize(t.nLevels, nullptr);
    if (!t.levels[level])
        t.tex->GetSurfaceLevel(level, &t.levels[level]);
    return t.levels[level];
}
/* port 10530 (12-19, DIRECTX 9: the crash going to the pause / main menu, and earlier in 10528's run: 10528's
 * recorder shows the same thing right before every crash: the game's 2560x1600 pictures freed and made again at
 * 2560x1440 (the picture shape changing 1.600 -> 1.778), then the next present, then NVIDIA's own driver thread reads
 * a freed object (nvd3dumx +0x21801f). Freeing a picture the GPU may still be drawing from is allowed in Direct3D 9,
 * but this driver's worker thread trips on it. Now the textures and surfaces let go of are kept 3 pictures longer
 * (as Vulkan already does), then freed. PS2X_10530_OFF=1: freed at once, as before */
bool on10530()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_10530_OFF");
        return !(e && e[0] == '1');
    }();
    return on;
}
void relLater10530(IUnknown *u)
{
    if (!u)
        return;
    if (!on10530() || !D->dev)
    {
        u->Release();
        return;
    }
    D->dead10530.push_back({u, D->presents10526});
    static int said = 0;
    if (said < 3 && D->dead10530.size() == 1)
    {
        ++said;
        std::fprintf(stderr, "[gfx] port 10530: DIRECTX 9: textures let go of are freed 3 pictures later\n");
    }
}
void freeDead10530(bool all)
{
    for (size_t i = 0; i < D->dead10530.size();)
        if (all || D->presents10526 - D->dead10530[i].second >= 3)
        {
            D->dead10530[i].first->Release();
            D->dead10530[i] = D->dead10530.back();
            D->dead10530.pop_back();
        }
        else
            ++i;
}
void dropTex(Tex &t)
{
    if (t.tex || t.depthSurf)
        rec10528("FreeTex tex/depth/w/h", (uintptr_t)t.tex, (uintptr_t)t.depthSurf, (uint64_t)t.w, (uint64_t)t.h);
    for (IDirect3DSurface9 *&s : t.levels)
    {
        relLater10530(s);
        s = nullptr;
    }
    t.levels.clear();
    for (int i = 0; i < 20; ++i)
        if (D->curTex[i] == t.tex)
            D->curTex[i] = (IDirect3DBaseTexture9 *)(uintptr_t)1;
    relLater10530(t.tex);
    t.tex = nullptr;
    relLater10530(t.depthSurf);
    t.depthSurf = nullptr;
    if (t.vram)
        pxrVramAdd(t.format == PXR_DEPTH || t.format == PXR_DEPTH24 ? PXR_VRAM_TARGETS : PXR_VRAM_TEXTURES, -t.vram);
    t.vram = 0;
    t.made = false;
    D->curRt = D->curDs = (IDirect3DSurface9 *)(uintptr_t)1; /* (it may have been bound) */
}
/* own: the backend's own picture (the window's), counted in the VRAM total here; what the game makes through the
 * base is counted by the front end (ps2x_render_glapi.c), as on every renderer */
bool makeTex(Tex &t, int format, int w, int h, int levels, bool own = false)
{
    const Fmt f = fmtOf(format);
    if (f.d3d == D3DFMT_UNKNOWN || w <= 0 || h <= 0)
        return false;
    t.format = format;
    t.w = w;
    t.h = h;
    HRESULT hr;
    if (f.depth)
    {
        t.nLevels = 1;
        if (D->intz)
            hr = D->dev->CreateTexture(w, h, 1, D3DUSAGE_DEPTHSTENCIL, kIntz, D3DPOOL_DEFAULT, &t.tex, nullptr);
        else
            hr = D->dev->CreateDepthStencilSurface(w, h, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, FALSE, &t.depthSurf, nullptr);
        t.fmt = D->intz ? kIntz : D3DFMT_D24S8;
        t.rt = false;
    }
    else
    {
        /* every colour texture can be drawn into (copies and blits are StretchRect), as 6650 */
        hr = D->dev->CreateTexture(w, h, levels, D3DUSAGE_RENDERTARGET, f.d3d, D3DPOOL_DEFAULT, &t.tex, nullptr);
        t.rt = SUCCEEDED(hr);
        if (FAILED(hr))
            hr = D->dev->CreateTexture(w, h, levels, 0, f.d3d, D3DPOOL_DEFAULT, &t.tex, nullptr);
        t.fmt = f.d3d;
        t.nLevels = t.tex ? (int)t.tex->GetLevelCount() : 0;
    }
    rec10528("MakeTex tex/depth/fmt/wxh", (uintptr_t)t.tex, (uintptr_t)t.depthSurf, (uint64_t)t.fmt, ((uint64_t)w << 16) | (uint64_t)h);
    if (FAILED(hr))
    {
        char b[160];
        std::snprintf(b, sizeof b, "a %dx%d texture (format %d) wasn't made", w, h, format);
        failed(b, hr);
        return false;
    }
    t.made = true;
    if (own)
    {
        t.vram = fmtBytes(t);
        pxrVramAdd(f.depth ? PXR_VRAM_TARGETS : PXR_VRAM_TEXTURES, t.vram);
    }
    return true;
}

/* ---------------------------------------------------------------- helpers: quad draws */
bool makeHelpers()
{
    static const char *vs = "struct I { float4 p : POSITION; float2 t : TEXCOORD0; };\n"
                            "struct O { float4 p : POSITION; float2 t : TEXCOORD0; };\n"
                            "O main(I i) { O o; o.p = i.p; o.t = i.t; return o; }\n";
    static const char *ps = "sampler2D s : register(s0);\n"
                            "float4 lod : register(c0);\n"
                            "float4 main(float2 t : TEXCOORD0) : COLOR0 { return tex2Dlod(s, float4(t, 0.0, lod.x)); }\n";
    static const char *fill = "float4 c : register(c0);\nfloat4 main(float2 t : TEXCOORD0) : COLOR0 { return c; }\n";
    std::vector<uint8_t> v, p, f;
    std::string why;
    if (!ps2x::glgpu::hlslToBytecode(vs, "vs_3_0", v, why) || !ps2x::glgpu::hlslToBytecode(ps, "ps_3_0", p, why) ||
        !ps2x::glgpu::hlslToBytecode(fill, "ps_3_0", f, why))
    {
        std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9: the helper shaders didn't build: %s\n", why.c_str());
        return false;
    }
    if (FAILED(D->dev->CreateVertexShader((const DWORD *)v.data(), &D->quadVs)) || FAILED(D->dev->CreatePixelShader((const DWORD *)p.data(), &D->quadPs)) ||
        FAILED(D->dev->CreatePixelShader((const DWORD *)f.data(), &D->fillPs)))
        return false;
    const D3DVERTEXELEMENT9 el[] = {{0, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
                                    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
                                    D3DDECL_END()};
    if (FAILED(D->dev->CreateVertexDeclaration(el, &D->quadDecl)))
        return false;
    if (FAILED(D->dev->CreateTexture(1, 1, 1, D3DUSAGE_DYNAMIC, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &D->black, nullptr))) /* (9Ex: no MANAGED pool) */
        return false;
    D3DLOCKED_RECT lr;
    if (SUCCEEDED(D->black->LockRect(0, &lr, nullptr, D3DLOCK_DISCARD)))
    {
        *(uint32_t *)lr.pBits = 0xFF000000u; /* (an empty unit reads 0 0 0 1, as OpenGL) */
        D->black->UnlockRect(0);
    }
    if (FAILED(D->dev->CreateVertexBuffer(PXR_ATTRIBS * 16, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &D->constVb, nullptr)))
        return false;
    return true;
}
/* a quad over the rows y0..y1 / columns x0..x1 of the current target (its size rtW x rtH), in target rows; uv per corner */
void quad(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1)
{
    const float W = (float)D->rtW, H = (float)D->rtH;
    /* clip space: Direct3D's row 0 is the top (y +1); half a pixel moved (Direct3D 9's pixel centres) */
    const float cx0 = x0 / W * 2 - 1 - 1.0f / W, cx1 = x1 / W * 2 - 1 - 1.0f / W;
    const float cy0 = 1 - y0 / H * 2 + 1.0f / H, cy1 = 1 - y1 / H * 2 + 1.0f / H;
    const float q[4][6] = {{cx0, cy0, 0, 1, u0, v0}, {cx1, cy0, 0, 1, u1, v0}, {cx0, cy1, 0, 1, u0, v1}, {cx1, cy1, 0, 1, u1, v1}};
    IDirect3DDevice9Ex *d = D->dev;
    if (D->curVs != D->quadVs)
        d->SetVertexShader(D->quadVs), D->curVs = D->quadVs;
    if (D->curDecl != D->quadDecl)
        d->SetVertexDeclaration(D->quadDecl), D->curDecl = D->quadDecl;
    rs(D3DRS_CULLMODE, D3DCULL_NONE);
    rs(D3DRS_ZENABLE, D3DZB_FALSE);
    rs(D3DRS_ZWRITEENABLE, FALSE);
    rs(D3DRS_STENCILENABLE, FALSE);
    D3DVIEWPORT9 vp{0, 0, (DWORD)D->rtW, (DWORD)D->rtH, 0, 1};
    d->SetViewport(&vp);
    D->curVp = vp;
    D->vpConstKnown = false;
    sceneOn();
    d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof q[0]);
    D->regsProgVs = D->regsProgPs = nullptr; /* (c0 used) */
}
/* source picture into the current target (rows as given, so a turned-over copy is just v0 > v1) */
void quadFrom(IDirect3DBaseTexture9 *src, int srcLevel, int linear, float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1)
{
    IDirect3DDevice9Ex *d = D->dev;
    if (D->curPs != D->quadPs)
        d->SetPixelShader(D->quadPs), D->curPs = D->quadPs;
    texSet(0, 0, src);
    const DWORD fl = linear ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    ssSet(0, 0, D3DSAMP_MINFILTER, fl);
    ssSet(0, 0, D3DSAMP_MAGFILTER, fl);
    ssSet(0, 0, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
    ssSet(0, 0, D3DSAMP_MAXMIPLEVEL, 0);
    ssSet(0, 0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    ssSet(0, 0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    const float lod[4] = {(float)srcLevel, 0, 0, 0};
    d->SetPixelShaderConstantF(0, lod, 1);
    rs(D3DRS_ALPHABLENDENABLE, FALSE);
    rs(D3DRS_COLORWRITEENABLE, 0xF);
    RECT sc{0, 0, D->rtW, D->rtH};
    d->SetScissorRect(&sc);
    D->curSc = sc;
    quad(x0, y0, x1, y1, u0, v0, u1, v1);
}

/* ---------------------------------------------------------------- targets */
struct Bound
{
    IDirect3DSurface9 *rt, *ds;
    int w, h, colorFormat;
    bool hasDepth;
};
IDirect3DSurface9 *dummyTarget(int w, int h)
{
    const uint64_t key = ((uint64_t)w << 32) | (uint32_t)h;
    auto it = D->dummy.find(key);
    if (it != D->dummy.end())
        return it->second;
    IDirect3DSurface9 *s = nullptr;
    if (FAILED(D->dev->CreateRenderTarget(w, h, D3DFMT_A8R8G8B8, D3DMULTISAMPLE_NONE, 0, FALSE, &s, nullptr)))
        return nullptr;
    D->dummy[key] = s;
    return s;
}
bool resolve(PxrTarget f, Bound &b)
{
    b = Bound{nullptr, nullptr, 1, 1, 0, false};
    Tex *c = nullptr, *z = nullptr;
    if (f == 0)
        c = &D->win, z = &D->winDepth;
    else
    {
        Target *t = get(D->targets, f);
        if (!t)
            return false;
        c = get(D->texs, t->color);
        z = get(D->texs, t->depth);
    }
    if (c && c->made)
    {
        b.rt = levelSurf(*c, 0);
        b.w = c->w, b.h = c->h, b.colorFormat = c->format;
    }
    if (z && z->made)
    {
        b.ds = levelSurf(*z, 0);
        b.hasDepth = b.ds != nullptr;
        if (!b.rt)
            b.w = z->w, b.h = z->h;
        /* port 10522 (12-19, DIRECTX 9 on the laptop: a crash inside NVIDIA's driver going back to the main menu,
         * right after the light picture was made again at a new size): Direct3D 9 needs the depth at least as big as
         * the colour picture (Vulkan had the same case: 9999j). A depth smaller than its colour picture (one of them
         * made again at a new size, the other not yet) isn't bound for that draw: no depth test for it, not a driver
         * crash. PS2X_10522_OFF=1: bound as before */
        static const bool off10522 = [] {
            const char *e = std::getenv("PS2X_10522_OFF");
            return e && e[0] == '1';
        }();
        if (b.ds && c && c->made && (z->w < c->w || z->h < c->h) && !off10522)
        {
            static int said;
            if (said < 5)
            {
                ++said;
                std::fprintf(stderr, "[gfx] port 10522: DIRECTX 9: a depth (%dx%d) smaller than its colour picture (%dx%d) left unbound for that draw\n", z->w, z->h,
                             c->w, c->h);
            }
            b.ds = nullptr;
            b.hasDepth = false;
        }
    }
    if (!b.rt && b.ds)
        b.rt = dummyTarget(b.w, b.h); /* (Direct3D 9 always wants a colour target) */
    return b.rt != nullptr;
}
bool bindTarget(PxrTarget f, Bound &b)
{
    if (!resolve(f, b))
        return false;
    setRt(b.rt, b.ds, b.w, b.h);
    return true;
}

/* ---------------------------------------------------------------- the backend: buffers */
PxrBuf b_bufCreate() { return put(D->bufs, new Buf()); }
void bufVram(Buf *b, long long n) { b->vram = n; } /* (counted by the front end) */
void b_bufData(PxrBuf id, size_t bytes, const void *data)
{
    Buf *b = get(D->bufs, id);
    if (!b)
        return;
    b->bytes.assign(bytes, 0);
    if (data && bytes)
        std::memcpy(b->bytes.data(), data, bytes);
    b->vbFresh = false;
    b->ibFresh[0] = b->ibFresh[1] = false;
    bufVram(b, (long long)bytes);
}
void b_bufSubData(PxrBuf id, size_t offset, size_t bytes, const void *data)
{
    Buf *b = get(D->bufs, id);
    if (!b || offset > b->bytes.size())
        return;
    if (offset + bytes > b->bytes.size())
        bytes = b->bytes.size() - offset;
    std::memcpy(b->bytes.data() + offset, data, bytes);
    b->vbFresh = false;
    b->ibFresh[0] = b->ibFresh[1] = false;
}
void b_bufDelete(PxrBuf id)
{
    Buf *b = get(D->bufs, id);
    if (!b)
        return;
    rel(b->vb);
    rel(b->ib[0]);
    rel(b->ib[1]);
    bufVram(b, 0);
    delete b;
    D->bufs[id - 1] = nullptr;
}
/* the buffer's vertex data on the GPU (a changed buffer goes up whole, into a fresh one: draws already made keep theirs) */
IDirect3DVertexBuffer9 *vbOf(Buf *b)
{
    if (b->bytes.empty())
        return nullptr;
    if (b->vb && b->vbSize < b->bytes.size())
        rel(b->vb);
    if (!b->vb)
    {
        const HRESULT hr = D->dev->CreateVertexBuffer((UINT)b->bytes.size(), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &b->vb, nullptr);
        if (FAILED(hr))
        {
            failed("CreateVertexBuffer", hr);
            return nullptr;
        }
        b->vbSize = (uint32_t)b->bytes.size();
        b->vbFresh = false;
    }
    if (!b->vbFresh)
    {
        void *m = nullptr;
        if (FAILED(b->vb->Lock(0, (UINT)b->bytes.size(), &m, D3DLOCK_DISCARD))) /* (the size given: wine's Direct3D 9 takes 0 as nothing) */
            return nullptr;
        std::memcpy(m, b->bytes.data(), b->bytes.size());
        b->vb->Unlock();
        b->vbFresh = true;
    }
    return b->vb;
}
IDirect3DIndexBuffer9 *ibOf(Buf *b, int k)
{
    if (b->bytes.empty())
        return nullptr;
    if (b->ib[k] && b->ibSize[k] < b->bytes.size())
        rel(b->ib[k]);
    if (!b->ib[k])
    {
        const HRESULT hr = D->dev->CreateIndexBuffer((UINT)b->bytes.size(), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, k ? D3DFMT_INDEX32 : D3DFMT_INDEX16,
                                                     D3DPOOL_DEFAULT, &b->ib[k], nullptr);
        if (FAILED(hr))
        {
            failed("CreateIndexBuffer", hr);
            return nullptr;
        }
        b->ibSize[k] = (uint32_t)b->bytes.size();
        b->ibFresh[k] = false;
    }
    if (!b->ibFresh[k])
    {
        void *m = nullptr;
        if (FAILED(b->ib[k]->Lock(0, (UINT)b->bytes.size(), &m, D3DLOCK_DISCARD)))
            return nullptr;
        std::memcpy(m, b->bytes.data(), b->bytes.size());
        b->ib[k]->Unlock();
        b->ibFresh[k] = true;
    }
    return b->ib[k];
}

/* ---------------------------------------------------------------- textures */
PxrTex b_texCreate() { return put(D->texs, new Tex()); }
void b_texImage(PxrTex id, int format, int w, int h, int layers, int levels)
{
    Tex *t = get(D->texs, id);
    if (!t)
        return;
    if (layers > 0)
        warnOnce("a texture array was made (none on Direct3D 9: kept as its layer 0; the joined draws use port 9952's atlas)");
    /* only the level count grew: level 0 kept */
    const bool keep = t->made && t->format == format && t->w == w && t->h == h && t->tex;
    IDirect3DTexture9 *old = nullptr;
    if (keep)
    {
        old = t->tex;
        old->AddRef();
    }
    dropTex(*t);
    t->layers = layers;
    if (!makeTex(*t, format, w, h, levels))
    {
        rel(old);
        return;
    }
    if (old)
    {
        IDirect3DSurface9 *s = nullptr, *d = levelSurf(*t, 0);
        if (SUCCEEDED(old->GetSurfaceLevel(0, &s)) && d && t->rt)
        {
            sceneOff();
            D->dev->StretchRect(s, nullptr, d, nullptr, D3DTEXF_POINT);
        }
        rel(s);
        rel(old);
    }
}
void b_texUpload(PxrTex id, int level, int layer, int x, int y, int w, int h, const void *pixels)
{
    Tex *t = get(D->texs, id);
    if (!t || !t->made || !pixels || w <= 0 || h <= 0)
        return;
    if (layer > 0)
        return; /* (arrays: layer 0 only) */
    const Fmt f = fmtOf(t->format);
    if (f.depth)
    {
        warnOnce("an upload into a depth texture (left out)");
        return;
    }
    IDirect3DSurface9 *dst = levelSurf(*t, level);
    IDirect3DSurface9 *st = stageSurf(f.d3d, w, h);
    if (!dst || !st)
        return;
    D3DLOCKED_RECT lr;
    if (FAILED(st->LockRect(&lr, nullptr, 0)))
        return;
    toD3d(*t, (const uint8_t *)pixels, (uint8_t *)lr.pBits, lr.Pitch, w, h);
    st->UnlockRect();
    if (!t->hasPixels) /* port 10517 */
        for (int k = 0; k < 4; ++k)
            t->baked[k] = t->swz[k];
    t->hasPixels = true;
    sceneOff();
    RECT r{0, 0, w, h};
    POINT p{x, y};
    const HRESULT hr = D->dev->UpdateSurface(st, &r, dst, &p);
    if (FAILED(hr))
        failed("UpdateSurface (a texture upload)", hr);
}
DWORD filterOf(int f) { return f == E_NEAREST || f == E_NEAREST_MIPMAP_NEAREST || f == E_NEAREST_MIPMAP_LINEAR ? D3DTEXF_POINT : D3DTEXF_LINEAR; }
DWORD wrapOf(int w)
{
    switch (w)
    {
    case E_CLAMP_TO_EDGE: return D3DTADDRESS_CLAMP;
    case E_MIRRORED_REPEAT: return D3DTADDRESS_MIRROR;
    case E_CLAMP_TO_BORDER: return D3DTADDRESS_BORDER;
    default: return D3DTADDRESS_WRAP;
    }
}
void b_texParams(PxrTex id, int minFilter, int magFilter, int wrapS, int wrapT, int maxLevel, float anisotropy, float lodBias)
{
    Tex *t = get(D->texs, id);
    if (!t)
        return;
    t->minF = filterOf(minFilter);
    t->magF = filterOf(magFilter);
    if (minFilter == E_NEAREST || minFilter == E_LINEAR || maxLevel == 0)
        t->mipF = D3DTEXF_NONE;
    else
        t->mipF = minFilter == E_NEAREST_MIPMAP_LINEAR || minFilter == E_LINEAR_MIPMAP_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    t->addrU = wrapOf(wrapS);
    t->addrV = wrapOf(wrapT);
    t->aniso = anisotropy > 1.0f ? (DWORD)(anisotropy < (float)D->caps.MaxAnisotropy ? anisotropy : (float)D->caps.MaxAnisotropy) : 1;
    t->lodBias = lodBias;
}
/* port 10517 (12-19, DIRECTX 9: the version number "red background, yellow letters"): OpenGL sets a texture's
 * swizzle after its pixels are given (the drawing layer's grey + alpha letters: RG8 read as r r r g); 10513 applied it
 * only to later uploads, so those letters showed their raw red / green. Pixels already given with the plain swizzle
 * are now redone with the new one, every level. PS2X_10517_OFF=1: as 10513 */
bool off10517()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10517_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
void rebake10517(Tex &t)
{
    if (off10517() || !t.made || !t.rt || !t.hasPixels || !t.tex || fmtOf(t.format).kind == 0 || fmtOf(t.format).depth)
        return;
    if (std::memcmp(t.baked, t.swz, sizeof t.swz) == 0)
        return;
    if (!(t.baked[0] == E_RED && t.baked[1] == E_GREEN && t.baked[2] == E_BLUE && t.baked[3] == E_ALPHA))
    {
        warnOnce("port 10517: a texture's swizzle changed twice after its pixels were given (left as it was)");
        return;
    }
    sceneOff();
    for (int l = 0; l < t.nLevels; ++l)
    {
        IDirect3DSurface9 *s = levelSurf(t, l);
        const int lw = t.w >> l > 0 ? t.w >> l : 1, lh = t.h >> l > 0 ? t.h >> l : 1;
        IDirect3DSurface9 *st = s ? stageSurf(t.fmt, lw, lh) : nullptr;
        if (!st || FAILED(D->dev->GetRenderTargetData(s, st)))
            return;
        D3DLOCKED_RECT lr;
        if (FAILED(st->LockRect(&lr, nullptr, 0)))
            return;
        for (int y = 0; y < lh; ++y)
        {
            uint8_t *d = (uint8_t *)lr.pBits + (size_t)y * lr.Pitch;
            for (int x = 0; x < lw; ++x)
            {
                const uint8_t o[4] = {d[x * 4 + 2], d[x * 4 + 1], d[x * 4 + 0], d[x * 4 + 3]};
                d[x * 4 + 2] = pick(t.swz[0], o);
                d[x * 4 + 1] = pick(t.swz[1], o);
                d[x * 4 + 0] = pick(t.swz[2], o);
                d[x * 4 + 3] = pick(t.swz[3], o);
            }
        }
        st->UnlockRect();
        const HRESULT hr = D->dev->UpdateSurface(st, nullptr, s, nullptr);
        if (FAILED(hr))
        {
            failed("UpdateSurface (port 10517: a swizzle redone)", hr);
            return;
        }
    }
    std::memcpy(t.baked, t.swz, sizeof t.swz);
    static bool said = false;
    if (!said)
        std::fprintf(stderr, "[gfx] port 10517: DIRECTX 9: a swizzle given after the pixels is applied to them too (PS2X_10517_OFF=1: off)\n");
    said = true;
}
void b_texSwizzle(PxrTex id, const int rgba[4])
{
    Tex *t = get(D->texs, id);
    if (!t)
        return;
    for (int k = 0; k < 4; ++k)
        t->swz[k] = rgba[k];
    t->swzSet = !(rgba[0] == E_RED && rgba[1] == E_GREEN && rgba[2] == E_BLUE && rgba[3] == E_ALPHA);
    if (t->swzSet)
        warnOnce("a texture swizzle (Direct3D 9 has none: applied to the pixels as they are uploaded)");
    rebake10517(*t);
}
void b_texMipmaps(PxrTex id)
{
    Tex *t = get(D->texs, id);
    if (!t || !t->made || !t->rt)
        return;
    sceneOff();
    for (int l = 1; l < t->nLevels; ++l)
    {
        IDirect3DSurface9 *s = levelSurf(*t, l - 1), *d = levelSurf(*t, l);
        if (s && d && FAILED(D->dev->StretchRect(s, nullptr, d, nullptr, D3DTEXF_LINEAR)))
            D->dev->StretchRect(s, nullptr, d, nullptr, D3DTEXF_POINT);
    }
}
int readSurf(IDirect3DSurface9 *src, D3DFORMAT fmt, int sw, int sh, int format, int x, int y, int w, int h, void *out, bool window)
{
    IDirect3DSurface9 *st = stageSurf(fmt, sw, sh);
    if (!st)
        return 0;
    sceneOff();
    HRESULT hr = D->dev->GetRenderTargetData(src, st);
    if (FAILED(hr))
    {
        failed("GetRenderTargetData (a read back)", hr);
        return 0;
    }
    D3DLOCKED_RECT lr;
    RECT r{x, y, x + w, y + h};
    if (FAILED(st->LockRect(&lr, &r, D3DLOCK_READONLY)))
        return 0;
    fromD3d(format, (const uint8_t *)lr.pBits, lr.Pitch, (uint8_t *)out, w, h, window);
    st->UnlockRect();
    return 1;
}
int b_texRead(PxrTex id, int level, int layer, int x, int y, int w, int h, void *out)
{
    Tex *t = get(D->texs, id);
    if (!t || !t->made || !t->rt || layer > 0)
        return 0;
    IDirect3DSurface9 *s = levelSurf(*t, level);
    const int lw = t->w >> level > 0 ? t->w >> level : 1, lh = t->h >> level > 0 ? t->h >> level : 1;
    if (!s || x < 0 || y < 0 || x + w > lw || y + h > lh)
        return 0;
    return readSurf(s, t->fmt, lw, lh, t->format, x, y, w, h, out, false);
}
void b_texCopyFromTarget(PxrTex id, int level, int layer, int dx, int dy, PxrTarget src, int sx, int sy, int w, int h)
{
    Tex *t = get(D->texs, id);
    Bound b;
    if (!t || !t->made || !t->rt || layer > 0 || !resolve(src, b) || !b.colorFormat)
        return;
    IDirect3DSurface9 *d = levelSurf(*t, level);
    if (!d)
        return;
    RECT sr{sx, sy, sx + w, sy + h}, dr{dx, dy, dx + w, dy + h};
    sceneOff();
    const HRESULT hr = D->dev->StretchRect(b.rt, &sr, d, &dr, D3DTEXF_POINT);
    if (FAILED(hr))
        failed("StretchRect (a copy from a target)", hr);
}
void b_texCopy(PxrTex sid, int srcLevel, int sx, int sy, int sLayer, PxrTex did, int dstLevel, int dx, int dy, int dLayer, int w, int h, int layers)
{
    Tex *s = get(D->texs, sid), *t = get(D->texs, did);
    if (!s || !t || !s->made || !t->made || !s->rt || !t->rt || sLayer > 0 || dLayer > 0)
    {
        if (s && t && (sLayer > 0 || dLayer > 0 || layers > 1))
            warnOnce("a copy into / out of a texture array's layer past 0 (left out)");
        return;
    }
    IDirect3DSurface9 *a = levelSurf(*s, srcLevel), *b = levelSurf(*t, dstLevel);
    if (!a || !b)
        return;
    RECT sr{sx, sy, sx + w, sy + h}, dr{dx, dy, dx + w, dy + h};
    sceneOff();
    const HRESULT hr = D->dev->StretchRect(a, &sr, b, &dr, D3DTEXF_POINT);
    if (FAILED(hr))
        failed("StretchRect (a texture copy)", hr);
}
void b_texDelete(PxrTex id)
{
    Tex *t = get(D->texs, id);
    if (!t)
        return;
    dropTex(*t);
    delete t;
    D->texs[id - 1] = nullptr;
}
void b_texInfo(PxrTex id, int *format, int *w, int *h, int *layers, int *levels)
{
    Tex *t = get(D->texs, id);
    if (format)
        *format = t && t->made ? t->format : 0;
    if (w)
        *w = t ? t->w : 0;
    if (h)
        *h = t ? t->h : 0;
    if (layers)
        *layers = t ? t->layers : 0;
    if (levels)
        *levels = t ? t->nLevels : 0;
}

/* ---------------------------------------------------------------- targets */
PxrTarget b_targetCreate() { return put(D->targets, new Target()); }
void b_targetAttach(PxrTarget f, PxrTex color, PxrTex depth)
{
    Target *t = get(D->targets, f);
    if (!t)
        return;
    rec10528("TargetAttach target/color/depth", f, color, depth);
    if (color != PXR_KEEP)
        t->color = color;
    if (depth != PXR_KEEP)
        t->depth = depth;
    D->curRt = D->curDs = (IDirect3DSurface9 *)(uintptr_t)1;
}
void b_targetDelete(PxrTarget f)
{
    Target *t = get(D->targets, f);
    if (!t)
        return;
    delete t;
    D->targets[f - 1] = nullptr;
}
void b_targetInfo(PxrTarget f, int *w, int *h, int *colorFormat, int *hasDepth)
{
    Bound b;
    const bool ok = resolve(f, b);
    if (w)
        *w = ok ? b.w : 0;
    if (h)
        *h = ok ? b.h : 0;
    if (colorFormat)
        *colorFormat = ok ? b.colorFormat : 0;
    if (hasDepth)
        *hasDepth = ok && b.hasDepth;
}
RECT scissorOf(const PxrState *s, int w, int h)
{
    RECT r{0, 0, w, h};
    if (s && s->scissorTest)
    {
        r.left = s->scissor[0] < 0 ? 0 : s->scissor[0];
        r.top = s->scissor[1] < 0 ? 0 : s->scissor[1];
        r.right = s->scissor[0] + s->scissor[2];
        r.bottom = s->scissor[1] + s->scissor[3];
        if (r.right > w)
            r.right = w;
        if (r.bottom > h)
            r.bottom = h;
        if (r.right < r.left)
            r.right = r.left;
        if (r.bottom < r.top)
            r.bottom = r.top;
    }
    return r;
}
/* OpenGL's clear: inside the scissor box (not the viewport), the colour by the colour mask, depth only when depth is
 * written (glDepthMask) */
void b_clear(PxrTarget f, const PxrState *s, int color, const float rgba[4], int depth, float z)
{
    Bound b;
    if (!bindTarget(f, b))
        return;
    const RECT sc = scissorOf(s, b.w, b.h);
    if (sc.right <= sc.left || sc.bottom <= sc.top)
        return;
    const int mask = s ? s->colorMask & 0xF : 0xF;
    const bool doDepth = depth && b.hasDepth && (!s || s->depthWrite);
    const bool doColor = color && b.colorFormat && mask;
    if (!doDepth && !doColor)
        return;
    IDirect3DDevice9Ex *d = D->dev;
    D3DVIEWPORT9 vp{0, 0, (DWORD)b.w, (DWORD)b.h, 0, 1};
    d->SetViewport(&vp);
    D->curVp = vp;
    D->vpConstKnown = false;
    d->SetScissorRect(&sc);
    D->curSc = sc;
    rs(D3DRS_SCISSORTESTENABLE, TRUE);
    sceneOn();
    if (doColor && mask != 0xF) /* (Direct3D 9's Clear doesn't keep to the colour mask: a quad that does) */
    {
        if (D->curPs != D->fillPs)
            d->SetPixelShader(D->fillPs), D->curPs = D->fillPs;
        d->SetPixelShaderConstantF(0, rgba, 1);
        rs(D3DRS_ALPHABLENDENABLE, FALSE);
        rs(D3DRS_COLORWRITEENABLE, (DWORD)mask);
        quad((float)sc.left, (float)sc.top, (float)sc.right, (float)sc.bottom, 0, 0, 1, 1);
        d->SetScissorRect(&sc);
    }
    DWORD flags = (doColor && mask == 0xF ? D3DCLEAR_TARGET : 0) | (doDepth ? D3DCLEAR_ZBUFFER : 0);
    if (flags)
    {
        const D3DCOLOR c = D3DCOLOR_COLORVALUE(rgba[0], rgba[1], rgba[2], rgba[3]);
        const HRESULT hr = d->Clear(0, nullptr, flags, c, z, 0);
        if (FAILED(hr))
            failed("Clear", hr);
    }
}
void b_blit(PxrTarget src, PxrTarget dst, const int s[4], const int dd[4], int color, int depth, int linear)
{
    Bound a, b;
    if (!resolve(src, a) || !resolve(dst, b))
        return;
    if (depth && !color)
    {
        warnOnce("a depth-only blit (left out: Direct3D 9 can't copy a readable depth picture)");
        return;
    }
    if (!color || !a.colorFormat || !b.colorFormat)
        return;
    const bool flipX = (s[2] < s[0]) != (dd[2] < dd[0]), flipY = (s[3] < s[1]) != (dd[3] < dd[1]);
    RECT sr{s[0] < s[2] ? s[0] : s[2], s[1] < s[3] ? s[1] : s[3], s[0] < s[2] ? s[2] : s[0], s[1] < s[3] ? s[3] : s[1]};
    RECT dr{dd[0] < dd[2] ? dd[0] : dd[2], dd[1] < dd[3] ? dd[1] : dd[3], dd[0] < dd[2] ? dd[2] : dd[0], dd[1] < dd[3] ? dd[3] : dd[1]};
    /* (cut to the pictures, as OpenGL does with a blit past them, scaled the same) */
    if (sr.left < 0 || sr.top < 0 || sr.right > a.w || sr.bottom > a.h || dr.left < 0 || dr.top < 0 || dr.right > b.w || dr.bottom > b.h)
    {
        warnOnce("a blit past its pictures (cut to them)");
        if (sr.left < 0) sr.left = 0;
        if (sr.top < 0) sr.top = 0;
        if (sr.right > a.w) sr.right = a.w;
        if (sr.bottom > a.h) sr.bottom = a.h;
        if (dr.left < 0) dr.left = 0;
        if (dr.top < 0) dr.top = 0;
        if (dr.right > b.w) dr.right = b.w;
        if (dr.bottom > b.h) dr.bottom = b.h;
    }
    if (sr.right <= sr.left || sr.bottom <= sr.top || dr.right <= dr.left || dr.bottom <= dr.top)
        return;
    if (!flipX && !flipY)
    {
        sceneOff();
        const HRESULT hr = D->dev->StretchRect(a.rt, &sr, b.rt, &dr, linear ? D3DTEXF_LINEAR : D3DTEXF_POINT);
        if (SUCCEEDED(hr))
            return;
        failed("StretchRect (a blit)", hr);
    }
    /* turned over (StretchRect can't): a quad from the source as a texture */
    Tex *st = nullptr;
    if (src == 0)
        st = &D->win;
    else if (Target *t = get(D->targets, src))
        st = get(D->texs, t->color);
    if (!st || !st->tex)
        return;
    Bound bb;
    if (!bindTarget(dst, bb))
        return;
    float u0 = (float)sr.left / a.w, u1 = (float)sr.right / a.w, v0 = (float)sr.top / a.h, v1 = (float)sr.bottom / a.h;
    if (flipX)
        std::swap(u0, u1);
    if (flipY)
        std::swap(v0, v1);
    quadFrom(st->tex, 0, linear, (float)dr.left, (float)dr.top, (float)dr.right, (float)dr.bottom, u0, v0, u1, v1);
}
int b_readPixels(PxrTarget f, int x, int y, int w, int h, void *out)
{
    Bound b;
    if (!resolve(f, b) || !b.colorFormat || x < 0 || y < 0 || x + w > b.w || y + h > b.h)
        return 0;
    Tex *c = f == 0 ? &D->win : nullptr;
    if (!c)
    {
        Target *t = get(D->targets, f);
        c = t ? get(D->texs, t->color) : nullptr;
    }
    if (!c)
        return 0;
    return readSurf(b.rt, c->fmt, b.w, b.h, b.colorFormat, x, y, w, h, out, f == 0);
}

/* ---------------------------------------------------------------- programs */
/* the compiled shader's constant table (CTAB: the compiler's own record of each uniform's register): the register of
 * the uniform called name (set: 2 float registers, 3 samplers), -1 when it has none. Asked instead of trusting the
 * register() the HLSL asked for (the compiler keeps them; another compiler may not) */
int ctabReg(const std::vector<uint8_t> &code, const char *name, int set)
{
    const size_t n = code.size() / 4;
    const DWORD *t = (const DWORD *)code.data();
    for (size_t i = 1; i < n;)
    {
        const DWORD tok = t[i];
        if ((tok & 0xFFFF) != 0xFFFE) /* (comments come first, before the instructions) */
            break;
        const DWORD len = tok >> 16;
        if (len >= 8 && i + 1 + len <= n && t[i + 1] == MAKEFOURCC('C', 'T', 'A', 'B'))
        {
            const char *base = (const char *)&t[i + 2];
            const size_t bytes = (size_t)(len - 1) * 4;
            const DWORD *h = (const DWORD *)base;
            const DWORD count = h[3], off = h[4];
            for (DWORD k = 0; k < count && off + (k + 1) * 20 <= bytes; ++k)
            {
                const char *ci = base + off + k * 20;
                DWORD nameOff;
                WORD rset, idx;
                std::memcpy(&nameOff, ci, 4);
                std::memcpy(&rset, ci + 4, 2);
                std::memcpy(&idx, ci + 6, 2);
                if (nameOff < bytes && (int)rset == set && std::strncmp(base + nameOff, name, bytes - nameOff) == 0)
                    return idx;
            }
            return -1;
        }
        i += 1 + len;
    }
    return -1;
}
PxrProg b_progCreate() { return put(D->progs, new Prog()); }
/* port 10520: the pixel shader(s): a version-made program owns its versions' shaders, not p->ps */
void relPs10520(Prog *p)
{
    if (!p->var10520)
    {
        rel(p->ps);
        return;
    }
    for (auto &v : p->vars10520)
    {
        if (D->curPs == v.second.ps)
            D->curPs = (IDirect3DPixelShader9 *)(uintptr_t)1;
        rel(v.second.ps);
    }
    p->vars10520.clear();
    p->cur10520 = nullptr;
    p->ps = nullptr;
}
void dropShaders(Prog *p)
{
    if (D->curVs == p->vs)
        D->curVs = (IDirect3DVertexShader9 *)(uintptr_t)1;
    if (D->curPs == p->ps)
        D->curPs = (IDirect3DPixelShader9 *)(uintptr_t)1;
    rel(p->vs);
    relPs10520(p);
    if (D->regsProgVs == p)
        D->regsProgVs = nullptr;
    if (D->regsProgPs == p)
        D->regsProgPs = nullptr;
}
/* port 10520 (12-19, DIRECTX 9: "hangs at the start"; then "let's rework the shaders not the looks"): librw's lit
 * pixel shader (~60 KB, every light / flashlight / shadow mode in one) took Microsoft's shader compiler minutes on shader
 * model 3 (measured in the cloud with the real compiler: over 15 minutes; 6656 gave up after 30 s and the program wasn't
 * drawn). The same text with its settings (the "uniform int" switches: torch mode, shadow kind, light picture ...)
 * fixed for one draw compiles in ~10 s, the same look, as each version only holds the code that setting runs. So a big
 * pixel shader (over 20,000 letters, 4+ switches) is made per setting when a draw first needs it (the result kept
 * on disk as before: gs_shaders\sm3_<hash>.bin), and the settings seen are listed (gs_shaders\var10520_<hash>.txt)
 * so the next start makes them while the game starts up. The uniforms stay declared, so the block and its registers
 * are the same in every version (checked; a version that differs isn't used). PS2X_10520_OFF=1: as before */
bool off10520()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10520_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
bool setUpVars10520(Prog *p, const std::string &vs, const std::string &fs, const std::vector<std::pair<std::string, int>> &attribs)
{
    p->switches10520.clear();
    if (off10520() || fs.size() < 20000)
        return false;
    /* the switches: "uniform int NAME;" / "uniform bool NAME;" lines whose NAME no loop counts with */
    std::vector<std::string> names;
    size_t at = 0;
    while (at < fs.size())
    {
        size_t e = fs.find('\n', at);
        if (e == std::string::npos)
            e = fs.size();
        const std::string line = fs.substr(at, e - at);
        at = e + 1;
        for (const char *kind : {"uniform int ", "uniform bool "})
            if (line.compare(0, std::strlen(kind), kind) == 0)
            {
                size_t n0 = std::strlen(kind), n1 = n0;
                while (n1 < line.size() && (std::isalnum((unsigned char)line[n1]) || line[n1] == '_'))
                    ++n1;
                if (n1 > n0 && n1 < line.size() && line[n1] == ';')
                    names.push_back(line.substr(n0, n1 - n0));
            }
    }
    for (const std::string &n : names)
    {
        bool loop = false;
        for (size_t f = fs.find("for ("); f != std::string::npos && !loop; f = fs.find("for (", f + 5))
        {
            const size_t e = fs.find('\n', f);
            const std::string head = fs.substr(f, (e == std::string::npos ? fs.size() : e) - f);
            size_t k = head.find(n);
            while (k != std::string::npos && !loop)
            {
                const size_t after = k + n.size();
                const bool startOk = k == 0 || !(std::isalnum((unsigned char)head[k - 1]) || head[k - 1] == '_');
                const bool endOk = after >= head.size() || !(std::isalnum((unsigned char)head[after]) || head[after] == '_');
                loop = startOk && endOk;
                k = head.find(n, k + 1);
            }
        }
        if (loop)
            continue;
        for (const UMember &m : p->p.fs.members)
            if (m.name == n && m.arraySize <= 1 && (m.kind == UKind::Int || m.kind == UKind::Bool) && m.offset + 4 <= p->p.fs.uniformSize)
                p->switches10520.push_back({n, m.offset});
    }
    if (p->switches10520.size() < 4)
    {
        p->switches10520.clear();
        return false;
    }
    p->vsSrc10520 = vs;
    p->fsSrc10520 = fs;
    p->attribs10520 = attribs;
    uint64_t h = 1469598103934665603ull;
    for (char c : fs)
    {
        h ^= (uint8_t)c;
        h *= 1099511628211ull;
    }
    char path[64];
    std::snprintf(path, sizeof path, "gs_shaders/var10520_%016llx.txt", (unsigned long long)h);
    p->list10520 = path;
    return true;
}
/* port 10542 (12-24: DIRECTX 9 takes 35-38 s to start, 25 s of it the shader list): 10519 keeps each version's
 * finished bytecode (gs_shaders\sm3_<hash>.bin), but that file is found by the HLSL text, so every start still turned
 * each version's GLSL into SPIR-V (glslang, the whole ~60 KB lit shader and its vertex shader) and that into HLSL
 * first: ~225 ms a version, 40 versions at every start. Now a version made once is kept whole, found by its own GLSL
 * text (gs_shaders\var10542_<hash>.bin: its bytecode and register layout), and the next start reads it back without
 * glslang, SPIR-V or HLSL at all. The same bytecode as before. PS2X_10542_OFF=1: made from the text every time, as before */
bool off10542()
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10542_OFF");
        return e && e[0] == '1';
    }();
    return off;
}
void path10542(const Prog *p, const std::string &src, char *out, size_t n)
{
    uint64_t h = 1469598103934665603ull;
    const std::string *parts[] = {&p->vsSrc10520, &src};
    for (const std::string *s : parts)
    {
        for (char c : *s)
        {
            h ^= (uint8_t)c;
            h *= 1099511628211ull;
        }
        h ^= 0xFFu; /* (between the two texts) */
        h *= 1099511628211ull;
    }
    for (const auto &a : p->attribs10520)
    {
        for (char c : a.first)
        {
            h ^= (uint8_t)c;
            h *= 1099511628211ull;
        }
        h ^= (uint64_t)(uint32_t)a.second;
        h *= 1099511628211ull;
    }
    /* (and the program's pixel shader block and samplers as made at its link: a kept version must keep to them) */
    h ^= (uint64_t)p->p.fs.uniformSize;
    h *= 1099511628211ull;
    for (const UMember &m : p->p.fs.members)
    {
        for (char c : m.name)
        {
            h ^= (uint8_t)c;
            h *= 1099511628211ull;
        }
        h ^= ((uint64_t)m.offset << 8) ^ (uint64_t)m.kind;
        h *= 1099511628211ull;
    }
    for (const auto &s : p->p.fs.samplers)
    {
        for (char c : s.first)
        {
            h ^= (uint8_t)c;
            h *= 1099511628211ull;
        }
        h ^= (uint64_t)s.second;
        h *= 1099511628211ull;
    }
    std::snprintf(out, n, "gs_shaders/var10542_%016llx.bin", (unsigned long long)h);
}
/* file: "S542", 1, identity, regs, halfPixelReg, viewportReg, moves (src dst isInt each), bytes, the bytecode */
bool load10542(const char *path, ps2x::glgpu::Sm3Info &info, std::vector<uint8_t> &code)
{
    FILE *f = std::fopen(path, "rb");
    if (!f)
        return false;
    uint32_t h[7] = {};
    bool ok = std::fread(h, 4, 7, f) == 7 && std::memcmp(&h[0], "S542", 4) == 0 && h[1] == 1u && h[6] < 65536u;
    std::vector<uint32_t> mv;
    if (ok)
    {
        mv.resize((size_t)h[6] * 3u);
        ok = mv.empty() || std::fread(mv.data(), 4, mv.size(), f) == mv.size();
    }
    uint32_t bytes = 0;
    ok = ok && std::fread(&bytes, 4, 1, f) == 1 && bytes > 0u && bytes < (64u << 20);
    if (ok)
    {
        code.resize(bytes);
        ok = std::fread(code.data(), 1, bytes, f) == bytes;
    }
    std::fclose(f);
    if (!ok)
    {
        code.clear();
        return false;
    }
    info = ps2x::glgpu::Sm3Info{};
    info.identity = h[2] != 0u;
    info.regs = h[3];
    info.halfPixelReg = h[4];
    info.viewportReg = h[5];
    for (size_t i = 0; i + 2 < mv.size(); i += 3)
        info.moves.push_back(ps2x::glgpu::Sm3Move{mv[i], mv[i + 1], mv[i + 2] != 0u});
    return true;
}
void save10542(const char *path, const ps2x::glgpu::Sm3Info &info, const std::vector<uint8_t> &code)
{
    SDL_CreateDirectory("gs_shaders");
    std::string tmp = std::string(path) + ".part";
    FILE *f = std::fopen(tmp.c_str(), "wb");
    if (!f)
        return;
    const uint32_t h[7] = {0x32343553u /* "S542" */, 1u, info.identity ? 1u : 0u, info.regs, info.halfPixelReg, info.viewportReg, (uint32_t)info.moves.size()};
    bool ok = std::fwrite(h, 4, 7, f) == 7;
    for (const ps2x::glgpu::Sm3Move &m : info.moves)
    {
        const uint32_t w[3] = {m.src, m.dst, m.isInt ? 1u : 0u};
        ok = ok && std::fwrite(w, 4, 3, f) == 3;
    }
    const uint32_t bytes = (uint32_t)code.size();
    ok = ok && std::fwrite(&bytes, 4, 1, f) == 1 && std::fwrite(code.data(), 1, code.size(), f) == code.size();
    ok = std::fclose(f) == 0 && ok;
    std::remove(path);
    if (!ok || std::rename(tmp.c_str(), path) != 0)
        std::remove(tmp.c_str());
}
/* one version: the text with each switch fixed ("#define NAME value" right after its declaration) */
Prog::Var10520 &makeVar10520(Prog *p, const std::vector<int32_t> &key, bool listIt)
{
    Prog::Var10520 &v = p->vars10520[key];
    const Uint64 t0 = SDL_GetTicksNS();
    std::string src = p->fsSrc10520;
    for (size_t i = 0; i < p->switches10520.size() && i < key.size(); ++i)
    {
        const std::string &n = p->switches10520[i].first;
        for (const char *kind : {"uniform int ", "uniform bool "})
        {
            const std::string decl = std::string(kind) + n + ";";
            size_t f = src.find(decl);
            while (f != std::string::npos && f > 0 && src[f - 1] != '\n')
                f = src.find(decl, f + 1);
            if (f == std::string::npos)
                continue;
            size_t e = src.find('\n', f);
            e = e == std::string::npos ? src.size() : e + 1;
            const std::string val = std::string(kind)[8] == 'b' ? (key[i] ? "true" : "false") : std::to_string(key[i]);
            src.insert(e, (e == src.size() && (src.empty() || src.back() != '\n') ? "\n" : "") + std::string("#define ") + n + " " + val + "\n");
            break;
        }
    }
    Program pr;
    std::string why;
    std::vector<uint8_t> code;
    char at10542[64] = {};
    if (!off10542())
        path10542(p, src, at10542, sizeof at10542);
    const bool kept10542 = at10542[0] && load10542(at10542, v.info, code); /* port 10542: made before, read back whole */
    bool ok = kept10542 || ps2x::glgpu::compileProgram(p->vsSrc10520, src, p->attribs10520, pr, why);
    if (ok && !kept10542)
    {
        /* the same block and samplers as the program's, or the registers would be wrong */
        ok = pr.fs.uniformSize == p->p.fs.uniformSize && pr.fs.members.size() == p->p.fs.members.size() && pr.fs.samplers == p->p.fs.samplers;
        for (size_t i = 0; ok && i < pr.fs.members.size(); ++i)
            ok = pr.fs.members[i].name == p->p.fs.members[i].name && pr.fs.members[i].offset == p->p.fs.members[i].offset &&
                 pr.fs.members[i].kind == p->p.fs.members[i].kind;
        if (!ok)
            why = "its uniforms came out different";
    }
    std::string hlsl;
    if (ok && !kept10542) /* (port 10542) */
        ok = ps2x::glgpu::spirvToHlsl30(pr.fs.spirv, hlsl, v.info, why) && ps2x::glgpu::hlslToBytecode(hlsl, "ps_3_0", code, why);
    if (ok)
    {
        const int b0 = ctabReg(code, "ps2xC", 2);
        v.base = b0 >= 0 ? b0 : 0;
        v.samp.assign(p->p.fs.samplers.size(), -1); /* (port 10542: the program's own, which a version's must equal) */
        for (const auto &sm : p->p.fs.samplers)
            if (sm.second < v.samp.size())
            {
                const int r = ctabReg(code, sm.first.c_str(), 3);
                v.samp[sm.second] = r >= 0 ? r : -1;
            }
        ok = SUCCEEDED(D->dev->CreatePixelShader((const DWORD *)code.data(), &v.ps));
        rec10528("MakeVariant ps", (uintptr_t)v.ps);
        if (!ok)
            why = "CreatePixelShader failed";
        else if (at10542[0] && !kept10542)
            save10542(at10542, v.info, code); /* port 10542: kept whole for the next start */
    }
    if (!ok && kept10542 && at10542[0])
        std::remove(at10542); /* (port 10542: a kept copy the device refused: made from the text next time) */
    v.ok = ok;
    static int said = 0;
    const double ms = (double)(SDL_GetTicksNS() - t0) / 1e6;
    if (said < 40 || !ok)
    {
        ++said;
        std::string ks;
        for (size_t i = 0; i < key.size() && i < p->switches10520.size(); ++i)
            if (key[i])
                ks += " " + p->switches10520[i].first + "=" + std::to_string(key[i]);
        std::fprintf(stderr, "[gfx] port 10520: DIRECTX 9: a version of a big pixel shader %s in %.0f ms (settings:%s)%s%s%s\n", ok ? "made" : "NOT made", ms,
                     ks.empty() ? " all 0" : ks.c_str(), kept10542 ? " (port 10542: read back whole)" : "", ok ? "" : ": ", ok ? "" : why.c_str());
    }
    if (ok && listIt)
    {
        SDL_CreateDirectory("gs_shaders");
        if (FILE *f = std::fopen(p->list10520.c_str(), "ab"))
        {
            for (size_t i = 0; i < key.size(); ++i)
                std::fprintf(f, i ? " %d" : "%d", (int)key[i]);
            std::fprintf(f, "\n");
            std::fclose(f);
        }
    }
    return v;
}
/* at link: the versions earlier runs needed, made now (while the game starts) instead of at their first draw */
void madeBefore10520(Prog *p)
{
    FILE *f = std::fopen(p->list10520.c_str(), "rb");
    if (!f)
        return;
    char line[1024];
    int made = 0;
    while (std::fgets(line, sizeof line, f))
    {
        std::vector<int32_t> key;
        char *c = line;
        while (*c && *c != '\n' && *c != '\r')
        {
            char *e = nullptr;
            const long v = std::strtol(c, &e, 10);
            if (e == c)
                break;
            key.push_back((int32_t)v);
            c = e;
            while (*c == ' ')
                ++c;
        }
        if (key.size() == p->switches10520.size() && !p->vars10520.count(key))
        {
            makeVar10520(p, key, false);
            ++made;
        }
    }
    std::fclose(f);
    if (made)
        std::fprintf(stderr, "[gfx] port 10520: DIRECTX 9: %d version(s) of a big pixel shader made ahead (%s)\n", made, p->list10520.c_str());
}
/* at a draw: this draw's settings' version (made now if it's new); false: none (not drawn, as a failed program) */
bool pickVar10520(Prog *p)
{
    static std::vector<int32_t> key; /* (the draw thread's; no allocation per draw) */
    key.resize(p->switches10520.size());
    for (size_t i = 0; i < key.size(); ++i)
    {
        int32_t v = 0;
        if (p->switches10520[i].second + 4 <= p->fsBlock.size())
            std::memcpy(&v, p->fsBlock.data() + p->switches10520[i].second, 4);
        key[i] = v;
    }
    if (p->cur10520)
    {
        /* (most draws keep the settings of the last one) */
        auto it = p->vars10520.find(key);
        if (it != p->vars10520.end() && &it->second == p->cur10520)
            return p->cur10520->ok;
    }
    auto it = p->vars10520.find(key);
    const Prog::Var10520 &v = it != p->vars10520.end() ? it->second : makeVar10520(p, key, true);
    if (!v.ok)
        return false;
    if (p->cur10520 != &v)
    {
        p->cur10520 = &v;
        p->ps = v.ps;
        p->psInfo = v.info;
        p->psBase = v.base;
        p->psSamp = v.samp;
        p->psRegsGen = 0; /* (its registers set again) */
        if (D->regsProgPs == p)
            D->regsProgPs = nullptr;
    }
    return true;
}
int b_progLink(PxrProg id, const char *vs, const char *fs, const char *const *attribNames, const int *attribLocs, int numAttribs)
{
    Prog *p = get(D->progs, id);
    if (!p)
        return 0;
    rec10528("LinkProgram id/oldvs/oldps", id, (uintptr_t)p->vs, (uintptr_t)p->ps);
    dropShaders(p);
    p->linked = false;
    p->log.clear();
    std::vector<std::pair<std::string, int>> attribs;
    for (int i = 0; i < numAttribs; ++i)
        attribs.push_back({attribNames[i], attribLocs[i]});
    ps2x::glgpu::setShaderModel3(true); /* (port 6651's texelFetch / textureSize / bit work) */
    if (!ps2x::glgpu::compileProgram(vs ? vs : "", fs ? fs : "", attribs, p->p, p->log))
        return 0;
    p->var10520 = setUpVars10520(p, vs ? vs : "", fs ? fs : "", attribs);
    for (int stage = 0; stage < 2; ++stage)
    {
        const bool vertex = stage == 0;
        if (!vertex && p->var10520)
            continue; /* port 10520: its versions are made from their own text (pickVar10520) */
        const Stage &st = vertex ? p->p.vs : p->p.fs;
        std::string hlsl, why;
        Sm3Info &info = vertex ? p->vsInfo : p->psInfo;
        std::vector<uint8_t> code;
        if (!ps2x::glgpu::spirvToHlsl30(st.spirv, hlsl, info, why, vertex ? &p->p.fs.spirv : nullptr) ||
            !ps2x::glgpu::hlslToBytecode(hlsl, vertex ? "vs_3_0" : "ps_3_0", code, why))
        {
            p->log += std::string(vertex ? "vertex" : "fragment") + " shader for DIRECTX 9: " + why + "\n";
            std::fprintf(stderr, "[gfx] port 10513: a %s shader couldn't be made for DIRECTX 9: %s\n", vertex ? "vertex" : "fragment", why.c_str());
            dropShaders(p);
            return 0;
        }
        if (std::getenv("PS2X_10513_HLSL")) /* (tests: each shader's HLSL written out) */
        {
            char fn[64];
            std::snprintf(fn, sizeof fn, "hlsl10513_%u.%s.hlsl", id, vertex ? "vs" : "ps");
            if (FILE *hf = std::fopen(fn, "wb"))
            {
                std::fwrite(hlsl.data(), 1, hlsl.size(), hf);
                std::fclose(hf);
            }
        }
        if (vertex)
        {
            const int b0 = ctabReg(code, "ps2xC", 2);
            p->vsBase = b0 >= 0 ? b0 : 0;
            p->hpReg = info.halfPixelReg != ~0u ? ctabReg(code, "gl_HalfPixel", 2) : -1;
            p->vpReg = info.viewportReg != ~0u ? ctabReg(code, "ps2x9Vp", 2) : -1;
        }
        else
        {
            const int b0 = ctabReg(code, "ps2xC", 2);
            p->psBase = b0 >= 0 ? b0 : 0;
        }
        std::vector<int> &samp = vertex ? p->vsSamp : p->psSamp;
        samp.assign(st.samplers.size(), -1);
        for (const auto &sm : st.samplers)
            if (sm.second < samp.size())
            {
                const int r = ctabReg(code, sm.first.c_str(), 3);
                samp[sm.second] = r >= 0 ? r : -1;
            }
        const HRESULT hr = vertex ? D->dev->CreateVertexShader((const DWORD *)code.data(), &p->vs) : D->dev->CreatePixelShader((const DWORD *)code.data(), &p->ps);
        if (FAILED(hr))
        {
            char b[80];
            std::snprintf(b, sizeof b, "Create%sShader failed (0x%08lx)\n", vertex ? "Vertex" : "Pixel", (unsigned long)hr);
            p->log += b;
            dropShaders(p);
            return 0;
        }
    }
    p->vsBlock.assign(p->p.vs.uniformSize, 0);
    p->fsBlock.assign(p->p.fs.uniformSize, 0);
    ++p->vsGen;
    ++p->fsGen;
    p->entries.clear();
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
        e.vs = (int)i;
        e.arraySize = p->p.vs.members[i].arraySize;
    }
    for (size_t i = 0; i < p->p.fs.members.size(); ++i)
    {
        UEntry &e = entry(p->p.fs.members[i].name);
        e.fs = (int)i;
        e.arraySize = p->p.fs.members[i].arraySize;
    }
    for (const auto &s : p->p.vs.samplers)
        entry(s.first).vsSampler = (int)s.second;
    for (const auto &s : p->p.fs.samplers)
        entry(s.first).fsSampler = (int)s.second;
    p->vsUnit.assign(p->p.vs.samplers.size(), 0);
    p->fsUnit.assign(p->p.fs.samplers.size(), 0);
    auto sizeAt = [](const Stage &st, std::vector<int> &at) {
        at.assign(st.samplers.size(), -1);
        for (const auto &s : st.samplers)
            for (const UMember &m : st.members)
                if (s.second < at.size() && m.name == "ps2x9Size_" + s.first)
                    at[s.second] = (int)m.offset;
    };
    sizeAt(p->p.vs, p->vsSizeAt);
    sizeAt(p->p.fs, p->fsSizeAt);
    p->inputMask = 0;
    for (const auto &in : p->p.inputs)
        if (in.second >= 0 && in.second < PXR_ATTRIBS)
            p->inputMask |= 1u << in.second;
    if (!p->p.vs.blocks.empty() || !p->p.fs.blocks.empty())
        warnOnce("a program with a uniform block (not filled on Direct3D 9)");
    p->linked = true;
    if (p->var10520)
        madeBefore10520(p);
    return 1;
}
const char *b_progLog(PxrProg id)
{
    Prog *p = get(D->progs, id);
    return p ? p->log.c_str() : "";
}
uint32_t uniformType(const UMember &m)
{
    if (m.matrixStride)
        return m.columns == 4 ? E_FLOAT_MAT4 : m.columns == 3 ? E_FLOAT_MAT3 : E_FLOAT_MAT2;
    static const uint32_t f[] = {E_FLOAT, E_FLOAT_VEC2, E_FLOAT_VEC3, E_FLOAT_VEC4};
    static const uint32_t i[] = {E_INT, E_INT_VEC2, E_INT_VEC3, E_INT_VEC4};
    static const uint32_t u[] = {E_UNSIGNED_INT, E_UNSIGNED_INT_VEC2, E_UNSIGNED_INT_VEC3, E_UNSIGNED_INT_VEC4};
    static const uint32_t b[] = {E_BOOL, E_BOOL_VEC2, E_BOOL_VEC3, E_BOOL_VEC4};
    int n = (int)m.rows;
    n = (n < 1 ? 1 : n > 4 ? 4 : n) - 1;
    switch (m.kind)
    {
    case UKind::Int: return i[n];
    case UKind::UInt: return u[n];
    case UKind::Bool: return b[n];
    default: return f[n];
    }
}
void putName(const std::string &s, char *name, int max)
{
    if (!name || max <= 0)
        return;
    const int n = (int)s.size() < max - 1 ? (int)s.size() : max - 1;
    std::memcpy(name, s.data(), (size_t)n);
    name[n] = 0;
}
int b_progUniformInfo(PxrProg id, int index, char *name, int max, int *size, uint32_t *type)
{
    Prog *p = get(D->progs, id);
    if (!p || index < 0 || index >= (int)p->entries.size())
        return 0;
    const UEntry &e = p->entries[index];
    uint32_t t = E_FLOAT;
    if (e.fsSampler >= 0 || e.vsSampler >= 0)
    {
        const Stage &st = e.fsSampler >= 0 ? p->p.fs : p->p.vs;
        const int slot = e.fsSampler >= 0 ? e.fsSampler : e.vsSampler;
        const bool isInt = slot < (int)st.samplerIsInt.size() && st.samplerIsInt[slot];
        const bool isArr = slot < (int)st.samplerIsArr9951.size() && st.samplerIsArr9951[slot];
        t = isArr ? E_SAMPLER_2D_ARRAY : isInt ? E_UNSIGNED_INT_SAMPLER_2D : E_SAMPLER_2D;
    }
    else if (e.vs >= 0)
        t = uniformType(p->p.vs.members[e.vs]);
    else if (e.fs >= 0)
        t = uniformType(p->p.fs.members[e.fs]);
    if (size)
        *size = (int)e.arraySize;
    if (type)
        *type = t;
    putName(e.arraySize > 1 ? e.name + "[0]" : e.name, name, max);
    return 1;
}
int b_progAttribInfo(PxrProg id, int index, char *name, int max, int *size, uint32_t *type)
{
    Prog *p = get(D->progs, id);
    if (!p || index < 0 || index >= (int)p->p.inputs.size())
        return 0;
    if (size)
        *size = 1;
    if (type)
        *type = E_FLOAT_VEC4;
    putName(p->p.inputs[index].first, name, max);
    return 1;
}
void b_progDelete(PxrProg id)
{
    Prog *p = get(D->progs, id);
    if (!p)
        return;
    rec10528("DeleteProgram id/vs/ps", id, (uintptr_t)p->vs, (uintptr_t)p->ps);
    dropShaders(p);
    delete p;
    D->progs[id - 1] = nullptr;
}
int b_uniformLocation(PxrProg id, const char *name)
{
    Prog *p = get(D->progs, id);
    if (!p || !p->linked || !name)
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
        if (p->entries[i].name == n && elem < (int)p->entries[i].arraySize && elem < 256)
            return (int)(i << 8 | (size_t)elem);
    return -1;
}
int b_attribLocation(PxrProg id, const char *name)
{
    Prog *p = get(D->progs, id);
    if (!p || !p->linked || !name)
        return -1;
    for (const auto &in : p->p.inputs)
        if (in.first == name)
            return in.second;
    return -1;
}
void b_uniform(PxrProg id, int location, int kind, int comps, int cols, int count, const void *values)
{
    Prog *p = get(D->progs, id);
    if (!p || !p->linked || location < 0)
        return;
    const int ei = location >> 8, elem = location & 0xFF;
    if (ei >= (int)p->entries.size())
        return;
    const UEntry &e = p->entries[ei];
    if (e.vsSampler >= 0 || e.fsSampler >= 0) /* a texture uniform: its unit */
    {
        int unit;
        std::memcpy(&unit, values, 4);
        if (e.vsSampler >= 0)
            p->vsUnit[e.vsSampler] = unit;
        if (e.fsSampler >= 0)
            p->fsUnit[e.fsSampler] = unit;
        return;
    }
    auto putIn = [&](std::vector<uint8_t> &blk, const UMember &m) {
        const uint8_t *src = (const uint8_t *)values;
        for (int i = 0; i < count; ++i)
        {
            const uint32_t el = (uint32_t)(elem + i);
            if (el >= m.arraySize)
                break;
            const uint32_t base = m.offset + el * m.arrayStride;
            for (int c = 0; c < cols; ++c)
            {
                const uint32_t at = base + (cols > 1 ? (uint32_t)c * m.matrixStride : 0);
                const size_t n = (size_t)comps * 4;
                if (at + n <= blk.size())
                {
                    if (m.kind == UKind::Bool) /* (any non-zero: true) */
                        for (int k = 0; k < comps; ++k)
                        {
                            uint32_t b;
                            std::memcpy(&b, src + k * 4, 4);
                            if (kind == PXR_FLOAT)
                            {
                                float fv;
                                std::memcpy(&fv, &b, 4);
                                b = fv != 0.0f;
                            }
                            else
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
    {
        putIn(p->vsBlock, p->p.vs.members[e.vs]);
        ++p->vsGen;
    }
    if (e.fs >= 0)
    {
        putIn(p->fsBlock, p->p.fs.members[e.fs]);
        ++p->fsGen;
    }
}
void b_getUniform(PxrProg id, int location, void *out)
{
    Prog *p = get(D->progs, id);
    if (!p || location < 0)
        return;
    const int ei = location >> 8, elem = location & 0xFF;
    if (ei >= (int)p->entries.size())
        return;
    const UEntry &e = p->entries[ei];
    if (e.fsSampler >= 0 || e.vsSampler >= 0)
    {
        const int unit = e.fsSampler >= 0 ? p->fsUnit[e.fsSampler] : p->vsUnit[e.vsSampler];
        std::memcpy(out, &unit, 4);
        return;
    }
    const std::vector<uint8_t> &blk = e.vs >= 0 ? p->vsBlock : p->fsBlock;
    const UMember &m = e.vs >= 0 ? p->p.vs.members[e.vs] : p->p.fs.members[e.fs];
    const uint32_t base = m.offset + (uint32_t)elem * m.arrayStride;
    uint8_t *o = (uint8_t *)out;
    for (uint32_t c = 0; c < m.columns; ++c)
    {
        const uint32_t at = base + (m.matrixStride ? c * m.matrixStride : 0);
        if (at + m.rows * 4 <= blk.size())
            std::memcpy(o + c * m.rows * 4, blk.data() + at, m.rows * 4);
    }
}
int b_blockIndex(PxrProg, const char *) { return -1; }
void b_blockBinding(PxrProg, int, int) {}

/* ---------------------------------------------------------------- draws */
D3DBLEND blendOf(int f)
{
    switch (f)
    {
    case 0: return D3DBLEND_ZERO;
    case 1: return D3DBLEND_ONE;
    case 0x300: return D3DBLEND_SRCCOLOR;
    case 0x301: return D3DBLEND_INVSRCCOLOR;
    case 0x302: return D3DBLEND_SRCALPHA;
    case 0x303: return D3DBLEND_INVSRCALPHA;
    case 0x304: return D3DBLEND_DESTALPHA;
    case 0x305: return D3DBLEND_INVDESTALPHA;
    case 0x306: return D3DBLEND_DESTCOLOR;
    case 0x307: return D3DBLEND_INVDESTCOLOR;
    case 0x308: return D3DBLEND_SRCALPHASAT;
    case 0x8001: return D3DBLEND_BLENDFACTOR;
    case 0x8002: return D3DBLEND_INVBLENDFACTOR;
    default: return D3DBLEND_ONE;
    }
}
D3DBLENDOP blendOpOf(int e)
{
    switch (e)
    {
    case 0x8007: return D3DBLENDOP_MIN;
    case 0x8008: return D3DBLENDOP_MAX;
    case 0x800A: return D3DBLENDOP_SUBTRACT;
    case 0x800B: return D3DBLENDOP_REVSUBTRACT;
    default: return D3DBLENDOP_ADD;
    }
}
D3DCMPFUNC cmpOf(int f)
{
    switch (f)
    {
    case 0x200: return D3DCMP_NEVER;
    case 0x201: return D3DCMP_LESS;
    case 0x202: return D3DCMP_EQUAL;
    case 0x203: return D3DCMP_LESSEQUAL;
    case 0x204: return D3DCMP_GREATER;
    case 0x205: return D3DCMP_NOTEQUAL;
    case 0x206: return D3DCMP_GREATEREQUAL;
    default: return D3DCMP_ALWAYS;
    }
}
DWORD fbits(float f)
{
    DWORD d;
    std::memcpy(&d, &f, 4);
    return d;
}
/* the state (OpenGL's numbers); false: nothing would be drawn (both faces culled) */
bool applyState(const PxrState *s, bool hasDepth)
{
    rs(D3DRS_ALPHABLENDENABLE, s->blend ? TRUE : FALSE);
    if (s->blend)
    {
        rs(D3DRS_SRCBLEND, blendOf(s->src));
        rs(D3DRS_DESTBLEND, blendOf(s->dst));
        rs(D3DRS_BLENDOP, blendOpOf(s->eq));
        rs(D3DRS_SRCBLENDALPHA, blendOf(s->srcA));
        rs(D3DRS_DESTBLENDALPHA, blendOf(s->dstA));
        rs(D3DRS_BLENDOPALPHA, blendOpOf(s->eqA));
    }
    rs(D3DRS_COLORWRITEENABLE, (DWORD)(s->colorMask & 0xF));
    rs(D3DRS_ZENABLE, hasDepth && s->depthTest ? D3DZB_TRUE : D3DZB_FALSE);
    rs(D3DRS_ZWRITEENABLE, hasDepth && s->depthTest && s->depthWrite ? TRUE : FALSE);
    rs(D3DRS_ZFUNC, cmpOf(s->depthFunc));
    /* the shaders turn y over, which turns each triangle's winding as Direct3D sees it: OpenGL's counter-clockwise is
     * Direct3D's clockwise here. Direct3D 9 culls by the winding it sees (D3DCULL_CW: clockwise ones) */
    DWORD cull = D3DCULL_NONE;
    if (s->cull)
    {
        if (s->cullFace == E_FRONT_AND_BACK)
            return false;
        const bool frontCcwGl = !s->frontCW;
        const bool cullCcwGl = s->cullFace == E_FRONT ? frontCcwGl : !frontCcwGl;
        cull = cullCcwGl ? D3DCULL_CW : D3DCULL_CCW;
    }
    if (std::getenv("PS2X_10513_NOCULL")) /* (tests) */
        cull = D3DCULL_NONE;
    rs(D3DRS_CULLMODE, cull);
    rs(D3DRS_DEPTHBIAS, fbits(s->polyOffset ? s->polyUnits / 16777216.0f : 0.0f));
    rs(D3DRS_SLOPESCALEDEPTHBIAS, fbits(s->polyOffset ? s->polyFactor : 0.0f));
    return true;
}
/* the viewport (OpenGL's: x, y from the bottom = our rows). Direct3D 9 wants it inside the target: one past it is cut
 * and the vertex shader scales / moves the position (port 6652's register c254); the half-pixel register c255 */
void applyViewport(const PxrState *s, const Prog *p)
{
    const float w = (float)(s->viewport[2] > 0 ? s->viewport[2] : 1), h = (float)(s->viewport[3] > 0 ? s->viewport[3] : 1);
    const float vx = (float)s->viewport[0], vy = (float)s->viewport[1];
    int x0 = s->viewport[0], y0 = s->viewport[1], x1 = (int)(vx + w), y1 = (int)(vy + h);
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x0 > D->rtW - 1) x0 = D->rtW - 1;
    if (y0 > D->rtH - 1) y0 = D->rtH - 1;
    if (x1 > D->rtW) x1 = D->rtW;
    if (y1 > D->rtH) y1 = D->rtH;
    if (x1 < x0 + 1) x1 = x0 + 1;
    if (y1 < y0 + 1) y1 = y0 + 1;
    D3DVIEWPORT9 v{(DWORD)x0, (DWORD)y0, (DWORD)(x1 - x0), (DWORD)(y1 - y0), 0.0f, 1.0f};
    if (std::memcmp(&v, &D->curVp, sizeof v) != 0)
    {
        D->dev->SetViewport(&v);
        D->curVp = v;
    }
    const float cw = (float)v.Width, ch = (float)v.Height;
    const float c[8] = {w / cw, h / ch, ((vx - (float)x0) * 2.0f + w - cw) / cw, 1.0f - (2.0f * (vy - (float)y0) + h) / ch,
                        1.0f / w, 1.0f / h, 0.0f, 0.0f};
    /* (6652's viewport fix and 6650's half pixel: into the registers the program's compiler gave them, c254 / c255 as
     * asked; set again when the program, the values or the program's own registers changed) */
    if (!D->vpConstKnown || D->vpProg != p || std::memcmp(c, D->vpConst, sizeof c) != 0)
    {
        std::memcpy(D->vpConst, c, sizeof c);
        D->vpConstKnown = true;
        D->vpProg = p;
        if (p->vpReg >= 0)
            D->dev->SetVertexShaderConstantF((UINT)p->vpReg, c, 1);
        if (p->hpReg >= 0)
            D->dev->SetVertexShaderConstantF((UINT)p->hpReg, c + 4, 1);
    }
}
/* a stage's std140 block into its float registers (ints made floats), when it changed */
void applyRegs(Prog *p, int stage)
{
    const Sm3Info &info = stage ? p->psInfo : p->vsInfo;
    if (!info.regs)
        return;
    const std::vector<uint8_t> &u = stage ? p->fsBlock : p->vsBlock;
    std::vector<float> &regs = stage ? p->psRegs : p->vsRegs;
    uint64_t &rg = stage ? p->psRegsGen : p->vsRegsGen;
    const uint64_t gen = stage ? p->fsGen : p->vsGen;
    if (rg != gen || regs.size() != (size_t)info.regs * 4)
    {
        regs.assign((size_t)info.regs * 4, 0.0f);
        if (info.identity)
            std::memcpy(regs.data(), u.data(), u.size() < regs.size() * 4 ? u.size() : regs.size() * 4);
        const size_t have = u.size() / 4;
        for (const ps2x::glgpu::Sm3Move &m : info.moves)
            if (m.dst < regs.size() && m.src < have)
            {
                if (m.isInt)
                {
                    int32_t i;
                    std::memcpy(&i, u.data() + m.src * 4, 4);
                    regs[m.dst] = (float)i;
                }
                else
                    std::memcpy(&regs[m.dst], u.data() + m.src * 4, 4);
            }
        rg = gen;
    }
    const Prog *&last = stage ? D->regsProgPs : D->regsProgVs;
    uint64_t &lastGen = stage ? D->regsGenPs : D->regsGenVs;
    if (last == p && lastGen == gen)
        return;
    if (stage)
        D->dev->SetPixelShaderConstantF((UINT)p->psBase, regs.data(), info.regs);
    else
    {
        D->dev->SetVertexShaderConstantF((UINT)p->vsBase, regs.data(), info.regs);
        D->vpConstKnown = false; /* (a compiler that packs registers may have put the viewport's among them) */
    }
    last = p;
    lastGen = gen;
}
void bindSamplers(Prog *p, int stage, const PxrDraw *d)
{
    const Stage &st = stage ? p->p.fs : p->p.vs;
    std::vector<int> &units = stage ? p->fsUnit : p->vsUnit;
    std::vector<int> &sizeAt = stage ? p->fsSizeAt : p->vsSizeAt;
    std::vector<uint8_t> &blk = stage ? p->fsBlock : p->vsBlock;
    uint64_t &gen = stage ? p->fsGen : p->vsGen;
    for (size_t i = 0; i < units.size() && i < 16; ++i)
    {
        int u = units[i];
        u = u < 0 ? 0 : u >= PXR_UNITS ? PXR_UNITS - 1 : u;
        const bool wantInt = i < st.samplerIsInt.size() && st.samplerIsInt[i];
        const bool wantArr = i < st.samplerIsArr9951.size() && st.samplerIsArr9951[i];
        Tex *t = (!wantArr && d->units) ? get(D->texs, d->units[u]) : nullptr;
        if (t && (!t->made || !t->tex || (t->format == PXR_R8_WHOLE) != wantInt))
            t = nullptr;
        if (i < sizeAt.size() && sizeAt[i] >= 0 && (size_t)sizeAt[i] + 16 <= blk.size()) /* port 6651: its size */
        {
            const float w = t ? (float)t->w : 1.0f, h = t ? (float)t->h : 1.0f;
            const float v[4] = {w, h, 1.0f / w, 1.0f / h};
            if (std::memcmp(blk.data() + sizeAt[i], v, sizeof v) != 0)
            {
                std::memcpy(blk.data() + sizeAt[i], v, sizeof v);
                ++gen;
            }
        }
        const std::vector<int> &sr = stage ? p->psSamp : p->vsSamp; /* (the sampler register the compiler gave it) */
        const int reg = i < sr.size() && sr[i] >= 0 ? sr[i] : (int)i;
        if (reg >= (stage ? 16 : 4))
            continue;
        const DWORD unit = stage ? (DWORD)reg : D3DVERTEXTEXTURESAMPLER0 + (DWORD)reg;
        const int slot = stage ? reg : 16 + reg;
        texSet(unit, slot, t ? (IDirect3DBaseTexture9 *)t->tex : (IDirect3DBaseTexture9 *)D->black);
        const DWORD minF = t ? (t->aniso > 1 && t->minF == D3DTEXF_LINEAR ? (DWORD)D3DTEXF_ANISOTROPIC : t->minF) : (DWORD)D3DTEXF_POINT;
        ssSet(unit, slot, D3DSAMP_MINFILTER, minF);
        ssSet(unit, slot, D3DSAMP_MAGFILTER, t ? t->magF : (DWORD)D3DTEXF_POINT);
        ssSet(unit, slot, D3DSAMP_MIPFILTER, t && t->nLevels > 1 ? t->mipF : (DWORD)D3DTEXF_NONE);
        ssSet(unit, slot, D3DSAMP_ADDRESSU, t ? t->addrU : (DWORD)D3DTADDRESS_CLAMP);
        ssSet(unit, slot, D3DSAMP_ADDRESSV, t ? t->addrV : (DWORD)D3DTADDRESS_CLAMP);
        ssSet(unit, slot, D3DSAMP_MAXANISOTROPY, t ? t->aniso : 1);
        ssSet(unit, slot, D3DSAMP_MIPMAPLODBIAS, fbits(t ? t->lodBias : 0.0f));
        ssSet(unit, slot, D3DSAMP_MAXMIPLEVEL, 0);
    }
}
bool declType(const PxrAttrib &a, BYTE &t, int &bytes)
{
    const int n = a.size;
    switch (a.type)
    {
    case E_FLOAT:
        t = (BYTE)(D3DDECLTYPE_FLOAT1 + (n - 1));
        bytes = 4 * n;
        return n >= 1 && n <= 4;
    case E_UNSIGNED_BYTE:
        if (n < 3)
            return false;
        t = a.norm ? D3DDECLTYPE_UBYTE4N : D3DDECLTYPE_UBYTE4; /* (3: the 4th byte read too, not used by the shader) */
        bytes = 4;
        return true;
    case E_SHORT:
        t = n <= 2 ? (a.norm ? D3DDECLTYPE_SHORT2N : D3DDECLTYPE_SHORT2) : (a.norm ? D3DDECLTYPE_SHORT4N : D3DDECLTYPE_SHORT4);
        bytes = n <= 2 ? 4 : 8;
        return n == 2 || n >= 3;
    case E_UNSIGNED_SHORT:
        if (!a.norm || n == 1)
            return false;
        t = n == 2 ? D3DDECLTYPE_USHORT2N : D3DDECLTYPE_USHORT4N;
        bytes = n == 2 ? 4 : 8;
        return true;
    case E_HALF_FLOAT:
        if (n == 1)
            return false;
        t = n == 2 ? D3DDECLTYPE_FLOAT16_2 : D3DDECLTYPE_FLOAT16_4;
        bytes = n == 2 ? 4 : 8;
        return true;
    default: return false;
    }
}
D3DPRIMITIVETYPE primOf(uint32_t mode, uint32_t n, UINT &prims)
{
    switch (mode)
    {
    case E_POINTS: prims = n; return D3DPT_POINTLIST;
    case E_LINES: prims = n / 2; return D3DPT_LINELIST;
    case E_LINE_STRIP: prims = n >= 2 ? n - 1 : 0; return D3DPT_LINESTRIP;
    case E_TRIANGLE_STRIP: prims = n >= 3 ? n - 2 : 0; return D3DPT_TRIANGLESTRIP;
    case E_TRIANGLE_FAN: prims = n >= 3 ? n - 2 : 0; return D3DPT_TRIANGLEFAN;
    default: prims = n / 3; return D3DPT_TRIANGLELIST;
    }
}
void b_draw(PxrTarget f, const PxrState *s, const PxrDraw *d)
{
    Prog *p = get(D->progs, d->prog);
    if (!p || !p->linked || !d->count)
        return;
    Bound b;
    if (!bindTarget(f, b))
        return;
    if (!applyState(s, b.hasDepth))
        return;
    const RECT sc = scissorOf(s, b.w, b.h);
    if (sc.right <= sc.left || sc.bottom <= sc.top)
        return;
    if (std::memcmp(&sc, &D->curSc, sizeof sc) != 0)
    {
        D->dev->SetScissorRect(&sc);
        D->curSc = sc;
    }
    rs(D3DRS_SCISSORTESTENABLE, TRUE);
    IDirect3DDevice9Ex *dev = D->dev;
    if (D->curVs != p->vs)
        dev->SetVertexShader(p->vs), D->curVs = p->vs;
    if (p->var10520 && !pickVar10520(p)) /* port 10520: the version for this draw's settings */
        return;
    if (D->curPs != p->ps)
        dev->SetPixelShader(p->ps), D->curPs = p->ps;
    bindSamplers(p, 1, d);
    bindSamplers(p, 0, d);
    applyRegs(p, 0);
    applyRegs(p, 1);
    applyViewport(s, p);
    /* vertex inputs: one stream each (its buffer at its offset); one value for every vertex: the constants buffer, stride 0 */
    char key[PXR_ATTRIBS * 3 + 1];
    D3DVERTEXELEMENT9 el[PXR_ATTRIBS + 1];
    int ne = 0;
    bool consts = false, changed = !D->constValid;
    uint32_t verts = 0xFFFFFFFFu; /* (vertices every stream holds past its offset) */
    for (int l = 0; l < PXR_ATTRIBS; ++l)
    {
        if (!(p->inputMask & (1u << l)))
            continue;
        const PxrAttrib &a = d->attribs[l];
        BYTE t;
        int bytes;
        IDirect3DVertexBuffer9 *vb = nullptr;
        UINT off = 0, stride = 0;
        Buf *buf = a.buf ? get(D->bufs, a.buf) : nullptr;
        if (buf)
        {
            if (!declType(a, t, bytes))
            {
                ++D->unsupported;
                char w[120];
                std::snprintf(w, sizeof w, "a vertex input of type 0x%x x %d%s has no Direct3D 9 match (draws with it left out)", a.type, a.size,
                              a.norm ? " normalised" : "");
                warnOnce(w);
                return;
            }
            vb = vbOf(buf);
            off = a.offset;
            stride = a.stride ? a.stride : (UINT)bytes;
            if (!vb)
                return;
            if (off & 3)
            {
                ++D->unsupported;
                warnOnce("a vertex input at an offset that isn't a multiple of 4 (left out)");
                return;
            }
            const uint32_t have = (uint32_t)(buf->bytes.size() > off ? (buf->bytes.size() - off + stride - bytes) / stride : 0);
            if (have < verts)
                verts = have;
        }
        else
        {
            t = D3DDECLTYPE_FLOAT4;
            vb = D->constVb;
            off = (UINT)l * 16;
            stride = 0;
            consts = true;
            if (std::memcmp(D->constVals[l], a.value, 16) != 0)
            {
                std::memcpy(D->constVals[l], a.value, 16);
                changed = true;
            }
        }
        el[ne] = {(WORD)ne, 0, t, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, (BYTE)l};
        key[ne * 3] = (char)(l + 1);
        key[ne * 3 + 1] = (char)t;
        key[ne * 3 + 2] = 1;
        dev->SetStreamSource((UINT)ne, vb, off, stride);
        ++ne;
    }
    if (consts && changed)
    {
        void *m = nullptr;
        if (SUCCEEDED(D->constVb->Lock(0, (UINT)sizeof D->constVals, &m, D3DLOCK_DISCARD)))
        {
            std::memcpy(m, D->constVals, sizeof D->constVals);
            D->constVb->Unlock();
            D->constValid = true;
        }
    }
    el[ne] = D3DDECL_END();
    const std::string k(key, (size_t)ne * 3);
    IDirect3DVertexDeclaration9 *decl;
    auto it = D->decls.find(k);
    if (it != D->decls.end())
        decl = it->second;
    else
    {
        decl = nullptr;
        if (FAILED(dev->CreateVertexDeclaration(el, &decl)))
        {
            warnOnce("a vertex declaration wasn't made (draws with it left out)");
            return;
        }
        D->decls[k] = decl;
    }
    if (D->curDecl != decl)
        dev->SetVertexDeclaration(decl), D->curDecl = decl;
    if (const char *dbg = std::getenv("PS2X_10513_DBG")) /* (tests) */
    {
        const int v = std::atoi(dbg);
        if (v & 1)
            rs(D3DRS_ALPHABLENDENABLE, FALSE);
        if (v & 2)
        {
            const float red[4] = {1, 0, 0, 1};
            dev->SetPixelShader(D->fillPs), D->curPs = D->fillPs;
            dev->SetPixelShaderConstantF(0, red, 1);
            D->regsProgPs = nullptr;
        }
        if (v & 4)
        {
            const float one[8] = {1, 1, 0, 0, 0, 0, 0, 0};
            dev->SetVertexShaderConstantF(254, one, 2);
            D->vpConstKnown = false;
        }
    }
    sceneOn();
    UINT prims = 0;
    const D3DPRIMITIVETYPE prim = primOf(d->mode, d->count, prims);
    if (!prims)
        return;
    HRESULT hr;
    if (!d->index)
    {
        rec10528("Draw prog/vs/ps/prims", d->prog, (uintptr_t)p->vs, (uintptr_t)p->ps, (uint64_t)prims);
        hr = dev->DrawPrimitive(prim, d->first, prims);
    }
    else
    {
        Buf *ib = get(D->bufs, d->index);
        if (!ib)
            return;
        IDirect3DIndexBuffer9 *i = nullptr;
        UINT start = 0;
        if (d->indexType == E_UNSIGNED_BYTE) /* (made 16-bit) */
        {
            const size_t at = d->indexOffset + d->first;
            if (at + d->count > ib->bytes.size())
                return;
            if (!D->byteIb || D->byteIbSize < d->count * 2)
            {
                rel(D->byteIb);
                D->byteIbSize = d->count * 2 > 65536 ? d->count * 2 : 65536;
                if (FAILED(dev->CreateIndexBuffer(D->byteIbSize, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &D->byteIb, nullptr)))
                    return;
            }
            void *m = nullptr;
            if (FAILED(D->byteIb->Lock(0, d->count * 2, &m, D3DLOCK_DISCARD)))
                return;
            for (uint32_t n = 0; n < d->count; ++n)
                ((uint16_t *)m)[n] = ib->bytes[at + n];
            D->byteIb->Unlock();
            i = D->byteIb;
        }
        else
        {
            const int k32 = d->indexType == E_UNSIGNED_INT ? 1 : 0;
            const uint32_t es = k32 ? 4 : 2;
            start = (UINT)(d->indexOffset / es + d->first);
            if ((uint64_t)start + d->count > ib->bytes.size() / es)
            {
                ++D->failedDraws;
                warnOnce("an indexed draw past its index buffer (left out)");
                return;
            }
            i = ibOf(ib, k32);
        }
        if (!i)
            return;
        dev->SetIndices(i);
        if (verts == 0xFFFFFFFFu)
            verts = 65536;
        if (!verts)
            return;
        rec10528("DrawIndexed prog/vs/ps/prims", d->prog, (uintptr_t)p->vs, (uintptr_t)p->ps, (uint64_t)prims);
        hr = dev->DrawIndexedPrimitive(prim, 0, 0, verts, start, prims);
    }
    if (FAILED(hr))
    {
        ++D->failedDraws;
        failed(d->index ? "DrawIndexedPrimitive" : "DrawPrimitive", hr);
    }
    static int trace = -1;
    if (trace < 0)
    {
        const char *e = std::getenv("PS2X_10513_TRACE");
        trace = e ? std::atoi(e) : 0;
    }
    if (trace > 0)
    {
        --trace;
        std::fprintf(stderr, "[gfx] port 10513 draw: target %u %dx%d prog %u mode %u first %u count %u index %u (type 0x%x) verts %u hr 0x%08lx vp %d %d %d %d "
                             "scissor %d (%ld %ld %ld %ld) blend %d depth %d/%d cull %d mask %x regs vs %u ps %u inputs %x\n",
                     f, b.w, b.h, d->prog, d->mode, d->first, d->count, d->index, d->indexType, verts, (unsigned long)hr, s->viewport[0], s->viewport[1],
                     s->viewport[2], s->viewport[3], s->scissorTest, sc.left, sc.top, sc.right, sc.bottom, s->blend, s->depthTest, s->depthWrite, s->cull,
                     s->colorMask, p->vsInfo.regs, p->psInfo.regs, p->inputMask);
        for (int l = 0; l < PXR_ATTRIBS; ++l)
            if (p->inputMask & (1u << l))
            {
                const PxrAttrib &a = d->attribs[l];
                Buf *bb = a.buf ? get(D->bufs, a.buf) : nullptr;
                float v0[4] = {0, 0, 0, 0};
                if (bb && a.type == E_FLOAT && a.offset + 16 <= bb->bytes.size())
                    std::memcpy(v0, bb->bytes.data() + a.offset, (size_t)a.size * 4);
                std::fprintf(stderr, "    input %d: buf %u (%zu bytes) type 0x%x x%d norm %d stride %u offset %u first %g %g %g %g value %g %g %g %g\n", l, a.buf,
                             bb ? bb->bytes.size() : 0, a.type, a.size, a.norm, a.stride, a.offset, v0[0], v0[1], v0[2], v0[3], a.value[0], a.value[1],
                             a.value[2], a.value[3]);
            }
        for (size_t r = 0; r < p->vsRegs.size(); r += 4)
            std::fprintf(stderr, "    vs c%zu = %g %g %g %g\n", r / 4, p->vsRegs[r], p->vsRegs[r + 1], p->vsRegs[r + 2], p->vsRegs[r + 3]);
        if (f == 0)
        {
            uint8_t px[4] = {0, 0, 0, 0}, py[4] = {0, 0, 0, 0};
            readSurf(D->win.levels.size() ? D->win.levels[0] : levelSurf(D->win, 0), D->win.fmt, D->win.w, D->win.h, PXR_RGBA8, 300, 224, 1, 1, px, true);
            readSurf(levelSurf(D->win, 0), D->win.fmt, D->win.w, D->win.h, PXR_RGBA8, 60, 448 - 50, 1, 1, py, true);
            std::fprintf(stderr, "    window after: (300,224) %d %d %d  (60,398) %d %d %d\n", px[0], px[1], px[2], py[0], py[1], py[2]);
        }
        for (size_t r = 0; r < p->psRegs.size(); r += 4)
            std::fprintf(stderr, "    ps c%zu = %g %g %g %g\n", r / 4, p->psRegs[r], p->psRegs[r + 1], p->psRegs[r + 2], p->psRegs[r + 3]);
    }
}
void b_finish()
{
    IDirect3DQuery9 *q = nullptr;
    sceneOff();
    if (SUCCEEDED(D->dev->CreateQuery(D3DQUERYTYPE_EVENT, &q)))
    {
        q->Issue(D3DISSUE_END);
        for (int n = 0; n < 100000 && q->GetData(nullptr, 0, D3DGETDATA_FLUSH) == S_FALSE; ++n)
            Sleep(0);
        q->Release();
    }
}

/* ---------------------------------------------------------------- queries (port 10500's) */
uint32_t b_queryCreate() { return put(D->queries, new Query()); }
void b_queryDelete(uint32_t id)
{
    Query *q = get(D->queries, id);
    if (!q)
        return;
    rel(q->q);
    delete q;
    D->queries[id - 1] = nullptr;
}
void b_queryBegin(uint32_t id)
{
    Query *q = get(D->queries, id);
    if (!q)
        return;
    if (!q->q || q->timestamp)
    {
        rel(q->q);
        q->timestamp = 0;
        if (FAILED(D->dev->CreateQuery(D3DQUERYTYPE_OCCLUSION, &q->q)))
            return;
    }
    q->q->Issue(D3DISSUE_BEGIN);
}
void b_queryEnd(uint32_t id)
{
    Query *q = get(D->queries, id);
    if (q && q->q && !q->timestamp)
        q->q->Issue(D3DISSUE_END);
}
void b_queryTimestamp(uint32_t id)
{
    Query *q = get(D->queries, id);
    if (!q)
        return;
    if (!q->q || !q->timestamp)
    {
        rel(q->q);
        q->timestamp = 1;
        if (FAILED(D->dev->CreateQuery(D3DQUERYTYPE_TIMESTAMP, &q->q)))
            return;
    }
    q->q->Issue(D3DISSUE_END);
}
int b_queryResult(uint32_t id, uint64_t *value)
{
    Query *q = get(D->queries, id);
    if (!q)
        return -1;
    if (!q->q)
        return 0;
    if (q->timestamp)
    {
        if (!D->freq)
        {
            if (!D->freqQ && SUCCEEDED(D->dev->CreateQuery(D3DQUERYTYPE_TIMESTAMPFREQ, &D->freqQ)))
                D->freqQ->Issue(D3DISSUE_END);
            if (!D->freqQ || D->freqQ->GetData(&D->freq, sizeof D->freq, D3DGETDATA_FLUSH) != S_OK)
                return 0;
        }
        UINT64 t = 0;
        if (q->q->GetData(&t, sizeof t, D3DGETDATA_FLUSH) != S_OK)
            return 0;
        *value = (uint64_t)((double)t * 1e9 / (double)D->freq);
        return 1;
    }
    DWORD n = 0;
    if (q->q->GetData(&n, sizeof n, D3DGETDATA_FLUSH) != S_OK)
        return 0;
    *value = n;
    return 1;
}
const char *b_driverString(uint32_t name)
{
    if (name == E_VENDOR)
        return D->vendor;
    if (name == E_RENDERER)
        return D->renderer;
    if (name == E_VERSION)
        return "3.3 (DIRECTX 9 through the shared renderer base, port 10513)";
    return nullptr;
}

PxrBackend g_backend;

/* ---------------------------------------------------------------- the window */
bool makeWindowTarget()
{
    dropTex(D->win);
    dropTex(D->winDepth);
    const int w = (int)D->pp.BackBufferWidth, h = (int)D->pp.BackBufferHeight;
    if (!makeTex(D->win, PXR_RGBA8, w, h, 1, true))
        return false;
    /* (the window's depth: a plain depth target; nothing reads it as a texture) */
    D->winDepth.format = PXR_DEPTH24;
    D->winDepth.w = w;
    D->winDepth.h = h;
    D->winDepth.nLevels = 1;
    if (FAILED(D->dev->CreateDepthStencilSurface(w, h, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, FALSE, &D->winDepth.depthSurf, nullptr)))
        return false;
    D->winDepth.made = true;
    D->winDepth.vram = (long long)w * h * 4;
    pxrVramAdd(PXR_VRAM_TARGETS, D->winDepth.vram);
    D->curRt = D->curDs = (IDirect3DSurface9 *)(uintptr_t)1;
    return true;
}
bool resetDevice(int w, int h)
{
    rec10528("ResetDevice w/h", (uint64_t)w, (uint64_t)h);
    rel(D->back);
    for (auto &kv : D->dummy)
        kv.second->Release();
    D->dummy.clear();
    D->pp.BackBufferWidth = (UINT)(w > 0 ? w : 1);
    D->pp.BackBufferHeight = (UINT)(h > 0 ? h : 1);
    D->pp.PresentationInterval = D->vsync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
    sceneOff();
    const HRESULT hr = D->dev->ResetEx(&D->pp, nullptr);
    if (FAILED(hr))
    {
        failed("ResetEx (window size / vsync)", hr);
        return false;
    }
    baseStates();
    return makeWindowTarget();
}

void destroyAll()
{
    if (!D)
        return;
    sceneOff();
    for (Buf *b : D->bufs)
        if (b)
        {
            rel(b->vb), rel(b->ib[0]), rel(b->ib[1]);
            delete b;
        }
    for (Tex *t : D->texs)
        if (t)
        {
            dropTex(*t);
            delete t;
        }
    for (Target *t : D->targets)
        delete t;
    for (Prog *p : D->progs)
        if (p)
        {
            rel(p->vs), relPs10520(p);
            delete p;
        }
    for (Query *q : D->queries)
        if (q)
        {
            rel(q->q);
            delete q;
        }
    dropTex(D->win);
    dropTex(D->winDepth);
    for (auto &kv : D->stage)
        kv.second->Release();
    for (auto &o : D->stageOld10526) /* port 10526 */
        o.first->Release();
    D->stageOld10526.clear();
    freeDead10530(true); /* port 10530 */
    for (auto &kv : D->dummy)
        kv.second->Release();
    for (auto &kv : D->decls)
        kv.second->Release();
    rel(D->freqQ);
    rel(D->byteIb);
    rel(D->constVb);
    rel(D->black);
    rel(D->quadDecl);
    rel(D->fillPs);
    rel(D->quadPs);
    rel(D->quadVs);
    rel(D->back);
    rel(D->dev);
    rel(D->d3d);
    if (D->dll)
        FreeLibrary(D->dll);
    delete D;
    D = nullptr;
}
} // namespace

extern "C" {
int pxrD3d9Wanted10513(void)
{
    const char *e = std::getenv("PS2X_10513_OFF");
    if (e && e[0] && e[0] != '0')
    {
        static int told;
        if (!told++)
            std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9 as before (OpenGL on SDL_GPU on Direct3D 9; PS2X_10513_OFF=1)\n");
        return 0;
    }
    return 1;
}
int pxrD3d9On10513(void) { return g_on10513; }

int pxrD3d9Start10513(void *hwnd, int w, int h, int vsync)
{
    if (D)
        return g_on10513;
    HMODULE dll = LoadLibraryW(L"d3d9.dll");
    typedef HRESULT(WINAPI * CreateEx)(UINT, IDirect3D9Ex **);
    CreateEx create = dll ? (CreateEx)(void *)GetProcAddress(dll, "Direct3DCreate9Ex") : nullptr;
    if (!create)
    {
        std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9 couldn't start: d3d9.dll (Direct3DCreate9Ex) not found\n");
        if (dll)
            FreeLibrary(dll);
        return 0;
    }
    D = new Dev();
    D->dll = dll;
    D->hwnd = (HWND)hwnd;
    D->vsync = vsync != 0;
    HRESULT hr = create(D3D_SDK_VERSION, &D->d3d);
    const char *why = nullptr;
    if (FAILED(hr))
        why = "Direct3DCreate9Ex failed";
    if (!why)
    {
        D3DPRESENT_PARAMETERS &pp = D->pp;
        pp.BackBufferWidth = (UINT)(w > 0 ? w : 1);
        pp.BackBufferHeight = (UINT)(h > 0 ? h : 1);
        pp.BackBufferFormat = D3DFMT_X8R8G8B8;
        pp.BackBufferCount = 1;
        pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
        pp.hDeviceWindow = D->hwnd;
        pp.Windowed = TRUE;
        pp.EnableAutoDepthStencil = FALSE;
        pp.PresentationInterval = vsync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
        /* port 10523 (12-19, DIRECTX 9: "it always seems to go back to 240fps during gameplay", the laptop's screen
         * being 240 Hz, FPS LIMIT unlimited, vsync off): a windowed (borderless) Direct3D 9 picture with the old swap
         * (DISCARD) is shown by Windows' compositor once a screen refresh, whatever the interval. Now the flip swap of
         * Direct3D 9Ex (FLIPEX, two back buffers) and, with vsync off, each picture shown at once
         * (D3DPRESENT_FORCEIMMEDIATE), as OpenGL / Vulkan do. If the chip / Windows refuses it: DISCARD as before.
         * PS2X_10523_OFF=1: DISCARD */
        static const bool off10523 = [] {
            const char *e = std::getenv("PS2X_10523_OFF");
            return e && e[0] == '1';
        }();
        if (!off10523)
        {
            pp.SwapEffect = D3DSWAPEFFECT_FLIPEX;
            pp.BackBufferCount = 2;
        }
        /* (FPU_PRESERVE: Direct3D 9 would otherwise set the FPU to single precision for the whole game) */
        hr = D->d3d->CreateDeviceEx(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D->hwnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE, &pp, nullptr,
                                    &D->dev);
        if (FAILED(hr) && pp.SwapEffect == D3DSWAPEFFECT_FLIPEX)
        {
            std::fprintf(stderr, "[gfx] port 10523: DIRECTX 9: the flip swap was refused (0x%08lx): the old swap used\n", (unsigned long)hr);
            pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
            pp.BackBufferCount = 1;
            hr = D->d3d->CreateDeviceEx(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, D->hwnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_FPU_PRESERVE, &pp,
                                        nullptr, &D->dev);
        }
        else if (SUCCEEDED(hr) && pp.SwapEffect == D3DSWAPEFFECT_FLIPEX)
            std::fprintf(stderr, "[gfx] port 10523: DIRECTX 9: flip swap (FLIPEX)%s\n", vsync ? "" : ", each picture shown at once (vsync off)");
        if (FAILED(hr))
            why = "CreateDeviceEx failed";
    }
    if (!why)
    {
        static bool handler10528 = false;
        if (on10528() && !handler10528)
        {
            handler10528 = true;
            AddVectoredExceptionHandler(1, crash10528);
            std::fprintf(stderr, "[gfx] port 10528: DIRECTX 9: crash recorder on (last 256 backend steps printed on a crash)\n");
        }
        D->dev->GetDeviceCaps(&D->caps);
        if (D->caps.PixelShaderVersion < D3DPS_VERSION(3, 0) || D->caps.VertexShaderVersion < D3DVS_VERSION(3, 0))
            why = "the graphics chip has no shader model 3";
    }
    if (!why)
    {
        D3DDISPLAYMODE mode{};
        D->d3d->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode);
        D->intz = SUCCEEDED(D->d3d->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, mode.Format, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, kIntz));
        D->d3d->GetAdapterIdentifier(D3DADAPTER_DEFAULT, 0, &D->id);
        const DWORD v = D->id.VendorId;
        std::snprintf(D->vendor, sizeof D->vendor, "%s",
                      v == 0x1002 || v == 0x1022 ? "ATI Technologies Inc." : v == 0x10DE ? "NVIDIA Corporation" : v == 0x8086 ? "Intel" : "DIRECTX 9");
        std::snprintf(D->renderer, sizeof D->renderer, "%s", D->id.Description);
        baseStates();
        if (!makeHelpers())
            why = "the helper shaders didn't build (d3dcompiler_47.dll)";
        else if (!makeWindowTarget())
            why = "the window's picture couldn't be made";
    }
    if (why)
    {
        std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9 couldn't start as the shared base's backend (%s, 0x%08lx): as before\n", why, (unsigned long)hr);
        destroyAll();
        return 0;
    }
    PxrBackend &b = g_backend;
    std::memset(&b, 0, sizeof b);
    b.name = "directx9";
    b.bufCreate = b_bufCreate;
    b.bufData = b_bufData;
    b.bufSubData = b_bufSubData;
    b.bufDelete = b_bufDelete;
    b.texCreate = b_texCreate;
    b.texImage = b_texImage;
    b.texUpload = b_texUpload;
    b.texParams = b_texParams;
    b.texSwizzle = b_texSwizzle;
    b.texMipmaps = b_texMipmaps;
    b.texRead = b_texRead;
    b.texCopyFromTarget = b_texCopyFromTarget;
    b.texCopy = b_texCopy;
    b.texDelete = b_texDelete;
    b.texInfo = b_texInfo;
    b.targetCreate = b_targetCreate;
    b.targetAttach = b_targetAttach;
    b.targetDelete = b_targetDelete;
    b.targetInfo = b_targetInfo;
    b.clear = b_clear;
    b.blit = b_blit;
    b.readPixels = b_readPixels;
    b.progCreate = b_progCreate;
    b.progLink = b_progLink;
    b.progLog = b_progLog;
    b.progUniformInfo = b_progUniformInfo;
    b.progAttribInfo = b_progAttribInfo;
    b.progDelete = b_progDelete;
    b.uniformLocation = b_uniformLocation;
    b.attribLocation = b_attribLocation;
    b.uniform = b_uniform;
    b.getUniform = b_getUniform;
    b.blockIndex = b_blockIndex;
    b.blockBinding = b_blockBinding;
    b.draw = b_draw;
    b.finish = b_finish;
    b.maxTextureSize = (int)(D->caps.MaxTextureWidth < D->caps.MaxTextureHeight ? D->caps.MaxTextureWidth : D->caps.MaxTextureHeight);
    b.maxAnisotropy = (float)(D->caps.MaxAnisotropy ? D->caps.MaxAnisotropy : 1);
    b.queryCreate = b_queryCreate;
    b.queryDelete = b_queryDelete;
    b.queryBegin = b_queryBegin;
    b.queryEnd = b_queryEnd;
    b.queryTimestamp = b_queryTimestamp;
    b.queryResult = b_queryResult;
    b.progBinary = nullptr; /* (the shaders are kept on disk by 6650: gs_shaders\sm3_<hash>.bin) */
    b.progLoadBinary = nullptr;
    b.driverString = b_driverString;
    pxrUse(&b);
    pxrGlBaseMark10513(1);
    g_on10513 = 1;
    std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9 (Direct3D 9Ex) as the shared renderer base's own backend on %s, %ux%u%s\n", D->id.Description,
                 D->pp.BackBufferWidth, D->pp.BackBufferHeight, D->intz ? "" : " (no INTZ: depth can't be read as a texture)");
    return 1;
}

void pxrD3d9Present10513(void)
{
    if (!D)
        return;
    RECT cr{};
    GetClientRect(D->hwnd, &cr);
    const int w = cr.right - cr.left, h = cr.bottom - cr.top;
    if (w > 0 && h > 0 && ((UINT)w != D->pp.BackBufferWidth || (UINT)h != D->pp.BackBufferHeight))
    {
        resetDevice(w, h);
        return; /* (this frame was drawn for the old size) */
    }
    if (!D->back && FAILED(D->dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &D->back)))
        return;
    /* our window picture (OpenGL's rows: row 0 at the bottom) turned over into the back buffer */
    setRt(D->back, nullptr, (int)D->pp.BackBufferWidth, (int)D->pp.BackBufferHeight);
    rs(D3DRS_SCISSORTESTENABLE, TRUE);
    quadFrom(D->win.tex, 0, 0, 0, 0, (float)D->rtW, (float)D->rtH, 0, 1, 1, 0);
    texSet(0, 0, nullptr);
    sceneOff();
    /* (port 10523: with the flip swap and vsync off, shown at once; the next back buffer asked for again) */
    const bool flip10523 = D->pp.SwapEffect == D3DSWAPEFFECT_FLIPEX;
    ++g_frame10528;
    rec10528("Present");
    const HRESULT hr = D->dev->PresentEx(nullptr, nullptr, nullptr, nullptr, flip10523 && !D->vsync ? D3DPRESENT_FORCEIMMEDIATE : 0);
    if (flip10523)
    {
        if (D->curRt == D->back)
            D->curRt = nullptr;
        rel(D->back);
    }
    /* port 10526: upload surfaces let go of 3 or more pictures ago freed now */
    ++D->presents10526;
    for (size_t i = 0; i < D->stageOld10526.size();)
        if (D->presents10526 - D->stageOld10526[i].second >= 3)
        {
            D->stageOld10526[i].first->Release();
            D->stageOld10526[i] = D->stageOld10526.back();
            D->stageOld10526.pop_back();
        }
        else
            ++i;
    freeDead10530(false); /* port 10530 */
    if (hr == D3DERR_DEVICELOST || hr == D3DERR_DEVICEHUNG || hr == D3DERR_DEVICEREMOVED)
        failed("PresentEx (the device was lost)", hr);
    static int told;
    if (!told && (D->unsupported || D->failedDraws))
    {
        told = 1;
        std::fprintf(stderr, "[gfx] port 10513: DIRECTX 9: %llu draws left out (vertex data without a Direct3D 9 match), %llu failed\n",
                     (unsigned long long)D->unsupported, (unsigned long long)D->failedDraws);
    }
}
void pxrD3d9Resize10513(int w, int h)
{
    if (D && w > 0 && h > 0 && ((UINT)w != D->pp.BackBufferWidth || (UINT)h != D->pp.BackBufferHeight))
        resetDevice(w, h);
}
void pxrD3d9Vsync10513(int on)
{
    if (!D || D->vsync == (on != 0))
        return;
    D->vsync = on != 0;
    resetDevice((int)D->pp.BackBufferWidth, (int)D->pp.BackBufferHeight);
}
void pxrD3d9Stop10513(void)
{
    if (!D)
        return;
    pxrGlForget();
    pxrGlBaseMark10513(0);
    pxrUse(nullptr);
    destroyAll();
    g_on10513 = 0;
}
}
#else /* not Windows (or no PS2X_GLGPU): no DIRECTX 9 here */
extern "C" {
int pxrD3d9Wanted10513(void) { return 0; }
int pxrD3d9On10513(void) { return 0; }
int pxrD3d9Start10513(void *, int, int, int) { return 0; }
void pxrD3d9Present10513(void) {}
void pxrD3d9Resize10513(int, int) {}
void pxrD3d9Vsync10513(int) {}
void pxrD3d9Stop10513(void) {}
}
#endif
