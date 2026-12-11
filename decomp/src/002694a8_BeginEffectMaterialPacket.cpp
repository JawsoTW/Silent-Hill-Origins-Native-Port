// 0x2694A8 BeginEffectMaterialPacket(mat): as 0x267D60 BeginTwoTextureMaterialPacket, for a material with an
// effect e = *(*(mat+0x2C)+8 + 0x6B3888's offset) that gives the texture-1 link t1 (the first word of
// *(mat+0x2C)+8), a second link t2 (e+0x40), two 0x40-byte blocks e+0 / e+4 (a missing one is a block in the
// frame +0: 1.0 at +0, +0x14, +0x28, 0 at the rest, +0xC |= 0x20003) and three GS values e+0x68 / +0x70 (FOGCOL;
// 0x1000000 means 0x6B34E8) / +0x78 (| 0x6B34D0 & 0x70000).
// - gp-0x6F3C = 0. t1: 0x246A20(raster); 0x6B4134 = 1 unless its +0x23 low nibble is 6. t2: 0x246A20, then
//   0x246AF8(raster2, 1). t1: 0x246AF8(raster, 0). t2 again (and t1) when the raster's word at gp-0x6F04 + 0x58
//   is 0: 0x246AF8(raster2, 1) / (raster, 0).
// - t1: 0x6B3510 |= 0x10 (from gp-0x7B60, or 0x6B3510 after that call), 0x6B4138 = raster, 0x247788(raster,
//   frame+0x44, frame+0x40), 0x2477B0(raster, 0x6B34F8, t1+0x50); 0x6B34F0 = 1 when t1+0x50 bits 8-11 are 3,
//   gp-0x7B80 = 0x6B34F0 | 4 when bits 12-15 are too. Without: 0x6B4138 = 0, 0x6B3510 loses 0x10.
//   gp-0x7BA0 = (0x6B34D0, or gp-0x7BA0 when t1's bits 12-15 are not 3) | 1.
// - t2: 0x247788(raster2, frame+0x4C, frame+0x48), 0x2477B0(raster2, frame+0x50, t2+0x50); its clamp c = 1 when
//   bits 8-11 are 3, | 4 when bits 12-15 are. Both rasters' +0x14 under 9: 0x6B4138 = -1.
// - after 0x22EF58(0, 0x27): the tag {0x10000021, 0} and 0x21 quads: UNPACK {0, 0x6C0A03BC01000101}, the blend
//   quad (as 0x267D60), A+D (TEX0_1 frame+0x40, FOGCOL 0x6B34E8), A+D (TEX0_2 frame+0x48, FOGCOL e+0x70), rows
//   0 / 1 / 3 of the two blocks side by side, DIRECT {0, 0x50000006 << 32}, A+D (0x43 e+0x68, CLAMP_2 c, 0x48
//   frame+0x58, TEX1_2 frame+0x50, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 3): {0x10000002, 0x50000002 << 32}, then A+D FOGCOL 0x6B34E8. Returns 1.
// 0x110-byte frame: the block +0, TEX0_1 +0x40 / +0x44 out, TEX0_2 +0x48 / +0x4C out, TEX1_2 +0x50, the 0x48 value
// +0x58, 0x4F +0x60, ra +0x70, fp, s7..s0 +0x80..+0x100.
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

PS2X_DECOMP(0x2694A8, BeginEffectMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 22, 16, 17, 18, 20, 21, 23, 30};
    const uint32_t savedAt[9] = {0xD0u, 0xA0u, 0x100u, 0xF0u, 0xE0u, 0xC0u, 0xB0u, 0x90u, 0x80u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x70u, reg64(ctx, 31));

    // The effect.
    const uint32_t offset = g.ld32(0x6B3888u);
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint32_t t1 = g.ld32(base);
    const uint32_t e = g.ld32(base + offset);
    g.st64(sp + 0x60u, g.ld64(0x6B34C0u));
    const uint64_t reg43 = g.ld64(e + 0x68u);
    uint64_t fogcol2 = g.ld64(e + 0x70u);
    const uint32_t t2 = g.ld32(e + 0x40u);
    const uint64_t changed = fogcol2 ^ 0x1000000u;
    if (changed == 0)
        fogcol2 = g.ld64(0x6B34E8u);
    g.st64(sp + 0x50u, 0);
    g.st64(sp + 0x58u, (g.ld64(0x6B34D0u) & 0x70000u) | g.ld64(e + 0x78u));
    // a1-t0 as the game leaves them for the first callee
    setReg(ctx, 5, 0x70000u);
    setReg64(ctx, 6, changed);
    setReg(ctx, 7, offset);
    setReg64(ctx, 8, g.ld64(0x6B34E8u));
    uint32_t block1 = g.ld32(e), block2 = g.ld32(e + 4u);
    if (block1 == 0 || block2 == 0)
    {
        if (block1 == 0)
            block1 = sp;
        if (block2 == 0)
            block2 = sp;
        g.stf(sp, 1.0f);
        g.stf(sp + 0x30u, 0.0f);
        g.st32(sp + 0xCu, g.ld32(sp + 0xCu) | 0x20003u);
        g.stf(sp + 0x28u, 1.0f);
        g.stf(sp + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(sp + o, 0.0f);
    }
    g.st64(sp + 0x40u, 0);
    g.st64(sp + 0x48u, 0);
    g.st32(gp - 0x6F3Cu, 0);

    // The two textures.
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
        setReg(ctx, 5, sp + 0x44u);
        setReg(ctx, 6, sp + 0x40u);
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
        setReg(ctx, 5, sp + 0x4Cu);
        setReg(ctx, 6, sp + 0x48u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x50u);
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

    // The effect's registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x27);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000021u, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C0A03BC01000101ull);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp + 0x40u), 6);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp + 0x48u), 7);
    pushQuad(g, fogcol2, 0x3D);
    for (uint32_t row : {0u, 0x10u, 0x30u})
        pushQuad(g, g.ld64(block1 + row), g.ld64(block2 + row));
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, g.ld64(sp + 0x58u), 0x48);
    pushQuad(g, g.ld64(sp + 0x50u), 0x15);
    pushQuad(g, g.ld64(sp + 0x60u), 0x4F);
    pushQuad(g, 0, 0x6c0103fa01000404ull);

    // The material packet, as 0x260770 from its first GIF tag on.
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
    ctx->f[0] = w;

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
    // a1-t1 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }


    // Back to one texture's fog colour.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 3);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000002u, 0x5000000200000000ull);
    pushQuad(g, 0x1000000000008001ull, 0xE);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);

    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x70u));
    retVoid(ctx);
}
