// 0x2A8E98 GetExtentZ (obj, v, &lo, &hi): e = |v.z| * obj->+0x40; *hi = e, *lo = -e; returns 1, f0 = e
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8E98, GetExtentZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    const float e = mul_s(abs_s(g.ldf(v + 8)), g.ldf(obj + 0x40));
    ctx->f[0] = e;
    g.stf(arg(ctx, 3), e);
    g.stf(arg(ctx, 2), neg_s(e));
    ret(ctx, 1);
}
