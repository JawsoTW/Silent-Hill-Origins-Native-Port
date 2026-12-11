// sdrdrv 0x0E10 SdrCallbackLoop(): the callback thread's work, forever. While g_eventFlags has bits set it sends
// a copy of the 0x40-byte g_events to the EE (sceSifCallRpc function 0 on g_eeClient, blocking, no reply) and
// clears the bits it sent; bits that arrived meanwhile are sent next time round. When nothing is left it cancels
// pending wakeups (clearing the flags) and sleeps until an interrupt handler wakes it.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x0E10, SdrCallbackLoop)
{
    const uint32_t intrState = frame(c, 0x40) + 0x28;
    saveRa(c, 0x3C);
    const uint32_t flags = mod(c, g_eventFlags), sent = mod(c, g_eventsSent);
    for (;;)
    {
        if (ld32(c, flags) != 0)
        {
            for (;;)
            {
                call(c, mod(c, stub::CpuSuspendIntr), intrState);
                for (uint32_t i = 0; i < 0x40; i += 4)
                    st32(c, sent + i, ld32(c, mod(c, g_events) + i));
                call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
                call(c, mod(c, stub::sceSifCallRpc), mod(c, g_eeClient), 0, 0, sent, 0x40, 0, 0, 0, 0);
                call(c, mod(c, stub::CpuSuspendIntr), intrState);
                if (ld32(c, flags) == ld32(c, sent))
                    break;
                const uint32_t state = ld32(c, intrState);
                st32(c, flags, ld32(c, flags) & ~ld32(c, sent));
                call(c, mod(c, stub::CpuResumeIntr), state);
            }
            st32(c, flags, 0);
            call(c, mod(c, stub::iCancelWakeupThread), 0);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        }
        call(c, mod(c, stub::SleepThread));
    }
}
