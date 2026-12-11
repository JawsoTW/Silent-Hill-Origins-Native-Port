// 0x1BD758 Clear_1BD758(obj): the list at obj+0x1C {count, head, tail} (node: +0 next, +4 prev) gives up and frees
// (0x2022E0) each node from the head; nodes still linked after that are unlinked without freeing; then +0x10 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BD758, Clear_1BD758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t list = obj + 0x1Cu;
    auto unlink = [&](uint32_t node)
    {
        if (g.ld32(node + 4u) != 0)
            g.st32(g.ld32(node + 4u), g.ld32(node));
        else
            g.st32(list + 4u, g.ld32(node));
        if (g.ld32(node) == 0)
            g.st32(list + 8u, g.ld32(node + 4u));
        else
            g.st32(g.ld32(node) + 4u, g.ld32(node + 4u));
        g.st32(list, g.ld32(list) - 1u);
    };
    uint32_t node = g.ld32(list + 4u);
    setReg(ctx, 5, list);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node);
        unlink(node);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        node = next;
    }
    setReg(ctx, 5, list);
    while (g.ld32(list + 4u) != 0)
        unlink(g.ld32(list + 4u));
    setReg(ctx, 2, 0);
    g.st32(obj + 0x10u, 0);
    retVoid(ctx);
}
