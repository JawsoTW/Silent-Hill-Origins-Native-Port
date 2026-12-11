// rtfssiop 0x3220 _RtFsAsyncFileOpQueueAdd(queue, op): puts op at the front of the queue, under its lock. Returns
// __rwaSemaphoreSignal's result (the new count when it doesn't signal).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x3220, RtFsAsyncFileOpQueueAdd)
{
    const uint32_t q = arg(c, 0), op = arg(c, 1);
    frame(c, 0x20);
    ASYNC_ASSERT(c, q != 0, s_queue);
    ASYNC_ASSERT(c, op != 0, s_file);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    const uint32_t node = op + fileop::node;
    st32(c, node + 0, ld32(c, q + opqueue::next)); // node->next
    st32(c, node + 4, q);                          // node->prev
    st32(c, ld32(c, q + opqueue::next) + 4, node); // old first ->prev
    st32(c, q + opqueue::next, node);
    const uint32_t count = ld32(c, q + opqueue::count) + 1;
    st32(c, q + opqueue::count, count);
    c.v0 = count; // still in v0 at the call: returned when the signal is skipped (g_kernelMode != 2)
    call(c, mod(c, SemaSignal), q + opqueue::lock);
}
