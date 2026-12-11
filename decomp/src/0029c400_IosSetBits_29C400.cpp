// 0x29C400 IosSetBits(ios, bits) (C++ library): setstate, _state (+0x1A) |= bits; returns the new state (the whole
// or of the byte and bits).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C400, IosSetBits_29C400, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t state = g.ld8(ios + 0x1Au) | arg(ctx, 1);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, state);
}
