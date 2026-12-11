// 0x147258 SetTreeFloats4C(obj): node = obj->+0x54->+0x10->+0; with obj->+0x40 set:
// SetTreeFloat50 (0x2A9DE8)(node, f12 = 0.0); obj->+0x48 is 0: returns 0; else returns
// SetTreeFloat54 (0x2A9D58)(node, f12 = obj->+0x4C (float))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147258, SetTreeFloats4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0x40);
    const uint32_t node = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10));
    if (on != 0)
    {
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x2A9DE8u, {node});
    }
    if (g.ld32(obj + 0x48) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = g.ldf(obj + 0x4C);
    call(rdram, ctx, runtime, 0x2A9D58u, {node});
    retVoid(ctx);
}
