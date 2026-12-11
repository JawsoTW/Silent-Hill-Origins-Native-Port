// 0x238C10 GetFreeSpace(out): when the buffer held at 0x6B3F20 exists, *out = (0x100000 - the count at gp-0x7144) *
// 4; returns the buffer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238C10, GetFreeSpace, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t buf = g.ld32(0x6B3F20u);
    const uint32_t used = g.ld32(gp - 0x7144);
    if (buf != 0)
        g.st32(arg(ctx, 0), (0x100000u - used) << 2);
    ret(ctx, buf);
}
