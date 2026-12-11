// 0x27E478 ReleasePlugin7810(obj): when obj's plugin word (obj + the offset at gp - 0x7810) points at something whose
// first word is set, 0x27E2E8(obj); then clears the plugin word; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27E478, ReleasePlugin7810, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offsetAt = reg(ctx, 28) - 0x7810u;
    uint32_t offset = g.ld32(offsetAt);
    const uint32_t p = g.ld32(obj + offset);
    if (p != 0 && g.ld32(p) != 0)
    {
        call(rdram, ctx, runtime, 0x27E2E8u);
        offset = g.ld32(offsetAt);
    }
    g.st32(obj + offset, 0);
    setReg(ctx, 3, obj + offset);
    return ret(ctx, obj);
}
