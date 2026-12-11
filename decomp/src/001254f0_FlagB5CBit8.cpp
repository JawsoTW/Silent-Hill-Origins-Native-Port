// 0x1254F0 FlagB5CBit8(obj): bit 8 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1254F0, FlagB5CBit8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 8) & 1);
}
