// 0x1F61E0 Start_1F61E0(): the program entry point (crt0 _start). Clears every GPR (all 128 bits, sp and ra too),
// HI / LO (both pipelines), SA, the FPU registers, the FPU accumulator and FCR31; clears the BSS 0x6B3E80-0x735F0C
// 16 bytes at a time (the last store lands on the first address at or past the end); sets gp = 0x6BB070 and starts the
// main thread (syscall 0x3C SetupThread(gp, -1, 0x40000, 0x701880, 0x1F63A8); its result is the new sp); sets the
// heap (syscall 0x3D SetupHeap(0x735F0C, -1)); runs 0x327100 (the C library start-up) and 0x3215A0(0) (FlushCache);
// enables interrupts; calls main (0x1F5DD0) with argc / argv from 0x701880 / 0x701884 and leaves through 0x327310
// (exit) with what main returns.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x1F61E0, Start_1F61E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (int r = 1; r < 32; ++r)
        std::memset(&ctx->r[r], 0, 16); // padduw rN, zero, zero
    ctx->hi = ctx->lo = 0;
    ctx->hi1 = ctx->lo1 = 0;
    ctx->sa = 0;
    for (int f = 0; f < 32; ++f)
        ctx->f[f] = 0.0f;
    ctx->f_acc = 0.0f; // adda.s f0, f1
    ctx->fcr31 = 0;    // ctc1 zero, FCR31
    // clear the BSS
    constexpr uint32_t kBssEnd = 0x735F0Cu;
    uint32_t p = 0x6B3E80u;
    bool more;
    do
    {
        g.st64(p, 0u);
        g.st64(p + 8u, 0u);
        more = p < kBssEnd;
        p += 0x10u;
    } while (more);
    setReg(ctx, 2, p);
    setReg(ctx, 3, kBssEnd);
    // the main thread
    setReg(ctx, 4, 0x6BB070u);
    setReg64(ctx, 5, 0xFFFFFFFFFFFFFFFFull);
    setReg(ctx, 6, 0x40000u);
    setReg(ctx, 7, 0x701880u);
    setReg(ctx, 8, 0x1F63A8u);
    setReg(ctx, 28, 0x6BB070u); // gp
    setReg(ctx, 3, 0x3Cu);
    ctx->pc = 0x1F6354u;
    runtime->handleSyscall(rdram, ctx, 0u); // SetupThread
    setReg64(ctx, 29, reg64(ctx, 2));        // its result is the stack
    setReg(ctx, 4, kBssEnd);
    setReg64(ctx, 5, 0xFFFFFFFFFFFFFFFFull);
    setReg(ctx, 3, 0x3Du);
    ctx->pc = 0x1F6370u;
    runtime->handleSyscall(rdram, ctx, 0u); // SetupHeap
    // port 9713: SetupHeap put the heap in the memory window (guest 0x02000000 up): the heap end sbrk grows from
    // (0x687544, newlib's, first set by the ELF to the BSS end) starts there. The game itself ignores the result.
    if (reg(ctx, 2) >= 0x02000000u && reg(ctx, 2) < 0x10000000u)
        g.st32(0x687544u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x327100u);
    call(rdram, ctx, runtime, 0x3215A0u, {0u}); // FlushCache(0)
    ctx->cop0_status |= 0x10000u;               // ei
    setReg(ctx, 2, 0x701880u);
    setReg(ctx, 4, g.ld32(0x701880u)); // argc
    setReg(ctx, 5, 0x701884u);         // argv
    call(rdram, ctx, runtime, 0x1F5DD0u); // main
    setReg(ctx, 31, 0x1F6398u);          // the jal's link stays in ra
    setReg64(ctx, 4, reg64(ctx, 2));
    ctx->pc = 0x327310u; // j exit(main's result)
}
