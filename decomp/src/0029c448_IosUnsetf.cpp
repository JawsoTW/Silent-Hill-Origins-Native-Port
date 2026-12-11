// 0x29C448 IosUnsetf(ios, mask) (C++ library): unsetf(mask), the 64-bit _flags (+0x10) &= ~mask (the whole a1
// register); returns the old flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C448, IosUnsetf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t old = g.ld64(ios + 0x10u);
    const uint64_t flags = old & ~reg64(ctx, 5);
    setReg64(ctx, 5, flags);
    g.st64(ios + 0x10u, flags);
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
