// rwa 0xDDFC int FillerAdd(int index, Filler *f): appends a filler (next, prev, callback 8, arg 0xC) to the end of
// channel index's filler list, the one StreamFill asks for blocks first. Returns 1.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDDFC, FillerAdd)
{
    const uint32_t index = arg(c, 0), f = arg(c, 1);
    const uint32_t head = mod(c, stream::g_state) + index * stream::stateSize + 0x1C + 0x1C4;
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    if (ld32(c, head) == head)
    {
        st32(c, f, head);
        st32(c, f + 4, head);
        st32(c, ld32(c, head) + 4, f);
        st32(c, head, f);
    }
    else
    {
        const uint32_t tail = ld32(c, head + 4);
        st32(c, f, ld32(c, tail));
        st32(c, f + 4, tail);
        st32(c, ld32(c, tail) + 4, f);
        st32(c, tail, f);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, 1);
}
