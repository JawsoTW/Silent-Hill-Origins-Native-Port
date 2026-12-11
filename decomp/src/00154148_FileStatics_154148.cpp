// 0x154148 FileStatics_154148(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BF010 = func_1FC9A8 (0x1FC9A8)(0x692838), func_1FE1A8 (0x1FE1A8)(0x6BF018, 0x692838, 0x1541D8,
// 0x4C), ClearRef (0x1FEF98)(0x6BF020). Teardown: DeletingDtor_1FEFB0 (0x1FEFB0)(0x6BF020, 2), func_1FD730
// (0x1FD730)(0x6BF018, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154148, FileStatics_154148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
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
        g.st32(0x6BF010u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x692838u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF018u, 0x692838u, 0x1541D8u, 0x4C});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF020u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF020u, 2});
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF018u, 2});
    }
    retVoid(ctx);
}
