// port 6650: see ps2x_gpu9.h. The SDL_GPU calls ps2x_glgpu.cpp makes, on Direct3D 9Ex (d3d9.dll, part of every
// Windows; opened at run time, nothing shipped). Direct3D 9 draws as it is told (no command buffers), so a command
// buffer here is only a token, a copy pass runs at once, and a fence is always done.
//  - Textures: every colour format is drawable (RENDERTARGET) where the chip allows it, so copies and blits are
//    StretchRect. RGBA8 is A8R8G8B8 (bytes turned round on the way in and out); R8 and RG8 are A8R8G8B8 too (so they
//    read back as (r, 0, 0, 1) / (r, g, 0, 1), as in OpenGL); depth that is read as a texture is INTZ.
//  - Uploads go through a system-memory surface (UpdateSurface); read backs through GetRenderTargetData.
//  - Vertex buffers are dynamic (a "cycled" upload is a D3DLOCK_DISCARD); an index buffer keeps a copy of its bytes,
//    as Direct3D 9 wants its index size when it is made and SDL_GPU gives it at the draw.
//  - Pipelines: a vertex declaration (each attribute TEXCOORD<location>) and the render states, set when bound.
//  - Uniforms: the std140 block's bytes into float registers c0..; its int / uint / bool values made floats (Sm3Info).
//  - Present: a blit into the back buffer (turned over: a quad of our own), then PresentEx.
#include "ps2x_gpu9.h"
#include "ps2x_glgpu_hlsl.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <d3d9.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps2x::gpu9
{
bool g_on = false;

namespace
{
const D3DFORMAT kIntz = static_cast<D3DFORMAT>(MAKEFOURCC('I', 'N', 'T', 'Z'));

struct Tex
{
    IDirect3DTexture9 *tex = nullptr; // (null for a depth-only surface or the back buffer)
    IDirect3DSurface9 *surf = nullptr; // a depth-only target, or the back buffer
    std::vector<IDirect3DSurface9 *> levels;
    D3DFORMAT fmt = D3DFMT_UNKNOWN;
    SDL_GPUTextureFormat sfmt = SDL_GPU_TEXTUREFORMAT_INVALID;
    uint32_t w = 0, h = 0, nLevels = 1;
    bool depth = false, rt = false, swapRB = false, backbuffer = false;
    int expand = 0; // 1: R8 held as A8R8G8B8, 2: RG8 held as A8R8G8B8
};
struct Buf
{
    IDirect3DVertexBuffer9 *vb = nullptr;
    uint32_t size = 0;
    bool index = false;
    std::vector<uint8_t> bytes; // (index buffers)
    IDirect3DIndexBuffer9 *ib[2] = {nullptr, nullptr}; // 16-bit, 32-bit
    bool fresh[2] = {false, false};
};
struct TBuf
{
    std::vector<uint8_t> mem;
};
struct Sampler
{
    DWORD minF, magF, mipF, addrU, addrV, maxMip;
};
struct Shader
{
    IDirect3DVertexShader9 *vs = nullptr;
    IDirect3DPixelShader9 *ps = nullptr;
    ps2x::glgpu::Sm3Info info;
};
struct Pipe
{
    Shader *vs = nullptr, *ps = nullptr;
    IDirect3DVertexDeclaration9 *decl = nullptr;
    UINT stride[16] = {};
    uint32_t numBuffers = 0;
    D3DPRIMITIVETYPE prim = D3DPT_TRIANGLELIST;
    SDL_GPUPrimitiveType sprim = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    std::vector<std::pair<D3DRENDERSTATETYPE, DWORD>> states;
    bool unsupported = false;
};
struct Cmd
{
    bool present = false;
};
struct Binding
{
    Buf *buf = nullptr;
    uint32_t offset = 0;
};
struct SamplerSlot
{
    IDirect3DBaseTexture9 *tex = nullptr;
    Sampler s{};
    bool set = false;
};

struct Device
{
    HMODULE dll = nullptr;
    IDirect3D9Ex *d3d = nullptr;
    IDirect3DDevice9Ex *dev = nullptr;
    HWND hwnd = nullptr;
    SDL_Window *win = nullptr;
    D3DPRESENT_PARAMETERS pp{};
    D3DCAPS9 caps{};
    bool intz = false;
    Tex back; // the back buffer, as a texture
    // internal quad (blits into the back buffer, turned over)
    IDirect3DVertexShader9 *quadVs = nullptr;
    IDirect3DPixelShader9 *quadPs = nullptr;
    IDirect3DVertexDeclaration9 *quadDecl = nullptr;
    // system-memory surfaces (uploads / read backs), by format and size
    std::mutex stageMutex;
    std::unordered_map<uint64_t, IDirect3DSurface9 *> stage;
    // colour targets for passes with depth only, by size
    std::unordered_map<uint64_t, IDirect3DSurface9 *> dummy;
    // the render thread's state
    Pipe *pipe = nullptr;
    Shader *boundVs = nullptr, *boundPs = nullptr;
    Binding vb[16];
    Binding ib;
    SDL_GPUIndexElementSize ibSize = SDL_GPU_INDEXELEMENTSIZE_16BIT;
    std::vector<uint8_t> uni[2]; // pushed bytes: vertex, fragment
    bool uniDirty[2] = {true, true};
    float vpW = 1, vpH = 1;          // (the viewport asked for)
    float vpFix[4] = {1, 1, 0, 0};   // port 6652: its scale / offset into the part of it Direct3D 9 was given
    bool vpDirty = true;
    SamplerSlot slots[2][16]; // vertex, fragment
    uint32_t rtW = 0, rtH = 0;
    std::atomic<uint64_t> unsupportedDraws{0};
    std::atomic<uint64_t> failedDraws{0};
    bool inScene = false; // port 6654: between BeginScene and EndScene
};
Device *D = nullptr;

void warnOnce(const char *what)
{
    static std::mutex m;
    static std::vector<std::string> said;
    std::lock_guard<std::mutex> lock(m);
    for (const std::string &s : said)
        if (s == what)
            return;
    said.emplace_back(what);
    std::fprintf(stderr, "[gfx] port 6650: DIRECTX 9: %s\n", what);
}

void failed(const char *what, HRESULT hr)
{
    char b[256];
    std::snprintf(b, sizeof b, "%s failed (0x%08lx)", what, static_cast<unsigned long>(hr));
    warnOnce(b);
}

// port 6654: Direct3D 9 draws only between BeginScene and EndScene; without them every draw failed INVALIDCALL (the Ally's
// black window and empty targets, 6652's "DrawIndexedPrimitive failed" with sound numbers). A scene is begun at the first
// draw and ended before what wants none open: a StretchRect, a read back, an upload's UpdateSurface, PresentEx, ResetEx
void sceneOn()
{
    if (D->inScene)
        return;
    const HRESULT hr = D->dev->BeginScene();
    if (FAILED(hr))
    {
        failed("BeginScene", hr);
        return;
    }
    D->inScene = true;
}
void sceneOff()
{
    if (!D->inScene)
        return;
    D->dev->EndScene();
    D->inScene = false;
}

template <class T> void rel(T *&p)
{
    if (p)
        p->Release();
    p = nullptr;
}

Tex *T(SDL_GPUTexture *t) { return reinterpret_cast<Tex *>(t); }
Buf *B(SDL_GPUBuffer *b) { return reinterpret_cast<Buf *>(b); }
TBuf *TB(SDL_GPUTransferBuffer *b) { return reinterpret_cast<TBuf *>(b); }

// ---------------------------------------------------------------- formats
struct Fmt
{
    D3DFORMAT d3d;
    uint32_t sdlBpp, d3dBpp;
    bool swapRB;
    int expand;
    bool depth;
};
Fmt fmtOf(SDL_GPUTextureFormat f)
{
    switch (f)
    {
    case SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM: return {D3DFMT_A8R8G8B8, 4, 4, true, 0, false};
    case SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM: return {D3DFMT_A8R8G8B8, 4, 4, false, 0, false};
    case SDL_GPU_TEXTUREFORMAT_R8_UNORM: return {D3DFMT_A8R8G8B8, 1, 4, false, 1, false};
    case SDL_GPU_TEXTUREFORMAT_R8G8_UNORM: return {D3DFMT_A8R8G8B8, 2, 4, false, 2, false};
    case SDL_GPU_TEXTUREFORMAT_R16_FLOAT: return {D3DFMT_R16F, 2, 2, false, 0, false};
    case SDL_GPU_TEXTUREFORMAT_R32_FLOAT: return {D3DFMT_R32F, 4, 4, false, 0, false};
    case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT: return {D3DFMT_A16B16G16R16F, 8, 8, false, 0, false};
    case SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT: return {D3DFMT_A32B32G32R32F, 16, 16, false, 0, false};
    case SDL_GPU_TEXTUREFORMAT_D16_UNORM:
    case SDL_GPU_TEXTUREFORMAT_D24_UNORM:
    case SDL_GPU_TEXTUREFORMAT_D32_FLOAT:
    case SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT:
    case SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT: return {D3DFMT_D24S8, 4, 4, false, 0, true};
    default: return {D3DFMT_UNKNOWN, 4, 4, false, 0, false};
    }
}

// rows of SDL's layout to Direct3D's (and back)
void toD3d(const Tex &t, const uint8_t *src, uint32_t srcPitch, uint8_t *dst, uint32_t dstPitch, uint32_t w, uint32_t h)
{
    const Fmt f = fmtOf(t.sfmt);
    for (uint32_t y = 0; y < h; ++y)
    {
        const uint8_t *s = src + static_cast<size_t>(y) * srcPitch;
        uint8_t *d = dst + static_cast<size_t>(y) * dstPitch;
        if (t.expand == 1)
            for (uint32_t x = 0; x < w; ++x)
            {
                d[x * 4 + 0] = 0;    // B
                d[x * 4 + 1] = 0;    // G
                d[x * 4 + 2] = s[x]; // R
                d[x * 4 + 3] = 255;
            }
        else if (t.expand == 2)
            for (uint32_t x = 0; x < w; ++x)
            {
                d[x * 4 + 0] = 0;
                d[x * 4 + 1] = s[x * 2 + 1];
                d[x * 4 + 2] = s[x * 2];
                d[x * 4 + 3] = 255;
            }
        else if (t.swapRB)
            for (uint32_t x = 0; x < w; ++x)
            {
                d[x * 4 + 0] = s[x * 4 + 2];
                d[x * 4 + 1] = s[x * 4 + 1];
                d[x * 4 + 2] = s[x * 4 + 0];
                d[x * 4 + 3] = s[x * 4 + 3];
            }
        else
            std::memcpy(d, s, static_cast<size_t>(w) * f.sdlBpp);
    }
}
void fromD3d(const Tex &t, const uint8_t *src, uint32_t srcPitch, uint8_t *dst, uint32_t dstPitch, uint32_t w, uint32_t h)
{
    const Fmt f = fmtOf(t.sfmt);
    for (uint32_t y = 0; y < h; ++y)
    {
        const uint8_t *s = src + static_cast<size_t>(y) * srcPitch;
        uint8_t *d = dst + static_cast<size_t>(y) * dstPitch;
        if (t.expand == 1)
            for (uint32_t x = 0; x < w; ++x)
                d[x] = s[x * 4 + 2];
        else if (t.expand == 2)
            for (uint32_t x = 0; x < w; ++x)
            {
                d[x * 2] = s[x * 4 + 2];
                d[x * 2 + 1] = s[x * 4 + 1];
            }
        else if (t.swapRB || t.backbuffer)
            for (uint32_t x = 0; x < w; ++x)
            {
                d[x * 4 + 0] = s[x * 4 + 2];
                d[x * 4 + 1] = s[x * 4 + 1];
                d[x * 4 + 2] = s[x * 4 + 0];
                d[x * 4 + 3] = t.backbuffer ? 255 : s[x * 4 + 3];
            }
        else
            std::memcpy(d, s, static_cast<size_t>(w) * f.sdlBpp);
    }
}

IDirect3DSurface9 *levelSurf(Tex &t, uint32_t level)
{
    if (t.surf)
        return t.surf;
    if (!t.tex || level >= t.nLevels)
        return nullptr;
    if (t.levels.size() < t.nLevels)
        t.levels.resize(t.nLevels, nullptr);
    if (!t.levels[level])
        t.tex->GetSurfaceLevel(level, &t.levels[level]);
    return t.levels[level];
}
uint32_t levelW(const Tex &t, uint32_t l) { return std::max(1u, t.w >> l); }
uint32_t levelH(const Tex &t, uint32_t l) { return std::max(1u, t.h >> l); }

// a system-memory surface (caller holds stageMutex)
IDirect3DSurface9 *stageSurf(D3DFORMAT f, uint32_t w, uint32_t h)
{
    const uint64_t key = (static_cast<uint64_t>(f) << 40) ^ (static_cast<uint64_t>(w) << 20) ^ h;
    auto it = D->stage.find(key);
    if (it != D->stage.end())
        return it->second;
    if (D->stage.size() > 64) // (a small cache: sizes come and go)
    {
        for (auto &[k, s] : D->stage)
            s->Release();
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

// ---------------------------------------------------------------- states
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
    d->SetRenderState(D3DRS_TWOSIDEDSTENCILMODE, TRUE);
    d->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    d->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    for (int s = 0; s < 2; ++s)
        for (auto &slot : D->slots[s])
            slot = SamplerSlot{};
    D->pipe = nullptr;
    D->boundVs = nullptr;
    D->boundPs = nullptr;
    D->uniDirty[0] = D->uniDirty[1] = true;
    D->vpDirty = true;
}

D3DBLEND blendOf(SDL_GPUBlendFactor f)
{
    switch (f)
    {
    case SDL_GPU_BLENDFACTOR_ZERO: return D3DBLEND_ZERO;
    case SDL_GPU_BLENDFACTOR_ONE: return D3DBLEND_ONE;
    case SDL_GPU_BLENDFACTOR_SRC_COLOR: return D3DBLEND_SRCCOLOR;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR: return D3DBLEND_INVSRCCOLOR;
    case SDL_GPU_BLENDFACTOR_DST_COLOR: return D3DBLEND_DESTCOLOR;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_COLOR: return D3DBLEND_INVDESTCOLOR;
    case SDL_GPU_BLENDFACTOR_SRC_ALPHA: return D3DBLEND_SRCALPHA;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA: return D3DBLEND_INVSRCALPHA;
    case SDL_GPU_BLENDFACTOR_DST_ALPHA: return D3DBLEND_DESTALPHA;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA: return D3DBLEND_INVDESTALPHA;
    case SDL_GPU_BLENDFACTOR_CONSTANT_COLOR: return D3DBLEND_BLENDFACTOR;
    case SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR: return D3DBLEND_INVBLENDFACTOR;
    case SDL_GPU_BLENDFACTOR_SRC_ALPHA_SATURATE: return D3DBLEND_SRCALPHASAT;
    default: return D3DBLEND_ONE;
    }
}
D3DBLENDOP blendOpOf(SDL_GPUBlendOp o)
{
    switch (o)
    {
    case SDL_GPU_BLENDOP_SUBTRACT: return D3DBLENDOP_SUBTRACT;
    case SDL_GPU_BLENDOP_REVERSE_SUBTRACT: return D3DBLENDOP_REVSUBTRACT;
    case SDL_GPU_BLENDOP_MIN: return D3DBLENDOP_MIN;
    case SDL_GPU_BLENDOP_MAX: return D3DBLENDOP_MAX;
    default: return D3DBLENDOP_ADD;
    }
}
D3DCMPFUNC cmpOf(SDL_GPUCompareOp c)
{
    switch (c)
    {
    case SDL_GPU_COMPAREOP_NEVER: return D3DCMP_NEVER;
    case SDL_GPU_COMPAREOP_LESS: return D3DCMP_LESS;
    case SDL_GPU_COMPAREOP_EQUAL: return D3DCMP_EQUAL;
    case SDL_GPU_COMPAREOP_LESS_OR_EQUAL: return D3DCMP_LESSEQUAL;
    case SDL_GPU_COMPAREOP_GREATER: return D3DCMP_GREATER;
    case SDL_GPU_COMPAREOP_NOT_EQUAL: return D3DCMP_NOTEQUAL;
    case SDL_GPU_COMPAREOP_GREATER_OR_EQUAL: return D3DCMP_GREATEREQUAL;
    default: return D3DCMP_ALWAYS;
    }
}
D3DSTENCILOP stencilOpOf(SDL_GPUStencilOp o)
{
    switch (o)
    {
    case SDL_GPU_STENCILOP_ZERO: return D3DSTENCILOP_ZERO;
    case SDL_GPU_STENCILOP_REPLACE: return D3DSTENCILOP_REPLACE;
    case SDL_GPU_STENCILOP_INCREMENT_AND_CLAMP: return D3DSTENCILOP_INCRSAT;
    case SDL_GPU_STENCILOP_DECREMENT_AND_CLAMP: return D3DSTENCILOP_DECRSAT;
    case SDL_GPU_STENCILOP_INVERT: return D3DSTENCILOP_INVERT;
    case SDL_GPU_STENCILOP_INCREMENT_AND_WRAP: return D3DSTENCILOP_INCR;
    case SDL_GPU_STENCILOP_DECREMENT_AND_WRAP: return D3DSTENCILOP_DECR;
    default: return D3DSTENCILOP_KEEP;
    }
}
bool declTypeOf(SDL_GPUVertexElementFormat f, BYTE &t)
{
    switch (f)
    {
    case SDL_GPU_VERTEXELEMENTFORMAT_FLOAT: t = D3DDECLTYPE_FLOAT1; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2: t = D3DDECLTYPE_FLOAT2; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3: t = D3DDECLTYPE_FLOAT3; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4: t = D3DDECLTYPE_FLOAT4; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM: t = D3DDECLTYPE_UBYTE4N; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4: t = D3DDECLTYPE_UBYTE4; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_SHORT2: t = D3DDECLTYPE_SHORT2; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_SHORT4: t = D3DDECLTYPE_SHORT4; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_SHORT2_NORM: t = D3DDECLTYPE_SHORT2N; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_SHORT4_NORM: t = D3DDECLTYPE_SHORT4N; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_USHORT2_NORM: t = D3DDECLTYPE_USHORT2N; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_USHORT4_NORM: t = D3DDECLTYPE_USHORT4N; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_HALF2: t = D3DDECLTYPE_FLOAT16_2; return true;
    case SDL_GPU_VERTEXELEMENTFORMAT_HALF4: t = D3DDECLTYPE_FLOAT16_4; return true;
    default: return false;
    }
}

// ---------------------------------------------------------------- the back buffer
bool resetDevice(uint32_t w, uint32_t h)
{
    rel(D->back.surf);
    for (auto &[k, s] : D->dummy)
        s->Release();
    D->dummy.clear();
    D->pp.BackBufferWidth = std::max(1u, w);
    D->pp.BackBufferHeight = std::max(1u, h);
    sceneOff(); // port 6654
    const HRESULT hr = D->dev->ResetEx(&D->pp, nullptr);
    if (FAILED(hr))
    {
        failed("ResetEx (window size / vsync)", hr);
        return false;
    }
    baseStates();
    return true;
}

bool backBuffer()
{
    if (D->back.surf)
        return true;
    const HRESULT hr = D->dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &D->back.surf);
    if (FAILED(hr))
    {
        failed("GetBackBuffer", hr);
        return false;
    }
    D->back.backbuffer = true;
    D->back.rt = true;
    D->back.fmt = D->pp.BackBufferFormat;
    D->back.sfmt = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
    D->back.w = D->pp.BackBufferWidth;
    D->back.h = D->pp.BackBufferHeight;
    return true;
}

// a colour target for a pass with depth only (Direct3D 9 always wants one), nothing written to it
IDirect3DSurface9 *dummyTarget(uint32_t w, uint32_t h)
{
    const uint64_t key = (static_cast<uint64_t>(w) << 32) | h;
    auto it = D->dummy.find(key);
    if (it != D->dummy.end())
        return it->second;
    IDirect3DSurface9 *s = nullptr;
    const HRESULT hr = D->dev->CreateRenderTarget(w, h, D3DFMT_A8R8G8B8, D3DMULTISAMPLE_NONE, 0, FALSE, &s, nullptr);
    if (FAILED(hr))
    {
        failed("a colour target for a depth-only pass", hr);
        return nullptr;
    }
    D->dummy[key] = s;
    return s;
}

// the quad of our own (blits turned over, or from a texture that can't be a StretchRect source)
bool makeQuad()
{
    static const char *vs = "struct I { float4 p : POSITION; float2 t : TEXCOORD0; };\n"
                            "struct O { float4 p : POSITION; float2 t : TEXCOORD0; };\n"
                            "O main(I i) { O o; o.p = i.p; o.t = i.t; return o; }\n";
    static const char *ps = "sampler2D s : register(s0);\n"
                            "float4 lod : register(c0);\n"
                            "float4 main(float2 t : TEXCOORD0) : COLOR0 { return tex2Dlod(s, float4(t, 0.0, lod.x)); }\n";
    std::vector<uint8_t> v, p;
    std::string why;
    if (!ps2x::glgpu::hlslToBytecode(vs, "vs_3_0", v, why) || !ps2x::glgpu::hlslToBytecode(ps, "ps_3_0", p, why))
    {
        std::fprintf(stderr, "[gfx] port 6650: DIRECTX 9: the blit shaders didn't build: %s\n", why.c_str());
        return false;
    }
    if (FAILED(D->dev->CreateVertexShader(reinterpret_cast<const DWORD *>(v.data()), &D->quadVs)) ||
        FAILED(D->dev->CreatePixelShader(reinterpret_cast<const DWORD *>(p.data()), &D->quadPs)))
        return false;
    const D3DVERTEXELEMENT9 el[] = {{0, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
                                    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
                                    D3DDECL_END()};
    return SUCCEEDED(D->dev->CreateVertexDeclaration(el, &D->quadDecl));
}

void quadBlit(const SDL_GPUBlitInfo &bi)
{
    Tex *src = T(bi.source.texture), *dst = T(bi.destination.texture);
    IDirect3DDevice9Ex *d = D->dev;
    IDirect3DSurface9 *ds = levelSurf(*dst, bi.destination.mip_level);
    if (!src->tex || !ds)
    {
        warnOnce("a blit from a target that can't be read as a texture (left out)");
        return;
    }
    const float W = static_cast<float>(levelW(*dst, bi.destination.mip_level)), H = static_cast<float>(levelH(*dst, bi.destination.mip_level));
    const float SW = static_cast<float>(levelW(*src, bi.source.mip_level)), SH = static_cast<float>(levelH(*src, bi.source.mip_level));
    d->SetRenderTarget(0, ds);
    d->SetDepthStencilSurface(nullptr);
    D3DVIEWPORT9 vp{0, 0, static_cast<DWORD>(W), static_cast<DWORD>(H), 0.0f, 1.0f};
    d->SetViewport(&vp);
    if (bi.load_op == SDL_GPU_LOADOP_CLEAR)
        d->Clear(0, nullptr, D3DCLEAR_TARGET, D3DCOLOR_COLORVALUE(bi.clear_color.r, bi.clear_color.g, bi.clear_color.b, bi.clear_color.a), 1.0f, 0);
    d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    d->SetRenderState(D3DRS_ZENABLE, FALSE);
    d->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    d->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF);
    d->SetVertexShader(D->quadVs);
    d->SetPixelShader(D->quadPs);
    d->SetVertexDeclaration(D->quadDecl);
    d->SetTexture(0, src->tex);
    const DWORD filt = bi.filter == SDL_GPU_FILTER_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    d->SetSamplerState(0, D3DSAMP_MINFILTER, filt);
    d->SetSamplerState(0, D3DSAMP_MAGFILTER, filt);
    d->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
    d->SetSamplerState(0, D3DSAMP_MAXMIPLEVEL, 0);
    d->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    d->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    const float lod[4] = {static_cast<float>(bi.source.mip_level), 0, 0, 0};
    d->SetPixelShaderConstantF(0, lod, 1);
    // the quad in clip space, moved half a pixel (Direct3D 9's pixel centres)
    const float x0 = bi.destination.x / W * 2.0f - 1.0f - 1.0f / W, x1 = (bi.destination.x + bi.destination.w) / W * 2.0f - 1.0f - 1.0f / W;
    const float y0 = 1.0f - bi.destination.y / H * 2.0f + 1.0f / H, y1 = 1.0f - (bi.destination.y + bi.destination.h) / H * 2.0f + 1.0f / H;
    float u0 = bi.source.x / SW, u1 = (bi.source.x + bi.source.w) / SW;
    float v0 = bi.source.y / SH, v1 = (bi.source.y + bi.source.h) / SH;
    if (bi.flip_mode & SDL_FLIP_HORIZONTAL)
        std::swap(u0, u1);
    if (bi.flip_mode & SDL_FLIP_VERTICAL)
        std::swap(v0, v1);
    const float q[4][6] = {{x0, y0, 0, 1, u0, v0}, {x1, y0, 0, 1, u1, v0}, {x0, y1, 0, 1, u0, v1}, {x1, y1, 0, 1, u1, v1}};
    sceneOn(); // port 6654
    d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof q[0]);
    d->SetTexture(0, nullptr);
    d->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    // (the state the pipelines set is set again at the next bind)
    D->pipe = nullptr;
    D->boundVs = nullptr;
    D->boundPs = nullptr;
    D->slots[1][0] = SamplerSlot{};
    D->uniDirty[1] = true;
}

// ---------------------------------------------------------------- draws
void applyUniforms(int stage)
{
    Shader *s = stage == 0 ? D->boundVs : D->boundPs;
    if (!s)
        return;
    const ps2x::glgpu::Sm3Info &info = s->info;
    if (D->uniDirty[stage] && info.regs)
    {
        std::vector<float> regs(static_cast<size_t>(info.regs) * 4, 0.0f);
        const std::vector<uint8_t> &u = D->uni[stage];
        if (info.identity)
            std::memcpy(regs.data(), u.data(), std::min(u.size(), regs.size() * 4));
        const size_t have = u.size() / 4;
        for (const ps2x::glgpu::Sm3Move &m : info.moves) // (ints made floats; port 6651: a block laid out again)
            if (m.dst < regs.size() && m.src < have)
            {
                if (m.isInt)
                {
                    int32_t i;
                    std::memcpy(&i, u.data() + m.src * 4, 4);
                    regs[m.dst] = static_cast<float>(i);
                }
                else
                    std::memcpy(&regs[m.dst], u.data() + m.src * 4, 4);
            }
        if (stage == 0)
            D->dev->SetVertexShaderConstantF(0, regs.data(), info.regs);
        else
            D->dev->SetPixelShaderConstantF(0, regs.data(), info.regs);
    }
    D->uniDirty[stage] = false;
    if (stage == 0 && info.halfPixelReg != ~0u && D->vpDirty)
    {
        const float hp[4] = {1.0f / D->vpW, 1.0f / D->vpH, 0.0f, 0.0f};
        D->dev->SetVertexShaderConstantF(info.halfPixelReg, hp, 1);
        if (info.viewportReg != ~0u) // port 6652
            D->dev->SetVertexShaderConstantF(info.viewportReg, D->vpFix, 1);
        D->vpDirty = false;
    }
}

bool beforeDraw()
{
    Pipe *p = D->pipe;
    if (!p)
        return false;
    if (p->unsupported)
    {
        ++D->unsupportedDraws;
        return false;
    }
    sceneOn(); // port 6654
    for (uint32_t i = 0; i < p->numBuffers; ++i)
    {
        const Binding &b = D->vb[i];
        if (!b.buf || !b.buf->vb)
            return false;
        D->dev->SetStreamSource(i, b.buf->vb, b.offset, p->stride[i]);
    }
    applyUniforms(0);
    applyUniforms(1);
    return true;
}

UINT primCount(SDL_GPUPrimitiveType t, Uint32 n)
{
    switch (t)
    {
    case SDL_GPU_PRIMITIVETYPE_TRIANGLELIST: return n / 3;
    case SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP: return n >= 3 ? n - 2 : 0;
    case SDL_GPU_PRIMITIVETYPE_LINELIST: return n / 2;
    case SDL_GPU_PRIMITIVETYPE_LINESTRIP: return n >= 2 ? n - 1 : 0;
    default: return n;
    }
}

void setSamplers(int stage, Uint32 first, const SDL_GPUTextureSamplerBinding *b, Uint32 n)
{
    for (Uint32 i = 0; i < n && first + i < 16; ++i)
    {
        Tex *t = T(b[i].texture);
        const Sampler *s = reinterpret_cast<const Sampler *>(b[i].sampler);
        const DWORD unit = stage == 0 ? D3DVERTEXTEXTURESAMPLER0 + first + i : first + i;
        SamplerSlot &slot = D->slots[stage][first + i];
        IDirect3DBaseTexture9 *tex = t ? t->tex : nullptr;
        if (!slot.set || slot.tex != tex)
            D->dev->SetTexture(unit, tex);
        slot.tex = tex;
        if (s)
        {
            const Sampler &o = slot.s;
            const bool all = !slot.set;
            if (all || o.minF != s->minF)
                D->dev->SetSamplerState(unit, D3DSAMP_MINFILTER, s->minF);
            if (all || o.magF != s->magF)
                D->dev->SetSamplerState(unit, D3DSAMP_MAGFILTER, s->magF);
            if (all || o.mipF != s->mipF)
                D->dev->SetSamplerState(unit, D3DSAMP_MIPFILTER, s->mipF);
            if (all || o.addrU != s->addrU)
                D->dev->SetSamplerState(unit, D3DSAMP_ADDRESSU, s->addrU);
            if (all || o.addrV != s->addrV)
                D->dev->SetSamplerState(unit, D3DSAMP_ADDRESSV, s->addrV);
            if (all || o.maxMip != s->maxMip)
                D->dev->SetSamplerState(unit, D3DSAMP_MAXMIPLEVEL, s->maxMip);
            slot.s = *s;
        }
        slot.set = true;
    }
}
} // namespace

