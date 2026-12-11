// 0x24E6D0 TransformPoints24E6D0(out, in, count, matrix): count points (3 floats each) by the matrix's 3x3 part
// (rows +0, +0x10, +0x20) plus its position (+0x30), as 0x24E788 TransformPoint does for one. Returns out.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24E6D0, TransformPoints24E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = reg(ctx, 4), in = reg(ctx, 5);
    const uint32_t m = reg(ctx, 7);
    setReg64(ctx, 2, reg64(ctx, 4));
    for (int32_t left = static_cast<int32_t>(reg(ctx, 6)) - 1; left >= 0; --left)
    {
        // the game's load / store order (out may overlap in or the matrix)
        const float x = g.ldf(in);
        float f1 = mul_s(x, g.ldf(m)), f2 = mul_s(x, g.ldf(m + 4u)), f3 = mul_s(x, g.ldf(m + 8u));
        const float m10 = g.ldf(m + 0x10u), m14 = g.ldf(m + 0x14u);
        const float y = g.ldf(in + 4u);
        const float m18 = g.ldf(m + 0x18u), m20 = g.ldf(m + 0x20u);
        const float f6 = mul_s(y, m10), f0 = mul_s(y, m18);
        const float f9 = g.ldf(m + 0x30u);
        const float f8 = mul_s(y, m14);
        const float m24 = g.ldf(m + 0x24u);
        const float z = g.ldf(in + 8u);
        f1 = add_s(f1, f6);
        const float m28 = g.ldf(m + 0x28u);
        f3 = add_s(f3, f0);
        const float f7 = mul_s(z, m20);
        in += 0xCu;
        f2 = add_s(f2, f8);
        const float f5 = mul_s(z, m24);
        f1 = add_s(f1, f7);
        const float f4 = mul_s(z, m28);
        f2 = add_s(f2, f5);
        f1 = add_s(f1, f9);
        f3 = add_s(f3, f4);
        g.stf(out, f1);
        f2 = add_s(f2, g.ldf(m + 0x34u));
        g.stf(out + 4u, f2);
        const float m38 = g.ldf(m + 0x38u);
        f3 = add_s(f3, m38);
        g.stf(out + 8u, f3);
        out += 0xCu;
        ctx->f[0] = m38;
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
    }
    ctx->pc = reg(ctx, 31);
}
