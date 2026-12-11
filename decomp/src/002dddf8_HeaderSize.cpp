// 0x2DDDF8 HeaderSize(h): 0x2C when h+4 is set, else 0x1C; plus h+0x14 when h+0x10 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DDDF8, HeaderSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 0);
    const uint32_t big = g.ld32(h + 4);
    const uint32_t extra = g.ld32(h + 0x10);
    uint32_t size = big != 0 ? 0x2C : 0x1C;
    if (extra != 0)
        size += g.ld32(h + 0x14);
    ret(ctx, size);
}
