// 0x17CFD8 ClearTable338760(): zeroes words +0 and +0xC of the ten 24-byte entries at 0x338760.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17CFD8, ClearTable338760, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t at = 0x33876Cu;
    for (int i = 0; i < 10; ++i, at += 0x18)
    {
        g.st32(at - 0xC, 0);
        g.st32(at, 0);
    }
    ret(ctx, at);
}
