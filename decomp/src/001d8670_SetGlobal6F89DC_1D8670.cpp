// 0x1D8670 SetGlobal6F89DC_1D8670(value): the word at 0x6F89DC = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8670, SetGlobal6F89DC_1D8670, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x6F89DCu, value);
    ret(ctx, 0x700000u);
}
