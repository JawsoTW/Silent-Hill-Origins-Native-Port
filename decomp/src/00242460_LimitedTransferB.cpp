// 0x242460 LimitedTransferB(handler, count, data): count 0 returns 0. Otherwise n = count, but at
// most the limit at gp-0x7B08; calls handler->fn (+0)(3, 0x8, n, 1, handler->word_4, data) and returns n when
// that returned nonzero, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x242460, LimitedTransferB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t handler = reg64(ctx, 4), count = reg64(ctx, 5), data = reg64(ctx, 6);
    setReg64(ctx, 2, handler);
    setReg64(ctx, 9, data);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t h = static_cast<uint32_t>(handler);
    const uint64_t limit = sext(g.ld32(reg(ctx, 28) - 0x7B08u));
    const uint64_t n = limit < count ? limit : count; // sltu on whole registers
    const uint32_t fn = g.ld32(h);
    setReg(ctx, 8, g.ld32(h + 0x4u));
    setReg(ctx, 3, limit < count ? 1 : 0);
    setReg(ctx, 2, fn);
    setReg64(ctx, 6, n);
    setReg(ctx, 4, 3);
    setReg(ctx, 5, 0x8);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, fn);
    const bool ok = reg64(ctx, 2) != 0;
    setReg64(ctx, 3, reg64(ctx, 2));
    setReg64(ctx, 2, ok ? n : 0);
    ctx->pc = reg(ctx, 31);
}
