// 0x262460 ResetScaleIfFlag2(obj): when bit 2 of the byte at +2 is set, 0x261F38(obj, NULL) with f12 = f13 = 1.0;
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x262460, ResetScaleIfFlag2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld8(obj + 2u) & 2u;
    setReg(ctx, 2, flag);
    setReg(ctx, 5, 0);
    if (flag != 0)
    {
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[12] = 1.0f;
        ctx->f[13] = 1.0f;
        call(rdram, ctx, runtime, 0x261F38u);
    }
    return ret(ctx, obj);
}
