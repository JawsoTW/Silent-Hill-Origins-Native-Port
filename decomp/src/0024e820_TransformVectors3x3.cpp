// 0x24E820 TransformVectors3x3(out, in, count, matrix): the 0x24E8C0 rotation for count packed 12-byte vectors:
// out[i] = in[i] rotated by the matrix's three rows (+0, +0x10, +0x20). Returns out.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24E820, TransformVectors3x3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t out = arg(ctx, 0), in = arg(ctx, 1);
    const uint32_t m = arg(ctx, 3);
    int32_t left = static_cast<int32_t>(arg(ctx, 2) - 1);
    setReg64(ctx, 2, reg64(ctx, 4));
    while (left >= 0)
    {
        --left;
        const float x = g.ldf(in);
        const float ax = mul_s(x, g.ldf(m)), ay = mul_s(x, g.ldf(m + 4)), az = mul_s(x, g.ldf(m + 8));
        const float y = g.ldf(in + 4);
        const float by = mul_s(y, g.ldf(m + 0x10)), bz = mul_s(y, g.ldf(m + 0x18)), bx = mul_s(y, g.ldf(m + 0x14));
        const float z = g.ldf(in + 8);
        const float sx = add_s(ax, by), sz = add_s(az, bz);
        in += 0xC;
        const float cx = mul_s(z, g.ldf(m + 0x20));
        const float sy = add_s(ay, bx);
        const float rx = add_s(cx, sx);
        g.stf(out, rx);
        const float ry = add_s(mul_s(z, g.ldf(m + 0x24)), sy);
        g.stf(out + 4, ry);
        const float rz = add_s(mul_s(z, g.ldf(m + 0x28)), sz);
        g.stf(out + 8, rz);
        out += 0xC;
        ctx->f[0] = ry;
        ctx->f[1] = rz;
        ctx->f[2] = by;
        ctx->f[3] = bx;
        ctx->f[4] = sx;
        ctx->f[5] = sy;
        ctx->f[6] = sz;
        ctx->f[7] = z;
    }
    ctx->pc = reg(ctx, 31);
}
