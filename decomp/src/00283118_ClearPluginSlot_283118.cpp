// 0x283118 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at 0x67E6E4) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283118, ClearPluginSlot_283118, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E4u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
