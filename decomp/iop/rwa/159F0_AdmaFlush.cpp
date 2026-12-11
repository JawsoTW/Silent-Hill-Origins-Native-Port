// rwa 0x159F0 AdmaFlush(Object *o, int all): with all non-zero, marks the stream flushing (p[0x248] |= 0x10) and
// finishes every queued request in the word table p[0x94] from the read index p[0xB4] on (wrapping at p[0x84]):
// with interrupts held off each request r gets its done callback (r->cb = r[0x10]: cb[0](r), argument cb[1] in
// a1), then its slot is cleared; then the counters 0xC8, 0xB8, 0xAC, 0xB0 and the index are zeroed. With all = 0
// it does nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x159F0, AdmaFlush)
{
    const uint32_t o = arg(c, 0), all = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    const uint32_t p = o + 0x40;
    if (all == 0)
        return;
    st32(c, p + 0x248, ld32(c, p + 0x248) | 0x10);
    const uint32_t state = fr + 0x1C;
    while (ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4) != 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4, 0);
        st32(c, p + 0xB4, ld32(c, p + 0xB4) + 1);
        if (ld32(c, p + 0xB4) == ld32(c, p + 0x84))
            st32(c, p + 0xB4, 0);
    }
    st32(c, p + 0xC8, 0);
    st32(c, p + 0xB8, 0);
    st32(c, p + 0xAC, 0);
    st32(c, p + 0xB0, 0);
    st32(c, p + 0xB4, 0);
}
