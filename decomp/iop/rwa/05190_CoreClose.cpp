// rwa 0x5190 CoreClose(): resumes the core if it is suspended, then closes the 11 subsystems in reverse order and
// marks the core closed. Returns nothing (v0 is the last close function's result).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CoreResume = 0x5258;

IOP_DECOMP(rwa, 0x5190, CoreClose)
{
    frame(c, 0x18);
    st32(c, mod(c, g_coreClosing), 1);
    if (ld32(c, mod(c, g_coreSuspended)) == 1)
        call(c, mod(c, CoreResume));
    for (uint32_t i = 11; i != 0; --i)
    {
        const uint32_t close = ld32(c, mod(c, g_subsystems) + (i - 1) * 8 + 4);
        c.v0 = close; // jalr v0
        call(c, close);
    }
    st32(c, mod(c, g_coreOpen), 0);
    st32(c, mod(c, g_coreClosing), 0);
}
