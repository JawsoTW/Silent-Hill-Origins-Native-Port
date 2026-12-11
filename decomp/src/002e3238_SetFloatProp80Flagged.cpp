// 0x2E3238 SetFloatProp80Flagged (obj, unused, &in): obj->+0x80 = *in (float) and flag 0x20 set in obj->+0x88 (the flags read
// before the float store); returns obj, f0 = the value
#include "decomp_d.h"

PS2X_DECOMP(0x2E3238, SetFloatProp80Flagged, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    const uint32_t flags = g.ld32(obj + 0x88);
    g.stf(obj + 0x80, ctx->f[0]);
    g.st32(obj + 0x88, flags | 0x20);
    ret(ctx, obj);
}
