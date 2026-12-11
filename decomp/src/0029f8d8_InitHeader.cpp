// 0x29F8D8 InitHeader(h): +0xC (16-bit) = 1, +4 = 3, +8 = 8, +0x10 = 0, +0xE (16-bit) = 0; returns h.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F8D8, InitHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 0);
    g.st16(h + 0xC, 1);
    g.st32(h + 4, 3);
    g.st32(h + 8, 8);
    g.st32(h + 0x10, 0);
    g.st16(h + 0xE, 0);
    ret(ctx, h);
}
