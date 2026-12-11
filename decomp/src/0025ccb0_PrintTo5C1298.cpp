// 0x25CCB0 PrintTo5C1298(a, b, c, d): 0x24DB70(0x5C1298, a, b, c) (a / b / c moved up one register; d stays in t0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CCB0, PrintTo5C1298, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    setReg64(ctx, 3, b);
    setReg64(ctx, 9, c);
    setReg64(ctx, 8, d);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg(ctx, 4, 0x5C1298u);
    call(rdram, ctx, runtime, 0x24DB70u);
    ctx->pc = reg(ctx, 31);
}
