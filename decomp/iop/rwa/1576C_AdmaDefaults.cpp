// rwa 0x1576C void *AdmaDefaults(a0, AdmaSettings *s): the default settings: no format (+0x1C), the allocator
// 0x1E0A0 (+0x20), +0x24 / +0x28 = 0, both cores allowed (+0x2C = 3), the player defaults (PlayerDefaults), then
// +4 = 0, +0 = 1 and 4 entries (+0xC). Returns a0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x1576C, AdmaDefaults)
{
    const uint32_t a0 = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    st32(c, s + 0x1C, 0);
    st32(c, s + 0x20, mod(c, s_defaultAllocator));
    st32(c, s + 0x24, 0);
    st32(c, s + 0x28, 0);
    st32(c, s + 0x2C, 3);
    call(c, mod(c, PlayerDefaults), a0, s);
    st32(c, s + 4, 0);
    st32(c, s + 0, 1);
    st32(c, s + 0xC, 4);
    ret(c, a0);
}
