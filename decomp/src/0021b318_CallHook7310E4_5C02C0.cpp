// 0x21B318 CallHook7310E4_5C02C0(x): calls the function pointer at 0x7310E4 with (word at 0x5C02C0, x).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B318, CallHook7310E4_5C02C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E4u);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    setReg(ctx, 4, g.ld32(0x5C02C0u));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
