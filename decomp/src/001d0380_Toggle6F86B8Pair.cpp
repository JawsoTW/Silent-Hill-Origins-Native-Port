// 0x1D0380 Toggle6F86B8Pair(on, id): only for id 0xFFFF (v0 is left as 0xFFFF otherwise): on not 0:
// 0x1FEF98(0x6F86B8) and 0x1FEF98(0x6F86C0); on 0: 0x1FEFB0(0x6F86C0, 2) and 0x1FEFB0(0x6F86B8, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0380, Toggle6F86B8Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F86B8u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F86C0u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F86C0u, 2u});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F86B8u, 2u});
    }
    retVoid(ctx);
}
