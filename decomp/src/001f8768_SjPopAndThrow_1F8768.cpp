// 0x1F8768 SjPopAndThrow_1F8768(): __sjpopnthrow: pops the top handler record and throws again. When the top record
// (*(ctx+4) of the exception context from the function at 0x5BEC54) has cleanups (+4), records a builtin_setjmp in this
// frame (as 0x1F85F0; landing 0x1F8810, which is also where the normal path goes on), makes it the top, runs the
// cleanups ({next, fn, arg} popped, then fn(arg, 2)) and puts the old top back. Then pops one record and calls
// 0x1F85F0 (SjThrow), which never comes back (the code after it is the next function, 0x1F8880).
// 0x750-byte frame: records at +0, &top +0x640, &cleanups +0x644, self +0x648.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
// Entered with pc = 0x1F8810 it is the setjmp landing (sp restored by the longjmp); the kit does not test that
// entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8768, SjPopAndThrow_1F8768, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // fp +0x6D0, ra +0x6E0, s7 .. s0 +0x6C0 .. +0x650, f20 .. f31 +0x6F0 .. +0x748 (never restored here)
    const auto saveRegs = [&](uint32_t base) {
        g.st64(base + 0x6D0u, reg64(ctx, 30));
        g.st64(base + 0x6E0u, reg64(ctx, 31));
        for (int k = 0; k < 8; ++k)
            g.st64(base + 0x6C0u - k * 0x10u, reg64(ctx, 23 - k));
        for (int k = 0; k < 12; ++k)
            g.stf(base + 0x6F0u + k * 8u, ctx->f[20 + k]);
    };
    // (the registers each step leaves are mirrored: the fake callees in the test kit log a0-t3)
    const bool landing = ctx->pc == 0x1F8810u;
    uint32_t sp = reg(ctx, 29);
    bool withCleanups = true;
    if (!landing)
    {
        sp -= 0x750u; // no Frame: never popped
        setReg(ctx, 29, sp);
        saveRegs(sp);
        const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
        const uint32_t top = g.ld32(ehc + 4u);
        setReg(ctx, 3, top);
        g.st32(sp + 0x640u, ehc + 4u);
        g.st32(sp + 0x644u, top + 4u);
        if (g.ld32(top + 4u) == 0)
        {
            withCleanups = false;
            setReg(ctx, 2, 0x200000u);
        }
        else
        {
            g.st32(sp + 0x0u, top);
            g.st32(sp + 0x4u, 0u);
            g.st32(sp + 0x8u, sp); // builtin_setjmp: fp (= sp here), landing, sp
            g.st32(sp + 0xCu, 0x1F8810u);
            g.st32(sp + 0x648u, sp);
            g.st32(sp + 0x10u, sp);
            setReg(ctx, 2, 0x1F8810u);
            setReg(ctx, 3, sp + 8u);
        }
    }
    if (withCleanups) // 0x1F8810
    {
        g.st32(g.ld32(sp + 0x640u), g.ld32(sp + 0x648u));
        uint32_t c = g.ld32(g.ld32(sp + 0x644u));
        setReg(ctx, 2, g.ld32(sp + 0x644u));
        setReg(ctx, 3, c);
        while (c != 0)
        {
            const uint32_t next = g.ld32(c), arg0 = g.ld32(c + 8u), fn = g.ld32(c + 4u);
            const uint32_t slot = g.ld32(sp + 0x644u);
            setReg(ctx, 2, next);
            setReg(ctx, 6, slot);
            setReg(ctx, 3, fn);
            g.st32(slot, next);
            call(rdram, ctx, runtime, fn, {arg0, 2u});
            c = g.ld32(g.ld32(sp + 0x644u));
            setReg(ctx, 2, c);
            setReg(ctx, 3, c);
        }
        const uint32_t oldTop = g.ld32(g.ld32(sp + 0x648u));
        g.st32(g.ld32(sp + 0x640u), oldTop);
    }
    const uint32_t topSlot = g.ld32(sp + 0x640u);
    const uint32_t rec = g.ld32(topSlot);
    const uint32_t next = g.ld32(rec);
    setReg(ctx, 6, topSlot);
    setReg(ctx, 2, rec);
    setReg(ctx, 3, next);
    g.st32(topSlot, next); // pop one record
    call(rdram, ctx, runtime, 0x1F85F0u); // SjThrow: never comes back
    setReg(ctx, 31, 0x1F8880u); // falls into the next function
    ctx->pc = 0x1F8880u;
}
