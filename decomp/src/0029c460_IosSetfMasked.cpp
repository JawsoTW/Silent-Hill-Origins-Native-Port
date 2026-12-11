// 0x29C460 IosSetfMasked(ios, bits, mask) (C++ library): setf(bits, mask), the 64-bit flags (+0x10) = (flags & ~mask)
// | (bits & mask), whole registers; returns the old flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C460, IosSetfMasked, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t mask = reg64(ctx, 6);
    const uint64_t bits = reg64(ctx, 5) & mask;
    const uint64_t old = g.ld64(ios + 0x10u);
    const uint64_t flags = (old & ~mask) | bits;
    setReg64(ctx, 5, bits);
    setReg64(ctx, 3, flags);
    g.st64(ios + 0x10u, flags);
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
