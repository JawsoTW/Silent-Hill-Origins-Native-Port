// 0x1B30C8 StaticInit_1B30C8(init, priority): for priority 0xFFFF: init sets *0x6F8620 = 0x1FC9A8(0x69C220) and builds
// the table at 0x6F8628 (0x1FE1A8(table, 0x69C220, 0x1B3140, 0x90)); exit destroys it (0x1FD730(table, 2)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B30C8, StaticInit_1B30C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) == 0)
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F8628u, 2});
        retVoid(ctx);
        return;
    }
    g.st32(0x6F8620u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69C220u}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8628u, 0x69C220u, 0x1B3140u, 0x90u});
    retVoid(ctx);
}
