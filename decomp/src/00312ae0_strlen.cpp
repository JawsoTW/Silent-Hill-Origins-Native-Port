// 0x312AE0 strlen(s): the number of characters before the string's ending 0. newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x312AE0, strlen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrlen9903(&sg, arg(ctx, 0)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t n = 0;
    while (g.ld8(s + n) != 0)
        ++n;
    ret(ctx, n);
}
