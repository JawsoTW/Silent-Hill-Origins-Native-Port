// 0x1B9D00 Stop_1B9D00(obj): +0x20 = 0; 0x1B4C98(+0x270's object); with a sound playing (+0x26C) it is stopped,
// 0x190318(the word at 0x338B2C, id at +0x268), and +0x26C cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9D00, Stop_1B9D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x1B4C98u, {g.ld32(obj + 0x270u)});
    const uint32_t playing = g.ld32(obj + 0x26Cu);
    setReg(ctx, 2, 0x340000u); // lui in the branch delay slot
    if (playing != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x268u));
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu)});
        g.st32(obj + 0x26Cu, 0);
    }
    retVoid(ctx);
}
