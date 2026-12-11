// rtfssiop 0x32C8 _RtFsAsyncFileOpQueueRemove(queue, op): takes op out of the queue, under its lock. Returns 1 if it
// was there, else 0. It walks the whole list even after finding it (following the removed node's own next).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x32C8, RtFsAsyncFileOpQueueRemove)
{
    const uint32_t q = arg(c, 0), op = arg(c, 1);
    frame(c, 0x20);
    uint32_t found = 0;
    ASYNC_ASSERT(c, q != 0, s_queue);
    ASYNC_ASSERT(c, op != 0, s_file);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    for (uint32_t node = ld32(c, q + opqueue::next); node != q; node = ld32(c, node + 0))
    {
        if (node - fileop::node == op)
        {
            found = 1;
            st32(c, ld32(c, node + 4) + 0, ld32(c, node + 0)); // prev->next = next
            st32(c, ld32(c, node + 0) + 4, ld32(c, node + 4)); // next->prev = prev
            st32(c, q + opqueue::count, ld32(c, q + opqueue::count) - 1);
        }
    }
    call(c, mod(c, SemaSignal), q + opqueue::lock);
    ret(c, found);
}
