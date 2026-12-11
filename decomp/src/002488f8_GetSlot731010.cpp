// 0x2488F8 GetSlot731010(): the word at 0x6B4188, plus 0x731010 (an address in the slot block at 0x730FC8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2488F8, GetSlot731010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, 0x731010u + g.ld32(0x6B4188u));
}
