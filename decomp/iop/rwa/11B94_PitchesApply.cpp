// rwa 0x11B94 void PitchesApply(): sets every voice's pending pitch (g_pendingPitch, 48 halfwords, 0x8000 = none)
// with sceSdSetParam(i | 0x200) and marks it as none again.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_pendingPitch = 0x1E8C8;

IOP_DECOMP(rwa, 0x11B94, PitchesApply)
{
    frame(c, 0x20);
    for (uint32_t i = 0; i < 0x30; i++)
    {
        const uint32_t p = mod(c, g_pendingPitch) + (i << 1);
        if (ld16(c, p) != 0x8000)
        {
            call(c, mod(c, stub::sceSdSetParam), (i | 0x200) & 0xFFFF, ld16(c, p));
            st16(c, p, 0x8000);
        }
    }
}
