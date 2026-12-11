// 0x238C00 SetWordTo400(obj): *p = 0x400; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238C00, SetWordTo400, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0x400u);
    ret(ctx, 1);
}
