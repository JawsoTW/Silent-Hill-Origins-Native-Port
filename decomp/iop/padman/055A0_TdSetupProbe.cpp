// padman 0x55A0 TdSetupProbe(): sets up the exchange of port, slot with the "type 0" command (what a not yet known pad gets):
// control words, sizes and the command bytes from driver type 0, for the given SIO2 mode. Returns 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x55A0, TdSetupProbe)
{
    const uint32_t port = arg(c, 0), slot = arg(c, 1), mode = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    call(c, mod(c, fn::TdSetCtrl1), port, slot, call(c, mod(c, fn::DriverCtrl1), 0, mode, 0));
    call(c, mod(c, fn::TdSetCtrl2), port, slot, call(c, mod(c, fn::DriverCtrl2), 0, mode));
    call(c, mod(c, fn::TdSetCtrl3), port, slot, call(c, mod(c, fn::Ctrl3), 0));
    call(c, mod(c, fn::TdSetSendSize), port, slot, call(c, mod(c, fn::SendSize), 0));
    call(c, mod(c, fn::TdSetRecvSize), port, slot, call(c, mod(c, fn::RecvSize), 0));
    const uint32_t buf = f + 0x10;
    call(c, mod(c, fn::DriverBuildCmd), 0, buf);
    call(c, mod(c, fn::TdSetSend), port, slot, 0, buf);
    ret(c, 1);
}
