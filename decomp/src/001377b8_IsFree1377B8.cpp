// 0x1377B8 IsFree1377B8(obj): 1 if none of obj's busy flags is set (+0x1A34, +0x1A58, +0x1B80, bit 2 of +0xB5C,
// +0x18D8) and +0x153C is 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1377B8, IsFree1377B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    if (g.ld32(o + 0x1A34) || g.ld32(o + 0x1A58) || g.ld32(o + 0x1B80) || ((g.ld32(o + 0xB5C) >> 2) & 1u) ||
        g.ld32(o + 0x18D8))
        return ret(ctx, 0);
    ret(ctx, g.ld32(o + 0x153C) == 0 ? 1u : 0u);
}
