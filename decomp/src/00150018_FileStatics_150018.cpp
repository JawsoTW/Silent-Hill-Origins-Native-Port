// 0x150018 FileStatics_150018(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BEFB0 = func_1FC9A8 (0x1FC9A8)(0x692288), then the refs 0x6BEFB8, 0x6BEFC0, 0x6BEFC8 cleared
// (ClearRef (0x1FEF98)). Teardown: DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2) for them in the other order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150018, FileStatics_150018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize != 0)
    {
        g.st32(0x6BEFB0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692288u}));
        for (const uint32_t ref : {0x6BEFB8u, 0x6BEFC0u, 0x6BEFC8u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6BEFC8u, 0x6BEFC0u, 0x6BEFB8u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
