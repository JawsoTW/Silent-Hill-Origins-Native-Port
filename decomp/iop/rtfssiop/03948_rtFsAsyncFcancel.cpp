// rtfssiop 0x3948 rtFsAsyncFcancel(afile, wait): cancels afile's op. If it was still queued it is taken out and its
// done semaphore signalled; if the async thread is running it, its callback is cleared so it won't be called.
// With wait set, then waits for the op as RtFsAsyncFwait does. Returns the last call's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34, QueueRemove = 0x32C8, RtFsAsyncFwait = 0x3A54;

IOP_DECOMP(rtfssiop, 0x3948, rtFsAsyncFcancel)
{
    const uint32_t afile = arg(c, 0), wait = arg(c, 1);
    frame(c, 0x20);
    ASYNC_ASSERT(c, afile != 0, s_file);
    ASYNC_ASSERT(c, ld32(c, afile + file::handle) != 0, s_afileFile);
    call(c, mod(c, SemaWait), mod(c, g_queueSemaA));
    if (call(c, mod(c, QueueRemove), mod(c, g_asyncQueue), afile) == 0)
    {
        call(c, mod(c, SemaWait), mod(c, g_queueSemaB));
        c.v0 = ld32(c, mod(c, g_asyncCurrent)); // v0 holds the last of these loads at the signal below
        if (afile == c.v0)
        {
            c.v0 = ld32(c, mod(c, g_asyncCurrentCb));
            if (ld32(c, afile + fileop::callback) == c.v0)
                st32(c, mod(c, g_asyncCurrentCb), 0);
        }
        call(c, mod(c, SemaSignal), mod(c, g_queueSemaB));
    }
    else
    {
        call(c, mod(c, SemaSignal), afile + fileop::done);
    }
    call(c, mod(c, SemaSignal), mod(c, g_queueSemaA));
    if (wait != 0)
        call(c, mod(c, RtFsAsyncFwait), afile);
}
