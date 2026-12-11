// 0x2B4390 ExtendBox (box, p): grows box (max corner +0, min corner +0x10) to take in point p: per axis, below the min sets
// the min, else above the max sets the max. f0 = the last corner value read (min z, or max z when p.z isn't below
// the min)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B4390, ExtendBox, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), p = arg(ctx, 1);
    for (uint32_t axis = 0; axis < 0xC; axis += 4)
    {
        const float v = g.ldf(p + axis);
        const float lo = g.ldf(box + 0x10 + axis);
        ctx->f[0] = lo;
        if (lt_s(v, lo))
        {
            g.stf(box + 0x10 + axis, v);
            continue;
        }
        const float hi = g.ldf(box + axis);
        ctx->f[0] = hi;
        if (lt_s(hi, v))
            g.stf(box + axis, v);
    }
    retVoid(ctx);
}
