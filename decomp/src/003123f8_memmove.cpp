// 0x3123F8 memmove(dst, src, n): copies n bytes, right even when they overlap (backwards when dst is inside the
// source), returns dst. newlib's. (One difference: the same RAM reached through two mirrors, say 0x00400000 and
// 0x20400000, overlapping: the game's can't tell and smears the bytes, this one copies them right.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3123F8, memmove, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), n = arg(ctx, 2);
    uint8_t *d = g.ram(dst, n);
    const uint8_t *s = g.ram(src, n);
    if (d && s)
        std::memmove(d, s, n);
    else if (src < dst && dst < src + n) // overlapping, dst after src: from the end
        for (uint32_t i = n; i-- > 0;)
            g.st8(dst + i, g.ld8(src + i));
    else
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, g.ld8(src + i));
    ret(ctx, dst);
}
