// rwa 0x15CDC AdmaRelease(Object *o): clears the hold bit (p[0x248] 0x200); when the rings aren't running yet
// (bit 0x80 clear) it marks them running and starts both (BufferRingStart) with interrupts held off. v0: the flags
// with 0x80 set, then CpuResumeIntr's result; untouched when they were already running.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingStart = 0xE304;

IOP_DECOMP(rwa, 0x15CDC, AdmaRelease)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x20);
    const uint32_t p = o + 0x40;
    st32(c, o + 0x288, ld32(c, o + 0x288) & ~0x200u);
    const uint32_t flags = ld32(c, o + 0x288);
    if (flags & 0x80)
        return;
    c.v0 = flags | 0x80;
    st32(c, p + 0x248, flags | 0x80);
    const uint32_t state = fr + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, BufferRingStart), p + 0xD0);
    call(c, mod(c, BufferRingStart), p + 0x11C);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
