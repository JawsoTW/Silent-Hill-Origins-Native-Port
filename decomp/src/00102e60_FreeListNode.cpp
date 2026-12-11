// 0x102E60 FreeListNode(pool, key): n = FindInList8 (0x102F10)(pool, key); if found, takes it out of the
// used list pool->+8 (nodes {next +4, prev +8}; pool->+0xC count down) and puts it at the front of the free list
// pool->+0 (pool->+4 and +0x14 counts up); returns the new +4 count, or 0 when not found
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102E60, FreeListNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x102F10u);
    const uint64_t nWhole = reg64(ctx, 2);
    if (nWhole == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t n = static_cast<uint32_t>(nWhole);
    const uint32_t prev = g.ld32(n + 8);
    if (prev != 0)
        g.st32(prev + 4, g.ld32(n + 4));
    const uint32_t next = g.ld32(n + 4);
    if (next != 0)
        g.st32(next + 8, g.ld32(n + 8));
    if (sext(g.ld32(pool + 8)) == nWhole)
        g.st32(pool + 8, g.ld32(n + 4));
    g.st32(pool + 0xC, g.ld32(pool + 0xC) - 1);
    const uint32_t head = g.ld32(pool);
    if (head != 0)
        g.st32(head + 8, n);
    const uint32_t free = g.ld32(pool);
    g.st32(n + 8, 0);
    g.st32(n + 4, free);
    g.st32(pool, n);
    const uint32_t c1 = g.ld32(pool + 4) + 1, c2 = g.ld32(pool + 0x14) + 1;
    g.st32(pool + 4, c1);
    g.st32(pool + 0x14, c2);
    ret(ctx, c1);
}
