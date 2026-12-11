// 0x2B48B8 PerpendicularVector (out, v): out = |v| per field first; then picks the smallest field k (ties as the game's compare
// order and its packed table 0x21312300 decide), j = (1 << k) & 3, m = (1 << j) & 3, and sets out[k] = 0,
// out[j] = v[m], out[m] = -v[j] (a vector perpendicular to v). v0 = &v[m], f0 = -v[j]
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B48B8, PerpendicularVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float ax = abs_s(g.ldf(v));
    g.stf(out, ax);
    const float ay = abs_s(g.ldf(v + 4));
    g.stf(out + 4, ay);
    const float az = abs_s(g.ldf(v + 8));
    g.stf(out + 8, az);
    uint32_t shift = lt_s(ay, ax) ? 0x10u : 0u;
    if (lt_s(az, ax))
        shift |= 8;
    if (lt_s(az, ay))
        shift |= 4;
    const uint32_t k = (0x21312300u >> shift) & 3;
    const uint32_t j = (1u << k) & 3;
    const uint32_t m = (1u << j) & 3;
    g.stf(out + k * 4, fbits(0u));
    g.stf(out + j * 4, g.ldf(v + m * 4));
    ctx->f[0] = neg_s(g.ldf(v + j * 4));
    g.stf(out + m * 4, ctx->f[0]);
    ret(ctx, v + m * 4);
}
