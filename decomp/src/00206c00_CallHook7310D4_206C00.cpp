// 0x206C00 CallHook7310D4_206C00(...): calls the function pointer at 0x7310D4, arguments passed on (same code as
// 0x203448).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206C00, CallHook7310D4_206C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
