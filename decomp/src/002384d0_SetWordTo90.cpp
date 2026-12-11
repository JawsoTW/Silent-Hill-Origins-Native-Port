// 0x2384D0 SetWordTo90(obj): *p = 90; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2384D0, SetWordTo90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 90u);
    ret(ctx, 1);
}
