// 0x1D82C8 SetMode_339D94(on): the word at 0x339D94 = on, then 0x22DCD8(2 when on is not 0, else 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D82C8, SetMode_339D94, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339D94u, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x22DCD8u, {reg64(ctx, 4) != 0 ? 2u : 0u});
    retVoid(ctx);
}
