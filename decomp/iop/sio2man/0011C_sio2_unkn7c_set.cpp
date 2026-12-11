// sio2man 0x011C sio2_unkn7c_set(value): SIO2 register 0x7C.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x011C, sio2_unkn7c_set)
{
    st32(c, hw::UNKN7C, arg(c, 0));
    ret(c, hw::UNKN7C);
}