// ---------------------------------------------------------------- the device
SDL_GPUDevice *CreateDevice(SDL_Window *window, bool vsync)
{
    if (D)
        return reinterpret_cast<SDL_GPUDevice *>(D);
    HWND hwnd = static_cast<HWND>(SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
    if (!hwnd)
    {
        SDL_SetError("no Windows window handle");
        return nullptr;
    }
    HMODULE dll = LoadLibraryW(L"d3d9.dll");
    using CreateEx = HRESULT(WINAPI *)(UINT, IDirect3D9Ex **);
    CreateEx create = dll ? reinterpret_cast<CreateEx>(reinterpret_cast<void *>(GetProcAddress(dll, "Direct3DCreate9Ex"))) : nullptr;
    if (!create)
    {
        SDL_SetError("d3d9.dll (Direct3DCreate9Ex) not found");
        if (dll)
            FreeLibrary(dll);
        return nullptr;
    }
    D = new Device();
    D->dll = dll;
    D->hwnd = hwnd;
    D->win = window;
    HRESULT hr = create(D3D_SDK_VERSION, &D->d3d);
    if (FAILED(hr))
    {
        SDL_SetError("Direct3DCreate9Ex failed (0x%08lx)", static_cast<unsigned long>(hr));
        DestroyGPUDevice(nullptr);
        return nullptr;
    }
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    D3DPRESENT_PARAMETERS &pp = D->pp;
    pp.BackBufferWidth = static_cast<UINT>(std::max(w, 1));
    pp.BackBufferHeight = static_cast<UINT>(std::max(h, 1));
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.BackBufferCount = 1;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.hDeviceWindow = hwnd;
    pp.Windowed = TRUE;
    pp.EnableAutoDepthStencil = FALSE;
    pp.PresentationInterval = vsync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
    // (FPU_PRESERVE: Direct3D 9 would otherwise set the FPU to single precision for the whole game)
    const DWORD flags = D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED | D3DCREATE_FPU_PRESERVE;
    hr = D->d3d->CreateDeviceEx(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd, flags, &pp, nullptr, &D->dev);
    if (FAILED(hr))
    {
        SDL_SetError("CreateDeviceEx failed (0x%08lx)", static_cast<unsigned long>(hr));
        DestroyGPUDevice(nullptr);
        return nullptr;
    }
    D->dev->GetDeviceCaps(&D->caps);
    if (D->caps.PixelShaderVersion < D3DPS_VERSION(3, 0) || D->caps.VertexShaderVersion < D3DVS_VERSION(3, 0))
    {
        SDL_SetError("the graphics chip has no shader model 3");
        DestroyGPUDevice(nullptr);
        return nullptr;
    }
    D3DDISPLAYMODE mode{};
    D->d3d->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode);
    D->intz = SUCCEEDED(D->d3d->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, mode.Format, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, kIntz));
    if (!makeQuad())
    {
        SDL_SetError("the blit shaders didn't build (d3dcompiler_47.dll)");
        DestroyGPUDevice(nullptr);
        return nullptr;
    }
    baseStates();
    D3DADAPTER_IDENTIFIER9 id{};
    D->d3d->GetAdapterIdentifier(D3DADAPTER_DEFAULT, 0, &id);
    std::fprintf(stderr, "[gfx] port 6650: DIRECTX 9 (Direct3D 9Ex) on %s, %ux%u%s\n", id.Description, pp.BackBufferWidth, pp.BackBufferHeight,
                 D->intz ? "" : " (no INTZ: depth can't be read as a texture)");
    g_on = true;
    return reinterpret_cast<SDL_GPUDevice *>(D);
}

