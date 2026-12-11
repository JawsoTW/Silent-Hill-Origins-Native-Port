// 0x25FFA8 ClearChildCAndBit0(obj): obj->+0x18->+0xC (16-bit) = 0 and bit 0 of obj+0x4C cleared; returns the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25FFA8, ClearChildCAndBit0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x18);
    g.st16(t1 + 0xC, 0);
    const uint32_t t2 = g.ld32(obj + 0x4C) & 0xFFFFFFFEu;
    g.st32(obj + 0x4C, t2);
    ret(ctx, t2);
}
