// 0x2B2808 CheckIslandsAtRest (world): for each island (world+0xD4, 0x28 bytes, world+0xC8 of them) without flags 3 at +0x18, tells 0x2AD0B8
// (body+0x24, body, moving) for each of its bodies (+0 list, +0xC count) whether it is moving: a body with bit 0 of +8 is at
// rest when every part (+0x10 list of 0xC, count at +0xC halfword) has its two velocity vectors (part's shape +8 and +0x40
// tables, 32-byte rows) within the squared limits world+0xC/+0x10 and +0x14/+0x18. Returns world
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B2808, CheckIslandsAtRest, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t world = arg(ctx, 0);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto lenSq = [&](uint32_t v) { return add_s(add_s(mul_s(ld(v), ld(v)), mul_s(ld(v + 4), ld(v + 4))), mul_s(ld(v + 8), ld(v + 8))); };
    const float limitA = mul_s(ld(world + 0xC), ld(world + 0xC)), limitD = mul_s(ld(world + 0x18), ld(world + 0x18));
    const float limitB = mul_s(ld(world + 0x10), ld(world + 0x10)), limitC = mul_s(ld(world + 0x14), ld(world + 0x14));
    ctx->f[0] = ld(world + 0x14);
    for (uint32_t i = 0; i < g.ld32(world + 0xC8); ++i)
    {
        const uint32_t island = g.ld32(world + 0xD4) + i * 0x28;
        if (g.ld32(island + 0x18) & 3)
            continue;
        for (uint32_t j = 0; j < g.ld32(island + 0xC); ++j)
        {
            const uint32_t body = g.ld32(g.ld32(island) + j * 4);
            uint32_t still = g.ld32(body + 8) & 1;
            const uint32_t parts = g.ld16(body + 0xC);
            if (still != 0 && parts != 0)
            {
                uint32_t part = g.ld32(body + 0x10) + 4;
                for (uint32_t n = 0; n < parts; ++n, part += 0xC)
                {
                    const uint32_t ref = g.ld32(part);
                    const uint32_t row = g.ld32(ref + 4) * 32, shape = g.ld32(g.ld32(ref) + 0x10);
                    const uint32_t a = row + g.ld32(shape + 8), b = row + g.ld32(shape + 0x40);
                    if (lt_s(limitA, lenSq(a)) || lt_s(limitB, lenSq(a + 0x10)) || lt_s(limitC, lenSq(b)) || lt_s(limitD, lenSq(b + 0x10)))
                    {
                        still = 0;
                        break;
                    }
                }
            }
            jal(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(body + 0x24), body, still ^ 1});
        }
    }
    ret(ctx, world);
}
