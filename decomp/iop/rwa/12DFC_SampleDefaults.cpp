// rwa 0x12DFC Object *SampleDefaults(Object *o, SampleSettings *s): the SPU2 sample voice class's default settings:
// no end callback (s[0x24] / s[0x28]), the allocator 0x1E0A0 at s[0x20], s[0x1C] = 0, s[0x2C] = 3; then the
// player's defaults (fn_99F4) and s[0] = 1, s[4] = 0, s[0xC] = 4 (slots). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x12DFC, SampleDefaults)
{
    const uint32_t o = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    st32(c, s + 0x1C, 0);
    st32(c, s + 0x20, mod(c, s_defaultAllocator));
    st32(c, s + 0x24, 0);
    st32(c, s + 0x28, 0);
    st32(c, s + 0x2C, 3);
    call(c, mod(c, PlayerDefaults), o, s);
    st32(c, s + 4, 0);
    st32(c, s + 0, 1);
    st32(c, s + 0xC, 4);
    ret(c, o);
}
