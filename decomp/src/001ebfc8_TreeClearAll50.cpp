// 0x1EBFC8 TreeClearAll50(node): as 0x1EBF70 but sets (word at node)+0x50 = 0; returns the word at node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EBFC8, TreeClearAll50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    uint32_t c = g.ld32(node + 0x10u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1EBFC8u, {c});
    c = g.ld32(node + 0x14u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1EBFC8u, {c});
    const uint32_t o = g.ld32(node);
    g.st32(o + 0x50u, 0);
    ret(ctx, o);
}
