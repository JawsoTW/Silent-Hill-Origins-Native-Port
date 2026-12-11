// rtfssiop 0x34F4 _RtFsAsyncFileOpQueueWaitEmpty(queue): only checks queue isn't 0; it doesn't wait for anything.
// Returns nothing.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x34F4, RtFsAsyncFileOpQueueWaitEmpty)
{
    frame(c, 0x18);
    ASYNC_ASSERT(c, arg(c, 0) != 0, s_queue);
}
