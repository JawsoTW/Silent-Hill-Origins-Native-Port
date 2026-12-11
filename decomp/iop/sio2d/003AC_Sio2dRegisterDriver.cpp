// sio2d 0x03AC Sio2dRegisterDriver(driver) (export 6): puts the driver in the first free slot of g_drivers (none
// free: returns 0), then offers it what is already plugged in: for a pad driver the first port (0, then 1) with an
// unattached device that answers the pad probe and that a driver takes; for a memory-card driver every port 2-3 whose
// device answers the card probe. Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x03AC, Sio2dRegisterDriver)
{
    homeArgs(c, 1);
    const uint32_t f = frame(c, 0x50);
    const uint32_t driver = arg(c, 0);
    const uint32_t answer = f + 0x28; // the pad probe's reply (byte 1 is the device type)
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    bool registered = false;
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        if (ld32(c, driverSlot(c, i)) == 0)
        {
            st32(c, driverSlot(c, i), driver);
            registered = true;
            break;
        }
    if (!registered)
    {
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
        return ret(c, 0);
    }
    if (ld32(c, driver + drv::type) == TYPE_PAD)
        for (int32_t port = 0; port < 2; ++port)
        {
            const uint32_t d = device(c, port, 0);
            if (ld32(c, d + dev::attached) != 0)
                continue;
            if (static_cast<int32_t>(call(c, mod(c, fn::Sio2dPadProbe), port, 0, answer)) <= 0)
                continue;
            st32(c, d + dev::type, ld8(c, answer + 1));
            if (call(c, mod(c, fn::Sio2dProbeAttach), d, TYPE_PAD) == 1)
            {
                st32(c, d + dev::attached, 1);
                break;
            }
        }
    if (ld32(c, driver + drv::type) == TYPE_MC)
        for (int32_t port = 2; port < 4; ++port)
        {
            const uint32_t d = device(c, port, 0);
            if (ld32(c, d + dev::attached) != 0)
                continue;
            if (call(c, mod(c, fn::Sio2dMcProbe), port, 0) == 0)
                continue;
            st32(c, d + dev::type, TYPE_MC);
            if (call(c, mod(c, fn::Sio2dProbeAttach), d, TYPE_MC) == 1)
                st32(c, d + dev::attached, 1);
        }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 1);
}
