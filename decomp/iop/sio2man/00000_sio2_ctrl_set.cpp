// sio2man 0x0000 sio2_ctrl_set(value): writes the SIO2 control register.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0000, sio2_ctrl_set)
{
    st32(c, hw::CTRL, arg(c, 0));
    ret(c, hw::CTRL); // v0 is left holding the register's address
}
