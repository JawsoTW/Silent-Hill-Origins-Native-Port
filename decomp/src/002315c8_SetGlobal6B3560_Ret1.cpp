// 0x2315C8 SetGlobal6B3560_Ret1(value): the word at 0x6B3560 = value; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2315C8, SetGlobal6B3560_Ret1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x6B3560u, value);
    ret(ctx, 1);
}
