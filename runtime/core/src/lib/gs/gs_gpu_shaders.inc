// GLSL for the GPU GS backend (sho patch 0049). Each function mirrors the one in gs_cpu_backend.cpp /
// ps2_gs_memory.h it's named after; keep them in step.
static const char *kGsGlslCommon = R"GLSL(
#version 450
layout(std430, binding = 0) buffer VramB { uint vram[]; };
layout(std430, binding = 1) readonly buffer SwzB { uint swz[]; };

// ---- GS memory: PixelStorageTraits<psm>::Address/Read/Write
// (class, page width, page height, pixels per block, pixels per page, unpacked bits, bit offset, packed bytes)
struct PsmInfo { uint cls, pw, ph, ppb, ppp, ubits, bitoff, pbytes; };
const uint kClsOff[8] = uint[](0u, 2048u, 4096u, 8192u, 12288u, 16384u, 20480u, 28672u);
bool psmInfo(uint psm, out PsmInfo i)
{
    switch (psm)
    {
    case 0x00u: case 0x01u: i = PsmInfo(0u, 64u, 32u, 64u, 2048u, 32u, 0u, 4u); return true;
    case 0x1Bu: i = PsmInfo(0u, 64u, 32u, 64u, 2048u, 32u, 24u, 1u); return true;
    case 0x24u: i = PsmInfo(0u, 64u, 32u, 64u, 2048u, 32u, 24u, 1u); return true;
    case 0x2Cu: i = PsmInfo(0u, 64u, 32u, 64u, 2048u, 32u, 28u, 1u); return true;
    case 0x30u: case 0x31u: i = PsmInfo(1u, 64u, 32u, 64u, 2048u, 32u, 0u, 4u); return true;
    case 0x02u: i = PsmInfo(2u, 64u, 64u, 128u, 4096u, 16u, 0u, 2u); return true;
    case 0x0Au: i = PsmInfo(3u, 64u, 64u, 128u, 4096u, 16u, 0u, 2u); return true;
    case 0x32u: i = PsmInfo(4u, 64u, 64u, 128u, 4096u, 16u, 0u, 2u); return true;
    case 0x3Au: i = PsmInfo(5u, 64u, 64u, 128u, 4096u, 16u, 0u, 2u); return true;
    case 0x13u: i = PsmInfo(6u, 128u, 64u, 256u, 8192u, 8u, 0u, 1u); return true;
    case 0x14u: i = PsmInfo(7u, 128u, 128u, 512u, 16384u, 4u, 0u, 1u); return true;
    }
    i = PsmInfo(0u, 1u, 1u, 0u, 0u, 0u, 0u, 0u);
    return false;
}
// byte address of the pixel, and the bit shift inside that byte
uvec2 pixelByte(PsmInfo i, uint bp, uint bw, uint x, uint y)
{
    const uint page = bp / 32u + (y / i.ph) * ((bw * 64u) / i.pw) + x / i.pw;
    const uint pix = page * i.ppp + (bp % 32u) * i.ppb + swz[kClsOff[i.cls] + (y % i.ph) * i.pw + (x % i.pw)];
    const uint bits = pix * i.ubits + i.bitoff;
    return uvec2((bits / 8u) & (0x400000u - i.pbytes), bits % 8u);
}
bool is4bit(uint psm) { return psm == 0x14u || psm == 0x24u || psm == 0x2Cu; }
uint readPsm(uint psm, uint bp, uint bw, uint x, uint y)
{
    PsmInfo i;
    if (!psmInfo(psm, i))
        return 0u;
    const uvec2 a = pixelByte(i, bp, bw, x, y);
    const uint w = vram[a.x >> 2u];
    if (i.pbytes == 4u)
        return (psm == 0x01u || psm == 0x31u) ? (w & 0x00FFFFFFu) : w;
    if (i.pbytes == 2u)
        return (w >> ((a.x & 2u) * 8u)) & 0xFFFFu;
    const uint b = (w >> ((a.x & 3u) * 8u)) & 0xFFu;
    return is4bit(psm) ? ((b >> a.y) & 0x0Fu) : b;
}
void writePsm(uint psm, uint bp, uint bw, uint x, uint y, uint value)
{
    PsmInfo i;
    if (!psmInfo(psm, i))
        return;
    const uvec2 a = pixelByte(i, bp, bw, x, y);
    const uint wi = a.x >> 2u;
    if (i.pbytes == 4u)
    {
        if (psm == 0x01u || psm == 0x31u)
            vram[wi] = (vram[wi] & 0xFF000000u) | (value & 0x00FFFFFFu);
        else
            vram[wi] = value;
        return;
    }
    // other pixels share the word: change only this one's bits
    uint sh, mask;
    if (i.pbytes == 2u)
    {
        sh = (a.x & 2u) * 8u;
        mask = 0xFFFFu;
    }
    else if (is4bit(psm))
    {
        sh = (a.x & 3u) * 8u + a.y;
        mask = 0x0Fu;
    }
    else
    {
        sh = (a.x & 3u) * 8u;
        mask = 0xFFu;
    }
    atomicAnd(vram[wi], ~(mask << sh));
    atomicOr(vram[wi], (value & mask) << sh);
}
)GLSL";

// ---- drawing: GSCpuBackend::DrawPrimitive and the rest, per pixel
static const char *kGsGlslDraw = R"GLSL(
layout(local_size_x = 16, local_size_y = 16) in;
layout(std430, binding = 2) readonly buffer PrimB { uint prim[]; };
layout(std430, binding = 3) readonly buffer TileB { uvec4 tiles[]; };
layout(std430, binding = 4) readonly buffer ListB { uint list[]; };
layout(std430, binding = 5) readonly buffer ClutB { uint clut[]; };

#define W_TYPE 0
#define W_BB0 1
#define W_BB1 2
#define W_FBP 3
#define W_FMT 4
#define W_FBMSK 5
#define W_ZBP 6
#define W_TEST 7
#define W_ALPHA 8
#define W_MISC 9
#define W_FOG 10
#define W_TEX0 11
#define W_TEXWH 12
#define W_TEX1 13
#define W_TEX2 14
#define W_CLAMP0 15
#define W_CLAMP1 16
#define W_G 20

#define F_IIP 0x100u
#define F_TME 0x200u
#define F_FGE 0x400u
#define F_ABE 0x800u
#define F_FST 0x1000u
#define F_PABE 0x2000u
#define F_LINEAR 0x4000u
#define F_TEXAA 0x8000u // sho patch 0067: texture anti-aliasing
#define F_UI2D 0x10000u // sho patch 0089: flat 2D drawn about 1:1 (see GSGpuBackend::EncodeAndAdd)
#define W_HI 17          // sho patch 0070: hi-res slots + 1 (0: none): colour bits 0-7, depth 8-15, texture 16-23

uint P;
uint pw(int k) { return prim[P + uint(k)]; }
float pf(int k) { return uintBitsToFloat(prim[P + uint(k)]); }

