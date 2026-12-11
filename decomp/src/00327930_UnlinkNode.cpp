// 0x327930 UnlinkNode (node): takes node off a doubly linked list (next at +0, prev at +4; the head pointer at 0x6885A8 when
// node has no prev); clears node->prev; returns next
#include "decomp_d.h"

PS2X_DECOMP(0x327930, UnlinkNode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
    if (prev != 0)
        g.st32(prev, next);
    else
        g.st32(0x6885A8u, next);
    if (next != 0)
        g.st32(next + 4, g.ld32(node + 4));
    g.st32(node + 4, 0);
    ret(ctx, next);
}
