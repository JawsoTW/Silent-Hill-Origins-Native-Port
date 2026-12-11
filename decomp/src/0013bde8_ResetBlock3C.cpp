// 0x13BDE8 ResetBlock3C(obj): clears the floats +0..+0x2C and +0x38 and the byte +0x34, sets +0x30 = 1; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BDE8, ResetBlock3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x30, 1);
    g.stf(obj + 0x38, 0.0f);
    g.stf(obj + 8, 0.0f);
    g.stf(obj + 4, 0.0f);
    g.stf(obj, 0.0f);
    g.stf(obj + 0x14, 0.0f);
    g.stf(obj + 0x10, 0.0f);
    g.stf(obj + 0xC, 0.0f);
    g.stf(obj + 0x20, 0.0f);
    g.stf(obj + 0x1C, 0.0f);
    g.stf(obj + 0x18, 0.0f);
    g.stf(obj + 0x2C, 0.0f);
    g.stf(obj + 0x28, 0.0f);
    g.stf(obj + 0x24, 0.0f);
    g.st8(obj + 0x34, 0);
    ctx->f[0] = 0.0f;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
