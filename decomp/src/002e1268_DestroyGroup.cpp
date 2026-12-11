// 0x2E1268 DestroyGroup (group): takes every node off the ring at group + 0xC (+0 next, +4 prev) and frees it with 0x2E1630(node, prev,
// node); then unlinks group from its own list (+0x14 next, +0x18 prev) and 0x2E1758(group, its old prev, group + 0xC)
#include "decomp_d.h"

PS2X_DECOMP(0x2E1268, DestroyGroup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0), head = group + 0xC;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
    {
        const uint32_t prev = g.ld32(node + 4);
        g.st32(prev, g.ld32(node));
        g.st32(g.ld32(node) + 4, g.ld32(node + 4));
        jal(rdram, ctx, runtime, 0x2E1630u, {node, prev, node});
    }
    const uint32_t prev = g.ld32(group + 0x18);
    g.st32(prev, g.ld32(group + 0x14));
    g.st32(g.ld32(group + 0x14) + 4, g.ld32(group + 0x18));
    jal(rdram, ctx, runtime, 0x2E1758u, {group, prev, head});
    retVoid(ctx);
}
