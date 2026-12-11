// 0x2B7CE8 GetHalfB810(value, value2): the 16-bit entry (b & 0xFFFF) of the table at p+0xB810.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B7CE8, GetHalfB810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld16(value + 0xB810 + ((value2 & 0xFFFFu) << 1)));
}
