// 0x2F2010 CountSlashes(s): the number of '/' characters in the string s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F2010, CountSlashes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t n = 0;
    for (uint32_t p = arg(ctx, 0); g.ld8(p) != 0; ++p)
        if (g.ld8(p) == '/')
            ++n;
    ret(ctx, n);
}