void DestroyGPUDevice(SDL_GPUDevice *)
{
    if (!D)
        return;
    rel(D->back.surf);
    for (auto &[k, s] : D->stage)
        s->Release();
    for (auto &[k, s] : D->dummy)
        s->Release();
    rel(D->quadDecl);
    rel(D->quadPs);
    rel(D->quadVs);
    rel(D->dev);
    rel(D->d3d);
    if (D->dll)
        FreeLibrary(D->dll);
    delete D;
    D = nullptr;
    g_on = false;
}

bool ClaimWindowForGPUDevice(SDL_GPUDevice *, SDL_Window *) { return D != nullptr; }
void ReleaseWindowFromGPUDevice(SDL_GPUDevice *, SDL_Window *) {}
const char *GetGPUDeviceDriver(SDL_GPUDevice *) { return "direct3d9"; }
SDL_GPUShaderFormat GetGPUShaderFormats(SDL_GPUDevice *) { return SDL_GPU_SHADERFORMAT_DXBC; }
uint64_t unsupportedDraws() { return D ? D->unsupportedDraws.load() : 0; }

bool GPUTextureSupportsFormat(SDL_GPUDevice *, SDL_GPUTextureFormat f, SDL_GPUTextureType, SDL_GPUTextureUsageFlags u)
{
    const Fmt fm = fmtOf(f);
    if (fm.d3d == D3DFMT_UNKNOWN)
        return false;
    if (fm.depth && (u & SDL_GPU_TEXTUREUSAGE_SAMPLER))
        return D->intz;
    return true;
}

