// 0x29C3C0 IosOperatorNot(ios) (C++ library): operator!(), the same test as fail(): _state (+0x1A) & 0x6.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C3C0, IosOperatorNot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x6u);
}
