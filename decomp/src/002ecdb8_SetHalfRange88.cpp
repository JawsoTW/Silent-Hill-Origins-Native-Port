// 0x2ECDB8 SetHalfRange88 (obj, x f12): obj->+0x88 = x * 0.5 + 0.5 (a -1..1 value mapped to 0..1) and flag 4 set in the halfword
// obj->+0x58; v0 = the new flags, f0 = 0.5
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2ECDB8, SetHalfRange88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float half = fbits(0x3F000000u);
    ctx->f[0] = half;
    const uint32_t flags = g.ld16(obj + 0x58) | 4u;
    const float scaled = mul_s(farg(ctx, 0), half);
    g.st16(obj + 0x58, static_cast<uint16_t>(flags));
    ctx->f[12] = add_s(scaled, half);
    g.stf(obj + 0x88, ctx->f[12]);
    ret(ctx, flags);
}
