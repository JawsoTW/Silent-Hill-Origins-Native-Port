// 0x22B070 GetSlotField10(): the word +0x10 of the slot (block 0x730FC8) at the offset held at 0x6B3EA0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22B070, GetSlotField10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FD8u + g.ld32(0x6B3EA0u)));
}
