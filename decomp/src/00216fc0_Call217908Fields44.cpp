// 0x216FC0 Call217908Fields44(obj, a, b): 0x217908(a, b, obj + 0x44, obj + 0x48).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216FC0, Call217908Fields44, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg(ctx, 6, obj + 0x44u);
    setReg(ctx, 7, obj + 0x48u);
    call(rdram, ctx, runtime, 0x217908u);
    retVoid(ctx);
}
