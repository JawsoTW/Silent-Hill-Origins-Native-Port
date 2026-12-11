// 0x281550 PluginCopyFlag(dst, src): plugin copy callback: when src's plugin word (src + the offset at gp - 0x77E0) is
// set, dst's plugin word becomes 1; returns dst (only reached through a pointer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281550, PluginCopyFlag_281550, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    const uint32_t srcSlot = arg(ctx, 1) + offset, dstSlot = arg(ctx, 0) + offset;
    setReg(ctx, 5, srcSlot);
    setReg(ctx, 6, dstSlot);
    const uint32_t value = g.ld32(srcSlot);
    setReg(ctx, 3, value);
    if (value != 0)
        g.st32(dstSlot, 1);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
