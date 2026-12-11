// 0x1B6D90 Hold_1B6D90(obj, hold): with hold, obj+8 = 0x1B33F8(11); then obj+8's use count (+0x54) goes up for hold
// and down otherwise.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6D90, Hold_1B6D90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t hold = reg64(ctx, 5);
    if (hold != 0)
        g.st32(obj + 8u, call(rdram, ctx, runtime, 0x1B33F8u, {0xBu}));
    const uint32_t res = g.ld32(obj + 8u);
    if (res != 0)
    {
        const uint32_t n = g.ld32(res + 0x54u) + (hold != 0 ? 1u : 0xFFFFFFFFu);
        g.st32(res + 0x54u, n);
        setReg(ctx, 2, n);
    }
    retVoid(ctx);
}
