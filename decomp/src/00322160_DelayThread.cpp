// 0x322160 DelayThread (usec): sleeps by a semaphore (0x321320 CreateSema: max 1, initial 0, option 0x6B2500) an alarm
// signals (0x328180 SetAlarm(0x328050(0, usec) ticks, 0x3223A0, sema)), then 0x321360 WaitSema and 0x321330
// DeleteSema; 0x80008008 when interrupts are off, 0x80008003 when no semaphore, the SetAlarm error when it fails
#include "decomp_d.h"

PS2X_DECOMP(0x322160, DelayThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t usec = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x50);
    const uint32_t param = frame.at(0);
    if ((ctx->cop0_status & 0x10000u) == 0)
    {
        ret(ctx, 0x80008008u);
        return;
    }
    g.st32(param + 4, 1);
    g.st32(param + 0x14, 0x6B2500u);
    g.st32(param + 8, 0);
    const int32_t sema = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x321320u, {param}));
    setReg64(ctx, 5, usec);
    if (sema < 0)
    {
        ret(ctx, 0x80008003u);
        return;
    }
    const uint32_t ticks = jal(rdram, ctx, runtime, 0x328050u, {0});
    const int32_t alarm = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x328180u, {ticks, 0x3223A0u, static_cast<uint32_t>(sema)}));
    if (alarm < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {static_cast<uint32_t>(sema)});
        ret(ctx, static_cast<uint32_t>(alarm));
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {static_cast<uint32_t>(sema)});
    jal(rdram, ctx, runtime, 0x321330u, {static_cast<uint32_t>(sema)});
    ret(ctx, 0);
}
