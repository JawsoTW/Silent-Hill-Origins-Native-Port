// 0x19A488 FileStatics_19A488(initialize, priority): the file's static setup and teardown, only for priority 0xFFFF.
// Setup: the refs 0x6F8110, 0x6F8118, 0x6F8120 and 0x6F8128 cleared (ClearRef (0x1FEF98)), the word 0x6F8130 =
// InternString (0x1FC9A8)(0x699F68), and NewNodeAndInsert (0x1FE1A8)(0x6F8138, 0x699F68, 0x19A570, 0x68). Teardown:
// func_1FD730 (0x1FD730)(0x6F8138, 2), then DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2) for the refs in the other order.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19A488, FileStatics_19A488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
        return retVoid(ctx);
    if (initialize != 0)
    {
        for (const uint32_t ref : {0x6F8110u, 0x6F8118u, 0x6F8120u, 0x6F8128u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        g.st32(0x6F8130u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x699F68u}));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8138u, 0x699F68u, 0x19A570u, 0x68});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6F8138u, 2});
        for (const uint32_t ref : {0x6F8128u, 0x6F8120u, 0x6F8118u, 0x6F8110u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
