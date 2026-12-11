// rtfssiop 0x31C4 _RtFsAsyncFileOpQueueDestroy(queue): waits for the queue to empty, then destroys its lock and
// the first global queue semaphore (not the second). Returns RtFsSemaphoreDestroy's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t WaitEmpty = 0x34F4, RtFsSemaphoreDestroy = 0x3B6C;

IOP_DECOMP(rtfssiop, 0x31C4, RtFsAsyncFileOpQueueDestroy)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, q != 0, s_queue);
    call(c, mod(c, WaitEmpty), q);
    call(c, mod(c, RtFsSemaphoreDestroy), q + opqueue::lock);
    call(c, mod(c, RtFsSemaphoreDestroy), mod(c, g_queueSemaA));
}
