// 0x274A70 GetGlobal705580(): the word stored at 0x705580.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274A70, GetGlobal705580, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 3, 0x700000u);
    return ret(ctx, ld32(rdram, 0x705580u));
}
