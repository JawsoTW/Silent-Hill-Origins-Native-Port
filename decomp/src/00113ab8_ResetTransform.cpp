// 0x113AB8 ResetTransform(obj): the scale floats (+0x20, +0x40, +0x54, +0x68) = 1.0, the rest 0, +0x30 = -1, flags
// 0x20003 set in +0x4C; returns the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113AB8, ResetTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0xFFFFFFFFu);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.stf(obj + 0x20, 1.0f);
    g.stf(obj + 0x68, 1.0f);
    g.stf(obj + 0x54, 1.0f);
    g.stf(obj + 0x40, 1.0f);
    g.stf(obj + 0x50, 0.0f);
    g.stf(obj + 0x48, 0.0f);
    g.stf(obj + 0x44, 0.0f);
    g.stf(obj + 0x64, 0.0f);
    g.stf(obj + 0x60, 0.0f);
    g.stf(obj + 0x58, 0.0f);
    g.stf(obj + 0x74, 0.0f);
    g.stf(obj + 0x78, 0.0f);
    g.stf(obj + 0x70, 0.0f);
    const uint32_t t1 = g.ld32(obj + 0x4C) | 0x20003u;
    g.st32(obj + 0x4C, t1);
    ctx->f[0] = 0.0f;
    ret(ctx, t1);
}
