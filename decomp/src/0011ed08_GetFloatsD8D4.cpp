// 0x11ED08 GetFloatsD8D4(obj, p, q): *p = the float obj+0xD8, *q = obj+0xD4 (f0 = the first).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11ED08, GetFloatsD8D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const float t1 = g.ldf(obj + 0xD8);
    g.stf(p, t1);
    const float t2 = g.ldf(obj + 0xD4);
    g.stf(q, t2);
    ctx->f[0] = t1;
    retVoid(ctx);
}
