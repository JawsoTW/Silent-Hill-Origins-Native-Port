// sio2man 0x01AC Sio2CtrlReset(): sets control bits 0xC (reset the FIFOs) before a transfer.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x01AC, Sio2CtrlReset)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_ctrl_set), call(c, mod(c, fn::sio2_ctrl_get)) | 0xC);
}
