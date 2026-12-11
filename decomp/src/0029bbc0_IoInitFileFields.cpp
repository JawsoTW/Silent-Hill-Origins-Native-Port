// 0x29BBC0 IoInitFileFields(f, a, b): sets up a file block: +0 = a, +4 = b, +8 = 0, +0x10 = 0x11 (64-bit), +0x18 =
// 0x20 (short), +0x1A = 4 when a is 0 else 0, +0x1B = 0, +0x1C = 6, +0x20 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BBC0, IoInitFileFields, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t f = arg(ctx, 0);
    g.st8(f + 0x1Au, reg64(ctx, 5) == 0 ? 4u : 0u);
    g.st32(f, arg(ctx, 1));
    g.st32(f + 4u, arg(ctx, 2));
    g.st16(f + 0x18u, 0x20);
    g.st64(f + 0x10u, 0x11);
    g.st32(f + 0x1Cu, 6);
    g.st32(f + 0x20u, 0);
    g.st8(f + 0x1Bu, 0);
    g.st32(f + 8u, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    setReg(ctx, 3, 0x11);
    setReg(ctx, 4, 6);
    return ret(ctx, 0x20);
}
