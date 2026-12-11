// 0x2A5EE8 ScaleRotateMatrixBlock (m, x): scales m's first twelve floats by x+0xC (re-read after each store, with the game's load order), then
// replaces m's three 4-float rows at +0x30/+0x40/+0x50 by x's 3x3 (rows of 0x10) transposed times them: row r =
// x[0][r]*row0 + x[1][r]*row1 + x[2][r]*row2. f0 is left as the last element (+0x5C); v0 is untouched
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A5EE8, ScaleRotateMatrixBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), x = arg(ctx, 1);
    // the scale: m+0..+0x10 are loaded before the first store, m+0x14..+0x24 before the second, m+0x28/+0x2C before the third
    float v[12];
    for (int i = 0; i <= 4; ++i)
        v[i] = g.ldf(m + i * 4);
    g.stf(m, mul_s(v[0], g.ldf(x + 0xC)));
    for (int i = 5; i <= 9; ++i)
        v[i] = g.ldf(m + i * 4);
    const float s1 = g.ldf(x + 0xC);
    g.stf(m + 4, mul_s(v[1], s1));
    v[10] = g.ldf(m + 0x28);
    v[11] = g.ldf(m + 0x2C);
    for (int i = 2; i < 12; ++i)
        g.stf(m + i * 4, mul_s(v[i], g.ldf(x + 0xC)));
    // the rotation
    float row[3][4], rot[3][3];
    for (int k = 0; k < 3; ++k)
        for (int c = 0; c < 4; ++c)
            row[k][c] = g.ldf(m + 0x30 + k * 0x10 + c * 4);
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k)
            rot[r][k] = g.ldf(x + k * 0x10 + r * 4); // x's column r
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c)
        {
            ctx->f[0] = add_s(add_s(mul_s(row[0][c], rot[r][0]), mul_s(row[1][c], rot[r][1])), mul_s(row[2][c], rot[r][2]));
            g.stf(m + 0x30 + r * 0x10 + c * 4, ctx->f[0]);
        }
    retVoid(ctx);
}
