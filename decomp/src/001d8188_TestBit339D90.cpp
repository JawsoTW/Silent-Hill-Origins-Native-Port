// 0x1D8188 TestBit339D90(value): bit n of the word at 0x339D90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8188, TestBit339D90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, (g.ld32(0x339D90u) >> (value & 31)) & 1);
}
