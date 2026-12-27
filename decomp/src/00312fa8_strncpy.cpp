// 0x312FA8 strncpy(dst, src, n): copies the string at src to dst, at most n bytes, and fills the rest of the n
// with 0s (no ending 0 when src is n long or longer); returns dst. newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x312FA8, strncpy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrncpy9903(&sg, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), n = arg(ctx, 2);
    uint32_t i = 0;
    for (; i < n; ++i)
    {
        const uint8_t c = g.ld8(src + i);
        g.st8(dst + i, c);
        if (c == 0)
            break;
    }
    for (; i < n; ++i)
        g.st8(dst + i, 0);
    ret(ctx, dst);
}
