// 0x1F8C98 UnwindToHandler_1F8C98(exc, pc, state, frameOut): the unwinder's search-and-restore phase. a3 points at the
// current frame record. Walks the frames (0x1F8C00(pc, frame, previousFrame) gives the next one, 0 at the end): for each
// it asks the frame's language data (+4) for a handler, either with the exception's pending catch (exc+0xC, first frame
// only, 0x1F89B0(.., 1, &found)), as a cleanup when the data's first word is 0xFFFFFFFE (0x1F89B0(.., 0, &found)), or
// plainly (0x1F88D8(pc, data)). A handler with found set ends the walk; one with found clear is remembered (pc, handler
// and a 0x2F0-byte copy of the frame on the stack) the first time and the walk goes on. The next pc comes from
// 0x1F8AF8(slot, frame, previousFrame) minus 1.
// After the walk: a remembered cleanup frame is used instead (0x1F8C90 when the walk also saw a found handler); no
// handler at all calls 0x1F8430 (terminate). The handler goes to exc+0. If the handler's frame is not the first one, the
// state buffer is copied into that frame record and the frames from the first up to it are unwound again, restoring
// each frame's saved registers (0x1F8B80(reg, frame, state) for each of the 0x4F slots whose byte at +0x29C is set,
// skipping the frame's own return-address slot +0x29A). The handler frame goes to *frameOut; returns the handler.
// 0x6A0-byte frame: s0 +0x600 .. s7 +0x670, fp +0x680, ra +0x690; locals frameOut +0x5E4, first pc +0x5E8, remembered
// handler +0x5EC and pc +0x5F0, two flags +0x5F4/+0x5F8, found flag +0x5E0, the frame copy +0x2F0.
// Tested in the kit (4,000 cases match, with tailored frames and callee results); not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8C98, UnwindToHandler_1F8C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x6A0);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x680u, reg64(ctx, 30));
    g.st64(sp + 0x660u, reg64(ctx, 22));
    g.st64(sp + 0x650u, reg64(ctx, 21));
    g.st64(sp + 0x640u, reg64(ctx, 20));
    g.st64(sp + 0x630u, reg64(ctx, 19));
    g.st64(sp + 0x600u, reg64(ctx, 16));
    g.st64(sp + 0x690u, reg64(ctx, 31));
    g.st64(sp + 0x670u, reg64(ctx, 23));
    g.st64(sp + 0x620u, reg64(ctx, 18));
    g.st64(sp + 0x610u, reg64(ctx, 17));

    const uint32_t exc = reg(ctx, 4);   // s3
    uint32_t pc = reg(ctx, 5);          // s0
    const uint32_t state = reg(ctx, 6); // fp
    const uint32_t frameOut = reg(ctx, 7);
    uint32_t handler = 0u;              // s5
    uint32_t prev = sp;                 // s4

    // copies a 0x2F0-byte frame record 32 bytes at a time, then the last 16
    const auto copyRecord = [&](uint32_t from, uint32_t to) {
        uint32_t i = 0u;
        for (; i != 0x2E0u; i += 0x20u)
        {
            const uint64_t a = g.ld64(from + i), b = g.ld64(from + i + 8u);
            const uint64_t c = g.ld64(from + i + 0x10u), d = g.ld64(from + i + 0x18u);
            g.st64(to + i, a);
            g.st64(to + i + 8u, b);
            g.st64(to + i + 0x10u, c);
            g.st64(to + i + 0x18u, d);
        }
        const uint64_t a = g.ld64(from + i), b = g.ld64(from + i + 8u);
        g.st64(to + i, a);
        g.st64(to + i + 8u, b);
    };
    // the argument registers the copy loops leave behind (the fake callees log a0-t3)
    const auto copyLeftovers = [&](uint32_t from, bool second) {
        if (!second)
        {
            setReg64(ctx, 4, 1u);
            setReg64(ctx, 5, 1u);
            setReg64(ctx, 6, g.ld64(from + 0x2E0u));
            setReg64(ctx, 7, g.ld64(from + 0x2E8u));
            setReg64(ctx, 8, g.ld64(from + 0x2D8u));
        }
        else
        {
            setReg64(ctx, 8, g.ld64(from + 0x2E0u));
            setReg64(ctx, 4, g.ld64(from + 0x2E8u));
            setReg64(ctx, 5, g.ld64(from + 0x2C8u));
            setReg64(ctx, 6, g.ld64(from + 0x2D0u));
        }
    };
    // the next pc: the frame's return-address slot value minus 1
    const auto nextPc = [&](uint32_t frame, uint32_t before) {
        const uint32_t at = call(rdram, ctx, runtime, 0x1F8AF8u, {(uint32_t)g.ld16(frame + 0x29Au), frame, before});
        return (uint32_t)g.ld64(at) - 1u;
    };

    g.st32(sp + 0x5E4u, frameOut);
    const uint32_t pending = g.ld32(exc + 0xCu);
    const uint32_t lsdaArg = g.ld32(exc + 8u); // s7
    g.st32(sp + 0x5E8u, pc);
    bool first = pending != 0u; // s6
    uint32_t frame = g.ld32(frameOut); // s1
    g.st32(sp + 0x5F4u, 0u);
    g.st32(sp + 0x5F8u, 0u);
    g.st32(sp + 0x5E0u, 0u);

    // walk the frames
    uint32_t cur = frame; // s2
    for (;;)
    {
        cur = frame;
        frame = call(rdram, ctx, runtime, 0x1F8C00u, {pc, cur, prev});
        prev = cur;
        if (frame == 0u)
            break;
        const uint32_t lsda = g.ld32(frame + 4u);
        const bool cleanupOnly = lsda != 0u && g.ld32(lsda) == 0xFFFFFFFEu;
        if (first)
        {
            first = false;
            handler = call(rdram, ctx, runtime, 0x1F89B0u, {g.ld32(exc + 0xCu), lsda, lsdaArg, 1u, sp + 0x5E0u});
            g.st32(exc + 0xCu, 0u);
        }
        else if (cleanupOnly)
            handler = call(rdram, ctx, runtime, 0x1F89B0u, {pc, lsda, lsdaArg, 0u, sp + 0x5E0u});
        else
        {
            setReg(ctx, 6, lsdaArg); // a2 = s7 in the branch's delay slot
            handler = call(rdram, ctx, runtime, 0x1F88D8u, {pc, lsda});
        }

        if (handler != 0u)
        {
            if (g.ld32(sp + 0x5E0u) == 0u)
            {
                g.st32(sp + 0x5F4u, 0u); // a real catch: stop here
                break;
            }
            if (g.ld32(sp + 0x5F8u) == 0u)
            {
                // the first cleanup: remember it
                copyRecord(frame, sp + 0x2F0u);
                copyLeftovers(sp + 0x2F0u, false);
                g.st32(sp + 0x5F0u, pc);
                g.st32(sp + 0x5ECu, handler);
                g.st32(sp + 0x5F8u, 1u);
                g.st32(sp + 0x5F4u, 1u);
            }
        }
        pc = nextPc(frame, cur);
    }

    const uint32_t saw = g.ld32(sp + 0x5F8u);
    const uint32_t both = g.ld32(sp + 0x5F4u);
    setReg(ctx, 5, saw);
    setReg(ctx, 6, both);
    if (saw != 0u)
    {
        frame = sp + 0x2F0u;
        handler = g.ld32(sp + 0x5ECu);
        pc = g.ld32(sp + 0x5F0u);
        if (both != 0u)
            call(rdram, ctx, runtime, 0x1F8C90u);
    }
    if (handler == 0u)
        call(rdram, ctx, runtime, 0x1F8430u); // terminate: never comes back
    g.st32(exc, handler);

    const uint32_t firstPc = g.ld32(sp + 0x5E8u);
    setReg(ctx, 7, firstPc);
    const uint32_t stopPc = pc; // s6
    if (pc != firstPc)
    {
        copyRecord(state, frame);
        copyLeftovers(state, true);
        pc = g.ld32(sp + 0x5E8u);
        setReg(ctx, 7, pc);
        if (g.ld32(sp + 0x5E8u) != stopPc)
        {
            // unwind again from the first frame, restoring saved registers
            do
            {
                cur = frame;
                frame = call(rdram, ctx, runtime, 0x1F8C00u, {pc, cur, prev});
                prev = cur;
                uint32_t raSlot = g.ld16(frame + 0x29Au);
                for (uint32_t r = 0u; (int32_t)r < 0x4F; ++r)
                {
                    if (r == raSlot)
                        continue;
                    if ((int8_t)g.ld8(frame + 0x29Cu + r) == 0)
                        continue;
                    call(rdram, ctx, runtime, 0x1F8B80u, {r, frame, state});
                    raSlot = g.ld16(frame + 0x29Au);
                }
                const uint32_t at = call(rdram, ctx, runtime, 0x1F8AF8u, {raSlot, frame, cur});
                pc = (uint32_t)g.ld64(at) - 1u;
                cur = frame;
            } while (pc != stopPc);
        }
        setReg(ctx, 4, 2u);
        setReg64(ctx, 3, (uint64_t)(int64_t)(int8_t)g.ld8(frame + g.ld16(frame + 0x29Au) + 0x29Cu));
    }
    else
        frame = state;

    g.st32(g.ld32(sp + 0x5E4u), frame);
    setReg64(ctx, 31, g.ld64(sp + 0x690u));
    setReg64(ctx, 30, g.ld64(sp + 0x680u));
    setReg64(ctx, 23, g.ld64(sp + 0x670u));
    setReg64(ctx, 22, g.ld64(sp + 0x660u));
    setReg64(ctx, 21, g.ld64(sp + 0x650u));
    setReg64(ctx, 20, g.ld64(sp + 0x640u));
    setReg64(ctx, 19, g.ld64(sp + 0x630u));
    setReg64(ctx, 18, g.ld64(sp + 0x620u));
    setReg64(ctx, 17, g.ld64(sp + 0x610u));
    setReg64(ctx, 16, g.ld64(sp + 0x600u));
    ret(ctx, handler);
}
