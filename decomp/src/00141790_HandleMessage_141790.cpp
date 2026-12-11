// 0x141790 HandleMessage_141790(obj, msg): for the message at *0x6F8880 first func_141818 (0x141818)(obj,
// msg) with the float at msg->+4->+8; then by the id *msg: obj->+0xB8 -> +0xD0 = 1, obj->+0xC0 -> +0xD0 = 0,
// obj->+0xC8 -> +0xD0 flips between 0 and 1 (returns 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141790, HandleMessage_141790, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        call(rdram, ctx, runtime, 0x141818u, {obj, msg});
    }
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xB8))
    {
        g.st32(obj + 0xD0, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xC0));
    if (id == g.ld32(obj + 0xC0))
    {
        g.st32(obj + 0xD0, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xC8));
    if (id != g.ld32(obj + 0xC8))
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0xD0, g.ld32(obj + 0xD0) == 0 ? 1u : 0u);
    ret(ctx, 1);
}
