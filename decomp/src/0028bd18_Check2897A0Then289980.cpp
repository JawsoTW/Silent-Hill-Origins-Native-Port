// 0x28BD18 Check2897A0Then289980(x, unused, pair {a, b}): 0 when 0x2897A0(x, a) gives 0; else 0x289980(x, a, b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28BD18, Check2897A0Then289980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0), pair = arg(ctx, 2);
    setReg(ctx, 5, g.ld32(pair));
    call(rdram, ctx, runtime, 0x2897A0u);
    const bool ok = reg64(ctx, 2) != 0;
    setReg(ctx, 4, x);
    if (!ok)
        return ret(ctx, 0);
    setReg(ctx, 6, g.ld32(pair + 4u));
    setReg(ctx, 5, g.ld32(pair));
    call(rdram, ctx, runtime, 0x289980u);
    ctx->pc = reg(ctx, 31);
}
