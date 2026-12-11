// 0x202C30 PagePoolBlockSize(pool, addr): the block size (chunk->+8) of the page-pool block at addr (see
// PagePoolFree), or 0 if addr is not in the pool.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202C30, PagePoolBlockSize, ps2x_decomp::Leaf)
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
    ret(ctx, g.ld32(g.ld32(entry + 4) + 8));
}
