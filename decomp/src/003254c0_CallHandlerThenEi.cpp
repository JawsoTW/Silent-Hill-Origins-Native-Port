// 0x3254C0 CallHandlerThenEi(_, handler): runs an interrupt handler {fn, arg} (when fn is set) as fn(arg) with the
// library's gp *0x72D280 (the caller's gp put back after), then turns interrupts back on (sync; ei)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3254C0, CallHandlerThenEi, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t handler = arg(ctx, 1);
    if (const uint32_t fn = g.ld32(handler))
    {
        const uint64_t savedGp = reg64(ctx, 28);
        setReg(ctx, 28, g.ld32(0x72D280u));
        call(rdram, ctx, runtime, fn, {g.ld32(handler + 4u)});
        setReg64(ctx, 28, savedGp);
    }
    ctx->cop0_status |= 0x10000u; // ei
    retVoid(ctx);
}
