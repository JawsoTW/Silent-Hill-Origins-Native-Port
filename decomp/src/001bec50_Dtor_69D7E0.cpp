// 0x1BEC50 Dtor_69D7E0(list, flags): destructor of a linked list {count, tail, head} with its vtable word at +0xC
// (0x69D7E0): unlinks the tail node {prev, next} until the list is empty (the nodes are not freed), then frees the
// list (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BEC50, Dtor_69D7E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xCu, 0x69D7E0u);
    uint32_t node = g.ld32(list + 4u); // v1: the last node unlinked (0 when the list was empty)
    if (node != 0)
    {
        do
        {
            node = g.ld32(list + 4u);
            const uint32_t next = g.ld32(node + 4u);
            const uint32_t prev = g.ld32(node);
            if (next != 0)
                g.st32(next, prev);
            else
                g.st32(list + 4u, prev);
            const uint32_t before = g.ld32(node);
            const uint32_t after = g.ld32(node + 4u);
            if (before != 0)
                g.st32(before + 4u, after);
            else
                g.st32(list + 8u, after);
            setReg(ctx, 6, before);
            g.st32(list, g.ld32(list) - 1u);
        } while (g.ld32(list + 4u) != 0);
    }
    setReg(ctx, 3, node);
    setReg64(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {});
    retVoid(ctx);
}
