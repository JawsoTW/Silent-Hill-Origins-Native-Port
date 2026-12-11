// 0x203278 PoolBlockSize(pool, addr): the size of the small-pool block at addr (see PoolFree: hash buckets of 8 KB,
// entries {next +0, size +4, address +8}), or 0 if addr is not a block of the pool.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203278, PoolBlockSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), addr = arg(ctx, 1);
    const uint32_t lo = g.ld32(pool);
    if (addr < lo || !(addr < g.ld32(pool + 4)))
        return ret(ctx, 0);
    const int32_t off = static_cast<int32_t>(addr - lo);
    for (uint32_t e = g.ld32(g.ld32(pool + 0x10) + static_cast<uint32_t>(off / 0x2000) * 4); e != 0; e = g.ld32(e))
        if (g.ld32(e + 8) == addr)
            return ret(ctx, g.ld32(e + 4));
    ret(ctx, 0);
}
