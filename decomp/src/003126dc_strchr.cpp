// 0x3126DC strchr(s, c): the address of the first character c in the string (c = 0: its ending 0), or 0. newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x3126DC, strchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrchr9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    for (uint32_t s = arg(ctx, 0);; ++s)
    {
        const uint8_t ch = g.ld8(s);
        if (ch == c)
            return ret(ctx, s);
        if (ch == 0)
            return ret(ctx, 0);
    }
}
