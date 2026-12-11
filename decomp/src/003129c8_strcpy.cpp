// 0x3129C8 strcpy(dst, src): copies the string at src, its ending 0 too, to dst; returns dst. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3129C8, strcpy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    for (uint32_t i = 0;; ++i)
    {
        const uint8_t c = g.ld8(src + i);
        g.st8(dst + i, c);
        if (c == 0)
            break;
    }
    ret(ctx, dst);
}
