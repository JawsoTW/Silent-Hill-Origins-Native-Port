// 0x29C3E0 IosGood(ios) (C++ library): good(), 1 when no state bit (+0x1A) is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C3E0, IosGood, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) == 0 ? 1u : 0u);
}
