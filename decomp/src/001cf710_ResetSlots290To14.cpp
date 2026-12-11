// 0x1CF710 ResetSlots290To14(obj): the three words obj+0x290..+0x298 = 14 (last first), +0x288, +0x278, +0x27C = 0.
// v0 = obj+0x28C, as the loop leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF710, ResetSlots290To14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(obj + 0x298 - i * 4, 14);
    g.st32(obj + 0x288, 0);
    g.st32(obj + 0x278, 0);
    g.st32(obj + 0x27C, 0);
    ret(ctx, obj + 0x28C);
}
