// 0x190440 CallWithFieldsC0C4_190440(a0, obj, c): func_18DBA8 (0x18DBA8)(a0, obj->+0xC4, obj->+0xC0, c, 0);
// returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190440, CallWithFieldsC0C4_190440, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg64(ctx, 8, 0);
    setReg(ctx, 6, g.ld32(obj + 0xC0));
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    call(rdram, ctx, runtime, 0x18DBA8u);
    retVoid(ctx);
}