bool WindowSupportsGPUPresentMode(SDL_GPUDevice *, SDL_Window *, SDL_GPUPresentMode m)
{
    return m == SDL_GPU_PRESENTMODE_VSYNC || m == SDL_GPU_PRESENTMODE_IMMEDIATE;
}

bool SetGPUSwapchainParameters(SDL_GPUDevice *, SDL_Window *, SDL_GPUSwapchainComposition, SDL_GPUPresentMode m)
{
    const UINT want = m == SDL_GPU_PRESENTMODE_VSYNC ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
    if (D->pp.PresentationInterval == want)
        return true;
    D->pp.PresentationInterval = want;
    return resetDevice(D->pp.BackBufferWidth, D->pp.BackBufferHeight);
}

bool WaitForGPUIdle(SDL_GPUDevice *)
{
    IDirect3DQuery9 *q = nullptr;
    if (FAILED(D->dev->CreateQuery(D3DQUERYTYPE_EVENT, &q)))
        return true;
    q->Issue(D3DISSUE_END);
    while (q->GetData(nullptr, 0, D3DGETDATA_FLUSH) == S_FALSE)
        Sleep(0);
    q->Release();
    return true;
}

// ---------------------------------------------------------------- resources
SDL_GPUTexture *CreateGPUTexture(SDL_GPUDevice *, const SDL_GPUTextureCreateInfo *ci)
{
    const Fmt f = fmtOf(ci->format);
    if (f.d3d == D3DFMT_UNKNOWN)
    {
        SDL_SetError("DIRECTX 9: texture format %d not handled", static_cast<int>(ci->format));
        return nullptr;
    }
    Tex *t = new Tex();
    t->sfmt = ci->format;
    t->w = std::max(1u, ci->width);
    t->h = std::max(1u, ci->height);
    t->nLevels = std::max(1u, ci->num_levels);
    t->swapRB = f.swapRB;
    t->expand = f.expand;
    t->depth = f.depth;
    HRESULT hr;
    if (f.depth)
    {
        if ((ci->usage & SDL_GPU_TEXTUREUSAGE_SAMPLER) && D->intz)
        {
            t->fmt = kIntz;
            t->nLevels = 1;
            hr = D->dev->CreateTexture(t->w, t->h, 1, D3DUSAGE_DEPTHSTENCIL, kIntz, D3DPOOL_DEFAULT, &t->tex, nullptr);
        }
        else
        {
            t->fmt = D3DFMT_D24S8;
            t->nLevels = 1;
            hr = D->dev->CreateDepthStencilSurface(t->w, t->h, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, FALSE, &t->surf, nullptr);
        }
    }
    else
    {
        t->fmt = f.d3d;
        // every colour texture drawable where it can be (StretchRect copies and blits need it)
        hr = D->dev->CreateTexture(t->w, t->h, t->nLevels, D3DUSAGE_RENDERTARGET, f.d3d, D3DPOOL_DEFAULT, &t->tex, nullptr);
        t->rt = SUCCEEDED(hr);
        if (FAILED(hr))
            hr = D->dev->CreateTexture(t->w, t->h, t->nLevels, 0, f.d3d, D3DPOOL_DEFAULT, &t->tex, nullptr);
    }
    if (FAILED(hr))
    {
        SDL_SetError("DIRECTX 9: texture %ux%u (format %d) not made (0x%08lx)", t->w, t->h, static_cast<int>(ci->format), static_cast<unsigned long>(hr));
        delete t;
        return nullptr;
    }
    return reinterpret_cast<SDL_GPUTexture *>(t);
}

