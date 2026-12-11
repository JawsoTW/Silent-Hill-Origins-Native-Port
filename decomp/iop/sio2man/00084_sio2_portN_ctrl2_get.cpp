// sio2man 0x0084 sio2_portN_ctrl2_get(port): port control word 2 of one of the 4 ports.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0084, sio2_portN_ctrl2_get)
{
    ret(c, ld32(c, hw::PORT_CTRL2 + arg(c, 0) * 8));
}
