// 0x254828 ClearPlugin7A44(obj): the three words at obj + (gp-0x7A44) = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254828, ClearPlugin7A44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x7A44u);
    setReg(ctx, 3, off);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t p = arg(ctx, 0) + off;
    setReg(ctx, 4, p);
    g.st32(p, 0);
    g.st32(p + 8u, 0);
    g.st32(p + 4u, 0);
    retVoid(ctx);
}
