// 0x194410 ClearPendingFlags_194410(): when the flag at 0x338B48 is set, func_180ED8 (0x180ED8); the flags at
// 0x338B48 and 0x338B40 are cleared
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194410, ClearPendingFlags_194410, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x338B48u) != 0)
        call(rdram, ctx, runtime, 0x180ED8u);
    g.st32(0x338B48u, 0);
    g.st32(0x338B40u, 0);
    setReg(ctx, 2, 0x340000u);
    retVoid(ctx);
}
