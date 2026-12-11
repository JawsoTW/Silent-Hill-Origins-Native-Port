// padman 0x5910 DriversInit(): empties the driver table.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5910, DriversInit)
{
    for (int32_t i = 15; i >= 0; --i)
        st8(c, drvAt(c, i) + drv::type, 0);
    st32(c, mod(c, g_driverCount), 0);
    ret(c, static_cast<uint32_t>(-0x48)); // left in v0 by the loop's offset counter
}
