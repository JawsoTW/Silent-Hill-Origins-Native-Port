// 0x3124F4 memset(dst, c, n): fills n bytes with c, returns dst. newlib's (the EE build: 16 / 8 bytes at a time
// when dst is 16-aligned); 611 call sites, the most called function in the game.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x3124F4, memset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoMemset9903(&sg, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2)));
    }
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
