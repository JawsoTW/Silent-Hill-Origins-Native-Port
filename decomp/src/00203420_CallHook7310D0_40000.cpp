// 0x203420 CallHook7310D0_40000(a): calls the function pointer at 0x7310D0 with (a, 0x40000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203420, CallHook7310D0_40000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310D0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0x40000u);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
