// 0x1DDB60 GetSlotAt33E688(): the word of the slot block at 0x730FC8 at the offset held at 0x33E688.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DDB60, GetSlotAt33E688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x730FC8u + g.ld32(0x33E688u)));
}
