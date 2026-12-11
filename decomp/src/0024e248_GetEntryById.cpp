// 0x24E248 GetEntryById(owner, id): +0 of the entry with +8 = id in owner's list (+0x10, chained by +0x30), or -1
// (see SetEntryById).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E248, GetEntryById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = g.ld32(arg(ctx, 0) + 0x10); e != 0; e = g.ld32(e + 0x30))
        if (sext(g.ld32(e + 8)) == reg64(ctx, 5))
            return ret(ctx, g.ld32(e));
    ret(ctx, 0xFFFFFFFFu);
}
