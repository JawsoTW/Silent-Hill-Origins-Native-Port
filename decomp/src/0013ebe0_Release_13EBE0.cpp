// 0x13EBE0 Release_13EBE0(obj): when obj->+0x1C4 is set: the items +0xF8 and +0x158 get +0x28 = 0 and,
// with the manager at *0x338BC4 set, func_199448 (0x199448)(manager, item) and func_199028 (0x199028)(manager, item);
// then func_2D6E18 (0x2D6E18) on +0xF4 and +0x154, and +0x1C4, +0xEC, +0x14C, +0xF0, +0x150, +0xF4, +0x154, +0xF8,
// +0x158 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EBE0, Release_13EBE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0x1C4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t mgr = g.ld32(0x338BC4u);
    for (const uint32_t at : {0xF8u, 0x158u})
    {
        g.st32(g.ld32(obj + at) + 0x28, 0);
        if (mgr != 0)
        {
            call(rdram, ctx, runtime, 0x199448u, {mgr, g.ld32(obj + at)});
            call(rdram, ctx, runtime, 0x199028u, {mgr, g.ld32(obj + at)});
        }
    }
    call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0xF4)});
    call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x154)});
    for (const uint32_t at : {0x1C4u, 0xECu, 0x14Cu, 0xF0u, 0x150u, 0xF4u, 0x154u, 0xF8u, 0x158u})
        g.st32(obj + at, 0);
    retVoid(ctx);
}
