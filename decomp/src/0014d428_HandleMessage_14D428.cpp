// 0x14D428 HandleMessage_14D428(obj, msg): for the message at *0x6F8908: each set item of the obj->+0x158 at
// obj + 0x15C gets func_104320 (0x104320)(item, 3) and is cleared, then obj->+0x158 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D428, HandleMessage_14D428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 6, g.ld32(msg)); // a2 holds the message id at the calls
    if (g.ld32(msg) != g.ld32(0x6F8908u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x158));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x158)); ++i)
    {
        const uint32_t at = obj + 0x15C + static_cast<uint32_t>(i) * 4;
        if (g.ld32(at) != 0)
            call(rdram, ctx, runtime, 0x104320u, {g.ld32(at), 3});
        g.st32(at, 0);
        setReg(ctx, 2, 0);
    }
    g.st32(obj + 0x158, 0);
    retVoid(ctx);
}
