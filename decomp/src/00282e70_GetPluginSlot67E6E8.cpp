// 0x282E70 GetPluginSlot67E6E8(object): the object's plugin word (object + the plugin offset kept at 0x67E6E8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282E70, GetPluginSlot67E6E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E8u);
    setReg(ctx, 3, offset);
    const uint32_t slot = arg(ctx, 0) + offset;
    setReg(ctx, 4, slot);
    return ret(ctx, g.ld32(slot));
}
