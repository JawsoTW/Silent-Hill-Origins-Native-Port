// 0x1B3868 SetGlobal339230_1B3868(value): the word at 0x339230 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3868, SetGlobal339230_1B3868, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x339230u, value);
    ret(ctx, 0x340000u);
}
