// 0x1EBF70 TreeMarkAll50(node): for the children at node+0x10 and node+0x14 (if set) the same, recursively; then
// (word at node)+0x50 = 1. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EBF70, TreeMarkAll50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    uint32_t c = g.ld32(node + 0x10u);
    if (c != 0)
    {
        call(rdram, ctx, runtime, 0x1EBF70u, {c});
    }
    c = g.ld32(node + 0x14u);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1EBF70u, {c});
    g.st32(g.ld32(node) + 0x50u, 1);
    ret(ctx, 1);
}