// sho patch 0070: the hi-res pass. The same primitives drawn again at Sx x Sy the resolution into hi-res copies
// ("slots") of the frame and depth buffers they draw to: each hi-res pixel is shaded at its own spot inside the
// PS2 pixel, and reads/writes the slot instead of GS memory (texture reads of a slot too: render-to-texture of
// the frame). prm: 0 HW, 1 HH, 2 Sx, 3 Sy, 4 slot size (uints)
#ifdef HIRES
layout(std430, binding = 8) buffer HiB { uint hi[]; };
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
uint gHiIdx, gHiC, gHiZ, gHiT;
float gSx, gSy;
uint gHW, gHH;
bool gUiNative; // sho patch 0089: flat 2D (text, HUD, menus) sampled as at 1x (prm[5] bit 0)
bool hiTexture() { return ((pw(W_HI) >> 16u) & 0xFFu) != 0u; }
uint fbRead(uint fpsm, uint fbp, uint fbw, int x, int y)
{
    const uint v = hi[gHiC + gHiIdx];
    return fpsm == 0x01u ? (v & 0x00FFFFFFu) : v;
}
void fbWrite(uint fpsm, uint fbp, uint fbw, int x, int y, uint v)
{
    const uint i = gHiC + gHiIdx;
    hi[i] = fpsm == 0x01u ? ((hi[i] & 0xFF000000u) | (v & 0x00FFFFFFu)) : v;
}
uint zMaskOf(uint zpsm) { return zpsm == 0x30u ? 0xFFFFFFFFu : (zpsm == 0x31u ? 0x00FFFFFFu : 0x0000FFFFu); }
uint zRead(uint zpsm, uint zbp, uint fbw, int x, int y) { return hi[gHiZ + gHiIdx] & zMaskOf(zpsm); }
void zWrite(uint zpsm, uint zbp, uint fbw, int x, int y, uint z) { hi[gHiZ + gHiIdx] = z & zMaskOf(zpsm); }
#else
bool hiTexture() { return false; }
// sho patch 0109: each thread draws one pixel through every primitive of its tile, in order. Its frame-buffer and
// depth values used to go to GS memory and back for every primitive (a read and a write each, through the
// swizzle): with smoke and fire -- hundreds of particles over the same pixels -- that chain of dependent memory
// round trips, not the drawing, was the time (the fire scenes: 25-50 ms of GPU a frame on an RTX 4080). Now the
// thread keeps its pixel's frame and depth values (one buffer each) and writes them back when another buffer is
// used or the tile is done. Safe inside a batch: no primitive in it reads, as a texture, memory the batch draws
// to (that cuts the batch), and a buffer laid out differently over the same memory cuts it too.
// (plain variables, not arrays: a dynamically indexed array can end up in slower memory on some GPUs)
uint gFKey = 0xFFFFFFFFu, gFVal, gFPsm, gFBp, gFBw; bool gFDirty = false;
uint gZKey = 0xFFFFFFFFu, gZVal, gZPsm, gZBp, gZBw; bool gZDirty = false;
int gCX, gCY;
uint canonPsm(uint psm, uint v)
{
    if (psm == 0x01u || psm == 0x31u) return v & 0x00FFFFFFu;
    if (psm == 0x00u || psm == 0x30u) return v;
    if (psm == 0x02u || psm == 0x0Au || psm == 0x32u || psm == 0x3Au) return v & 0xFFFFu;
    if (is4bit(psm)) return v & 0x0Fu;
    return v & 0xFFu;
}
void fFlush() { if (gFDirty) writePsm(gFPsm, gFBp, gFBw, uint(gCX), uint(gCY), gFVal); gFDirty = false; }
void zFlush() { if (gZDirty) writePsm(gZPsm, gZBp, gZBw, uint(gCX), uint(gCY), gZVal); gZDirty = false; }
void cFlushAll() { fFlush(); zFlush(); }
void fOpen(uint psm, uint bp, uint bw, int x, int y)
{
    const uint key = psm | (bp << 6u) | (bw << 20u);
    if (gFKey == key)
        return;
    fFlush();
    if (gZKey != 0xFFFFFFFFu && gZBp == bp) // the depth buffer over the same memory: written back, forgotten
    {
        zFlush();
        gZKey = 0xFFFFFFFFu;
    }
    gFKey = key; gFPsm = psm; gFBp = bp; gFBw = bw; gCX = x; gCY = y;
    gFVal = readPsm(psm, bp, bw, uint(x), uint(y));
}
void zOpen(uint psm, uint bp, uint bw, int x, int y)
{
    const uint key = psm | (bp << 6u) | (bw << 20u);
    if (gZKey == key)
        return;
    zFlush();
    if (gFKey != 0xFFFFFFFFu && gFBp == bp)
    {
        fFlush();
        gFKey = 0xFFFFFFFFu;
    }
    gZKey = key; gZPsm = psm; gZBp = bp; gZBw = bw; gCX = x; gCY = y;
    gZVal = readPsm(psm, bp, bw, uint(x), uint(y));
}
uint fbRead(uint fpsm, uint fbp, uint fbw, int x, int y) { fOpen(fpsm, fbp, fbw, x, y); return gFVal; }
void fbWrite(uint fpsm, uint fbp, uint fbw, int x, int y, uint v) { fOpen(fpsm, fbp, fbw, x, y); gFVal = canonPsm(fpsm, v); gFDirty = true; }
uint zRead(uint zpsm, uint zbp, uint fbw, int x, int y) { zOpen(zpsm, zbp, fbw, x, y); return gZVal; }
void zWrite(uint zpsm, uint zbp, uint fbw, int x, int y, uint z) { zOpen(zpsm, zbp, fbw, x, y); gZVal = canonPsm(zpsm, z); gZDirty = true; }
#endif

