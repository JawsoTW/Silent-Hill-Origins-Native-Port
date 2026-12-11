// rwa 0x1A5D8 SpuOutFlush(Object *o, int all): with all set: marks the output flushing (flag 0x800 at +0x240, with
// interrupts off), retires what it can (SpuOutRetire), then gives back every request still in a slot from the
// read index +0x8C on (its busy bit 31 cleared first, then its done callback r[0x10], cb[0](r, cb[4]), with
// interrupts off), emptying each and wrapping at n (+0x98). Then the indexes and counts +0x88..+0xA4 go to 0 and
// the flushing flag is cleared. v0 is left as the last call's result.
#include <initializer_list>
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuOutRetire = 0x1A354;

IOP_DECOMP(rwa, 0x1A5D8, SpuOutFlush)
{
    const uint32_t o = arg(c, 0), all = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    if (all == 0)
        return;
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x1C);
    st16(c, o + 0x240, ld16(c, o + 0x240) | 0x800);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x1C));
    call(c, mod(c, SpuOutRetire), o);
    while (ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4) != 0)
    {
        const uint32_t busy = ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4);
        st32(c, busy, ld32(c, busy) & 0x7FFFFFFFu);
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x18);
        const uint32_t r = ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x18));
        st32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4, 0);
        st32(c, o + 0x8C, ld32(c, o + 0x8C) + 1);
        if (ld32(c, o + 0x8C) == ld32(c, o + 0x98))
            st32(c, o + 0x8C, 0);
    }
    for (uint32_t off : {0xA0u, 0xA4u, 0x8Cu, 0x94u, 0x88u, 0x90u})
        st32(c, o + off, 0);
    st16(c, o + 0x240, ld16(c, o + 0x240) & 0xF7FF);
}
