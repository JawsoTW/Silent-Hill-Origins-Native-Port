// 0x2A8260 SetVector40 (obj, v): obj->+0x40..+0x48 = v (3 floats, each read just before its store); f0 = v.z, v0 untouched
#include "decomp_d.h"

PS2X_DECOMP(0x2A8260, SetVector40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.stf(obj + 0x40, g.ldf(v));
    g.stf(obj + 0x44, g.ldf(v + 4));
    ctx->f[0] = g.ldf(v + 8);
    g.stf(obj + 0x48, ctx->f[0]);
    retVoid(ctx);
}
