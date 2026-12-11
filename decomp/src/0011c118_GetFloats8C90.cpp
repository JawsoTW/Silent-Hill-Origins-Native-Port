// 0x11C118 GetFloats8C90(obj, p, q): *p = the float obj+0x8C, *q = obj+0x90 (f0 = the first).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11C118, GetFloats8C90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const float t1 = g.ldf(obj + 0x8C);
    g.stf(p, t1);
    const float t2 = g.ldf(obj + 0x90);
    g.stf(q, t2);
    ctx->f[0] = t1;
    retVoid(ctx);
}
