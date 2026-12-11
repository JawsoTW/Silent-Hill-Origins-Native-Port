// 0x267D60 BeginTwoTextureMaterialPacket(mat): as 0x260770 BeginTexturedMaterialPacket, for a material with a
// two-texture effect e = *(*(mat+0x2C)+8 + 0x6B3888's offset): e+0 / e+0x40 two sources for 0x267078 (into frame
// +0 and +0x40), e+4 the first texture link t1 (else the first word of *(mat+0x2C)+8), e+0x44 the second t2,
// e+0x48 a word, e+0x68 / +0x70 / +0x78 three GS register values and e+0xC * e+0x10 a float k.
// - when the far plane (*0x730FC8 + 0x84) changed: gp-0x78F4 = it, gp-0x78F8 = 1 / (far - near (+0x80)).
// - gp-0x6F3C = 0. t1: 0x246A20(raster); 0x6B4134 = 1 unless its +0x23 low nibble is 6. t2: 0x246A20, then
//   0x246AF8(raster2, 1). t1: 0x246AF8(raster, 0). t2 again (and t1) when the raster's word at gp-0x6F04 + 0x58
//   is 0: 0x246AF8(raster2, 1) / (raster, 0).
// - t1: 0x6B3510 |= 0x10 (from gp-0x7B60, or 0x6B3510 after that call), 0x6B4138 = raster, 0x247788(raster,
//   frame+0x84, frame+0x80), 0x2477B0(raster, 0x6B34F8, t1+0x50); 0x6B34F0 = 1 when t1+0x50 bits 8-11 are 3,
//   gp-0x7B80 = 0x6B34F0 | 4 when bits 12-15 are too. Without: 0x6B4138 = 0, 0x6B3510 loses 0x10.
//   gp-0x7BA0 = (0x6B34D0, or gp-0x7BA0 when t1's bits 12-15 are not 3) | 1.
// - t2: 0x247788(raster2, frame+0x8C, frame+0x88), 0x2477B0(raster2, frame+0x90, t2+0x50); its clamp c = 1 when
//   bits 8-11 are 3, | 4 when bits 12-15 are. Both rasters' +0x14 under 9: 0x6B4138 = -1.
// - after 0x22EF58(0, 0x33): the tag {0x1000002B, 0} and 0x2B quads: UNPACK {0, 0x6C1403BC01000101}, {k, the
//   near / far pair}, then A+D: (ALPHA_1 0x8000000002, TEST_1 0x6B34D0 & 0x70000, FOGCOL 0x6B34E8, TEX0_1 frame
//   +0x80), (ALPHA_1 0x8000000048, TEST_1), the 3 quads at frame+0, (FOGCOL e+0x70, TEX0_2 frame+0x88), the
//   0x412 quad (mat+0x29 | 0x258 | (mat+0x28 & 1) << 5) << 15 | 0x30004000 in the high word), frame+0x40 /
//   +0x50, {frame+0x60, frame+0x68 | e+0x48 << 32}, the 0x5FC5F0 quad, DIRECT {0, 0x50000006 << 32}, then A+D
//   (0x43 e+0x68, CLAMP_2 c, 0x48 e+0x78 | 0x6B34D0 & 0x70000 (frame+0x98), TEX1_2 frame+0x90, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 5): {0x10000004, 0x50000004 << 32}, then A+D: ALPHA_1 0x6B3500, TEST_1 0x6B34D0, FOGCOL
//   0x6B34E8. Returns 1.
// 0x150-byte frame: the 0x267078 outputs +0 and +0x40, TEX0_1 +0x80 / +0x84 out, TEX0_2 +0x88 / +0x8C out, TEX1_2
// +0x90, the 0x48 value +0x98, 0x4F +0xA0, ra +0xB0, fp, s7..s0 +0xC0..+0x140.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"

namespace
{
const uint32_t kPacketPtr = 0x6B412Cu;

void pushQuad(const ps2x_decomp::Guest &g, uint64_t lo, uint64_t hi)
{
    const uint32_t at = g.ld32(kPacketPtr);
    g.st64(at, lo);
    g.st64(at + 8u, hi);
    g.st32(kPacketPtr, at + 0x10u);
}
void pushCopy(const ps2x_decomp::Guest &g, uint32_t from)
{
    const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
    pushQuad(g, lo, hi);
}
uint64_t pair(float x, float y)
{
    return static_cast<uint64_t>(std::bit_cast<uint32_t>(x)) |
           static_cast<uint64_t>(std::bit_cast<uint32_t>(y)) << 32;
}
}

