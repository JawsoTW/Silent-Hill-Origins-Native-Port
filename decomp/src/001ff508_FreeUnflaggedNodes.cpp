// 0x1FF508 FreeUnflaggedNodes(node): walks node {+0 next, +4 prev, +8 flag} by next; each node whose flag is 0 is
// unlinked (prev->next = next, next->prev = prev, for the ones that exist) and passed to 0x1FF620.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF508, FreeUnflaggedNodes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // a link may hold any address, special ones included
    for (uint32_t node = arg(ctx, 0); node != 0;)
    {
        const uint32_t flag = g.ld32(node + 8u);
        const uint32_t next = g.ld32(node);
        setReg(ctx, 2, flag);
        if (flag == 0)
        {
            const uint32_t prev = g.ld32(node + 4u);
            setReg(ctx, 2, prev);
            if (prev != 0)
                g.st32(prev, next);
            if (next != 0)
                g.st32(next + 4u, prev);
            call(rdram, ctx, runtime, 0x1FF620u, {node});
        }
        node = next;
        setReg(ctx, 4, node);
    }
    retVoid(ctx);
}
