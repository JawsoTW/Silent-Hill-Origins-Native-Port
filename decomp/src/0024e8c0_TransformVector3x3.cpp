// 0x24E8C0 TransformVector3x3(out, v, matrix): out = v rotated by the matrix's three rows (+0, +0x10, +0x20):
// out.x = v.z * m[0x20] + (v.x * m[0] + v.y * m[0x10]), and likewise for y / z. Returns out.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24E8C0, TransformVector3x3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1), m = arg(ctx, 2);
    const float x = g.ldf(v), y = g.ldf(v + 4);
    const float ax = mul_s(x, g.ldf(m)), ay = mul_s(x, g.ldf(m + 4)), az = mul_s(x, g.ldf(m + 8));
    const float by = mul_s(y, g.ldf(m + 0x10)), bz = mul_s(y, g.ldf(m + 0x18)), bx = mul_s(y, g.ldf(m + 0x14));
    const float z = g.ldf(v + 8);
    const float sx = add_s(ax, by), sz = add_s(az, bz);
    const float cx = mul_s(z, g.ldf(m + 0x20));
    const float sy = add_s(ay, bx);
    const float rx = add_s(cx, sx);
    g.stf(out, rx);
    const float ry = add_s(mul_s(z, g.ldf(m + 0x24)), sy);
    g.stf(out + 4, ry);
    const float rz = add_s(mul_s(z, g.ldf(m + 0x28)), sz);
    ctx->f[0] = ry;
    ctx->f[1] = rz;
    ctx->f[2] = by;
    ctx->f[3] = bx;
    ctx->f[4] = sx;
    ctx->f[5] = sy;
    ctx->f[6] = sz;
    ctx->f[7] = z;
    g.stf(out + 8, rz);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
