// 0x10ADB8 SetGlobal338288_10ADB8(value): the word at 0x338288 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10ADB8, SetGlobal338288_10ADB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338288u, value);
    ret(ctx, 0x340000u);
}
