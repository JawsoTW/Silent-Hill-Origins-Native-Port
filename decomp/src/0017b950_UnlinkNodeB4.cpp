// 0x17B950 UnlinkNodeB4(list, node): takes node out of the list of AppendNodeB4; returns node's previous link.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B950, UnlinkNodeB4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t prev = g.ld32(node + 0xB8), next = g.ld32(node + 0xB4);
    if (prev != 0)
        g.st32(prev + 0xB4, next);
    else
        g.st32(list + 0xC, next);
    const uint32_t next2 = g.ld32(node + 0xB4), prev2 = g.ld32(node + 0xB8);
    if (next2 != 0)
        g.st32(next2 + 0xB8, prev2);
    else
        g.st32(list + 0x10, prev2);
    ret(ctx, prev2);
}
