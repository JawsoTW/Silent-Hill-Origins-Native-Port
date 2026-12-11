// 0x2A8468 GetLongestAxisDiameter (obj): picks the largest of the half sizes x, y, z at obj + 0x40 (by a small lookup in the constant
// 0x21312300 indexed by the three comparisons); returns its byte offset (0, 4 or 8), f0 = twice that half size
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8468, GetLongestAxisDiameter, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0) + 0x40;
    const float x = g.ldf(size), y = g.ldf(size + 4), z = g.ldf(size + 8);
    uint32_t key = lt_s(y, x) ? 0x10u : 0u;
    if (lt_s(z, x))
        key |= 8u;
    if (lt_s(z, y))
        key |= 4u;
    const uint32_t offset = ((0x21312300u >> key) & 3u) << 2;
    const float half = g.ldf(size + offset);
    ctx->f[0] = add_s(half, half);
    ret(ctx, offset);
}
