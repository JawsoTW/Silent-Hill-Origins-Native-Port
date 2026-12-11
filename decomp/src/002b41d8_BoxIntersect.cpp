// 0x2B41D8 BoxIntersect (out, a, b): the overlap of boxes a and b: min corner (+0x10) = max.s of theirs, max corner (+0) = min.s
// of theirs, a's value first, one field at a time (out may be a or b). f0 = the new max z, v0 = a + 0x10
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B41D8, BoxIntersect, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(out + 0x10 + i, max_s(g.ldf(a + 0x10 + i), g.ldf(b + 0x10 + i)));
    float m = 0;
    for (uint32_t i = 0; i < 0xC; i += 4)
    {
        m = min_s(g.ldf(a + i), g.ldf(b + i));
        g.stf(out + i, m);
    }
    ctx->f[0] = m;
    ret(ctx, a + 0x10);
}
