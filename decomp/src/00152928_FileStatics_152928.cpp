// 0x152928 FileStatics_152928(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the word 0x6BEFD8 = func_1FC9A8 (0x1FC9A8)(0x6925E8), func_1FE1A8 (0x1FE1A8)(0x6BEFE0, 0x6925E8, 0x1529F0,
// 0x150), then the refs 0x6BEFE8, 0x6BEFF0, 0x6BEFF8 cleared (ClearRef (0x1FEF98)). Teardown: DeletingDtor_1FEFB0
// (0x1FEFB0)(ref, 2) for the refs in the other order, then func_1FD730 (0x1FD730)(0x6BEFE0, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152928, FileStatics_152928, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize != 0)
    {
        g.st32(0x6BEFD8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6925E8u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BEFE0u, 0x6925E8u, 0x1529F0u, 0x150});
        for (const uint32_t ref : {0x6BEFE8u, 0x6BEFF0u, 0x6BEFF8u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6BEFF8u, 0x6BEFF0u, 0x6BEFE8u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BEFE0u, 2});
    }
    retVoid(ctx);
}
