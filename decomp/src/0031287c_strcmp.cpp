// 0x31287C strcmp(a, b): 0 when the strings match, else the first differing character of a minus b's (as unsigned
// bytes; the end of a string counts as 0). newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version

PS2X_DECOMP(0x31287C, strcmp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrcmp9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 && g.ld8(a) == g.ld8(b))
    {
        ++a;
        ++b;
    }
    ret(ctx, static_cast<uint32_t>(g.ld8(a)) - g.ld8(b));
}
