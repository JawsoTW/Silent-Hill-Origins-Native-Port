// 0x125520 FlagB5CBit10(obj): bit 10 of obj+0xB5C (0 or 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125520, FlagB5CBit10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(obj + 0xB5C) >> 10u) & 1);
}
