// 0x29C3B0 IosBad(ios) (C++ library): bad(), badbit: _state (+0x1A) & 0x4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C3B0, IosBad, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x4u);
}
