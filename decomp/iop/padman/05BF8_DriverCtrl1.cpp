// padman 0x5BF8 DriverCtrl1(): port control word 1 for the pad id's type: driver word +8 called with (mode, a2). 0 when none.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5BF8, DriverCtrl1)
{
    frame(c, 0x18);
    const uint32_t type = (arg(c, 0) & 0xFF) >> 4, a1 = arg(c, 1), a2 = arg(c, 2);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
    {
        const uint32_t d = drvAt(c, i);
        if (ld8(c, d + drv::type) != type)
            continue;
        const uint32_t f = ld32(c, d + drv::ctrl1);
        if (f == 0)
            continue;
        c.v0 = f; // v0 holds f when it is called
        call(c, f, a1, a2, a2, i);
        return;
    }
    ret(c, 0);
}
