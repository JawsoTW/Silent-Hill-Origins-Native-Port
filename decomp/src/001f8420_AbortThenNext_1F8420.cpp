// 0x1F8420 AbortThenNext_1F8420(): calls 0x314EA8 (abort), which never comes back.
// 0x10 bytes are taken off sp and ra is saved at +0, then never given back: the code after the call is the start
// of the next function (0x1F8430), which the game runs with ra = 0x1F8430 (the call's link) and this frame still in place.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8420, AbortThenNext_1F8420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10u; // no Frame: the frame is never popped
    setReg(ctx, 29, sp);

    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x314EA8u); // abort()
    setReg(ctx, 31, 0x1F8430u); // falls into the next function
    ctx->pc = 0x1F8430u;
}
