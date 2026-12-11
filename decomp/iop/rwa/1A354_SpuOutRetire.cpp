// rwa 0x1A354 SpuOutRetire(Object *o): gives back the oldest request (slot +0x90 of the slots at +0x84) once it is
// no longer busy (bit 31 of its first word clear): when it was the last one (flag 8) the mode goes to 1
// (PlayerSetMode); then its done callback r[0x10] (cb[0](r, cb[4])) runs with interrupts off, the slot is emptied
// and the index moves on, wrapping at n (+0x98). After a last request the finished callback +0x24C runs (if set) as
// fn(o, +0x250). v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74;

IOP_DECOMP(rwa, 0x1A354, SpuOutRetire)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x30);
    const uint32_t p = o + 0x40;
    const uint32_t r = ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x90) * 4);
    if (r == 0 || (ld32(c, r) & 0x80000000u))
        return;
    bool last = false;
    if (ld32(c, r) & 8)
    {
        st32(c, fr + 0x2C, 1);
        call(c, mod(c, PlayerSetMode), o, 0, fr + 0x2C);
        last = true;
    }
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x28);
    const uint32_t cb = ld32(c, r + 0x10);
    c.v0 = ld32(c, cb + 0);
    call(c, c.v0, r, ld32(c, cb + 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x28));
    st32(c, ld32(c, p + 0x44) + ld32(c, p + 0x50) * 4, 0);
    st32(c, p + 0x50, ld32(c, p + 0x50) + 1);
    if (ld32(c, p + 0x50) == ld32(c, p + 0x58))
        st32(c, p + 0x50, 0);
    if (last && ld32(c, p + 0x20C) != 0)
    {
        c.v0 = ld32(c, p + 0x20C);
        call(c, c.v0, o, ld32(c, p + 0x210));
    }
}
