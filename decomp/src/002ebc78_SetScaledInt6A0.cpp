// 0x2EBC78 SetScaledInt6A0 (obj, unused, &in): obj->+0x6A0 = (int)(*in * scale at gp-0x7D28) (cvt.w.s); returns obj, f0 = the product
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2EBC78, SetScaledInt6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = mul_s(g.ldf(arg(ctx, 2)), g.ldf(reg(ctx, 28) - 0x7D28));
    g.st32(obj + 0x6A0, static_cast<uint32_t>(cvtws(ctx->f[0])));
    ret(ctx, obj);
}
