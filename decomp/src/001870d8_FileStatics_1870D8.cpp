// 0x1870D8 FileStatics_1870D8(initialize, priority): the file's static objects. Only for priority 0xFFFF:
// initialize != 0 sets the word 0x6CBCC0 = func_1FC9A8 (0x1FC9A8)(0x698780) and clears the refs 0x6CBCC8, 0x6CBCD0,
// 0x6CBCD8 (ClearRef (0x1FEF98)); initialize == 0 destroys them in reverse order (DeletingDtor (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1870D8, FileStatics_1870D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x698780u});
        g.st32(0x6CBCC0u, reg(ctx, 2));
        for (const uint32_t ref : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6CBCD8u, 0x6CBCD0u, 0x6CBCC8u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
