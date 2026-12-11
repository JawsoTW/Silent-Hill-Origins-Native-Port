// rtfssiop 0x3020 RtFsAsyncFsystemClose(): stops the async file system: marks it closed, kills the async thread,
// then destroys the op queue. Returns _RtFsAsyncFileOpQueueDestroy's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t WaitEmpty = 0x34F4, RtFsThreadTerminate = 0x3E4C, QueueWait = 0x3528,
                          QueueDestroy = 0x31C4;

IOP_DECOMP(rtfssiop, 0x3020, RtFsAsyncFsystemClose)
{
    frame(c, 0x18);
    c.v0 = ld32(c, mod(c, g_asyncActive));
    ASYNC_ASSERT(c, c.v0 != 0, s_isOpen);
    call(c, mod(c, WaitEmpty), mod(c, g_asyncQueue));
    st32(c, mod(c, g_asyncActive), 0);
    call(c, mod(c, RtFsThreadTerminate), mod(c, g_asyncThreadObj));
    call(c, mod(c, QueueWait), mod(c, g_asyncQueue));
    call(c, mod(c, QueueDestroy), mod(c, g_asyncQueue));
}
