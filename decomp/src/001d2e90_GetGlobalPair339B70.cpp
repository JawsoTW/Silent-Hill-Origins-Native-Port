// 0x1D2E90 GetGlobalPair339B70(obj, p): *a = the word at 0x339B70, *b = the one at 0x339B74; returns the first.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2E90, GetGlobalPair339B70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(0x339B70u);
    g.st32(obj, t1);
    const uint32_t t2 = g.ld32(0x339B74u);
    g.st32(p, t2);
    ret(ctx, t1);
}
