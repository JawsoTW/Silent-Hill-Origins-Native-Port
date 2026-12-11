// 0x24A068 FillCurrentSlot(pair): the slot (two words) at 0x730FC8 + the offset held at 0x6B3F58 is filled from
// pair when it is empty (0, 0x80000000): slot = { pair[1] >= 0 ? pair[0] : 0, pair[1] }. Returns pair. 195 calls.
// (Name is a guess.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A068, FillCurrentSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = arg(ctx, 0);
    const uint32_t slot = 0x730FC8u + g.ld32(0x6B3F58u);
    if (g.ld32(slot) == 0 && g.ld32(slot + 4) == 0x80000000u)
    {
        const int32_t second = static_cast<int32_t>(g.ld32(pair + 4));
        g.st32(slot, second >= 0 ? g.ld32(pair) : 0u);
        g.st32(0x730FC8u + g.ld32(0x6B3F58u) + 4, g.ld32(pair + 4)); // re-read as the game does
    }
    ret(ctx, pair);
}
