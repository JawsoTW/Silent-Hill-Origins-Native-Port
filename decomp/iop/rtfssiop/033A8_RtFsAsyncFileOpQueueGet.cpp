// rtfssiop 0x33A8 _RtFsAsyncFileOpQueueGet(queue, request): takes the oldest op (the back of the queue) out, under
// its lock, and copies its nine request words (op+0x64) into request. Returns the op, or 0 if the queue was empty.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t SemaWait = 0x3BD4, SemaSignal = 0x3C34;

IOP_DECOMP(rtfssiop, 0x33A8, RtFsAsyncFileOpQueueGet)
{
    const uint32_t q = arg(c, 0), out = arg(c, 1);
    const uint32_t copy = frame(c, 0x48) + 0x24; // u32 copy[9]
    ASYNC_ASSERT(c, q != 0, s_queue);
    call(c, mod(c, SemaWait), q + opqueue::lock);
    if (ld32(c, q + opqueue::count) == 0)
    {
        call(c, mod(c, SemaSignal), q + opqueue::lock);
        ret(c, 0);
        return;
    }
    const uint32_t node = ld32(c, q + opqueue::prev);
    const uint32_t op = node - fileop::node;
    for (uint32_t i = 0; i < 9; i++)
        st32(c, copy + 4 * i, ld32(c, op + fileop::request + 4 * i));
    st32(c, ld32(c, node + 4) + 0, ld32(c, node + 0)); // prev->next = next
    st32(c, ld32(c, node + 0) + 4, ld32(c, node + 4)); // next->prev = prev
    st32(c, node + 4, 0);
    st32(c, node + 0, 0);
    st32(c, q + opqueue::count, ld32(c, q + opqueue::count) - 1);
    static const uint32_t order[9] = {2, 6, 5, 7, 1, 8, 4, 3, 0}; // the order the original stores them in
    for (uint32_t i : order)
        st32(c, out + 4 * i, ld32(c, copy + 4 * i));
    call(c, mod(c, SemaSignal), q + opqueue::lock);
    ret(c, op);
}
