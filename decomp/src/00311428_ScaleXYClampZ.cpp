// 0x311428 ScaleXYClampZ (unused, v, out): out.xy = v.xy * k, out.z = 0 when v.z > 0, else v.z * k (k = the float at
// 0x6B3DF4); returns out, f0 = v.z when it was > 0, else out.z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311428, ScaleXYClampZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1), out = arg(ctx, 2);
    const float k = g.ldf(0x6B3DF4u);
    g.stf(out, mul_s(g.ldf(v), k));
    ctx->f[0] = mul_s(g.ldf(v + 4), k);
    g.stf(out + 4, ctx->f[0]);
    const float z = g.ldf(v + 8);
    if (lt_s(0.0f, z))
    {
        ctx->f[0] = z;
        g.stf(out + 8, 0.0f);
    }
    else
    {
        ctx->f[0] = mul_s(z, k);
        g.stf(out + 8, ctx->f[0]);
    }
    ret(ctx, out);
}
