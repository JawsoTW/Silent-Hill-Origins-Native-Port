// rtfssiop 0x3528 _RtFsAsyncFileOpQueueWait(queue): takes and gives back the queue's lock (both branches of its
// count test do the same). Returns __rwaSemaphoreSignal's result (the count when it doesn't signal).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x3528, RtFsAsyncFileOpQueueWait)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    ASYNC_ASSERT(c, q != 0, s_queue);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    c.v0 = ld32(c, q + opqueue::count); // still in v0 at the call: returned when the signal is skipped
    call(c, mod(c, SemaSignal), q + opqueue::lock);
}