PS2X_DECOMP(0x267D60, BeginTwoTextureMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x150);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 21, 16, 17, 18, 20, 22, 23, 30};
    const uint32_t savedAt[9] = {0x110u, 0xF0u, 0x140u, 0x130u, 0x120u, 0x100u, 0xE0u, 0xD0u, 0xC0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0xB0u, reg64(ctx, 31));
    setReg(ctx, 19, mat);

    // The effect and its two textures.
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint32_t e = g.ld32(base + g.ld32(0x6B3888u));
    const float k = mul_s(g.ldf(e + 0xCu), g.ldf(e + 0x10u));
    uint32_t t1 = g.ld32(e + 4u);
    if (t1 == 0)
        t1 = g.ld32(base);
    const uint32_t t2 = g.ld32(e + 0x44u);
    const uint32_t word48 = g.ld32(e + 0x48u);
    const uint64_t reg43 = g.ld64(e + 0x68u), fogcol2 = g.ld64(e + 0x70u);
    g.st64(sp + 0x98u, (g.ld64(0x6B34D0u) & 0x70000u) | g.ld64(e + 0x78u));
    g.st64(sp + 0x90u, 0);
    g.st64(sp + 0xA0u, g.ld64(0x6B34C0u));
    setReg(ctx, 4, g.ld32(e));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, mat);
    setReg(ctx, 7, e);
    call(rdram, ctx, runtime, 0x267078u);
    setReg(ctx, 4, g.ld32(e + 0x40u));
    setReg(ctx, 5, sp + 0x40u);
    setReg(ctx, 6, mat);
    call(rdram, ctx, runtime, 0x267078u);

    const uint32_t cam = g.ld32(0x730FC8u);
    const float far = g.ldf(cam + 0x84u);
    if (!eq_s(far, g.ldf(gp - 0x78F4u)))
    {
        g.stf(gp - 0x78F4u, far);
        g.stf(gp - 0x78F8u, div_s(1.0f, sub_s(far, g.ldf(cam + 0x80u))));
    }
    g.st64(sp + 0x80u, 0);
    g.st64(sp + 0x88u, 0);
    g.st32(gp - 0x6F3Cu, 0);
    const auto setTexture = [&](uint32_t raster, uint32_t which) {
        setReg(ctx, 4, raster);
        setReg(ctx, 5, which);
        call(rdram, ctx, runtime, 0x246AF8u);
    };
    if (t1 != 0)
    {
        setReg(ctx, 4, g.ld32(t1));
        call(rdram, ctx, runtime, 0x246A20u);
        if ((g.ld8(g.ld32(t1) + 0x23u) & 0xFu) != 6u)
            g.st32(0x6B4134u, 1);
    }
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        call(rdram, ctx, runtime, 0x246A20u);
        setTexture(g.ld32(t2), 1);
    }
    if (t1 != 0)
        setTexture(g.ld32(t1), 0);
    if (t2 != 0)
    {
        const uint32_t raster = g.ld32(t2);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
            setTexture(raster, 1);
    }
    bool testFromGp = false;
    if (t1 != 0)
    {
        const uint32_t raster = g.ld32(t1);
        uint64_t state = g.ld64(gp - 0x7B60u);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
        {
            setTexture(raster, 0);
            state = g.ld64(0x6B3510u);
        }
        g.st64(0x6B3510u, state | 0x10u);
        g.st32(0x6B4138u, g.ld32(t1));
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, sp + 0x84u);
        setReg(ctx, 6, sp + 0x80u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, 0x6B34F8u);
        setReg(ctx, 6, g.ld8(t1 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        g.st64(0x6B34F0u, 0);
        if (((g.ld32(t1 + 0x50u) & 0xF00u) >> 8) == 3u)
            g.st64(0x6B34F0u, 1);
        if (((g.ld32(t1 + 0x50u) & 0xF000u) >> 12) == 3u)
            g.st64(gp - 0x7B80u, g.ld64(0x6B34F0u) | 4u);
        else
            testFromGp = true;
    }
    else
    {
        g.st32(0x6B4138u, 0);
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x10ull);
    }
    const uint64_t test = testFromGp ? g.ld64(gp - 0x7BA0u) : g.ld64(0x6B34D0u);
    g.st64(gp - 0x7BA0u, test | 1u);
    uint64_t clamp2 = 0;
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x8Cu);
        setReg(ctx, 6, sp + 0x88u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x90u);
        setReg(ctx, 6, g.ld8(t2 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        const uint32_t w = g.ld32(t2 + 0x50u);
        clamp2 = ((w & 0xF00u) >> 8) == 3u ? 1u : 0u;
        if (((w & 0xF000u) >> 12) == 3u)
            clamp2 |= 4u;
    }
    if (t1 != 0 && static_cast<int32_t>(g.ld32(g.ld32(t1) + 0x14u)) < 9 && t2 != 0 &&
        static_cast<int32_t>(g.ld32(g.ld32(t2) + 0x14u)) < 9)
        g.st32(0x6B4138u, 0xFFFFFFFFu);

    // The two-texture registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x33);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000002Bu, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C1403BC01000101ull);
    pushQuad(g, std::bit_cast<uint32_t>(k), static_cast<uint64_t>(g.ld32(gp - 0x78F4u)) << 32 | g.ld32(gp - 0x78F8u));
    pushQuad(g, 0x1000000000008004ull, 0xE);
    pushQuad(g, 0x8000000002ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, g.ld64(sp + 0x80u), 6);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, 0x8000000048ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushCopy(g, sp);
    pushCopy(g, sp + 0x10u);
    pushCopy(g, sp + 0x20u);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, fogcol2, 0x3D);
    pushQuad(g, g.ld64(sp + 0x88u), 7);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushCopy(g, sp + 0x40u);
    pushCopy(g, sp + 0x50u);
    pushQuad(g, g.ld64(sp + 0x60u), static_cast<uint64_t>(word48) << 32 | g.ld32(sp + 0x68u));
    pushCopy(g, 0x5FC5F0u);
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, g.ld64(sp + 0x98u), 0x48);
    pushQuad(g, g.ld64(sp + 0x90u), 0x15);
    pushQuad(g, g.ld64(sp + 0xA0u), 0x4F);

    // The material packet, as 0x260770.
    pushQuad(g, 0, 0x6c0103fa01000404ull);
    const uint32_t notOpaque = g.ld8(mat + 0x47u) != 0xFFu;
    g.st32(gp - 0x6F34u, notOpaque);
    uint64_t state = g.ld64(0x6B3510u);
    if ((notOpaque | g.ld32(0x6B4134u)) != 0)
        state |= 0x40u;
    else
        state &= ~0x40ull;
    g.st64(0x6B3510u, state);

    const uint64_t bits = (g.ld32(0x6B3510u) | g.ld8(mat + 0x29u)) & 0x7FFu;
    const uint64_t lo = (g.ld64(0x5C0F90u) & 0xfc007fffffffffffull) | bits << 47;
    const uint64_t hi = g.ld64(0x5C0F98u);
    g.st64(0x5C0F90u, lo);
    g.st64(0x5C0F98u, hi);
    pushQuad(g, lo, hi);

    pushQuad(g, 0, 0x6c0103fb01000404ull);
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
    pushQuad(g, pair(red, green), pair(blue, alpha));

    pushQuad(g, 0, 0x6c0103fc01000404ull);
    const uint32_t v = g.ld32(mat + 0x3Cu);
    const float scale = fbits(0x437F0001u);
    const float vz = g.ldf(v + 8u), vx = g.ldf(v), vy = g.ldf(v + 4u);
    const float w = g.ldf(mat + 0x1Cu);
    const float y = mul_s(vy, scale);
    const float z = mul_s(vz, scale);
    const float x = mul_s(vx, scale);
    pushQuad(g, pair(x, y), pair(z, w));

    uint32_t mode = g.ld8(mat + 0x28u) & 7u;
    pushQuad(g, 0, 0x6c0303fd01000404ull);
    const bool useAlt = (g.ld32(0x6B3560u) != 0 && !(mode & 4u)) || (g.ld32(0x6B3564u) != 0 && (mode & 4u));
    if (useAlt)
    {
        mode |= 8u;
        pushCopy(g, 0x5C1030u);
        pushCopy(g, 0x5C1040u);
    }
    else
    {
        pushCopy(g, 0x5C1010u);
        pushCopy(g, 0x5C1020u);
    }
    g.st32(gp - 0x7B18u, 0);
    if (g.ld32(0x6B4140u) == 3)
        g.st32(0x6B3558u, 0x20);
    const uint64_t blend = static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u);
    pushQuad(g, mode, blend);

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

    const uint32_t buf = g.ld32(g.ld32(mat + 0x30u));
    const uint32_t counts = buf + 0x18u;
    const uint32_t size = g.ld32(g.ld32(mat + 4u) + 0x14u) | 0x2000000u;
    pushQuad(g, static_cast<uint64_t>(g.ld32(counts + 8u)) << 32 | 0x50000000u,
             static_cast<uint64_t>(size) << 32 | 0x3000000u);
    ctx->cop0_status &= ~0x10000u; // di
    g.st32(buf + 0x18u, g.ld32(buf + 0x18u) + 1u);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t users = g.ld32(counts + 4u) + 1u;
    g.st32(counts + 4u, users);
    // a1-t3 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    setReg(ctx, 10, 0xE);
    setReg(ctx, 11, 0);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }

    // Back to one texture's registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 5);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000004u, 0x5000000400000000ull);
    pushQuad(g, 0x1000000000008003ull, 0xE);
    pushQuad(g, g.ld64(0x6B3500u), 0x42);
    pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);

    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0xB0u));
    retVoid(ctx);
}
