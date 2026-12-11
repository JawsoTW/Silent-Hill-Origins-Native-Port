// 0x1B6788 ClearItems_1B6788(obj): SetupChannels_17B250(*0x33870C, 1), obj+0x20 = 0, and every node of the list at
// +0x28C {count, head, tail} (node: +4 next, +8 prev) is unlinked from the head and deleted (0x2022E0). Returns 0.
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

PS2X_DECOMP(0x1B6788, ClearItems_1B6788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x28Cu;
    call(rdram, ctx, runtime, 0x17B250u, {g.ld32(0x33870Cu), 1u});
    g.st32(obj + 0x20u, 0);
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    ret(ctx, 0);
}
