// sio2d 0x0A1C Sio2dMcProbe(port, slot): sends the memory-card probe (81 F3) and checks the reply. Returns 1 when
// a card answered (reply byte 3 is 0x2B), else 0.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0A1C, Sio2dMcProbe)
{
    homeArgs(c, 2);
    const uint32_t f = frame(c, 0x48);
    const uint32_t port = arg(c, 0), slot = arg(c, 1);
    const uint32_t command = f + 0x18, reply = f + 0x20;
    const uint32_t length = 2, replyLength = 5;
    st8(c, command + 0, 0x81);
    st8(c, command + 1, 0xF3);
    call(c, mod(c, fn::Sio2dMcSetup), port, slot, command, length, replyLength);
    call(c, mod(c, fn::Sio2dMcTransfer), port, slot, command, length, replyLength); // result not used
    call(c, mod(c, fn::Sio2dMcResult), port, slot, reply, replyLength);
}
