// sio2man 0x018C Sio2CtrlInit(): the control register's start-up value, 0x3BC.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x018C, Sio2CtrlInit)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_ctrl_set), 0x3BC);
}
