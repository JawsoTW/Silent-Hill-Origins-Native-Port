// 0x2EA250 GetFixedF50 (obj, unused, &out): *out = obj->+0xF50 / 65536 (multiplied by 2^-16); returns obj, f0 = the value
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2EA250, GetFixedF50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = mul_s(g.ldf(obj + 0xF50), fbits(0x37800000u));
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
