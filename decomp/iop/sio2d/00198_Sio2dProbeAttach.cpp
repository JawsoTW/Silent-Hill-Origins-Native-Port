// sio2d 0x0198 Sio2dProbeAttach(device, type): offers a newly found device to the registered drivers of that type,
// in order. The first whose probe and attach both return 1 gets it (device->driver, unless one is already set,
// which only prints "sio2ProbAttach error"). Returns 1 when a driver took it, 0 when none did.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0198, Sio2dProbeAttach)
{
    homeArgs(c, 2);
    frame(c, 0x20);
    const uint32_t d = arg(c, 0), type = arg(c, 1);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
    {
        if (ld32(c, driverSlot(c, i)) == 0)
            continue;
        if (ld32(c, ld32(c, driverSlot(c, i)) + drv::type) != type)
            continue;
        if (ld32(c, ld32(c, driverSlot(c, i)) + drv::probe) == 0)
            continue;
        c.v0 = ld32(c, ld32(c, driverSlot(c, i)) + drv::probe); // jalr v0
        if (call(c, c.v0, d) != 1)
            continue;
        if (ld32(c, ld32(c, driverSlot(c, i)) + drv::attach) == 0)
            continue;
        c.v0 = ld32(c, ld32(c, driverSlot(c, i)) + drv::attach); // jalr v0
        if (call(c, c.v0, d) != 1)
            continue;
        if (ld32(c, d + dev::driver) == 0)
            st32(c, d + dev::driver, ld32(c, driverSlot(c, i)));
        else
            call(c, mod(c, stub::Kprintf), mod(c, s_attachError));
        return ret(c, 1);
    }
    ret(c, 0);
}
