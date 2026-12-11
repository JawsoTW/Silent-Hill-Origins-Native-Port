// 0x13C2A8 ReplaceField40_13C2A8(obj, item): func_226348 (0x226348)(the old obj->+0x40) when there is one;
// then obj->+0x40 = item; returns what the call returned (v0 is left as it was when there was none)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C2A8, ReplaceField40_13C2A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t old = g.ld32(obj + 0x40);
    setReg(ctx, 4, old);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x226348u);
        g.st32(obj + 0x40, 0);
    }
    g.st32(obj + 0x40, item);
    retVoid(ctx);
}
