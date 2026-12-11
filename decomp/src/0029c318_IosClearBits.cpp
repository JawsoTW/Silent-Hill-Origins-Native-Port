// 0x29C318 IosClearBits(ios, bits) (C++ library): _state (+0x1A) &= ~bits; returns the new state.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C318, IosClearBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t notBits = ~arg(ctx, 1);
    setReg(ctx, 5, notBits);
    const uint32_t state = g.ld8(ios + 0x1Au) & notBits;
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, state);
}
