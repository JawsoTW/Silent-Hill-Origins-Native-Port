// 0x1D2E08 CallHook339B68(a, b): when the function pointer at 0x339B68 is set, returns its result for (a, b, word at
// 0x339B6C); otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2E08, CallHook339B68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x339B68u);
    if (fn == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 6, g.ld32(0x339B6Cu));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
