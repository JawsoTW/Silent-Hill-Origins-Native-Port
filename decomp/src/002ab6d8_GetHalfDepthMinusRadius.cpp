// 0x2AB6D8 GetHalfDepthMinusRadius (obj): 0x2AAAE8(obj, &v) with v at the bottom of a 0x30-byte stack frame; when obj->+0x4C (r) < v.w,
// v.w -= r; returns f0 = v.w * 0.5
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AB6D8, GetHalfDepthMinusRadius, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), v = frame.at(0);
    jal(rdram, ctx, runtime, 0x2AAAE8u, {obj, v});
    const float r = g.ldf(obj + 0x4C), w = g.ldf(v + 0xC);
    if (lt_s(r, w))
        g.stf(v + 0xC, sub_s(w, r));
    ctx->f[0] = mul_s(g.ldf(v + 0xC), 0.5f);
    retVoid(ctx);
}
