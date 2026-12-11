// 0x227490 GetSlotField4At6B3E90(): the word +4 of the slot (block 0x730FC8) at the offset held at 0x6B3E90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x227490, GetSlotField4At6B3E90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FCCu + g.ld32(0x6B3E90u)));
}
