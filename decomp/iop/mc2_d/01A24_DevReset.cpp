// mc2_d 0x1A24 DevReset(): (port): resets the port's device in sio2d and marks the entry empty.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1A24, DevReset)
{
    frame(c, 0x18);
    const uint32_t d = mod(c, g_devs) + (arg(c, 0) - 2) * dev::size;
    call(c, mod(c, stub::Sio2dDevReset), ld32(c, d + dev::device));
    st8(c, d + dev::attached, 0);
}
