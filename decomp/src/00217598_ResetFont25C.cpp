// 0x217598 ResetFont25C(obj): zeroes obj+0x26C, +0x25C (byte), +0x264, +0x268 and sets +0x260 = 1; returns 1 (see
// CacheGlyphs).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x217598, ResetFont25C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x26C, 0);
    g.st32(obj + 0x260, 1);
    g.st8(obj + 0x25C, 0);
    g.st32(obj + 0x264, 0);
    g.st32(obj + 0x268, 0);
    ret(ctx, 1);
}
