// 0x2D6988 IncrementField6C(obj): obj+0x6C += 1; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D6988, IncrementField6C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x6C) + 1;
    g.st32(obj + 0x6C, t1);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
