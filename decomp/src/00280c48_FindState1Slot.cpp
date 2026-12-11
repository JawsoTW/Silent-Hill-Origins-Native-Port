// 0x280C48 FindState1Slot(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the +0 word of
// the first whose +0x20 is 1. Quirk of the original: if neither is, it returns the word at address 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280C48, FindState1Slot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t slot = slots + (i << 6);
        if (g.ld32(slot + 0x20) == 1)
            return ret(ctx, g.ld32(slot));
    }
    ret(ctx, g.ld32(0));
}
