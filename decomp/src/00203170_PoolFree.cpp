// 0x203170 PoolFree(pool, addr): frees a block of the small-block pool. Blocks in [pool->+0, pool->+4) are found
// through hash buckets of 8 KB (array at pool->+0x10; entries: next +0, size +4, address +8). The entry is unlinked,
// the block goes onto the free list for its size (pool + 0x18 + size / 16 * 4) and the entry onto the spare list at
// pool->+0xC; the in-use byte count at 0x5C0284 goes down. pool->+0x11C counts calls. Returns 1, or 0 if not found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203170, PoolFree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t off = static_cast<int32_t>(addr - lo);
    const uint32_t calls = g.ld32(pool + 0x11C) + 1;
    const uint32_t buckets = g.ld32(pool + 0x10);
    g.st32(pool + 0x11C, calls);
    const uint32_t bucket = buckets + static_cast<uint32_t>(off / 0x2000) * 4;
    uint32_t prev = 0;
    for (uint32_t e = g.ld32(bucket); e != 0; prev = e, e = g.ld32(e))
    {
        if (g.ld32(e + 8) != addr)
            continue;
        const int32_t size = static_cast<int32_t>(g.ld32(e + 4));
        const uint32_t freeList = pool + static_cast<uint32_t>(size / 16) * 4 + 0x18;
        if (prev != 0)
            g.st32(prev, g.ld32(g.ld32(prev)));
        else
            g.st32(bucket, g.ld32(g.ld32(bucket)));
        const uint32_t oldFree = g.ld32(freeList);
        const uint32_t block = g.ld32(e + 8);
        g.st32(block, oldFree);
        g.st32(freeList, block);
        g.st32(e, g.ld32(pool + 0xC));
        g.st32(pool + 0xC, e);
        const uint32_t sz = g.ld32(e + 4);
        g.st32(0x5C0284u, g.ld32(0x5C0284u) - sz);
        return ret(ctx, 1);
    }
    ret(ctx, 0);
}
