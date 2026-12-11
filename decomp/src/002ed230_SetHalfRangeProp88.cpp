// 0x2ED230 SetHalfRangeProp88 (obj, unused, &in): obj->+0x88 = *in * 0.5 + 0.5 and flag 4 set in the halfword obj->+0x58;
// returns obj, f0 = the stored value
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2ED230, SetHalfRangeProp88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float half = fbits(0x3F000000u);
    const float in = g.ldf(arg(ctx, 2));
    const uint32_t flags = g.ld16(obj + 0x58) | 4u;
    const float scaled = mul_s(in, half);
    g.st16(obj + 0x58, static_cast<uint16_t>(flags));
    ctx->f[0] = add_s(scaled, half);
    g.stf(obj + 0x88, ctx->f[0]);
    ret(ctx, obj);
}
