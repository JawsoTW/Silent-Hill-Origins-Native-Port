// 0x1024F8 ClearCurrentSlot198(obj): clears three words (+0x18..+0x20) of entry obj+0x210 (size (obj+0x198)->+0x24,
// from +0x4C) of the block at obj+0x198, and obj+0x1F0..+0x1F8; returns the entry offset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1024F8, ClearCurrentSlot198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x198);
    const uint32_t t2 = g.ld32(t1 + 0x24);
    const uint32_t t3 = (g.ld32(obj + 0x210) * t2) + 0x4C;
    g.st32(t1 + t3 + 0x20, 0);
    g.st32(t1 + t3 + 0x18, 0);
    g.st32(t1 + t3 + 0x1C, 0);
    g.st32(obj + 0x1F4, 0);
    g.st32(obj + 0x1F8, 0);
    g.st32(obj + 0x1F0, 0);
    ret(ctx, t3);
}
