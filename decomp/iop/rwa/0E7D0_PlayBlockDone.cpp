// rwa 0xE7D0 PlayBlockDone(a0, Block *b, Ring *ring): a play block's done callback. A block of the caller's own
// (not the shared play buffer) is no longer queued (+0x34 down); the block goes back to idle on the shared buffer,
// the ring's event (+8) fires (ring, b) unless its kind is 1, the read position moves on (wrapping) and the handed-out
// count (+0x30) goes down. v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, g_playBuffer = 0x1E6E8;

IOP_DECOMP(rwa, 0xE7D0, PlayBlockDone)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    if (ld32(c, b + dmaq::bIop) != ld32(c, mod(c, g_playBuffer)))
        st16(c, ring + 0x34, ld16(c, ring + 0x34) - 1);
    st32(c, b, 1);
    st32(c, b + dmaq::bIop, ld32(c, mod(c, g_playBuffer)));
    if (ld32(c, ring + 8) != event::kNone)
        call(c, mod(c, EventFire), ring + 8, ring, b);
    st16(c, ring + 0x2A, ld16(c, ring + 0x2A) + 1);
    if (static_cast<int32_t>(ld16(c, ring + 0x2A)) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
        st16(c, ring + 0x2A, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ring + 0x30, ld32(c, ring + 0x30) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
