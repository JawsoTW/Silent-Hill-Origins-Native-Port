// 0x260770 BeginTexturedMaterialPacket(mat): as 0x2657B8 BeginMaterialPacket, for a material with a texture
// link at mat+0x40 (link+0 the raster r, link+0x50 its filter / wrap word), and sending the GS test, clamp and
// texture-filter registers. In order:
// - with a link, 0x246A20(*link) first. gp-0x6F3C = 0; with a raster, 0x6B4134 = (its +0x23 low nibble is 1 or
//   5). When r is not the raster in 0x6B4138: with one, gp-0x7B60 |= 0x10, 0x246AF8(r, 0), gp-0x6F38 = r; without,
//   0x6B3510 = gp-0x7B60 without 0x10 and 0x6B4138 = 0. Then with a link 0x6B34F8 = gp-0x7B78 with bits 5-8 set
//   from link+0x50 (6 -> 0x160, 5 -> 0xC0, 4 -> 0x120, 3 -> 0x80, 2 -> 0x60, else 0) and 0x6B34F0 = 1 when
//   link+0x50 bits 8-11 are 3, | 4 when bits 12-15 are 3 too.
// - 0x6B34D0 = gp-0x7BA0 with bit 0 from 0x6B4134, or from gp-0x6F3C (just cleared) when r was the cached raster
//   or bits 12-15 are not 3. (In the game gp-0x7B60, gp-0x7B78 and gp-0x7BA0 are 0x6B3510, 0x6B34F8, 0x6B34D0.)
// - after 0x22EF58(0, 0x12): the tag {0x1000000F, 0}, then the 0x2657B8 packet from its first GIF tag (but
//   mat+0x47 is not changed) up to the blend quad.
// - with a link: DIRECT 4 {0, 0x5000000400000000}, the GIF tag {0x1000000000008003, 0xE} and 0x6B34D0 / 0x6B34F8
//   / 0x6B34F0 to registers 0x47 / 0x14 / 8; without: two zero quads, DIRECT 2 {0, 0x5000000200000000}, the
//   tag {0x1000000000008001, 0xE} and 0x6B34D0 to 0x47.
// - mat+0x2B = (mat+0x28 bits 3-4) >> 2 | bit 5 >> 5 picks the texture word (as 0x2657B8); the buffer b =
//   *(mat+0x30) quad, b+0x18 += 1 with interrupts off and b+0x1C += 1; when it becomes 1, 0x22E5F8(b+0x18, b,
//   0x3000000, 0x2000000, 0x50000000, b+0x18). Returns 1.
// 0x40-byte frame: ra +0, s2 +0x10, s1 +0x20, s0 +0x30.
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

PS2X_DECOMP(0x260770, BeginTexturedMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    const int savedRegs[3] = {18, 16, 17};
    const uint32_t savedAt[3] = {0x10u, 0x30u, 0x20u};
    for (int i = 0; i < 3; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 18, mat);

    // The texture and its sampling state.
    if (const uint32_t first = g.ld32(mat + 0x40u); first != 0)
    {
        setReg(ctx, 4, g.ld32(first));
        call(rdram, ctx, runtime, 0x246A20u);
    }
    const uint32_t link = g.ld32(mat + 0x40u);
    setReg(ctx, 17, link);
    const uint32_t raster = link != 0 ? g.ld32(link) : 0u;
    setReg(ctx, 16, raster);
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

    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x12);
    call(rdram, ctx, runtime, 0x22EF58u);

    // The material packet, as 0x2657B8.
    pushQuad(g, 0x1000000Fu, 0);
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
    const float k = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, k);
    const float blue = mul_s(b, k);
    const float red = mul_s(r, k);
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

    // The GS registers.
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
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        setReg(ctx, 5, buf);
        setReg(ctx, 6, 0x3000000);
        setReg(ctx, 7, 0x2000000);
        setReg(ctx, 8, 0x50000000);
        setReg(ctx, 9, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }

    for (int i = 0; i < 3; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
