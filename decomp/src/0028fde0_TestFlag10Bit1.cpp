// 0x28FDE0 TestFlag10Bit1(object): bit 1 of the flags word at object + 0x10 (0 or 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28FDE0, TestFlag10Bit1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (g.ld32(arg(ctx, 0) + 0x10u) >> 1) & 1u);
}
