// 0x1C3D20 Start_1C3D20(obj): runs 0x1AEFE0(obj); with an effect at +0x264 that 0x180F90() says is not busy, starts
// it: 0x180DF8(effect, +0x26C set?).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3D20, Start_1C3D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEFE0u, {});
    const uint32_t effect = g.ld32(obj + 0x264u);
    if (effect == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t looped = g.ld32(obj + 0x26Cu) != 0 ? 1u : 0u;
    call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(obj + 0x264u), looped});
    retVoid(ctx);
}
