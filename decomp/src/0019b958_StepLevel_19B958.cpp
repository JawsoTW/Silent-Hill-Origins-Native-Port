// 0x19B958 StepLevel_19B958(obj): in state +0x88 = 1 the level of obj->+0x40 steps toward 0, in state 2 toward the
// float +0x64, at the speed +0x74 (StepLevel58 (0x1D9860)(that, target f12, speed f13)). When it gets there the state
// goes to 0 and the level (+0x58) is kept at 0x6F8150; then a pending flag +0x98 is just cleared, otherwise the sound
// handle +0x8C is stopped ({handle, 0} on the stack to NotifyAndRelease (0x1FF460), unless it is the null handle at
// 0x701A70 or empty). States below 1 return 1, above 2 return 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19B958, StepLevel_19B958, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x88));
    if (state == 1)
        ctx->f[12] = 0.0f;
    else if (state < 2)
        return ret(ctx, 1u);
    else if (state == 2)
        ctx->f[12] = g.ldf(obj + 0x64);
    else
        return ret(ctx, 2u);
    ctx->f[13] = g.ldf(obj + 0x74);
    call(rdram, ctx, runtime, 0x1D9860u, {g.ld32(obj + 0x40)});
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    g.st32(obj + 0x88, 0);
    ctx->f[0] = g.ldf(g.ld32(obj + 0x40) + 0x58);
    g.stf(0x6F8150u, ctx->f[0]);
    if (const uint32_t pending = g.ld32(obj + 0x98); pending != 0)
    {
        g.st32(obj + 0x98, 0);
        return ret(ctx, pending);
    }
    const uint32_t handle = g.ld32(obj + 0x8C), none = g.ld32(0x701A70u);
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
