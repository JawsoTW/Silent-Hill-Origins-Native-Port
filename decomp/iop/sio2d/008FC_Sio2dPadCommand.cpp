// sio2d 0x08FC Sio2dPadCommand(port, slot, command, reply, length) (not exported, unused here): sends a pad command
// of length bytes and copies the reply. Returns what Sio2dPadResult gives (the reply length, or 0 on no answer).
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x08FC, Sio2dPadCommand)
{
    homeArgs(c, 4);
    frame(c, 0x20);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), command = arg(c, 2), reply = arg(c, 3);
    call(c, mod(c, fn::Sio2dPadSetup), port, slot, command, arg(c, 4));
    call(c, mod(c, fn::Sio2dPadTransfer));
    call(c, mod(c, fn::Sio2dPadResult), port, slot, reply);
}
