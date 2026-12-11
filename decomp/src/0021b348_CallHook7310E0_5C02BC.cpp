// 0x21B348 CallHook7310E0_5C02BC(): calls the function pointer at 0x7310E0 with (word at 0x5C02BC, 5).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B348, CallHook7310E0_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, fn, {g.ld32(0x5C02BCu), 5u});
    retVoid(ctx);
}
