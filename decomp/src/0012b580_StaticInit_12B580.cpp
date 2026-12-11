// 0x12B580 StaticInit_12B580(initialize, priority): the file's static setup, only for priority 0xFFFF:
// initialize -> the member at 0x6B4668 set up (func_1FEF98 (0x1FEF98)), *0x6B4670 = func_1FC9A8 (0x1FC9A8)(the
// name 0x68CED0) and func_1FE1A8 (0x1FE1A8)(0x6B4678, the name, 0x12B630, 11664); otherwise undone
// (func_1FD730 (0x1FD730)(0x6B4678, 2), func_1FEFB0 (0x1FEFB0)(0x6B4668, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B580, StaticInit_12B580, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (arg(ctx, 1) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6B4668u});
        g.st32(0x6B4670u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68CED0u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4678u, 0x68CED0u, 0x12B630u, 11664});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B4678u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6B4668u, 2});
    }
    retVoid(ctx);
}
