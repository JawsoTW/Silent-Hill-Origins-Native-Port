// 0x17B918 AppendNodeB4(list, node): puts node at the end of the list (head +0xC, tail +0x10; node links +0xB4 next,
// +0xB8 previous), list+8 = node; returns the old tail (0 when the list was empty).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B918, AppendNodeB4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    const uint32_t head = g.ld32(list + 0xC);
    g.st32(list + 8, node);
    uint32_t v0 = head;
    if (head == 0)
    {
        g.st32(list + 0xC, node);
        g.st32(node + 0xB8, 0);
    }
    else
    {
        v0 = g.ld32(list + 0x10);
        g.st32(v0 + 0xB4, node);
        g.st32(node + 0xB8, g.ld32(list + 0x10));
    }
    g.st32(list + 0x10, node);
    g.st32(node + 0xB4, 0);
    ret(ctx, v0);
}
