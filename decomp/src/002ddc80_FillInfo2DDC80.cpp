// 0x2DDC80 FillInfo2DDC80 (src, dst, clear): clear zeroes dst's fields first; then dst+0xC = src's byte +4, dst->+4 = src->+0,
// dst+0xD = src's byte +5, dst's byte +0x18 = (src's byte +0x10 bit 1 ? 1 : 0) | (its bit 4 ? 4 : 0). v0 = that
// byte when bit 4 is set, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DDC80, FillInfo2DDC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (reg64(ctx, 6) != 0)
    {
        g.st32(dst, 0);
        g.st32(dst + 4, 0);
        g.st32(dst + 8, 0);
        g.st8(dst + 0xC, 0);
        g.st8(dst + 0xD, 0);
        g.st8(dst + 0x18, 0);
        g.st8(dst + 0x19, 0);
        g.st32(dst + 0x10, 0);
        g.st32(dst + 0x14, 0);
    }
    g.st8(dst + 0xC, g.ld8(src + 4));
    g.st32(dst + 4, g.ld32(src));
    const uint8_t b5 = g.ld8(src + 5);
    g.st8(dst + 0x18, 0);
    g.st8(dst + 0xD, b5);
    if ((g.ld8(src + 0x10) & 1u) != 0)
        g.st8(dst + 0x18, 1);
    if ((g.ld8(src + 0x10) & 4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint8_t v = static_cast<uint8_t>(g.ld8(dst + 0x18) | 4u);
    g.st8(dst + 0x18, v);
    ret(ctx, v);
}
