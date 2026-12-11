// 0x2689D8 BeginEnvMapMaterialPacket(mat): the two-texture setup of 0x267D60 BeginTwoTextureMaterialPacket
// without the 0x267078 parts and the fog range: base = *(mat+0x2C)+8 gives t1 = base+0 and the effect e =
// *(base + 0x6B3888's offset) gives t2 = e+0, e+0x28 (register 0x43), e+0x30 (FOGCOL_2: 0x6B34E8 when it is
// exactly 0x1000000) and e+0x38 (| 0x6B34D0 & 0x70000: register 0x48). The textures are set up as 0x267D60
// (TEX0_1 frame+0 / +4 out, TEX0_2 +8 / +0xC out, TEX1_2 +0x10).
// - after 0x22EF58(0, 0x24): the tag {0x1000001E, 0}, UNPACK {0, 0x6C0703BC01000101}, the 0x412 blend quad, then
//   A+D: (TEX0_1, FOGCOL 0x6B34E8), (TEX0_2, FOGCOL_2), DIRECT {0, 0x50000006 << 32}, A+D (0x43, CLAMP_2, 0x48,
//   TEX1_2, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet with the texture word and buffer quads.
// - after 0x22EF58(0, 3): {0x10000002, 0x50000002 << 32} and A+D FOGCOL 0x6B34E8. Returns 1.
// 0xC0-byte frame: TEX0_1 +0, TEX0_2 +8, TEX1_2 +0x10, ra +0x20, fp, s7..s0 +0x30..+0xB0.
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

PS2X_DECOMP(0x2689D8, BeginEnvMapMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 21, 16, 17, 18, 20, 22, 23, 30};
    const uint32_t savedAt[9] = {0x80u, 0x60u, 0xB0u, 0xA0u, 0x90u, 0x70u, 0x50u, 0x40u, 0x30u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    setReg(ctx, 19, mat);

    // The effect and its two textures.
    const uint32_t off = g.ld32(0x6B3888u);
    const uint64_t test0 = g.ld64(0x6B34D0u) & 0x70000u;
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint64_t fog = g.ld64(0x6B34E8u);
    const uint64_t reg4F = g.ld64(0x6B34C0u);
    const uint32_t t1 = g.ld32(base);
    const uint32_t e = g.ld32(base + off);
    uint64_t fogcol2 = g.ld64(e + 0x30u);
    const uint32_t t2 = g.ld32(e);
    const uint64_t reg43 = g.ld64(e + 0x28u);
    const uint64_t reg48 = test0 | g.ld64(e + 0x38u);
    // a1-t0 as the game leaves them for the first call
    setReg(ctx, 5, 0x70000);
    setReg64(ctx, 6, fogcol2 ^ 0x1000000u);
    setReg(ctx, 7, off);
    setReg64(ctx, 8, fog);
    if (fogcol2 == 0x1000000u)
        fogcol2 = fog;
    g.st64(sp + 0x10u, 0);
    g.st64(sp, 0);
    g.st64(sp + 8u, 0);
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
        setReg(ctx, 5, sp + 4u);
        setReg(ctx, 6, sp);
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
        setReg(ctx, 5, sp + 0xCu);
        setReg(ctx, 6, sp + 8u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x10u);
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
    setReg(ctx, 5, 0x24);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000001Eu, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C0703BC01000101ull);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp), 6);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp + 8u), 7);
    pushQuad(g, fogcol2, 0x3D);
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, reg48, 0x48);
    pushQuad(g, g.ld64(sp + 0x10u), 0x15);
    pushQuad(g, reg4F, 0x4F);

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

    // Back to one texture's registers.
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
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
