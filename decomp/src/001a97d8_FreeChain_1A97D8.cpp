// 0x1A97D8 FreeChain_1A97D8(pool, first): puts the chain of records starting at id *first (u16; each record's u16 at
// +2 is the next id, 0xFFFF ends it) back on the pool's free list: pool {+0 records, +0x10 free head, +0x14 record
// size in words, +0x18 used count}; each freed record's word becomes 0xFFFF0000 | old free head, the head becomes its
// id and the count goes down. v0 is left as the last count (0xFFFF when the chain is empty), as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A97D8, FreeChain_1A97D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEnd = 0xFFFFu;
    const uint32_t pool = arg(ctx, 0);
    uint32_t id = g.ld16(arg(ctx, 1));
    uint32_t v0 = kEnd;
    while (id != kEnd)
    {
        const uint32_t rec = g.ld32(pool) + ((id * g.ld32(pool + 0x14u)) << 2);
        const uint32_t next = g.ld16(rec + 2u);
        g.st32(rec, 0xFFFF0000u);
        g.st32(rec, g.ld32(pool + 0x10u) | 0xFFFF0000u);
        g.st32(pool + 0x10u, id);
        v0 = g.ld32(pool + 0x18u) - 1u;
        g.st32(pool + 0x18u, v0);
        id = next;
    }
    ret(ctx, v0);
}
