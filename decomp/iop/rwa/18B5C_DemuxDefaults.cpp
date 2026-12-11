// rwa 0x18B5C void *DemuxDefaults(a0, DemuxSettings *s): the player defaults (PlayerDefaults), then +0 = 1, +4 = 1
// and the allocator 0x1E0A0 (+0x1C). Returns a0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x18B5C, DemuxDefaults)
{
    const uint32_t a0 = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, PlayerDefaults), a0, s);
    st32(c, s + 0, 1);
    st32(c, s + 4, 1);
    st32(c, s + 0x1C, mod(c, s_defaultAllocator));
    ret(c, a0);
}
