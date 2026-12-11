// 0x2542E0 IncCount3F94(a0): 0x6B3F94 += 1; returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2542E0, IncCount3F94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3F94u) + 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3F94u, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
