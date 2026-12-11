// 0x1D2DD0 GetPair_339B68(pa, pb): *pa = word at 0x339B68, *pb = word at 0x339B6C; returns the first.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2DD0, GetPair_339B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = g.ld32(0x339B68u);
    g.st32(arg(ctx, 0), a);
    g.st32(arg(ctx, 1), g.ld32(0x339B6Cu));
    ret(ctx, a);
}
