// 0x2A8BA8 ZeroVectorWithW (obj, v): v.xyz = 0 (x, z, y order), v.w = obj->+0x4C + obj->+0x40; returns v, f0 = v.w
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8BA8, ZeroVectorWithW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    const float a = g.ldf(obj + 0x40);
    ctx->f[0] = add_s(g.ldf(obj + 0x4C), a);
    g.stf(v + 0xC, ctx->f[0]);
    ret(ctx, v);
}
