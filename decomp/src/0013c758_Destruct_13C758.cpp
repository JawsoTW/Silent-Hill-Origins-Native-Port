// 0x13C758 Destruct_13C758(obj, x): the destructor body: the vtables 0x68F9F8 (+0x3C), 0x68F810 (+0x48),
// 0x68F9B8 (+0x84) and 0x68F930 (+0x34) go back in, +0xD8 and +0xE0 are taken off the listener list +0x38
// (func_1FEC30
// (0x1FEC30)) and freed (func_1FEB08 (0x1FEB08)), so are the listeners 0x6BF880, 0x6F8880 and 0x6BF888; obj is
// unlinked
// from the list *0x338420 (next at +0x18C; the game assumes it is in there), func_13D530 (0x13D530)(obj), func_1FEFB0
// (0x1FEFB0)(id, 2) for +0xE0 and +0xD8, then the base destructor func_13B858 (0x13B858)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C758, Destruct_13C758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68F9F8u);
    g.st32(obj + 0x48, 0x68F810u);
    g.st32(obj + 0x84, 0x68F9B8u);
    g.st32(obj + 0x34, 0x68F930u);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE0});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BF880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6BF888u});
    if (g.ld32(0x338420u) == obj)
        g.st32(0x338420u, g.ld32(obj + 0x18C));
    else
    {
        uint32_t prev = g.ld32(0x338420u);
        while (g.ld32(prev + 0x18C) != obj)
            prev = g.ld32(prev + 0x18C);
        g.st32(prev + 0x18C, g.ld32(obj + 0x18C));
    }
    call(rdram, ctx, runtime, 0x13D530u, {obj});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xD8, 2});
    call(rdram, ctx, runtime, 0x13B858u, {obj, x});
    retVoid(ctx);
}
