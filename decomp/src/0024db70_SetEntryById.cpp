// 0x24DB70 SetEntryById(owner, id, a, b, c): finds the entry with +8 = id in owner's list (+0x10, chained by +0x30),
// sets its +0xC/+0x10/+0x14 = a, b, c and returns its +0; -1 when not found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24DB70, SetEntryById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = arg(ctx, 1);
    for (uint32_t e = g.ld32(arg(ctx, 0) + 0x10); e != 0; e = g.ld32(e + 0x30))
    {
        if (g.ld32(e + 8) != id)
            continue;
        g.st32(e + 0xC, arg(ctx, 2));
        g.st32(e + 0x10, arg(ctx, 3));
        g.st32(e + 0x14, arg(ctx, 4));
        return ret(ctx, g.ld32(e));
    }
    ret(ctx, 0xFFFFFFFFu);
}
