// 0x2931D0 QuatRotateVectors(out, v, n, q): out[i] = q * v[i] * q^-1 for n 3-float vectors, as (w^2 - |u|^2) v +
// 2 (u . v) u + 2 w (u x v) with q = (u, w), in the original's order. Returns out; f0 as the original leaves it.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2931D0, QuatRotateVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), q = arg(ctx, 3);
    uint32_t v = arg(ctx, 1), o = out;
    int32_t n = static_cast<int32_t>(arg(ctx, 2));
    const float qx = g.ldf(q), qy = g.ldf(q + 4), qz = g.ldf(q + 8), qw = g.ldf(q + 0xC);
    const float k = sub_s(mul_s(qw, qw), add_s(add_s(mul_s(qx, qx), mul_s(qy, qy)), mul_s(qz, qz)));
    const float tx = add_s(qx, qx), ty = add_s(qy, qy), tz = add_s(qz, qz);           // 2u
    const float wx = mul_s(tx, qw), wy = mul_s(ty, qw), wz = mul_s(tz, qw);           // 2wu
    ctx->f[0] = wz;
    for (; n > 0; --n, v += 0xC, o += 0xC)
    {
        const float vx = g.ldf(v), vy = g.ldf(v + 4), vz = g.ldf(v + 8);
        const float d = add_s(add_s(mul_s(tx, vx), mul_s(ty, vy)), mul_s(tz, vz));
        const float cx = sub_s(mul_s(wy, vz), mul_s(wz, vy)), cy = sub_s(mul_s(wz, vx), mul_s(wx, vz)),
                    cz = sub_s(mul_s(wx, vy), mul_s(wy, vx));
        g.stf(o, cx);
        g.stf(o + 4, cy);
        g.stf(o + 8, cz);
        const float s0 = g.ldf(o), s1 = g.ldf(o + 4), s2 = g.ldf(o + 8);
        const float r0 = add_s(s0, mul_s(g.ldf(q), d));
        g.stf(o, r0);
        const float r1 = add_s(s1, mul_s(g.ldf(q + 4), d));
        g.stf(o + 4, r1);
        const float r2 = add_s(s2, mul_s(g.ldf(q + 8), d));
        g.stf(o + 8, r2);
        g.stf(o, add_s(r0, mul_s(g.ldf(v), k)));
        g.stf(o + 4, add_s(r1, mul_s(g.ldf(v + 4), k)));
        ctx->f[0] = mul_s(g.ldf(v + 8), k);
        g.stf(o + 8, add_s(r2, ctx->f[0]));
    }
    ret(ctx, out);
}
