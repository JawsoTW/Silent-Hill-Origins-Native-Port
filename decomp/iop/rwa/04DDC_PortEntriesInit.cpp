// rwa 0x4DDC void PortEntriesInit(Class *cls, int which): resets the class's input entries (which = 1) or output
// entries (anything else): each gets the first registered Type, no GUID reference, ReturnArg0 and an empty
// Identity.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ListGetAt = 0x7F30, IdentityInit = 0x81D4, ReturnArg0 = 0x4EF4;
static constexpr uint32_t kEntrySize = 24;

IOP_DECOMP(rwa, 0x4DDC, PortEntriesInit)
{
    frame(c, 0x28);
    const uint32_t cls = arg(c, 0);
    const uint32_t first = call(c, mod(c, ListGetAt), mod(c, g_types), 0);
    const uint32_t t = ld32(c, cls + rwclass::ports);
    const bool inputs = arg(c, 1) == 1;
    const uint32_t entries = ld32(c, t + (inputs ? 0x10 : 0x14)), n = ld16(c, t + (inputs ? 0xC : 0xE));
    for (uint32_t k = 0; k < n; ++k)
    {
        const uint32_t e = entries + k * kEntrySize;
        st32(c, e + 0xC, first);
        st32(c, e + 0x10, 0);
        st32(c, e + 0x14, mod(c, ReturnArg0));
        call(c, mod(c, IdentityInit), e);
    }
}
