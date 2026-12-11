// 0x25B738 IncCount3FDC(a0): 0x6B3FDC += 1; returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B738, IncCount3FDC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(0x6B3FDCu) + 1u;
    setReg(ctx, 3, n);
    g.st32(0x6B3FDCu, n);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (the whole register)
    retVoid(ctx);
}