int clampI(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
uint clampU8(int v) { return uint(clampI(v, 0, 255)); }
// float division rounded as the CPU's (GLSL's may be off by an ulp)
float fdiv(float a, float b)
{
    precise float q = a / b;
    precise float r = fma(-q, b, a);
    precise float q2 = fma(r, 1.0 / b, q);
    return q2;
}
float fabsQ(float q) { return abs(q) > 1.0e-8 ? q : 1.0; }
int truncI(float f) { return int(f); }
// std::lround for the values it gets here (0..255)
int lroundPos(float v)
{
    int i = int(v);
    if (v - float(i) >= 0.5)
        ++i;
    return i;
}

uint rgba5551to8888(uint c)
{
    return (((c >> 0u) & 0x1Fu) << 3u) | ((((c >> 5u) & 0x1Fu) << 3u) << 8u) | ((((c >> 10u) & 0x1Fu) << 3u) << 16u) |
           ((((c >> 15u) & 0x01u) << 7u) << 24u);
}
uint rgba8888to5551(uint c)
{
    const uint r = ((c >> 0u) & 0xFFu) >> 3u;
    const uint g = ((c >> 8u) & 0xFFu) >> 3u;
    const uint b = ((c >> 16u) & 0xFFu) >> 3u;
    const uint a = ((c >> 24u) & 0xFFu) >> 7u;
    return r | (g << 5u) | (b << 10u) | (a << 15u);
}
uint pack32(uint r, uint g, uint b, uint a) { return r | (g << 8u) | (b << 16u) | (a << 24u); }

uint applyTexa(uint psm, uint texel)
{
    if (psm == 0x00u)
        return texel;
    const uint misc = pw(W_MISC);
    const uint ta0 = (misc >> 8u) & 0xFFu, aem = (misc >> 16u) & 1u, ta1 = (misc >> 24u) & 0xFFu;
    const bool rgbZero = (texel & 0x00FFFFFFu) == 0u;
    uint a = (texel >> 24u) & 0xFFu;
    if (psm == 0x01u)
        a = (aem != 0u && rgbZero) ? 0u : ta0;
    else if (psm == 0x02u || psm == 0x0Au)
    {
        if ((a & 0x80u) != 0u)
            a = ta1;
        else
            a = (aem != 0u && rgbZero) ? 0u : ta0;
    }
    return (texel & 0x00FFFFFFu) | (a << 24u);
}

bool isFourBit(uint psm) { return psm == 0x14u || psm == 0x24u || psm == 0x2Cu; }
bool isEightBit(uint psm) { return psm == 0x13u || psm == 0x1Bu; }

uint lookupClut(uint index, uint cpsm, uint csm, uint csa, uint sourcePsm)
{
    const uint base = ((pw(W_TEX2) >> 8u) & 0xFFFFu) * 512u; // (sho patch 0093: up to 1024 palette slots)
    const bool sixteen = cpsm == 0x02u || cpsm == 0x0Au;
    const uint csaMask = sixteen ? 0x1Fu : 0x0Fu;
    const uint clutBase = (csa & csaMask) << 4u;
    const uint sourceIndex = isFourBit(sourcePsm) ? (index & 0x0Fu) : index;
    uint ci = (clutBase + sourceIndex) & (sixteen ? 0x1FFu : 0x0FFu);
    if (!sixteen && csm == 0u && isEightBit(sourcePsm))
    {
        const uint block = min((sourceIndex & 0xF0u) + clutBase, 240u);
        ci = block + (sourceIndex & 0x0Fu);
    }
    if (cpsm == 0x00u)
        return applyTexa(cpsm, clut[base + ci] | (clut[base + ci + 256u] << 16u));
    if (cpsm == 0x01u)
        return applyTexa(cpsm, (clut[base + ci] | (clut[base + ci + 256u] << 16u)) & 0x00FFFFFFu);
    if (sixteen)
        return applyTexa(cpsm, rgba5551to8888(clut[base + ci]));
    return 0xFFFF00FFu;
}

int wrapCoord(int c, int size, uint mode, uint rmin, uint rmax)
{
    switch (mode & 3u)
    {
    case 0u: return int(uint(c) & uint(size - 1));
    case 1u: return clampI(c, 0, size - 1);
    case 2u: return min(max(c, int(rmin)), int(rmax));
    default: return int((uint(c) & rmin) | rmax);
    }
}

uint samplePoint(int su, int sv)
{
    const uint tex0 = pw(W_TEX0), texwh = pw(W_TEXWH), tex1 = pw(W_TEX1), tex2 = pw(W_TEX2);
    const uint c0 = pw(W_CLAMP0), c1 = pw(W_CLAMP1);
    const int texW = int(texwh & 0xFFFFu), texH = int(texwh >> 16u);
    // CLAMP: wms 0-1, wmt 2-3, minu 4-13, maxu 14-23, minv 24-33, maxv 34-43
    const uint minU = (c0 >> 4u) & 0x3FFu, maxU = (c0 >> 14u) & 0x3FFu;
    const uint minV = ((c0 >> 24u) | (c1 << 8u)) & 0x3FFu, maxV = (c1 >> 2u) & 0x3FFu;
    su = wrapCoord(su, texW, c0 & 3u, minU, maxU);
    sv = wrapCoord(sv, texH, (c0 >> 2u) & 3u, minV, maxV);
    const uint psm = tex0 >> 24u;
    const uint o = readPsm(psm, tex0 & 0xFFFFu, (tex0 >> 16u) & 0xFFu, uint(su), uint(sv));
    switch (psm)
    {
    case 0x00u: case 0x30u: case 0x01u: case 0x31u: return applyTexa(psm, o);
    case 0x02u: case 0x0Au: case 0x32u: case 0x3Au: return applyTexa(psm, rgba5551to8888(o));
    case 0x13u: case 0x1Bu: case 0x14u: case 0x24u: case 0x2Cu:
        return lookupClut(o & 0xFFu, (tex1 >> 16u) & 0xFFu, (tex1 >> 24u) & 0xFFu, tex2 & 0xFFu, psm);
    }
    return 0xFFFF00FFu;
}

uint lerpChannel(uint c00, uint c10, uint c01, uint c11, float fx, float fy)
{
    precise float top = float(c00) + (float(c10) - float(c00)) * fx;
    precise float bottom = float(c01) + (float(c11) - float(c01)) * fx;
    precise float v = top + (bottom - top) * fy;
    return clampU8(lroundPos(v));
}

uint sampleTexture(float s, float t, float q, uint u, uint v)
{
    const uint texwh = pw(W_TEXWH);
    const int texW = int(texwh & 0xFFFFu), texH = int(texwh >> 16u);
    precise float texUf, texVf;
    if ((pw(W_TYPE) & F_FST) != 0u)
    {
        texUf = float(u) / 16.0;
        texVf = float(v) / 16.0;
    }
    else
    {
        precise float invQ = fdiv(1.0, fabsQ(q));
        texUf = s * invQ * float(texW);
        texVf = t * invQ * float(texH);
    }
    if ((pw(W_TYPE) & F_LINEAR) == 0u)
        return samplePoint(truncI(texUf), truncI(texVf));
    precise float sampleU = texUf - 0.5;
    precise float sampleV = texVf - 0.5;
    const int u0 = int(floor(sampleU)), v0 = int(floor(sampleV));
    const int u1 = u0 + 1, v1 = v0 + 1;
    precise float fx = sampleU - float(u0);
    precise float fy = sampleV - float(v0);
    const uint c00 = samplePoint(u0, v0), c10 = samplePoint(u1, v0), c01 = samplePoint(u0, v1), c11 = samplePoint(u1, v1);
    uint res = 0u;
    for (uint sh = 0u; sh < 32u; sh += 8u)
        res |= lerpChannel((c00 >> sh) & 0xFFu, (c10 >> sh) & 0xFFu, (c01 >> sh) & 0xFFu, (c11 >> sh) & 0xFFu, fx, fy) << sh;
    return res;
}

// sho patch 0067: a bilinear sample at texel coordinates (what sampleTexture does after the divide)
uint sampleBilinearAt(precise float texUf, precise float texVf)
{
    precise float sampleU = texUf - 0.5;
    precise float sampleV = texVf - 0.5;
    const int u0 = int(floor(sampleU)), v0 = int(floor(sampleV));
    precise float fx = sampleU - float(u0);
    precise float fy = sampleV - float(v0);
    const uint c00 = samplePoint(u0, v0), c10 = samplePoint(u0 + 1, v0), c01 = samplePoint(u0, v0 + 1), c11 = samplePoint(u0 + 1, v0 + 1);
    uint res = 0u;
    for (uint sh = 0u; sh < 32u; sh += 8u)
        res |= lerpChannel((c00 >> sh) & 0xFFu, (c10 >> sh) & 0xFFu, (c01 >> sh) & 0xFFu, (c11 >> sh) & 0xFFu, fx, fy) << sh;
    return res;
}

// sho patch 0067: a texture drawn smaller than it is (more than ~1.5 texels per pixel) without mipmaps (the PS2
// game has none) samples only one spot of each pixel's footprint: shimmer and grain, worst on fire and fine
// patterns once the picture is scaled up. Here the footprint (the texel-space step to the next pixel across
// and down, from the s/t/q derivatives) is covered with up to 4x4 bilinear samples, averaged.
uint sampleTextureAA(float s, float t, float q, float sx, float tx, float qx, float sy, float ty, float qy)
{
    const uint texwh = pw(W_TEXWH);
    const float texW = float(texwh & 0xFFFFu), texH = float(texwh >> 16u);
    const float invQ = fdiv(1.0, fabsQ(q));
    const vec2 uv = vec2(s * invQ * texW, t * invQ * texH);
    const vec2 uvx = vec2((s + sx) * fdiv(1.0, fabsQ(q + qx)) * texW, (t + tx) * fdiv(1.0, fabsQ(q + qx)) * texH) - uv;
    const vec2 uvy = vec2((s + sy) * fdiv(1.0, fabsQ(q + qy)) * texW, (t + ty) * fdiv(1.0, fabsQ(q + qy)) * texH) - uv;
    const float lx = length(uvx), ly = length(uvy);
    if (!(max(lx, ly) > 1.5) || !(max(lx, ly) < 1.0e6))
        return sampleBilinearAt(uv.x, uv.y);
    const int nx = int(clamp(ceil(lx), 1.0, 4.0)), ny = int(clamp(ceil(ly), 1.0, 4.0));
    uvec4 acc = uvec4(0u);
    for (int j = 0; j < ny; ++j)
        for (int i = 0; i < nx; ++i)
        {
            const float fi = (float(i) + 0.5) / float(nx) - 0.5, fj = (float(j) + 0.5) / float(ny) - 0.5;
            const vec2 p = uv + uvx * fi + uvy * fj;
            const uint c = sampleBilinearAt(p.x, p.y);
            acc += uvec4(c & 0xFFu, (c >> 8u) & 0xFFu, (c >> 16u) & 0xFFu, c >> 24u);
        }
    const uint n = uint(nx * ny);
    acc = (acc + uvec4(n / 2u)) / n;
    return acc.r | (acc.g << 8u) | (acc.b << 16u) | (acc.a << 24u);
}

uvec4 combineTexture(uvec4 vc, uint texel)
{
    const uint tex1 = pw(W_TEX1);
    const bool hasA = (tex1 & 0xFFu) != 0u;
    const uint tfx = (tex1 >> 8u) & 0xFFu;
    const uint tr = texel & 0xFFu, tg = (texel >> 8u) & 0xFFu, tb = (texel >> 16u) & 0xFFu, ta = texel >> 24u;
    uvec4 o = uvec4(tr, tg, tb, hasA ? ta : vc.a);
    if (tfx == 0u)
    {
        o.r = clampU8(int((tr * vc.r) >> 7u));
        o.g = clampU8(int((tg * vc.g) >> 7u));
        o.b = clampU8(int((tb * vc.b) >> 7u));
        o.a = hasA ? clampU8(int((ta * vc.a) >> 7u)) : vc.a;
    }
    else if (tfx == 2u || tfx == 3u)
    {
        o.r = clampU8(int((tr * vc.r) >> 7u) + int(vc.a));
        o.g = clampU8(int((tg * vc.g) >> 7u) + int(vc.a));
        o.b = clampU8(int((tb * vc.b) >> 7u) + int(vc.a));
        o.a = hasA ? (tfx == 2u ? clampU8(int(ta + vc.a)) : ta) : vc.a;
    }
    return o;
}

bool passesAlphaTest(uint test, uint alpha)
{
    if ((test & 1u) == 0u)
        return true;
    const uint aref = (test >> 4u) & 0xFFu;
    switch ((test >> 1u) & 7u)
    {
    case 0u: return false;
    case 1u: return true;
    case 2u: return alpha < aref;
    case 3u: return alpha <= aref;
    case 4u: return alpha == aref;
    case 5u: return alpha >= aref;
    case 6u: return alpha > aref;
    default: return alpha != aref;
    }
}

)GLSL"
// (two pieces: MSVC limits one string literal to 16 KB)
R"GLSL(
void writePixel(int x, int y, uint z, uint r, uint g, uint b, uint a, uint fog)
{
    const uint type = pw(W_TYPE);
    if ((type & F_FGE) != 0u)
    {
        const uint fc = pw(W_FOG);
        const uint inv = 255u - fog;
        r = (((fog * r) >> 8u) + ((inv * (fc & 0xFFu)) >> 8u)) & 0xFFu;
        g = (((fog * g) >> 8u) + ((inv * ((fc >> 8u) & 0xFFu)) >> 8u)) & 0xFFu;
        b = (((fog * b) >> 8u) + ((inv * ((fc >> 16u) & 0xFFu)) >> 8u)) & 0xFFu;
    }
    const uint fmt = pw(W_FMT);
    const uint fbp = pw(W_FBP), fbw = max(fmt & 0xFFu, 1u), fpsm = (fmt >> 8u) & 0xFFu;
    const uint zbp = pw(W_ZBP), zpsm = (fmt >> 16u) & 0xFFu;
    const bool zmask = ((fmt >> 24u) & 1u) != 0u;
    const uint test = pw(W_TEST);

    // classifyAlphaTest
    bool wRgb = true, wA = true, wZ = true;
    if (!passesAlphaTest(test, a))
    {
        switch ((test >> 12u) & 3u)
        {
        case 1u: wZ = false; break;
        case 2u: wRgb = false; wA = false; break;
        case 3u:
            wZ = false;
            if (fpsm == 0x00u)
                wA = false;
            break;
        default: wRgb = false; wA = false; wZ = false; break;
        }
    }
    const bool wFb = wRgb || wA;
    if (!wFb && !wZ)
        return;

    const uint ztst = (test >> 17u) & 3u;
    const bool abe = (type & F_ABE) != 0u;
    const uint fbmsk = pw(W_FBMSK);
    const bool preserveDA = wRgb && !wA && fpsm == 0x00u;
    const bool dateRead = ((test >> 14u) & 1u) != 0u && (fpsm == 0x00u || fpsm == 0x02u || fpsm == 0x0Au);
    const bool sixteen = fpsm == 0x02u || fpsm == 0x0Au || fpsm == 0x32u || fpsm == 0x3Au;
    const bool frmw = dateRead || (wFb && (fbmsk != 0u || abe || preserveDA));
    uint raw = 0u, fb = 0u;
    if (frmw)
    {
        raw = fbRead(fpsm, fbp, fbw, x, y);
        fb = raw;
        if (sixteen)
            fb = rgba5551to8888(fb);
        else if (fpsm == 0x01u)
            fb |= 0x80000000u;
    }
    // passesDestinationAlphaTest
    if (((test >> 14u) & 1u) != 0u)
    {
        const bool datm = ((test >> 15u) & 1u) != 0u;
        if (fpsm == 0x00u && (((raw >> 31u) & 1u) != 0u) != datm)
            return;
        if ((fpsm == 0x02u || fpsm == 0x0Au) && (((raw >> 15u) & 1u) != 0u) != datm)
            return;
    }
    if (ztst == 0u)
        return;
    if (ztst >= 2u)
    {
        const uint stored = zRead(zpsm, zbp, fbw, x, y);
        if (ztst == 2u ? !(z >= stored) : !(z > stored))
            return;
    }
    if (wFb)
    {
        if (abe)
        {
            const uint dr = fb & 0xFFu, dg = (fb >> 8u) & 0xFFu, db = (fb >> 16u) & 0xFFu, da = fb >> 24u;
            if (!((type & F_PABE) != 0u && (a & 0x80u) == 0u))
            {
                const uint al = pw(W_ALPHA);
                const uint as = al & 3u, bs = (al >> 2u) & 3u, cs = (al >> 4u) & 3u, ds = (al >> 6u) & 3u;
                const int fix = int((al >> 8u) & 0xFFu);
                const int cA = cs == 0u ? int(a) : (cs == 1u ? int(da) : fix);
                const ivec3 s3 = ivec3(int(r), int(g), int(b)), d3 = ivec3(int(dr), int(dg), int(db));
                const ivec3 A = as == 0u ? s3 : (as == 1u ? d3 : ivec3(0));
                const ivec3 B = bs == 0u ? s3 : (bs == 1u ? d3 : ivec3(0));
                const ivec3 D = ds == 0u ? s3 : (ds == 1u ? d3 : ivec3(0));
                r = clampU8(((A.x - B.x) * cA >> 7) + D.x);
                g = clampU8(((A.y - B.y) * cA >> 7) + D.y);
                b = clampU8(((A.z - B.z) * cA >> 7) + D.z);
            }
        }
        if (wA && (pw(W_MISC) & 1u) != 0u && fpsm != 0x01u)
            a |= 0x80u;
        uint pixel = pack32(r, g, b, a);
        if (fbmsk != 0u)
            pixel = (pixel & ~fbmsk) | (fb & fbmsk);
        if (preserveDA)
            pixel = (pixel & 0x00FFFFFFu) | (fb & 0xFF000000u);
        if (sixteen)
            pixel = rgba8888to5551(pixel);
        fbWrite(fpsm, fbp, fbw, x, y, pixel);
    }
    if (wZ && !zmask)
        zWrite(zpsm, zbp, fbw, x, y, z);
}

