// 0x2B4030 ComputeMatrixAxes (out, m): copies the 3x3 matrix m and diagonalises it with 0x2B33C0(copy, axes = identity, 25 rounds;
// f12 = the tolerance at gp-0x7ED0); on success the transposed axes go to 0x293348(out + 0xC, axes^T) and the
// diagonal (copy +0, +0x10, +0x20) to out; returns 1, or 0 when it did not settle
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B4030, ComputeMatrixAxes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    const uint32_t copy = frame.at(0), axes = frame.at(0x30), t = frame.at(0x60);
    for (uint32_t i = 0; i < 0x20; i += 8)
        g.stu64(copy + i, g.ldu64(m + i));
    g.st32(copy + 0x20, g.ld32(m + 0x20));
    const float one = fbits(0x3F800000u);
    g.stf(axes + 0x20, one);
    g.stf(axes, one);
    g.st32(axes + 4, 0);
    g.st32(axes + 8, 0);
    g.st32(axes + 0xC, 0);
    g.stf(axes + 0x10, one);
    g.st32(axes + 0x14, 0);
    g.st32(axes + 0x18, 0);
    g.st32(axes + 0x1C, 0);
    setReg(ctx, 4, copy);
    ctx->f[12] = g.ldf(0x6BB070u - 0x7ED0u);
    setReg(ctx, 5, axes);
    setReg(ctx, 6, 25);
    jal(rdram, ctx, runtime, 0x2B33C0u);
    ctx->f[0] = g.ldf(axes + 0x18);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const float a1 = g.ldf(axes + 4), a2 = g.ldf(axes + 0x10), a0 = g.ldf(axes), a3 = g.ldf(axes + 0xC);
    const float a7 = g.ldf(axes + 0x1C), a8 = g.ldf(axes + 8), a5 = g.ldf(axes + 0x14), a9 = g.ldf(axes + 0x20);
    g.stf(t + 8, ctx->f[0]);
    g.stf(t + 0x10, a1);
    g.stf(t + 0x14, a2);
    g.stf(t, a0);
    g.stf(t + 4, a3);
    g.stf(t + 0x18, a7);
    g.stf(t + 0x20, a8);
    g.stf(t + 0x24, a5);
    g.stf(t + 0x28, a9);
    setReg(ctx, 4, out + 0xC);
    setReg(ctx, 5, t);
    jal(rdram, ctx, runtime, 0x293348u);
    const float x = g.ldf(copy), y = g.ldf(copy + 0x10);
    ctx->f[0] = g.ldf(copy + 0x20);
    g.stf(out, x);
    g.stf(out + 8, ctx->f[0]);
    g.stf(out + 4, y);
    ret(ctx, 1);
}
