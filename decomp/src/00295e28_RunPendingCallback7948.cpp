// 0x295E28 RunPendingCallback7948(): when a callback is set at 0x707948 and the busy word at 0x67E7E4 is 0, calls it
// with the argument at 0x707950 and the callback's own gp (0x70794C) in gp; gp is put back afterwards.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295E28, RunPendingCallback7948, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t fn = g.ld32(0x707948u);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 5, fn);
    if (fn == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t busy = g.ld32(0x67E7E4u);
    setReg(ctx, 2, 0x680000u);
    setReg(ctx, 3, busy);
    if (busy != 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint64_t savedGp = reg64(ctx, 28);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 28, g.ld32(0x70794Cu));
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 4, g.ld32(0x707950u));
    call(rdram, ctx, runtime, fn);
    setReg64(ctx, 28, savedGp);
    ctx->pc = reg(ctx, 31);
}
