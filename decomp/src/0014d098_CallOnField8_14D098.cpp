// 0x14D098 CallOnField8_14D098(obj, on): when obj->+0x8 is set, func_255168 (0x255168)(it, 0x14CF78, on
// != 0); returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D098, CallOnField8_14D098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t target = g.ld32(arg(ctx, 0) + 8);
    const uint64_t on = reg64(ctx, 5);
    setReg(ctx, 4, target);
    setReg64(ctx, 6, on);
    if (target != 0)
        call(rdram, ctx, runtime, 0x255168u, {target, 0x14CF78u, on != 0 ? 1u : 0u});
    retVoid(ctx);
}