#ifdef HIRES
// a texture that is a hi-res slot (the frame drawn to earlier): sampled at hi-res, clamped to the slot
uint sampleHiTex(float u, float v)
{
    const uint texwh = pw(W_TEXWH);
    const int maxX = min(int(gHW), int(ceil(float(texwh & 0xFFFFu) * gSx))) - 1;
    const int maxY = min(int(gHH), int(ceil(float(texwh >> 16u) * gSy))) - 1;
    const uint psm = pw(W_TEX0) >> 24u;
    const float hu = u * gSx, hv = v * gSy;
    if ((pw(W_TYPE) & F_LINEAR) == 0u)
    {
        const uint raw = hi[gHiT + uint(clampI(int(floor(hv)), 0, maxY)) * gHW + uint(clampI(int(floor(hu)), 0, maxX))];
        return applyTexa(psm, psm == 0x01u ? (raw & 0x00FFFFFFu) : raw);
    }
    const float su = hu - 0.5, sv = hv - 0.5;
    const int u0 = int(floor(su)), v0 = int(floor(sv));
    const float fx = su - float(u0), fy = sv - float(v0);
    const uint xa = uint(clampI(u0, 0, maxX)), xb = uint(clampI(u0 + 1, 0, maxX));
    const uint ya = uint(clampI(v0, 0, maxY)) * gHW, yb = uint(clampI(v0 + 1, 0, maxY)) * gHW;
    uint c00 = hi[gHiT + ya + xa], c10 = hi[gHiT + ya + xb], c01 = hi[gHiT + yb + xa], c11 = hi[gHiT + yb + xb];
    if (psm == 0x01u)
    {
        c00 &= 0x00FFFFFFu; c10 &= 0x00FFFFFFu; c01 &= 0x00FFFFFFu; c11 &= 0x00FFFFFFu;
    }
    uint res = 0u;
    for (uint sh = 0u; sh < 32u; sh += 8u)
        res |= lerpChannel((c00 >> sh) & 0xFFu, (c10 >> sh) & 0xFFu, (c01 >> sh) & 0xFFu, (c11 >> sh) & 0xFFu, fx, fy) << sh;
    return applyTexa(psm, res);
}
#else
uint sampleHiTex(float u, float v) { return 0u; }
#endif

// fx, fy: where in the frame the pixel is sampled (its top-left corner; x, y at 1x)
void drawSprite(int x, int y, float fx, float fy)
{
    const uint type = pw(W_TYPE);
    const uint col = pw(W_G + 9);
    uint r = col & 0xFFu, g = (col >> 8u) & 0xFFu, b = (col >> 16u) & 0xFFu, a = col >> 24u;
    const uint z1 = pw(W_G + 8), fog = pw(W_G + 10);
    if ((type & F_TME) == 0u)
    {
        writePixel(x, y, z1, r, g, b, a, fog);
        return;
    }
    const int ux0 = int(pw(W_G + 0)), uy0 = int(pw(W_G + 1));
    const float spriteW = float(int(pw(W_G + 2))), spriteH = float(int(pw(W_G + 3)));
    const float u0f = pf(W_G + 4), v0f = pf(W_G + 5), u1f = pf(W_G + 6), v1f = pf(W_G + 7);
#ifdef HIRES
    // sho patch 0089: a sprite drawn about 1:1 (text, icons, menu pictures) is sampled where the PS2 samples it,
    // once per PS2 pixel: its texels then land exactly as at 1x (no half-texel shimmer, no bits of the next glyph)
    if (gUiNative && (type & F_UI2D) != 0u && (type & F_LINEAR) == 0u && !hiTexture())
    {
        fx = floor(fx);
        fy = floor(fy);
    }
#endif
    precise float ty = fdiv(fy - float(uy0), spriteH);
    precise float texVf = v0f + (v1f - v0f) * ty;
    precise float tx = fdiv(fx - float(ux0), spriteW);
    precise float texUf = u0f + (u1f - u0f) * tx;
    uint texel;
    if (hiTexture())
        texel = sampleHiTex(texUf, texVf);
    else if ((type & F_FST) != 0u)
    {
        precise float fu = texUf * 16.0 + 0.5;
        precise float fv = texVf * 16.0 + 0.5;
        const uint su = uint(clampI(truncI(fu), 0, 0xFFFF)), sv = uint(clampI(truncI(fv), 0, 0xFFFF));
        texel = sampleTexture(0.0, 0.0, 1.0, su, sv);
    }
    else
    {
        const uint texwh = pw(W_TEXWH);
        texel = sampleTexture(fdiv(texUf, float(texwh & 0xFFFFu)), fdiv(texVf, float(texwh >> 16u)), 1.0, 0u, 0u);
    }
    const uvec4 c = combineTexture(uvec4(r, g, b, a), texel);
    writePixel(x, y, z1, c.r, c.g, c.b, c.a, fog);
}

double vz(int k) { return packDouble2x32(uvec2(pw(W_G + 8 + k * 9), pw(W_G + 9 + k * 9))); }
uint vcol(int k) { return pw(W_G + 10 + k * 9); }
float vs(int k) { return pf(W_G + 11 + k * 9); }
float vt(int k) { return pf(W_G + 12 + k * 9); }
float vq(int k) { return pf(W_G + 13 + k * 9); }
uint vuv(int k) { return pw(W_G + 14 + k * 9); }
uint vfog(int k) { return pw(W_G + 15 + k * 9); }
float ch(uint c, uint sh) { return float((c >> sh) & 0xFFu); }

