// mc2_d 0x1978 DevExit(): (port, slot): for port 3, takes the driver back from sio2d. A port other than 2/3 is only printed.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1978, DevExit)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = port - 2;
    if (i >= 2)
    {
        call(c, mod(c, stub::Kprintf), mod(c, s_badPortNum), i);
        return;
    }
    ret(c, 3); // v0 still holds the 3 it compared the port with
    if (port == 3)
        call(c, mod(c, stub::Sio2dUnregisterDriver), mod(c, g_driver));
}
