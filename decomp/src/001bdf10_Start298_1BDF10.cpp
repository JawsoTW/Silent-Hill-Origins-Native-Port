// 0x1BDF10 Start298_1BDF10(obj, v): obj {+0x29C v, +0x298 1, +0x2A0 0}; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BDF10, Start298_1BDF10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x29Cu, arg(ctx, 1));
    g.st32(obj + 0x298u, 1);
    g.st32(obj + 0x2A0u, 0);
    ret(ctx, 1);
}
