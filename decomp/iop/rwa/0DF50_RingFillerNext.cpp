// rwa 0xDF50 Block *RingFillerNext(index, uint32_t half, Ring *ring): a filler callback that hands out the blocks of
// a ring (0x38 bytes each at ring+0x24, count at 0x28, position at 0x2C) in turn. Only while the ring is on (+4 is 1)
// and the next block belongs to this half (its +0x1C is half & 1): the block is marked busy, the position moves on
// (wrapping) and the handed-out count (+0x30) goes up. When the block belongs to the other half, the miss count
// (+0x3C) goes up instead. Returns the block or 0; never changes the done flag.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xDF50, RingFillerNext)
{
    const uint32_t half = arg(c, 1), ring = arg(c, 2);
    const uint32_t state = frame(c, 0x28) + 0x24;
    if (ld32(c, ring + 4) != 1)
        return ret(c, 0);
    const uint32_t b = ld32(c, ring + 0x24) + ld16(c, ring + 0x2C) * 0x38;
    if (ld32(c, b + 0x1C) != (half & 1))
    {
        st32(c, ring + 0x3C, ld32(c, ring + 0x3C) + 1);
        return ret(c, 0);
    }
    st32(c, b, 1);
    st16(c, ring + 0x2C, ld16(c, ring + 0x2C) + 1);
    if (static_cast<int32_t>(ld16(c, ring + 0x2C)) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
        st16(c, ring + 0x2C, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ring + 0x30, ld32(c, ring + 0x30) + 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, b);
}
