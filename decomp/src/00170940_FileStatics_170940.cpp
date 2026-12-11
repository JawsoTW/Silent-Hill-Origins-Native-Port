// 0x170940 FileStatics_170940(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the refs
// 0x6BF738, 0x6BF740, 0x6BF748, 0x6BF750 (ClearRef (0x1FEF98)) and sets the word 0x6BF758 = func_1FC9A8
// (0x1FC9A8)(0x6953B8); initialize == 0 destroys the refs in reverse order (DeletingDtor (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170940, FileStatics_170940, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        for (const uint32_t ref : {0x6BF738u, 0x6BF740u, 0x6BF748u, 0x6BF750u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x6953B8u});
        g.st32(0x6BF758u, reg(ctx, 2));
    }
    else
    {
        for (const uint32_t ref : {0x6BF750u, 0x6BF748u, 0x6BF740u, 0x6BF738u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
