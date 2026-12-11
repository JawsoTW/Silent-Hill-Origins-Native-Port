// 0x212170 SetFlag1C_1CC(obj): the word at (word obj+0x1CC)+0x1C = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212170, SetFlag1C_1CC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t state = ld32(rdram, arg(ctx, 0) + 0x1CCu);
    st32(rdram, state + 0x1Cu, 1);
    setReg(ctx, 3, state);
    ret(ctx, 1);
}
