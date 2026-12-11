// 0x3124F4 memset(dst, c, n): fills n bytes with c, returns dst. newlib's (the EE build: 16 / 8 bytes at a time
// when dst is 16-aligned); 611 call sites, the most called function in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3124F4, memset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), n = arg(ctx, 2);
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    if (uint8_t *p = g.ram(dst, n))
        std::memset(p, c, n);
    else
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, c);
    ret(ctx, dst);
}
