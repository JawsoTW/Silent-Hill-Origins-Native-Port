// 0x2A8B38 Init6AE3B8WithXY (obj, x f12, y f13): 0x2AA1C8(obj, 0x6AE3B8), then the two floats into obj
// (f13 at +0x40, f12 at +0x4C; +0x44 and +0x48 = 0.0, f0 = 0.0); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2A8B38, Init6AE3B8WithXY, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f12 = ctx->f[12], f13 = ctx->f[13];
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE3B8u});
    g.stf(obj + 0x40, f13);
    g.stf(obj + 0x4C, f12);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    ctx->f[0] = 0.0f;
    ret(ctx, obj);
}
