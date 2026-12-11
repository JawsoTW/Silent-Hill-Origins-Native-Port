// 0x1F24F8 AllocEntry32(pool, src): takes a 32-byte entry from pool's free list (+0, next at +0) or else the next
// unused one (pool + 4 + n * 32, n = pool->+0x804 counted up), sets its owner (+0x1C = pool), copies the 12 bytes at
// src to its +4 and pushes it on the pool's used list (+0x2720, next at +0). Returns the entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F24F8, AllocEntry32, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), src = arg(ctx, 1);
    uint32_t e = g.ld32(pool);
    if (e != 0)
        g.st32(pool, g.ld32(e));
    else
    {
        const uint32_t n = g.ld32(pool + 0x804);
        g.st32(pool + 0x804, n + 1);
        e = pool + n * 32 + 4;
    }
    g.st32(e + 0x1C, pool);
    uint8_t buf[12];
    for (uint32_t i = 0; i < 12; ++i)
        buf[i] = g.ld8(src + i);
    for (uint32_t i = 0; i < 12; ++i)
        g.st8(e + 4 + i, buf[i]);
    g.st32(e, g.ld32(pool + 0x2720));
    g.st32(pool + 0x2720, e);
    ret(ctx, e);
}
