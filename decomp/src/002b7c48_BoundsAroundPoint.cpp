// 0x2B7C48 BoundsAroundPoint (world, i, out): the box around point i (32-byte points, 16-bit index) grown by the radius at world +
// 0xC014: max corner out+0x10 = p + r, min corner out+0 = p - r (r re-read for every field, as the game does).
// f0 = the last value, v0 = world + 0x8000
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B7C48, BoundsAroundPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), out = arg(ctx, 2);
    const uint32_t point = world + ((arg(ctx, 1) & 0xFFFFu) << 5);
    const uint32_t radius = world + 0x8000u + 0x4014u;
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(out + 0x10 + i, add_s(g.ldf(point + 0x10 + i), g.ldf(radius)));
    float v = 0;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        v = sub_s(g.ldf(point + i), g.ldf(radius));
        g.stf(out + i, v);
    }
    ctx->f[0] = v;
    ret(ctx, world + 0x8000u);
}
