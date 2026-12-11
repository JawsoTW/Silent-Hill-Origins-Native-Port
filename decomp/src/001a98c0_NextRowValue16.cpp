// 0x1A98C0 NextRowValue16(it): it {+0 data, +0xC last, +0x10 value, +0x14 row length, +0x18 counter}: counter += 1;
// if counter > last returns -1; else returns value and sets value = the u16 at data + value * row length * 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A98C0, NextRowValue16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t it = arg(ctx, 0);
    const uint32_t n = g.ld32(it + 0x18u) + 1u;
    const uint32_t last = g.ld32(it + 0xCu);
    g.st32(it + 0x18u, n);
    if (last < n)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t v = g.ld32(it + 0x10u);
    const uint32_t len = g.ld32(it + 0x14u);
    const uint32_t data = g.ld32(it);
    g.st32(it + 0x10u, g.ld16(data + ((v * len) << 2)));
    ret(ctx, v);
}
