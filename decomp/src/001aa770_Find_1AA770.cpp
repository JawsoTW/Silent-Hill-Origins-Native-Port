// 0x1AA770 Find_1AA770(a0, skip): 0 when skip is set; otherwise h = 0x1A5470(a0, 0) and, when found, 0x1A70F0(h).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA770, Find_1AA770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A5470u, {arg(ctx, 0), arg(ctx, 1)});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1A70F0u, {reg(ctx, 2)});
    retVoid(ctx);
}
