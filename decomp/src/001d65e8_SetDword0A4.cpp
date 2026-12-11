// 0x1D65E8 SetDword0A4(obj): the 64-bit word at p = 0xA4; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D65E8, SetDword0A4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st64(obj, 0xA4ull);
    ret(ctx, 1);
}
