// 0x146A78 SetGlobal338484(value): the word at 0x338484 = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146A78, SetGlobal338484, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x338484u, arg(ctx, 0));
    retVoid(ctx);
}
