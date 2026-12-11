// 0x312FA8 strncpy(dst, src, n): copies the string at src to dst, at most n bytes, and fills the rest of the n
// with 0s (no ending 0 when src is n long or longer); returns dst. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x312FA8, strncpy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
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
