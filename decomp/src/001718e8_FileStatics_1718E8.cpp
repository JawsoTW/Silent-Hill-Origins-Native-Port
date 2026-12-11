// 0x1718E8 FileStatics_1718E8(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BF770 = func_1FC9A8 (0x1FC9A8)(0x695770), func_1FE1A8 (0x1FE1A8)(0x6BF778, 0x695770, 0x171978,
// 0x120), the word 0x6BF77C = func_1FC9A8(0x695780). Teardown: func_1FD730 (0x1FD730)(0x6BF778, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1718E8, FileStatics_1718E8, ps2x_decomp::Calls)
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
    if (initialize == 0)
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF778u, 2});
        retVoid(ctx);
        return;
    }
    g.st32(0x6BF770u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695770u}));
    call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF778u, 0x695770u, 0x171978u, 0x120});
    g.st32(0x6BF77Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695780u}));
    retVoid(ctx);
}
