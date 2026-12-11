// 0x2B65A0 PickChildCell (out, box, cell): cell is a min (+0) / max (+0x10) box; with the split weights at 0x408144 / 0x408148 it makes the
// inner bounds P = k1*max + k2*min and Q = k1*min + k2*max, and per axis notes whether box reaches above P and below Q.
// Unless every axis has one of the two, returns 0xFFFF; else picks a child (axes with both take a bit of rand, 0x316030),
// writes its box to out (per axis max or P, min or Q, as products by 0/1) and returns the child's axis bits
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B65A0, PickChildCell, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t out = arg(ctx, 0), box = arg(ctx, 1), cell = arg(ctx, 2);
    const uint32_t random = jal(rdram, ctx, runtime, 0x316030u);
    const float k1 = g.ldf((0x6BB070u - 0x7EBCu)), k2 = g.ldf((0x6BB070u - 0x7EB8u));
    float P[3], Q[3], hi[3], lo[3];
    for (int i = 0; i < 3; ++i)
    {
        hi[i] = g.ldf(cell + 0x10 + i * 4);
        lo[i] = g.ldf(cell + i * 4);
    }
    for (int i = 0; i < 3; ++i)
        P[i] = add_s(mul_s(hi[i], k1), mul_s(lo[i], k2));
    for (int i = 0; i < 3; ++i)
        Q[i] = add_s(mul_s(lo[i], k1), mul_s(hi[i], k2));
    for (int i = 0; i < 3; ++i)
    {
        g.stf(frame.at(0x10 + i * 4), P[i]);
        g.stf(frame.at(i * 4), Q[i]);
    }
    uint32_t above = 0, below = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (lt_s(P[i], g.ldf(box + 0x10 + i * 4)))
            above |= 1u << i;
        if (lt_s(g.ldf(box + i * 4), Q[i]))
            below |= 1u << i;
    }
    const uint32_t either = above | below, both = above & below;
    ctx->f[0] = Q[2];
    if (either != 7)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    const uint32_t pick = (above & ~both) | (both & random);
    const uint32_t rest = either - pick;
    // the upper corner: max where the bit is clear, P where it is set
    for (int i = 0; i < 3; ++i)
    {
        const int32_t bit = (pick >> i) & 1;
        g.stf(out + 0x10 + i * 4, add_s(mul_s(g.ldf(cell + 0x10 + i * 4), cvtsw(1 - bit)), mul_s(P[i], cvtsw(bit))));
    }
    // the lower corner: min where the other bit is clear, Q where it is set
    for (int i = 0; i < 3; ++i)
    {
        const int32_t bit = (rest >> i) & 1;
        ctx->f[0] = add_s(mul_s(g.ldf(cell + i * 4), cvtsw(1 - bit)), mul_s(Q[i], cvtsw(bit)));
        g.stf(out + i * 4, ctx->f[0]);
    }
    ret(ctx, pick);
}
