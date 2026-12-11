// mc2_d 0x1B14 DriverAttach(): (device): sio2d hands over a card: fills the port's device entry, checks the card
// (Mc2CardCheck); when it answers, marks the entry in use and starts the port's thread. 1 then, else 0.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1B14, DriverAttach)
{
    frame(c, 0x28);
    const uint32_t d = arg(c, 0);
    const uint32_t port = call(c, mod(c, stub::Sio2dGetDevInfo), d, 1);
    const uint32_t i = port - 2, e = mod(c, g_devs) + i * dev::size;
    st32(c, e + dev::device, d);
    st8(c, e + dev::type, call(c, mod(c, stub::Sio2dGetDevInfo), d, 0));
    st32(c, e + dev::port, port);
    st32(c, e + dev::slot, call(c, mod(c, stub::Sio2dGetDevInfo), d, 2));
    if (call(c, mod(c, fn::Mc2CardCheck), i) == 0)
        return ret(c, 0);
    st8(c, e + dev::attached, 1);
    call(c, mod(c, stub::StartThread), ld32(c, e + dev::thread), i);
    ret(c, 1);
}
