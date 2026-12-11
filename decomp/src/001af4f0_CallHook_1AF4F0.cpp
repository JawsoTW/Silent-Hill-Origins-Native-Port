// 0x1AF4F0 CallHook_1AF4F0(obj, i): the hook at obj+0x110 + i*4 called with i, its result returned; 1 when unset.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF4F0, CallHook_1AF4F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t hook = g.ld32(obj + (i << 2) + 0x110u);
    setReg(ctx, 5, obj);
    if (hook == 0)
    {
        setReg(ctx, 4, 1);
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, hook, {i});
    setReg(ctx, 4, reg(ctx, 2));
    retVoid(ctx);
}
