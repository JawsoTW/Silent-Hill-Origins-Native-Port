// 0x25D2B0 RestorePlugin7A08(obj): 0x25CFF0(obj's plugin data (obj + the offset at gp - 0x7A08)), then copies the
// data's +0x10 / +0x14 / +0x18 back to obj's +0x18 / +0x1C / +0x10; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D2B0, RestorePlugin7A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    call(rdram, ctx, runtime, 0x25CFF0u, {data});
    g.st32(obj + 0x18u, g.ld32(data + 0x10u));
    const uint32_t w14 = g.ld32(data + 0x14u);
    g.st32(obj + 0x1Cu, w14);
    const uint32_t w18 = g.ld32(data + 0x18u);
    g.st32(obj + 0x10u, w18);
    setReg(ctx, 3, w14);
    setReg(ctx, 4, w18);
    return ret(ctx, obj);
}
