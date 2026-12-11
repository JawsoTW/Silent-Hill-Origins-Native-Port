// 0x1DFB38 CopySlotWord33E6D0(dst, src): with offset = the word at 0x33E6D0, the word at dst + offset = the word at
// src + offset. Returns dst (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFB38, CopySlotWord33E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x33E6D0u);
    g.st32(arg(ctx, 0) + offset, g.ld32(arg(ctx, 1) + offset));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
