// 0x1D8718 SetGlobal339D98_1D8718(value): the word at 0x339D98 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8718, SetGlobal339D98_1D8718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x339D98u, value);
    ret(ctx, 0x340000u);
}
