// 0x21AFA8 PushFrontC(list, node): node+0xC = the old head, head (list+0) = node, count (list+4) + 1; returns 0, or
// -1 when node is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AFA8, PushFrontC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    g.st32(node + 0xC, g.ld32(list));
    g.st32(list, node);
    g.st32(list + 4, g.ld32(list + 4) + 1);
    ret(ctx, 0);
}
