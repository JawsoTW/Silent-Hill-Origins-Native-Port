// 0x1B8168 DestroyList_1B8168(list, free): list {count, head, tail, vtable}: vtable 0x69CD58 at +0xC; every node
// (+4 next, +8 prev) is unlinked from the head and deleted (0x2022E0); with bit 0 of free the list itself is
// deleted. Returns 0, or what the delete returns. (The funcs2 entry 0x1B8160 starts with the previous function's
// last two instructions.)
#include "ps2x_decomp.h"

namespace
{
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B8168, DestroyList_1B8168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t list = arg(ctx, 0), free = arg(ctx, 1);
    g.st32(list + 0xCu, 0x69CD58u);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if ((free & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
