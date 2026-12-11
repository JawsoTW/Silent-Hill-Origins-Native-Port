// 0x1372A0 CallThenSetFlag338B48_1372A0(...): func_124850 (0x124850), then the word at 0x338B48 = 1;
// returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1372A0, CallThenSetFlag338B48_1372A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x124850u);
    setReg(ctx, 3, 0x340000u);
    g.st32(0x338B48u, 1);
    ret(ctx, 1);
}
