// 0x328120 CallAndFreeNode (a0, a1, a2, node): r = node->fn (+8)((node << 4) | (a0 & 0xFE) | 1, a1, a2, node->+0xC); when r is 0
// puts node back on the free list at 0x72FB40 and returns -1; else r
#include "decomp_d.h"

PS2X_DECOMP(0x328120, CallAndFreeNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 3);
    const uint32_t tag = (node << 4) | (arg(ctx, 0) & 0xFEu) | 1u;
    jal(rdram, ctx, runtime, g.ld32(node + 8), {tag, arg(ctx, 1), arg(ctx, 2), g.ld32(node + 0xC)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t head = g.ld32(0x72FB40u);
    g.st32(0x72FB40u, node);
    g.st32(node, head);
    g.st32(node + 4, 0);
    ret(ctx, 0xFFFFFFFFu);
}
