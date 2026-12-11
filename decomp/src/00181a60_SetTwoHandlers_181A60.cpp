// 0x181A60 SetTwoHandlers_181A60(x): func_2F88B0 (0x2F88B0)(1, 0x8010, 0xF81, x), then the same with 0x1081;
// returns what the second returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181A60, SetTwoHandlers_181A60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    setReg64(ctx, 7, x);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, 0xF81});
    setReg64(ctx, 7, x);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, 0x1081});
    retVoid(ctx);
}
