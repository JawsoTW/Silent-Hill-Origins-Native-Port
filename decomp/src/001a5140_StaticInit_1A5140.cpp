// 0x1A5140 StaticInit_1A5140(init, priority): for priority 0xFFFF: init sets *0x6F8198 = 0x1FC9A8(0x69B290) and builds
// the table at 0x6F81A0 (0x1FE1A8(table, 0x69B290, 0x1A51B8, 0x5C)); exit destroys it (0x1FD730(table, 2)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5140, StaticInit_1A5140, ps2x_decomp::Calls)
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
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F81A0u, 2});
        retVoid(ctx);
        return;
    }
    g.st32(0x6F8198u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69B290u}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F81A0u, 0x69B290u, 0x1A51B8u, 0x5Cu});
    retVoid(ctx);
}
