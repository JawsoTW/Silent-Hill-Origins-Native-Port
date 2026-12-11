// 0x283130 ClearPluginSlotIfSet67E6E4(object): zeroes the plugin word (object + the offset kept at 0x67E6E4) when it
// isn't already 0; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283130, ClearPluginSlotIfSet67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(0x67E6E4u);
    setReg(ctx, 3, slot);
    if (g.ld32(slot) != 0)
        g.st32(slot, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
