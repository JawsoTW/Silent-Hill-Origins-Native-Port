// 0x1F0B90 HandlerCall1F0158_1F0B90(): an interrupt handler: 0x1F0158(the word at 0x33E850); then sync; ei; returns -1.
// 0x10-byte frame: ra +0.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0B90, HandlerCall1F0158_1F0B90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 4, g.ld32(0x33E850u));
    call(rdram, ctx, runtime, 0x1F0158u);
    ctx->cop0_status |= 0x10000u; // ei
    setReg64(ctx, 31, g.ld64(sp));
    setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
    retVoid(ctx);
}
