// 0x1D0A38 HookNamed6A0A58(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0A58 (a name));
// if found, 0x1AF228(obj, 3, 0x1D0A90 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0A38, HookNamed6A0A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0A58u});
    const uint64_t obj = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1D0A90u);
    setReg(ctx, 5, 3u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
