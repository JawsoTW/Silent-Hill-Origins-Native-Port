// 0x13F548 HandleMessage_13F548(obj, msg): the base handler func_101908 (0x101908)(obj, msg); then the
// message *0x6BF880 -> func_13EEA8 (0x13EEA8)(obj) when +0x380 is 0; the message *0x6BF888 -> when +0x380 is set:
// with the manager at *0x338BC4 set and the item +0x32C having +0x24 set, func_199448 (0x199448)(manager, item) and
// func_199028 (0x199028)(manager, item); func_2D6E18 (0x2D6E18)(obj->+0x328), and +0x380, +0x320, +0x324, +0x328,
// +0x32C = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F548, HandleMessage_13F548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x101908u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6BF880u))
    {
        setReg(ctx, 2, g.ld32(obj + 0x380));
        if (g.ld32(obj + 0x380) == 0)
            call(rdram, ctx, runtime, 0x13EEA8u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6C0000u);
    if (id != g.ld32(0x6BF888u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0x380) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    const uint32_t item = g.ld32(obj + 0x32C);
    setReg(ctx, 5, item); // a1 is loaded before the tests, so func_2D6E18 sees it too
    setReg(ctx, 2, g.ld32(item + 0x24));
    if (mgr != 0 && g.ld32(item + 0x24) != 0)
    {
        call(rdram, ctx, runtime, 0x199448u, {mgr, item});
        call(rdram, ctx, runtime, 0x199028u, {mgr, g.ld32(obj + 0x32C)});
    }
    call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x328)});
    for (const uint32_t at : {0x380u, 0x320u, 0x324u, 0x328u, 0x32Cu})
        g.st32(obj + at, 0);
    retVoid(ctx);
}
