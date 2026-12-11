// 0x1DCC38 GetEntry14(off): the word +0x14 of the entry at off + the base held at 0x33E664; 0 for off = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCC38, GetEntry14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(off + g.ld32(0x33E664u) + 0x14));
}
