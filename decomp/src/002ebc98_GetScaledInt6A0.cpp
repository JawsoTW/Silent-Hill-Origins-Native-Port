// 0x2EBC98 GetScaledInt6A0 (obj, unused, &out): *out = (float)obj->+0x6A0 / (scale at gp-0x7D24); returns obj, f0 = the value
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2EBC98, GetScaledInt6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float whole = cvtsw(static_cast<int32_t>(g.ld32(obj + 0x6A0)));
    ctx->f[0] = div_s(whole, g.ldf(reg(ctx, 28) - 0x7D24));
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
