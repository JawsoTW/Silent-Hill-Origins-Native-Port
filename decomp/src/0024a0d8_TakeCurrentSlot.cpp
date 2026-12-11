// 0x24A0D8 TakeCurrentSlot(out): copies the slot at 0x730FC8 + the offset at 0x6B3F58 (8 bytes) to out and empties it
// (0, 0x80000000); returns out. The other half of FillCurrentSlot.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A0D8, TakeCurrentSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint32_t slot = 0x730FC8u + g.ld32(0x6B3F58u);
    for (uint32_t i = 0; i < 8; ++i) // any alignment
        g.st8(out + i, g.ld8(slot + i));
    const uint32_t again = 0x730FC8u + g.ld32(0x6B3F58u);
    g.st32(again + 4, 0x80000000u);
    g.st32(again, 0);
    ret(ctx, out);
}