void ReleaseGPUTexture(SDL_GPUDevice *, SDL_GPUTexture *tt)
{
    Tex *t = T(tt);
    if (!t || t->backbuffer)
        return;
    for (auto &s : t->levels)
        rel(s);
    rel(t->surf);
    rel(t->tex);
    delete t;
}

SDL_GPUBuffer *CreateGPUBuffer(SDL_GPUDevice *, const SDL_GPUBufferCreateInfo *ci)
{
    Buf *b = new Buf();
    b->size = std::max(4u, ci->size);
    b->index = (ci->usage & SDL_GPU_BUFFERUSAGE_INDEX) != 0;
    if (ci->usage & SDL_GPU_BUFFERUSAGE_VERTEX)
    {
        const HRESULT hr = D->dev->CreateVertexBuffer(b->size, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &b->vb, nullptr);
        if (FAILED(hr))
        {
            SDL_SetError("DIRECTX 9: vertex buffer of %u bytes not made (0x%08lx)", b->size, static_cast<unsigned long>(hr));
            delete b;
            return nullptr;
        }
    }
    if (b->index)
        b->bytes.assign(b->size, 0);
    return reinterpret_cast<SDL_GPUBuffer *>(b);
}

void ReleaseGPUBuffer(SDL_GPUDevice *, SDL_GPUBuffer *bb)
{
    Buf *b = B(bb);
    if (!b)
        return;
    rel(b->vb);
    rel(b->ib[0]);
    rel(b->ib[1]);
    delete b;
}

SDL_GPUTransferBuffer *CreateGPUTransferBuffer(SDL_GPUDevice *, const SDL_GPUTransferBufferCreateInfo *ci)
{
    TBuf *t = new TBuf();
    t->mem.resize(ci->size);
    return reinterpret_cast<SDL_GPUTransferBuffer *>(t);
}
void *MapGPUTransferBuffer(SDL_GPUDevice *, SDL_GPUTransferBuffer *tb, bool) { return TB(tb)->mem.data(); }
void UnmapGPUTransferBuffer(SDL_GPUDevice *, SDL_GPUTransferBuffer *) {}
void ReleaseGPUTransferBuffer(SDL_GPUDevice *, SDL_GPUTransferBuffer *tb) { delete TB(tb); }

SDL_GPUSampler *CreateGPUSampler(SDL_GPUDevice *, const SDL_GPUSamplerCreateInfo *ci)
{
    auto addr = [](SDL_GPUSamplerAddressMode m) -> DWORD {
        return m == SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE ? D3DTADDRESS_CLAMP
               : m == SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT ? D3DTADDRESS_MIRROR
                                                                 : D3DTADDRESS_WRAP;
    };
    Sampler *s = new Sampler();
    s->minF = ci->min_filter == SDL_GPU_FILTER_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    s->magF = ci->mag_filter == SDL_GPU_FILTER_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    // (a sampler with no levels below the top (max_lod 0) reads the top only, as OpenGL's non-mipmap filters)
    s->mipF = ci->max_lod < 0.5f ? D3DTEXF_NONE : ci->mipmap_mode == SDL_GPU_SAMPLERMIPMAPMODE_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    s->addrU = addr(ci->address_mode_u);
    s->addrV = addr(ci->address_mode_v);
    s->maxMip = static_cast<DWORD>(std::max(0.0f, ci->min_lod));
    return reinterpret_cast<SDL_GPUSampler *>(s);
}
void ReleaseGPUSampler(SDL_GPUDevice *, SDL_GPUSampler *s) { delete reinterpret_cast<Sampler *>(s); }

SDL_GPUShader *CreateShaderSm3(SDL_GPUDevice *, const std::vector<uint8_t> &code, bool vertex, const ps2x::glgpu::Sm3Info &info)
{
    Shader *s = new Shader();
    s->info = info;
    const HRESULT hr = vertex ? D->dev->CreateVertexShader(reinterpret_cast<const DWORD *>(code.data()), &s->vs)
                              : D->dev->CreatePixelShader(reinterpret_cast<const DWORD *>(code.data()), &s->ps);
    if (FAILED(hr))
    {
        SDL_SetError("DIRECTX 9: Create%sShader failed (0x%08lx)", vertex ? "Vertex" : "Pixel", static_cast<unsigned long>(hr));
        delete s;
        return nullptr;
    }
    return reinterpret_cast<SDL_GPUShader *>(s);
}
SDL_GPUShader *CreateGPUShader(SDL_GPUDevice *, const SDL_GPUShaderCreateInfo *)
{
    SDL_SetError("DIRECTX 9: shaders are made with CreateShaderSm3");
    return nullptr;
}
void ReleaseGPUShader(SDL_GPUDevice *, SDL_GPUShader *ss)
{
    Shader *s = reinterpret_cast<Shader *>(ss);
    if (!s)
        return;
    rel(s->vs);
    rel(s->ps);
    delete s;
}

