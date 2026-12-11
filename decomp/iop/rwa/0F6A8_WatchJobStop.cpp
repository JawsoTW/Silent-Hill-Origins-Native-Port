// rwa 0xF6A8 WatchJobStop(WatchJob *job): stops a WatchThread: tells it to stop (+0x1C = 0) and who to wake when it
// has (this thread, +0xC), wakes it and sleeps until it is done, then terminates it. The last user deletes
// g_watchFlag. v0 is whatever the last call left.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ThreadTerminate = 0x1AA1C, g_watchUsers = 0x21A1C, g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF6A8, WatchJobStop)
{
    const uint32_t job = arg(c, 0);
    frame(c, 0x18);
    st32(c, job + 0xC, call(c, mod(c, stub::GetThreadId)));
    st32(c, job + 0x1C, 0);
    call(c, mod(c, stub::WakeupThread), ld32(c, job + 0x18));
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, ThreadTerminate), job);
    st32(c, mod(c, g_watchUsers), ld32(c, mod(c, g_watchUsers)) - 1);
    if (ld32(c, mod(c, g_watchUsers)) == 0)
        call(c, mod(c, stub::DeleteEventFlag), ld32(c, mod(c, g_watchFlag)));
}
