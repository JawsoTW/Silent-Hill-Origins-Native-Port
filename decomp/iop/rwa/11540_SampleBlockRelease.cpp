// rwa 0x11540 int SampleBlockRelease(Obj *o): hands the object's current block (s+0x98, s = o + 0x40) back through
// the block's release callback (block+0x10: fn, arg; called as fn(block, arg) under the interrupt lock), forgets it
// and moves the slot (s+0xF8) on, wrapping at s+0x88. Returns 1 when the block was marked last (flag bit 3), else 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11540, SampleBlockRelease)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    const uint32_t last = (ld32(c, ld32(c, s + 0x98)) & 8) ? 1 : 0;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t block = ld32(c, s + 0x98), cb = ld32(c, block + 0x10);
    c.v0 = ld32(c, cb); // jalr v0
    call(c, c.v0, block, ld32(c, cb + 4), arg(c, 2), arg(c, 3));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    st32(c, s + 0x98, 0);
    st32(c, s + 0xF8, ld32(c, s + 0xF8) + 1);
    if (ld32(c, s + 0xF8) == ld32(c, s + 0x88))
        st32(c, s + 0xF8, 0);
    ret(c, last);
}
