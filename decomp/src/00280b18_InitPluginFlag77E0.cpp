// 0x280B18 InitPluginFlag77E0(obj): when obj's plugin flag (obj + the offset at gp - 0x77E0) is 0, runs 0x281898(obj):
// on success sets the flag to 1 and returns obj, on failure returns NULL. A set flag returns obj straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280B18, InitPluginFlag77E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x77E0u);
    const uint32_t flag = obj + offset;
    setReg(ctx, 3, offset);
    if (g.ld32(flag) != 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x281898u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(flag, 1);
    return ret(ctx, obj);
}
