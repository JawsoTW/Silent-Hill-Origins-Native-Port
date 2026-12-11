// 0x1E48C8 SetGlobal33E6F4_1E48C8(value): the word at 0x33E6F4 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E48C8, SetGlobal33E6F4_1E48C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E6F4u, value);
    ret(ctx, 0x340000u);
}
