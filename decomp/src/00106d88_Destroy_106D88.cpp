// 0x106D88 Destroy_106D88(obj, flags): a destructor: vtables +0x3C = 0x689938 and +0x34 = 0x689958, the
// message 0x6B46A0 unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)) when func_1FF338 (0x1FF338) finds it,
// func_1FEB08 (0x1FEB08)(0x6B46A0), +0x50 = 0x6899C0, every node of the list at +0x44 {count, head +0x48, tail +0x4C;
// node next +4, prev +8} unlinked from the front and freed (func_2022E0 (0x2022E0)), then the base destructor
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106D88, Destroy_106D88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689938u);
    g.st32(obj + 0x34, 0x689958u);
    if (call(rdram, ctx, runtime, 0x1FF338u, {obj + 0x38, 0x6B46A0u}) != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6B46A0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A0u});
    const uint32_t list = obj + 0x44;
    g.st32(list + 0xC, 0x6899C0u);
    while (g.ld32(list + 4) != 0)
    {
        const uint32_t node = g.ld32(list + 4);
        const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev + 4, next);
        if (g.ld32(node + 4) == 0)
            g.st32(list + 8, g.ld32(node + 8));
        else
            g.st32(g.ld32(node + 4) + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
