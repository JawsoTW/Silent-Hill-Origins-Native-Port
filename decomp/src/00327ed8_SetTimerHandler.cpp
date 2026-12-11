// 0x327ED8 SetTimerHandler (id, time, handler, arg): the timer record at (id >> 10) * 64, checked as StartTimer (0x80008002, 0x80000010 for the one
// at 0x6885AC); when it has a handler queued (bit 1 of +0xC) it is unlinked (0x327930); +0x28 = handler; without one bit 1
// is cleared; with one: +0x20 = time (64-bit), bit 1 set, +0x2C = gp, +0x30 = arg, and when it runs (bit 0) it is linked
// in again (0x3278A8); then the alarm is set for now (0x327718(0x327C10())); 0
#include "decomp_d.h"

PS2X_DECOMP(0x327ED8, SetTimerHandler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t id = reg64(ctx, 4), time = reg64(ctx, 5);
    const uint64_t handler = reg64(ctx, 6);
    const uint32_t argument = arg(ctx, 3);
    const uint32_t rec = (static_cast<uint32_t>(id) >> 10) << 6;
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0 || (id & 0x3FFu) != sext(g.ld32(rec + 8)))
    {
        ret(ctx, 0x80008002u);
        return;
    }
    if (sext(g.ld32(0x6885ACu)) == id)
    {
        ret(ctx, 0x80000010u);
        return;
    }
    uint32_t flags = g.ld32(rec + 0xC);
    if (flags & 2)
    {
        jal(rdram, ctx, runtime, 0x327930u, {rec});
        flags = g.ld32(rec + 0xC);
    }
    g.st32(rec + 0x28, static_cast<uint32_t>(handler));
    if (handler == 0)
        g.st32(rec + 0xC, flags & ~2u);
    else
    {
        g.st64(rec + 0x20, time);
        g.st32(rec + 0xC, flags | 2);
        g.st32(rec + 0x2C, reg(ctx, 28));
        g.st32(rec + 0x30, argument);
        if (g.ld32(rec + 0xC) & 1)
            jal(rdram, ctx, runtime, 0x3278A8u, {rec});
    }
    jal(rdram, ctx, runtime, 0x327C10u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x327718u);
    ret(ctx, 0);
}
