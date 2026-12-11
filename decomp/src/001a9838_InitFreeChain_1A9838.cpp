// 0x1A9838 InitFreeChain_1A9838(pool): pool {+0 records, +0xC count, +0x14 record size in words}: links all records
// into the free chain (record i's word = 0xFFFF0000 | (i + 1), the last one 0xFFFFFFFF) and the head (+0x10) = 0.
// Returns -1 (v0 unchanged when there are no records). The count and size are read again for each record, as in
// the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9838, InitFreeChain_1A9838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    uint32_t rec = g.ld32(pool);
    if (rec == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld32(pool + 0xCu) - 1u != 0)
    {
        uint64_t i = 0;
        do
        {
            ++i;
            g.st32(rec, static_cast<uint32_t>(i) | 0xFFFF0000u);
            const uint32_t stride = g.ld32(pool + 0x14u) << 2;
            const uint64_t last = sext(g.ld32(pool + 0xCu) - 1u);
            rec += stride;
            if (!(i < last))
                break;
        } while (true);
    }
    g.st32(rec, 0xFFFFFFFFu);
    g.st32(pool + 0x10u, 0);
    ret(ctx, 0xFFFFFFFFu);
}
