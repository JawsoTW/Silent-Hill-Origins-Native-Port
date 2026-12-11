// 0x2A82F0 GetSupportPoint (obj, dir, out): out[i] = obj->size[i] (+0x40..), negated where dir[i] < 0; returns out, f0 = dir.z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2A82F0, GetSupportPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2);
    for (uint32_t i = 0; i < 3; ++i)
    {
        const float d = g.ldf(dir + 4 * i);
        float half = g.ldf(obj + 0x40 + 4 * i);
        if (lt_s(d, 0.0f))
            half = neg_s(half);
        g.stf(out + 4 * i, half);
        ctx->f[0] = d;
    }
    ret(ctx, out);
}
