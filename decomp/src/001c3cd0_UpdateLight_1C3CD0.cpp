// 0x1C3CD0 UpdateLight_1C3CD0(obj): when it has a light (+0x264) and 0x180F90() is 0, switches the light on or off
// from +0x26C (0x180DF8(light, on)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3CD0, UpdateLight_1C3CD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x264u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(obj + 0x264u), g.ld32(obj + 0x26Cu) != 0 ? 1u : 0u});
    retVoid(ctx);
}
