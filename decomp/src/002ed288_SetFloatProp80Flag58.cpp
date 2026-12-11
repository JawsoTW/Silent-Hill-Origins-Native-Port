// 0x2ED288 SetFloatProp80Flag58 (obj, unused, &in): sets flag 0x100 in the halfword obj->+0x58, then obj->+0x80 = *in (float);
// returns obj, f0 = the value
#include "decomp_d.h"

PS2X_DECOMP(0x2ED288, SetFloatProp80Flag58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st16(obj + 0x58, g.ld16(obj + 0x58) | 0x100);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x80, ctx->f[0]);
    ret(ctx, obj);
}
