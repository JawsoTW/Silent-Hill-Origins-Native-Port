// 0x13F420 Destroy_13F420(obj, flags): a destructor: vtables +0x3C = 0x690248, +0x48 = 0x690128, +0x84 =
// 0x6900E8, +0x34 = 0x690268; when +0x380 is set: with the manager at *0x338BC4 set and the item +0x32C having +0x24
// set, func_199448 (0x199448)(manager, item) and func_199028 (0x199028)(manager, item); func_2D6E18 (0x2D6E18)(obj->
// +0x328), and +0x320 .. +0x32C, +0x380 = 0; then the messages 0x6BF880 and 0x6BF888 unregistered from obj + 0x38
// (func_1FEC30 (0x1FEC30)) and the base destructor func_100340 (0x100340)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F420, Destroy_13F420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690248u);
    g.st32(obj + 0x48, 0x690128u);
    g.st32(obj + 0x84, 0x6900E8u);
    g.st32(obj + 0x34, 0x690268u);
    setReg(ctx, 6, 0x690268u); // a2/a3 still hold a vtable and +0x380 at the calls, as in the game
    setReg(ctx, 7, g.ld32(obj + 0x380));
    if (g.ld32(obj + 0x380) != 0)
    {
        const uint32_t mgr = g.ld32(0x338BC4u);
        const uint32_t item = g.ld32(obj + 0x32C);
        setReg(ctx, 5, item); // a1 is loaded before the tests, so func_2D6E18 sees it too
        if (mgr != 0 && g.ld32(item + 0x24) != 0)
        {
            call(rdram, ctx, runtime, 0x199448u, {mgr, item});
            call(rdram, ctx, runtime, 0x199028u, {mgr, g.ld32(obj + 0x32C)});
        }
        call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0x328)});
        for (const uint32_t at : {0x320u, 0x324u, 0x328u, 0x32Cu, 0x380u})
            g.st32(obj + at, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF888u});
    call(rdram, ctx, runtime, 0x100340u, {obj, flags});
    retVoid(ctx);
}
