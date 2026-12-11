// rtfssiop 0x3598 _RtFsAsyncFileOpQueueFileOpWait(queue, op): waits on the op's done semaphore. Returns
// _rtFsSemaphoreWait's result.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4;

IOP_DECOMP(rtfssiop, 0x3598, RtFsAsyncFileOpQueueFileOpWait)
{
    const uint32_t op = arg(c, 1);
    frame(c, 0x18);
    ASYNC_ASSERT(c, arg(c, 0) != 0, s_queue);
    ASYNC_ASSERT(c, op != 0, s_file);
    call(c, mod(c, SemaWait), op + fileop::done);
}
