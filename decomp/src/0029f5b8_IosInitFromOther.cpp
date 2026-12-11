// 0x29F5B8 IosInitFromOther(dst, src): unless they are the same, sets up dst's ios (+0) from src's streambuf (the
// streambuf of src's ios): +0 = it, state +0x1A = 4 when it is NULL else 0, +0x18 = 0x20, +0x10 = 0x11, +0x1C = 6,
// the rest 0; returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F5B8, IosInitFromOther, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    if (reg64(ctx, 5) == reg64(ctx, 4))
        return ret(ctx, dst);
    const uint32_t srcIos = g.ld32(arg(ctx, 1));
    const uint32_t sb = g.ld32(srcIos);
    const uint32_t ios = g.ld32(dst);
    g.st8(ios + 0x1Au, sb == 0 ? 4u : 0u);
    g.st32(ios, sb);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 0x20u, 0);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 4u, 0);
    g.st32(ios + 8u, 0);
    setReg(ctx, 5, sb);
    setReg(ctx, 6, ios);
    setReg(ctx, 3, 0x11);
    setReg(ctx, 4, 6);
    return ret(ctx, dst);
}
