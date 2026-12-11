// 0x158808 SetGlobalFloat338618(f12): the float at 0x338618 = the float argument (v0 keeps the upper half of that
// address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158808, SetGlobalFloat338618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x338618u, farg(ctx, 0));
    ret(ctx, 0x340000u);
}
