// 0x2BE0F8 IntegrateQuaternion (q, w; f12 = dt): q += dt * (half the product of q with the angular velocity w), then normalised; returns q
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2BE0F8, IntegrateQuaternion, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t q64 = reg64(ctx, 4);
    const uint32_t q = static_cast<uint32_t>(q64), w = arg(ctx, 1);
    const float dt = ctx->f[12], half = fbits(0x3F000000u);
    const float wy = g.ldf(w + 4), qz = g.ldf(q + 8), qw = g.ldf(q + 0xC), wx = g.ldf(w), wz = g.ldf(w + 8);
    const float qy = g.ldf(q + 4), qx = g.ldf(q);
    const float ex = mul_s(sub_s(add_s(mul_s(qw, wx), mul_s(qz, wy)), mul_s(qy, wz)), half);
    const float ey = mul_s(add_s(add_s(mul_s(neg_s(qz), wx), mul_s(qw, wy)), mul_s(qx, wz)), half);
    const float ez = mul_s(add_s(sub_s(mul_s(qy, wx), mul_s(qx, wy)), mul_s(qw, wz)), half);
    const float ew = mul_s(sub_s(sub_s(mul_s(neg_s(qx), wx), mul_s(qy, wy)), mul_s(qz, wz)), half);
    const float x = add_s(qx, mul_s(dt, ex));
    const float y = add_s(qy, mul_s(dt, ey));
    const float z = add_s(qz, mul_s(dt, ez));
    g.stf(q, x);
    g.stf(q + 4, y);
    ctx->f[12] = mul_s(dt, ew);
    g.stf(q + 8, z);
    const float nw = add_s(qw, ctx->f[12]);
    g.stf(q + 0xC, nw);
    ctx->f[0] = add_s(mul_s(nw, nw), add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float inv = rsqrt_s(fbits(0x3F800000u), ctx->f[0]);
    g.stf(q + 0xC, mul_s(nw, inv));
    g.stf(q, mul_s(x, inv));
    g.stf(q + 8, mul_s(z, inv));
    g.stf(q + 4, mul_s(y, inv));
    setReg64(ctx, 2, q64);
    retVoid(ctx);
}
