// sio2man 0x00F4 sio2_unkn78_set(value): SIO2 register 0x78.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00F4, sio2_unkn78_set)
{
    st32(c, hw::UNKN78, arg(c, 0));
    ret(c, hw::UNKN78);
}
