// 0x198C60 TakeFreeNode(pool, owner, kind): takes the first node of the pool's free list (+0x18 head, +0x1C count;
// nodes doubly linked: next +8, prev +0xC) and puts it on the used list (+0x20 head, +0x24 count): at the front when
// *kind == 1, else second (after the current head). pool->+0x2C goes down by 1. The node gets {owner, kind} at +0 /
// +4 and owner->+8 gets flag 0x40 (returned: owner's new flags). An empty free list: {owner, kind} go to address 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198C60, TakeFreeNode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), owner = arg(ctx, 1), kind = arg(ctx, 2);
    const bool front = g.ld32(kind) == 1;
    const uint32_t n = g.ld32(pool + 0x18);
    if (n != 0)
    {
        // unlink n from the free list
        uint32_t prev = g.ld32(n + 0xC);
        if (prev != 0)
            g.st32(prev + 8, g.ld32(n + 8));
        const uint32_t next = g.ld32(n + 8);
        if (next != 0)
            g.st32(next + 0xC, g.ld32(n + 0xC));
        if (g.ld32(pool + 0x18) == n)
            g.st32(pool + 0x18, g.ld32(n + 8));
        g.st32(pool + 0x1C, g.ld32(pool + 0x1C) - 1);
        // link it into the used list
        const uint32_t head = g.ld32(pool + 0x20);
        if (front)
        {
            if (head != 0)
                g.st32(head + 0xC, n);
            const uint32_t h = g.ld32(pool + 0x20);
            g.st32(n + 0xC, 0);
            g.st32(n + 8, h);
            g.st32(pool + 0x20, n);
        }
        else if (head == 0)
        {
            g.st32(n + 8, 0);
            g.st32(n + 0xC, 0);
            g.st32(pool + 0x20, n);
        }
        else
        {
            g.st32(n + 8, g.ld32(head + 8));
            g.st32(n + 0xC, g.ld32(pool + 0x20));
            const uint32_t after = g.ld32(g.ld32(pool + 0x20) + 8);
            if (after != 0)
                g.st32(after + 0xC, n);
            g.st32(g.ld32(pool + 0x20) + 8, n);
        }
        g.st32(pool + 0x24, g.ld32(pool + 0x24) + 1);
        g.st32(pool + 0x2C, g.ld32(pool + 0x2C) - 1);
    }
    g.st32(n + 4, kind);
    g.st32(n, owner);
    const uint32_t flags = g.ld32(owner + 8) | 0x40u;
    g.st32(owner + 8, flags);
    ret(ctx, flags);
}
