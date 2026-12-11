// 0x21BFA8 HeapTotal(heap): the sum of the sizes (+4) of the blocks on the list at heap+0xC (chained by +0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21BFA8, HeapTotal, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t total = 0;
    for (uint32_t b = g.ld32(arg(ctx, 0) + 0xC); b != 0;)
    {
        const uint32_t size = g.ld32(b + 4);
        b = g.ld32(b);
        total += size;
    }
    ret(ctx, total);
}
