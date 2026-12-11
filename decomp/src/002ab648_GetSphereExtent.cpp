// 0x2AB648 GetSphereExtent (obj, dir, &min, &max): s = the sphere 0x2AAAE8(obj, &s) gives (in a 0x50-byte stack frame); d = dir . s.xyz;
// max = d + s.w, min = d - s.w; returns 1, f0 = min
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AB648, GetSphereExtent, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t dir = arg(ctx, 1), pMin = arg(ctx, 2), pMax = arg(ctx, 3), s = frame.at(0);
    jal(rdram, ctx, runtime, 0x2AAAE8u, {arg(ctx, 0), s});
    const float d = add_s(add_s(mul_s(g.ldf(dir), g.ldf(s)), mul_s(g.ldf(dir + 4), g.ldf(s + 4))),
                          mul_s(g.ldf(dir + 8), g.ldf(s + 8)));
    const float r = g.ldf(s + 0xC);
    g.stf(pMin, d);
    g.stf(pMax, add_s(d, r));
    ctx->f[0] = sub_s(g.ldf(pMin), r);
    g.stf(pMin, ctx->f[0]);
    ret(ctx, 1);
}
