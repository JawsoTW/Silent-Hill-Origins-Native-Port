// 0x1810C8 CallOn6BFA38_1810C8(): func_180CA0 (0x180CA0)(0x6BFA38, 2); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1810C8, CallOn6BFA38_1810C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x180CA0u, {0x6BFA38u, 2});
    retVoid(ctx);
}
