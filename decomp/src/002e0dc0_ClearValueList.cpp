// 0x2E0DC0 ClearValueList (list): takes the nodes off the ring list (+0 next, +4 prev) from the back, giving each back to the pool
// 0x7080E0 (0x2E07A8, a2 = its next, a3 = it), until the list is empty
#include "decomp_d.h"

PS2X_DECOMP(0x2E0DC0, ClearValueList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t list64 = reg64(ctx, 4);
    for (uint32_t node = g.ld32(list + 4); sext(node) != list64; node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 4);
        const uint32_t next = g.ld32(node);
        g.st32(next + 4, prev);
        const uint32_t prevAgain = g.ld32(node + 4);
        g.st32(prevAgain, g.ld32(node));
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x7080E0u, node, next, node});
    }
    retVoid(ctx);
}
