// 0x2B3310 RotateRows (m, i, j, c f12, s f13): the same rotation on rows i and j (12 bytes each): a' = c*a - s*b, b' = s*a +
// c*b per field, copies in a 0x20-byte stack frame; f0 = the last b', v0 = 0xC
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B3310, RotateRows, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t ri = arg(ctx, 1) * 0xCu + m, rj = arg(ctx, 2) * 0xCu + m;
    const float c = farg(ctx, 0), s = farg(ctx, 1);
    float na[3], nb[3];
    for (int k = 0; k < 3; ++k)
    {
        const float a = g.ldf(ri + k * 4), b = g.ldf(rj + k * 4);
        na[k] = sub_s(mul_s(c, a), mul_s(s, b));
        nb[k] = add_s(mul_s(s, a), mul_s(c, b));
    }
    const Frame frame(ctx, 0x20);
    for (int k = 0; k < 3; ++k)
    {
        g.stf(frame.at(k * 4), na[k]);
        g.stf(frame.at(0x10 + k * 4), nb[k]);
    }
    g.stf(ri + 8, na[2]);
    g.stf(ri, na[0]);
    g.stf(ri + 4, na[1]);
    g.stf(rj + 8, nb[2]);
    g.stf(rj, nb[0]);
    g.stf(rj + 4, nb[1]);
    ctx->f[0] = nb[2];
    ret(ctx, 0xC); // v0 keeps the row size it was loaded with
}
