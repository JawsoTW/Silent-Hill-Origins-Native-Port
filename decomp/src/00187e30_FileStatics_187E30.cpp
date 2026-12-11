// 0x187E30 FileStatics_187E30(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the five refs
// 0x6CBCF0 .. 0x6CBD10 (ClearRef (0x1FEF98)); initialize == 0 destroys them in reverse order (DeletingDtor
// (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187E30, FileStatics_187E30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        for (uint32_t ref = 0x6CBCF0u; ref <= 0x6CBD10u; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (uint32_t ref = 0x6CBD10u; ref >= 0x6CBCF0u; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
