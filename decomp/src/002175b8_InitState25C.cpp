// 0x2175B8 InitState25C(obj): obj {+0x260 2, +0x25C byte 0xFF, +0x264 1, +0x268 8, +0x26C 0}; returns 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2175B8, InitState25C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x260u, 2);
    g.st8(obj + 0x25Cu, 0xFF);
    g.st32(obj + 0x264u, 1);
    g.st32(obj + 0x268u, 8);
    g.st32(obj + 0x26Cu, 0);
    ret(ctx, 2);
}
