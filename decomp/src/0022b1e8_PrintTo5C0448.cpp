// 0x22B1E8 PrintTo5C0448(a, b, c, d, e): 0x24E278(0x5C0448, a, b, c, d) (the arguments moved up one register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22B1E8, PrintTo5C0448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7), e = reg64(ctx, 8);
    setReg64(ctx, 2, a);
    setReg64(ctx, 3, b);
    setReg64(ctx, 10, c);
    setReg64(ctx, 11, d);
    setReg64(ctx, 9, e);
    setReg(ctx, 4, 0x5C0448u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31);
}
