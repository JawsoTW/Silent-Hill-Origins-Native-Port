// 0x1C1780 FreeItems_1C1780(obj): frees (0x2022E0) each item of the list at obj+0x314 {count, head, tail; nodes {item,
// next, prev}}, then unlinks and frees each node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1780, FreeItems_1C1780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t node = g.ld32(obj + 0x318u); node != 0; node = g.ld32(node + 4u))
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node)});
    const uint32_t list = obj + 0x314u;
    while (const uint32_t node = g.ld32(list + 4u))
    {
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
        if (prev != 0)
            g.st32(prev + 4u, next);
        else
            g.st32(list + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
        if (next2 != 0)
            g.st32(next2 + 8u, prev2);
        else
            g.st32(list + 8u, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
    ret(ctx, 0);
}
