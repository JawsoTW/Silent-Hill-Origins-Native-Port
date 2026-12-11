// 0x182B98 SetGlobal338A10_182B98(value): the word at 0x338A10 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182B98, SetGlobal338A10_182B98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338A10u, value);
    ret(ctx, 0x340000u);
}
