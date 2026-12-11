// 0x1B3FE0 CallHook730FF8_4(a, b): when a is not 0, calls the function pointer at 0x730FF8 with (4, a, b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3FE0, CallHook730FF8_4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 6, reg64(ctx, 5));
    if (reg64(ctx, 4) != 0)
    {
        const uint32_t fn = g.ld32(0x730FF8u);
        setReg64(ctx, 5, reg64(ctx, 4));
        setReg(ctx, 2, fn);
        setReg(ctx, 4, 4);
        call(rdram, ctx, runtime, fn);
    }
    retVoid(ctx);
}
