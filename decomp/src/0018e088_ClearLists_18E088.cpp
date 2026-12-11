// 0x18E088 ClearLists_18E088(obj): clears +0x6C..+0x78, +0xD4 and +0xD8, then empties the six lists {count, head,
// tail} at +0xC, +0x1C, +0x2C, +0x3C, +0x4C and +0x5C (nodes {data, next +4, prev +8}): first every node's data is
// freed, then the nodes are unlinked from the head one by one and freed, counting down (OperatorDelete 0x2022E0).
// Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18E088, ClearLists_18E088, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t free = 0x2022E0u; // OperatorDelete

    for (uint32_t off : {0x6Cu, 0x70u, 0x74u, 0x78u, 0xD4u, 0xD8u})
        g.st32(obj + off, 0);
    for (uint32_t list = obj + 0xC; list <= obj + 0x5C; list += 0x10)
    {
        // the data
        for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
            if (const uint32_t data = g.ld32(node); data != 0)
                call(rdram, ctx, runtime, free, {data});
        // the nodes
        while (const uint32_t node = g.ld32(list + 4))
        {
            const uint32_t prev = g.ld32(node + 8);
            const uint32_t next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, free, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    }
    ret(ctx, 0);
}