SDL_GPUGraphicsPipeline *CreateGPUGraphicsPipeline(SDL_GPUDevice *, const SDL_GPUGraphicsPipelineCreateInfo *ci)
{
    Pipe *p = new Pipe();
    p->vs = reinterpret_cast<Shader *>(ci->vertex_shader);
    p->ps = reinterpret_cast<Shader *>(ci->fragment_shader);
    p->sprim = ci->primitive_type;
    switch (ci->primitive_type)
    {
    case SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP: p->prim = D3DPT_TRIANGLESTRIP; break;
    case SDL_GPU_PRIMITIVETYPE_LINELIST: p->prim = D3DPT_LINELIST; break;
    case SDL_GPU_PRIMITIVETYPE_LINESTRIP: p->prim = D3DPT_LINESTRIP; break;
    case SDL_GPU_PRIMITIVETYPE_POINTLIST: p->prim = D3DPT_POINTLIST; break;
    default: p->prim = D3DPT_TRIANGLELIST; break;
    }
    // the vertex declaration
    const SDL_GPUVertexInputState &vi = ci->vertex_input_state;
    std::vector<D3DVERTEXELEMENT9> el;
    for (Uint32 i = 0; i < vi.num_vertex_buffers; ++i)
    {
        const SDL_GPUVertexBufferDescription &d = vi.vertex_buffer_descriptions[i];
        if (d.slot < 16)
        {
            p->stride[d.slot] = d.pitch;
            p->numBuffers = std::max(p->numBuffers, d.slot + 1);
        }
        if (d.input_rate != SDL_GPU_VERTEXINPUTRATE_VERTEX)
            p->unsupported = true;
    }
    for (Uint32 i = 0; i < vi.num_vertex_attributes; ++i)
    {
        const SDL_GPUVertexAttribute &a = vi.vertex_attributes[i];
        BYTE type = 0;
        if (!declTypeOf(a.format, type) || a.location > 15)
        {
            char b[96];
            std::snprintf(b, sizeof b, "vertex format %d has no DirectX 9 match (draws with it left out)", static_cast<int>(a.format));
            warnOnce(b);
            p->unsupported = true;
            continue;
        }
        el.push_back({static_cast<WORD>(a.buffer_slot), static_cast<WORD>(a.offset), type, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD,
                      static_cast<BYTE>(a.location)});
    }
    el.push_back(D3DDECL_END());
    if (!p->unsupported && el.size() > 1)
    {
        const HRESULT hr = D->dev->CreateVertexDeclaration(el.data(), &p->decl);
        if (FAILED(hr))
        {
            failed("CreateVertexDeclaration", hr);
            p->unsupported = true;
        }
    }
    // the render states
    auto st = [&](D3DRENDERSTATETYPE s, DWORD v) { p->states.push_back({s, v}); };
    const SDL_GPURasterizerState &r = ci->rasterizer_state;
    DWORD cull = D3DCULL_NONE;
    if (r.cull_mode != SDL_GPU_CULLMODE_NONE)
    {
        // (Direct3D 9 culls by the winding on the screen; SDL_GPU's front face is in the same terms)
        const bool frontCcw = r.front_face == SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
        const bool cullCcw = (r.cull_mode == SDL_GPU_CULLMODE_FRONT) == frontCcw;
        cull = cullCcw ? D3DCULL_CCW : D3DCULL_CW;
    }
    st(D3DRS_CULLMODE, cull);
    // port 6651: polygon offset (librw's decals): Direct3D 9's bias is in depth units, OpenGL's in steps of the 24-bit
    // depth buffer
    auto fbits = [](float f) {
        DWORD d;
        std::memcpy(&d, &f, 4);
        return d;
    };
    st(D3DRS_DEPTHBIAS, fbits(r.enable_depth_bias ? r.depth_bias_constant_factor / 16777216.0f : 0.0f));
    st(D3DRS_SLOPESCALEDEPTHBIAS, fbits(r.enable_depth_bias ? r.depth_bias_slope_factor : 0.0f));
    const SDL_GPUDepthStencilState &ds = ci->depth_stencil_state;
    const bool hasDepth = ci->target_info.has_depth_stencil_target;
    st(D3DRS_ZENABLE, hasDepth && ds.enable_depth_test ? D3DZB_TRUE : D3DZB_FALSE);
    st(D3DRS_ZWRITEENABLE, hasDepth && ds.enable_depth_test && ds.enable_depth_write ? TRUE : FALSE);
    st(D3DRS_ZFUNC, cmpOf(ds.compare_op));
    st(D3DRS_STENCILENABLE, hasDepth && ds.enable_stencil_test ? TRUE : FALSE);
    if (hasDepth && ds.enable_stencil_test)
    {
        const bool frontCcw = r.front_face == SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
        const SDL_GPUStencilOpState &cw = frontCcw ? ds.back_stencil_state : ds.front_stencil_state;
        const SDL_GPUStencilOpState &ccw = frontCcw ? ds.front_stencil_state : ds.back_stencil_state;
        st(D3DRS_STENCILFUNC, cmpOf(cw.compare_op));
        st(D3DRS_STENCILFAIL, stencilOpOf(cw.fail_op));
        st(D3DRS_STENCILZFAIL, stencilOpOf(cw.depth_fail_op));
        st(D3DRS_STENCILPASS, stencilOpOf(cw.pass_op));
        st(D3DRS_CCW_STENCILFUNC, cmpOf(ccw.compare_op));
        st(D3DRS_CCW_STENCILFAIL, stencilOpOf(ccw.fail_op));
        st(D3DRS_CCW_STENCILZFAIL, stencilOpOf(ccw.depth_fail_op));
        st(D3DRS_CCW_STENCILPASS, stencilOpOf(ccw.pass_op));
        st(D3DRS_STENCILMASK, ds.compare_mask);
        st(D3DRS_STENCILWRITEMASK, ds.write_mask);
    }
    const bool hasColor = ci->target_info.num_color_targets > 0;
    const SDL_GPUColorTargetBlendState bl = hasColor ? ci->target_info.color_target_descriptions[0].blend_state : SDL_GPUColorTargetBlendState{};
    st(D3DRS_ALPHABLENDENABLE, hasColor && bl.enable_blend ? TRUE : FALSE);
    if (hasColor && bl.enable_blend)
    {
        st(D3DRS_SRCBLEND, blendOf(bl.src_color_blendfactor));
        st(D3DRS_DESTBLEND, blendOf(bl.dst_color_blendfactor));
        st(D3DRS_BLENDOP, blendOpOf(bl.color_blend_op));
        st(D3DRS_SRCBLENDALPHA, blendOf(bl.src_alpha_blendfactor));
        st(D3DRS_DESTBLENDALPHA, blendOf(bl.dst_alpha_blendfactor));
        st(D3DRS_BLENDOPALPHA, blendOpOf(bl.alpha_blend_op));
    }
    st(D3DRS_COLORWRITEENABLE, !hasColor ? 0 : bl.enable_color_write_mask ? (bl.color_write_mask & 0xF) : 0xF);
    return reinterpret_cast<SDL_GPUGraphicsPipeline *>(p);
}

void ReleaseGPUGraphicsPipeline(SDL_GPUDevice *, SDL_GPUGraphicsPipeline *pp)
{
    Pipe *p = reinterpret_cast<Pipe *>(pp);
    if (!p)
        return;
    if (D && D->pipe == p)
        D->pipe = nullptr;
    rel(p->decl);
    delete p;
}

// ---------------------------------------------------------------- command buffers
SDL_GPUCommandBuffer *AcquireGPUCommandBuffer(SDL_GPUDevice *) { return reinterpret_cast<SDL_GPUCommandBuffer *>(new Cmd()); }

bool SubmitGPUCommandBuffer(SDL_GPUCommandBuffer *cb)
{
    Cmd *c = reinterpret_cast<Cmd *>(cb);
    bool ok = true;
    if (c && c->present)
    {
        sceneOff(); // port 6654
        const HRESULT hr = D->dev->PresentEx(nullptr, nullptr, nullptr, nullptr, 0);
        if (hr == D3DERR_DEVICELOST || hr == D3DERR_DEVICEHUNG || hr == D3DERR_DEVICEREMOVED)
        {
            failed("PresentEx (the device was lost)", hr);
            ok = false;
        }
    }
    delete c;
    return ok;
}
SDL_GPUFence *SubmitGPUCommandBufferAndAcquireFence(SDL_GPUCommandBuffer *cb)
{
    static int fence = 0;
    SubmitGPUCommandBuffer(cb);
    return reinterpret_cast<SDL_GPUFence *>(&fence);
}
bool WaitForGPUFences(SDL_GPUDevice *, bool, SDL_GPUFence *const *, Uint32) { return true; } // (read backs wait in GetRenderTargetData)
void ReleaseGPUFence(SDL_GPUDevice *, SDL_GPUFence *) {}

bool WaitAndAcquireGPUSwapchainTexture(SDL_GPUCommandBuffer *cb, SDL_Window *win, SDL_GPUTexture **tex, Uint32 *tw, Uint32 *th)
{
    *tex = nullptr;
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(win, &w, &h);
    if (w <= 0 || h <= 0 || (SDL_GetWindowFlags(win) & SDL_WINDOW_MINIMIZED))
        return true; // (nothing to draw into)
    if (static_cast<UINT>(w) != D->pp.BackBufferWidth || static_cast<UINT>(h) != D->pp.BackBufferHeight)
        if (!resetDevice(static_cast<uint32_t>(w), static_cast<uint32_t>(h)))
            return true;
    if (!backBuffer())
        return true;
    *tex = reinterpret_cast<SDL_GPUTexture *>(&D->back);
    if (tw)
        *tw = D->back.w;
    if (th)
        *th = D->back.h;
    reinterpret_cast<Cmd *>(cb)->present = true;
    return true;
}

// ---------------------------------------------------------------- copies
SDL_GPUCopyPass *BeginGPUCopyPass(SDL_GPUCommandBuffer *cb) { return reinterpret_cast<SDL_GPUCopyPass *>(cb); }
void EndGPUCopyPass(SDL_GPUCopyPass *) {}

void UploadToGPUTexture(SDL_GPUCopyPass *, const SDL_GPUTextureTransferInfo *src, const SDL_GPUTextureRegion *dst, bool)
{
    Tex *t = T(dst->texture);
    if (!t || t->depth || !src->transfer_buffer)
        return;
    IDirect3DSurface9 *ds = levelSurf(*t, dst->mip_level);
    if (!ds)
        return;
    const uint32_t w = std::max(1u, dst->w), h = std::max(1u, dst->h);
    const Fmt f = fmtOf(t->sfmt);
    const uint32_t pitch = (src->pixels_per_row ? src->pixels_per_row : w) * f.sdlBpp;
    const uint8_t *bytes = TB(src->transfer_buffer)->mem.data() + src->offset;
    std::lock_guard<std::mutex> lock(D->stageMutex);
    IDirect3DSurface9 *s = stageSurf(t->fmt, w, h);
    if (!s)
        return;
    D3DLOCKED_RECT lr{};
    if (FAILED(s->LockRect(&lr, nullptr, 0)))
        return;
    toD3d(*t, bytes, pitch, static_cast<uint8_t *>(lr.pBits), static_cast<uint32_t>(lr.Pitch), w, h);
    s->UnlockRect();
    RECT r{0, 0, static_cast<LONG>(w), static_cast<LONG>(h)};
    POINT at{static_cast<LONG>(dst->x), static_cast<LONG>(dst->y)};
    sceneOff(); // port 6654
    const HRESULT hr = D->dev->UpdateSurface(s, &r, ds, &at);
    if (FAILED(hr))
        failed("UpdateSurface (a texture upload)", hr);
}

