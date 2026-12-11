// 0x158620 FileStatics_158620(initialize, priority): the file's static setup and teardown, only for priority
// 0xFFFF. Setup: the float 0x6BF078 = func_26C680 (0x26C680)(0.7853982f, pi / 4), the word 0x6BF07C =
// func_1FC9A8 (0x1FC9A8)(0x692C50), ClearRef (0x1FEF98)(0x6BF080). Teardown: DeletingDtor_1FEFB0 (0x1FEFB0)(0x6BF080, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158620, FileStatics_158620, ps2x_decomp::Calls)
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
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF080u, 2});
        retVoid(ctx);
        return;
    }
    ctx->f[12] = asFloat(0x3F490FDBu);
    call(rdram, ctx, runtime, 0x26C680u);
    g.stf(0x6BF078u, ctx->f[0]);
    const uint32_t value = call(rdram, ctx, runtime, 0x1FC9A8u, {0x692C50u});
    g.st32(0x6BF07Cu, value);
    call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF080u});
    retVoid(ctx);
}
