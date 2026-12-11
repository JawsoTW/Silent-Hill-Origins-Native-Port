// 0x14F208 ClearFieldD8IfMatch(obj, value): obj+0xD8 = 0 if it is value (whole register compared); returns the old
// +0xD8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F208, ClearFieldD8IfMatch, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 0xD8);
    if (sext(old) == reg64(ctx, 5))
        g.st32(obj + 0xD8, 0);
    ret(ctx, old);
}
