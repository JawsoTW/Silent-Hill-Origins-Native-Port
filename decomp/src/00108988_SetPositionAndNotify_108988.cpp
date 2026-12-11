// 0x108988 SetPositionAndNotify_108988(obj, float x, float y): obj->+0x2C = x, obj->+0x30 = y, then
// func_1B29C8 (0x1B29C8)(the object at 0x339168, 1, 1); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108988, SetPositionAndNotify_108988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    g.stf(obj + 0x30, ctx->f[13]);
    g.stf(obj + 0x2C, ctx->f[12]);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 1});
    retVoid(ctx);
}
