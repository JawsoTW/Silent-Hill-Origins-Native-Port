// 0x1F8FC8 Throw_1F8FC8(): the SJLJ-free C++ throw (__throw): finds the handler for the exception being thrown and
// jumps to it. Saves every callee-saved register in a 0x6F0-byte frame, gets the exception context (the function at
// 0x5BEC54; when it has no exception, +8, calls 0x1F8430 terminate), builds the frame state for this frame
// (0x1FA780(0x1F906C, ...); 0 calls terminate) with its CFA = frame + 0x6F0, copies it (0x2F0 bytes) and lets
// 0x1F8C98 (UnwindToHandler) walk the frames from the caller's return address - 1 to the handler, which also writes
// the handler frame's saved registers into this frame. Then the saved ra slot becomes 0x1F9138, every register comes
// back from the frame, and the game returns to 0x1F9138, which jumps to the handler with sp moved by the CFA
// difference (v0 = the exception context).
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8FC8, Throw_1F8FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // fp +0x670, ra +0x680, s7 .. s0 +0x660 .. +0x5F0, f20 .. f31 +0x690 .. +0x6E8
    const auto saveRegs = [&](uint32_t base) {
        g.st64(base + 0x670u, reg64(ctx, 30));
        g.st64(base + 0x680u, reg64(ctx, 31));
        for (int k = 0; k < 8; ++k)
            g.st64(base + 0x660u - k * 0x10u, reg64(ctx, 23 - k));
        for (int k = 0; k < 12; ++k)
            g.stf(base + 0x690u + k * 8u, ctx->f[20 + k]);
    };
    const auto restoreRegs = [&](uint32_t base) {
        setReg64(ctx, 31, g.ld64(base + 0x680u));
        setReg64(ctx, 30, g.ld64(base + 0x670u));
        for (int k = 0; k < 8; ++k)
            setReg64(ctx, 23 - k, g.ld64(base + 0x660u - k * 0x10u));
        for (int k = 0; k < 12; ++k)
            ctx->f[31 - k] = g.ldf(base + 0x6E8u - k * 8u);
    };
    const auto copyState = [&](uint32_t from, uint32_t to) { // 0x2F0 bytes, 64 bits at a time
        for (uint32_t o = 0; o < 0x2F0u; o += 8u)
            g.st64(to + o, g.ld64(from + o));
    };
    const uint32_t sp = reg(ctx, 29) - 0x6F0u; // no Frame: the frame is left by the jump to the handler
    setReg(ctx, 29, sp);
    saveRegs(sp);
    const uint32_t fp = sp;
    setReg(ctx, 30, fp);
    const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
    g.st32(fp + 0x5E4u, ehc);
    g.st32(fp + 0x5E8u, fp + 0x2F0u);
    const uint32_t thrown = g.ld32(ehc + 8u);
    g.st32(fp + 0x5E0u, fp);
    setReg(ctx, 2, thrown);
    setReg(ctx, 3, ehc);
    if (thrown == 0)
    {
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
        setReg(ctx, 5, fp + 0x5E0u);
    }
    else
        setReg(ctx, 6, fp + 0x5E0u);
    g.st32(fp + 0x5ECu, fp + 0x5E0u);
    setReg(ctx, 7, 0x200000u);
    const uint32_t state = call(rdram, ctx, runtime, 0x1FA780u, {0x1F906Cu, g.ld32(fp + 0x5E0u)});
    setReg(ctx, 3, state);
    g.st32(fp + 0x5E0u, state);
    if (state == 0)
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
    const uint32_t st = g.ld32(fp + 0x5E0u);
    g.st32(st, fp + 0x6F0u); // this frame's CFA
    copyState(st, g.ld32(fp + 0x5E8u));
    setReg64(ctx, 8, g.ld64(st + 0x2D8u)); // t0: the copy loop's last chunk word
    const uint32_t handler = call(rdram, ctx, runtime, 0x1F8C98u,
                                  {g.ld32(fp + 0x5E4u), g.ld32(fp + 0x680u) - 1u, g.ld32(fp + 0x5E8u), g.ld32(fp + 0x5ECu)});
    const uint32_t move = g.ld32(g.ld32(fp + 0x5E0u)) - g.ld32(g.ld32(fp + 0x5E8u));
    g.st32(fp + 0x680u, 0x1F9138u); // the saved ra's low word
    setReg(ctx, 2, g.ld32(fp + 0x5E4u));
    setReg(ctx, 4, handler);
    setReg(ctx, 3, move);
    restoreRegs(fp); // ra = 0x1F9138 now
    setReg(ctx, 29, fp + 0x6F0u + move); // jr ra (addiu sp, 0x6F0), then at 0x1F9138: jr a0 (addu sp, v1)
    ctx->pc = handler;
}
