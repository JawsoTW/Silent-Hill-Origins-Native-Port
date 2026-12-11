// 0x1D8890 SetFlag_339DA4(): the word at 0x339DA4 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8890, SetFlag_339DA4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339DA4u, 1);
    ret(ctx, 1);
}
