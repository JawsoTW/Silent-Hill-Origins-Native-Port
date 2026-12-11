// 0x1E3A40 VcallOf24CB50Slot4_2(obj, ...): t = 0x24CB50(obj, ...), then the function at t+4 is called with obj (as
// 0x1EA058 without the null test).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3A40, VcallOf24CB50Slot4_2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
