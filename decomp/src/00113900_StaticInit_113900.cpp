// 0x113900 StaticInit_113900(init, priority): the file's statics, for priority 0xFFFF only: on init *0x6B44C4 =
// func_1FC9A8 (0x1FC9A8)(0x68AB40) and func_1FEF98 (0x1FEF98) for the ten ids 0x6B44C8 to 0x6B4510; on exit
// func_1FEFB0 (0x1FEFB0)(id, 2) for them in reverse
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113900, StaticInit_113900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        g.st32(0x6B44C4u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68AB40u}));
        for (uint32_t id = 0x6B44C8u; id <= 0x6B4510u; id += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {id});
    }
    else
    {
        for (uint32_t id = 0x6B4510u; id >= 0x6B44C8u; id -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {id, 2});
    }
    retVoid(ctx);
}