// px, py: the spot sampled (the pixel's centre: x + 0.5, y + 0.5 at 1x)
void drawTriangle(int x, int y, float px, float py)
{
    const uint type = pw(W_TYPE);
#ifdef HIRES
    // sho patch 0135: point-sampled flat 2D (text, HUD: F_UI2D, see 0089) is also covered as at 1x -- a hi-res pixel
    // is drawn when the centre of the PS2 pixel it lies in is inside -- so text that moves by a fraction of a PS2
    // pixel (which 1x rounds away) doesn't shift its hi-res edges against its 1x-sampled texels (the shaking text at
    // RENDER SCALE 2x and up). Sprites were already covered by whole PS2 pixels.
    if (gUiNative && (type & F_UI2D) != 0u && (type & F_LINEAR) == 0u && !hiTexture())
    {
        px = floor(px) + 0.5;
        py = floor(py) + 0.5;
    }
    // sho patch 0136: filtered flat 2D (the game's text and HUD are drawn with bilinear filtering, so 0135 didn't
    // reach them) is placed as at 1x: moved by under half a PS2 pixel so its top-left corner sits where 1x starts
    // drawing it (the first PS2 pixel whose centre is inside), and drawn and sampled there at hi-res. Text whose
    // position wobbles by a fraction of a PS2 pixel (which 1x rounds away) then stays still, and keeps its smooth
    // hi-res edges and filtering. Both triangles of a quad have the same top-left corner, so they move together.
    else if (gUiNative && (type & F_UI2D) != 0u && !hiTexture())
    {
        const float mnx = min(pf(W_G + 0), min(pf(W_G + 2), pf(W_G + 4)));
        const float mny = min(pf(W_G + 1), min(pf(W_G + 3), pf(W_G + 5)));
        px -= ceil(mnx - 0.5) - mnx;
        py -= ceil(mny - 0.5) - mny;
    }
#endif
    const float fx0 = pf(W_G + 0), fy0 = pf(W_G + 1), fx1 = pf(W_G + 2), fy1 = pf(W_G + 3), fx2 = pf(W_G + 4), fy2 = pf(W_G + 5);
    const float winding = pf(W_G + 6), invAbsDenom = pf(W_G + 7);
    precise float w0 = (((fy1 - fy2) * (px - fx2) + (fx2 - fx1) * (py - fy2)) * winding) * invAbsDenom;
    precise float w1 = (((fy2 - fy0) * (px - fx2) + (fx0 - fx2) * (py - fy2)) * winding) * invAbsDenom;
    precise float w2 = 1.0 - w0 - w1;
    const float eps = 1.0e-4;
    if (w0 < -eps || w1 < -eps || w2 < -eps)
        return;
    precise double z = vz(0) * double(w0) + vz(1) * double(w1) + vz(2) * double(w2);
    const uint c0 = vcol(0), c1 = vcol(1), c2 = vcol(2);
    uint r, g, b, a;
    if ((type & F_IIP) != 0u)
    {
        precise float fr = ch(c0, 0u) * w0 + ch(c1, 0u) * w1 + ch(c2, 0u) * w2;
        precise float fg = ch(c0, 8u) * w0 + ch(c1, 8u) * w1 + ch(c2, 8u) * w2;
        precise float fb = ch(c0, 16u) * w0 + ch(c1, 16u) * w1 + ch(c2, 16u) * w2;
        precise float fa = ch(c0, 24u) * w0 + ch(c1, 24u) * w1 + ch(c2, 24u) * w2;
        r = clampU8(truncI(fr));
        g = clampU8(truncI(fg));
        b = clampU8(truncI(fb));
        a = clampU8(truncI(fa));
    }
    else
    {
        r = c2 & 0xFFu;
        g = (c2 >> 8u) & 0xFFu;
        b = (c2 >> 16u) & 0xFFu;
        a = c2 >> 24u;
    }
    if ((type & F_TME) != 0u)
    {
        float is = 0.0, it = 0.0, iq = 1.0;
        uint iu = 0u, iv = 0u;
        // the weights the texture coordinates are taken at (the pixel's own, but see below)
        float sw0 = w0, sw1 = w1, sw2 = w2;
        bool snapped = false;
#ifdef HIRES
        // sho patch 0089: flat 2D drawn about 1:1 (text, HUD, menu pictures: F_UI2D, decided when the primitive is
        // encoded): point-sampled ones are sampled at the centre of the PS2 pixel this hi-res pixel is in, as at 1x
        if (gUiNative && (type & F_UI2D) != 0u && !hiTexture())
        {
            if ((type & F_LINEAR) == 0u)
            {
                const float spx = floor(px) + 0.5, spy = floor(py) + 0.5;
                sw0 = (((fy1 - fy2) * (spx - fx2) + (fx2 - fx1) * (spy - fy2)) * winding) * invAbsDenom;
                sw1 = (((fy2 - fy0) * (spx - fx2) + (fx0 - fx2) * (spy - fy2)) * winding) * invAbsDenom;
                sw2 = 1.0 - sw0 - sw1;
            }
            snapped = true;
        }
#endif
        if ((type & F_FST) != 0u)
        {
            precise float fu = float(vuv(0) & 0xFFFFu) * sw0 + float(vuv(1) & 0xFFFFu) * sw1 + float(vuv(2) & 0xFFFFu) * sw2;
            precise float fv = float(vuv(0) >> 16u) * sw0 + float(vuv(1) >> 16u) * sw1 + float(vuv(2) >> 16u) * sw2;
            if (snapped)
            {
                // a PS2 pixel only partly inside: its centre may be outside the quad -- stay on this quad's texels
                const vec3 U = vec3(float(vuv(0) & 0xFFFFu), float(vuv(1) & 0xFFFFu), float(vuv(2) & 0xFFFFu));
                const vec3 V = vec3(float(vuv(0) >> 16u), float(vuv(1) >> 16u), float(vuv(2) >> 16u));
                // (filtered: half a texel in from the edges, so the filter doesn't reach past them either)
                const float inset = (type & F_LINEAR) != 0u ? 8.0 : 0.0;
                const float uLo = min(U.x, min(U.y, U.z)) + inset, vLo = min(V.x, min(V.y, V.z)) + inset;
                fu = clamp(fu, uLo, max(uLo, max(U.x, max(U.y, U.z)) - 1.0 - inset));
                fv = clamp(fv, vLo, max(vLo, max(V.x, max(V.y, V.z)) - 1.0 - inset));
            }
            iu = uint(truncI(fu)) & 0xFFFFu;
            iv = uint(truncI(fv)) & 0xFFFFu;
        }
        else
        {
            precise float ss = vs(0) * sw0 + vs(1) * sw1 + vs(2) * sw2;
            precise float tt = vt(0) * sw0 + vt(1) * sw1 + vt(2) * sw2;
            precise float qq = vq(0) * sw0 + vq(1) * sw1 + vq(2) * sw2;
            if (snapped)
            {
                ss = clamp(ss, min(vs(0), min(vs(1), vs(2))), max(vs(0), max(vs(1), vs(2))));
                tt = clamp(tt, min(vt(0), min(vt(1), vt(2))), max(vt(0), max(vt(1), vt(2))));
            }
            is = ss;
            it = tt;
            iq = qq;
        }
        uint texel;
        if (hiTexture())
        {
            const uint texwh = pw(W_TEXWH);
            if ((type & F_FST) != 0u)
                texel = sampleHiTex((float(vuv(0) & 0xFFFFu) * w0 + float(vuv(1) & 0xFFFFu) * w1 + float(vuv(2) & 0xFFFFu) * w2) / 16.0,
                                    (float(vuv(0) >> 16u) * w0 + float(vuv(1) >> 16u) * w1 + float(vuv(2) >> 16u) * w2) / 16.0);
            else
            {
                const float invQ = fdiv(1.0, fabsQ(iq));
                texel = sampleHiTex(is * invQ * float(texwh & 0xFFFFu), it * invQ * float(texwh >> 16u));
            }
        }
        else if ((type & (F_TEXAA | F_LINEAR | F_FST)) == (F_TEXAA | F_LINEAR))
        {
            // the barycentric weights' steps one pixel across / down
            float d0x = ((fy1 - fy2) * winding) * invAbsDenom, d1x = ((fy2 - fy0) * winding) * invAbsDenom;
            float d0y = ((fx2 - fx1) * winding) * invAbsDenom, d1y = ((fx0 - fx2) * winding) * invAbsDenom;
            float d2x = -d0x - d1x, d2y = -d0y - d1y;
#ifdef HIRES
            // one hi-res pixel is 1/S of a PS2 pixel: a smaller footprint
            d0x /= gSx; d1x /= gSx; d2x /= gSx; d0y /= gSy; d1y /= gSy; d2y /= gSy;
#endif
            texel = sampleTextureAA(is, it, iq,
                                    vs(0) * d0x + vs(1) * d1x + vs(2) * d2x, vt(0) * d0x + vt(1) * d1x + vt(2) * d2x,
                                    vq(0) * d0x + vq(1) * d1x + vq(2) * d2x,
                                    vs(0) * d0y + vs(1) * d1y + vs(2) * d2y, vt(0) * d0y + vt(1) * d1y + vt(2) * d2y,
                                    vq(0) * d0y + vq(1) * d1y + vq(2) * d2y);
        }
        else
            texel = sampleTexture(is, it, iq, iu, iv);
        const uvec4 c = combineTexture(uvec4(r, g, b, a), texel);
        r = c.r;
        g = c.g;
        b = c.b;
        a = c.a;
    }
    precise float ffog = float(vfog(0)) * w0 + float(vfog(1)) * w1 + float(vfog(2)) * w2;
    const uint fog = clampU8(truncI(ffog));
    writePixel(x, y, uint(z + 0.5lf), r, g, b, a, fog);
}

void main()
{
    const uvec4 t = tiles[gl_WorkGroupID.x];
#ifdef HIRES
    const int X = int((t.x & 0xFFFFu) * 16u + gl_LocalInvocationID.x);
    const int Y = int((t.x >> 16u) * 16u + gl_LocalInvocationID.y);
    gHW = prm[0];
    gHH = prm[1];
    if (X >= int(gHW) || Y >= int(gHH))
        return;
    gSx = uintBitsToFloat(prm[2]);
    gSy = uintBitsToFloat(prm[3]);
    const uint slotSize = prm[4];
    gUiNative = (prm[5] & 1u) != 0u;
    gHiIdx = uint(Y) * gHW + uint(X);
    const float cornerX = float(X) / gSx, cornerY = float(Y) / gSy;
    const float centreX = (float(X) + 0.5) / gSx, centreY = (float(Y) + 0.5) / gSy;
    const int x = int(floor(centreX)), y = int(floor(centreY));
#else
    const int x = int((t.x & 0xFFFFu) * 16u + gl_LocalInvocationID.x);
    const int y = int((t.x >> 16u) * 16u + gl_LocalInvocationID.y);
    const float cornerX = float(x), cornerY = float(y), centreX = float(x) + 0.5, centreY = float(y) + 0.5;
#endif
    for (uint i = 0u; i < t.z; ++i)
    {
        P = list[t.y + i] * 64u;
        const uint bb0 = pw(W_BB0), bb1 = pw(W_BB1);
        if (x < int(bb0 & 0xFFFFu) || y < int(bb0 >> 16u) || x > int(bb1 & 0xFFFFu) || y > int(bb1 >> 16u))
            continue;
#ifdef HIRES
        const uint hs = pw(W_HI);
        gHiC = ((hs & 0xFFu) - 1u) * slotSize;
        gHiZ = (((hs >> 8u) & 0xFFu) - 1u) * slotSize;
        gHiT = (((hs >> 16u) & 0xFFu) - 1u) * slotSize;
#endif
        const uint type = pw(W_TYPE) & 0xFFu;
        if (type == 6u)
            drawSprite(x, y, cornerX, cornerY);
        else if (type == 3u)
            drawTriangle(x, y, centreX, centreY);
        else if (type == 0u)
        {
            const uint col = pw(W_G + 9);
            writePixel(x, y, pw(W_G + 8), col & 0xFFu, (col >> 8u) & 0xFFu, (col >> 16u) & 0xFFu, col >> 24u, pw(W_G + 10));
        }
        else if (type == 7u)
        {
            // ClearFramebuffer: the encoded value, FBMSK kept
            const uint fmt = pw(W_FMT), fpsm = (fmt >> 8u) & 0xFFu, fbw = max(fmt & 0xFFu, 1u);
            uint v = pw(W_G + 9);
            const uint m = pw(W_FBMSK);
            if (m != 0u)
            {
                const uint old = fbRead(fpsm, pw(W_FBP), fbw, x, y);
                v = (v & ~m) | (old & m);
            }
            fbWrite(fpsm, pw(W_FBP), fbw, x, y, v);
        }
    }
#ifndef HIRES
    cFlushAll(); // sho patch 0109: the pixel's values back to GS memory
#endif
}
)GLSL";

