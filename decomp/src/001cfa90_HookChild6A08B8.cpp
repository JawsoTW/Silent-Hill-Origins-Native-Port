// 0x1CFA90 HookChild6A08B8(obj): returns 0 for no obj. Else if the child named by 0x6A08B8 (0x1B2650(obj, name)) is
// found, it gets two handlers: 0x1AF228(child, 0x1B3888(), 0x1CFB20) and 0x1AF228(child, 0x1B3898(), 0x1CFB78) (event
// ids from those calls). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CFA90, HookChild6A08B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, 0x6A08B8u);
    call(rdram, ctx, runtime, 0x1B2650u);
    const uint64_t child = reg64(ctx, 2);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x1B3888u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, child);
        setReg(ctx, 6, 0x1CFB20u);
        call(rdram, ctx, runtime, 0x1AF228u);
        call(rdram, ctx, runtime, 0x1B3898u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, child);
        setReg(ctx, 6, 0x1CFB78u);
        call(rdram, ctx, runtime, 0x1AF228u);
    }
    ret(ctx, 1);
}
