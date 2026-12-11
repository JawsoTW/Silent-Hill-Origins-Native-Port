// 0x254448 IncWordReturnA0(a0, p): *p += 1; returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254448, IncWordReturnA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    const uint32_t n = g.ld32(p) + 1u;
    setReg(ctx, 3, n);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(p, n);
    retVoid(ctx);
}
