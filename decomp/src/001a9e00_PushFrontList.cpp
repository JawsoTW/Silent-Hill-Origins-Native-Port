// 0x1A9E00 PushFrontList(list, node): puts node first in the list (head +0xC, tail +0x10, count +0x14; node links +4
// next, +8 previous); returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9E00, PushFrontList, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t head = g.ld32(list + 0xC);
    if (head != 0)
    {
        g.st32(head + 8, node);
        g.st32(node + 4, g.ld32(list + 0xC));
    }
    if (g.ld32(list + 0x10) == 0)
        g.st32(list + 0x10, node);
    const uint32_t n = g.ld32(list + 0x14) + 1;
    g.st32(list + 0xC, node);
    g.st32(list + 0x14, n);
    ret(ctx, n);
}
