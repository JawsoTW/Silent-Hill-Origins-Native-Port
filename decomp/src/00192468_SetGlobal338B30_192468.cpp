// 0x192468 SetGlobal338B30_192468(value): the word at 0x338B30 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192468, SetGlobal338B30_192468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338B30u, value);
    ret(ctx, 0x340000u);
}
