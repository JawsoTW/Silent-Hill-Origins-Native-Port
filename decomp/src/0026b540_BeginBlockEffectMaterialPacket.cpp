// 0x26B540 BeginBlockEffectMaterialPacket(mat): the 0x267D60 family. The effect e = *(*(mat+0x2C)+8 + 0x6B3888's
// offset) gives a 0x40-byte block e+0 (when missing, one in the frame +0: 1.0 at +0, +0x14, +0x28, 0 at the rest,
// +0xC |= 0x20003); the texture is the material's own link mat+0x40.
// - link: 0x246A20(*link). Then the texture state as 0x260770 BeginTexturedMaterialPacket (gp-0x6F3C, 0x6B4134,
//   0x6B4138 / gp-0x7B60 / 0x246AF8, the filter 0x6B34F8, clamp 0x6B34F0, test 0x6B34D0).
// - after 0x22EF58(0, 4): UNPACK {0x10000003, 0x6C0303BC01000404} and rows 0 / 1 / 3 of the block (low halves).
// - after 0x22EF58(0, 0x12): the tag {0x1000000F, 0}, then the 0x260770 packet from its first GIF tag (mat+0x47
//   unchanged), with the texture word and buffer quads. Returns 1.
// 0x90-byte frame: the block +0, ra +0x40, s3..s0 +0x50..+0x80.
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

PS2X_DECOMP(0x26B540, BeginBlockEffectMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    const int savedRegs[4] = {18, 16, 17, 19};
    const uint32_t savedAt[4] = {0x60u, 0x80u, 0x70u, 0x50u};
    for (int i = 0; i < 4; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));

    // The effect's block.
    const uint32_t e = g.ld32(g.ld32(g.ld32(mat + 0x2Cu) + 8u) + g.ld32(0x6B3888u));
    uint32_t block = g.ld32(e);
    if (block == 0)
    {
        block = sp;
        g.stf(sp, 1.0f);
        g.stf(sp + 0x30u, 0.0f);
        g.st32(sp + 0xCu, g.ld32(sp + 0xCu) | 0x20003u);
        g.stf(sp + 0x28u, 1.0f);
        g.stf(sp + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(sp + o, 0.0f);
    }
    if (const uint32_t first = g.ld32(mat + 0x40u); first != 0)
    {
        setReg(ctx, 4, g.ld32(first));
        call(rdram, ctx, runtime, 0x246A20u);
    }
    const uint32_t link = g.ld32(mat + 0x40u);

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

    // The block.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 4);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000003u, 0x6C0303BC01000404ull);
    for (uint32_t row : {0u, 0x10u, 0x30u})
        pushQuad(g, g.ld64(block + row), 0);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x12);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000000Fu, 0);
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




    for (int i = 0; i < 4; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
