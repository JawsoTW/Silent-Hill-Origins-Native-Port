// 0x311278 TwiceMin40_44 (obj): f0 = 2 * min(obj->+0x40, obj->+0x44) (floats); v0 untouched
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311278, TwiceMin40_44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float b = g.ldf(obj + 0x44), a = g.ldf(obj + 0x40);
    const float m = min_s(a, b);
    ctx->f[0] = add_s(m, m);
    retVoid(ctx);
}