// ---- host -> local transfers: GSCpuBackend::UploadImage, one thread per pixel
static const char *kGsGlslUpload = R"GLSL(
layout(local_size_x = 64) in;
layout(std430, binding = 6) readonly buffer DataB { uint data[]; };
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
uint dataByte(uint o) { return (data[o >> 2u] >> ((o & 3u) * 8u)) & 0xFFu; }
#ifdef BATCH
// sho patch 1097: several transfers in one pass, one row of groups each (9 values per transfer from uBase on); no two
// of them write the same 8 KiB page, so the order they run in doesn't matter
layout(location = 0) uniform uint uBase;
#define P(n) prm[(uBase + gl_WorkGroupID.y) * 9u + (n)]
#else
#define P(n) prm[n]
#endif
void main()
{
#ifdef BATCH
    const uint i = gl_WorkGroupID.x * 64u + gl_LocalInvocationID.x;
#else
    const uint i = gl_GlobalInvocationID.x;
#endif
    // dbp, dbw, dpsm, dsax, dsay, rrw, first pixel, pixel count, data byte offset
    if (i >= P(7))
        return;
    const uint dpsm = P(2), idx = P(6) + i, o = P(8);
    uint value;
    if (dpsm == 0x00u || dpsm == 0x30u)
        value = dataByte(o + i * 4u) | (dataByte(o + i * 4u + 1u) << 8u) | (dataByte(o + i * 4u + 2u) << 16u) | (dataByte(o + i * 4u + 3u) << 24u);
    else if (dpsm == 0x01u || dpsm == 0x31u)
        value = dataByte(o + i * 3u) | (dataByte(o + i * 3u + 1u) << 8u) | (dataByte(o + i * 3u + 2u) << 16u);
    else if (dpsm == 0x02u || dpsm == 0x0Au || dpsm == 0x32u || dpsm == 0x3Au)
        value = dataByte(o + i * 2u) | (dataByte(o + i * 2u + 1u) << 8u);
    else if (dpsm == 0x13u || dpsm == 0x1Bu)
        value = dataByte(o + i);
    else
        value = (dataByte(o + i / 2u) >> ((i & 1u) * 4u)) & 0x0Fu;
    writePsm(dpsm, P(0), P(1), P(3) + idx % P(5), P(4) + idx / P(5), value);
}
)GLSL";

// ---- local -> local transfers (source and destination apart): GSCpuBackend::PerformLocalToLocalTransfer
static const char *kGsGlslLocalCopy = R"GLSL(
layout(local_size_x = 64) in;
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
void main()
{
    // sbp sbw spsm ssax ssay dbp dbw dpsm dsax dsay rrw rrh dir
    const uint p = gl_GlobalInvocationID.x;
    const uint rrw = prm[10], rrh = prm[11];
    if (p >= rrw * rrh)
        return;
    uint x = p % rrw, y = p / rrw;
    if ((prm[12] & 2u) != 0u)
        x = rrw - x - 1u;
    if ((prm[12] & 1u) != 0u)
        y = rrh - y - 1u;
    const uint v = readPsm(prm[2], prm[0], prm[1], x + prm[3], y + prm[4]);
    writePsm(prm[7], prm[5], prm[6], x + prm[8], y + prm[9], v);
}
)GLSL";

// ---- palettes: GSCpuBackend::LoadClutUnlocked into the working slot / a copy of it into a ring slot
static const char *kGsGlslClut = R"GLSL(
layout(local_size_x = 256) in;
layout(std430, binding = 5) buffer ClutB { uint clut[]; };
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
uint swizzleCsm1(uint i) { return (i & ~0x18u) | ((i & 0x08u) << 1u) | ((i & 0x10u) >> 1u); }
void main()
{
    const uint e = gl_GlobalInvocationID.x;
    const uint work = prm[0] * 512u;
    if (prm[1] != 0u)
    {
        // publish: copy the working slot to slot prm[2]
        clut[prm[2] * 512u + e] = clut[work + e];
        clut[prm[2] * 512u + e + 256u] = clut[work + e + 256u];
        return;
    }
    // load: psm cpsm csm csa cbp cbw cou cov
    const uint psm = prm[3], cpsm = prm[4], csm = prm[5], csa = prm[6], cbp = prm[7], cbw = prm[8], cou = prm[9], cov = prm[10];
    const bool fourBit = psm == 0x14u || psm == 0x24u || psm == 0x2Cu;
    const bool sixteen = cpsm == 0x02u || cpsm == 0x0Au;
    const uint entryCount = fourBit ? 16u : 256u;
    const uint csaMask = sixteen ? 0x1Fu : 0x0Fu;
    const uint destBase = (csa & csaMask) << 4u;
    const bool suffix = csm == 0u && !sixteen && !fourBit;
    const uint first = suffix ? destBase : 0u;
    if (e < first || e >= entryCount)
        return;
    uint sx, sy, sw = 1u;
    if (csm == 0u)
    {
        const uint si = swizzleCsm1(e);
        sx = si & 0x0Fu;
        sy = si >> 4u;
    }
    else
    {
        sw = cbw != 0u ? cbw : 1u;
        sx = (cou << 4u) + e;
        sy = cov;
    }
    const uint raw = readPsm(cpsm, cbp, sw, sx, sy);
    const uint d = (suffix ? e : destBase + e) & (sixteen ? 0x1FFu : 0x0FFu);
    if (sixteen)
        clut[work + d] = raw & 0xFFFFu;
    else
    {
        clut[work + d] = raw & 0xFFFFu;
        clut[work + d + 256u] = raw >> 16u;
    }
}
)GLSL";

// ---- sho patch 0093: a run of palette loads and copies (as kGsGlslClut, one after another) in one dispatch, one
// workgroup: prm[0] = how many, then 11 words each. Fire and smoke change palette for nearly every sprite; one
// dispatch (and one memory barrier) per load and per copy cost the GPU thousands of stalls a frame.
static const char *kGsGlslClutBatch = R"GLSL(
layout(local_size_x = 256) in;
layout(std430, binding = 5) buffer ClutB { uint clut[]; };
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
uint swizzleCsm1(uint i) { return (i & ~0x18u) | ((i & 0x08u) << 1u) | ((i & 0x10u) >> 1u); }
void clutOp(uint b, uint e)
{
    const uint work = prm[b] * 512u;
    if (prm[b + 1u] != 0u)
    {
        clut[prm[b + 2u] * 512u + e] = clut[work + e];
        clut[prm[b + 2u] * 512u + e + 256u] = clut[work + e + 256u];
        return;
    }
    const uint psm = prm[b + 3u], cpsm = prm[b + 4u], csm = prm[b + 5u], csa = prm[b + 6u], cbp = prm[b + 7u],
               cbw = prm[b + 8u], cou = prm[b + 9u], cov = prm[b + 10u];
    const bool fourBit = psm == 0x14u || psm == 0x24u || psm == 0x2Cu;
    const bool sixteen = cpsm == 0x02u || cpsm == 0x0Au;
    const uint entryCount = fourBit ? 16u : 256u;
    const uint csaMask = sixteen ? 0x1Fu : 0x0Fu;
    const uint destBase = (csa & csaMask) << 4u;
    const bool suffix = csm == 0u && !sixteen && !fourBit;
    const uint first = suffix ? destBase : 0u;
    if (e < first || e >= entryCount)
        return;
    uint sx, sy, sw = 1u;
    if (csm == 0u)
    {
        const uint si = swizzleCsm1(e);
        sx = si & 0x0Fu;
        sy = si >> 4u;
    }
    else
    {
        sw = cbw != 0u ? cbw : 1u;
        sx = (cou << 4u) + e;
        sy = cov;
    }
    const uint raw = readPsm(cpsm, cbp, sw, sx, sy);
    const uint d = (suffix ? e : destBase + e) & (sixteen ? 0x1FFu : 0x0FFu);
    if (sixteen)
        clut[work + d] = raw & 0xFFFFu;
    else
    {
        clut[work + d] = raw & 0xFFFFu;
        clut[work + d + 256u] = raw >> 16u;
    }
}
void main()
{
    const uint e = gl_LocalInvocationID.x;
    const uint n = prm[0];
    for (uint k = 0u; k < n; ++k)
    {
        clutOp(1u + k * 11u, e);
        memoryBarrierBuffer();
        barrier();
    }
}
)GLSL";

