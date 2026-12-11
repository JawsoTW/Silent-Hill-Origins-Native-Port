// 0x2DAFA8 InitSoundEntryPool(): empties the list at gp-0x7028 (next / prev both pointing at itself) and makes the
// pool 0x707C70 of 0x28-byte entries (0x2E09C0(0x28, 0x10, 0x40, 0, pool, 0x4080A)); marks the sound system
// started (gp-0x749C = 1, only when it works). Returns 1, or 0 when the pool could not be made.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2DAFA0 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DAFA8, InitSoundEntryPool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t gp = reg(ctx, 28), list = gp - 0x7028u;
    g.st32(gp - 0x7024u, list);
    g.st32(list, list);
    setReg(ctx, 4, 0x28);
    setReg(ctx, 5, 0x10);
    setReg(ctx, 6, 0x40);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x707C70u);
    setReg(ctx, 9, 0x4080Au);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(gp - 0x749Cu, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
