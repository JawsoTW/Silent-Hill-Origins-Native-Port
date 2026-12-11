// 0x2ED078 SetFloatProp9C_2ED078 (obj, unused, &in): obj->+0x9C = *in (a float); returns obj, f0 = the value
#include "decomp_d.h"

PS2X_DECOMP(0x2ED078, SetFloatProp9C_2ED078, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x9C, ctx->f[0]);
    ret(ctx, obj);
}
