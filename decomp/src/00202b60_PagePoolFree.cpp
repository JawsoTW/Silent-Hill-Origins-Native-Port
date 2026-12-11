// 0x202B60 PagePoolFree(pool, addr): frees a block of the page pool. Blocks in [pool->+0, pool->+4) are in 512-byte
// pages; page entries (8 bytes each, array at pool->+0xC, count at pool->+0x20) point at +4 to the chunk that owns
// the page. The block goes onto the chunk's free list (chunk->+4), the chunk's free count (+0x18) goes up and its
// used count (+0x14) down, and the in-use byte count at 0x5C0280 goes down by the chunk's block size (+8).
// Returns 1, or 0 if addr isn't the pool's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202B60, PagePoolFree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t page = static_cast<int32_t>(addr - lo) / 0x200;
    if (page < 0 || !(page < static_cast<int32_t>(g.ld32(pool + 0x20))))
        return ret(ctx, 0);
    const uint32_t entry = g.ld32(pool + 0xC) + static_cast<uint32_t>(page) * 8;
    if (g.ld32(entry + 4) == 0)
        return ret(ctx, 0);
    g.st32(addr, g.ld32(g.ld32(entry + 4) + 4));
    g.st32(g.ld32(entry + 4) + 4, addr);
    uint32_t c = g.ld32(entry + 4);
    g.st32(c + 0x18, g.ld32(c + 0x18) + 1);
    c = g.ld32(entry + 4);
    g.st32(c + 0x14, g.ld32(c + 0x14) - 1);
    c = g.ld32(entry + 4);
    const uint32_t used = g.ld32(0x5C0280u);
    g.st32(0x5C0280u, used - g.ld32(c + 8));
    ret(ctx, 1);
}
