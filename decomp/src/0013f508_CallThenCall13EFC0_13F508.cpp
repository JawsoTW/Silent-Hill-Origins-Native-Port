// 0x13F508 CallThenCall13EFC0_13F508(obj, x): func_1004C8 (0x1004C8)(obj, x), then func_13EFC0 (0x13EFC0)(obj,
// x); returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F508, CallThenCall13EFC0_13F508, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1004C8u);
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, x);
    call(rdram, ctx, runtime, 0x13EFC0u);
    retVoid(ctx);
}
