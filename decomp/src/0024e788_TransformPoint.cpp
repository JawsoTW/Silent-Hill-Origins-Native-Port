// 0x24E788 TransformPoint(out, v, matrix): out = v * the matrix's 3x3 part (rows +0, +0x10, +0x20) + its position
// (+0x30): out.x = ((v.x * m[0] + v.y * m[0x10]) + v.z * m[0x20]) + m[0x30], likewise for y / z. Returns out.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24E788, TransformPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1), m = arg(ctx, 2);
    const float x = g.ldf(v);
    float f1 = mul_s(x, g.ldf(m)), f2 = mul_s(x, g.ldf(m + 4)), f3 = mul_s(x, g.ldf(m + 8));
    const float y = g.ldf(v + 4);
    const float f6 = mul_s(y, g.ldf(m + 0x10)), f4 = mul_s(y, g.ldf(m + 0x18)), f8 = mul_s(y, g.ldf(m + 0x14));
    const float f9 = g.ldf(m + 0x30);
    const float z = g.ldf(v + 8);
    f1 = add_s(f1, f6);
    f3 = add_s(f3, f4);
    const float f7 = mul_s(z, g.ldf(m + 0x20));
    const float f0 = mul_s(z, g.ldf(m + 0x28));
    f2 = add_s(f2, f8);
    f1 = add_s(f1, f7);
    const float f5 = mul_s(z, g.ldf(m + 0x24));
    f3 = add_s(f3, f0);
    f1 = add_s(f1, f9);
    f2 = add_s(f2, f5);
    g.stf(out, f1);
    f2 = add_s(f2, g.ldf(m + 0x34));
    g.stf(out + 4, f2);
    const float last = g.ldf(m + 0x38);
    f3 = add_s(f3, last);
    ctx->f[0] = last;
    ctx->f[1] = f1;
    ctx->f[2] = f2;
    ctx->f[3] = f3;
    ctx->f[4] = f4;
    ctx->f[5] = f5;
    ctx->f[6] = f6;
    ctx->f[7] = f7;
    ctx->f[8] = f8;
    ctx->f[9] = f9;
    ctx->f[10] = z;
    g.stf(out + 8, f3);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
