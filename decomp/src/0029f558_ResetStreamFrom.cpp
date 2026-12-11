// 0x29F558 ResetStreamFrom(dst, src): unless dst == src, resets the record at dst->+0 from src's: +0 = (src->+0)->+0
// (call it h), 16-bit +0x18 = 0x20, u8 +0x1A = (h ? 0 : 4), u8 +0x1B = 0, +0x1C = 6, 64-bit +0x10 = 0x11, +4, +8 and
// +0x20 = 0; dst->+4 = 0. Returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F558, ResetStreamFrom, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    if (src == dst)
        return ret(ctx, dst);
    const uint32_t h = g.ld32(g.ld32(src));
    const uint32_t r = g.ld32(dst);
    g.st8(r + 0x1A, h != 0 ? 0 : 4);
    g.st8(r + 0x1B, 0);
    g.st32(r + 0x1C, 6);
    g.st32(r + 8, 0);
    g.st32(r, h);
    g.st16(r + 0x18, 0x20);
    g.st64(r + 0x10, 0x11);
    g.st32(r + 0x20, 0);
    g.st32(r + 4, 0);
    g.st32(dst + 4, 0);
    ret(ctx, dst);
}
