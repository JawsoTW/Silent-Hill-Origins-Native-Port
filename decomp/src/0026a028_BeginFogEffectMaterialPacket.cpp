// 0x26A028 BeginFogEffectMaterialPacket(mat): the 0x267D60 family with one texture. The effect e = *(*(mat+0x2C)+8
// + 0x6B3888's offset): e+0 a source for 0x267078 (into the frame +0), e+4 the texture link t (else the first word
// of *(mat+0x2C)+8; it is stored at mat+0x40) and e+0xC * e+0x10 a float k.
// - 0x267078(e+0, frame, mat). When the far plane (*0x730FC8 + 0x84) changed: gp-0x78BC = it, gp-0x78C0 =
//   1 / (far - near (+0x80)).
// - t: 0x246A20(*t). Then the texture state as 0x260770 BeginTexturedMaterialPacket does it for its link
//   (gp-0x6F3C, 0x6B4134, 0x6B4138 / gp-0x7B60 / 0x246AF8, the filter 0x6B34F8, clamp 0x6B34F0, test 0x6B34D0).
// - after 0x22EF58(0, 0x21): the tag {0x1000001A, 0} and quads: UNPACK {0, 0x6C0A03BC01000101}, {k, far << 32 |
//   1 / (far - near)}, A+D (ALPHA_1 0x8000000002, TEST_1 0x6B34D0 & 0x70000), A+D (ALPHA_1 0x8000000048,
//   TEST_1), the 3 quads at frame+0.
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 4): {0x10000003, 0x50000003 << 32}, then A+D: ALPHA_1 0x6B3500, TEST_1 0x6B34D0. Returns 1.
// 0x90-byte frame: the 0x267078 output +0, ra +0x40, s3..s0 +0x50..+0x80.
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

PS2X_DECOMP(0x26A028, BeginFogEffectMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    const int savedRegs[4] = {18, 19, 16, 17};
    const uint32_t savedAt[4] = {0x60u, 0x50u, 0x80u, 0x70u};
    for (int i = 0; i < 4; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));

    // The effect.
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint32_t e = g.ld32(base + g.ld32(0x6B3888u));
    const float k = mul_s(g.ldf(e + 0xCu), g.ldf(e + 0x10u));
    uint32_t link = g.ld32(e + 4u);
    setReg(ctx, 4, g.ld32(e));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, mat);
    call(rdram, ctx, runtime, 0x267078u);
    const uint32_t cam = g.ld32(0x730FC8u);
    const float far = g.ldf(cam + 0x84u);
    if (!eq_s(far, g.ldf(gp - 0x78BCu)))
    {
        g.stf(gp - 0x78BCu, far);
        g.stf(gp - 0x78C0u, div_s(1.0f, sub_s(far, g.ldf(cam + 0x80u))));
    }
    if (link == 0)
        link = g.ld32(base);
    if (link != 0)
    {
        setReg(ctx, 4, g.ld32(link));
        call(rdram, ctx, runtime, 0x246A20u);
    }
    g.st32(mat + 0x40u, link);

    // The texture and its sampling state, as 0x260770.
    const uint32_t raster = link != 0 ? g.ld32(link) : 0u;
    g.st32(gp - 0x6F3Cu, 0);
    if (raster != 0)
    {
        const uint32_t kind = g.ld8(raster + 0x23u) & 0xFu;
        g.st32(0x6B4134u, (kind == 1u) | (kind == 5u));
    }
    bool useLinkFlag = false;
    if (raster != g.ld32(0x6B4138u))
    {
        if (raster != 0)
        {
            g.st64(gp - 0x7B60u, g.ld64(gp - 0x7B60u) | 0x10u);
            setReg(ctx, 4, raster);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x246AF8u);
            g.st32(gp - 0x6F38u, raster);
        }
        else
        {
            g.st64(0x6B3510u, g.ld64(gp - 0x7B60u) & ~0x10ull);
            g.st32(0x6B4138u, raster);
        }
        if (link == 0)
            useLinkFlag = true;
        else
        {
            uint64_t filter = g.ld64(gp - 0x7B78u) & ~0x1E0ull;
            switch (g.ld8(link + 0x50u))
            {
            case 6: filter |= 0x160u; break;
            case 5: filter |= 0xC0u; break;
            case 4: filter |= 0x120u; break;
            case 3: filter |= 0x80u; break;
            case 2: filter |= 0x60u; break;
            default: break;
            }
            g.st64(0x6B34F8u, filter);
            g.st64(0x6B34F0u, 0);
            if (((g.ld32(link + 0x50u) & 0xF00u) >> 8) == 3u)
                g.st64(0x6B34F0u, 1);
            if (((g.ld32(link + 0x50u) & 0xF000u) >> 12) == 3u)
            {
                g.st64(0x6B34F0u, g.ld64(0x6B34F0u) | 4u);
                useLinkFlag = true;
            }
        }
    }
    const uint32_t alphaTest = useLinkFlag ? g.ld32(0x6B4134u) : g.ld32(gp - 0x6F3Cu);
    uint64_t test = g.ld64(gp - 0x7BA0u);
    if (alphaTest != 0)
        test |= 1u;
    else
        test &= ~1ull;
    g.st64(0x6B34D0u, test);

    // The fog registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x21);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000001Au, 0);
    pushQuad(g, 0, 0x6C0A03BC01000101ull);
    pushQuad(g, std::bit_cast<uint32_t>(k), static_cast<uint64_t>(g.ld32(gp - 0x78BCu)) << 32 | g.ld32(gp - 0x78C0u));
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, tag2, 0xE);
    pushQuad(g, 0x8000000002ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, 0x8000000048ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushCopy(g, sp);
    pushCopy(g, sp + 0x10u);
    pushCopy(g, sp + 0x20u);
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



    // Back to the plain registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 4);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000003u, 0x5000000300000000ull);
    pushQuad(g, 0x1000000000008002ull, 0xE);
    pushQuad(g, g.ld64(0x6B3500u), 0x42);
    pushQuad(g, g.ld64(0x6B34D0u), 0x47);

    for (int i = 0; i < 4; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
