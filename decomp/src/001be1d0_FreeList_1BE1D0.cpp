// 0x1BE1D0 FreeList_1BE1D0(obj): empties the list at obj+0x2E0 {count, head, tail; nodes +4 next, +8 prev}, unlinking
// and freeing (0x2022E0) the head node each time.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE1D0, FreeList_1BE1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0) + 0x2E0u;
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
