// 0x3223C8 InitList729B00(value): the list header at 0x729B00: +0 = value, +4 = 0, +8 and +0xC = 0x729B10; returns
// 0x729B00.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3223C8, InitList729B00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x729B00u, value);
    g.st32(0x729B08u, 0x729B10u);
    g.st32(0x729B04u, 0);
    g.st32(0x729B0Cu, 0x729B10u);
    ret(ctx, 0x729B00u);
}
