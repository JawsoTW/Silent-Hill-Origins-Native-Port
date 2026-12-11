// 0x311210 GetConeExtent (obj, dir, &min, &max): with z = dir.z: r = |z| * obj->+0x40 + sqrt(|1 - z*z|) * obj->+0x44 (a cylinder's
// reach along dir); max = r, min = -r; returns 1, f0 = -r
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311210, GetConeExtent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float z = g.ldf(arg(ctx, 1) + 8);
    const float across = sqrt_s(abs_s(sub_s(1.0f, mul_s(z, z))));
    const float r = add_s(mul_s(abs_s(z), g.ldf(obj + 0x40)), mul_s(g.ldf(obj + 0x44), across));
    ctx->f[0] = neg_s(r);
    g.stf(arg(ctx, 2), ctx->f[0]);
    g.stf(arg(ctx, 3), r);
    ret(ctx, 1);
}
