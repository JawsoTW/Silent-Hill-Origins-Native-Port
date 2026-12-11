// mc2_d 0x1900 DevInit(): (port, slot, thread): clears the port's device entry and keeps its thread; for port 3 (the
// second, so both are ready) registers the driver with sio2d. A port other than 2/3 is only printed.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1900, DevInit)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = port - 2;
    if (i >= 2)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPortNum), i);
        return;
    }
    const uint32_t d = mod(c, g_devs) + i * dev::size;
    st32(c, d + dev::device, 0);
    st8(c, d + dev::type, 0);
    st8(c, d + dev::attached, 0);
    st32(c, d + dev::thread, arg(c, 2));
    ret(c, 3); // v0 still holds the 3 it compared the port with
    if (port == 3)
        call(c, mod(c, stub::Sio2dRegisterDriver), mod(c, g_driver));
}
