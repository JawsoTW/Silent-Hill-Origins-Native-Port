// rtfssiop 0x309C _RtFsAsyncFileOpQueueCreate(queue): empties the queue and makes its lock and the two global
// queue semaphores. Returns queue, or 0 if a semaphore couldn't be made.
// Quirk kept: on failure it destroys the semaphore that failed as well as the ones before it (asserting each).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RtFsSemaphoreCreate = 0x3AE0, RtFsSemaphoreDestroy = 0x3B6C;

IOP_DECOMP(rtfssiop, 0x309C, RtFsAsyncFileOpQueueCreate)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, q != 0, s_queue);
    st32(c, q + opqueue::count, 0);
    st32(c, q + opqueue::next, q);
    st32(c, q + opqueue::prev, q);
    const auto destroy = [&](uint32_t sema)
    { ASYNC_ASSERT(c, call(c, mod(c, RtFsSemaphoreDestroy), sema) != 0, s_destroyed); };
    if (call(c, mod(c, RtFsSemaphoreCreate), q + opqueue::lock, 1, 1) == 0)
    {
        destroy(q + opqueue::lock);
    }
    else if (call(c, mod(c, RtFsSemaphoreCreate), mod(c, g_queueSemaA), 1, 1) == 0)
    {
        destroy(mod(c, g_queueSemaA));
        destroy(q + opqueue::lock);
    }
    else if (call(c, mod(c, RtFsSemaphoreCreate), mod(c, g_queueSemaB), 1, 1) == 0)
    {
        destroy(mod(c, g_queueSemaB));
        destroy(mod(c, g_queueSemaA));
        destroy(q + opqueue::lock);
    }
    else
    {
        ret(c, q);
        return;
    }
    ret(c, 0);
}
