// 0x178CE0 AddItem_178CE0(obj, item): appends item (not 0, not there yet) to the doubly linked list obj->+0xA4
// {count, head, tail} in a new 12-byte node {item, next, prev} (func_202160 (0x202160)(12)); returns the new count
// (item itself when it was there already)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178CE0, AddItem_178CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), list = obj + 0xA4;
    const uint64_t item = reg64(ctx, 5);
    if (item == 0)
        return retVoid(ctx);
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        if (sext(g.ld32(node)) == item)
        {
            setReg64(ctx, 2, item);
            return retVoid(ctx);
        }
    }
    call(rdram, ctx, runtime, 0x202160u, {0xC});
    const uint32_t node = reg(ctx, 2);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node, static_cast<uint32_t>(item));
    g.st32(node + 8, tail);
    g.st32(node + 4, 0);
    if (tail != 0)
        g.st32(tail + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    const uint32_t count = g.ld32(list) + 1;
    g.st32(list, count);
    ret(ctx, count);
}
