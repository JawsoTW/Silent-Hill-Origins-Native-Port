// 0x2F0598 AngleTransformToMatrix (m, src): builds a 4x4 matrix from the transform at src+8 (angle, scale x, scale y, tx, ty): the scales on the
// diagonal and the translation in row 3 (0x24B650(m, ...) finishes the identity part), then 0x24BCD0(m, 0x6AFFB8, 2),
// the rotation 0x24B8C8(m, axis = the vector at 0x6AFFE8, 2; f12 = angle * gp-0x7CF8) and 0x24BCD0(m, 0x6AFFC8, 2)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F0598, AngleTransformToMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t m64 = reg64(ctx, 4);
    const uint32_t m = static_cast<uint32_t>(m64), src = arg(ctx, 1) + 8;
    const uint32_t axis = frame.at(0);
    const float sx = g.ldf(src + 4);
    const uint64_t axy = g.ldu64(0x6AFFE8u);
    const uint32_t az = g.ld32(0x6AFFF0u);
    g.stu64(axis, axy);
    g.st32(axis + 8, az);
    g.stf(m, sx);
    g.st32(m + 8, 0);
    g.stf(m + 4, g.ldf(src + 0xC));
    g.st32(m + 0x10, 0);
    g.stf(m + 0x14, g.ldf(src + 8));
    g.st32(m + 0x18, 0);
    g.st32(m + 0x20, 0);
    g.st32(m + 0x24, 0);
    g.st32(m + 0x28, 0);
    g.stf(m + 0x30, g.ldf(src + 0x10));
    const float ty = g.ldf(src + 0x14);
    g.st32(m + 0x38, 0);
    g.stf(m + 0x34, ty);
    setReg64(ctx, 4, m64);
    setReg64(ctx, 5, axy);
    setReg(ctx, 6, az);
    jal(rdram, ctx, runtime, 0x24B650u);
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, 0x6AFFB8u);
    setReg(ctx, 6, 2);
    jal(rdram, ctx, runtime, 0x24BCD0u);
    ctx->f[0] = g.ldf(src);
    ctx->f[12] = mul_s(ctx->f[0], g.ldf(0x6BB070u - 0x7CF8u));
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, axis);
    setReg(ctx, 6, 2);
    jal(rdram, ctx, runtime, 0x24B8C8u);
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, 0x6AFFC8u);
    setReg(ctx, 6, 2);
    jal(rdram, ctx, runtime, 0x24BCD0u);
    retVoid(ctx);
}
