// 0x22C990 CountTreeLeaves(node, depth): counts the leaves of a 16-way tree. A NULL node counts 0; at depth <= 0 a
// node counts 1; otherwise the sum over its 16 children (the words at node+0x1C..+0x58) at depth - 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22C990, CountTreeLeaves, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t node = arg(ctx, 0);
    const int64_t depth = static_cast<int64_t>(reg64(ctx, 5));
    if (node == 0)
        return ret(ctx, 0);
    if (depth <= 0)
        return ret(ctx, 1);
    const uint32_t childDepth = static_cast<uint32_t>(depth) - 1;
    uint32_t total = 0;
    for (uint32_t i = 0; i < 16; ++i)
        total += call(rdram, ctx, runtime, 0x22C990u, {g.ld32(node + 0x1C + i * 4), childDepth});
    ret(ctx, total);
}
