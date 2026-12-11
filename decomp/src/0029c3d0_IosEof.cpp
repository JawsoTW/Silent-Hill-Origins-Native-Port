// 0x29C3D0 IosEof(ios) (C++ library): eof(), eofbit: _state (+0x1A) & 0x1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C3D0, IosEof, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x1u);
}
