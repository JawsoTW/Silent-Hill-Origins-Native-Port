// 0x146860 SetGlobals338474(value, value2): the words at 0x338474 / 0x338478 = a, b (v0 keeps the upper half of the
// address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146860, SetGlobals338474, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    g.st32(0x338474u, value);
    g.st32(0x338478u, value2);
    ret(ctx, 0x340000u);
}
