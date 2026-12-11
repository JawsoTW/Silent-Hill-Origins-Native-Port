// sio2d 0x0834 Sio2dHasDriverType(type): 1 when a driver of that type is registered, else 0.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0834, Sio2dHasDriverType)
{
    homeArgs(c, 1);
    const uint32_t type = arg(c, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        if (ld32(c, driverSlot(c, i)) != 0 && ld32(c, ld32(c, driverSlot(c, i)) + drv::type) == type)
            return ret(c, 1);
    ret(c, 0);
}
