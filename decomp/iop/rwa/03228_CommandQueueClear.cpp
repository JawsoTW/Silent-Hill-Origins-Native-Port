// rwa 0x3228 CommandQueueClear(CommandQueue *q): drops every queued command (read = write, not full). Returns
// nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x3228, CommandQueueClear)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x18);
    SemaphoreWait(c, q + cmdq::sema);
    st16(c, q + cmdq::read, ld16(c, q + cmdq::write));
    st16(c, q + cmdq::full, 0);
    SemaphoreSignal(c, q + cmdq::sema);
}
