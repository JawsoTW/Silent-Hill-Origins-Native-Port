// 0x1C0FE8 Dtor_69DD20(list, flags): destructor of a linked list {count, tail, head} with its vtable word at +0xC
// (0x69DD20): unlinks and frees (0x2022E0) the tail node {?, prev, next} until the list is empty, then frees the
// list itself when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C0FE8, Dtor_69DD20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    setReg(ctx, 2, 0x69DD20u);
    g.st32(list + 0xCu, 0x69DD20u);
    const uint32_t tail = g.ld32(list + 4u);
    if (tail == 0)
        setReg(ctx, 3, tail);
    else
    {
        do
        {
            const uint32_t node = g.ld32(list + 4u);
            const uint32_t next = g.ld32(node + 8u);
            const uint32_t prev = g.ld32(node + 4u);
            if (next != 0)
                g.st32(next + 4u, prev);
            else
                g.st32(list + 4u, prev);
            const uint32_t before = g.ld32(node + 4u);
            const uint32_t after = g.ld32(node + 8u);
            if (before != 0)
                g.st32(before + 8u, after);
            else
                g.st32(list + 8u, after);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1u);
        } while (g.ld32(list + 4u) != 0);
    }
    setReg64(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
