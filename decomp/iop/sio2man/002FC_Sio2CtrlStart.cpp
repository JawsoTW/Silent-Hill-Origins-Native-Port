// sio2man 0x02FC Sio2CtrlStart(): sets control bit 0 (start the transfer).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x02FC, Sio2CtrlStart)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_ctrl_set), call(c, mod(c, fn::sio2_ctrl_get)) | 1);
}
