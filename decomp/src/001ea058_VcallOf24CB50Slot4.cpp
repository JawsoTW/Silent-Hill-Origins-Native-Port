// 0x1EA058 VcallOf24CB50Slot4(obj, ...): for a non-null obj (whole register): t = 0x24CB50(obj, ...), then the
// function at t+4 is called with obj. Else returns at once (v0 untouched).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EA058, VcallOf24CB50Slot4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
