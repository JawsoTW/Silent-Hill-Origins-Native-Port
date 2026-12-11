// 0x212350 SetFlag24_18(obj): the word at (word obj+0x18)+0x24 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212350, SetFlag24_18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t state = ld32(rdram, arg(ctx, 0) + 0x18u);
    st32(rdram, state + 0x24u, 1);
    setReg(ctx, 3, state);
    ret(ctx, 1);
}
