// 0x158818 SetGlobal338614_158818(value): the word at 0x338614 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158818, SetGlobal338614_158818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    g.st32(0x338614u, value);
    ret(ctx, 0x340000u);
}
