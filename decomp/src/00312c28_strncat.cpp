// 0x312C28 strncat (dst, src, n): newlib's strncat: dst's end is found by scanning (16 or 8 bytes at a time with the
// has-a-zero-byte test while dst is aligned, then byte by byte: the same end as a plain scan), then up to n bytes of
// src are copied; a 0 is added when src was not done; returns dst
#include "decomp_d.h"

PS2X_DECOMP(0x312C28, strncat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstReg = reg64(ctx, 4);
    uint32_t d = arg(ctx, 0), s = arg(ctx, 1);
    int32_t n = static_cast<int32_t>(arg(ctx, 2));
    while (static_cast<int8_t>(g.ld8(d)) != 0)
        ++d;
    --n;
    if (n != -1)
    {
        uint8_t c = g.ld8(s++);
        g.st8(d++, c);
        while (c != 0)
        {
            if (n == 0)
                g.st8(d, 0);
            --n;
            if (n == -1)
                break;
            c = g.ld8(s++);
            g.st8(d++, c);
        }
    }
    setReg64(ctx, 2, dstReg);
    retVoid(ctx);
}
