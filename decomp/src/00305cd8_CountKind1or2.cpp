// 0x305CD8 CountKind1or2(obj): t = (obj->+8)->+0x1C->+8 = {count +0, ..., entries +0xC}: the number of 0x24-byte
// entries whose +4 is 1 or 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x305CD8, CountKind1or2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(g.ld32(g.ld32(arg(ctx, 0) + 8) + 0x1C) + 8);
    const uint32_t count = g.ld32(t);
    uint32_t n = 0;
    if (count == 0)
        return ret(ctx, 0);
    uint32_t e = g.ld32(t + 0xC) + 4;
    for (uint32_t i = 0; i < count; ++i, e += 0x24)
        if (!(1u < g.ld32(e) - 1)) // +4 is 1 or 2
            ++n;
    ret(ctx, n);
}
