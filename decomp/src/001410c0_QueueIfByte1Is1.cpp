// 0x1410C0 QueueIfByte1Is1(obj): when byte +1 of obj is 1 and the count at 0x338428 is below 5 (signed), stores obj
// in the next 20-byte slot of 0x734FE0 and returns the new count; else returns 0 (count full) or that byte.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1410C0, QueueIfByte1Is1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint8_t b = g.ld8(obj + 1);
    if (b != 1)
        return ret(ctx, b);
    const uint32_t n = g.ld32(0x338428u);
    if (!(static_cast<int32_t>(n) < 5))
        return ret(ctx, 0);
    g.st32(0x338428u, n + 1);
    g.st32(n * 20u + 0x734FE0u, obj);
    ret(ctx, n + 1);
}
