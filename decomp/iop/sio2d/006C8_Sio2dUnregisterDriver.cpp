// sio2d 0x06C8 Sio2dUnregisterDriver(driver) (export 7): takes the driver out of g_drivers. Returns 1, or 0 when
// it was not registered.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x06C8, Sio2dUnregisterDriver)
{
    homeArgs(c, 1);
    frame(c, 0x20);
    const uint32_t driver = arg(c, 0);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        if (ld32(c, driverSlot(c, i)) == driver)
        {
            st32(c, driverSlot(c, i), 0);
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            return ret(c, 1);
        }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 0);
}
