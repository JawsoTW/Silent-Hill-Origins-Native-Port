// 0x1C1348 Call1B40B8_2DC(obj, v f12): 1 when 0x1B40B8(obj+0x2DC, obj+0x2D0, v, 0.7, float obj+0x2D8, float
// obj+0x2D4) returns non-zero, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1348, Call1B40B8_2DC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[13] = asFloat(0x3F333333u);
    ctx->f[14] = g.ldf(obj + 0x2D8u);
    ctx->f[15] = g.ldf(obj + 0x2D4u);
    call(rdram, ctx, runtime, 0x1B40B8u, {obj + 0x2DCu, obj + 0x2D0u});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
