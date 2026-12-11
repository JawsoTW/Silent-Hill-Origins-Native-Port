// 0x1DE690 Call255168With1DE650(obj, x): 0x255168(obj, 0x1DE650 (a callback), x); returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE690, Call255168With1DE650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 0x1DE650u);
    call(rdram, ctx, runtime, 0x255168u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