void UploadToGPUBuffer(SDL_GPUCopyPass *, const SDL_GPUTransferBufferLocation *src, const SDL_GPUBufferRegion *dst, bool cycle)
{
    Buf *b = B(dst->buffer);
    if (!b || !src->transfer_buffer || dst->size == 0 || dst->offset + dst->size > b->size)
        return;
    const uint8_t *bytes = TB(src->transfer_buffer)->mem.data() + src->offset;
    if (b->index)
    {
        std::memcpy(b->bytes.data() + dst->offset, bytes, dst->size);
        b->fresh[0] = b->fresh[1] = false;
    }
    if (b->vb)
    {
        void *m = nullptr;
        // (a cycled upload: the buffer's old bytes may still be drawn from, Direct3D keeps them; else wait for them)
        const HRESULT hr = cycle ? b->vb->Lock(0, 0, &m, D3DLOCK_DISCARD) : b->vb->Lock(dst->offset, dst->size, &m, 0);
        if (FAILED(hr))
        {
            failed("a vertex buffer Lock", hr);
            return;
        }
        std::memcpy(static_cast<uint8_t *>(m) + (cycle ? dst->offset : 0), bytes, dst->size);
        b->vb->Unlock();
    }
}

namespace
{
// a picture read back into system memory (the whole level); null when the texture can't be read
IDirect3DSurface9 *readLevel(Tex &t, uint32_t level)
{
    IDirect3DSurface9 *ss = levelSurf(t, level);
    if (!ss || t.depth || !t.rt)
        return nullptr;
    IDirect3DSurface9 *s = stageSurf(t.fmt, levelW(t, level), levelH(t, level));
    if (!s)
        return nullptr;
    sceneOff(); // port 6654
    const HRESULT hr = D->dev->GetRenderTargetData(ss, s);
    if (FAILED(hr))
    {
        failed("GetRenderTargetData (a read back)", hr);
        return nullptr;
    }
    return s;
}
} // namespace

void CopyGPUTextureToTexture(SDL_GPUCopyPass *, const SDL_GPUTextureLocation *src, const SDL_GPUTextureLocation *dst, Uint32 w, Uint32 h, Uint32, bool)
{
    Tex *s = T(src->texture), *d = T(dst->texture);
    if (!s || !d || w == 0 || h == 0)
        return;
    if (s->depth || d->depth)
    {
        warnOnce("a depth copy (left out)");
        return;
    }
    IDirect3DSurface9 *ss = levelSurf(*s, src->mip_level), *dd = levelSurf(*d, dst->mip_level);
    if (!ss || !dd)
        return;
    RECT sr{static_cast<LONG>(src->x), static_cast<LONG>(src->y), static_cast<LONG>(src->x + w), static_cast<LONG>(src->y + h)};
    RECT dr{static_cast<LONG>(dst->x), static_cast<LONG>(dst->y), static_cast<LONG>(dst->x + w), static_cast<LONG>(dst->y + h)};
    if (s->rt && d->rt && s->fmt == d->fmt)
    {
        sceneOff(); // port 6654
        const HRESULT hr = D->dev->StretchRect(ss, &sr, dd, &dr, D3DTEXF_NONE);
        if (SUCCEEDED(hr))
            return;
        failed("StretchRect (a texture copy)", hr);
    }
    // (else read back and uploaded again)
    std::lock_guard<std::mutex> lock(D->stageMutex);
    IDirect3DSurface9 *sys = readLevel(*s, src->mip_level);
    if (!sys || s->fmt != d->fmt)
    {
        warnOnce("a texture copy that couldn't be done (left out)");
        return;
    }
    POINT at{dr.left, dr.top};
    sceneOff(); // port 6654
    const HRESULT hr = D->dev->UpdateSurface(sys, &sr, dd, &at);
    if (FAILED(hr))
        failed("UpdateSurface (a texture copy)", hr);
}

void DownloadFromGPUTexture(SDL_GPUCopyPass *, const SDL_GPUTextureRegion *src, const SDL_GPUTextureTransferInfo *dst)
{
    Tex *t = T(src->texture);
    if (!t || !dst->transfer_buffer)
        return;
    const Fmt f = fmtOf(t->sfmt);
    const uint32_t w = std::max(1u, src->w), h = std::max(1u, src->h);
    const uint32_t pitch = (dst->pixels_per_row ? dst->pixels_per_row : w) * (t->backbuffer ? 4 : f.sdlBpp);
    uint8_t *out = TB(dst->transfer_buffer)->mem.data() + dst->offset;
    std::lock_guard<std::mutex> lock(D->stageMutex);
    IDirect3DSurface9 *sys = readLevel(*t, src->mip_level);
    if (!sys)
    {
        warnOnce("a read back of a texture that can't be read (zeros given)");
        for (uint32_t y = 0; y < h; ++y)
            std::memset(out + static_cast<size_t>(y) * pitch, 0, static_cast<size_t>(w) * f.sdlBpp);
        return;
    }
    D3DLOCKED_RECT lr{};
    RECT r{static_cast<LONG>(src->x), static_cast<LONG>(src->y), static_cast<LONG>(src->x + w), static_cast<LONG>(src->y + h)};
    if (FAILED(sys->LockRect(&lr, &r, D3DLOCK_READONLY)))
        return;
    fromD3d(*t, static_cast<const uint8_t *>(lr.pBits), static_cast<uint32_t>(lr.Pitch), out, pitch, w, h);
    sys->UnlockRect();
}

void BlitGPUTexture(SDL_GPUCommandBuffer *, const SDL_GPUBlitInfo *bi)
{
    Tex *s = T(bi->source.texture), *d = T(bi->destination.texture);
    if (!s || !d || !bi->source.w || !bi->source.h || !bi->destination.w || !bi->destination.h)
        return;
    if (s->depth || d->depth)
    {
        warnOnce("a depth blit (left out)");
        return;
    }
    IDirect3DSurface9 *ss = levelSurf(*s, bi->source.mip_level), *dd = levelSurf(*d, bi->destination.mip_level);
    if (!ss || !dd)
        return;
    if (bi->flip_mode == SDL_FLIP_NONE && s->rt && d->rt && bi->load_op != SDL_GPU_LOADOP_CLEAR)
    {
        RECT sr{static_cast<LONG>(bi->source.x), static_cast<LONG>(bi->source.y), static_cast<LONG>(bi->source.x + bi->source.w),
                static_cast<LONG>(bi->source.y + bi->source.h)};
        RECT dr{static_cast<LONG>(bi->destination.x), static_cast<LONG>(bi->destination.y), static_cast<LONG>(bi->destination.x + bi->destination.w),
                static_cast<LONG>(bi->destination.y + bi->destination.h)};
        sceneOff(); // port 6654
        const HRESULT hr = D->dev->StretchRect(ss, &sr, dd, &dr, bi->filter == SDL_GPU_FILTER_LINEAR ? D3DTEXF_LINEAR : D3DTEXF_POINT);
        if (SUCCEEDED(hr))
            return;
        failed("StretchRect (a blit)", hr);
    }
    if (!d->rt)
    {
        warnOnce("a blit into a texture that can't be drawn into (left out)");
        return;
    }
    quadBlit(*bi);
}

void GenerateMipmapsForGPUTexture(SDL_GPUCommandBuffer *cb, SDL_GPUTexture *tt)
{
    Tex *t = T(tt);
    if (!t)
        return;
    for (uint32_t l = 1; l < t->nLevels; ++l)
    {
        SDL_GPUBlitInfo bi{};
        bi.source = {tt, l - 1, 0, 0, 0, levelW(*t, l - 1), levelH(*t, l - 1)};
        bi.destination = {tt, l, 0, 0, 0, levelW(*t, l), levelH(*t, l)};
        bi.filter = SDL_GPU_FILTER_LINEAR;
        BlitGPUTexture(cb, &bi);
    }
}

// ---------------------------------------------------------------- render passes
SDL_GPURenderPass *BeginGPURenderPass(SDL_GPUCommandBuffer *cb, const SDL_GPUColorTargetInfo *ct, Uint32 n, const SDL_GPUDepthStencilTargetInfo *dt)
{
    IDirect3DDevice9Ex *d = D->dev;
    Tex *c = n && ct ? T(ct->texture) : nullptr;
    Tex *z = dt ? T(dt->texture) : nullptr;
    IDirect3DSurface9 *cs = c ? levelSurf(*c, ct->mip_level) : nullptr;
    IDirect3DSurface9 *zs = z ? levelSurf(*z, 0) : nullptr;
    if (c)
    {
        D->rtW = levelW(*c, ct->mip_level);
        D->rtH = levelH(*c, ct->mip_level);
    }
    else if (z)
    {
        D->rtW = z->w;
        D->rtH = z->h;
        cs = dummyTarget(z->w, z->h);
    }
    if (cs)
        d->SetRenderTarget(0, cs);
    d->SetDepthStencilSurface(zs);
    DWORD clear = 0;
    if (c && ct->load_op == SDL_GPU_LOADOP_CLEAR)
        clear |= D3DCLEAR_TARGET;
    if (zs && dt->load_op == SDL_GPU_LOADOP_CLEAR)
        clear |= D3DCLEAR_ZBUFFER;
    if (zs && dt->stencil_load_op == SDL_GPU_LOADOP_CLEAR)
        clear |= D3DCLEAR_STENCIL;
    if (clear)
    {
        d->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        d->SetRenderState(D3DRS_COLORWRITEENABLE, 0xF);
        d->SetRenderState(D3DRS_STENCILWRITEMASK, 0xFF);
        const SDL_FColor k = c ? ct->clear_color : SDL_FColor{0, 0, 0, 0};
        d->Clear(0, nullptr, clear, D3DCOLOR_COLORVALUE(k.r, k.g, k.b, k.a), dt ? dt->clear_depth : 1.0f, dt ? dt->clear_stencil : 0);
        d->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    }
    D->pipe = nullptr; // (each pass binds its pipelines again)
    D->vpDirty = true;
    return reinterpret_cast<SDL_GPURenderPass *>(cb);
}

