// 0x1F4FD0 FindInTreeOrCreate(node, key, create): node itself when its key (+0x10) is key; otherwise the first
// match 0x1F4EE0(child, key, 0) finds under one of its children (links {+0 child, +4 next} from node+4). When
// nothing matches and create is set, returns 0x1F50E8(node, key, 0, 0, -1) (adds it); else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4FD0, FindInTreeOrCreate, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), key = arg(ctx, 1), create = arg(ctx, 2);
    if (g.ld32(node + 0x10u) == key && node != 0) // (a 0 node "found" counts as not found)
    {
        ret(ctx, node);
        return;
    }
    for (uint32_t link = g.ld32(node + 0x4u); link != 0;)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(link), key, 0u});
        link = g.ld32(link + 0x4u);
        if (found != 0)
        {
            retVoid(ctx); // v0 already holds it
            return;
        }
    }
    if (create == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1F50E8u, {node, key, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
