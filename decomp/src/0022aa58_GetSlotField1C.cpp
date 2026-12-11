// 0x22AA58 GetSlotField1C(): the word +0x1C of the slot (block 0x730FC8) at the offset held at 0x6B3EA0 (see
// SetSlotField1C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AA58, GetSlotField1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FE4u + g.ld32(0x6B3EA0u)));
}
