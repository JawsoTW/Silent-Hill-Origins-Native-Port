// rwa 0x1A478 Object *SpuOutDefaults(Object *o, SpuOutSettings *s): the player defaults (PlayerDefaults), then no
// format, the default allocator (0x1E0A0), no done callback, s[4] = 0, s[0] = 1 and 2 request slots. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x1A478, SpuOutDefaults)
{
    const uint32_t o = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, PlayerDefaults), o, s);
    st32(c, s + 0x1C, 0);
    st32(c, s + 0x20, mod(c, s_defaultAllocator));
    st32(c, s + 0x24, 0);
    st32(c, s + 0x28, 0);
    st32(c, s + 4, 0);
    st32(c, s + 0, 1);
    st32(c, s + 0xC, 2);
    ret(c, o);
}
