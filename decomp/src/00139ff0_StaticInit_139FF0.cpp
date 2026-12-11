// 0x139FF0 StaticInit_139FF0(init, priority): the file's statics, for priority 0xFFFF only: on init func_1FEF98
// (0x1FEF98) for the eight ids 0x6B4758 to 0x6B4790, *0x6B4798 = func_1FC9A8 (0x1FC9A8)(0x68ECD8) and the pool
// func_1FE1A8 (0x1FE1A8)(0x6B47A0, 0x68ECD8, 0x13A148, 0x1D4); on exit func_1FD730 (0x1FD730)(0x6B47A0, 2) and
// func_1FEFB0 (0x1FEFB0)(id, 2) for the ids in reverse
#include "ps2x_decomp.h"

PS2X_DECOMP(0x139FF0, StaticInit_139FF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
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
        for (uint32_t id = 0x6B4758u; id <= 0x6B4790u; id += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {id});
        g.st32(0x6B4798u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68ECD8u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B47A0u, 0x68ECD8u, 0x13A148u, 0x1D4});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6B47A0u, 2});
        for (uint32_t id = 0x6B4790u; id >= 0x6B4758u; id -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {id, 2});
    }
    retVoid(ctx);
}
