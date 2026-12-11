// 0x281DB8 Register225798Type10C(): 0x225798(0x10, 0x10C, 0x281FE0, 0x281F80), keeping the result at gp - 0x77C0;
// returns 1 unless it is negative.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281DB8, Register225798Type10C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0x10u, 0x10Cu, 0x281FE0u, 0x281F80u});
    const uint64_t got = reg64(ctx, 2);
    const uint32_t negative = static_cast<int64_t>(got) < 0 ? 1u : 0u;
    setReg(ctx, 3, negative);
    g.st32(reg(ctx, 28) - 0x77C0u, static_cast<uint32_t>(got));
    return ret(ctx, negative ^ 1u);
}
