// 0x125548 FlagB5CBit13(obj): bit 13 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125548, FlagB5CBit13, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 13u) & 1);
}
