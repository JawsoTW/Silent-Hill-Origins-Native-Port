// 0x2ED088 GetFloatProp9C_2ED088 (obj, unused, &out): *out = obj->+0x9C (a float); returns obj, f0 = the value
#include "decomp_d.h"

PS2X_DECOMP(0x2ED088, GetFloatProp9C_2ED088, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x9C);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
