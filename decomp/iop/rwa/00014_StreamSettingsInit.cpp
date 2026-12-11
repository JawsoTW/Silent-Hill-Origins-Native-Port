// rwa 0x14 StreamSettingsInit(settings): fills in a settings block for StreamCreate (0x6C): the default
// alloc/free callbacks and every other word zero. Returns nothing (v0 as it was).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DefaultAlloc = 0x0, DefaultFree = 0xC;

IOP_DECOMP(rwa, 0x14, StreamSettingsInit)
{
    const uint32_t settings = arg(c, 0);
    st32(c, settings + 0x00, mod(c, DefaultAlloc));
    st32(c, settings + 0x04, mod(c, DefaultFree));
    for (uint32_t offset = 0x08; offset <= 0x40; offset += 4)
        st32(c, settings + offset, 0);
}
