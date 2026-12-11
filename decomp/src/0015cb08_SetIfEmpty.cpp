// 0x15CB08 SetIfEmpty(x, slot): *slot = x if *slot is 0; returns x (all 64 bits) either way
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CB08, SetIfEmpty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0), slot = arg(ctx, 1);
    const uint64_t x64 = reg64(ctx, 4);
    if (g.ld32(slot) == 0)
        g.st32(slot, x);
    setReg64(ctx, 2, x64);
    retVoid(ctx);
}
