// 0x1F85F0 SjThrow_1F85F0(): the setjmp/longjmp throw (__sjthrow). With the exception context (the function at
// 0x5BEC54): when the top handler record (*(ctx+4)) has cleanups (+4), records a builtin_setjmp in this frame (the
// record {top, 0, jmpbuf {fp, 0x1F86A8, sp}} at fp+0) and makes it the top, runs the cleanups (each {next, fn, arg}
// is popped, then fn(arg, 2)) and puts the old top back; a throw out of a cleanup comes back to 0x1F86A8 and calls
// 0x1F8430 (terminate). Then, unless there is an exception (+8) and a handler record with a jmpbuf: terminate. Pops the
// top record and longjmps to it: fp, sp and pc from its jmpbuf (+8, +0x10, +0xC).
// 0x750-byte frame (fp = sp): records at +0, the context +0x640, &top +0x644, &cleanups +0x648, self +0x64C.
// Tested in the kit in jump-out mode (JUMPOUT=1, decomp-0900/JUMPOUT.md): 4,000 cases match up to the point
// where it jumps out or calls something that never returns, mutants caught. Not yet run in the game.
// Entered with pc = 0x1F86A8 it is the setjmp landing (fp, sp restored by the longjmp); the kit does not test that
// entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F85F0, SjThrow_1F85F0, ps2x_decomp::Calls)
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
    const bool landing = ctx->pc == 0x1F86A8u; // a longjmp back into our own setjmp
    uint32_t fp;
    bool withCleanups = true;
    uint32_t link = reg(ctx, 31); // ra: the link of the last jal / jalr (left in ra at the longjmp)
    if (landing)
        fp = reg(ctx, 30);
    else
    {
        const uint32_t sp = reg(ctx, 29) - 0x750u; // no Frame: the frame is left by the longjmp
        setReg(ctx, 29, sp);
        saveRegs(sp);
        fp = sp;
        setReg(ctx, 30, fp);
        const uint32_t ehc = call(rdram, ctx, runtime, g.ld32(0x5BEC54u)); // the exception context
        link = 0x1F865Cu;
        g.st32(fp + 0x640u, ehc);
        const uint32_t top = g.ld32(ehc + 4u);
        setReg(ctx, 3, top);
        setReg(ctx, 5, top + 4u);
        g.st32(fp + 0x644u, ehc + 4u);
        g.st32(fp + 0x648u, top + 4u);
        if (g.ld32(top + 4u) == 0)
        {
            withCleanups = false;
            setReg(ctx, 2, 0x200000u);
        }
        else
        {
            g.st32(fp + 0x0u, top); // our record: next = the old top, no cleanups
            g.st32(fp + 0x4u, 0u);
            g.st32(fp + 0x8u, fp); // builtin_setjmp: fp, landing, sp
            g.st32(fp + 0xCu, 0x1F86A8u);
            g.st32(fp + 0x64Cu, fp);
            g.st32(fp + 0x10u, sp);
            setReg(ctx, 3, fp + 8u);
        }
    }
    if (withCleanups)
    {
        if (!landing)
        {
            g.st32(g.ld32(fp + 0x644u), g.ld32(fp + 0x64Cu)); // our record is the top while the cleanups run
            setReg(ctx, 6, g.ld32(fp + 0x644u));
            uint32_t c = g.ld32(g.ld32(fp + 0x648u));
            setReg(ctx, 3, c);
            while (c != 0)
            {
                const uint32_t next = g.ld32(c), arg0 = g.ld32(c + 8u), fn = g.ld32(c + 4u);
                const uint32_t slot = g.ld32(fp + 0x648u);
                setReg(ctx, 2, next);
                setReg(ctx, 6, slot);
                setReg(ctx, 3, fn);
                g.st32(slot, next); // pop it, then run it
                call(rdram, ctx, runtime, fn, {arg0, 2u});
                link = 0x1F86ECu;
                c = g.ld32(g.ld32(fp + 0x648u));
                setReg(ctx, 3, c);
            }
            setReg(ctx, 5, g.ld32(fp + 0x64Cu));
            setReg(ctx, 6, g.ld32(fp + 0x644u));
            const uint32_t oldTop = g.ld32(g.ld32(fp + 0x64Cu));
            setReg(ctx, 2, oldTop);
            g.st32(g.ld32(fp + 0x644u), oldTop); // the old top again
        }
        else
        {
            setReg(ctx, 2, g.ld32(fp + 0x64Cu));
            call(rdram, ctx, runtime, 0x1F8430u); // a cleanup threw: terminate
        }
    }
    const uint32_t ehc = g.ld32(fp + 0x640u);
    setReg(ctx, 3, ehc);
    const uint32_t thrown = g.ld32(ehc + 8u);
    setReg(ctx, 2, thrown);
    setReg(ctx, 5, g.ld32(fp + 0x644u));
    uint32_t rec = 0;
    bool ok = false;
    if (thrown != 0)
    {
        rec = g.ld32(g.ld32(fp + 0x644u));
        setReg(ctx, 4, rec);
        setReg(ctx, 2, g.ld32(rec));
        setReg(ctx, 3, rec + 8u);
        ok = g.ld32(rec) != 0;
    }
    if (!ok)
    {
        call(rdram, ctx, runtime, 0x1F8430u); // terminate
        setReg(ctx, 6, g.ld32(fp + 0x644u));
        rec = g.ld32(g.ld32(fp + 0x644u));
        setReg(ctx, 3, rec + 8u);
    }
    setReg(ctx, 5, g.ld32(fp + 0x644u));
    g.st32(g.ld32(fp + 0x644u), g.ld32(rec)); // pop it
    setReg(ctx, 4, rec);
    setReg(ctx, 30, g.ld32(rec + 8u)); // __builtin_longjmp
    const uint32_t to = g.ld32(rec + 0xCu);
    setReg(ctx, 2, to);
    setReg(ctx, 29, g.ld32(rec + 0x10u));
    setReg(ctx, 31, link);
    ctx->pc = to;
}
