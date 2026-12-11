// 0x1D8EA0 TimerOverflowHandler_1D8EA0(cause): the INTC handler for timer 0 (cause 9, added by 0x1D8EF8): when T0_MODE
// (0x10000010) shows an overflow (bit 0x800), writes the bit back to clear it and adds 0x10000 to the 64-bit tick
// count at 0x339DC8. Then sync; ei; returns 0.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

// port 5506: not checked in the game (flag Calls, though it calls nothing): the checker runs the recompiled one
// first, which clears the timer's overflow bit in the hardware register (the snapshot puts back RAM, not registers),
// so this one always saw no overflow there: a false MISMATCH (0x339DC8 not counted up).
PS2X_DECOMP(0x1D8EA0, TimerOverflowHandler_1D8EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kT0Mode = 0x10000010u;
    constexpr uint32_t kTicks = 0x339DC8u;
    setReg(ctx, 2, 0x10000000u);
    if (arg(ctx, 0) == 9u)
    {
        setReg(ctx, 2, kT0Mode);
        const uint32_t overflow = g.ld32(kT0Mode) & 0x800u;
        setReg(ctx, 3, overflow);
        if (overflow != 0)
        {
            const uint32_t mode = g.ld32(kT0Mode) | 0x800u; // write 1 to clear the overflow flag
            setReg(ctx, 3, mode);
            g.st32(kT0Mode, mode);
            setReg(ctx, 4, 0x340000u);
            setReg(ctx, 5, 0x10000u);
            const uint64_t ticks = g.ld64(kTicks) + 0x10000u;
            setReg64(ctx, 2, ticks);
            g.st64(kTicks, ticks);
        }
    }
    ctx->cop0_status |= 0x10000u; // ei
    ret(ctx, 0u);
}
