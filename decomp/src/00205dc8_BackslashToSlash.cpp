// 0x205DC8 BackslashToSlash(s): every '\' in the string s becomes '/'; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205DC8, BackslashToSlash, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t p = arg(ctx, 0); g.ld8(p) != 0; ++p)
        if (g.ld8(p) == '\\')
            g.st8(p, '/');
    ret(ctx, 0);
}
