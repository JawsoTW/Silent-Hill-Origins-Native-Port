// 0x22AF48 MoveToListFront(list, node): takes node out of the list it is in (node->+4 = its list; links at node+8:
// next +8, address of the previous link's next field +0xC) and puts it first in list (head link at list+8).
// Returns node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AF48, MoveToListFront, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    if (g.ld32(node + 4) != 0)
    {
        const uint32_t next = g.ld32(node + 8);
        g.st32(g.ld32(node + 0xC), next);
        const uint32_t n = g.ld32(node + 8);
        g.st32(n + 4, g.ld32(node + 0xC));
    }
    g.st32(node + 4, list);
    const uint32_t first = g.ld32(list + 8);
    g.st32(node + 0xC, list + 8);
    g.st32(node + 8, first);
    g.st32(g.ld32(list + 8) + 4, node + 8);
    g.st32(list + 8, node + 8);
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
