// sio2man 0x0130 sio2_unkn7c_get(): SIO2 register 0x7C.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0130, sio2_unkn7c_get)
{
    ret(c, ld32(c, hw::UNKN7C));
}
