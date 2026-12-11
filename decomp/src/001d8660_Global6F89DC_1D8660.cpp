// 0x1D8660 Global6F89DC_1D8660(): the word at 0x6F89DC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8660, Global6F89DC_1D8660, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F89DCu));
}
