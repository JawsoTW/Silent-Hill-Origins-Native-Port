// sio2man 0x0108 sio2_unkn78_get(): SIO2 register 0x78.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0108, sio2_unkn78_get)
{
    ret(c, ld32(c, hw::UNKN78));
}
