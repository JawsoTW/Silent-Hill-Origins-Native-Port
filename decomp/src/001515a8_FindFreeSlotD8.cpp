// 0x1515A8 FindFreeSlotD8(obj): the index of the first of 48 0xD8-byte entries (from obj+0x54) whose first word is 0,
// or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1515A8, FindFreeSlotD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < 48u; ++i)
        if (g.ld32(obj + 0x54 + i * 0xD8u) == 0)
            return ret(ctx, i);
    ret(ctx, 0xFFFFFFFFu);
}
