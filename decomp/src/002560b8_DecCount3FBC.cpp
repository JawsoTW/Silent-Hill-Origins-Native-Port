// 0x2560B8 DecCount3FBC(a0): 0x6B3FBC -= 1; returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2560B8, DecCount3FBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FBCu) - 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3FBCu, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
