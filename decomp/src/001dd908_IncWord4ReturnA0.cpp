// 0x1DD908 IncWord4ReturnA0(obj): obj+4 += 1; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD908, IncWord4ReturnA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 4u) + 1u;
    setReg(ctx, 3, n);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(obj + 4u, n);
    retVoid(ctx);
}
