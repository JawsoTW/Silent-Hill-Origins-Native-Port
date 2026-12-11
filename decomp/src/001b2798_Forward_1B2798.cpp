// 0x1B2798 Forward_1B2798(obj, msg): obj+0x154 = t = 0x1AF240(obj+0x158); unless msg[0] is 0x32, t's method 0x4C
// (vtable at +0x258) gets msg.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2798, Forward_1B2798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t t = call(rdram, ctx, runtime, 0x1AF240u, {g.ld32(obj + 0x158u)});
    g.st32(obj + 0x154u, t);
    setReg(ctx, 6, t);
    setReg(ctx, 5, msg);
    const bool hasTarget = reg64(ctx, 2) != 0;
    setReg(ctx, 2, g.ld32(msg) ^ 0x32u);
    if (g.ld32(msg) != 0x32u && hasTarget)
    {
        const uint32_t vt = g.ld32(t + 0x258u);
        const uint32_t self = t + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x48u))));
        call(rdram, ctx, runtime, g.ld32(vt + 0x4Cu), {self, msg, t});
    }
    retVoid(ctx);
}
