// sio2man 0x006C sio2_portN_ctrl2_set(port, value): port control word 2 of one of the 4 ports.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x006C, sio2_portN_ctrl2_set)
{
    st32(c, hw::PORT_CTRL2 + arg(c, 0) * 8, arg(c, 1));
}
