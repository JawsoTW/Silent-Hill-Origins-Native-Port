// 0x11CA68 GetRange5AndFloat44(obj, p, q): *p = 5.0, *q = the float +0x44 of obj->+0x40 (f0); returns obj->+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11CA68, GetRange5AndFloat44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    g.stf(p, 5.0f);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const float t2 = g.ldf(t1 + 0x44);
    g.stf(q, t2);
    ctx->f[0] = t2;
    ret(ctx, t1);
}
