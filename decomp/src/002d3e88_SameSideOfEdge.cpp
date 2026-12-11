// 0x2D3E88 SameSideOfEdge (p, q, a, b): whether p and q lie on the same side of the edge a-b: the cross products (b - a) x (p - a) and
// (b - a) x (q - a) have a dot product of 0 or more (1, else 0)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D3E88, SameSideOfEdge, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), q = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3);
    const float ax = g.ldf(a), ay = g.ldf(a + 4), az = g.ldf(a + 8);
    const float ex = sub_s(g.ldf(b), ax), ey = sub_s(g.ldf(b + 4), ay), ez = sub_s(g.ldf(b + 8), az);
    const float px = sub_s(g.ldf(p), ax), py = sub_s(g.ldf(p + 4), ay), pz = sub_s(g.ldf(p + 8), az);
    const float c1x = sub_s(mul_s(ey, pz), mul_s(ez, py));
    const float c1y = sub_s(mul_s(ez, px), mul_s(ex, pz));
    const float c1z = sub_s(mul_s(ex, py), mul_s(ey, px));
    const float qx = sub_s(g.ldf(q), ax), qy = sub_s(g.ldf(q + 4), ay), qz = sub_s(g.ldf(q + 8), az);
    const float c2x = sub_s(mul_s(ey, qz), mul_s(ez, qy));
    const float c2y = sub_s(mul_s(ez, qx), mul_s(ex, qz));
    const float c2z = sub_s(mul_s(ex, qy), mul_s(ey, qx));
    const float dot = add_s(add_s(mul_s(c1x, c2x), mul_s(c1y, c2y)), mul_s(c1z, c2z));
    ctx->f[0] = c2y;
    ret(ctx, le_s(0.0f, dot) ? 1 : 0);
}