// ---- sho patch 0064: the flashlight, lit per pixel from the depth buffer (see gs_flashlight.h)
// prm (uints / floats): 0 fb block, 1 fbw, 2 fpsm, 3 z block, 4 zpsm, 5 width, 6 height, 7 light count,
// 8-10 cam right, 11-13 cam up, 14-16 cam at, 17-19 cam pos, 20-21 viewWindow, 22 zScale, 23 zShift,
// 24 strength, then per light (12 floats from 28): pos (3), dir (3), cosOuter, colour (3), 2 spare
// sho patch 0160: 25 PSP (1 = FLASHLIGHT = PSP), 26 the PSP's light colour (1, or 0x20/0xFF); per light 38/50 how far
// behind the torch its texture is projected from, 39/51 tan of the cone's half-angle
static const char *kGsGlslFlashlight = R"GLSL(
layout(local_size_x = 16, local_size_y = 16) in;
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
float pf(uint k) { return uintBitsToFloat(prm[k]); }
vec3 pv(uint k) { return vec3(pf(k), pf(k + 1u), pf(k + 2u)); }
uint W, H, ZB, ZPSM, FBW;
vec3 camR, camU, camA, camP;
vec2 vw;
float zScale, zShift;
// sho patch 0070: on the hi-res slots (HIRES: prm 52 colour slot offset, 53 depth slot offset, 54 pixels per
// PS2 pixel; W, H are the slots' size)
#ifdef HIRES
layout(std430, binding = 8) buffer HiB { uint hi[]; };
uint colAt(uint x, uint y) { return hi[prm[52] + y * W + x]; }
void colPut(uint x, uint y, uint c) { hi[prm[52] + y * W + x] = c; }
float rawZ(int x, int y)
{
    uint z = hi[prm[53] + uint(y) * W + uint(x)];
    z &= ZPSM == 0x30u ? 0xFFFFFFFFu : (ZPSM == 0x31u ? 0xFFFFFFu : 0xFFFFu);
    return float(z);
}
int radiusScale() { return max(1, int(prm[54])); }
#else
uint colAt(uint x, uint y) { return readPsm(prm[2], prm[0], FBW, x, y); }
void colPut(uint x, uint y, uint c) { writePsm(prm[2], prm[0], FBW, x, y, c); }
float rawZ(int x, int y)
{
    uint z = readPsm(ZPSM, ZB, FBW, uint(x), uint(y));
    if (ZPSM == 0x31u) z &= 0xFFFFFFu;
    return float(z);
}
int radiusScale() { return 1; }
#endif
// distance along the camera's view direction (0 = nothing drawn there: sky)
float viewW(int x, int y)
{
    const float z = rawZ(x, y);
    if (z <= 0.0)
        return 0.0;
    const float d = z - zShift;
    return d > 1.0 ? zScale / d : 0.0;
}
vec3 worldAt(float sx, float sy, float w)
{
    const float x = -(sx - float(W) * 0.5) / (float(W) * 0.5) * vw.x * w;
    const float y = -(sy - float(H) * 0.5) / (float(H) * 0.5) * vw.y * w;
    return camP + camR * x + camU * y + camA * w;
}
vec3 toScreen(vec3 p) // x, y, w
{
    const vec3 d = p - camP;
    const float w = dot(d, camA);
    const float x = dot(d, camR), y = dot(d, camU);
    return vec3(float(W) * 0.5 - float(W) * 0.5 * (x / w) / vw.x, float(H) * 0.5 - float(H) * 0.5 * (y / w) / vw.y, w);
}
void main()
{
    W = prm[5]; H = prm[6]; ZB = prm[3]; ZPSM = prm[4]; FBW = prm[1];
    const int x = int(gl_GlobalInvocationID.x), y = int(gl_GlobalInvocationID.y);
    if (x >= int(W) || y >= int(H))
        return;
    camR = pv(8u); camU = pv(11u); camA = pv(14u); camP = pv(17u);
    vw = vec2(pf(20u), pf(21u)); zScale = pf(22u); zShift = pf(23u);
    const float strength = pf(24u);
    const float w = viewW(x, y);
    if (w <= 0.0)
        return;
    const vec3 P = worldAt(float(x) + 0.5, float(y) + 0.5, w);
    const uint FB = prm[0], FPSM = prm[2];
    const uint c = colAt(uint(x), uint(y));
    // the characters (Travis...) write the frame buffer's alpha, the world doesn't (FBMSK): don't let the
    // torch light the one holding it
    const bool character = ((c >> 24u) & 0xFFu) >= 0x40u;
    // sho patch 0107: a pixel no torch's cone reaches is left as it is before anything else is read -- most of the
    // screen (the normal below reads 12 depth values, the shadow 16 more)
    {
        bool any = false;
        const uint n0 = min(prm[7], 2u);
        for (uint li = 0u; li < n0 && !any; ++li)
        {
            const uint b = 28u + li * 12u;
            const vec3 V0 = P - pv(b);
            const float d0 = length(V0);
            if (d0 < 1e-4)
                continue;
            if (prm[25] != 0u) // sho patch 0160: the PSP's cone (its texture projected from behind the lens)
            {
                const vec3 D0 = normalize(pv(b + 3u));
                const vec3 Q0 = P - (pv(b) - D0 * max(pf(b + 10u), 0.0));
                const float qz0 = dot(Q0, D0);
                any = qz0 > 1e-3 && length(Q0 - D0 * qz0) < qz0 * pf(b + 11u);
                continue;
            }
            any = dot(V0 / d0, normalize(pv(b + 3u))) > pf(b + 6u) && 1.0 / (1.0 + 0.15 * d0 * d0) > 0.004;
        }
        if (!any)
            return;
    }
    // the surface's normal from the neighbours' positions, 3 pixels each way (the depth buffer's 16-bit steps
    // make 1-pixel differences noisy: speckled light), taking the side that continues the surface
    vec3 dx = vec3(0.0), dy = vec3(0.0);
    const int rs = radiusScale();
    for (int rr = 3; rr >= 1; --rr)
    {
        const int r = rr * rs;
        const float wl = x - r >= 0 ? viewW(x - r, y) : 0.0, wr = x + r < int(W) ? viewW(x + r, y) : 0.0;
        const float wu = y - r >= 0 ? viewW(x, y - r) : 0.0, wd = y + r < int(H) ? viewW(x, y + r) : 0.0;
        const float tol = 0.15 * w;
        const bool okL = wl > 0.0 && abs(wl - w) < tol, okR = wr > 0.0 && abs(wr - w) < tol;
        const bool okU = wu > 0.0 && abs(wu - w) < tol, okD = wd > 0.0 && abs(wd - w) < tol;
        if (dx == vec3(0.0))
        {
            if (okL && okR) dx = worldAt(float(x + r) + 0.5, float(y) + 0.5, wr) - worldAt(float(x - r) + 0.5, float(y) + 0.5, wl);
            else if (okR) dx = worldAt(float(x + r) + 0.5, float(y) + 0.5, wr) - P;
            else if (okL) dx = P - worldAt(float(x - r) + 0.5, float(y) + 0.5, wl);
        }
        if (dy == vec3(0.0))
        {
            if (okU && okD) dy = worldAt(float(x) + 0.5, float(y + r) + 0.5, wd) - worldAt(float(x) + 0.5, float(y - r) + 0.5, wu);
            else if (okD) dy = worldAt(float(x) + 0.5, float(y + r) + 0.5, wd) - P;
            else if (okU) dy = P - worldAt(float(x) + 0.5, float(y - r) + 0.5, wu);
        }
    }
    vec3 N = cross(dy, dx);
    const float nl = length(N);
    N = nl > 1e-9 ? N / nl : -camA;
    if (dot(N, camP - P) < 0.0)
        N = -N;
    vec3 light = vec3(0.0);
    const uint count = min(prm[7], 2u);
    const bool psp = prm[25] != 0u; // sho patch 0160
    vec3 pspAdd = vec3(0.0);
    for (uint li = 0u; li < count; ++li)
    {
        const uint b = 28u + li * 12u;
        const vec3 L = pv(b), D = normalize(pv(b + 3u));
        const float cosOuter = pf(b + 6u);
        const vec3 col = pv(b + 7u);
        vec3 V = P - L;
        const float dist = length(V);
        if (dist < 1e-4)
            continue;
        // sho patch 0107: only right by the torch (was 2.5). The game also writes the frame buffer's alpha where its
        // own torch spot falls, so within 2.5 the middle of the beam counted as "the one holding the torch" and was
        // left unlit: a dark disc inside the lit ring
        if (character && dist < 1.0)
            continue;
        V /= dist;
        const float cosA = dot(V, D);
        float lit;
        vec3 gobo = vec3(1.0);
        if (psp)
        {
            // sho patch 0160: the PSP version's light (CSpotLight's pass, 0x42B74 in its BOOT.BIN). It draws the
            // lit world again, adding (blend ONE + ONE, "fragment 2x" on): 2 x the torch texture projected from a
            // point behind the lens x the vertex lighting of two white diffuse point lights -- one at the torch,
            // one 1.5 m behind it -- each fading as 1 / (1 + 0.05 d^2), the sum capped at 1. Here per pixel.
            const float back = max(pf(b + 10u), 0.0), tanH = pf(b + 11u);
            const vec3 Q = P - (L - D * back);
            const float qz = dot(Q, D);
            if (qz <= 1e-3 || !(tanH > 0.05))
                continue;
            const float r = length(Q - D * qz) / (qz * tanH); // 1 = the texture's edge
            if (r >= 1.0)
                continue;
            // TorchLight's colours by distance from the middle (measured from the texture, 1/8 steps)
            const vec3 kGobo[9] = vec3[9](vec3(0.743, 0.742, 0.738), vec3(0.719, 0.718, 0.713), vec3(0.759, 0.750, 0.728),
                                          vec3(0.651, 0.636, 0.599), vec3(0.481, 0.452, 0.389), vec3(0.318, 0.298, 0.218),
                                          vec3(0.293, 0.287, 0.198), vec3(0.070, 0.073, 0.038), vec3(0.0));
            const float fi = r * 8.0;
            const int i0 = min(int(fi), 7);
            gobo = mix(kGobo[i0], kGobo[i0 + 1], fi - float(i0));
            float vl = 0.0;
            for (int k = 0; k < 2; ++k)
            {
                const vec3 LP = k == 0 ? L : L - D * 1.5;
                const vec3 toL = LP - P;
                const float dl = length(toL);
                if (dl < 1e-4)
                    continue;
                vl += max(dot(N, toL / dl), 0.0) / (1.0 + 0.05 * dl * dl);
            }
            lit = min(vl * pf(26u), 1.0);
            if (max(gobo.r, max(gobo.g, gobo.b)) * lit < 0.002)
                continue;
        }
        else
        {
        if (cosA <= cosOuter)
            continue;
        const float cosInner = mix(cosOuter, 1.0, 0.55);
        float cone = clamp((cosA - cosOuter) / (cosInner - cosOuter), 0.0, 1.0);
        cone = cone * cone * (3.0 - 2.0 * cone);
        const float ndl = clamp(-dot(N, V), 0.0, 1.0);
        const float atten = 1.0 / (1.0 + 0.15 * dist * dist);
        lit = cone * atten * (0.4 + 0.6 * ndl);
        if (lit < 0.003)
            continue;
        }
        // shadow: step from the surface towards the light; something in the depth buffer in front of the ray
        // (but not far in front: that's just a nearer surface beside it) blocks the light
        float shade = 1.0;
        const vec3 seg = L - P;
        const int steps = 16; // sho patch 0107: was 28 (the beam's shadows look the same; the GPU work is half)
        for (int s = 1; s < steps; ++s)
        {
            const float tt = pow(float(s) / float(steps), 1.5) * 0.93;
            const vec3 q = P + seg * tt;
            if (distance(q, L) < 0.45)
                break; // the last stretch is inside the hand/arm holding the torch
            const vec3 sp = toScreen(q);
            if (sp.z < 0.2 || sp.x < 0.0 || sp.y < 0.0 || sp.x >= float(W) || sp.y >= float(H))
                continue;
            const int ix = int(sp.x), iy = int(sp.y);
            const float sw = viewW(ix, iy);
            if (sw <= 0.0)
                continue;
            const float bias = 0.03 + 0.012 * sp.z;
            if (sw < sp.z - bias && sw > sp.z - 0.6)
            {
                // the one holding the torch is behind it (or beside it): his body in the way on screen is in
                // front of the ray only as seen from the camera, it doesn't block the light
                if (((colAt(uint(ix), uint(iy)) >> 24u) & 0xFFu) >= 0x40u &&
                    distance(worldAt(float(ix) + 0.5, float(iy) + 0.5, sw), L) < 1.6)
                    continue;
                shade = 0.0;
                break;
            }
        }
        if (psp)
            pspAdd += 2.0 * gobo * (lit * shade); // sho patch 0160
        else
            light += col * (lit * shade);
    }
    vec3 rgb = vec3(float(c & 0xFFu), float((c >> 8u) & 0xFFu), float((c >> 16u) & 0xFFu));
    if (psp)
    {
        if (max(pspAdd.r, max(pspAdd.g, pspAdd.b)) <= 0.0)
            return;
        rgb += 255.0 * strength * pspAdd; // added on, as the PSP's blend does
    }
    else
    {
    if (max(light.r, max(light.g, light.b)) <= 0.0)
        return;
    const vec3 warm = vec3(1.0, 0.96, 0.88);
    rgb = rgb * (vec3(1.0) + 2.4 * strength * light * warm) + 12.0 * strength * light * warm;
    }
    rgb = clamp(rgb, vec3(0.0), vec3(255.0));
    const uint outc = uint(rgb.r) | (uint(rgb.g) << 8u) | (uint(rgb.b) << 16u) | (c & 0xFF000000u);
    colPut(uint(x), uint(y), outc);
}
)GLSL";

