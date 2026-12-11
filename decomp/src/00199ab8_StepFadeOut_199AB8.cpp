// 0x199AB8 StepFadeOut_199AB8(obj): in state +0x70 = 1 the volume steps toward 0, in state 2 toward obj->+0x40 (f),
// at the speed +0x5C (StepVolume6A0 (0x1D9598)(target f12, speed f13)). When it gets there the state goes to 0 and the
// sound handle +0x74 is stopped ({handle, 0} on the stack to NotifyAndRelease (0x1FF460), unless it is the null handle
// at 0x701A70 or empty). Other states return 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199AB8, StepFadeOut_199AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t state = g.ld32(obj + 0x70);
    if (state == 1)
        ctx->f[12] = 0.0f;
    else if (state == 2)
        ctx->f[12] = g.ldf(obj + 0x40);
    else
        return ret(ctx, 2u);
    ctx->f[13] = g.ldf(obj + 0x5C);
    call(rdram, ctx, runtime, 0x1D9598u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    g.st32(obj + 0x70, 0);
    const uint32_t handle = g.ld32(obj + 0x74), none = g.ld32(0x701A70u);
    if (handle == none)
        return ret(ctx, none);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0u);
    const uint32_t pair = frame.at(0);
    g.st32(pair, handle);
    g.st32(pair + 4, 0);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
