// 0x2DF240 InitVoicePool(): makes the pool 0x708068 of 0x5C-byte voices (0x2E09C0(0x5C, 0x10, 0x40, 0, pool,
// 0x40806)) and marks it made (gp-0x7410 = 1, only when it works). Returns 1, or 0 when the pool could not be
// made. 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2DF230 starts with 4 dead
// instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DF240, InitVoicePool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    setReg(ctx, 4, 0x5C);
    setReg(ctx, 5, 0x10);
    setReg(ctx, 6, 0x40);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x708068u);
    setReg(ctx, 9, 0x40806u);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(reg(ctx, 28) - 0x7410u, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
