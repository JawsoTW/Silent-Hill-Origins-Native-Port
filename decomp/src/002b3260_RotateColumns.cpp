// 0x2B3260 RotateColumns (m, i, j, c f12, s f13): Givens rotation of columns i and j of a 3x3 float matrix (rows 12 bytes apart):
// for each row, a' = c*a - s*b and b' = s*a + c*b (all read before any store). The new values are also left in a
// 0x20-byte stack frame, as the game does; f0 = the last b'
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B3260, RotateColumns, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t ci = m + (arg(ctx, 1) << 2), cj = m + (arg(ctx, 2) << 2);
    const float c = farg(ctx, 0), s = farg(ctx, 1);
    float a[3], b[3];
    for (int r = 0; r < 3; ++r)
    {
        a[r] = g.ldf(ci + r * 0xC);
        b[r] = g.ldf(cj + r * 0xC);
    }
    float na[3], nb[3];
    for (int r = 0; r < 3; ++r)
    {
        na[r] = sub_s(mul_s(c, a[r]), mul_s(s, b[r]));
        nb[r] = add_s(mul_s(s, a[r]), mul_s(c, b[r]));
    }
    for (int r = 0; r < 3; ++r)
        g.stf(ci + r * 0xC, na[r]);
    for (int r = 0; r < 3; ++r)
        g.stf(cj + r * 0xC, nb[r]);
    const Frame frame(ctx, 0x20);
    for (int r = 0; r < 3; ++r)
    {
        g.stf(frame.at(r * 4), na[r]);
        g.stf(frame.at(0x10 + r * 4), nb[r]);
    }
    ctx->f[0] = nb[2];
    retVoid(ctx);
}
