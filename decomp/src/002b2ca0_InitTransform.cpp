// 0x2B2CA0 InitTransform(t, owner): t+0 = owner; position (+4..+0xC) = 0; +0x10 = 1.0; scale (+0x14..+0x1C) = 1.0;
// rotation (+0x20..+0x28) = 0, +0x2C = +0x30 = 1.0; +0x34 = +0x38 = the default at gp-0x7EE4; flags +0x48 = 0.
// Returns t (f0 is left 0.0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B2CA0, InitTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0), one = 0x3F800000u;
    g.st32(t, arg(ctx, 1));
    const uint32_t def = g.ld32(reg(ctx, 28) - 0x7EE4u); // read after t+0 is written, as the original
    g.st32(t + 0x04, 0);
    g.st32(t + 0x08, 0);
    g.st32(t + 0x0C, 0);
    g.st32(t + 0x38, def);
    g.st32(t + 0x30, one);
    g.st32(t + 0x34, def);
    g.st32(t + 0x10, one);
    g.st32(t + 0x14, one);
    g.st32(t + 0x18, one);
    g.st32(t + 0x1C, one);
    g.st32(t + 0x20, 0);
    g.st32(t + 0x24, 0);
    g.st32(t + 0x28, 0);
    g.st32(t + 0x2C, one);
    g.st32(t + 0x48, 0);
    // (the original builds the values in a 0x30-byte stack frame first; that dead stack is not kept)
    ctx->f[0] = 0.0f;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
