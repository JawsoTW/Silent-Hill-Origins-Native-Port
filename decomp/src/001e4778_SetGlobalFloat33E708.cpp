// 0x1E4778 SetGlobalFloat33E708(f12): the float at 0x33E708 = the float argument (v0 keeps the upper half of that
// address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4778, SetGlobalFloat33E708, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x33E708u, farg(ctx, 0));
    ret(ctx, 0x340000u);
}
