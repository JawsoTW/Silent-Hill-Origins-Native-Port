// 0x310F90 Init6B1028WithXY (obj, x f12, y f13): 0x2AA1C8(obj, 0x6B1028), then the two floats into obj
// (f12 at +0x44, f13 at +0x40); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x310F90, Init6B1028WithXY, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f12 = ctx->f[12], f13 = ctx->f[13];
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6B1028u});
    g.stf(obj + 0x44, f12);
    g.stf(obj + 0x40, f13);
    ret(ctx, obj);
}
