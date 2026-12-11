// padman 0x5B68 DriverBuildCmd(): lets the driver of the pad id's type write its command bytes into buf (driver word +4). Returns that
// function's result; 0 when no driver has one (or the count itself when the table is empty).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5B68, DriverBuildCmd)
{
    frame(c, 0x18);
    const uint32_t type = (arg(c, 0) & 0xFF) >> 4, buf = arg(c, 1);
    const int32_t count = static_cast<int32_t>(ld32(c, mod(c, g_driverCount)));
    if (count <= 0)
        return ret(c, static_cast<uint32_t>(count));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
    {
        const uint32_t d = drvAt(c, i);
        if (ld8(c, d + drv::type) != type)
            continue;
        const uint32_t f = ld32(c, d + drv::buildCmd);
        if (f == 0)
            continue;
        c.v0 = f; // v0 holds f when it is called
        call(c, f, buf, buf, i);
        return;
    }
    ret(c, 0);
}
