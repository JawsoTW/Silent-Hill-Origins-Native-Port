// 0x18FF58 FileStatics_18FF58(initialize, priority): the file's static setup and teardown, only for priority
// 0xFFFF: setup clears the refs 0x6CBD80, 0x6CBD88, 0x6CBD90 (ClearRef (0x1FEF98)); teardown destroys them in the
// other order (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18FF58, FileStatics_18FF58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize != 0)
    {
        for (const uint32_t ref : {0x6CBD80u, 0x6CBD88u, 0x6CBD90u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6CBD90u, 0x6CBD88u, 0x6CBD80u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
