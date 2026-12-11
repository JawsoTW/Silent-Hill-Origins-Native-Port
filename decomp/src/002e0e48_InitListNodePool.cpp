// 0x2E0E48 InitListNodePool(): makes the pool 0x7080E0 of 0xC-byte list nodes (0x2E09C0(0xC, 0x20, 0x0, 0, pool,
// 0x40804)) and marks it made (gp-0x73CC = 1, only when it works). Returns 1, or 0 when the pool could not be
// made. 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2E0E40 starts with 2 dead
// instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E0E48, InitListNodePool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    setReg(ctx, 4, 0xC);
    setReg(ctx, 5, 0x20);
    setReg(ctx, 6, 0x0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0x7080E0u);
    setReg(ctx, 9, 0x40804u);
    call(rdram, ctx, runtime, 0x2E09C0u);
    const bool made = reg64(ctx, 2) != 0;
    if (made)
        g.st32(reg(ctx, 28) - 0x73CCu, 1);
    setReg(ctx, 2, made ? 1u : 0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
