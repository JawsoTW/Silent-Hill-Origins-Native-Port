// 0x275158 CompleteRequest(request): finishes a pending request. NULL returns at once (v0 left as it was); one
// that is not active (+0x30 == 0) returns 1. If its state (+0x40) is already 1 (done) returns 1. Otherwise marks it
// done (state 1) and, when it has a completion callback (+0x48), calls callback(request, value, +0x38, old state,
// +0x4C) and returns what that returns, where value is the word at +0x10 for state 4 and the word at +0x44
// otherwise; with no callback returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x275158, CompleteRequest, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t request = reg64(ctx, 4);
    const uint32_t r = static_cast<uint32_t>(request);
    setReg64(ctx, 9, request);
    if (request == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (g.ld32(r + 0x30u) == 0)
        return ret(ctx, 1);
    const uint32_t state = g.ld32(r + 0x40u);
    setReg(ctx, 7, state);
    if (state == 1)
    {
        g.st32(r + 0x40u, 1);
        return ret(ctx, 1);
    }
    if (g.ld32(r + 0x48u) == 0)
    {
        g.st32(r + 0x40u, 1);
        return ret(ctx, 1);
    }
    const uint32_t value = state == 4 ? g.ld32(r + 0x10u) : g.ld32(r + 0x44u);
    const uint32_t callback = g.ld32(r + 0x48u);
    setReg64(ctx, 2, 1);
    setReg(ctx, 3, callback);
    g.st32(r + 0x40u, 1);
    call(rdram, ctx, runtime, callback, {r, value, g.ld32(r + 0x38u), state, g.ld32(r + 0x4Cu)});
    ctx->pc = reg(ctx, 31);
}
