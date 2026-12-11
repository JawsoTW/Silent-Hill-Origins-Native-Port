// sio2man 0x0014 sio2_ctrl_get(): the SIO2 control register.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0014, sio2_ctrl_get)
{
    ret(c, ld32(c, hw::CTRL));
}