// ---- sho patch 0070: a hi-res slot filled from GS memory (colour: bilinear; depth: nearest)
// prm: 0 HW, 1 HH, 2 Sx, 3 Sy, 4 slot offset, 5 block, 6 fbw, 7 psm, 8 depth, 9 PS2 width, 10 PS2 height
static const char *kGsGlslHiUp = R"GLSL(
layout(local_size_x = 16, local_size_y = 16) in;
layout(std430, binding = 8) buffer HiB { uint hi[]; };
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
void main()
{
    const uint X = gl_GlobalInvocationID.x, Y = gl_GlobalInvocationID.y;
    const uint HW = prm[0], HH = prm[1];
    if (X >= HW || Y >= HH)
        return;
    const float Sx = uintBitsToFloat(prm[2]), Sy = uintBitsToFloat(prm[3]);
    const uint bp = prm[5], bw = prm[6], psm = prm[7];
    const int maxX = int(prm[9]) - 1, maxY = int(prm[10]) - 1;
    uint v;
    if (prm[8] != 0u)
    {
        const int lx = clamp(int(floor((float(X) + 0.5) / Sx)), 0, maxX), ly = clamp(int(floor((float(Y) + 0.5) / Sy)), 0, maxY);
        v = readPsm(psm, bp, bw, uint(lx), uint(ly));
    }
    else
    {
        const uint rpsm = psm == 0x01u ? 0x00u : psm; // the whole word (alpha bits kept)
        const float su = (float(X) + 0.5) / Sx - 0.5, sv = (float(Y) + 0.5) / Sy - 0.5;
        const int u0 = int(floor(su)), v0 = int(floor(sv));
        const float fx = su - float(u0), fy = sv - float(v0);
        const uint xa = uint(clamp(u0, 0, maxX)), xb = uint(clamp(u0 + 1, 0, maxX));
        const uint ya = uint(clamp(v0, 0, maxY)), yb = uint(clamp(v0 + 1, 0, maxY));
        const vec4 c00 = unpackUnorm4x8(readPsm(rpsm, bp, bw, xa, ya)), c10 = unpackUnorm4x8(readPsm(rpsm, bp, bw, xb, ya));
        const vec4 c01 = unpackUnorm4x8(readPsm(rpsm, bp, bw, xa, yb)), c11 = unpackUnorm4x8(readPsm(rpsm, bp, bw, xb, yb));
        v = packUnorm4x8(mix(mix(c00, c10, fx), mix(c01, c11, fx), fy));
    }
    hi[prm[4] + Y * HW + X] = v;
}
)GLSL";

// ---- sho patch 0070: a hi-res slot to the texture the window shows (alpha opaque)
// prm: 0 output width, 1 output rows, 2 slot offset; sho patch 0173: 3 slot width, 4 slot height (rows: 5).
// The output is the slot scaled to the shown size: by area where it's smaller (each output pixel the average of
// the slot pixels under it, by how much of each it covers), bilinear where it's bigger; the same size: copied.
static const char *kGsGlslHiPresent = R"GLSL(
layout(local_size_x = 16, local_size_y = 16) in;
layout(std430, binding = 8) readonly buffer HiB { uint hi[]; };
layout(std430, binding = 7) readonly buffer ParamB { uint prm[]; };
layout(rgba8, binding = 0) writeonly uniform image2D outImage;
// the slot pixels output pixel o takes along one axis (out pixels over src pixels), up to 4, with their weights
int taps(uint o, uint outN, uint srcN, out int idx[4], out float wt[4])
{
    const float s = float(srcN) / float(outN);
    const int last = int(srcN) - 1;
    for (int k = 0; k < 4; ++k) { idx[k] = 0; wt[k] = 0.0; }
    if (s >= 1.0)
    {
        const float a = float(o) * s, b = min(float(o + 1u) * s, float(srcN));
        int i = int(floor(a)), n = 0;
        for (; n < 4 && float(i) < b; ++i, ++n)
        {
            idx[n] = clamp(i, 0, last);
            wt[n] = (min(b, float(i + 1)) - max(a, float(i))) / s;
        }
        return n;
    }
    const float c = (float(o) + 0.5) * s - 0.5;
    const int i0 = int(floor(c));
    const float f = c - float(i0);
    idx[0] = clamp(i0, 0, last); wt[0] = 1.0 - f;
    idx[1] = clamp(i0 + 1, 0, last); wt[1] = f;
    return 2;
}
void main()
{
    const uint X = gl_GlobalInvocationID.x, Y = gl_GlobalInvocationID.y;
    if (X >= prm[0] || Y >= prm[1])
        return;
    const uint SW = prm[3], SH = prm[4];
    if (SW == prm[0] && prm[5] == prm[1])
    {
        const vec4 c = unpackUnorm4x8(hi[prm[2] + Y * SW + X]);
        imageStore(outImage, ivec2(int(X), int(Y)), vec4(c.rgb, 1.0));
        return;
    }
    int ix[4], iy[4];
    float wx[4], wy[4];
    const int nx = taps(X, prm[0], SW, ix, wx), ny = taps(Y, prm[1], prm[5], iy, wy);
    vec3 acc = vec3(0.0);
    float sum = 0.0;
    for (int j = 0; j < ny; ++j)
        for (int i = 0; i < nx; ++i)
        {
            const float w = wx[i] * wy[j];
            acc += unpackUnorm4x8(hi[prm[2] + uint(iy[j]) * SW + uint(ix[i])]).rgb * w;
            sum += w;
        }
    imageStore(outImage, ivec2(int(X), int(Y)), vec4(acc / max(sum, 1e-6), 1.0));
}
)GLSL";
