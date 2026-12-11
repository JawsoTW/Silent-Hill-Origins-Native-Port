// rtfssiop 0x2F40 RtFsAsyncFsystemOpen(): starts the async file system: makes the op queue and starts the async
// file thread, then switches the semaphores on (g_kernelMode = 2). Returns 1, or 0 (everything undone) on failure.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t QueueCreate = 0x309C, QueueDestroy = 0x31C4, RtFsThreadCreate = 0x3CEC,
                          RtFsThreadStart = 0x3DB8, RtFsAsyncFThread = 0x2CA8;

IOP_DECOMP(rtfssiop, 0x2F40, RtFsAsyncFsystemOpen)
{
    frame(c, 0x18);
    ASYNC_ASSERT(c, ld32(c, mod(c, g_asyncActive)) == 0, s_notOpenYet);
    st32(c, mod(c, g_asyncActive), 1);
    c.v0 = 1;
    if (call(c, mod(c, QueueCreate), mod(c, g_asyncQueue)) != 0)
    {
        if (call(c, mod(c, RtFsThreadCreate), mod(c, g_asyncThreadObj), mod(c, RtFsAsyncFThread),
                 ld32(c, mod(c, g_asyncPriority)), 0x1000) != 0 &&
            call(c, mod(c, RtFsThreadStart), mod(c, g_asyncThreadObj), 0) != 0)
        {
            st32(c, mod(c, g_kernelMode), 2);
            st32(c, mod(c, g_asyncThread), ld32(c, mod(c, g_asyncThreadObj) + rtthread::handle));
            ret(c, 1);
            return;
        }
        call(c, mod(c, QueueDestroy), mod(c, g_asyncQueue));
    }
    st32(c, mod(c, g_asyncActive), 0);
    ret(c, 0);
}
