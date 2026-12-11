// 0x199448 FreeNodeFor(pool, item): clears bit 0x40 of item->+8; finds the first node for item in the
// used list pool->+0x20 (nodes {item +0, next +8, prev +0xC}, item compared as a whole 64-bit register), takes it out
// (pool->+0x24 count down) and puts it at the front of the free list pool->+0x18 (pool->+0x1C and +0x2C counts up);
// returns the new +0x1C count, or what the walk left in v0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199448, FreeNodeFor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    g.st32(item + 8, g.ld32(item + 8) & 0xFFFFFFBFu);
    uint32_t v0 = 0xFFFFFFBFu;
    for (uint32_t n = g.ld32(pool + 0x20); n != 0;)
    {
        v0 = g.ld32(n);
        if (sext(v0) != item64)
        {
            n = g.ld32(n + 8);
            continue;
        }
        const uint32_t prev = g.ld32(n + 0xC);
        if (prev != 0)
            g.st32(prev + 8, g.ld32(n + 8));
        const uint32_t next = g.ld32(n + 8);
        if (next != 0)
            g.st32(next + 0xC, g.ld32(n + 0xC));
        if (g.ld32(pool + 0x20) == n)
            g.st32(pool + 0x20, g.ld32(n + 8));
        g.st32(pool + 0x24, g.ld32(pool + 0x24) - 1);
        const uint32_t head = g.ld32(pool + 0x18);
        if (head != 0)
            g.st32(head + 0xC, n);
        const uint32_t free = g.ld32(pool + 0x18);
        g.st32(n + 0xC, 0);
        g.st32(n + 8, free);
        g.st32(pool + 0x18, n);
        const uint32_t c1 = g.ld32(pool + 0x1C) + 1, c2 = g.ld32(pool + 0x2C) + 1;
        g.st32(pool + 0x1C, c1);
        g.st32(pool + 0x2C, c2);
        v0 = c1;
        break;
    }
    ret(ctx, v0);
}
