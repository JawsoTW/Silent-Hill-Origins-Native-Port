// 0x25E488 TakeFlagC(r, off): the entry at off + the base held at gp-0x7A08: when its +0xC is set, clears +8 and +0xC
// and returns r; else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E488, TakeFlagC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x7A08u);
    if (g.ld32(e + 0xC) == 0)
        return ret(ctx, 0);
    g.st32(e + 8, 0);
    g.st32(e + 0xC, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = r
    retVoid(ctx);
}
