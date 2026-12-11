// 0x29B390 IoVaCall29D6D0(a, b, ...): stores the variable arguments (a2..t3) on the stack and returns
// 0x29D6D0(a, b, the va_list, 0) (a vprintf / vscanf style wrapper).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B390, IoVaCall29D6D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    for (int r = 6; r <= 11; r++)
        g.st64(stackFrame.at(0x50u + (r - 6) * 8u), reg64(ctx, r));
    setReg(ctx, 6, stackFrame.at(0x50u));
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x29D6D0u);
    ctx->pc = reg(ctx, 31);
}
