// 0x1FE548 Set701A68IfFFFF(a, id): when id is 0xFFFF and a is not 0, the word at 0x701A68 = 0x1FC9A8(0x6A3538).
// v0 is left as 0xFFFF otherwise, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE548, Set701A68IfFFFF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu || reg64(ctx, 4) == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    call(rdram, ctx, runtime, 0x1FC9A8u, {0x6A3538u});
    g.st32(0x701A68u, reg(ctx, 2));
    retVoid(ctx);
}
