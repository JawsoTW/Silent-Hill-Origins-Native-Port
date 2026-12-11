// rwa 0xF4C4 int WatchThread(WatchJob *job): a thread body. Each round it sleeps until woken, reads the job's two
// arguments (+0xC, +0x10) under the interrupt lock, waits for bit 0 of g_watchFlag, and while the job runs (+0x1C)
// calls its function (+0x14) with them. When the job stops it wakes the thread named by +0xC and returns 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF4C4, WatchThread)
{
    const uint32_t job = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    do
    {
        call(c, mod(c, stub::SleepThread));
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t a = ld32(c, job + 0xC), b = ld32(c, job + 0x10);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_watchFlag)), 1, 0, 0);
        if (ld32(c, job + 0x1C) != 0)
        {
            c.v0 = ld32(c, job + 0x14); // jalr v0
            call(c, c.v0, a, b, 0, 0);
        }
    } while (ld32(c, job + 0x1C) != 0);
    call(c, mod(c, stub::WakeupThread), ld32(c, job + 0xC));
    ret(c, 0);
}
