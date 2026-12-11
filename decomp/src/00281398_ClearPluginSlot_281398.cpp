// 0x281398 ClearPluginSlot(object): zeroes the object's plugin word (object + the plugin offset kept at gp - 0x77E8) and
// returns object (a plugin constructor / destructor, only reached through a pointer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281398, ClearPluginSlot_281398, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E8u);
    setReg(ctx, 3, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
