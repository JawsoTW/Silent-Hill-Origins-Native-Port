// 0x2F04B0 CombineTransforms (out, a, b): out's 2x2 part = a * b, its translation = a's + b's (as in the game, b does not move a's
// translation)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F04B0, CombineTransforms, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0) + 8, a = arg(ctx, 1) + 8, b = arg(ctx, 2) + 8;
    g.stf(out, add_s(mul_s(g.ldf(a), g.ldf(b)), mul_s(g.ldf(a + 4), g.ldf(b + 8))));
    g.stf(out + 4, add_s(mul_s(g.ldf(a), g.ldf(b + 4)), mul_s(g.ldf(a + 4), g.ldf(b + 0xC))));
    g.stf(out + 8, add_s(mul_s(g.ldf(a + 8), g.ldf(b)), mul_s(g.ldf(a + 0xC), g.ldf(b + 8))));
    g.stf(out + 0xC, add_s(mul_s(g.ldf(a + 8), g.ldf(b + 4)), mul_s(g.ldf(a + 0xC), g.ldf(b + 0xC))));
    g.stf(out + 0x10, add_s(g.ldf(a + 0x10), g.ldf(b + 0x10)));
    const float a5 = g.ldf(a + 0x14);
    ctx->f[0] = g.ldf(b + 0x14);
    g.stf(out + 0x14, add_s(a5, ctx->f[0]));
    ret(ctx, a);
}
