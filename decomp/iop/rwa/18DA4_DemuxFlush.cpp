// rwa 0x18DA4 DemuxFlush(Object *o, int all): with all set, every filled request slot is given back (its flags
// cleared, then its done callback r[0x10] called as cb[0](r, cb[4]) with interrupts off) and emptied, and every
// channel's read index and count go back to 0. v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x18DA4, DemuxFlush)
{
    const uint32_t o = arg(c, 0), all = arg(c, 1);
    const uint32_t fr = frame(c, 0x28);
    const uint32_t p = o + 0x40;
    if (all == 0)
        return;
    const uint32_t state = fr + 0x24;
    for (uint32_t i = 0; i < ld32(c, p + 0x64); ++i)
    {
        if (ld32(c, ld32(c, p + 0x70) + i * 4) == 0)
            continue;
        st32(c, ld32(c, p + 0x6C) + i * 4, 0);
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = ld32(c, ld32(c, p + 0x70) + i * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        st32(c, ld32(c, p + 0x70) + i * 4, 0);
    }
    for (uint32_t ch = 0; ch < ld32(c, p + 0x4C); ++ch)
    {
        st32(c, ld32(c, p + 0x74) + ch * 4, 0);
        st32(c, ld32(c, p + 0x78) + ch * 4, 0);
    }
}
