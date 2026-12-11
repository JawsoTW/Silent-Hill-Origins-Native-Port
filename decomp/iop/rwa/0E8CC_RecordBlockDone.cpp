// rwa 0xE8CC RecordBlockDone(a0, Block *b, Ring *ring): a record block's done callback, like PlayBlockDone on the
// record buffer (field +0x14), except that the ring's event (+8) always fires (ring, b). v0 is CpuResumeIntr's.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EventFire = 0xC894, g_recordBuffer = 0x1E6EC;

IOP_DECOMP(rwa, 0xE8CC, RecordBlockDone)
{
    const uint32_t b = arg(c, 1), ring = arg(c, 2);
    const uint32_t state = frame(c, 0x20) + 0x1C;
    if (ld32(c, b + dmaq::bSpu) != ld32(c, mod(c, g_recordBuffer)))
        st16(c, ring + 0x34, ld16(c, ring + 0x34) - 1);
    st32(c, b, 1);
    st32(c, b + dmaq::bSpu, ld32(c, mod(c, g_recordBuffer)));
    call(c, mod(c, EventFire), ring + 8, ring, b);
    st16(c, ring + 0x2A, ld16(c, ring + 0x2A) + 1);
    if (static_cast<int32_t>(ld16(c, ring + 0x2A)) >= static_cast<int32_t>(ld16(c, ring + 0x28)))
        st16(c, ring + 0x2A, 0);
    call(c, mod(c, stub::CpuSuspendIntr), state);
    st32(c, ring + 0x30, ld32(c, ring + 0x30) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
