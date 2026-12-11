// 0x283150 CopyPluginSlot67E6E4(dst, src): copies src's plugin word to dst's (both at + the offset kept at
// 0x67E6E4); returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283150, CopyPluginSlot67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x67E6E4u);
    setReg(ctx, 6, offset);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t srcSlot = arg(ctx, 1) + offset, dstSlot = arg(ctx, 0) + offset;
    setReg(ctx, 5, srcSlot);
    setReg(ctx, 4, dstSlot);
    const uint32_t value = g.ld32(srcSlot);
    setReg(ctx, 3, value);
    g.st32(dstSlot, value);
    return retVoid(ctx);
}
