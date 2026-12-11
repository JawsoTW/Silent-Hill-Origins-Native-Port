// 0x1D8EF8 StartTickTimer_1D8EF8(): adds 0x1D8EA0 as the INTC handler for timer 0 (0x321000 AddIntcHandler(9,
// 0x1D8EA0, 0); the id goes to 0x339DC0), clears T0_COUNT, T0_COMP and T0_HOLD, sets T0_MODE = 0x281 (bus clock / 256,
// count enabled, overflow interrupt on) and enables the interrupt (0x321DC0 EnableIntc(9)). 0x10-byte frame: ra +0.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8EF8, StartTickTimer_1D8EF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    g.st32(0x339DC0u, call(rdram, ctx, runtime, 0x321000u, {9u, 0x1D8EA0u, 0u})); // AddIntcHandler
    g.st32(0x10000000u, 0u); // T0_COUNT
    g.st32(0x10000020u, 0u); // T0_COMP
    g.st32(0x10000030u, 0u); // T0_HOLD
    g.st32(0x10000010u, 0x281u); // T0_MODE
    setReg(ctx, 2, 0x281u);
    setReg(ctx, 3, 0x10000010u);
    setReg(ctx, 5, 0x10000000u);
    setReg(ctx, 4, 9u);
    call(rdram, ctx, runtime, 0x321DC0u); // EnableIntc(9)
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
