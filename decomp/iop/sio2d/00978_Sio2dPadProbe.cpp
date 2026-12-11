// sio2d 0x0978 Sio2dPadProbe(port, slot, reply): sends the pad "read data" command (01 42 00 00 00) and copies the
// 5-byte reply (byte 1 is the controller's type). Returns the reply length, or 0 when nothing answered.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0978, Sio2dPadProbe)
{
    homeArgs(c, 3);
    const uint32_t f = frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), reply = arg(c, 2);
    const uint32_t command = f + 0x18; // a copy of the 8-byte constant
    for (uint32_t i = 0; i < 8; ++i)
        st8(c, command + i, ld8(c, mod(c, k_padProbeCmd) + i));
    call(c, mod(c, fn::Sio2dPadSetup), port, slot, command, 5);
    call(c, mod(c, fn::Sio2dPadTransfer));
    call(c, mod(c, fn::Sio2dPadResult), port, slot, reply);
}
