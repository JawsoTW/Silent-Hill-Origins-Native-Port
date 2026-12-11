// 0x1CDCC8 ResetSlots278To11(obj): the six words obj+0x278..+0x28C = 11 (last first), +0x290..+0x298 = 0. v0 =
// obj+0x274, as the loop leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CDCC8, ResetSlots278To11, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 6; ++i)
        g.st32(obj + 0x28C - i * 4, 11);
    g.st32(obj + 0x298, 0);
    g.st32(obj + 0x294, 0);
    g.st32(obj + 0x290, 0);
    ret(ctx, obj + 0x274);
}
