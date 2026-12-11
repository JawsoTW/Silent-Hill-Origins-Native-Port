// 0x29C4A8 IosSetFlags(ios, flags) (C++ library): flags(f), sets the 64-bit _flags (+0x10) to the whole a1 register
// and returns the old ones.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4A8, IosSetFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t old = g.ld64(ios + 0x10u);
    g.st64(ios + 0x10u, reg64(ctx, 5));
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
