// 0x29C410 IosClear(ios, state) (C++ library): clear(state), _state (+0x1A) = state, plus badbit (4) when there is
// no streambuf (+0); returns the streambuf.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C410, IosClear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    uint32_t state = arg(ctx, 1);
    const uint32_t sb = g.ld32(ios);
    if (sb == 0)
        state |= 4u;
    setReg(ctx, 5, state);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, sb);
}
