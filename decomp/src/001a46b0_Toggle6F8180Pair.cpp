// 0x1A46B0 Toggle6F8180Pair(on, id): only for id 0xFFFF (v0 is left as 0xFFFF otherwise): on not 0:
// 0x1FEF98(0x6F8180), 0x1FEF98(0x6F8188) and the word at 0x6F8190 = 0x1FC9A8(0x69B148); on 0:
// 0x1FEFB0(0x6F8188, 2) and 0x1FEFB0(0x6F8180, 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A46B0, Toggle6F8180Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8180u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6F8188u});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x69B148u});
        g.st32(0x6F8190u, reg(ctx, 2));
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8188u, 2u});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6F8180u, 2u});
    }
    retVoid(ctx);
}
