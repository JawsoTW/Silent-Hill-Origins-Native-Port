// padman 0x5B0C DriverKnown(): 1 when a driver is registered for the pad id's type (high nibble).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5B0C, DriverKnown)
{
    const uint32_t type = (arg(c, 0) & 0xFF) >> 4;
    const int32_t n = static_cast<int32_t>(ld32(c, mod(c, g_driverCount)));
    for (int32_t i = 0; i < n; ++i)
        if (ld8(c, drvAt(c, i) + drv::type) == type)
            return ret(c, 1);
    ret(c, 0);
}
