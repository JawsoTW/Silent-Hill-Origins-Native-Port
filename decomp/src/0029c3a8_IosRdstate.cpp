// 0x29C3A8 IosRdstate(ios) (C++ library): rdstate(), the byte _state (+0x1A).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C3A8, IosRdstate, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au));
}
