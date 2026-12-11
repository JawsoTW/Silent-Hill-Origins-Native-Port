// 0x14F220 CopyFloatTo94(obj, p): copies the float at p to obj+0x94; returns it in f0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F220, CopyFloatTo94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = g.ldf(p);
    g.stf(obj + 0x94, t1);
    ctx->f[0] = t1;
    retVoid(ctx);
}
