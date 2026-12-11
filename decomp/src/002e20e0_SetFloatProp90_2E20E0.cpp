// 0x2E20E0 SetFloatProp90_2E20E0 (obj, unused, &in): obj->+0x90 = *in (a float); returns obj, f0 = the value
#include "decomp_d.h"

PS2X_DECOMP(0x2E20E0, SetFloatProp90_2E20E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x90, ctx->f[0]);
    ret(ctx, obj);
}
