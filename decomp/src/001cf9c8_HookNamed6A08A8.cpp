// 0x1CF9C8 HookNamed6A08A8(owner): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A08A8 (a name));
// if found, 0x1AF228(obj, 0x1B3898(...), 0x1CFA38 (the handler)). Returns 1 (also when not found), 0 for a null owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF9C8, HookNamed6A08A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A08A8u});
    const uint64_t obj = reg64(ctx, 2);
    if (obj == 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1B3898u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, obj);
    setReg(ctx, 6, 0x1CFA38u);
    call(rdram, ctx, runtime, 0x1AF228u);
    ret(ctx, 1);
}
