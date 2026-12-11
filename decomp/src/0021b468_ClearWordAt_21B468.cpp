// 0x21B468 ClearWordAt_21B468(base, off): the word at base + off = 0; returns base.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B468, ClearWordAt_21B468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t p = arg(ctx, 0) + arg(ctx, 1);
    setReg(ctx, 5, p);
    g.st32(p, 0u);
    retVoid(ctx);
}
