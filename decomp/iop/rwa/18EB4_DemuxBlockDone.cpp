// rwa 0x18EB4 DemuxBlockDone(Block *b, const DemuxCookie *k): a channel finished its block. k = { p, channel }:
// the channel's count i (p[0x78][ch]) picks the request slot; the channel's flag bit is cleared and, once no
// channel (of p[0x4C]) still needs the slot, its request is given back (done callback r[0x10], cb[0](r, cb[4]),
// with interrupts off) and the slot emptied. The count moves on, wrapping at n (p[0x64]). v0 is left as it was,
// or the last call's result.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x18EB4, DemuxBlockDone)
{
    const uint32_t k = arg(c, 1);
    const uint32_t fr = frame(c, 0x28);
    const uint32_t p = ld32(c, k + 0), ch = ld32(c, k + 4);
    const uint32_t count = ld32(c, p + 0x78) + ch * 4;
    {
        const uint32_t flags = ld32(c, p + 0x6C) + ld32(c, count) * 4;
        st32(c, flags, ld32(c, flags) & ~(1u << (ch & 31)));
    }
    const uint32_t all = (1u << (ld32(c, p + 0x4C) & 31)) - 1;
    if ((all & ld32(c, ld32(c, p + 0x6C) + ld32(c, count) * 4)) == 0)
    {
        const uint32_t state = fr + 0x24;
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = ld32(c, ld32(c, p + 0x70) + ld32(c, count) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        st32(c, ld32(c, p + 0x70) + ld32(c, count) * 4, 0);
    }
    st32(c, count, ld32(c, count) + 1);
    if (ld32(c, count) >= ld32(c, p + 0x64))
        st32(c, count, 0);
}
