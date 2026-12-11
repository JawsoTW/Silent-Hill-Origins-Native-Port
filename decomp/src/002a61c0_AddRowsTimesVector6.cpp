// 0x2A61C0 AddRowsTimesVector6 (acc, rows, v): acc (4 floats) += the sum of the six 4-float rows at rows (0x10 apart) each times one of v's six
// floats (v+0, +4, +8, +0x10, +0x14, +0x18), added row by row; the sum is also left on the stack
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A61C0, AddRowsTimesVector6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t acc = arg(ctx, 0), rows = arg(ctx, 1), v = arg(ctx, 2);
    static const uint32_t kV[6] = {0, 4, 8, 0x10, 0x14, 0x18};
    float sum[4];
    for (int c = 0; c < 4; ++c)
    {
        sum[c] = mul_s(g.ldf(rows + c * 4), g.ldf(v));
        for (int r = 1; r < 6; ++r)
            sum[c] = add_s(sum[c], mul_s(g.ldf(rows + r * 0x10 + c * 4), g.ldf(v + kV[r])));
    }
    const uint32_t sp = frame.at(0);
    for (int c = 0; c < 4; ++c)
        g.stf(sp + c * 4, sum[c]);
    float a[4];
    for (int c = 0; c < 4; ++c)
        a[c] = add_s(g.ldf(acc + c * 4), sum[c]);
    for (int c = 0; c < 4; ++c)
        g.stf(acc + c * 4, a[c]);
    ctx->f[0] = a[3];
    retVoid(ctx);
}
