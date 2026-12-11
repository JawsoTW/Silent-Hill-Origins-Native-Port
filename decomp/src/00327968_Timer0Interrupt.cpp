// 0x327968 Timer0Interrupt (cause, .., arg): the timer-0 handler: on a compare match (T0_MODE bit 10) runs every alarm of the list
// (0x6885A8) that is due (+0x20 + +0x10 - +0x18 against the tick count): unlinks it (0x327930), notes it at +0x1C and
// calls its function (+0x28, its gp +0x2C) with (id, time, now + +0x18 - +0x10, +0x30, arg): 0 clears flag 2, -1
// frees the slot (back on the free list +0x14, count +0x10 down), else re-arms it that many ticks on (at least 0x3999,
// 0x3278A8); then +0x1C = -1, the next compare (0x327718 with the tick count), ei; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x327968, Timer0Interrupt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t arg2 = reg64(ctx, 6);
    const uint32_t state = 0x688590u;
    const Frame frame(ctx, 0x90);
    auto ticksNow = [&](uint32_t &mode) -> uint64_t { // timer 0's 64-bit count, counting a pending overflow in
        uint32_t count = g.ld32(0x10001000u);
        mode = g.ld32(0x10001010u);
        setReg(ctx, 6, count);
        if ((mode & 0x800u) != 0)
        {
            setReg(ctx, 5, 0x800);
            g.st64(state, g.ld64(state) + 1);
            setReg64(ctx, 4, sext(mode) & 0xFFFFFFFFFFFFFBFFull); // clear OVFF
            jal(rdram, ctx, runtime, 0x327500u);
            count = g.ld32(0x10001000u);
            setReg(ctx, 6, count);
        }
        else
            setReg(ctx, 5, 0);
        return ((g.ld64(state) << 16) | count) << ((mode & 3) << 2);
    };
    uint32_t mode;
    if ((g.ld32(0x10001010u) & 0x400u) != 0)
    {
        uint64_t link = sext(g.ld32(state + 0x18));
        while (link != 0)
        {
            const uint32_t alarm = static_cast<uint32_t>(link);
            const uint64_t due = g.ld64(alarm + 0x20) + g.ld64(alarm + 0x10) - g.ld64(alarm + 0x18);
            const uint64_t now = ticksNow(mode);
            if (now < due)
                break;
            jal(rdram, ctx, runtime, 0x327930u, {alarm});
            const uint64_t next = reg64(ctx, 2);
            const uint32_t tag = alarm << 4;
            g.st32(state + 0x1C, tag | g.ld32(alarm + 8));
            setReg(ctx, 28, g.ld32(alarm + 0x2C));
            setReg(ctx, 4, tag | g.ld32(alarm + 8));
            setReg64(ctx, 5, g.ld64(alarm + 0x20));
            setReg64(ctx, 6, now + g.ld64(alarm + 0x18) - g.ld64(alarm + 0x10));
            setReg(ctx, 7, g.ld32(alarm + 0x30));
            setReg64(ctx, 8, arg2);
            jal(rdram, ctx, runtime, g.ld32(alarm + 0x28));
            uint64_t again = reg64(ctx, 2);
            if (again == 0)
                g.st32(alarm + 0xC, g.ld32(alarm + 0xC) & 0xFFFFFFFDu);
            else if (again == ~0ull)
            {
                g.st32(alarm + 8, 0);
                g.st32(alarm + 0xC, 0);
                g.st32(alarm, g.ld32(state + 0x14));
                g.st32(state + 0x14, alarm);
                g.st32(state + 0x10, g.ld32(state + 0x10) - 1);
            }
            else
            {
                if (!(0x3998u < again))
                    again = 0x3999;
                g.st64(alarm + 0x20, g.ld64(alarm + 0x20) + again);
                setReg64(ctx, 5, again);
                jal(rdram, ctx, runtime, 0x3278A8u, {alarm});
            }
            link = next;
        }
    }
    g.st32(state + 0x1C, 0xFFFFFFFFu);
    {
        uint32_t count = g.ld32(0x10001000u);
        mode = g.ld32(0x10001010u);
        if ((mode & 0x800u) != 0)
        {
            g.st64(state, g.ld64(state) + 1);
            setReg64(ctx, 4, sext(mode) & 0xFFFFFFFFFFFFFBFFull);
            jal(rdram, ctx, runtime, 0x327500u);
            count = g.ld32(0x10001000u);
        }
        setReg64(ctx, 4, ((g.ld64(state) << 16) | count) << ((mode & 3) << 2));
        jal(rdram, ctx, runtime, 0x327718u);
    }
    g.ld32(0x10001000u);
    mode = g.ld32(0x10001010u);
    if ((mode & 0x800u) != 0)
    {
        g.st64(state, g.ld64(state) + 1);
        setReg64(ctx, 4, sext(mode) & 0xFFFFFFFFFFFFFBFFull);
        jal(rdram, ctx, runtime, 0x327500u);
        g.ld32(0x10001000u);
    }
    ctx->cop0_status |= 0x10000u; // sync; ei
    ret(ctx, 0);
}
