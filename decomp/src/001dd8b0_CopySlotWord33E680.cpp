// 0x1DD8B0 CopySlotWord33E680(dst, src): with offset = the word at 0x33E680, the word at dst + offset = the word at
// src + offset. Returns dst (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD8B0, CopySlotWord33E680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = g.ld32(0x33E680u);
    g.st32(arg(ctx, 0) + offset, g.ld32(arg(ctx, 1) + offset));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
