// 0x2B4830 NormalizeOrUp (out, v): out = v / |v| (times rsqrt.s of x*x + y*y + z*z) when that is above the smallest normal float,
// else (0, 0, 1). f0 = |v| (len2 * rsqrt), or len2 when too short
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B4830, NormalizeOrUp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v);
    const float len2 = add_s(add_s(mul_s(x, x), mul_s(g.ldf(v + 4), g.ldf(v + 4))), mul_s(g.ldf(v + 8), g.ldf(v + 8)));
    if (!lt_s(fbits(0x00800000u), len2))
    {
        g.st32(out, 0);
        g.stf(out + 8, fbits(0x3F800000u));
        g.st32(out + 4, 0);
        ctx->f[0] = len2;
        retVoid(ctx);
        return;
    }
    const float inv = rsqrt_s(fbits(0x3F800000u), len2);
    g.stf(out, mul_s(x, inv));
    g.stf(out + 4, mul_s(g.ldf(v + 4), inv));
    g.stf(out + 8, mul_s(g.ldf(v + 8), inv));
    ctx->f[0] = mul_s(len2, inv);
    retVoid(ctx);
}
