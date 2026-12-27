// 0x197160 StrEqual(a, b): 1 when the two strings are the same, else 0.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x197160, StrEqual, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrEqual9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 || g.ld8(b) != 0)
    {
        if (g.ld8(a) != g.ld8(b))
            return ret(ctx, 0);
        ++a;
        ++b;
    }
    ret(ctx, 1);
}
