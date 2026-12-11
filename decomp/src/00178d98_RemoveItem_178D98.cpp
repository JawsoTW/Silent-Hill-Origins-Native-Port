// 0x178D98 RemoveItem_178D98(obj, item): unlinks the first node {item, next, prev} holding item from the doubly
// linked list obj->+0xA4 {count, head, tail}, frees it (OperatorDelete (0x2022E0)) and counts it off; returns 1
// either way. (The game also keeps item in its stack frame.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178D98, RemoveItem_178D98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0) + 0xA4;
    const uint64_t item = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), static_cast<uint32_t>(item));
    uint32_t node = g.ld32(list + 4);
    while (node != 0 && sext(g.ld32(node)) != item)
        node = g.ld32(node + 4);
    if (node == 0)
        return ret(ctx, 1);
    const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
    g.st32(prev != 0 ? prev + 4 : list + 4, next);
    const uint32_t next2 = g.ld32(node + 4), prev2 = g.ld32(node + 8);
    g.st32(next2 != 0 ? next2 + 8 : list + 8, prev2);
    call(rdram, ctx, runtime, 0x2022E0u, {node});
    g.st32(list, g.ld32(list) - 1);
    ret(ctx, 1);
}