void EndGPURenderPass(SDL_GPURenderPass *) {}

void BindGPUGraphicsPipeline(SDL_GPURenderPass *, SDL_GPUGraphicsPipeline *pp)
{
    Pipe *p = reinterpret_cast<Pipe *>(pp);
    if (!p || p == D->pipe)
        return;
    IDirect3DDevice9Ex *d = D->dev;
    D->pipe = p;
    if (D->boundVs != p->vs)
    {
        d->SetVertexShader(p->vs ? p->vs->vs : nullptr);
        D->boundVs = p->vs;
        D->uniDirty[0] = true;
        D->vpDirty = true;
    }
    if (D->boundPs != p->ps)
    {
        d->SetPixelShader(p->ps ? p->ps->ps : nullptr);
        D->boundPs = p->ps;
        D->uniDirty[1] = true;
    }
    if (p->decl)
        d->SetVertexDeclaration(p->decl);
    for (const auto &[s, v] : p->states)
        d->SetRenderState(s, v);
}

void SetGPUViewport(SDL_GPURenderPass *, const SDL_GPUViewport *vp)
{
    // (Direct3D 9 wants the viewport inside the target: one that goes past it is cut to it, and port 6652 has the
    // vertex shader scale / move the position so the picture lands where the whole viewport would put it)
    const float w = std::max(vp->w, 1.0f), h = std::max(vp->h, 1.0f);
    int x0 = static_cast<int>(vp->x), y0 = static_cast<int>(vp->y);
    int x1 = static_cast<int>(vp->x + w), y1 = static_cast<int>(vp->y + h);
    x0 = std::clamp(x0, 0, static_cast<int>(D->rtW) - 1);
    y0 = std::clamp(y0, 0, static_cast<int>(D->rtH) - 1);
    x1 = std::clamp(x1, x0 + 1, static_cast<int>(D->rtW));
    y1 = std::clamp(y1, y0 + 1, static_cast<int>(D->rtH));
    D3DVIEWPORT9 v{static_cast<DWORD>(x0), static_cast<DWORD>(y0), static_cast<DWORD>(x1 - x0), static_cast<DWORD>(y1 - y0), vp->min_depth, vp->max_depth};
    const HRESULT hr = D->dev->SetViewport(&v);
    if (FAILED(hr))
        failed("SetViewport", hr);
    const float cw = static_cast<float>(v.Width), ch = static_cast<float>(v.Height);
    const float fix[4] = {w / cw, h / ch, ((vp->x - static_cast<float>(x0)) * 2.0f + w - cw) / cw,
                          1.0f - (2.0f * (vp->y - static_cast<float>(y0)) + h) / ch};
    if (D->vpW != w || D->vpH != h || std::memcmp(fix, D->vpFix, sizeof fix) != 0)
    {
        D->vpW = w;
        D->vpH = h;
        std::memcpy(D->vpFix, fix, sizeof fix);
        D->vpDirty = true;
    }
}

void SetGPUScissor(SDL_GPURenderPass *, const SDL_Rect *r)
{
    RECT rc{r->x, r->y, r->x + r->w, r->y + r->h};
    D->dev->SetScissorRect(&rc);
}

void SetGPUStencilReference(SDL_GPURenderPass *, Uint8 ref) { D->dev->SetRenderState(D3DRS_STENCILREF, ref); }

void BindGPUVertexBuffers(SDL_GPURenderPass *, Uint32 first, const SDL_GPUBufferBinding *b, Uint32 n)
{
    for (Uint32 i = 0; i < n && first + i < 16; ++i)
        D->vb[first + i] = {B(b[i].buffer), b[i].offset};
}

void BindGPUIndexBuffer(SDL_GPURenderPass *, const SDL_GPUBufferBinding *b, SDL_GPUIndexElementSize s)
{
    D->ib = {B(b->buffer), b->offset};
    D->ibSize = s;
}

void BindGPUVertexSamplers(SDL_GPURenderPass *, Uint32 first, const SDL_GPUTextureSamplerBinding *b, Uint32 n) { setSamplers(0, first, b, n); }
void BindGPUFragmentSamplers(SDL_GPURenderPass *, Uint32 first, const SDL_GPUTextureSamplerBinding *b, Uint32 n) { setSamplers(1, first, b, n); }

void PushGPUVertexUniformData(SDL_GPUCommandBuffer *, Uint32 slot, const void *data, Uint32 len)
{
    if (slot != 0)
        return;
    D->uni[0].assign(static_cast<const uint8_t *>(data), static_cast<const uint8_t *>(data) + len);
    D->uniDirty[0] = true;
}
void PushGPUFragmentUniformData(SDL_GPUCommandBuffer *, Uint32 slot, const void *data, Uint32 len)
{
    if (slot != 0)
        return;
    D->uni[1].assign(static_cast<const uint8_t *>(data), static_cast<const uint8_t *>(data) + len);
    D->uniDirty[1] = true;
}

void DrawGPUPrimitives(SDL_GPURenderPass *, Uint32 verts, Uint32, Uint32 first, Uint32)
{
    if (!beforeDraw())
        return;
    const UINT n = primCount(D->pipe->sprim, verts);
    if (n == 0)
        return;
    const HRESULT hr = D->dev->DrawPrimitive(D->pipe->prim, first, n);
    if (FAILED(hr))
    {
        ++D->failedDraws;
        failed("DrawPrimitive", hr);
    }
}

void DrawGPUIndexedPrimitives(SDL_GPURenderPass *, Uint32 idx, Uint32, Uint32 first, Sint32 vertexOffset, Uint32)
{
    if (!beforeDraw())
        return;
    Buf *b = D->ib.buf;
    if (!b || !b->index)
        return;
    const int k = D->ibSize == SDL_GPU_INDEXELEMENTSIZE_32BIT ? 1 : 0;
    const uint32_t es = k ? 4 : 2;
    if (!b->ib[k])
    {
        const HRESULT hr = D->dev->CreateIndexBuffer(b->size, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, k ? D3DFMT_INDEX32 : D3DFMT_INDEX16, D3DPOOL_DEFAULT,
                                                     &b->ib[k], nullptr);
        if (FAILED(hr))
        {
            failed("CreateIndexBuffer", hr);
            return;
        }
        b->fresh[k] = false;
    }
    if (!b->fresh[k])
    {
        void *m = nullptr;
        if (FAILED(b->ib[k]->Lock(0, 0, &m, D3DLOCK_DISCARD)))
            return;
        std::memcpy(m, b->bytes.data(), b->size);
        b->ib[k]->Unlock();
        b->fresh[k] = true;
    }
    D->dev->SetIndices(b->ib[k]);
    const UINT n = primCount(D->pipe->sprim, idx);
    if (n == 0)
        return;
    // (the vertices the indices may reach past the base vertex: what every stream holds past its offset; port 6652:
    // the base vertex taken off, as Direct3D 9 checks base + count against the buffers: the window's draw failed
    // INVALIDCALL on the Ally)
    long verts = 1L << 30;
    for (uint32_t i = 0; i < D->pipe->numBuffers; ++i)
        if (D->vb[i].buf && D->pipe->stride[i])
            verts = std::min<long>(verts, static_cast<long>((D->vb[i].buf->size - std::min(D->vb[i].buf->size, D->vb[i].offset)) / D->pipe->stride[i]));
    if (verts == (1L << 30))
        verts = 65536;
    verts -= vertexOffset;
    const UINT startIndex = first + D->ib.offset / es;
    if (verts <= 0 || static_cast<uint64_t>(startIndex) + idx > b->size / es)
    {
        ++D->failedDraws;
        warnOnce("an indexed draw past its buffers (left out)");
        return;
    }
    const HRESULT hr = D->dev->DrawIndexedPrimitive(D->pipe->prim, vertexOffset, 0, static_cast<UINT>(verts), startIndex, n);
    if (FAILED(hr))
    {
        ++D->failedDraws;
        static int told = 0;
        if (told++ < 3) // port 6652: what it was
        {
            std::fprintf(stderr, "[gfx] port 6652: DIRECTX 9: DrawIndexedPrimitive failed (0x%08lx): prim %d, base %d, verts %ld, start %u, prims %u, "
                                 "index buffer %u bytes (%u-bit), streams %u",
                         static_cast<unsigned long>(hr), static_cast<int>(D->pipe->prim), static_cast<int>(vertexOffset), verts, startIndex, n,
                         b->size, es * 8, D->pipe->numBuffers);
            for (uint32_t i = 0; i < D->pipe->numBuffers; ++i)
                std::fprintf(stderr, " [%u: %u bytes, offset %u, stride %u]", i, D->vb[i].buf ? D->vb[i].buf->size : 0, D->vb[i].offset, D->pipe->stride[i]);
            std::fprintf(stderr, " decl %s, vs %p, ps %p\n", D->pipe->decl ? "yes" : "NONE", static_cast<void *>(D->boundVs), static_cast<void *>(D->boundPs));
        }
    }
}
} // namespace ps2x::gpu9
#endif // _WIN32
