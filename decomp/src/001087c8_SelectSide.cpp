// 0x1087C8 SelectSide(obj, side): obj = {.., side +4, a +8, b +0xC, left +0x10, right +0x14}. With +8 set: +8 = +0xC
// = 0 and left / right = 1 / 0 when side is +4 (whole register compared), else 0 / 1; returns 1. With +8 clear and
// +0xC set and neither left nor right set: +0xC = 0 and left (side is +4) or right = 1; returns 1. Otherwise returns
// the first of +0xC, right, left that stopped it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1087C8, SelectSide, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 8) != 0)
    {
        const bool match = reg64(ctx, 5) == sext(g.ld32(obj + 4));
        g.st32(obj + 0xC, 0);
        g.st32(obj + (match ? 0x10 : 0x14), 1);
        g.st32(obj + 8, 0);
        g.st32(obj + (match ? 0x14 : 0x10), 0);
        return ret(ctx, 1);
    }
    const uint32_t b = g.ld32(obj + 0xC);
    if (b == 0)
        return ret(ctx, 0);
    const uint32_t right = g.ld32(obj + 0x14);
    if (right != 0)
        return ret(ctx, right);
    const uint32_t left = g.ld32(obj + 0x10);
    if (left != 0)
        return ret(ctx, left);
    const bool match = reg64(ctx, 5) == sext(g.ld32(obj + 4));
    g.st32(obj + 0xC, 0);
    g.st32(obj + (match ? 0x10 : 0x14), 1);
    ret(ctx, 1);
}
