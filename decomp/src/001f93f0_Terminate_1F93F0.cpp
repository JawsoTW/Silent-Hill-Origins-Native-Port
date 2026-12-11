// 0x1F93F0 Terminate_1F93F0(): std::terminate: calls the terminate handler (the word at 0x5BEC50), which never comes back.
// 0x10 bytes are taken off sp and ra is saved at +0, then never given back: the code after the call is the start
// of the next function (0x1F9408), which the game runs with ra = 0x1F9408 (the call's link) and this frame still in place.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F93F0, Terminate_1F93F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10u; // no Frame: the frame is never popped
    setReg(ctx, 29, sp);
    setReg(ctx, 2, 0x5C0000u);
    const uint32_t handler = g.ld32(0x5BEC50u); // the terminate handler
    setReg(ctx, 3, handler);
    g.st64(sp, reg64(ctx, 31));
    call(rdram, ctx, runtime, handler);
    setReg(ctx, 31, 0x1F9408u); // falls into the next function
    ctx->pc = 0x1F9408u;
}
