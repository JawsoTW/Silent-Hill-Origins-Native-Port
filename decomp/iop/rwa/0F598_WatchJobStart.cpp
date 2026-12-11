// rwa 0xF598 int WatchJobStart(WatchJob *job, fn, priority): starts a WatchThread (stack 0x4000) that calls fn each
// time it is woken while g_watchFlag allows. The first job creates g_watchFlag (attr 2, bits 1); a count of users
// (g_watchUsers) keeps it. Returns 1, or 0 when the thread could not be created or started or the flag could not be
// made (the user is taken back off, the flag deleted when it was the last one, and the thread terminated).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ThreadCreate = 0x1A96C, ThreadStart = 0x1A9DC, ThreadTerminate = 0x1AA1C;
static constexpr uint32_t WatchThread = 0xF4C4, g_watchUsers = 0x21A1C, g_watchFlag = 0x1E740;

IOP_DECOMP(rwa, 0xF598, WatchJobStart)
{
    const uint32_t job = arg(c, 0), fn = arg(c, 1), priority = arg(c, 2);
    const uint32_t f = frame(c, 0x28);
    st32(c, job + 0x14, fn);
    st32(c, job + 0xC, 0);
    st32(c, job + 0x10, 0);
    st32(c, job + 0x1C, 1);
    if (call(c, mod(c, ThreadCreate), job, mod(c, WatchThread), priority, 0x4000) == 0)
        return ret(c, 0);
    st32(c, job + 0x18, ld32(c, job));
    if (ld32(c, mod(c, g_watchUsers)) == 0)
    {
        const uint32_t e = f + 0x1C; // iop_event_t
        st32(c, e, 2);
        st32(c, e + 8, 1);
        st32(c, e + 4, 0xD3A00000);
        st32(c, mod(c, g_watchFlag), call(c, mod(c, stub::CreateEventFlag), e));
    }
    st32(c, mod(c, g_watchUsers), ld32(c, mod(c, g_watchUsers)) + 1);
    if (static_cast<int32_t>(ld32(c, mod(c, g_watchFlag))) >= 0 && call(c, mod(c, ThreadStart), job, job) != 0)
        return ret(c, 1);
    st32(c, mod(c, g_watchUsers), ld32(c, mod(c, g_watchUsers)) - 1);
    if (ld32(c, mod(c, g_watchUsers)) == 0 && static_cast<int32_t>(ld32(c, mod(c, g_watchFlag))) >= 0)
        call(c, mod(c, stub::DeleteEventFlag), ld32(c, mod(c, g_watchFlag)));
    call(c, mod(c, ThreadTerminate), job);
    ret(c, 0);
}
