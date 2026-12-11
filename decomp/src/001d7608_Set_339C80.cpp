// 0x1D7608 Set_339C80(v): the word at 0x339C80 = v. v0 is left as 0x340000.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7608, Set_339C80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339C80u, arg(ctx, 0));
    ret(ctx, 0x340000u);
}
