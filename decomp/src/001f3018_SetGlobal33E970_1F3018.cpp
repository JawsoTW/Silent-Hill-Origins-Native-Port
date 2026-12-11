// 0x1F3018 SetGlobal33E970_1F3018(value): the word at 0x33E970 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3018, SetGlobal33E970_1F3018, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x33E970u, value);
    ret(ctx, 0x340000u);
}
