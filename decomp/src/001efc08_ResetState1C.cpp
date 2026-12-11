// 0x1EFC08 ResetState1C(obj): +0x1C = 0, +0x4C = 1, +0x10 = 0; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EFC08, ResetState1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x4C, 1);
    g.st32(obj + 0x10, 0);
    ret(ctx, 1);
}
