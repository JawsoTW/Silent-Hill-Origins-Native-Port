// sio2d 0x0070 Sio2dGetDevInfo(device, which) (export 9): which 0 = the device's type, 1 = its port, 2 = its slot.
// Anything else prints "invalid type" and gives 0.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0070, Sio2dGetDevInfo)
{
    homeArgs(c, 2);
    frame(c, 0x20);
    const uint32_t d = arg(c, 0);
    switch (static_cast<int32_t>(arg(c, 1)))
    {
    case 0: return ret(c, ld32(c, d + dev::type));
    case 1: return ret(c, ld32(c, d + dev::port));
    case 2: return ret(c, ld32(c, d + dev::slot));
    default:
        call(c, mod(c, stub::Kprintf), mod(c, s_invalidType));
        ret(c, 0);
    }
}
