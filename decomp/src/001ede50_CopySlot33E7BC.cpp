// 0x1EDE50 CopySlot33E7BC(dst, src): with offset = the word at 0x33E7BC: the word at dst + offset = the word at
// src + offset, then (offset read again) the word at dst + offset + 4 = 0. Returns dst (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDE50, CopySlot33E7BC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t offset = g.ld32(0x33E7BCu);
    g.st32(dst + offset, g.ld32(src + offset));
    g.st32(dst + g.ld32(0x33E7BCu) + 4u, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
