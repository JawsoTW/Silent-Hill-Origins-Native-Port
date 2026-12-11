// 0x2A8D28 GetSignedExtentZ (obj, v, out): out = {0, 0, s * obj->+0x40} with s = -1.0 when v.z < 0, else 1.0 (y stored first); returns out,
// f0 = out.z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8D28, GetSignedExtentZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1), out = arg(ctx, 2);
    const bool negative = lt_s(g.ldf(v + 8), 0.0f);
    g.stf(out + 4, 0.0f);
    const float sign = fbits(negative ? 0xBF800000u : 0x3F800000u);
    g.stf(out + 0, 0.0f);
    ctx->f[0] = mul_s(sign, g.ldf(obj + 0x40));
    g.stf(out + 8, ctx->f[0]);
    ret(ctx, out);
}
