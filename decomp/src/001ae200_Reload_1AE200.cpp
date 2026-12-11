// 0x1AE200 Reload_1AE200(a0, name, slot): 0 for no name; r = 0x1F3648(name, 1); when r is 0 the old *slot is freed
// (0x2022E0) and *slot = 0x206EA8(name, 0, 0). Returns r.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE200, Reload_1AE200, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 1), slot = arg(ctx, 2);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1F3648u, {name, 1});
    if (reg64(ctx, 2) == 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
        g.st32(slot, call(rdram, ctx, runtime, 0x206EA8u, {name, 0, 0}));
    }
    retVoid(ctx);
}
