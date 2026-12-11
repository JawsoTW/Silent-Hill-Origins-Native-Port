// 0x256560 GetShorts3(r, p, x, y, z): *x, *y, *z = p's three 16-bit values (each skipped when its pointer is 0);
// returns r (see SetShorts3).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256560, GetShorts3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    if (reg64(ctx, 6) != 0)
        g.st16(arg(ctx, 2), g.ld16(p));
    if (reg64(ctx, 7) != 0)
        g.st16(arg(ctx, 3), g.ld16(p + 2));
    if (reg64(ctx, 8) != 0)
        g.st16(arg(ctx, 4), g.ld16(p + 4));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns r (the whole register)
    retVoid(ctx);
}
