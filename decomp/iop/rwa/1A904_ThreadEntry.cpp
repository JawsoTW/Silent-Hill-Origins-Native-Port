// rwa 0x1A904 ThreadEntry(RwaThread *thread): every rwa thread starts here and runs thread->func(thread->param).
// When that returns a semaphore it signals it (kernel mode 2 only) and sleeps; when it returns 0 the thread exits.
// Returns SleepThread's or ExitThread's result if either ever comes back.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A904, ThreadEntry)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    // a1-a3 reach the thread function unchanged; v0 holds its address (jalr v0)
    c.v0 = ld32(c, thread + rwthread::func);
    const uint32_t done = call(c, ld32(c, thread + rwthread::func), ld32(c, thread + rwthread::param), arg(c, 1),
                               arg(c, 2), arg(c, 3));
    if (done == 0)
    {
        call(c, mod(c, stub::ExitThread));
        return;
    }
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, done));
    call(c, mod(c, stub::SleepThread));
}
