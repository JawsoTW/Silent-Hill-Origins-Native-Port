// 0x141328 Destruct_141328(obj, x): the destructor body: the vtables 0x690BD0 (+0x3C) and 0x690B88 (+0x34) go
// back in, the list *0x338468 (next at +0xB4) is rebuilt without obj (in reverse order), the count *0x338470 goes UP
// by
// one (as the game has it), +0xB8/+0xC0/+0xC8 are taken off the listener list +0x38 (func_1FEC30 (0x1FEC30)) and
// freed
// (func_1FEB08 (0x1FEB08)); when obj is the first one (*0x33846C) that is cleared and 0x6F8880 taken off too; then
// func_1FEFB0 (0x1FEFB0)(id, 2) for +0xC8, +0xC0, +0xB8 and the base destructor func_13C210 (0x13C210)(obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141328, Destruct_141328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690BD0u);
    g.st32(obj + 0x34, 0x690B88u);
    uint32_t node = g.ld32(0x338468u);
    g.st32(0x338468u, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0xB4);
        if (node != obj)
        {
            g.st32(node + 0xB4, g.ld32(0x338468u));
            g.st32(0x338468u, node);
        }
        node = next;
    }
    g.st32(0x338470u, g.ld32(0x338470u) + 1); // the game adds one here
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xC0});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xC8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xC0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xC8});
    if (g.ld32(0x33846Cu) == obj)
    {
        g.st32(0x33846Cu, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xC8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xC0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB8, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, x});
    retVoid(ctx);
}
