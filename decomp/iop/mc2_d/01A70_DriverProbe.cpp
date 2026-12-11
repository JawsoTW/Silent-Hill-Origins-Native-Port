// mc2_d 0x1A70 DriverProbe(): (device): sio2d's "is this yours?": 1 for a device of a type above 0 in port 2 or 3
// whose entry is empty. A port below 2 is printed.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1A70, DriverProbe)
{
    frame(c, 0x20);
    const uint32_t d = arg(c, 0);
    const uint32_t port = call(c, mod(c, stub::Sio2dGetDevInfo), d, 1);
    call(c, mod(c, stub::Sio2dGetDevInfo), d, 2);
    const uint32_t type = call(c, mod(c, stub::Sio2dGetDevInfo), d, 0);
    const int32_t i = static_cast<int32_t>(port - 2);
    if (i < 0)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPortNo), i);
        return ret(c, 0);
    }
    if (i >= 2 || ld8(c, mod(c, g_devs) + i * dev::size + dev::attached) != 0)
        return ret(c, 0);
    ret(c, static_cast<int32_t>(type) > 0);
}
