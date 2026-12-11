// 0x29BB60 IoInitFileWithVtable(f, a, b): like 0x29BBC0 IoInitFileFields (+0 = a, +4 = b, +8 = 0, +0x10 = 0x11,
// +0x18 = 0x20, +0x1A = 4 when a is 0 else 0, +0x1B = 0, +0x1C = 6, +0x20 = 0), and the vtable 0x6ADA40 at +0x28;
// returns f.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BB60, IoInitFileWithVtable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t f = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5);
    g.st32(f + 0x28u, 0x6ADA40u);
    g.st8(f + 0x1Au, a == 0 ? 4u : 0u);
    g.st32(f, static_cast<uint32_t>(a));
    g.st32(f + 4u, arg(ctx, 2));
    g.st16(f + 0x18u, 0x20);
    g.st64(f + 0x10u, 0x11);
    g.st32(f + 0x1Cu, 6);
    g.st8(f + 0x1Bu, 0);
    g.st32(f + 8u, 0);
    g.st32(f + 0x20u, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    setReg64(ctx, 8, a);
    setReg(ctx, 3, 0x20);
    setReg(ctx, 4, 0x11);
    setReg(ctx, 5, 6);
    return ret(ctx, f);
}
