// 0x327718 ScheduleTimer0Alarm (now): when the alarm system is on (0x6885AC negative): without alarms (list 0x6885A8) T0_COMP = 0
// (0x327510) and T0_MODE keeps its bits but 11 (0x327500, a tail jump); else the due time (+0x20 + +0x10 - +0x18) of
// the first alarm, moved on to each next one due within 0x7333 ticks of it; when that is within 0x7333 of now,
// T0_COMP = T0_COUNT + (0x7333 >> clock * 4) then T0_MODE; else T0_MODE then T0_COMP = the due time >> clock * 4
#include "decomp_d.h"

PS2X_DECOMP(0x327718, ScheduleTimer0Alarm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t now = reg64(ctx, 4);
    setReg64(ctx, 7, now);
    const uint32_t state = 0x688590u;
    const int32_t on = static_cast<int32_t>(g.ld32(state + 0x1C));
    uint32_t node = g.ld32(state + 0x18);
    setReg(ctx, 6, node);
    if (on >= 0)
    {
        setReg(ctx, 3, on);
        setReg(ctx, 2, state);
        retVoid(ctx);
        return;
    }
    const uint64_t t0Mode = sext(g.ld32(0x10001010u));
    const uint64_t keepMode = t0Mode & 0xFFFFFFFFFFFFF7FFull;
    uint32_t tail;
    uint64_t tailArg;
    {
        const Frame frame(ctx, 0x40);
        if (node == 0)
        {
            jal(rdram, ctx, runtime, 0x327510u, {0});
            tail = 0x327500u;
            tailArg = keepMode;
        }
        else
        {
            auto dueTime = [&](uint32_t n) { return g.ld64(n + 0x20) + g.ld64(n + 0x10) - g.ld64(n + 0x18); };
            uint64_t due = dueTime(node);
            node = g.ld32(node);
            while (node != 0)
            {
                setReg64(ctx, 5, g.ld64(node + 0x18));
                const uint64_t next = dueTime(node);
                if (!(next < due + 0x7333))
                    break;
                due = next;
                node = g.ld32(node);
            }
            setReg(ctx, 6, node);
            const uint32_t clock = static_cast<uint32_t>(t0Mode) & 3;
            if (static_cast<int64_t>(due - now) < 0x7333)
            {
                setReg(ctx, 5, clock << 2);
                const int32_t step = static_cast<int32_t>(0x7333ull >> (clock << 2));
                const uint32_t count = g.ld32(0x10001000u);
                jal(rdram, ctx, runtime, 0x327510u, {count + static_cast<uint32_t>(step)});
                tail = 0x327500u;
                tailArg = keepMode;
            }
            else
            {
                setReg64(ctx, 4, keepMode);
                jal(rdram, ctx, runtime, 0x327500u);
                tail = 0x327510u;
                tailArg = sext(static_cast<uint32_t>(due >> (clock << 2)));
            }
        }
    }
    setReg64(ctx, 4, tailArg);
    tailJump(ctx, tail);
}
