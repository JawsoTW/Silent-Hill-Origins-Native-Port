// rwa 0x30D8 CommandQueuePop(CommandQueue *q, Command *out): takes the command at the read position into out.
// Returns 1, or 0 when the ring is empty.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x30D8, CommandQueuePop)
{
    const uint32_t q = arg(c, 0), out = arg(c, 1);
    frame(c, 0x20);
    SemaphoreWait(c, q + cmdq::sema);
    const uint32_t read = ld16(c, q + cmdq::read);
    if (ld16(c, q + cmdq::write) == read && ld16(c, q + cmdq::full) == 0)
    {
        SemaphoreSignal(c, q + cmdq::sema);
        ret(c, 0);
        return;
    }
    const uint32_t e = ld32(c, q + cmdq::entries) + read * cmdq::entrySize;
    st32(c, out + 0x4, ld32(c, e + 0x4));
    st32(c, out + 0x0, ld32(c, e + 0x0));
    st32(c, out + 0x10, ld32(c, e + 0x10));
    st32(c, out + 0xC, ld32(c, e + 0xC));
    st32(c, out + 0x8, ld32(c, e + 0x8));
    uint32_t next = ld16(c, q + cmdq::read) + 1;
    st16(c, q + cmdq::full, 0);
    if (next == ld16(c, q + cmdq::capacity))
        next = 0;
    st16(c, q + cmdq::read, next);
    SemaphoreSignal(c, q + cmdq::sema);
    ret(c, 1);
}
