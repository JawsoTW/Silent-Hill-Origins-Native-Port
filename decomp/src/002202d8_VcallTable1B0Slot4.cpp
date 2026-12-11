// 0x2202D8 VcallTable1B0Slot4(obj, a, b, c): calls the function in slot 1 of the table at obj + 0x1B0 as
// fn(obj, 0, 0, 0) with a / b / c in t0 / t1 / t2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2202D8, VcallTable1B0Slot4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = g.ld32(arg(ctx, 0) + 0x1B0u);
    const uint32_t fn = g.ld32(table + 4u);
    setReg64(ctx, 8, reg64(ctx, 5));
    setReg64(ctx, 9, reg64(ctx, 6));
    setReg64(ctx, 10, reg64(ctx, 7));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 2, table);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
