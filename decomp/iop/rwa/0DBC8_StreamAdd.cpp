// rwa 0xDBC8 int StreamAdd(Source *src, int priority): queues a source at the head of the list for priority 1-3
// (stream::g_lists + (priority - 1) * 8), stamping it with the next sequence number. Returns 1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDBC8, StreamAdd)
{
    const uint32_t src = arg(c, 0), priority = arg(c, 1);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t seq = mod(c, stream::g_state);
    const uint32_t list = mod(c, stream::g_lists) + (priority - 1) * 8;
    st32(c, src + 0x40, ld32(c, seq));
    st32(c, seq, ld32(c, seq) + 1);
    st32(c, src, ld32(c, list));
    st32(c, src + 4, list);
    st32(c, ld32(c, list) + 4, src);
    st32(c, list, src);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
