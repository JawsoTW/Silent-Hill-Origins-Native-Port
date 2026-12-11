// rwa 0x2F7C CommandQueuePush(CommandQueue *q, w1, w2, w3, w0, w4): adds the command {w0, w1, w2, w3, w4} at the
// write position. Returns 1, or 0 when the ring is full.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x2F7C, CommandQueuePush)
{
    const uint32_t q = arg(c, 0);
    frame(c, 0x28);
    SemaphoreWait(c, q + cmdq::sema);
    uint32_t write = ld16(c, q + cmdq::write);
    if (write == ld16(c, q + cmdq::read) && ld16(c, q + cmdq::full) != 0)
    {
        SemaphoreSignal(c, q + cmdq::sema);
        ret(c, 0);
        return;
    }
    const uint32_t e = ld32(c, q + cmdq::entries) + write * cmdq::entrySize;
    st32(c, e + 0x4, arg(c, 1));
    st32(c, e + 0x8, arg(c, 2));
    st32(c, e + 0x10, arg(c, 5));
    st32(c, e + 0xC, arg(c, 3));
    st32(c, e + 0x0, arg(c, 4));
    write = ld16(c, q + cmdq::write) + 1;
    if (write == ld16(c, q + cmdq::capacity))
        write = 0;
    if (write == ld16(c, q + cmdq::read))
        st16(c, q + cmdq::full, 1);
    st16(c, q + cmdq::write, write);
    SemaphoreSignal(c, q + cmdq::sema);
    ret(c, 1);
}
