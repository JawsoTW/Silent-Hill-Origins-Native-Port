// 0x24A5F0 MatrixMultiplyFpu24A5F0(out, a, b): out = a * b for RenderWare matrices (rows right +0, up +0x10, at
// +0x20, pos +0x30, 3 floats each): out row i = a row i times b's 3x3 part, plus b's pos for the pos row. Element by
// element, each loaded just before it is worked out (out may overlap a or b). The FPU version of 0x24B670.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24A5F0, MatrixMultiplyFpu24A5F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    float x = 0, y = 0, z = 0, bx = 0, by = 0, bz = 0, bt = 0, sum = 0; // the last element's values, left in f0-f4
    for (uint32_t row = 0; row < 4; ++row)
        for (uint32_t col = 0; col < 3; ++col)
        {
            const uint32_t ar = a + 0x10u * row, bc = b + 4u * col;
            bx = g.ldf(bc);
            by = g.ldf(bc + 0x10u);
            x = mul_s(g.ldf(ar), bx);
            y = mul_s(g.ldf(ar + 4u), by);
            bz = g.ldf(bc + 0x20u);
            if (row == 3)
                bt = g.ldf(bc + 0x30u);
            z = mul_s(g.ldf(ar + 8u), bz);
            sum = add_s(add_s(x, y), z);
            if (row == 3)
                sum = add_s(sum, bt);
            g.stf(out + 0x10u * row + 4u * col, sum);
        }
    // the registers the last element (pos z) leaves
    ctx->f[0] = sum;
    ctx->f[1] = z;
    ctx->f[2] = y;
    ctx->f[3] = bz;
    ctx->f[4] = bt;
    ctx->pc = reg(ctx, 31);
}
