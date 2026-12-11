// padman 0x5940 DriverRegister(): adds a driver (0x48 bytes: type byte, then 16 function words) to the table. Returns 1, or 0 when
// the table already holds 15, the pointer is 0, or that type is already there.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5940, DriverRegister)
{
    const uint32_t d = arg(c, 0);
    const int32_t n = static_cast<int32_t>(ld32(c, mod(c, g_driverCount)));
    if (!(n + 1 < 16) || d == 0)
        return ret(c, 0);
    for (int32_t i = 0; i < n; ++i)
        if (ld8(c, d + drv::type) == ld8(c, drvAt(c, i) + drv::type))
            return ret(c, 0);
    st8(c, drvAt(c, ld32(c, mod(c, g_driverCount))) + drv::type, ld8(c, d + drv::type));
    const uint32_t k = ld32(c, mod(c, g_driverCount));
    for (uint32_t w = 4; w <= 0x44; w += 4)
        st32(c, drvAt(c, k) + w, ld32(c, d + w));
    st32(c, mod(c, g_driverCount), k + 1);
    ret(c, 1);
}
