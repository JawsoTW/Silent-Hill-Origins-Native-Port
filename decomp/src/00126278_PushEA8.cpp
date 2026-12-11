// 0x126278 PushEA8(obj, value): appends value to the 8-word list at obj+0xE88 (count at +0xEA8) unless it is full.
// Returns the slot address, or count * 4 when full.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126278, PushEA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xEA8);
    if (n >= 8u)
        return ret(ctx, n << 2);
    g.st32(obj + 0xEA8, n + 1);
    g.st32(obj + (n << 2) + 0xE88, arg(ctx, 1));
    ret(ctx, obj + (n << 2));
}
