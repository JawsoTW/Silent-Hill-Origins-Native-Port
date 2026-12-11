// 0x1034B0 RemoveRecord60Item(obj, j, i): record i (0x60 bytes each, -1 = the current one, obj+0x1A0) of the array at
// obj+0xD8 holds n = +0x58 items (words at +0x28, halfwords at +0x48). With n >= 2 item j becomes a copy of the last
// one. Then n goes down by one (returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1034B0, RemoveRecord60Item, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), j = arg(ctx, 1);
    const uint32_t i = reg64(ctx, 6) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x1A0) : arg(ctx, 2);
    const uint32_t off = i * 0x60u;
    const uint32_t n = g.ld32(off + g.ld32(obj + 0xD8) + 0x58);
    if (n >= 2u)
    {
        const uint32_t words = g.ld32(obj + 0xD8) + off + 0x28;
        g.st32(words + (j << 2), g.ld32(words + ((n - 1) << 2)));
        const uint32_t halves = off + g.ld32(obj + 0xD8) + 0x48;
        g.st16(halves + (j << 1), g.ld16(halves + ((n - 1) << 1)));
    }
    const uint32_t rec = off + g.ld32(obj + 0xD8);
    const uint32_t left = g.ld32(rec + 0x58) - 1;
    g.st32(rec + 0x58, left);
    ret(ctx, left);
}
