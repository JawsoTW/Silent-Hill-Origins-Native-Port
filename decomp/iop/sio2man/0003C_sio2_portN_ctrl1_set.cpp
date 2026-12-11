// sio2man 0x003C sio2_portN_ctrl1_set(port, value): port control word 1 of one of the 4 ports.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x003C, sio2_portN_ctrl1_set)
{
    st32(c, hw::PORT_CTRL1 + arg(c, 0) * 8, arg(c, 1));
}
